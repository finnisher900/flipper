#pragma once

#include "abstracttopleveloperation.h"

#include <QUrl>

namespace Flipper {
namespace Zero {

class UtilityInterface;

class SettingsBackupOperation : public AbstractTopLevelOperation
{
    Q_OBJECT

    enum OperationState {
        SavingBackup = AbstractOperation::User,
        Waiting
    };

public:
    SettingsBackupOperation(UtilityInterface *utility, DeviceState *state, const QUrl &backupUrl, QObject *parent = nullptr);
    const QString description() const override;

private slots:
    void nextStateLogic() override;

private:
    void saveBackup();

    void onSubOperationError(AbstractOperation *operation) override;

    UtilityInterface *m_utility;
    QUrl m_backupUrl;
};

}
}

