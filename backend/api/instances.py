"""
Instance management API endpoints for TeslaLauncher.
Handles instance registration, listing, and metadata.
"""
from datetime import datetime
from typing import List, Optional
from fastapi import APIRouter, Depends, HTTPException, status, Query
from sqlalchemy import select, func
from sqlalchemy.orm import Session
from pydantic import BaseModel, field_validator
import re

from core.config import settings
from db.database import get_db
from models.models import Account, Device, Instance, InstanceRevision
from api.auth import require_microsoft_account

router = APIRouter()


# Pydantic models
class InstanceCreateRequest(BaseModel):
    tesla_instance_id: str
    name: str
    icon_key: Optional[str] = None

    @field_validator("tesla_instance_id")
    @classmethod
    def validate_tesla_instance_id(cls, v):
        # Historically IDs had to start with "tsl_", but the launcher uses its
        # own stable instance ID. Accept either, as long as it is URL safe.
        v = (v or "").strip()
        if not v:
            raise ValueError("Tesla instance ID cannot be empty")
        if len(v) > 64:
            raise ValueError("Tesla instance ID too long")
        if not re.fullmatch(r"[A-Za-z0-9._-]+", v):
            raise ValueError("Tesla instance ID contains invalid characters")
        return v

    @field_validator("name")
    @classmethod
    def validate_name(cls, v):
        if not v or not v.strip():
            raise ValueError("Instance name cannot be empty")
        if len(v) > 200:
            raise ValueError("Instance name too long")
        return v.strip()


class InstanceUpdateRequest(BaseModel):
    name: Optional[str] = None
    icon_key: Optional[str] = None

    @field_validator("name")
    @classmethod
    def validate_name(cls, v):
        if v is not None:
            if not v.strip():
                raise ValueError("Instance name cannot be empty")
            if len(v) > 200:
                raise ValueError("Instance name too long")
            return v.strip()
        return v


class InstanceResponse(BaseModel):
    id: int
    uuid: str
    tesla_instance_id: str
    name: str
    icon_key: Optional[str]
    latest_revision: int
    storage_bytes: int
    synced: bool = False
    last_synced_at: Optional[datetime] = None
    created_at: datetime
    updated_at: datetime
    deleted_at: Optional[datetime]

    class Config:
        from_attributes = True


class InstanceListResponse(BaseModel):
    instances: List[InstanceResponse]
    total: int


class InstanceRevisionResponse(BaseModel):
    id: int
    revision: int
    manifest_hash: str
    file_count: int
    total_bytes: int
    created_by_device_id: int
    created_at: datetime
    description: Optional[str]

    class Config:
        from_attributes = True


class InstanceRevisionCreateRequest(BaseModel):
    manifest_hash: str
    file_count: int = 0
    total_bytes: int = 0
    description: Optional[str] = None
    created_by_device_id: Optional[int] = None

    @field_validator("manifest_hash")
    @classmethod
    def validate_manifest_hash(cls, v):
        if not v or not v.strip():
            raise ValueError("Manifest hash is required")
        return v.strip()


# API Endpoints
@router.post("/", response_model=InstanceResponse, status_code=status.HTTP_201_CREATED)
def create_instance(
    request: InstanceCreateRequest,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Register a new cloud instance."""
    # Check if tesla_instance_id already exists
    result = db.execute(
        select(Instance).where(Instance.tesla_instance_id == request.tesla_instance_id)
    )
    existing = result.scalar_one_or_none()
    if existing:
        raise HTTPException(
            status_code=status.HTTP_409_CONFLICT,
            detail="Instance with this Tesla Instance ID already exists"
        )

    instance = Instance(
        account_id=current_account.id,
        tesla_instance_id=request.tesla_instance_id,
        name=request.name,
        icon_key=request.icon_key,
        latest_revision=0,
        storage_bytes=0
    )
    db.add(instance)
    db.commit()
    db.refresh(instance)

    return InstanceResponse.model_validate(instance)


@router.get("/", response_model=InstanceListResponse)
def list_instances(
    include_deleted: bool = Query(False, description="Include soft-deleted instances"),
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """List all cloud instances for the current account."""
    query = select(Instance).where(Instance.account_id == current_account.id)

    if not include_deleted:
        query = query.where(Instance.deleted_at.is_(None))

    query = query.order_by(Instance.updated_at.desc())
    result = db.execute(query)
    instances = result.scalars().all()

    return InstanceListResponse(
        instances=[InstanceResponse.model_validate(i) for i in instances],
        total=len(instances)
    )


@router.get("/{instance_uuid}", response_model=InstanceResponse)
def get_instance(
    instance_uuid: str,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Get a specific instance by UUID."""
    result = db.execute(
        select(Instance).where(
            Instance.uuid == instance_uuid,
            Instance.account_id == current_account.id
        )
    )
    instance = result.scalar_one_or_none()

    if not instance:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Instance not found"
        )

    return InstanceResponse.model_validate(instance)


