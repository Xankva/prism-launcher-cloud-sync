"""
Configuration management for TeslaLauncher backend.
Uses Pydantic Settings for environment variable management.
"""
from pydantic_settings import BaseSettings
from pydantic import Field
from typing import List
import secrets


class Settings(BaseSettings):
    """Application settings loaded from environment variables."""

    # Database
    DATABASE_URL: str = Field(
        default="postgresql://teslalauncher:teslalauncher_dev_password@localhost:5432/teslalauncher",
        description="Database connection URL (PostgreSQL or SQLite)"
    )
    
    # Database type detection
    @property
    def is_sqlite(self) -> bool:
        return self.DATABASE_URL.startswith("sqlite")
    
    @property
    def is_postgresql(self) -> bool:
        return self.DATABASE_URL.startswith("postgresql")

    # Storage Backend
    STORAGE_TYPE: str = Field(
        default="minio",
        description="Storage backend: 'minio' or 'local'"
    )
    
    # MinIO/S3 Storage
    MINIO_ENDPOINT: str = Field(default="localhost:9000", description="MinIO endpoint")
    MINIO_ACCESS_KEY: str = Field(default="teslalauncher", description="MinIO access key")
    MINIO_SECRET_KEY: str = Field(default="teslalauncher_dev_password", description="MinIO secret key")
    MINIO_BUCKET: str = Field(default="teslalauncher-instances", description="MinIO bucket name")
    MINIO_SECURE: bool = Field(default=False, description="Use HTTPS for MinIO")
    
    # Local Storage
    STORAGE_PATH: str = Field(
        default="./storage",
        description="Local storage path for files"
    )

    # JWT Authentication
    JWT_SECRET: str = Field(
        default_factory=lambda: secrets.token_urlsafe(32),
        description="JWT signing secret"
    )
    JWT_ALGORITHM: str = Field(default="HS256", description="JWT algorithm")
    ACCESS_TOKEN_EXPIRE_MINUTES: int = Field(default=30, description="Access token expiry in minutes")
    REFRESH_TOKEN_EXPIRE_DAYS: int = Field(default=30, description="Refresh token expiry in days")

    # CORS
    CORS_ORIGINS: List[str] = Field(
        default=["http://localhost:3000", "http://localhost:8080"],
        description="Allowed CORS origins"
    )

    # Logging
    LOG_LEVEL: str = Field(default="INFO", description="Logging level")

    # Rate Limiting
    RATE_LIMIT_REQUESTS: int = Field(default=100, description="Requests per minute per IP")
    RATE_LIMIT_WINDOW: int = Field(default=60, description="Rate limit window in seconds")

    # File Upload Limits
    MAX_FILE_SIZE: int = Field(default=10 * 1024 * 1024 * 1024, description="Max file size (10GB)")
    MAX_CHUNK_SIZE: int = Field(default=100 * 1024 * 1024, description="Max chunk size (100MB)")

    class Config:
        env_file = ".env"
        env_file_encoding = "utf-8"
        case_sensitive = True


settings = Settings()