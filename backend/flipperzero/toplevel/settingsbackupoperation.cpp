#include "settingsbackupoperation.h"

#include <QUrl>

#include "flipperzero/devicestate.h"

#include "flipperzero/utilityinterface.h"
#include "flipperzero/utility/userbackupoperation.h"

using namespace Flipper;
using namespace Zero;

SettingsBackupOperation::SettingsBackupOperation(UtilityInterface *utility, DeviceState *state, const QUrl &backupUrl, QObject *parent):
    AbstractTopLevelOperation(state, parent),
    m_utility(utility),
    m_backupUrl(backupUrl)
{}

const QString SettingsBackupOperation::description() const
{
    return QStringLiteral("Backup Internal storage @%1").arg(deviceState()->name());
}

void SettingsBackupOperation::nextStateLogic()
{
    if(operationState() == AbstractOperation::Ready) {
        setOperationState(SettingsBackupOperation::SavingBackup);
        saveBackup();

    } else if(operationState() == SettingsBackupOperation::SavingBackup) {
        setOperationState(SettingsBackupOperation::Waiting);
        waitMinimumOperationTime();

    } else if(operationState() == SettingsBackupOperation::Waiting) {
        finish();
    }
}

void SettingsBackupOperation::saveBackup()
{
    startMinimumOperationTimer();
    registerSubOperation(m_utility->backupInternalStorage(m_backupUrl));
}

void SettingsBackupOperation::onSubOperationError(AbstractOperation *operation)
{
    finishWithError(operation->error(), operation->errorString());
}
