#pragma once

#include "abstractfirmwareoperation.h"

namespace Flipper {
namespace Zero {

class FullRepairOperation : public AbstractFirmwareOperation
{
    Q_OBJECT

    enum OperationState {
        FetchingFirmware = AbstractOperation::User,
        SettingBootMode,
        DownloadingRadioFirmware,
        DownloadingFirmware,
        CorrectingOptionBytes,
        DownloadingAssets,
        ProvisioningRegion,
        RestartingDevice
    };

public:
    FullRepairOperation(RecoveryInterface *recovery, UtilityInterface *utility, DeviceState *state, const Updates::VersionInfo &versionInfo, QObject *parent = nullptr);
    const QString description() const override;

private slots:
    void nextStateLogic() override;

private:
    void onSubOperationError(AbstractOperation *operation) override;
};

}
}
