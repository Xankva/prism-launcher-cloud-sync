"""
Database connection and session management for TeslaLauncher backend.
Uses SQLAlchemy 2.0 with sync support for SQLite development.
"""
from sqlalchemy import create_engine as create_sync_engine
from sqlalchemy.orm import DeclarativeBase, sessionmaker, Session
from core.config import settings
import logging

logger = logging.getLogger(__name__)


def create_engine():
    """Create engine based on database type."""
    db_url = settings.DATABASE_URL
    
    if settings.is_sqlite:
        # SQLite specific settings - use sync engine with pysqlite (not aiosqlite)
        # Use the synchronous sqlite3 driver, not aiosqlite
        engine = create_sync_engine(
            db_url.replace("sqlite+aiosqlite://", "sqlite://"),
            echo=(settings.LOG_LEVEL == "DEBUG"),
            connect_args={"check_same_thread": False},
        )
    else:
        # PostgreSQL settings - use async engine
        from sqlalchemy.ext.asyncio import create_async_engine
        engine = create_async_engine(
            db_url,
            echo=(settings.LOG_LEVEL == "DEBUG"),
            pool_pre_ping=True,
            pool_size=10,
            max_overflow=20,
        )
    return engine


# Create engine
engine = create_engine()

# Create session factory
if settings.is_sqlite:
    from sqlalchemy.orm import sessionmaker, Session
    SessionLocal = sessionmaker(
        bind=engine,
        class_=Session,
        expire_on_commit=False,
        autoflush=False,
    )
else:
    from sqlalchemy.ext.asyncio import async_sessionmaker, AsyncSession
    SessionLocal = async_sessionmaker(
        engine,
        class_=AsyncSession,
        expire_on_commit=False,
        autoflush=False,
    )


class Base(DeclarativeBase):
    """Base class for all database models."""
    pass


def init_db():
    """Initialize database tables."""
    from models import Account, Device, Instance, InstanceRevision, Blob, SyncSession, PlaytimeSession  # noqa: F401
    Base.metadata.create_all(bind=engine)
    logger.info("Database tables created/verified")


def close_db():
    """Close database connections."""
    engine.dispose()
    logger.info("Database connections closed")


def get_db():
    """Dependency for getting database session."""
    db = SessionLocal()
    try:
        yield db
        db.commit()
    except Exception:
        db.rollback()
        raise
    finally:
        db.close()