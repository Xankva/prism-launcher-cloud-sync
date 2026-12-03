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

#include "TeslaPlaytimeSync.h"
#include "TeslaAuthManager.h"
#include "MinecraftInstance.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDir>
#include <QUuid>
#include <QDateTime>
#include <QTimer>
#include <QCoreApplication>
#include <algorithm>

TeslaPlaytimeSync::TeslaPlaytimeSync(TeslaAuthManager* authManager, QObject* parent)
    : QObject(parent), m_authManager(authManager)
{
    // Get device ID
    m_deviceId = m_authManager->deviceId();

    // Setup storage path
    QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    m_storagePath = QDir(dataDir).filePath("tesla_playtime.json");

    // Setup sync timer (every 5 minutes)
    m_syncTimer = new QTimer(this);
    m_syncTimer->setInterval(5 * 60 * 1000);
    connect(m_syncTimer, &QTimer::timeout, this, &TeslaPlaytimeSync::onSyncTimerTimeout);

    // Connect auth signals
    connect(m_authManager, &TeslaAuthManager::stateChanged, this, &TeslaPlaytimeSync::onAuthStateChanged);

    // Load existing sessions
    loadLocalSessions();

    // Recover any crashed sessions
    recoverCrashedSessions();
}

TeslaPlaytimeSync::~TeslaPlaytimeSync()
{
    // End any active sessions on shutdown
    for (auto it = m_activeSessions.begin(); it != m_activeSessions.end(); ++it) {
        if (it.value().state == SessionState::Active) {
            it.value().state = SessionState::Crashed;
            it.value().endTime = QDateTime::currentDateTimeUtc();
            it.value().durationMs = it.value().startTime.msecsTo(it.value().endTime);
            m_completedSessions.append(it.value());
            m_sessionMap[it.value().uuid] = it.value();
        }
    }
    saveLocalSessions();
}

void TeslaPlaytimeSync::initialize()
{
    if (m_authManager->isAuthenticated()) {
        m_syncTimer->start();
        syncPlaytime();
    }
}

QString TeslaPlaytimeSync::startSession(MinecraftInstance* instance)
{
    if (!instance) return QString();

    QString instanceId = instance->id();
    QString teslaInstanceId = instance->property("teslaInstanceId").toString();

    // Check if session already active for this instance
    if (m_activeSessions.contains(instanceId)) {
        return m_activeSessions[instanceId].uuid;
    }

    PlaytimeSession session;
    session.uuid = QUuid::createUuid().toString(QUuid::WithoutBraces);
    session.instanceId = instanceId;
    session.teslaInstanceId = teslaInstanceId;
    session.deviceId = m_deviceId;
    session.startTime = QDateTime::currentDateTimeUtc();
    session.state = SessionState::Active;

    m_activeSessions[instanceId] = session;
    m_sessionMap[session.uuid] = session;

    emit sessionStarted(session.uuid, instanceId);
    return session.uuid;
}

void TeslaPlaytimeSync::endSession(const QString& sessionUuid)
{
    if (!m_sessionMap.contains(sessionUuid)) return;

    PlaytimeSession& session = m_sessionMap[sessionUuid];

    if (session.state != SessionState::Active) return;

    session.endTime = QDateTime::currentDateTimeUtc();
    session.durationMs = session.startTime.msecsTo(session.endTime);
    session.state = SessionState::Ended;

    // Move to completed
    m_activeSessions.remove(session.instanceId);
    m_completedSessions.append(session);

    saveLocalSessions();
    emit sessionEnded(session.uuid, session.durationMs);
    emit playtimeUpdated(session.instanceId);

    // Try to sync immediately if authenticated
    if (m_authManager->isAuthenticated()) {
        syncPlaytime();
    }
}

void TeslaPlaytimeSync::recoverCrashedSessions()
{
    for (auto it = m_activeSessions.begin(); it != m_activeSessions.end();) {
        // Any session still marked as active on startup is a crashed session
        if (it.value().state == SessionState::Active) {
            PlaytimeSession session = it.value();
            session.endTime = QDateTime::currentDateTimeUtc();
            session.durationMs = session.startTime.msecsTo(session.endTime);
            session.state = SessionState::Crashed;

            m_completedSessions.append(session);
            m_sessionMap[session.uuid] = session;

            it = m_activeSessions.erase(it);
            emit sessionEnded(session.uuid, session.durationMs);
        } else {
            ++it;
        }
    }

    if (!m_activeSessions.isEmpty()) {
        saveLocalSessions();
    }
}

void TeslaPlaytimeSync::syncPlaytime()
{
    if (m_syncInProgress || !m_authManager->isAuthenticated()) {
        return;
    }

    m_syncInProgress = true;

    // Get sessions that need syncing
    QList<PlaytimeSession> sessionsToSync;
    for (const auto& session : m_completedSessions) {
        if (!session.synced) {
            sessionsToSync.append(session);
        }
    }

    if (sessionsToSync.isEmpty()) {
        m_syncInProgress = false;
        emit syncCompleted(true);
        return;
    }

    // In real implementation, submit to API
    // POST /api/v1/playtime/sessions
    submitSessionsToCloud(sessionsToSync);
}

