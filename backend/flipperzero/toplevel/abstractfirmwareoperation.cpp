#include "abstractfirmwareoperation.h"

#include <QDebug>
#include <QLoggingCategory>

#include "flipperzero/devicestate.h"

#include "flipperzero/recoveryinterface.h"
#include "flipperzero/recovery/setbootmodeoperation.h"
#include "flipperzero/recovery/firmwaredownloadoperation.h"
#include "flipperzero/recovery/correctoptionbytesoperation.h"
#include "flipperzero/recovery/wirelessstackdownloadoperation.h"

#include "flipperzero/utilityinterface.h"
#include "flipperzero/utility/restartoperation.h"
#include "flipperzero/utility/assetsdownloadoperation.h"
#include "flipperzero/utility/regionprovisioningoperation.h"

#include "flipperzero/helper/firmwarehelper.h"

using namespace Flipper;
using namespace Zero;

AbstractFirmwareOperation::AbstractFirmwareOperation(RecoveryInterface *recovery, UtilityInterface *utility,
                                                     DeviceState *state, const Updates::VersionInfo &versionInfo,
                                                     QObject *parent):
    AbstractTopLevelOperation(state, parent),
    m_recovery(recovery),
    m_utility(utility),
    m_helper(nullptr),
    m_versionInfo(versionInfo)
{}

void AbstractFirmwareOperation::fetchFirmware()
{
    m_helper = new FirmwareHelper(deviceState(), m_versionInfo, this);

    connect(m_helper, &AbstractOperationHelper::finished, this, [=]() {
        if(m_helper->isError()) {
            finishWithError(m_helper->error(), QStringLiteral("Failed to fetch the files: %1").arg(m_helper->errorString()));
        } else {
            advanceOperationState();
        }
    });
}

void AbstractFirmwareOperation::setBootMode()
{
    registerSubOperation(m_recovery->setRecoveryBootMode());
}

void AbstractFirmwareOperation::downloadRadioFirmware()
{
    auto *file = m_helper->file(FirmwareHelper::FileIndex::RadioFirmware);
    registerSubOperation(m_recovery->downloadWirelessStack(file));
}

void AbstractFirmwareOperation::downloadFirmware()
{
    auto *file = m_helper->file(FirmwareHelper::FileIndex::Firmware);
    registerSubOperation(m_recovery->downloadFirmware(file));
}

void AbstractFirmwareOperation::correctOptionBytes()
{
    auto *file = m_helper->file(FirmwareHelper::FileIndex::OptionBytes);
    registerSubOperation(m_recovery->fixOptionBytes(file));
}

void AbstractFirmwareOperation::downloadAssets()
{
    if(deviceState()->isRecoveryMode()) {
        advanceOperationState();
        return;
    }

    auto *file = m_helper->file(FirmwareHelper::FileIndex::AssetsTgz);
    registerSubOperation(m_utility->downloadAssets(file));
}

void AbstractFirmwareOperation::provisionRegion()
{
    registerSubOperation(m_utility->provisionRegionData());
}

void AbstractFirmwareOperation::restartDevice()
{
    registerSubOperation(m_utility->restartDevice());
}
