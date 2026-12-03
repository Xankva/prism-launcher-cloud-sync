# TeslaLauncher Changelog

All notable changes to TeslaLauncher will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- Initial TeslaLauncher branding and rebranding from PrismLauncher 12.0.0
- Tesla Account System with JWT authentication
- Device registration and management
- Cloud backend API (FastAPI + PostgreSQL + MinIO)
- Full-instance synchronization engine
- File manifest generation with SHA-256 checksums
- Incremental synchronization with three-way merge
- Conflict detection and resolution system
- Snapshot/version history with retention policies
- TeslaValidator for integrity verification
- TeslaPlaytimeSync for cross-device playtime tracking
- TeslaCloudPage UI for cloud management
- TeslaConflictDialog for conflict resolution
- TeslaSyncProgressDialog for real-time sync progress
- Cross-platform abstraction layer (TeslaPlatform)
- Comprehensive unit test suite
- Docker Compose development environment
- Nginx reverse proxy with TLS termination
- Database schema with Alembic migrations
- Security documentation and threat model

### Changed
- Rebranded from PrismLauncher to TeslaLauncher
- Updated all URLs, API keys, and identifiers
- Replaced PrismLauncher copyright with TeslaLauncher attribution
- Preserved upstream GPL-3.0 licensing and attribution

### Security
- Argon2id password hashing
- JWT with short-lived access tokens and rotating refresh tokens
- TLS 1.2+ for all communications
- Content-addressed storage with SHA-256 verification
- Secure credential storage using OS keychain

## [1.0.0] - 2026-12-02

### Initial Release
- First public release of TeslaLauncher
- Based on PrismLauncher 12.0.0 (release-12.x branch)
- Full-instance cloud synchronization
- Cross-device playtime tracking
- Conflict detection and resolution
- Snapshot-based version history
- Docker-based backend deployment

---

## Upstream Attribution

TeslaLauncher is based on [PrismLauncher](https://github.com/PrismLauncher/PrismLauncher) 12.0.0, which is a fork of [MultiMC](https://github.com/MultiMC/Launcher).

### Licenses
- **TeslaLauncher**: GPL-3.0-only
- **PrismLauncher**: GPL-3.0-only
- **MultiMC**: Apache-2.0
- **Combined Work**: GPL-3.0-only (incorporating above)

### Preserved Copyright
```
© 2026 TeslaLauncher Contributors
© 2022-2026 Prism Launcher Contributors
© 2021-2022 PolyMC Contributors
© 2012-2021 MultiMC Contributors
```

---

## Release Checklist

- [ ] All tests passing
- [ ] Documentation updated
- [ ] Version bumped in CMakeLists.txt
- [ ] Docker images built and pushed
- [ ] Release notes published
- [ ] Binaries signed and uploaded
- [ ] Auto-update manifest updated