#pragma once

#include <QtTest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "flipperupdates.h"

class TestFlipperUpdates : public QObject
{
    Q_OBJECT

private slots:
    void fileInfo_defaultConstructor()
    {
        Flipper::Updates::FileInfo fi;
        QVERIFY(!fi.isValid());
        QVERIFY(fi.target().isEmpty());
        QVERIFY(fi.type().isEmpty());
        QVERIFY(fi.url().isEmpty());
    }

    void fileInfo_validJson()
    {
        QJsonObject obj;
        obj["target"] = "f7";
        obj["type"] = "update_tgz";
        obj["url"] = "https://example.com/fw.tgz";
        obj["sha256"] = "abcdef1234567890";

        QJsonValue val(obj);
        Flipper::Updates::FileInfo fi(val);
        QVERIFY(fi.isValid());
        QCOMPARE(fi.target(), QStringLiteral("f7"));
        QCOMPARE(fi.type(), QStringLiteral("update_tgz"));
        QCOMPARE(fi.url(), QStringLiteral("https://example.com/fw.tgz"));
        QCOMPARE(fi.sha256(), QByteArray("abcdef1234567890"));
    }

    void fileInfo_invalidJson()
    {
        bool caught = false;
        try {
            QJsonValue badVal("not an object");
            Flipper::Updates::FileInfo fi(badVal);
        } catch (const std::runtime_error &) {
            caught = true;
        }
        QVERIFY(caught);
    }

    void fileInfo_missingFields()
    {
        QJsonObject obj;
        obj["target"] = "f7";

        bool caught = false;
        try {
            QJsonValue val(obj);
            Flipper::Updates::FileInfo fi(val);
        } catch (const std::runtime_error &) {
            caught = true;
        }
        QVERIFY(caught);
    }

    void versionInfo_toNumericValue()
    {
        QCOMPARE(Flipper::Updates::VersionInfo::toNumericValue("1.2.3"), (qint64)1002003);
        QCOMPARE(Flipper::Updates::VersionInfo::toNumericValue("0.0.1"), (qint64)1);
        QCOMPARE(Flipper::Updates::VersionInfo::toNumericValue("10.20.30"), (qint64)10020030);
        QCOMPARE(Flipper::Updates::VersionInfo::toNumericValue("1.0.0-rc5"), (qint64)1000000);
    }

    void versionInfo_compare()
    {
        QVERIFY(Flipper::Updates::VersionInfo::compare("2.0.0", "1.0.0") > 0);
        QVERIFY(Flipper::Updates::VersionInfo::compare("1.0.0", "2.0.0") < 0);
        QCOMPARE(Flipper::Updates::VersionInfo::compare("1.0.0", "1.0.0"), (qint64)0);
        QVERIFY(Flipper::Updates::VersionInfo::compare("1.1.0", "1.0.0") > 0);
        QVERIFY(Flipper::Updates::VersionInfo::compare("1.0.1", "1.0.0") > 0);
    }

    void versionInfo_validJson()
    {
        QJsonObject fileObj;
        fileObj["target"] = "f7";
        fileObj["type"] = "update_tgz";
        fileObj["url"] = "https://example.com/fw.tgz";
        fileObj["sha256"] = "abc123";

        QJsonArray filesArray;
        filesArray.append(fileObj);

        QJsonObject obj;
        obj["version"] = "1.2.3";
        obj["changelog"] = "Bug fixes";
        obj["timestamp"] = 1700000000;
        obj["files"] = filesArray;

        QJsonValue val(obj);
        Flipper::Updates::VersionInfo vi(val);
        QCOMPARE(vi.number(), QStringLiteral("1.2.3"));
        QCOMPARE(vi.changelog(), QStringLiteral("Bug fixes"));
        QVERIFY(vi.date().isValid());
        QCOMPARE(vi.files().size(), 1);
    }

    void versionInfo_invalidJson()
    {
        bool caught = false;
        try {
            QJsonValue badVal("not an object");
            Flipper::Updates::VersionInfo vi(badVal);
        } catch (const std::runtime_error &) {
            caught = true;
        }
        QVERIFY(caught);
    }

