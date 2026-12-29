#pragma once

#include "Operations/Binding.h"
#include "Operations/Operation_ReluctorGM24x.h"
#include "Operations/Operation_ReluctorUniversal1x.h"
#include "Operations/Operation_ReluctorUniversalMissingTeeth.h"

namespace ReluctorOperations
{
    inline constexpr auto ReluctorOperationsTable = OperationArchitecture::MakeOperations(
        OperationArchitecture::Bind<Operation_ReluctorGM24x>(30001),
        OperationArchitecture::Bind<Operation_ReluctorUniversal1x>(30002),
        OperationArchitecture::Bind<Operation_ReluctorUniversalMissingTeeth>(30003)
    );
}
