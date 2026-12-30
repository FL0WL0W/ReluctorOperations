#include "Operations/Operation_ReluctorUniversal1x.h"

using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

#ifdef OPERATION_RELUCTORUNIVERSAL1X_H
namespace ReluctorOperations
{

	ReluctorResult Operation_ReluctorUniversal1x::Execute(Record<bool> *record, tick_t tick)
	{
		const auto &config = Configuration();
        const auto mode = config.Mode;
        const float rising = mode == FallingEdge ? 0 : config.First;
        const float falling = mode == BothEdges ? *reinterpret_cast<const float *>(&config + 1)
                                                : mode == FallingEdge ? config.First : 0;
        alignas(4) ReluctorResult ret;
		ret.CalculatedTick = tick;
		ret.Synced = false;
		frameindex_t last = record->Last;
		if(!record->Frames[last].Valid)
			return ret;
		const frameindex_t startingLast = last;
		while(ITimerService::TickLessThanTick(ret.CalculatedTick, record->Frames[last].Tick))
		{
			last = Record<bool>::Subtract(last, 1, record->Length);
			if(!record->Frames[last].Valid)
				return ret;
			if(startingLast == last)
				return ret;
		}

		frameindex_t lastMinus1 = Record<bool>::Subtract(last, 1, record->Length);
		frameindex_t lastMinus2 = Record<bool>::Subtract(last, 2, record->Length);
		frameindex_t lastMinus4 = Record<bool>::Subtract(last, 4, record->Length);

		if(!record->Frames[lastMinus2].Valid || !record->Frames[lastMinus4].Valid)
			return ret;

		//ensure stability
		const tick_t delta1 = tick - record->Frames[last].Tick;
		const tick_t delta2 = record->Frames[last].Tick - record->Frames[lastMinus2].Tick;
		if(delta1 > (delta2 * 2))
			return ret;
		const tick_t delta3 = record->Frames[lastMinus2].Tick - record->Frames[lastMinus4].Tick;
		if((delta2 * 2) < delta3 || (delta3 * 2) < delta2)
			return ret;

		if(mode == BothEdges)
		{
			position_t deltaPosition = 0;
			position_t basePosition = 0;
			if(record->Frames[last].State)
			{
				deltaPosition = rising - falling;
				basePosition = rising;
			}
			else
			{
				deltaPosition = falling - rising;
				basePosition = falling;
			}

			while(deltaPosition < 0)
				deltaPosition += 360;
			//account for negative positions and weird positions > 360
			while(deltaPosition > 360)
				deltaPosition -= 360;

			ret.PositionDot = deltaPosition / (record->Frames[last].Tick - record->Frames[lastMinus1].Tick);
			ret.Position = basePosition + ((ret.CalculatedTick - record->Frames[last].Tick) * ret.PositionDot);
		}
		else
		{
			if(mode == RisingEdge)
			{
				if(!record->Frames[last].State)
				{
					last = lastMinus1;
					lastMinus2 = Record<bool>::Subtract(lastMinus2, 1, record->Length);
				}
				ret.Position = rising;
			}
			if(mode == FallingEdge)
			{
				if(record->Frames[last].State)
				{
					last = lastMinus1;
					lastMinus2 = Record<bool>::Subtract(lastMinus2, 1, record->Length);
				}
				ret.Position = falling;
			}
			ret.PositionDot = 360.0f / (record->Frames[last].Tick - record->Frames[lastMinus2].Tick);
			ret.Position += (ret.CalculatedTick - record->Frames[last].Tick) * ret.PositionDot;
		}

		while(ret.Position > 360)
			ret.Position -= 360;
		ret.PositionDot *= record->TicksPerSecond;
		ret.Synced = true;
		return ret;
	}
}
#endif
