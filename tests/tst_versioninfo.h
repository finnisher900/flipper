#pragma once

#include <QtTest>
#include "versioninfo.h"

class TestVersionInfo : public QObject
{
    Q_OBJECT

private slots:
    void defaultConstructor()
    {
        VersionInfo v;
        QVERIFY(!v.isValid());
        QVERIFY(!v.isVersionValid());
        QVERIFY(!v.isCommitValid());
        QCOMPARE(v.major(), -1);
        QCOMPARE(v.minor(), -1);
        QCOMPARE(v.sub(), -1);
    }

    void numericConstructor()
    {
        VersionInfo v(1, 2, 3);
        QVERIFY(v.isValid());
        QVERIFY(v.isVersionValid());
        QCOMPARE(v.major(), 1);
        QCOMPARE(v.minor(), 2);
        QCOMPARE(v.sub(), 3);
        QVERIFY(!v.isReleaseCandidate());
    }

    void stringConstructor_validRelease()
    {
        VersionInfo v("1.2.3");
        QVERIFY(v.isValid());
        QCOMPARE(v.major(), 1);
        QCOMPARE(v.minor(), 2);
        QCOMPARE(v.sub(), 3);
        QVERIFY(!v.isReleaseCandidate());
    }

    void stringConstructor_releaseCandidate()
    {
        VersionInfo v("1.0.0-rc5");
        QVERIFY(v.isValid());
        QCOMPARE(v.major(), 1);
        QCOMPARE(v.minor(), 0);
        QCOMPARE(v.sub(), 0);
        QVERIFY(v.isReleaseCandidate());
        QCOMPARE(v.rc(), 5);
    }

    void stringConstructor_rcNoNumber()
    {
        VersionInfo v("2.0.0-rc");
        QVERIFY(v.isValid());
        QVERIFY(v.isReleaseCandidate());
        QCOMPARE(v.rc(), 0);
    }

    void stringConstructor_malformed()
    {
        VersionInfo v("1.2");
        QVERIFY(!v.isVersionValid());
    }

    void stringConstructor_invalidChars()
    {
        VersionInfo v("1.a.3");
        QVERIFY(!v.isVersionValid());
    }

    void withCommit()
    {
        VersionInfo v(1, 0, 0);
        auto v2 = v.withCommit("abc12345");
        QCOMPARE(v2.commit(), QStringLiteral("abc12345"));
        QVERIFY(v2.isCommitValid());
        QVERIFY(v.commit().isEmpty());
    }

    void withBranch()
    {
        VersionInfo v(1, 0, 0);
        auto v2 = v.withBranch("dev");
        QCOMPARE(v2.branch(), QStringLiteral("dev"));
        QVERIFY(v.branch().isEmpty());
    }

    void withRcNumber()
    {
        VersionInfo v(1, 0, 0);
        auto v2 = v.withRcNumber(3);
        QVERIFY(v2.isReleaseCandidate());
        QCOMPARE(v2.rc(), 3);
        QVERIFY(!v.isReleaseCandidate());
    }

    void withDate()
    {
        VersionInfo v(1, 0, 0);
        QDate d(2024, 6, 15);
        auto v2 = v.withDate(d);
        QCOMPARE(v2.date(), d);
        QVERIFY(!v.date().isValid());
    }

    void isValid_invalidDefault()
    {
        VersionInfo v;
        QVERIFY(!v.isValid());
    }

    void isValid_validVersion()
    {
        VersionInfo v(0, 1, 0);
        QVERIFY(v.isValid());
    }

    void isValid_validCommitOnly()
    {
        VersionInfo v;
        auto v2 = v.withCommit("deadbeef");
        QVERIFY(v2.isValid());
        QVERIFY(v2.isDevelopment());
    }

    void isDevelopment()
    {
        VersionInfo v;
        auto dev = v.withCommit("abc123");
        QVERIFY(dev.isDevelopment());

        VersionInfo release(1, 0, 0);
        QVERIFY(!release.isDevelopment());
    }

    void isReleaseCandidate()
    {
        VersionInfo v("1.0.0-rc2");
        QVERIFY(v.isReleaseCandidate());

        VersionInfo v2("1.0.0");
        QVERIFY(!v2.isReleaseCandidate());
    }

    void toString_invalid()
    {
        VersionInfo v;
        QCOMPARE(v.toString(), QStringLiteral("invalid"));
    }

    void toString_development()
    {
        VersionInfo v;
        auto dev = v.withCommit("abc12345");
        QCOMPARE(dev.toString(), QStringLiteral("abc12345"));
    }

    void toString_release()
    {
        VersionInfo v(1, 2, 3);
        QCOMPARE(v.toString(), QStringLiteral("1.2.3"));
    }

    void toString_releaseCandidate()
    {
        // Test rc=0 case (bare -rc suffix)
        VersionInfo v("2.0.0-rc");
        QCOMPARE(v.toString(), QStringLiteral("2.0.0-rc"));
    }

    void operatorGreater_invalidVersions()
    {
        VersionInfo invalid;
        VersionInfo valid(1, 0, 0);
        QVERIFY(!(invalid > valid));
        QVERIFY(!(valid > invalid));
        QVERIFY(!(invalid > invalid));
    }

    void operatorGreater_releaseVersions()
    {
        VersionInfo v1(2, 0, 0);
        VersionInfo v2(1, 0, 0);
        QVERIFY(v1 > v2);
        QVERIFY(!(v2 > v1));

        VersionInfo v3(1, 1, 0);
        VersionInfo v4(1, 0, 0);
        QVERIFY(v3 > v4);

        VersionInfo v5(1, 0, 1);
        VersionInfo v6(1, 0, 0);
        QVERIFY(v5 > v6);
    }

    void operatorGreater_rcVersions()
    {
        VersionInfo rc1("1.0.0-rc1");
        VersionInfo rc2("1.0.0-rc2");
        QVERIFY(rc2 > rc1);
        QVERIFY(!(rc1 > rc2));

        VersionInfo higherRelease(2, 0, 0);
        QVERIFY(higherRelease > rc2);
    }

    void operatorGreater_developmentVersions()
    {
        VersionInfo dev1;
        dev1 = dev1.withCommit("aaa").withDate(QDate(2024, 1, 1));

        VersionInfo dev2;
        dev2 = dev2.withCommit("bbb").withDate(QDate(2024, 6, 1));

        QVERIFY(dev2 > dev1);
    }

    void operatorGreater_mixedTypes()
    {
        VersionInfo dev;
        dev = dev.withCommit("abc").withDate(QDate(2024, 6, 1));

        VersionInfo release(1, 0, 0);
        release = release.withDate(QDate(2024, 1, 1));

        QVERIFY(dev > release);
    }
};
