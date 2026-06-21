#pragma once

#include "abstractfirmwareoperation.h"

#include <QUrl>

namespace Flipper {
namespace Zero {

class LegacyUpdateOperation : public AbstractFirmwareOperation
{
    Q_OBJECT

    enum OperationState {
        FetchingFirmware = AbstractOperation::User,
        SavingBackup,
        StartingRecovery,
        SettingBootMode,
        DownloadingRadioFirmware,
        DownloadingFirmware,
        CorrectingOptionBytes,
        ExitingRecovery,
        DownloadingAssets,
        ProvisioningRegion,
        RestoringBackup,
        RestartingDevice
    };

public:
    LegacyUpdateOperation(RecoveryInterface *recovery, UtilityInterface *utility, DeviceState *state, const Updates::VersionInfo &versionInfo, QObject *parent = nullptr);
    const QString description() const override;

private slots:
    void nextStateLogic() override;

private:
    void saveBackup();
    void startRecovery();
    void exitRecovery();
    void restoreBackup();
    void restartDevice();

    void onSubOperationError(AbstractOperation *operation) override;

    bool m_skipBackup;
    QUrl m_backupUrl;
};

}
}
