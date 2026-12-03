"""
Blob storage API endpoints for TeslaLauncher.
Handles content-addressed file storage with presigned URLs for upload/download.
Supports both MinIO (S3-compatible) and local filesystem storage.
"""
from datetime import datetime, timedelta
from typing import Optional
from pathlib import Path
import hashlib
import aiofiles
import aiofiles.os
from fastapi import APIRouter, Depends, HTTPException, status, Query, Response, Request
from sqlalchemy import select
from sqlalchemy.orm import Session
from pydantic import BaseModel, field_validator
from fastapi.responses import FileResponse

from core.config import settings
from db.database import get_db
from models.models import Blob, Account
from api.auth import require_microsoft_account

router = APIRouter()


# ============================================================
# Storage Backend Abstraction
# ============================================================

class StorageBackend:
    """Abstract storage backend."""
    
    async def initiate_upload(self, hash: str, size: int) -> dict:
        raise NotImplementedError
    
    async def complete_upload(self, hash: str, size: int) -> dict:
        raise NotImplementedError
    
    async def exists(self, hash: str) -> tuple[bool, Optional[int]]:
        raise NotImplementedError
    
    async def get_download_url(self, hash: str) -> str:
        raise NotImplementedError
    
    async def delete(self, hash: str) -> bool:
        raise NotImplementedError


class MinIOStorage(StorageBackend):
    """MinIO/S3-compatible storage backend."""
    
    def __init__(self):
        from minio import Minio
        from minio.error import S3Error
        self.client = Minio(
            settings.MINIO_ENDPOINT,
            access_key=settings.MINIO_ACCESS_KEY,
            secret_key=settings.MINIO_SECRET_KEY,
            secure=settings.MINIO_SECURE
        )
        self.bucket = settings.MINIO_BUCKET
        self._ensure_bucket()
    
    def _ensure_bucket(self):
        try:
            if not self.client.bucket_exists(self.bucket):
                self.client.make_bucket(self.bucket)
        except Exception as e:
            print(f"MinIO bucket error: {e}")
    
    def _object_name(self, hash: str) -> str:
        return f"blobs/{hash[:2]}/{hash}"
    
    async def initiate_upload(self, hash: str, size: int) -> dict:
        object_name = self._object_name(hash)
        try:
            upload_url = self.client.presigned_put_object(
                self.bucket,
                object_name,
                expires=timedelta(hours=1)
            )
        except Exception as e:
            raise HTTPException(
                status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
                detail=f"Failed to generate upload URL: {str(e)}"
            )
        return {
            "upload_url": upload_url,
            "object_name": object_name,
            "expires_in": 3600,
            "chunk_size": settings.MAX_CHUNK_SIZE
        }
    
    async def complete_upload(self, hash: str, size: int) -> dict:
        object_name = self._object_name(hash)
        try:
            stat = self.client.stat_object(self.bucket, object_name)
        except Exception as e:
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail="Blob not found in storage"
            )
        return {"size": stat.size, "object_name": object_name}
    
    async def exists(self, hash: str) -> tuple[bool, Optional[int]]:
        object_name = self._object_name(hash)
        try:
            stat = self.client.stat_object(self.bucket, object_name)
            return True, stat.size
        except Exception:
            return False, None
    
    async def get_download_url(self, hash: str) -> str:
        object_name = self._object_name(hash)
        try:
            url = self.client.presigned_get_object(
                self.bucket,
                object_name,
                expires=timedelta(hours=1)
            )
            return url
        except Exception as e:
            raise HTTPException(
                status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
                detail=f"Failed to generate download URL: {str(e)}"
            )
    
    async def delete(self, hash: str) -> bool:
        object_name = self._object_name(hash)
        try:
            self.client.remove_object(self.bucket, object_name)
            return True
        except Exception:
            return False


