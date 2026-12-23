// src/f4staging/f4blk_140240000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x1402419b0
namespace f4m_1402419b0 {
// The timing block of a timed event (from offset 0x38 of the event).
struct EventTiming
{
    float duration;
    float elapsed;
    float delay;
    float rate;
    float windowStart;
    float windowEnd;
    float fadeIn;
    float fadeOut;
    bool fired;
    bool leadEnabled;
};

// The clock block of an event's source (from offset 0x80 of the source).
struct SourceClock
{
    float lead;
    float startTime;
    float values[11];
    bool stopped;
    bool paused;
};

class TimedEvent
{
public:
    void FUN_1402419b0(const void* source, float* time);
};

// Moves the event's time so that it ends a duration after the source's start; with a lead, schedules the event once,
// a lead earlier, when its window is not longer than its duration.
void TimedEvent::FUN_1402419b0(const void* source, float* time)
{
    EventTiming* timing = (EventTiming*)((char*)this + 0x38);
    const SourceClock* clock = (const SourceClock*)((const char*)source + 0x80);
    if (clock->paused)
        return;
    float lead = clock->lead;
    if (lead != 0.0f && timing->leadEnabled)
    {
        float duration = timing->duration;
        if (duration > -FLT_MAX && !timing->fired && !(timing->windowEnd - timing->windowStart > duration))
        {
            *time = duration - lead + clock->startTime;
            timing->fired = true;
        }
        return;
    }
    float duration = timing->duration;
    if (duration > -FLT_MAX)
    {
        float startTime = clock->startTime;
        if (*time - startTime < duration)
            *time = startTime + duration;
    }
}
}   // namespace f4m_1402419b0
