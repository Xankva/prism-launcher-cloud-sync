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

#include "TeslaDevice.h"
#include <QJsonObject>
#include <QDateTime>

TeslaDevice::TeslaDevice(QObject* parent)
    : QObject(parent)
{
}

QJsonObject TeslaDevice::toJson() const
{
    QJsonObject json;
    json["id"] = m_id;
    json["uuid"] = m_uuid;
    json["name"] = m_name;
    json["platform"] = m_platform;
    json["launcherVersion"] = m_launcherVersion;
    json["status"] = statusToString(m_status);
    json["lastSync"] = m_lastSync.toString(Qt::ISODate);
    json["lastActive"] = m_lastActive.toString(Qt::ISODate);
    json["pushToken"] = m_pushToken;
    json["createdAt"] = m_createdAt.toString(Qt::ISODate);
    json["updatedAt"] = m_updatedAt.toString(Qt::ISODate);
    return json;
}

std::shared_ptr<TeslaDevice> TeslaDevice::fromJson(const QJsonObject& json)
{
    auto device = std::make_shared<TeslaDevice>();
    device->setId(json["id"].toString());
    device->setUuid(json["uuid"].toString());
    device->setName(json["name"].toString());
    device->setPlatform(json["platform"].toString());
    device->setLauncherVersion(json["launcherVersion"].toString());
    device->setStatus(statusFromString(json["status"].toString()));

    QDateTime lastSync = QDateTime::fromString(json["lastSync"].toString(), Qt::ISODate);
    if (lastSync.isValid()) {
        device->setLastSync(lastSync);
    }

    QDateTime lastActive = QDateTime::fromString(json["lastActive"].toString(), Qt::ISODate);
    if (lastActive.isValid()) {
        device->setLastActive(lastActive);
    }

    device->setPushToken(json["pushToken"].toString());

    QDateTime createdAt = QDateTime::fromString(json["createdAt"].toString(), Qt::ISODate);
    if (createdAt.isValid()) {
        device->setCreatedAt(createdAt);
    }

    QDateTime updatedAt = QDateTime::fromString(json["updatedAt"].toString(), Qt::ISODate);
    if (updatedAt.isValid()) {
        device->setUpdatedAt(updatedAt);
    }

    return device;
}

QString TeslaDevice::statusToString(Status status)
{
    switch (status) {
        case Status::Online: return "online";
        case Status::Offline: return "offline";
        case Status::Revoked: return "revoked";
    }
    return "offline";
}

TeslaDevice::Status TeslaDevice::statusFromString(const QString& str)
{
    QString lower = str.toLower();
    if (lower == "online") return Status::Online;
    if (lower == "offline") return Status::Offline;
    if (lower == "revoked") return Status::Revoked;
    return Status::Offline;
}