class LocalStorage(StorageBackend):
    """Local filesystem storage backend."""
    
    def __init__(self):
        self.base_path = Path(settings.STORAGE_PATH)
        self.base_path.mkdir(parents=True, exist_ok=True)
    
    def _file_path(self, hash: str) -> Path:
        return self.base_path / hash[:2] / hash
    
    async def initiate_upload(self, hash: str, size: int) -> dict:
        # For local storage, we return a special URL that our API handles
        # The client will PUT directly to our API endpoint
        return {
            "upload_url": f"/api/v1/blobs/{hash}/upload-direct",
            "expires_in": 3600,
            "chunk_size": settings.MAX_CHUNK_SIZE
        }
    
    async def complete_upload(self, hash: str, size: int) -> dict:
        file_path = self._file_path(hash)
        if not file_path.exists():
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail="Blob not found in storage"
            )
        stat = await aiofiles.os.stat(file_path)
        return {"size": stat.st_size}
    
    async def exists(self, hash: str) -> tuple[bool, Optional[int]]:
        file_path = self._file_path(hash)
        if file_path.exists():
            stat = await aiofiles.os.stat(file_path)
            return True, stat.st_size
        return False, None
    
    async def get_download_url(self, hash: str) -> str:
        return f"/api/v1/blobs/{hash}/download-direct"
    
    async def delete(self, hash: str) -> bool:
        file_path = self._file_path(hash)
        try:
            await aiofiles.os.remove(file_path)
            # Clean up empty directories
            parent = file_path.parent
            if parent.exists() and not any(parent.iterdir()):
                await aiofiles.os.rmdir(parent)
            return True
        except Exception:
            return False


def get_storage_backend() -> StorageBackend:
    """Factory function to get the appropriate storage backend."""
    if settings.STORAGE_TYPE == "local":
        return LocalStorage()
    else:
        return MinIOStorage()


# ============================================================
# Pydantic Models
# ============================================================

class UploadInitiateRequest(BaseModel):
    hash: str
    size: int

    @field_validator("hash")
    @classmethod
    def validate_hash(cls, v):
        if len(v) != 64:
            raise ValueError("Hash must be 64 characters (SHA-256 hex)")
        try:
            bytes.fromhex(v)
        except ValueError:
            raise ValueError("Hash must be valid hex")
        return v.lower()

    @field_validator("size")
    @classmethod
    def validate_size(cls, v):
        if v <= 0:
            raise ValueError("Size must be positive")
        if v > settings.MAX_FILE_SIZE:
            raise ValueError(f"File size exceeds maximum allowed ({settings.MAX_FILE_SIZE} bytes)")
        return v


class UploadInitiateResponse(BaseModel):
    upload_url: str
    blob_hash: str
    expires_in: int
    chunk_size: int


class BlobExistsResponse(BaseModel):
    exists: bool
    hash: str
    size: Optional[int] = None


class BlobInfoResponse(BaseModel):
    hash: str
    size: int
    ref_count: int
    created_at: datetime
    last_accessed: datetime

    class Config:
        from_attributes = True


# ============================================================
# API Endpoints
# ============================================================

router = APIRouter()

# Get storage backend instance
storage = get_storage_backend()


