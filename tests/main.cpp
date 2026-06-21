#include <QtTest>

#include "tst_versioninfo.h"
#include "tst_filenode.h"
#include "tst_regioninfo.h"
#include "tst_flipperupdates.h"
#include "tst_dfumemorylayout.h"
#include "tst_factoryinfo.h"

int main(int argc, char *argv[])
{
    int status = 0;

    {
        TestVersionInfo tc;
        status |= QTest::qExec(&tc, argc, argv);
    }

    {
        TestFileNode tc;
        status |= QTest::qExec(&tc, argc, argv);
    }

    {
        TestRegionInfo tc;
        status |= QTest::qExec(&tc, argc, argv);
    }

    {
        TestFlipperUpdates tc;
        status |= QTest::qExec(&tc, argc, argv);
    }

    {
        TestDFUMemoryLayout tc;
        status |= QTest::qExec(&tc, argc, argv);
    }

    {
        TestFactoryInfo tc;
        status |= QTest::qExec(&tc, argc, argv);
    }

    return status;
}
