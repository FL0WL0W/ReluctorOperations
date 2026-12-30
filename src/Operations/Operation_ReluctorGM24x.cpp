#include "Operations/Operation_ReluctorGM24x.h"
#include <algorithm>
#include <array>

using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

#ifdef OPERATION_RELUCTORGM24X_H

namespace ReluctorOperations
{
	ReluctorResult Operation_ReluctorGM24x::Execute(Record<bool> *record, tick_t tick)
	{
		alignas(4) ReluctorResult ret;
		ret.CalculatedTick = tick;
		ret.Synced = false;
		const auto previous = [length = record->Length](frameindex_t index) -> frameindex_t {
			return index ? index - 1 : length - 1;
		};
		const frameindex_t startingLast = record->Last;
		frameindex_t index = startingLast;
		if(!record->Frames[index].Valid)
		{
			return ret;
		}
		while(ITimerService::TickLessThanTick(ret.CalculatedTick, record->Frames[index].Tick))
		{
			index = previous(index);
			if(index == startingLast || !record->Frames[index].Valid)
			{
				return ret;
			}
		}
		//always reference on falling edges
		if(record->Frames[index].State)
		{
			index = previous(index);
		}

		// Walk at most one revolution, newest to oldest.
		constexpr uint8_t maxFrames = 48;
		const tick_t lastFallingTick = record->Frames[index].Tick;
		tick_t newerTick = lastFallingTick;
		tick_t deltas[maxFrames - 1];
		uint8_t validCount = 1;
		for(; validCount < maxFrames; ++validCount)
		{
			index = previous(index);
			if(index == startingLast || !record->Frames[index].Valid)
				break;
			const tick_t olderTick = record->Frames[index].Tick;
			deltas[validCount - 1] = newerTick - olderTick;
			newerTick = olderTick;
		}
		const uint8_t requiredValidCount = 13;
		if(validCount < requiredValidCount)
		{
			return ret;
		}

		std::array<tick_t, 12> deltasSorted;
		std::copy_n(deltas, deltasSorted.size(), deltasSorted.begin());
		std::sort(deltasSorted.begin(), deltasSorted.end());
		
		const tick_t median15 = deltasSorted[3] + deltasSorted[9];

		// Consider synchronization lost after two expected 15-degree
		// periods without reaching the most recent falling edge.
		const tick_t ticksSinceLastFalling =
			ret.CalculatedTick - lastFallingTick;
		if(ticksSinceLastFalling > (median15 * 2))
			return ret;

		//look for timeout or short pulse
		for(uint8_t i = 0; i < validCount - 2; i+= 2)
		{
			if(deltas[i] + deltas[i+1] > (median15 * 3) / 2 || deltas[i] < median15 / 10 || deltas[i+1] < median15 / 10)
			{
				// The long interval is not trustworthy, but the frames newer
				// than it are still contiguous.
				validCount = i;
				if(validCount < requiredValidCount)
					return ret;
				break;
			}
		}

		uint8_t pulseSignature = 0;
		for(uint8_t i = 0; i < 12; i+=2)
		{
			if(deltas[i] > (median15 * 9) / 15)
				pulseSignature |= 0x1 << (i / 2);
			else if(deltas[i] > (median15 * 6) / 15)
				return ret;
		}

		// Bits 0 through 5 contain the six pulse lengths, ordered from
		// newest to oldest. Each valid signature maps directly to an angle.
		uint16_t baseDegree;
		switch(pulseSignature & 0b111111U)
		{
			case 0b010000U: baseDegree =   0U; break; // SLSSSS
			case 0b100000U: baseDegree =  15U; break; // LSSSSS
			case 0b000001U: baseDegree =  30U; break; // SSSSSL
			case 0b000011U: baseDegree =  45U; break; // SSSSLL
			case 0b000111U: baseDegree =  60U; break; // SSSLLL
			case 0b001111U: baseDegree =  75U; break; // SSLLLL
			case 0b011111U: baseDegree =  90U; break; // SLLLLL
			case 0b111110U: baseDegree = 105U; break; // LLLLLS
			case 0b111101U: baseDegree = 120U; break; // LLLLSL
			case 0b111011U: baseDegree = 135U; break; // LLLSLL
			case 0b110111U: baseDegree = 150U; break; // LLSLLL
			case 0b101110U: baseDegree = 165U; break; // LSLLLS
			case 0b011100U: baseDegree = 180U; break; // SLLLSS
			case 0b111001U: baseDegree = 195U; break; // LLLSSL
			case 0b110011U: baseDegree = 210U; break; // LLSSLL
			case 0b100110U: baseDegree = 225U; break; // LSSLLS
			case 0b001100U: baseDegree = 240U; break; // SSLLSS
			case 0b011000U: baseDegree = 255U; break; // SLLSSS
			case 0b110001U: baseDegree = 270U; break; // LLSSSL
			case 0b100010U: baseDegree = 285U; break; // LSSSLS
			case 0b000101U: baseDegree = 300U; break; // SSSLSL
			case 0b001010U: baseDegree = 315U; break; // SSLSLS
			case 0b010100U: baseDegree = 330U; break; // SLSLSS
			case 0b101000U: baseDegree = 345U; break; // LSLSSS
			default: return ret; // Invalid signature
		}

		tick_t delta = 0;
		uint16_t deltaDegrees = 0;
		for(uint8_t i = 0; i < validCount-2; i+=2)
		{
			delta += deltas[i] + deltas[i + 1];
			deltaDegrees += 15;
		}

		ret.PositionDot = static_cast<float>(deltaDegrees) / delta;
		ret.Position = baseDegree + (ticksSinceLastFalling * ret.PositionDot);
		while(ret.Position > 360)
			ret.Position -= 360;
		ret.PositionDot *= record->TicksPerSecond;
		ret.Synced = true;
		return ret;
	}
}
#endif
