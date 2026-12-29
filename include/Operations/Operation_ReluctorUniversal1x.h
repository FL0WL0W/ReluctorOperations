#include "Operations/Binding.h"
#include "Record.h"
#include "ReluctorResult.h"

#ifndef OPERATION_RELUCTORUNIVERSAL1X_H
#define OPERATION_RELUCTORUNIVERSAL1X_H
namespace ReluctorOperations
{
    enum Operation_ReluctorUniversal1xMode : uint8_t {
        BothEdges = 0,
        RisingEdge = 1,
        FallingEdge = 2
    };

    struct Operation_ReluctorUniversal1xConfig
    {
        Operation_ReluctorUniversal1xMode Mode;
        float First;
        // BothEdges has one more trailing float for the falling position.
        bool Valid(size_t bytes) const { return Mode <= FallingEdge && bytes == (Mode == BothEdges ? 12 : 8); }
    };

    class Operation_ReluctorUniversal1x : public OperationArchitecture::ConfiguredOperation<Operation_ReluctorUniversal1xConfig>
    {
    public:
        ReluctorResult Execute(EmbeddedIOOperations::Record<bool> *, EmbeddedIOServices::tick_t);
    };
}
#endif
