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

        bool Validate(size_t size) const
        {
            return size == sizeof(*this) && NumberOfTeeth > NumberOfTeethMissing + 1;
        }
    };

    class Operation_ReluctorUniversalMissingTeeth
    {
    public:
        const Operation_ReluctorUniversalMissingTeethConfig &_config;

        explicit Operation_ReluctorUniversalMissingTeeth(const Operation_ReluctorUniversalMissingTeethConfig &config) : _config(config) { }

    private:
        EmbeddedIOOperations::frameindex_t _lastFirstTooth = 0;
    public:
        ReluctorResult Execute(EmbeddedIOOperations::Record<bool> *, EmbeddedIOServices::tick_t);
    };
}
#endif
