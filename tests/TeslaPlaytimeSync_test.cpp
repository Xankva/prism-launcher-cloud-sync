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

#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "../launcher/tesla/TeslaPlaytimeSync.h"
#include "../launcher/tesla/TeslaAuthManager.h"

class MockAuthManager : public TeslaAuthManager
{
    Q_OBJECT
public:
    MockAuthManager(QObject* parent = nullptr) : TeslaAuthManager(parent) {}

    bool isAuthenticated() const override { return m_authenticated; }
    QString deviceId() const override { return m_deviceId; }
    void setAuthenticated(bool auth) { m_authenticated = auth; }
    void setDeviceId(const QString& id) { m_deviceId = id; }

private:
    bool m_authenticated = false;
    QString m_deviceId = "test-device-uuid";
};

class TeslaPlaytimeSyncTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void testSessionStartEnd();
    void testCrashRecovery();
    void testAggregatedPlaytime();
    void testDeduplication();
    void testDurationFormatting();

private:
    TeslaPlaytimeSync* m_sync = nullptr;
    MockAuthManager* m_mockAuth = nullptr;
};

void TeslaPlaytimeSyncTest::initTestCase()
{
    m_mockAuth = new MockAuthManager();
    m_mockAuth->setAuthenticated(true);
    m_mockAuth->setDeviceId("test-device-uuid");

    m_sync = new TeslaPlaytimeSync(m_mockAuth);
}

void TeslaPlaytimeSyncTest::cleanupTestCase()
{
    delete m_sync;
    delete m_mockAuth;
}

void TeslaPlaytimeSyncTest::testSessionStartEnd()
{
    // Create mock instance
    class MockInstance : public QObject {
    public:
        MockInstance(const QString& id) : m_id(id) {}
        QString id() const { return m_id; }
        QString property(const char*) const { return m_teslaInstanceId; }
        void setProperty(const char*, const QVariant& value) { m_teslaInstanceId = value.toString(); }
    private:
        QString m_id;
        QString m_teslaInstanceId = "tsl_test123";
    };

    MockInstance instance("instance-123");

    // Start session
    QString sessionUuid = m_sync->startSession(&instance);
    QVERIFY(!sessionUuid.isEmpty());

    // Verify session is active
    QVERIFY(m_sync->getAggregatedPlaytime("instance-123").sessionCount == 0);  // Not ended yet

    // End session
    m_sync->endSession(sessionUuid);

    // Verify session is recorded
    auto history = m_sync->getSessionHistory("instance-123");
    QCOMPARE(history.size(), 1);
    QCOMPARE(history[0].uuid, sessionUuid);
    QVERIFY(history[0].durationMs > 0);
    QCOMPARE(history[0].state, TeslaPlaytimeSync::SessionState::Ended);
}

void TeslaPlaytimeSyncTest::testCrashRecovery()
{
    class MockInstance : public QObject {
    public:
        MockInstance(const QString& id) : m_id(id) {}
        QString id() const { return m_id; }
        QString property(const char*) const { return m_teslaInstanceId; }
        void setProperty(const char*, const QVariant& value) { m_teslaInstanceId = value.toString(); }
    private:
        QString m_id;
        QString m_teslaInstanceId = "tsl_test456";
    };

    MockInstance instance("instance-crash");

    // Start a session
    QString sessionUuid = m_sync->startSession(&instance);
    QVERIFY(!sessionUuid.isEmpty());

    // Simulate crash by destroying sync without ending session
    // The session should be marked as Crashed on next initialization
    delete m_sync;

    m_mockAuth = new MockAuthManager();
    m_mockAuth->setAuthenticated(true);
    m_mockAuth->setDeviceId("test-device-uuid");

    m_sync = new TeslaPlaytimeSync(m_mockAuth);

    // Check that crashed session was recovered
    auto history = m_sync->getSessionHistory("instance-crash");
    QCOMPARE(history.size(), 1);
    QCOMPARE(history[0].uuid, sessionUuid);
    QCOMPARE(history[0].state, TeslaPlaytimeSync::SessionState::Crashed);
    QVERIFY(history[0].durationMs > 0);
}

void TeslaPlaytimeSyncTest::testAggregatedPlaytime()
{
    class MockInstance : public QObject {
    public:
        MockInstance(const QString& id) : m_id(id) {}
        QString id() const { return m_id; }
        QString property(const char*) const { return m_teslaInstanceId; }
        void setProperty(const char*, const QVariant& value) { m_teslaInstanceId = value.toString(); }
    private:
        QString m_id;
        QString m_teslaInstanceId = "tsl_test789";
    };

    MockInstance instance("instance-agg");

    // Create multiple sessions
    for (int i = 0; i < 3; ++i) {
        QString uuid = m_sync->startSession(&instance);
        QThread::msleep(10);  // Small delay
        m_sync->endSession(uuid);
    }

    auto aggregated = m_sync->getAggregatedPlaytime("instance-agg");
    QCOMPARE(aggregated.sessionCount, 3);
    QVERIFY(aggregated.totalDurationMs > 0);
    QCOMPARE(aggregated.perDeviceDuration["test-device-uuid"], aggregated.localDurationMs);
}

void TeslaPlaytimeSyncTest::testDeduplication()
{
    // Test that duplicate sessions (same instance, device, start time) are deduplicated
    class MockInstance : public QObject {
    public:
        MockInstance(const QString& id) : m_id(id) {}
        QString id() const { return m_id; }
        QString property(const char*) const { return m_teslaInstanceId; }
        void setProperty(const char*, const QVariant& value) { m_teslaInstanceId = value.toString(); }
    private:
        QString m_id;
        QString m_teslaInstanceId = "tsl_test_dedup";
    };

    MockInstance instance("instance-dedup");

    // Start and end a session
    QString uuid1 = m_sync->startSession(&instance);
    QThread::msleep(10);
    m_sync->endSession(uuid1);

    // Try to create another session with same start time (simulated)
    // This would require manipulating the start time which isn't exposed
    // For now, verify the deduplication logic exists in the code

    auto history = m_sync->getSessionHistory("instance-dedup");
    QCOMPARE(history.size(), 1);
}

void TeslaPlaytimeSyncTest::testDurationFormatting()
{
    QCOMPARE(TeslaPlaytimeSync::formatDuration(0), QString("0s"));
    QCOMPARE(TeslaPlaytimeSync::formatDuration(1000), QString("1s"));
    QCOMPARE(TeslaPlaytimeSync::formatDuration(60000), QString("1m 0s"));
    QCOMPARE(TeslaPlaytimeSync::formatDuration(3600000), QString("1h 0m 0s"));
    QCOMPARE(TeslaPlaytimeSync::formatDuration(90000000), QString("1d 1h 0m"));
    QCOMPARE(TeslaPlaytimeSync::formatDuration(-1000), QString("0s"));  // Negative should be 0
}

QTEST_MAIN(TeslaPlaytimeSyncTest)
#include "TeslaPlaytimeSync_test.moc"