#include "Operations/Binding.h"
#include "Record.h"
#include "ReluctorResult.h"

#ifndef OPERATION_RELUCTORUNIVERSALMISSINGTEETH_H
#define OPERATION_RELUCTORUNIVERSALMISSINGTEETH_H
namespace ReluctorOperations
{
    struct Operation_ReluctorUniversalMissingTeethConfig
    {
        position_t FirstToothPosition;
        position_t ToothWidth;
        uint8_t NumberOfTeeth;
        uint8_t NumberOfTeethMissing;
        uint16_t Reserved;
        bool Valid(size_t bytes) const
        {
            return bytes == sizeof(*this) && NumberOfTeeth > NumberOfTeethMissing + 1;
        }
    };

    class Operation_ReluctorUniversalMissingTeeth : public OperationArchitecture::ConfiguredOperation<Operation_ReluctorUniversalMissingTeethConfig>
    {
    private:
        EmbeddedIOOperations::frameindex_t _lastFirstTooth = 0;
    public:
        ReluctorResult Execute(EmbeddedIOOperations::Record<bool> *, EmbeddedIOServices::tick_t);
    };
}
#endif
