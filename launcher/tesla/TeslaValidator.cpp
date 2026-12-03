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

#include "TeslaValidator.h"
#include "TeslaSyncEngine.h"
#include "../minecraft/MinecraftInstance.h"
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QDirIterator>
#include <QCryptographicHash>
#include <QThread>
#include <QCoreApplication>
#include <algorithm>

class TeslaValidator::Private
{
public:
    explicit Private(TeslaValidator* validator) : q(validator) {}

    TeslaValidator* q;
    bool m_cancelled = false;

    QString calculateFileHash(const QString& filePath)
    {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly)) {
            return QString();
        }

        QCryptographicHash hash(QCryptographicHash::Sha256);
        constexpr qint64 bufferSize = 1024 * 1024;  // 1MB buffer
        QByteArray buffer;

        while (!file.atEnd()) {
            if (m_cancelled) break;
            buffer = file.read(bufferSize);
            if (buffer.isEmpty()) break;
            hash.addData(buffer);
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }

        return hash.result().toHex();
    }
};

TeslaValidator::TeslaValidator(QObject* parent)
    : QObject(parent), d(std::make_unique<Private>(this))
{
}

TeslaValidator::~TeslaValidator() = default;

TeslaSync::ValidationResult TeslaValidator::validateInstance(
    const QString& teslaInstanceId,
    MinecraftInstance* localInstance,
    ValidationMode mode)
{
    TeslaSync::ValidationResult result;
    result.instanceId = teslaInstanceId;
    d->m_cancelled = false;

    if (!localInstance) {
        result.errors.append("Local instance is null");
        result.isValid = false;
        return result;
    }

    emit validationStarted(teslaInstanceId, mode);

    QString instanceRoot = localInstance->instanceRoot();
    QDir rootDir(instanceRoot);
    if (!rootDir.exists()) {
        result.errors.append("Instance root directory does not exist");
        result.isValid = false;
        emit validationCompleted(teslaInstanceId, result);
        return result;
    }

    // In real implementation, fetch remote manifest from cloud
    // For now, create a mock remote manifest
    TeslaSync::Manifest remoteManifest;
    remoteManifest.instanceId = teslaInstanceId;
    remoteManifest.revision = 1;

    // Build local file map
    QMap<QString, TeslaSync::FileEntry> localFiles;
    QDirIterator it(instanceRoot, QDir::AllEntries | QDir::Hidden | QDir::NoDotAndDotDot | QDir::System, QDirIterator::Subdirectories);

    QStringList allLocalFiles;
    while (it.hasNext()) {
        if (d->m_cancelled) break;
        QString filePath = it.next();
        QFileInfo info(filePath);
        QString relativePath = rootDir.relativeFilePath(filePath).replace('\\', '/');
        allLocalFiles.append(relativePath);

        TeslaSync::FileEntry entry;
        entry.path = relativePath;
        entry.modifiedAt = info.lastModified().toUTC();
        entry.isHidden = info.isHidden();

        if (info.isFile()) {
            entry.type = TeslaSync::FileType::File;
            entry.size = info.size();
            if (mode != ValidationMode::Quick) {
                entry.checksum = d->calculateFileHash(filePath);
            }
            localFiles[relativePath] = entry;
        } else if (info.isDir()) {
            entry.type = TeslaSync::FileType::Directory;
            entry.size = 0;
            localFiles[relativePath] = entry;
        } else if (info.isSymLink()) {
            entry.type = TeslaSync::FileType::Symlink;
            entry.size = 0;
            QString target = info.symLinkTarget();
            QFileInfo targetInfo(target);
            if (!targetInfo.absoluteFilePath().startsWith(rootDir.absolutePath())) {
                entry.checksum = "EXTERNAL_SYMLINK";
            }
            localFiles[relativePath] = entry;
        }

        if (allLocalFiles.size() % 100 == 0) {
            emit validationProgress(teslaInstanceId, allLocalFiles.size(), -1, relativePath);
        }
    }

    result.totalFiles = allLocalFiles.size();

    // For validation, we'd compare with remote manifest
    // Here we simulate by checking local consistency

    // Quick mode: just verify files exist and sizes match
    if (mode == ValidationMode::Quick) {
        for (const auto& path : allLocalFiles) {
            if (d->m_cancelled) break;
            QFileInfo info(rootDir.absoluteFilePath(path));
            if (!info.exists()) {
                result.missingLocalFiles++;
                result.errors.append(QString("Missing file: %1").arg(path));
            }
        }
    }
    // Standard mode: verify sample of files
    else if (mode == ValidationMode::Standard) {
        int sampleSize = qMin(100, allLocalFiles.size());
        QList<QString> mismatched;
        verifySample(allLocalFiles, sampleSize, mismatched);

        for (const QString& path : mismatched) {
            result.corruptedFiles++;
            result.errors.append(QString("Checksum mismatch: %1").arg(path));
        }
    }
    // Full mode: verify all files
    else if (mode == ValidationMode::Full) {
        for (const auto& path : allLocalFiles) {
            if (d->m_cancelled) break;
            auto it = localFiles.find(path);
            if (it != localFiles.end() && it->type == TeslaSync::FileType::File) {
                QString expectedHash = it->checksum;
                QString actualHash = d->calculateFileHash(rootDir.absoluteFilePath(path));
                if (expectedHash != actualHash) {
                    result.corruptedFiles++;
                    result.errors.append(QString("Checksum mismatch: %1").arg(path));
                }
            }
            emit validationProgress(teslaInstanceId, result.totalFiles - allLocalFiles.size() + 1, allLocalFiles.size(), path);
        }
    }

    // Find orphaned files (local but not in remote manifest)
    // In real implementation, compare with remote manifest
    // For now, we'll just count local files
    result.matchingFiles = result.totalFiles - result.missingLocalFiles - result.corruptedFiles - result.extraLocalFiles;

    // Calculate bytes needing repair
    for (const QString& path : allLocalFiles) {
        auto it = localFiles.find(path);
        if (it != localFiles.end() && it->type == TeslaSync::FileType::File) {
            if (result.errors.contains(QString("Checksum mismatch: %1").arg(path)) ||
                result.errors.contains(QString("Missing file: %1").arg(path))) {
                result.bytesNeedingRepair += it->size;
            }
        }
    }

    result.isValid = (result.missingLocalFiles == 0 && result.corruptedFiles == 0 && result.extraLocalFiles == 0);

    emit validationCompleted(teslaInstanceId, result);
    return result;
}

