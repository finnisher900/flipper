#pragma once

#include <QtTest>
#include "flipperzero/factoryinfo.h"
#include "flipperzero/devicecolor.h"
#include "flipperzero/deviceregion.h"

using namespace Flipper::Zero;

class TestFactoryInfo : public QObject
{
    Q_OBJECT

private slots:
    void invalidSize()
    {
        QByteArray data(16, '\x00');
        FactoryInfo info(data);
        QVERIFY(!info.isValid());
    }

    void unprogrammedData()
    {
        QByteArray data(32, '\xff');
        FactoryInfo info(data);
        QVERIFY(!info.isValid());
    }

    void validV0()
    {
        QByteArray data(32, '\x00');
        data[0] = 7;   // version
        data[1] = 5;   // target
        data[2] = 2;   // body
        data[3] = 1;   // connect
        data[4] = 0x00; data[5] = 0x00; data[6] = 0x01; data[7] = 0x00;
        data[8] = 'F'; data[9] = 'l'; data[10] = 'i'; data[11] = 'p';
        data[12] = 'p'; data[13] = 'e'; data[14] = 'r'; data[15] = '0';

        FactoryInfo info(data);
        QVERIFY(info.isValid());
        QCOMPARE(info.version(), (uint8_t)7);
        QCOMPARE(info.target(), (uint8_t)5);
        QCOMPARE(info.body(), (uint8_t)2);
        QCOMPARE(info.connect(), (uint8_t)1);
        QCOMPARE(info.name(), QStringLiteral("Flipper0"));
        QCOMPARE(info.format(), (uint8_t)0);
        QCOMPARE(info.color(), Color::Unknown);
        QCOMPARE(info.region(), Region::Dev);
    }

    void validV1()
    {
        QByteArray data(32, '\x00');

        // Header: magic(2) + format(1) + reserved(1) + timestamp(4)
        data[0] = '\xbe'; data[1] = '\xba';
        data[2] = 1; // format = 1
        data[3] = 0;
        data[4] = 0x01; data[5] = 0x00; data[6] = 0x00; data[7] = 0x00;

        data[8] = 10;  // version
        data[9] = 7;   // target
        data[10] = 3;  // body
        data[11] = 2;  // connect
        data[12] = 1;  // color (Black)
        data[13] = 2;  // region (USCaAu)
        data[14] = 0;
        data[15] = 0;

        // name at offset 16
        data[16] = 'T'; data[17] = 'e'; data[18] = 's'; data[19] = 't';
        data[20] = 'D'; data[21] = 'e'; data[22] = 'v'; data[23] = '1';

        FactoryInfo info(data);
        QVERIFY(info.isValid());
        QCOMPARE(info.format(), (uint8_t)1);
        QCOMPARE(info.version(), (uint8_t)10);
        QCOMPARE(info.target(), (uint8_t)7);
        QCOMPARE(info.body(), (uint8_t)3);
        QCOMPARE(info.connect(), (uint8_t)2);
        QCOMPARE(info.name(), QStringLiteral("TestDev1"));
        QCOMPARE(info.color(), Color::Black);
        QCOMPARE(info.region(), Region::USCaAu);
    }

    void validV2()
    {
        QByteArray data(32, '\x00');

        data[0] = '\xbe'; data[1] = '\xba';
        data[2] = 2; // format = 2
        data[3] = 0;
        data[4] = 0x01; data[5] = 0x00; data[6] = 0x00; data[7] = 0x00;

        data[8] = 12;  // version
        data[9] = 7;   // target
        data[10] = 4;  // body
        data[11] = 1;  // connect
        data[12] = 0;  // display
        data[13] = 0;  // reserved1
        data[14] = 0;
        data[15] = 0;

        data[16] = 2;  // color (White)
        data[17] = 1;  // region (EuRu)
        data[18] = 0;
        data[19] = 0;
        data[20] = 0;
        data[21] = 0;
        data[22] = 0;
        data[23] = 0;

        // name at offset 24
        data[24] = 'F'; data[25] = 'l'; data[26] = 'i'; data[27] = 'p';
        data[28] = '1'; data[29] = '2'; data[30] = '3'; data[31] = '\0';

        FactoryInfo info(data);
        QVERIFY(info.isValid());
        QCOMPARE(info.format(), (uint8_t)2);
        QCOMPARE(info.version(), (uint8_t)12);
        QCOMPARE(info.target(), (uint8_t)7);
        QCOMPARE(info.color(), Color::White);
        QCOMPARE(info.region(), Region::EuRu);
        QCOMPARE(info.name(), QStringLiteral("Flip123"));
    }

    void invalidName()
    {
        QByteArray data(32, '\x00');
        data[0] = 7; data[1] = 5; data[2] = 2; data[3] = 1;
        data[4] = 0x01; data[5] = 0x00; data[6] = 0x00; data[7] = 0x00;
        data[8] = 'b'; data[9] = 'a'; data[10] = 'd'; data[11] = ' ';
        data[12] = 'n'; data[13] = 'a'; data[14] = 'm'; data[15] = 'e';

        FactoryInfo info(data);
        QVERIFY(!info.isValid());
    }

    void staticSize()
    {
        QCOMPARE(FactoryInfo::size(), (qint64)32);
    }
};