TeslaPlaytimeSync::AggregatedPlaytime TeslaPlaytimeSync::getAggregatedPlaytime(const QString& instanceId) const
{
    AggregatedPlaytime result;
    result.instanceId = instanceId;
    result.instanceName = instanceId; // Would fetch actual name

    // Local sessions (from this device)
    for (const auto& session : m_completedSessions) {
        if (session.instanceId == instanceId && session.deviceId == m_deviceId) {
            result.localDurationMs += session.durationMs;
            result.sessionCount++;
            if (!result.lastPlayed.isValid() || session.startTime > result.lastPlayed) {
                result.lastPlayed = session.startTime;
            }
            result.perDeviceDuration[m_deviceId] += session.durationMs;
        }
    }

    // In real implementation, would also include cloud sessions from other devices
    result.totalDurationMs = result.localDurationMs + result.cloudDurationMs;

    return result;
}

QList<TeslaPlaytimeSync::AggregatedPlaytime> TeslaPlaytimeSync::getAllAggregatedPlaytimes() const
{
    QMap<QString, AggregatedPlaytime> aggregatedMap;

    for (const auto& session : m_completedSessions) {
        if (!aggregatedMap.contains(session.instanceId)) {
            aggregatedMap[session.instanceId] = AggregatedPlaytime();
            aggregatedMap[session.instanceId].instanceId = session.instanceId;
            aggregatedMap[session.instanceId].instanceName = session.instanceId;
        }

        auto& agg = aggregatedMap[session.instanceId];

        if (session.deviceId == m_deviceId) {
            agg.localDurationMs += session.durationMs;
        } else {
            agg.cloudDurationMs += session.durationMs;
        }

        agg.sessionCount++;
        agg.perDeviceDuration[session.deviceId] += session.durationMs;

        if (!agg.lastPlayed.isValid() || session.startTime > agg.lastPlayed) {
            agg.lastPlayed = session.startTime;
        }
    }

    // Calculate totals
    for (auto& agg : aggregatedMap) {
        agg.totalDurationMs = agg.localDurationMs + agg.cloudDurationMs;
    }

    return aggregatedMap.values();
}

QList<TeslaPlaytimeSync::PlaytimeSession> TeslaPlaytimeSync::getSessionHistory(const QString& instanceId, int limit) const
{
    QList<PlaytimeSession> history;

    for (const auto& session : m_completedSessions) {
        if (session.instanceId == instanceId) {
            history.append(session);
        }
    }

    // Sort by start time descending
    std::sort(history.begin(), history.end(),
              [](const PlaytimeSession& a, const PlaytimeSession& b) {
                  return a.startTime > b.startTime;
              });

    if (limit > 0 && history.size() > limit) {
        history = history.mid(0, limit);
    }

    return history;
}

QString TeslaPlaytimeSync::formatDuration(qint64 milliseconds)
{
    if (milliseconds < 0) milliseconds = 0;

    qint64 seconds = milliseconds / 1000;
    qint64 minutes = seconds / 60;
    qint64 hours = minutes / 60;
    qint64 days = hours / 24;

    if (days > 0) {
        return QString("%1d %2h %3m").arg(days).arg(hours % 24).arg(minutes % 60);
    } else if (hours > 0) {
        return QString("%1h %2m %3s").arg(hours).arg(minutes % 60).arg(seconds % 60);
    } else if (minutes > 0) {
        return QString("%1m %2s").arg(minutes).arg(seconds % 60);
    } else {
        return QString("%1s").arg(seconds);
    }
}

void TeslaPlaytimeSync::loadLocalSessions()
{
    QFile file(m_storagePath);
    if (!file.exists()) return;

    if (!file.open(QIODevice::ReadOnly)) return;

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (doc.isNull() || !doc.isObject()) return;

    QJsonObject root = doc.object();
    QJsonArray sessionsArray = root["sessions"].toArray();

    for (const auto& sessionValue : sessionsArray) {
        QJsonObject sessionObj = sessionValue.toObject();
        PlaytimeSession session;
        session.uuid = sessionObj["uuid"].toString();
        session.instanceId = sessionObj["instanceId"].toString();
        session.teslaInstanceId = sessionObj["teslaInstanceId"].toString();
        session.deviceId = sessionObj["deviceId"].toString();
        session.startTime = QDateTime::fromString(sessionObj["startTime"].toString(), Qt::ISODate);
        session.endTime = QDateTime::fromString(sessionObj["endTime"].toString(), Qt::ISODate);
        session.durationMs = sessionObj["durationMs"].toVariant().toLongLong();
        session.state = static_cast<SessionState>(sessionObj["state"].toInt());
        session.synced = sessionObj["synced"].toBool();
        session.syncedAt = QDateTime::fromString(sessionObj["syncedAt"].toString(), Qt::ISODate);

        m_sessionMap[session.uuid] = session;

        if (session.state == SessionState::Active) {
            m_activeSessions[session.instanceId] = session;
        } else {
            m_completedSessions.append(session);
        }
    }
}

