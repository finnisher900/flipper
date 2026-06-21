#pragma once

#include <QtTest>
#include "dfumemorylayout.h"

class TestDFUMemoryLayout : public QObject
{
    Q_OBJECT

private slots:
    void fromStringDescriptor_valid()
    {
        QByteArray desc = "@Internal Flash/0x08000000/128*004Kg";
        auto layout = DFUMemoryLayout::fromStringDescriptor(desc);

        QCOMPARE(layout.name(), QStringLiteral("@Internal Flash"));
        QCOMPARE(layout.address(), (uint32_t)0x08000000);
        QCOMPARE(layout.pageBanks().size(), 1);
        QCOMPARE(layout.pageBanks().first().pageSize, (size_t)(4 * 1024));
        QCOMPARE(layout.pageBanks().first().pageCount, (size_t)128);
        QCOMPARE(layout.pageBanks().first().type, 'g');
    }

    void fromStringDescriptor_multiplePageBanks()
    {
        QByteArray desc = "@Flash/0x08000000/4*016Kg,1*064Kg,3*128Kg";
        auto layout = DFUMemoryLayout::fromStringDescriptor(desc);

        QCOMPARE(layout.name(), QStringLiteral("@Flash"));
        QCOMPARE(layout.address(), (uint32_t)0x08000000);
        QCOMPARE(layout.pageBanks().size(), 3);

        QCOMPARE(layout.pageBanks()[0].pageSize, (size_t)(16 * 1024));
        QCOMPARE(layout.pageBanks()[0].pageCount, (size_t)4);

        QCOMPARE(layout.pageBanks()[1].pageSize, (size_t)(64 * 1024));
        QCOMPARE(layout.pageBanks()[1].pageCount, (size_t)1);

        QCOMPARE(layout.pageBanks()[2].pageSize, (size_t)(128 * 1024));
        QCOMPARE(layout.pageBanks()[2].pageCount, (size_t)3);
    }

    void fromStringDescriptor_badSyntax()
    {
        QByteArray desc = "invalid descriptor";
        auto layout = DFUMemoryLayout::fromStringDescriptor(desc);
        QVERIFY(layout.pageBanks().isEmpty());
    }

    void pageAddresses_simple()
    {
        QByteArray desc = "@Internal Flash/0x08000000/4*004Kg";
        auto layout = DFUMemoryLayout::fromStringDescriptor(desc);

        auto addrs = layout.pageAddresses(0x08000000, 0x08004000);
        QVERIFY(!addrs.isEmpty());
        QCOMPARE(addrs.first(), (uint32_t)0x08000000);
        QCOMPARE(addrs.last(), (uint32_t)0x08003000);
    }

    void pageAddresses_startBelowBase()
    {
        QByteArray desc = "@Internal Flash/0x08000000/4*004Kg";
        auto layout = DFUMemoryLayout::fromStringDescriptor(desc);

        auto addrs = layout.pageAddresses(0x07000000, 0x08004000);
        QVERIFY(addrs.isEmpty());
    }

    void pageAddresses_startGreaterThanEnd()
    {
        QByteArray desc = "@Internal Flash/0x08000000/4*004Kg";
        auto layout = DFUMemoryLayout::fromStringDescriptor(desc);

        auto addrs = layout.pageAddresses(0x08004000, 0x08000000);
        QVERIFY(addrs.isEmpty());
    }

    void pageAddresses_emptyBanks()
    {
        QByteArray desc = "invalid";
        auto layout = DFUMemoryLayout::fromStringDescriptor(desc);

        auto addrs = layout.pageAddresses(0x08000000, 0x08004000);
        QVERIFY(addrs.isEmpty());
    }

    void pageAddresses_multiplePageBanks()
    {
        QByteArray desc = "@Flash/0x08000000/2*004Kg,1*008Kg";
        auto layout = DFUMemoryLayout::fromStringDescriptor(desc);

        auto addrs = layout.pageAddresses(0x08000000, 0x08004000);
        QCOMPARE(addrs.size(), 3);
        QCOMPARE(addrs[0], (uint32_t)0x08000000);
        QCOMPARE(addrs[1], (uint32_t)0x08001000);
        QCOMPARE(addrs[2], (uint32_t)0x08002000);
    }
};
