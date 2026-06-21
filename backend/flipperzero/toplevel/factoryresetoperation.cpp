#include "factoryresetoperation.h"

#include "flipperzero/devicestate.h"
#include "flipperzero/utilityinterface.h"
#include "flipperzero/utility/factoryresetutiloperation.h"

using namespace Flipper;
using namespace Zero;

FactoryResetOperation::FactoryResetOperation(UtilityInterface *utility, DeviceState *state, QObject *parent):
    AbstractTopLevelOperation(state, parent),
    m_utility(utility)
{}

const QString FactoryResetOperation::description() const
{
    return QStringLiteral("Factory reset (Toplevel) @%1").arg(deviceState()->name());
}

void FactoryResetOperation::nextStateLogic()
{
    if(operationState() == AbstractOperation::Ready) {
        setOperationState(FactoryResetOperation::ResettingDevice);
        resetDevice();

    } else if(operationState() == FactoryResetOperation::ResettingDevice) {
        setOperationState(FactoryResetOperation::Waiting);
        waitMinimumOperationTime();

    } else if(operationState() == FactoryResetOperation::Waiting) {
        finish();
    }
}

void FactoryResetOperation::resetDevice()
{
    startMinimumOperationTimer();
    registerSubOperation(m_utility->factoryReset());
}