void TeslaPlaytimeSync::saveLocalSessions()
{
    QJsonArray sessionsArray;

    // Save active sessions
    for (const auto& session : m_activeSessions) {
        sessionsArray.append(sessionToJson(session));
    }

    // Save completed sessions (limit to last 1000)
    int start = qMax(0, m_completedSessions.size() - 1000);
    for (int i = start; i < m_completedSessions.size(); ++i) {
        sessionsArray.append(sessionToJson(m_completedSessions[i]));
    }

    QJsonObject root;
    root["sessions"] = sessionsArray;
    root["deviceId"] = m_deviceId;
    root["lastUpdated"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODate);

    QJsonDocument doc(root);

    QFile file(m_storagePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
    }
}

QJsonObject TeslaPlaytimeSync::sessionToJson(const PlaytimeSession& session)
{
    QJsonObject obj;
    obj["uuid"] = session.uuid;
    obj["instanceId"] = session.instanceId;
    obj["teslaInstanceId"] = session.teslaInstanceId;
    obj["deviceId"] = session.deviceId;
    obj["startTime"] = session.startTime.toString(Qt::ISODate);
    obj["endTime"] = session.endTime.toString(Qt::ISODate);
    obj["durationMs"] = QJsonValue(static_cast<qlonglong>(session.durationMs));
    obj["state"] = static_cast<int>(session.state);
    obj["synced"] = session.synced;
    obj["syncedAt"] = session.syncedAt.toString(Qt::ISODate);
    return obj;
}

void TeslaPlaytimeSync::submitSessionsToCloud(const QList<PlaytimeSession>& sessions)
{
    // In real implementation, POST to /api/v1/playtime/sessions
    // For now, mark as synced locally
    for (const auto& session : sessions) {
        if (m_sessionMap.contains(session.uuid)) {
            m_sessionMap[session.uuid].synced = true;
            m_sessionMap[session.uuid].syncedAt = QDateTime::currentDateTimeUtc();
            emit sessionSynced(session.uuid);
        }
    }

    // Update completed sessions list
    for (auto& session : m_completedSessions) {
        if (!session.synced) {
            // Check if in submitted list
            for (const auto& submitted : sessions) {
                if (submitted.uuid == session.uuid) {
                    session.synced = true;
                    session.syncedAt = QDateTime::currentDateTimeUtc();
                    emit sessionSynced(session.uuid);
                    break;
                }
            }
        }
    }

    saveLocalSessions();
    m_syncInProgress = false;
    emit syncCompleted(true);
    emit playtimeUpdated(""); // All instances
}

void TeslaPlaytimeSync::mergeCloudSessions(const QList<PlaytimeSession>& cloudSessions)
{
    // Merge cloud sessions with local, deduplicating by UUID
    for (const auto& cloudSession : cloudSessions) {
        if (!m_sessionMap.contains(cloudSession.uuid)) {
            // New session from cloud
            m_sessionMap[cloudSession.uuid] = cloudSession;
            m_completedSessions.append(cloudSession);
        } else {
            // Session exists locally - keep the one with longer duration (or newer end time)
            auto& localSession = m_sessionMap[cloudSession.uuid];
            if (cloudSession.durationMs > localSession.durationMs) {
                localSession = cloudSession;
            }
        }
    }

    saveLocalSessions();
}

void TeslaPlaytimeSync::deduplicateSessions()
{
    // Remove duplicate sessions (same instance, device, start time)
    QMap<QString, PlaytimeSession> uniqueSessions;

    for (const auto& session : m_completedSessions) {
        QString key = QString("%1|%2|%3")
            .arg(session.instanceId)
            .arg(session.deviceId)
            .arg(session.startTime.toString(Qt::ISODate));

        if (!uniqueSessions.contains(key) ||
            session.durationMs > uniqueSessions[key].durationMs) {
            uniqueSessions[key] = session;
        }
    }

    m_completedSessions = uniqueSessions.values();
    saveLocalSessions();
}

void TeslaPlaytimeSync::cleanupOldSessions()
{
    // Keep only last 1000 sessions locally
    if (m_completedSessions.size() > 1000) {
        m_completedSessions = m_completedSessions.mid(m_completedSessions.size() - 1000);
        saveLocalSessions();
    }
}

void TeslaPlaytimeSync::onInstanceLaunched(MinecraftInstance* instance)
{
    startSession(instance);
}

void TeslaPlaytimeSync::onInstanceClosed(MinecraftInstance* instance)
{
    if (instance && m_activeSessions.contains(instance->id())) {
        endSession(m_activeSessions[instance->id()].uuid);
    }
}

void TeslaPlaytimeSync::onSyncTimerTimeout()
{
    syncPlaytime();
}

void TeslaPlaytimeSync::onAuthStateChanged(TeslaAuthManager::AuthState state)
{
    if (state == TeslaAuthManager::AuthState::Authenticated) {
        m_syncTimer->start();
        syncPlaytime();
    } else {
        m_syncTimer->stop();
    }
}