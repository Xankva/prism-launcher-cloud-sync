# TeslaLauncher Architecture Document

## Overview

TeslaLauncher is a fork of PrismLauncher 12.0.0 that adds a comprehensive cloud synchronization ecosystem for Minecraft instances. The core philosophy is:

> **Create an instance once. Access the exact same instance, files, configurations, worlds, and progression on every device.**

## Architecture Principles

1. **Preserve Upstream Functionality** - Maintain all existing PrismLauncher capabilities
2. **Modular Design** - New features implemented as separate modules
3. **Asynchronous Operations** - Never block UI during synchronization
4. **Cross-Platform** - Linux, Windows, macOS support
5. **Security First** - TLS, encryption, secure credential storage
6. **Data Safety** - Transactional sync, conflict detection, rollback capability

## System Components

### 1. Core Launcher (Preserved from PrismLauncher)
- Instance management (`InstanceList`, `MinecraftInstance`, `BaseInstance`)
- Account management (Microsoft authentication)
- Java runtime management
- Mod loader installation (Fabric, Forge, Quilt, NeoForge)
- Launch pipeline
- Settings system
- UI (Qt-based)

### 2. Tesla Account System (New)
- User registration, login, email verification
- Device registration and management
- Session management with JWT tokens
- Secure credential storage (OS keyring)
- API: `/api/v1/auth/*`

### 3. Tesla Sync Engine (New)
- **File Manifest System** - Recursive directory scanning with SHA-256/BLAKE3 checksums
- **Content-Addressed Storage** - Deduplication via content hashes
- **Incremental Synchronization** - Three-way merge (local, remote, baseline)
- **Resumable Transfers** - Chunked uploads/downloads with recovery
- **Conflict Detection** - File-level conflict resolution
- **Snapshot System** - Immutable version history with rollback
- **Validation Engine** - Full integrity verification

### 4. Cloud Backend (New)
- **Authentication Service** - Account/device management
- **Instance Registry** - Metadata and synchronization state
- **Blob Storage** - S3-compatible object storage for file contents
- **Database** - PostgreSQL for metadata
- **API Gateway** - Versioned REST API

### 5. Cross-Device Playtime Sync (New)
- Session event tracking
- Deduplication across devices
- Aggregated playtime statistics

### 6. TeslaLauncher UI (Enhanced)
- Tesla Cloud dashboard
- Synchronization status indicators
- Device management panel
- Conflict resolution UI
- Sync history and snapshots
- Progress monitoring

## Data Flow

```
┌─────────────────┐     ┌─────────────────┐     ┌─────────────────┐
│   Computer A    │     │  Tesla Cloud    │     │   Computer B    │
│  (TeslaLauncher)│◄───►│    Backend      │◄───►│  (TeslaLauncher)│
└─────────────────┘     └─────────────────┘     └─────────────────┘
        │                       │                       │
        ▼                       ▼                       ▼
┌─────────────────┐     ┌─────────────────┐     ┌─────────────────┐
│ Local Instance  │     │  Instance       │     │ Local Instance  │
│ Directory       │     │  Manifest +     │     │ Directory       │
│ (full sync)     │     │  Blob Storage   │     │ (full sync)     │
└─────────────────┘     └─────────────────┘     └─────────────────┘
```

## Instance Identity System

Each synchronized instance gets a stable `TeslaInstanceID` (format: `tsl_<uuid>`) independent of:
- Display name
- Local folder name
- Operating system
- Installation path

This allows renaming/moving instances locally without breaking cloud linkage.

## Synchronization Protocol

### Manifest Structure
```json
{
  "instance_id": "tsl_7f4b9e21_82a1_44f3",
  "revision": 42,
  "baseline_revision": 40,
  "files": [
    {
      "path": ".minecraft/mods/example-mod.jar",
      "type": "file",
      "size": 5242880,
      "modified_at": 1796200000,
      "checksum": "sha256:abc123...",
      "permissions": "644"
    }
  ],
  "directories": [
    { "path": ".minecraft/saves/world1", "type": "directory" }
  ]
}
```

### Sync Operations
1. **Scan** - Generate local manifest
2. **Compare** - Diff against baseline + remote
3. **Plan** - Determine uploads/downloads/deletions
4. **Execute** - Transfer with resume support
5. **Verify** - Checksum validation
6. **Commit** - Update baseline, create snapshot

