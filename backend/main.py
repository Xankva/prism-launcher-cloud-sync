"""
TeslaLauncher Backend API
Main entry point for the FastAPI application.
"""
from contextlib import asynccontextmanager
from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
import logging

from api.auth import router as auth_router
from api.devices import router as devices_router
from api.instances import router as instances_router
from api.sync import router as sync_router
from api.blobs import router as blobs_router
from api.playtime import router as playtime_router
from db.database import init_db, close_db
from core.config import settings

# Configure logging
logging.basicConfig(
    level=getattr(logging, settings.LOG_LEVEL.upper()),
    format="%(asctime)s - %(name)s - %(levelname)s - %(message)s"
)
logger = logging.getLogger(__name__)


@asynccontextmanager
async def lifespan(app: FastAPI):
    """Application lifespan manager."""
    # Startup
    logger.info("Starting TeslaLauncher API...")
    init_db()
    logger.info("Database initialized")

    yield

    # Shutdown
    logger.info("Shutting down TeslaLauncher API...")
    close_db()
    logger.info("Database connections closed")


app = FastAPI(
    title="TeslaLauncher API",
    description="Backend API for TeslaLauncher cloud synchronization",
    version="1.0.0",
    lifespan=lifespan,
    docs_url="/docs",
    redoc_url="/redoc",
    openapi_url="/openapi.json"
)

# CORS middleware
app.add_middleware(
    CORSMiddleware,
    allow_origins=settings.CORS_ORIGINS,
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# Include routers
app.include_router(auth_router, prefix="/api/v1/auth", tags=["Authentication"])
app.include_router(devices_router, prefix="/api/v1/devices", tags=["Devices"])
app.include_router(instances_router, prefix="/api/v1/instances", tags=["Instances"])
app.include_router(sync_router, prefix="/api/v1/sync", tags=["Synchronization"])
app.include_router(blobs_router, prefix="/api/v1/blobs", tags=["Blob Storage"])
app.include_router(playtime_router, prefix="/api/v1/playtime", tags=["Playtime"])


@app.get("/health")
async def health_check():
    """Health check endpoint."""
    return {"status": "healthy", "service": "teslalauncher-api"}


@app.get("/")
async def root():
    """Root endpoint."""
    return {
        "service": "TeslaLauncher API",
        "version": "1.0.0",
        "docs": "/docs",
        "health": "/health"
    }


if __name__ == "__main__":
    import uvicorn
    uvicorn.run(app, host="0.0.0.0", port=8000)