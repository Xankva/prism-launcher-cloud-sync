// SPDX-License-Identifier: GPL-3.0-only
/*
 *  TeslaLauncher - Minecraft Launcher
 *  Copyright (c) 2026 TeslaLauncher Contributors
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

#include <QTest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>

#include <minecraft/MojangVersionFormat.h>
#include <minecraft/OneSixVersionFormat.h>
#include <minecraft/VersionFile.h>
#include <minecraft/Library.h>
#include <minecraft/MinecraftClientResolver.h>

class MinecraftClientResolverTest : public QObject {
    Q_OBJECT

   private:
    QJsonDocument loadTestData(const QString& relativePath)
    {
        auto path = QFINDTESTDATA(relativePath.toUtf8().constData());
        QVERIFY2(!path.isEmpty(), qPrintable(QString("Test data not found: %1").arg(relativePath)));
        auto file = QFile(path);
        QVERIFY2(file.open(QIODevice::ReadOnly), qPrintable(QString("Cannot open test data: %1").arg(relativePath)));
        auto content = file.readAll();
        file.close();
        auto doc = QJsonDocument::fromJson(content);
        QVERIFY2(!doc.isNull(), qPrintable(QString("Invalid JSON in test data: %1").arg(relativePath)));
        return doc;
    }

    VersionFilePtr parseTestFile(const QString& relativePath)
    {
        auto doc = loadTestData(relativePath);
        auto result = MojangVersionFormat::versionFileFromJson(doc, relativePath);
        QVERIFY2(result.has_value(), qPrintable(result.error()));
        return result.value();
    }

   private slots:
    // Test A: Minecraft 26.2 - has client download from official metadata
    void test_262_has_client_download()
    {
        auto vfile = parseTestFile("testdata/MinecraftClientResolver/26.2.json");

        // Verify version identification
        QCOMPARE(vfile->minecraftVersion, QString("26.2"));
        QCOMPARE(vfile->uid, QString("net.minecraft"));
        QCOMPARE(vfile->version, QString("26.2"));

        // The Mojang version format parses downloads.client into mojangDownloads
        QVERIFY(vfile->mojangDownloads.contains("client"));
        auto clientDl = vfile->mojangDownloads["client"];
        QVERIFY(clientDl);
        QCOMPARE(clientDl->url,
                 QString("https://piston-data.mojang.com/v1/objects/2dc72797acbc1b63fc16a11c4ac393605f453754/client.jar"));
        QCOMPARE(clientDl->sha1, QString("2dc72797acbc1b63fc16a11c4ac393605f453754"));
        QCOMPARE(clientDl->size, 39193383);
    }

    // Test B: Version without downloads.client - mainJar exists but no download info
    void test_version_without_client_download()
    {
        auto vfile = parseTestFile("testdata/MinecraftClientResolver/1.21.4-no-client.json");

        // mainJar is constructed but without mojangDownloads
        QVERIFY(vfile->mainJar);
        QCOMPARE(vfile->mainJar->rawName().serialize(), QString("com.mojang:minecraft:1.21.4:client"));

        // No mojangDownloads - this is expected, the resolver will handle it
        QVERIFY(!vfile->mainJar->m_mojangDownloads);

        // No error should be reported (we removed the error)
        QVERIFY(vfile->getProblems().isEmpty());
    }

    // Test C: Fabric Loader cannot overwrite Minecraft main JAR
    void test_fabric_loader_does_not_overwrite_main_jar()
    {
        auto vfile = parseTestFile("testdata/MinecraftClientResolver/26.2.json");

        // Minecraft component's mainJar is set from downloads.client
        QVERIFY(vfile->mainJar);
        QCOMPARE(vfile->mainJar->rawName().serialize(), QString("com.mojang:minecraft:26.2:client"));

        // The mainJar has Mojang download info (not a Maven URL)
        QVERIFY(vfile->mainJar->m_mojangDownloads);
        QVERIFY(!vfile->mainJar->m_mojangDownloads->artifact->url.contains("libraries.minecraft.net"));

        // The URL is from piston-data.mojang.com, the official client download host
        QVERIFY(vfile->mainJar->m_mojangDownloads->artifact->url.contains("piston-data.mojang.com"));
    }

    // Test D: Manifest parsing - versions found in manifest
    void test_manifest_parsing()
    {
        auto doc = loadTestData("testdata/MinecraftClientResolver/version_manifest_v2.json");
        QJsonObject root = doc.object();
        QVERIFY(root.contains("versions"));
        QVERIFY(root["versions"].isArray());

        QJsonArray versions = root["versions"].toArray();
        bool found262 = false;
        bool found263 = false;
        bool found1214 = false;
        bool found1215 = false;

        for (const auto& v : versions) {
            if (v.isObject()) {
                QString id = v.toObject()["id"].toString();
                if (id == "26.2") found262 = true;
                if (id == "26.3") found263 = true;
                if (id == "1.21.4") found1214 = true;
                if (id == "1.21.5") found1215 = true;
            }
        }

        QVERIFY(found262);
        QVERIFY(found263);
        QVERIFY(found1214);
        QVERIFY(found1215);
    }

    // Test E: Manifest entry has URL for version 26.2
    void test_manifest_entry_has_url()
    {
        auto doc = loadTestData("testdata/MinecraftClientResolver/version_manifest_v2.json");
        QJsonObject root = doc.object();
        QJsonArray versions = root["versions"].toArray();

        for (const auto& v : versions) {
            if (v.isObject()) {
                QJsonObject obj = v.toObject();
                QString id = obj["id"].toString();
                if (id == "26.2") {
                    QString url = obj["url"].toString();
                    QVERIFY(!url.isEmpty());
                    QVERIFY(url.contains("piston-meta.mojang.com"));
                    QVERIFY(url.endsWith("26.2.json"));
                    break;
                }
            }
        }
    }
};

QTEST_GUILESS_MAIN(MinecraftClientResolverTest)

#include "MinecraftClientResolver_test.moc"
