#pragma once

#include <QtTest>
#include "regioninfo.h"

class TestRegionInfo : public QObject
{
    Q_OBJECT

private slots:
    void defaultConstructor()
    {
        RegionInfo info;
        QVERIFY(!info.isValid());
    }

    void invalidJson()
    {
        RegionInfo info("not valid json");
        QVERIFY(!info.isValid());
    }

    void notAnObject()
    {
        RegionInfo info("[1, 2, 3]");
        QVERIFY(!info.isValid());
    }

    void errorResponse()
    {
        QByteArray json = R"({
            "error": {
                "code": 404,
                "text": "Region not found"
            }
        })";

        RegionInfo info(json);
        QVERIFY(info.isValid());
        QVERIFY(info.isError());
        QCOMPARE(info.errorCode(), 404);
        QCOMPARE(info.errorString(), QStringLiteral("Region not found"));
    }

    void successResponse()
    {
        QByteArray json = R"({
            "success": {
                "bands": {
                    "band1": {
                        "start": 433050000,
                        "end": 434790000,
                        "max_power": 12,
                        "duty_cycle": 50
                    },
                    "band2": {
                        "start": 868000000,
                        "end": 868600000,
                        "max_power": 14,
                        "duty_cycle": 100
                    }
                },
                "countries": {
                    "US": ["band1", "band2"],
                    "EU": ["band2"]
                },
                "country": "US",
                "default": ["band1"]
            }
        })";

        RegionInfo info(json);
        QVERIFY(info.isValid());
        QVERIFY(!info.isError());
        QVERIFY(info.hasCountryCode());
        QCOMPARE(info.detectedCountry(), QByteArray("US"));
        QCOMPARE(info.defaultBandKeys().size(), 1);
        QCOMPARE(info.defaultBandKeys().first(), QByteArray("band1"));
    }

    void errorResponse_allFields()
    {
        QByteArray json = R"({
            "error": {
                "code": 500,
                "text": "Internal server error"
            }
        })";

        RegionInfo info(json);
        QVERIFY(info.isValid());
        QVERIFY(info.isError());
        QCOMPARE(info.errorCode(), 500);
        QCOMPARE(info.errorString(), QStringLiteral("Internal server error"));
    }

    void countryBandKeys_knownCountry()
    {
        QByteArray json = R"({
            "success": {
                "bands": {
                    "band1": { "start": 433050000, "end": 434790000, "max_power": 12, "duty_cycle": 50 },
                    "band2": { "start": 868000000, "end": 868600000, "max_power": 14, "duty_cycle": 100 }
                },
                "countries": {
                    "US": ["band1", "band2"],
                    "EU": ["band2"]
                },
                "country": "US",
                "default": ["band1"]
            }
        })";

        RegionInfo info(json);
        QVERIFY(info.isValid());

        auto usKeys = info.countryBandKeys("US");
        QCOMPARE(usKeys.size(), 2);

        auto euKeys = info.countryBandKeys("EU");
        QCOMPARE(euKeys.size(), 1);
        QCOMPARE(euKeys.first(), QByteArray("band2"));
    }

    void countryBandKeys_unknownCountry()
    {
        QByteArray json = R"({
            "success": {
                "bands": {
                    "band1": { "start": 433050000, "end": 434790000, "max_power": 12, "duty_cycle": 50 }
                },
                "countries": {
                    "US": ["band1"]
                },
                "country": "US",
                "default": ["band1"]
            }
        })";

        RegionInfo info(json);
        QVERIFY(info.isValid());

        auto unknownKeys = info.countryBandKeys("XX");
        QCOMPARE(unknownKeys, info.defaultBandKeys());
    }

    void bandsByKeys()
    {
        QByteArray json = R"({
            "success": {
                "bands": {
                    "band1": { "start": 433050000, "end": 434790000, "max_power": 12, "duty_cycle": 50 }
                },
                "countries": {
                    "US": ["band1"]
                },
                "country": "US",
                "default": ["band1"]
            }
        })";

        RegionInfo info(json);
        QVERIFY(info.isValid());

        auto bands = info.bandsByKeys({"band1"});
        QCOMPARE(bands.size(), 1);
        QCOMPARE(bands.first().start, (uint32_t)433050000);
        QCOMPARE(bands.first().end, (uint32_t)434790000);
        QCOMPARE(bands.first().powerLimit, 12);
        QCOMPARE(bands.first().dutyCycle, (uint32_t)50);
    }

    void bandsByCountry()
    {
        QByteArray json = R"({
            "success": {
                "bands": {
                    "band1": { "start": 433050000, "end": 434790000, "max_power": 12, "duty_cycle": 50 },
                    "band2": { "start": 868000000, "end": 868600000, "max_power": 14, "duty_cycle": 100 }
                },
                "countries": {
                    "US": ["band1", "band2"]
                },
                "country": "US",
                "default": ["band1"]
            }
        })";

        RegionInfo info(json);
        QVERIFY(info.isValid());

        auto bands = info.bandsByCountry("US");
        QCOMPARE(bands.size(), 2);
    }

    void nullCountry()
    {
        QByteArray json = R"({
            "success": {
                "bands": {
                    "band1": { "start": 433050000, "end": 434790000, "max_power": 12, "duty_cycle": 50 }
                },
                "countries": {
                    "US": ["band1"]
                },
                "country": null,
                "default": ["band1"]
            }
        })";

        RegionInfo info(json);
        QVERIFY(info.isValid());
        QVERIFY(!info.hasCountryCode());
    }
};
