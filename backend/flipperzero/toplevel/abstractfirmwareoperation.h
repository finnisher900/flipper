#pragma once

#include "abstracttopleveloperation.h"
#include "flipperupdates.h"

namespace Flipper {
namespace Zero {

class FirmwareHelper;
class UtilityInterface;
class RecoveryInterface;

class AbstractFirmwareOperation : public AbstractTopLevelOperation
{
    Q_OBJECT

public:
    AbstractFirmwareOperation(RecoveryInterface *recovery, UtilityInterface *utility, DeviceState *state,
                              const Updates::VersionInfo &versionInfo, QObject *parent = nullptr);

protected:
    void fetchFirmware();
    void setBootMode();
    void downloadRadioFirmware();
    void downloadFirmware();
    void correctOptionBytes();
    void downloadAssets();
    void provisionRegion();
    void restartDevice();

    RecoveryInterface *m_recovery;
    UtilityInterface *m_utility;
    FirmwareHelper *m_helper;
    Updates::VersionInfo m_versionInfo;
};

}
}