## Conflict Resolution

Three-way merge using common baseline:
- **Unchanged both sides** → No action
- **Changed one side** → Apply change
- **Changed both sides identically** → Apply once
- **Changed both sides differently** → **Conflict** → User resolution

Conflict actions:
- Keep Local
- Keep Remote
- Save Both (rename one)
- Manual merge (for text files)
- Download as separate instance

## Security Architecture

- **Transport**: TLS 1.3 for all API communication
- **Authentication**: Short-lived access tokens + rotating refresh tokens
- **Storage**: Server-side encryption at rest (AES-256)
- **Credentials**: OS secure storage (libsecret/Keychain/Credential Manager)
- **E2E Encryption**: Optional, per-instance, with device-pairing key exchange
- **Rate Limiting**: Per-account and per-device limits

## Cross-Platform Considerations

| Aspect | Handling |
|--------|----------|
| Path separators | Normalized to forward slash in manifests |
| Case sensitivity | Preserved; collisions detected before apply |
| Permissions | Stored as normalized mode bits |
| Symlinks | Resolved within instance; external links rejected |
| Unicode | UTF-8 throughout |
| Path length | Windows 260-char limit handled via long-path prefix |

## Backend API Endpoints

### Authentication
- `POST /api/v1/auth/register` - Create account
- `POST /api/v1/auth/login` - Login, get tokens
- `POST /api/v1/auth/refresh` - Refresh access token
- `POST /api/v1/auth/logout` - Revoke refresh token

### Devices
- `GET /api/v1/devices` - List registered devices
- `POST /api/v1/devices` - Register device
- `DELETE /api/v1/devices/{id}` - Revoke device
- `PATCH /api/v1/devices/{id}` - Rename device

### Instances
- `GET /api/v1/instances` - List cloud instances
- `POST /api/v1/instances` - Register new instance
- `GET /api/v1/instances/{id}` - Get instance metadata
- `DELETE /api/v1/instances/{id}` - Delete cloud instance
- `GET /api/v1/instances/{id}/manifest` - Get latest manifest
- `POST /api/v1/instances/{id}/manifest` - Upload manifest
- `GET /api/v1/instances/{id}/snapshots` - List snapshots
- `POST /api/v1/instances/{id}/snapshots` - Create snapshot
- `GET /api/v1/instances/{id}/snapshots/{rev}` - Get snapshot

### Synchronization
- `POST /api/v1/sync/start` - Start sync session
- `GET /api/v1/sync/{id}` - Get sync status
- `POST /api/v1/sync/{id}/resume` - Resume interrupted sync
- `POST /api/v1/sync/{id}/cancel` - Cancel sync

### Blob Storage
- `POST /api/v1/blobs/upload` - Initiate upload (returns presigned URL)
- `GET /api/v1/blobs/{hash}` - Download blob
- `HEAD /api/v1/blobs/{hash}` - Check blob existence

### Playtime
- `POST /api/v1/playtime/sessions` - Submit session events
- `GET /api/v1/playtime` - Get aggregated playtime
- `GET /api/v1/playtime/instances/{id}` - Get instance playtime

## Database Schema (PostgreSQL)

### accounts
- id (PK), email, password_hash (argon2id), email_verified, created_at, updated_at

### devices
- id (PK), account_id (FK), name, platform, launcher_version, last_sync, last_active, status, push_token

### instances
- id (PK), tesla_instance_id (unique), account_id (FK), name, icon_key, created_at, updated_at, latest_revision, storage_bytes

### instance_revisions
- id (PK), instance_id (FK), revision, manifest_hash, created_by_device, created_at

### blobs
- hash (PK), size, ref_count, storage_path, created_at

### sync_sessions
- id (PK), instance_id (FK), device_id (FK), status, started_at, completed_at, bytes_up, bytes_down, files_up, files_down, error

### playtime_sessions
- id (PK), instance_id (FK), device_id (FK), start_time, end_time, duration_ms, synced_at

## Implementation Phases

See `DEVELOPMENT_CHECKLIST.md` for detailed phase breakdown.

---

*Document Version: 1.0*
*Based on PrismLauncher 12.0.0 (release-12.x branch)*