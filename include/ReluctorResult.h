#include "stdint.h"
#include "ITimerService.h"

#ifndef RELUCTORRESULT_H
#define RELUCTORRESULT_H
namespace ReluctorOperations
{
    typedef float position_t;
    typedef float positiondot_t;
    typedef float rpm_t;

    // Keep the complete value inline in Variable. Align individual instances to four bytes.
#pragma pack(push, 1)
    struct ReluctorResult
    {
        position_t Position = 0;
        positiondot_t PositionDot = 0;
		EmbeddedIOServices::tick_t CalculatedTick = 0;
        bool Synced : 1;

        ReluctorResult() : Synced(false) {}
        
		rpm_t GetRPM()
		{
			return PositionDot / 6;
		}
    };
#pragma pack(pop)
    static_assert(sizeof(ReluctorResult) == 13);
}
#endif