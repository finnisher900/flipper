#pragma once

#include <QElapsedTimer>

#include "abstractoperation.h"

namespace Flipper {
namespace Zero {

class DeviceState;

class AbstractTopLevelOperation : public AbstractOperation
{
    Q_OBJECT

public:
    AbstractTopLevelOperation(DeviceState *deviceState, QObject *parent = nullptr);
    virtual ~AbstractTopLevelOperation();

    DeviceState *deviceState() const;

    void start() override;

protected:
    void advanceOperationState();
    void registerSubOperation(AbstractOperation *operation);
    virtual void onSubOperationError(AbstractOperation *operation);

    static constexpr qint64 MINIMUM_OPERATION_TIME_MS = 2000;
    void startMinimumOperationTimer();
    void waitMinimumOperationTime();

private slots:
    virtual void nextStateLogic() = 0;

private:
    DeviceState *m_deviceState;
    QElapsedTimer m_elapsed;
};

}
}