@router.post("/upload/initiate", response_model=UploadInitiateResponse)
def initiate_upload(
    request: UploadInitiateRequest,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Initiate a blob upload - returns presigned PUT URL."""
    # Check if blob already exists
    result = db.execute(select(Blob).where(Blob.hash == request.hash))
    existing_blob = result.scalar_one_or_none()

    if existing_blob:
        # Blob already exists, increment ref count
        existing_blob.ref_count += 1
        existing_blob.last_accessed = datetime.utcnow()
        db.commit()

        return UploadInitiateResponse(
            upload_url="",
            blob_hash=request.hash,
            expires_in=0,
            chunk_size=0
        )

    # Get upload info from storage backend
    upload_info = storage.initiate_upload(request.hash, request.size)

    return UploadInitiateResponse(
        upload_url=upload_info["upload_url"],
        blob_hash=request.hash,
        expires_in=upload_info.get("expires_in", 3600),
        chunk_size=upload_info.get("chunk_size", settings.MAX_CHUNK_SIZE)
    )


@router.post("/upload/complete", response_model=BlobInfoResponse)
def complete_upload(
    hash: str,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Complete a blob upload - verify and register the blob."""
    # Verify blob exists in storage
    upload_info = storage.complete_upload(hash, 0)

    # Register blob in database
    result = db.execute(select(Blob).where(Blob.hash == hash))
    existing_blob = result.scalar_one_or_none()

    if existing_blob:
        existing_blob.ref_count += 1
        existing_blob.last_accessed = datetime.utcnow()
        db.commit()
        return BlobInfoResponse.model_validate(existing_blob)

    # Determine storage path
    if settings.STORAGE_TYPE == "local":
        storage_path = f"local://{hash[:2]}/{hash}"
    else:
        storage_path = f"blobs/{hash[:2]}/{hash}"

    blob = Blob(
        hash=hash,
        size=upload_info["size"],
        ref_count=1,
        storage_path=storage_path,
        created_at=datetime.utcnow(),
        last_accessed=datetime.utcnow()
    )
    db.add(blob)
    db.commit()
    db.refresh(blob)

    return BlobInfoResponse.model_validate(blob)


@router.head("/{hash}", response_model=BlobExistsResponse)
def check_blob_exists(
    hash: str,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Check if a blob exists (HEAD request)."""
    result = db.execute(select(Blob).where(Blob.hash == hash))
    blob = result.scalar_one_or_none()

    if not blob:
        # Also check storage directly
        exists, size = storage.exists(hash)
        if exists:
            return BlobExistsResponse(exists=True, hash=hash, size=size)
        return BlobExistsResponse(exists=False, hash=hash)

    return BlobExistsResponse(exists=True, hash=blob.hash, size=blob.size)


@router.get("/{hash}", response_model=BlobInfoResponse)
def get_blob_info(
    hash: str,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Get blob metadata."""
    result = db.execute(select(Blob).where(Blob.hash == hash))
    blob = result.scalar_one_or_none()

    if not blob:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Blob not found"
        )

    return BlobInfoResponse.model_validate(blob)


@router.get("/{hash}/download")
def get_download_url(
    hash: str,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Get presigned download URL for a blob."""
    result = db.execute(select(Blob).where(Blob.hash == hash))
    blob = result.scalar_one_or_none()

    if not blob:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Blob not found"
        )

    # Update last accessed
    blob.last_accessed = datetime.utcnow()
    db.commit()

    download_url = storage.get_download_url(hash)

    return {"download_url": download_url, "expires_in": 3600}


# Direct upload/download endpoints for local storage
@router.put("/{hash}/upload-direct")
async def upload_direct(
    hash: str,
    request: Request,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Direct upload endpoint for local storage."""
    if settings.STORAGE_TYPE != "local":
        raise HTTPException(
            status_code=status.HTTP_400_BAD_REQUEST,
            detail="Direct upload only available with local storage"
        )
    
    file_path = Path(settings.STORAGE_PATH) / hash[:2] / hash
    file_path.parent.mkdir(parents=True, exist_ok=True)
    
    async with aiofiles.open(file_path, "wb") as f:
        content = await request.body()
        await f.write(content)
    
    # Verify hash
    import hashlib
    async with aiofiles.open(file_path, "rb") as f:
        content = await f.read()
        actual_hash = hashlib.sha256(content).hexdigest()
    
    if actual_hash != hash:
        await aiofiles.os.remove(file_path)
        raise HTTPException(
            status_code=status.HTTP_400_BAD_REQUEST,
            detail="Hash mismatch"
        )
    
    # Register in database
    result = db.execute(select(Blob).where(Blob.hash == hash))
    existing_blob = result.scalar_one_or_none()
    
    if existing_blob:
        existing_blob.ref_count += 1
        existing_blob.last_accessed = datetime.utcnow()
        db.commit()
    else:
        blob = Blob(
            hash=hash,
            size=len(content),
            ref_count=1,
            storage_path=f"local://{hash[:2]}/{hash}",
            created_at=datetime.utcnow(),
            last_accessed=datetime.utcnow()
        )
        db.add(blob)
        db.commit()
    
    return {"status": "ok"}


@router.get("/{hash}/download-direct")
async def download_direct(
    hash: str,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Direct download endpoint for local storage."""
    if settings.STORAGE_TYPE != "local":
        raise HTTPException(
            status_code=status.HTTP_400_BAD_REQUEST,
            detail="Direct download only available with local storage"
        )
    
    file_path = Path(settings.STORAGE_PATH) / hash[:2] / hash
    
    if not file_path.exists():
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="File not found"
        )
    
    from fastapi.responses import FileResponse
    return FileResponse(
        path=file_path,
        filename=hash,
        media_type="application/octet-stream"
    )