@router.get("/by-tesla-id/{tesla_instance_id}", response_model=InstanceResponse)
def get_instance_by_tesla_id(
    tesla_instance_id: str,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Get a specific instance by Tesla Instance ID."""
    result = db.execute(
        select(Instance).where(
            Instance.tesla_instance_id == tesla_instance_id,
            Instance.account_id == current_account.id
        )
    )
    instance = result.scalar_one_or_none()

    if not instance:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Instance not found"
        )

    return InstanceResponse.model_validate(instance)


@router.patch("/{instance_uuid}", response_model=InstanceResponse)
def update_instance(
    instance_uuid: str,
    request: InstanceUpdateRequest,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Update instance metadata."""
    result = db.execute(
        select(Instance).where(
            Instance.uuid == instance_uuid,
            Instance.account_id == current_account.id
        )
    )
    instance = result.scalar_one_or_none()

    if not instance:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Instance not found"
        )

    if request.name is not None:
        instance.name = request.name
    if request.icon_key is not None:
        instance.icon_key = request.icon_key

    instance.updated_at = datetime.utcnow()
    db.commit()
    db.refresh(instance)

    return InstanceResponse.model_validate(instance)


@router.delete("/{instance_uuid}", status_code=status.HTTP_204_NO_CONTENT)
def delete_instance(
    instance_uuid: str,
    permanent: bool = Query(False, description="Permanently delete (cannot be undone)"),
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Delete a cloud instance (soft delete by default)."""
    result = db.execute(
        select(Instance).where(
            Instance.uuid == instance_uuid,
            Instance.account_id == current_account.id
        )
    )
    instance = result.scalar_one_or_none()

    if not instance:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Instance not found"
        )

    if permanent:
        # Hard delete - remove all associated data
        db.delete(instance)
    else:
        # Soft delete
        instance.deleted_at = datetime.utcnow()
        instance.updated_at = datetime.utcnow()

    db.commit()


@router.get("/{instance_uuid}/revisions", response_model=List[InstanceRevisionResponse])
def list_revisions(
    instance_uuid: str,
    limit: int = Query(50, ge=1, le=100),
    offset: int = Query(0, ge=0),
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """List revisions/snapshots for an instance."""
    # Verify instance ownership
    result = db.execute(
        select(Instance).where(
            Instance.uuid == instance_uuid,
            Instance.account_id == current_account.id
        )
    )
    instance = result.scalar_one_or_none()

    if not instance:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Instance not found"
        )

    result = db.execute(
        select(InstanceRevision)
        .where(InstanceRevision.instance_id == instance.id)
        .order_by(InstanceRevision.revision.desc())
        .limit(limit)
        .offset(offset)
    )
    revisions = result.scalars().all()

    return [InstanceRevisionResponse.model_validate(r) for r in revisions]


@router.post("/{instance_uuid}/revisions", response_model=InstanceRevisionResponse, status_code=status.HTTP_201_CREATED)
def create_revision(
    instance_uuid: str,
    request: InstanceRevisionCreateRequest,
    current_account: Account = Depends(require_microsoft_account),
    db: Session = Depends(get_db)
):
    """Create a new revision/snapshot for an instance."""
    # Verify instance ownership
    result = db.execute(
        select(Instance).where(
            Instance.uuid == instance_uuid,
            Instance.account_id == current_account.id
        )
    )
    instance = result.scalar_one_or_none()

    if not instance:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Instance not found"
        )

    # Get next revision number
    result = db.execute(
        select(func.max(InstanceRevision.revision))
        .where(InstanceRevision.instance_id == instance.id)
    )
    max_revision = result.scalar() or 0
    next_revision = max_revision + 1

    # Attribute the revision to one of this account's registered devices when
    # possible. The old hard-coded "1" could violate the foreign key.
    device_id = request.created_by_device_id
    if device_id is not None:
        device = db.execute(
            select(Device).where(
                Device.id == device_id,
                Device.account_id == current_account.id,
            )
        ).scalar_one_or_none()
        if not device:
            device_id = None
    if device_id is None:
        device = db.execute(
            select(Device)
            .where(Device.account_id == current_account.id)
            .order_by(Device.id)
        ).scalars().first()
        device_id = device.id if device else None

    revision = InstanceRevision(
        instance_id=instance.id,
        revision=next_revision,
        manifest_hash=request.manifest_hash,
        created_by_device_id=device_id,
        file_count=request.file_count,
        total_bytes=request.total_bytes,
        description=request.description
    )
    db.add(revision)

    # Update instance latest revision
    instance.latest_revision = next_revision
    instance.storage_bytes = request.total_bytes or instance.storage_bytes
    instance.updated_at = datetime.utcnow()

    db.commit()
    db.refresh(revision)

    return InstanceRevisionResponse.model_validate(revision)