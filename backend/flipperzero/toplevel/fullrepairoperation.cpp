#include "fullrepairoperation.h"

#include <QDebug>
#include <QLoggingCategory>

#include "flipperzero/devicestate.h"

Q_DECLARE_LOGGING_CATEGORY(CATEGORY_DEFAULT)

using namespace Flipper;
using namespace Zero;

FullRepairOperation::FullRepairOperation(RecoveryInterface *recovery, UtilityInterface *utility, DeviceState *state, const Updates::VersionInfo &versionInfo, QObject *parent):
    AbstractFirmwareOperation(recovery, utility, state, versionInfo, parent)
{}

const QString FullRepairOperation::description() const
{
    return QStringLiteral("Full Repair @%1").arg(deviceState()->name());
}

void FullRepairOperation::nextStateLogic()
{
    if(operationState() == FullRepairOperation::Ready) {
        setOperationState(FullRepairOperation::FetchingFirmware);
        fetchFirmware();

    } else if(operationState() == FullRepairOperation::FetchingFirmware) {
        setOperationState(FullRepairOperation::SettingBootMode);
        setBootMode();

    } else if(operationState() == FullRepairOperation::SettingBootMode) {
        setOperationState(FullRepairOperation::DownloadingRadioFirmware);
        downloadRadioFirmware();

    } else if(operationState() == FullRepairOperation::DownloadingRadioFirmware) {
        setOperationState(FullRepairOperation::DownloadingFirmware);
        downloadFirmware();

    } else if(operationState() == FullRepairOperation::DownloadingFirmware) {
        setOperationState(FullRepairOperation::CorrectingOptionBytes);
        correctOptionBytes();

    } else if(operationState() == FullRepairOperation::CorrectingOptionBytes) {
        setOperationState(FullRepairOperation::DownloadingAssets);
        downloadAssets();

    } else if(operationState() == FullRepairOperation::DownloadingAssets) {
        setOperationState(FullRepairOperation::ProvisioningRegion);
        provisionRegion();

    } else if(operationState() == FullRepairOperation::ProvisioningRegion) {
        setOperationState(FullRepairOperation::RestartingDevice);
        restartDevice();

    } else if(operationState() == FullRepairOperation::RestartingDevice) {
        finish();
    }
}

void FullRepairOperation::onSubOperationError(AbstractOperation *operation)
{
    if(operationState() == DownloadingRadioFirmware) {
        qCInfo(CATEGORY_DEFAULT) << operation->description() << "failed with reason:" << operation->errorString() << "Attempting to install the firmware anyway...";
        advanceOperationState();

    } else {
        AbstractTopLevelOperation::onSubOperationError(operation);
    }
}
