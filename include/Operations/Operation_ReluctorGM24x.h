#include "Operations/Binding.h"
#include "Record.h"
#include "ReluctorResult.h"

#ifndef OPERATION_RELUCTORGM24X_H
#define OPERATION_RELUCTORGM24X_H
namespace ReluctorOperations
{
	class Operation_ReluctorGM24x
	{
	public:
		ReluctorResult Execute(EmbeddedIOOperations::Record<bool> *, EmbeddedIOServices::tick_t);
	};
}
#endif
