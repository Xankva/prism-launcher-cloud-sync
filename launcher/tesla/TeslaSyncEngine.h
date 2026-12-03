// SPDX-License-Identifier: GPL-3.0-only
/*
 *  TeslaLauncher - Minecraft Launcher with Cloud Synchronization
 *  Copyright (C) 2026 TeslaLauncher Contributors
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QMap>
#include <QList>
#include <memory>
#include <functional>

class TeslaAuthManager;
class MinecraftInstance;

namespace TeslaSync {

// Calculate SHA-256 hash of a file
QString calculateFileHash(const QString& filePath);

enum class SyncOperation {
    Upload,
    Download,
    Delete,
    Validate
};

enum class SyncStatus {
    Pending,
    Running,
    Paused,
    Completed,
    Failed,
    Cancelled
};

enum class FileType {
    File,
    Directory,
    Symlink
};

enum class ConflictResolution {
    KeepLocal,
    KeepRemote,
    KeepBoth,
    ManualMerge
};

struct FileEntry {
    QString path;
    FileType type = FileType::File;
    qint64 size = 0;
    QDateTime modifiedAt;
    QString checksum;  // SHA-256 hex
    QString permissions;  // Normalized mode bits
    bool isHidden = false;
};

struct Manifest {
    QString instanceId;
    int revision = 0;
    int baselineRevision = 0;
    QDateTime createdAt;
    QList<FileEntry> files;
    QMap<QString, QString> directoryChecksums;  // For empty directory tracking
};

struct SyncPlan {
    QString instanceId;
    int baselineRevision = 0;
    int targetRevision = 0;
    QList<FileEntry> toUpload;
    QList<FileEntry> toDownload;
    QList<QString> toDeleteLocal;
    QList<QString> toDeleteRemote;
    QList<QString> conflicts;
    qint64 totalBytesUp = 0;
    qint64 totalBytesDown = 0;
};

struct SyncProgress {
    QString syncId;
    SyncStatus status = SyncStatus::Pending;
    int filesTotal = 0;
    int filesCompleted = 0;
    qint64 bytesTotal = 0;
    qint64 bytesCompleted = 0;
    qint64 uploadSpeed = 0;  // bytes/sec
    qint64 downloadSpeed = 0;  // bytes/sec
    QString currentFile;
    QString errorMessage;
    QDateTime startedAt;
    QDateTime estimatedCompletion;
};

struct ConflictInfo {
    QString filePath;
    FileEntry localVersion;
    FileEntry remoteVersion;
    FileEntry baselineVersion;  // Empty if no baseline
    QDateTime localModified;
    QDateTime remoteModified;
    QString suggestedResolution;
};

struct ValidationResult {
    QString instanceId;
    int totalFiles = 0;
    int matchingFiles = 0;
    int modifiedFiles = 0;
    int missingLocalFiles = 0;
    int extraLocalFiles = 0;
    int corruptedFiles = 0;
    int missingRemoteFiles = 0;
    int conflictFiles = 0;
    qint64 bytesNeedingRepair = 0;
    QList<QString> errors;
    bool isValid = false;
};

}  // namespace TeslaSync

class TeslaSyncEngine : public QObject
{
    Q_OBJECT
public:
    explicit TeslaSyncEngine(TeslaAuthManager* authManager, QObject* parent = nullptr);
    virtual ~TeslaSyncEngine() override;

    // Initialize the sync engine
    void initialize();

    // Generate manifest for a local instance
    TeslaSync::Manifest generateManifest(MinecraftInstance* instance);

    // Upload manifest to cloud
    bool uploadManifest(const TeslaSync::Manifest& manifest);

    // Download manifest from cloud
    TeslaSync::Manifest downloadManifest(const QString& teslaInstanceId);

    // Compare local and remote manifests to create sync plan
    TeslaSync::SyncPlan createSyncPlan(const TeslaSync::Manifest& local, const TeslaSync::Manifest& remote, int baselineRevision);

    // Execute synchronization
    QString startSync(const QString& teslaInstanceId, const TeslaSync::SyncPlan& plan);

    // Pause/resume/cancel sync
    bool pauseSync(const QString& syncId);
    bool resumeSync(const QString& syncId);
    bool cancelSync(const QString& syncId);

    // Get sync progress
    TeslaSync::SyncProgress getProgress(const QString& syncId) const;

    // Validate instance integrity
    TeslaSync::ValidationResult validateInstance(const QString& teslaInstanceId);

    // Repair instance from cloud
    bool repairInstance(const QString& teslaInstanceId, const TeslaSync::ValidationResult& validation);

    // Conflict detection
    QList<TeslaSync::ConflictInfo> detectConflicts(const TeslaSync::Manifest& local, const TeslaSync::Manifest& remote, int baselineRevision);

    // Resolve conflict
    bool resolveConflict(const QString& teslaInstanceId, const QString& filePath, TeslaSync::ConflictResolution resolution);

    // List available snapshots
    QList<int> listSnapshots(const QString& teslaInstanceId);

    // Restore snapshot
    bool restoreSnapshot(const QString& teslaInstanceId, int revision);

    // Delete snapshot
    bool deleteSnapshot(const QString& teslaInstanceId, int revision);

    // Per-instance cloud status (used by the instance list UI)
    void refreshInstanceSyncStates();
    bool isInstanceSynced(const QString& teslaInstanceId) const;
    QDateTime instanceLastSyncedAt(const QString& teslaInstanceId) const;

    //! Cloud sync is only available for accounts created via Microsoft login.
    bool canSync() const;

signals:
    void syncStarted(const QString& syncId, const QString& instanceId);
    void syncProgress(const QString& syncId, const TeslaSync::SyncProgress& progress);
    void syncCompleted(const QString& syncId, bool success, const QString& errorMessage);
    void syncPaused(const QString& syncId);
    void syncResumed(const QString& syncId);
    void syncCancelled(const QString& syncId);
    void conflictDetected(const QString& syncId, const QList<TeslaSync::ConflictInfo>& conflicts);
    void validationCompleted(const QString& instanceId, const TeslaSync::ValidationResult& result);
    void repairCompleted(const QString& instanceId, bool success);
    void instanceSyncStateChanged(const QString& instanceId, bool synced, const QDateTime& lastSyncedAt);
    void instanceSyncStatesRefreshed();

private:
    void executeSync(const QString& syncId, const QString& teslaInstanceId, const TeslaSync::SyncPlan& plan);

    TeslaAuthManager* m_authManager = nullptr;
    class Private;
    std::unique_ptr<Private> d;
};

using TeslaSyncEnginePtr = std::shared_ptr<TeslaSyncEngine>;

Q_DECLARE_METATYPE(TeslaSync::SyncOperation)
Q_DECLARE_METATYPE(TeslaSync::SyncStatus)
Q_DECLARE_METATYPE(TeslaSync::FileType)
Q_DECLARE_METATYPE(TeslaSync::ConflictResolution)
Q_DECLARE_METATYPE(TeslaSync::FileEntry)
Q_DECLARE_METATYPE(TeslaSync::Manifest)
Q_DECLARE_METATYPE(TeslaSync::SyncPlan)
Q_DECLARE_METATYPE(TeslaSync::SyncProgress)
Q_DECLARE_METATYPE(TeslaSync::ConflictInfo)
Q_DECLARE_METATYPE(TeslaSync::ValidationResult)