    void versionInfo_fileInfo_lookup()
    {
        QJsonObject fileObj1;
        fileObj1["target"] = "f7";
        fileObj1["type"] = "update_tgz";
        fileObj1["url"] = "https://example.com/f7.tgz";
        fileObj1["sha256"] = "abc";

        QJsonObject fileObj2;
        fileObj2["target"] = "f18";
        fileObj2["type"] = "core2_firmware_tgz";
        fileObj2["url"] = "https://example.com/f18.tgz";
        fileObj2["sha256"] = "def";

        QJsonArray filesArray;
        filesArray.append(fileObj1);
        filesArray.append(fileObj2);

        QJsonObject obj;
        obj["version"] = "1.0.0";
        obj["changelog"] = "";
        obj["timestamp"] = 1700000000;
        obj["files"] = filesArray;

        QJsonValue val(obj);
        Flipper::Updates::VersionInfo vi(val);

        auto found = vi.fileInfo("update_tgz", "f7");
        QVERIFY(found.isValid());
        QCOMPARE(found.url(), QStringLiteral("https://example.com/f7.tgz"));

        auto notFound = vi.fileInfo("nonexistent", "f7");
        QVERIFY(!notFound.isValid());
    }

    void channelInfo_validJson()
    {
        QJsonObject fileObj;
        fileObj["target"] = "f7";
        fileObj["type"] = "update_tgz";
        fileObj["url"] = "https://example.com/fw.tgz";
        fileObj["sha256"] = "abc";

        QJsonArray filesArray;
        filesArray.append(fileObj);

        QJsonObject ver1;
        ver1["version"] = "1.0.0";
        ver1["changelog"] = "Initial";
        ver1["timestamp"] = 1700000000;
        ver1["files"] = filesArray;

        QJsonObject ver2;
        ver2["version"] = "2.0.0";
        ver2["changelog"] = "Major";
        ver2["timestamp"] = 1700100000;
        ver2["files"] = filesArray;

        QJsonArray versionsArray;
        versionsArray.append(ver1);
        versionsArray.append(ver2);

        QJsonObject obj;
        obj["id"] = "release";
        obj["title"] = "Release Channel";
        obj["description"] = "Stable releases";
        obj["versions"] = versionsArray;

        QJsonValue val(obj);
        Flipper::Updates::ChannelInfo ci(val);
        QCOMPARE(ci.name(), QStringLiteral("release"));
        QCOMPARE(ci.title(), QStringLiteral("Release Channel"));
        QCOMPARE(ci.description(), QStringLiteral("Stable releases"));
        QCOMPARE(ci.versions().size(), 2);
        QCOMPARE(ci.latestVersion().number(), QStringLiteral("2.0.0"));
    }

    void channelInfo_invalidJson()
    {
        bool caught = false;
        try {
            QJsonValue badVal("not an object");
            Flipper::Updates::ChannelInfo ci(badVal);
        } catch (const std::runtime_error &) {
            caught = true;
        }
        QVERIFY(caught);
    }

    void channelInfo_sortedVersions()
    {
        QJsonObject fileObj;
        fileObj["target"] = "f7";
        fileObj["type"] = "update_tgz";
        fileObj["url"] = "https://example.com/fw.tgz";
        fileObj["sha256"] = "abc";

        QJsonArray filesArray;
        filesArray.append(fileObj);

        QJsonObject ver1;
        ver1["version"] = "1.0.0";
        ver1["changelog"] = "";
        ver1["timestamp"] = 1700000000;
        ver1["files"] = filesArray;

        QJsonObject ver2;
        ver2["version"] = "3.0.0";
        ver2["changelog"] = "";
        ver2["timestamp"] = 1700200000;
        ver2["files"] = filesArray;

        QJsonObject ver3;
        ver3["version"] = "2.0.0";
        ver3["changelog"] = "";
        ver3["timestamp"] = 1700100000;
        ver3["files"] = filesArray;

        QJsonArray versionsArray;
        versionsArray.append(ver1);
        versionsArray.append(ver3);
        versionsArray.append(ver2);

        QJsonObject obj;
        obj["id"] = "release";
        obj["title"] = "Release";
        obj["description"] = "";
        obj["versions"] = versionsArray;

        QJsonValue val(obj);
        Flipper::Updates::ChannelInfo ci(val);
        QCOMPARE(ci.latestVersion().number(), QStringLiteral("3.0.0"));
        QCOMPARE(ci.versions().first().number(), QStringLiteral("3.0.0"));
        QCOMPARE(ci.versions().last().number(), QStringLiteral("1.0.0"));
    }
};