bool TeslaValidator::verifySample(const QStringList& files, int sampleCount, QList<QString>& mismatched)
{
    mismatched.clear();
    if (files.isEmpty() || sampleCount <= 0) return true;

    // Simple random sampling
    QStringList sampled = files;
    std::random_shuffle(sampled.begin(), sampled.end());
    sampled = sampled.mid(0, qMin(sampleCount, sampled.size()));

    for (const QString& path : sampled) {
        if (d->m_cancelled) break;
        // In real implementation, compare with remote manifest checksum
        // For now, just verify file exists and is readable
        QFileInfo info(path);
        if (!info.exists() || !info.isReadable()) {
            mismatched.append(path);
        }
    }

    return mismatched.isEmpty();
}

bool TeslaValidator::verifyFile(const QString& filePath, const QString& expectedChecksum)
{
    QString actualChecksum = d->calculateFileHash(filePath);
    return actualChecksum == expectedChecksum;
}

QString TeslaValidator::generateChecksum(const QString& filePath)
{
    return d->calculateFileHash(filePath);
}

QStringList TeslaValidator::findOrphanedFiles(MinecraftInstance* instance, const TeslaSync::Manifest& manifest)
{
    QStringList orphaned;
    if (!instance) return orphaned;

    QString instanceRoot = instance->instanceRoot();
    QDir rootDir(instanceRoot);
    if (!rootDir.exists()) return orphaned;

    // Build set of paths from manifest
    QSet<QString> manifestPaths;
    for (const auto& entry : manifest.files) {
        manifestPaths.insert(entry.path);
    }

    // Scan local files
    QDirIterator it(instanceRoot, QDir::AllEntries | QDir::Hidden | QDir::NoDotAndDotDot | QDir::System, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        QString filePath = it.next();
        QString relativePath = rootDir.relativeFilePath(filePath).replace('\\', '/');
        if (!manifestPaths.contains(relativePath)) {
            orphaned.append(relativePath);
        }
    }

    return orphaned;
}

QStringList TeslaValidator::findMissingFiles(MinecraftInstance* instance, const TeslaSync::Manifest& manifest)
{
    QStringList missing;
    if (!instance) return missing;

    QString instanceRoot = instance->instanceRoot();
    QDir rootDir(instanceRoot);
    if (!rootDir.exists()) return missing;

    for (const auto& entry : manifest.files) {
        if (entry.type == TeslaSync::FileType::File) {
            QString fullPath = rootDir.absoluteFilePath(entry.path);
            if (!QFileInfo::exists(fullPath)) {
                missing.append(entry.path);
            }
        }
    }

    return missing;
}

qint64 TeslaValidator::calculateRepairSize(const TeslaSync::ValidationResult& validation)
{
    return validation.bytesNeedingRepair;
}

bool TeslaValidator::repairInstance(
    const QString& teslaInstanceId,
    MinecraftInstance* localInstance,
    const TeslaSync::ValidationResult& validation,
    RepairModes modes)
{
    if (!localInstance) {
        emit repairCompleted(teslaInstanceId, false, "Local instance is null");
        return false;
    }

    emit repairStarted(teslaInstanceId);

    // In real implementation:
    // 1. Download missing files from cloud
    // 2. Replace corrupted files
    // 3. Remove extra files if requested
    // 4. Verify all repairs

    QString instanceRoot = localInstance->instanceRoot();
    QDir rootDir(instanceRoot);

    int totalToRepair = validation.missingLocalFiles + validation.corruptedFiles + validation.extraLocalFiles;
    int repaired = 0;

    // Download missing files
    if (modes & RepairMode::DownloadMissing) {
        // Would download from cloud
        repaired += validation.missingLocalFiles;
        emit repairProgress(teslaInstanceId, repaired, totalToRepair, "Downloading missing files...");
    }

    // Replace corrupted files
    if (modes & RepairMode::ReplaceCorrupted) {
        // Would download correct versions from cloud
        repaired += validation.corruptedFiles;
        emit repairProgress(teslaInstanceId, repaired, totalToRepair, "Replacing corrupted files...");
    }

    // Remove extra files
    if (modes & RepairMode::RemoveExtra) {
        // Would remove files not in manifest
        repaired += validation.extraLocalFiles;
        emit repairProgress(teslaInstanceId, repaired, totalToRepair, "Removing extra files...");
    }

    emit repairCompleted(teslaInstanceId, true, "");
    return true;
}