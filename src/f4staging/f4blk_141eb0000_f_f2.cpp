// src/f4staging/f4blk_141eb0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <math.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141ebf930
namespace f4m_141ebf930 {
// src: reasoned (Havok/Cloth/Internal/Cloth/Operator/Simulate/hclSimulateOperatorCpu.cpp, timer "Update Particles
// Time Step"): when the simulation time step changes, rescales every particle's implicit velocity (position minus
// previous position) by the new/old step ratio, moving the previous positions, then remembers the new step.

// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

extern const char DAT_142c630d0[];   // "Et": the timer-end command
extern const float DAT_142c48d60;    // 1.0f

// The particle state of a cloth simulation (reduced).
struct ClothSimulationState
{
    char m_pad00[0x18];
    hkVector4f* m_positions;          // 18
    int m_numParticles;           // 20
    int m_positionsCapacity;      // 24
    hkVector4f* m_previousPositions;  // 28
    char m_pad30[0x108 - 0x30];
    float m_lastTimeStep;         // 108
};

static inline void timerBegin(const char* name)
{
    hkMonitorStream* mStream = DAT_145b02f18.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = name;
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

void FUN_141ebf930(ClothSimulationState* state, float timeStep)
{
    const float lastTimeStep = state->m_lastTimeStep;
    timerBegin("TtUpdate Particles Time Step");

    const hkSimdFloat32 factor(1.0f - timeStep / lastTimeStep);
    const unsigned int numParticles = state->m_numParticles;
    for (unsigned int i = 0; i < numParticles; ++i)
    {
        hkVector4f velocity;
        velocity.setSub(state->m_positions[i], state->m_previousPositions[i]);
        state->m_previousPositions[i].addMul(velocity, factor);
    }
    state->m_lastTimeStep = timeStep;

    timerBegin(DAT_142c630d0);
}
}   // namespace f4m_141ebf930

// @f4 0x141ebfa30
namespace f4m_141ebfa30 {
// The per-thread stream Havok's timers write into.  src: Havok SDK (hkMonitorStream)
struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// One timer command: its name and the low word of the time stamp.  src: Havok SDK
struct hkMonitorTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

extern DWORD DAT_145b02f18;

// Writes one timer command when the stream has room.
inline void hkMonitorTimer(const char* command) {
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorTimerCommand* timer = reinterpret_cast<hkMonitorTimerCommand*>(stream->m_end);
        timer->m_commandAndMonitor = command;
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }
}

struct DampingSource {
    uint64_t unk00;
    uint64_t unk08;
    float damping;
};

class DampedBody;
DampingSource* FUN_141ddaf30(DampedBody* body);

// A body whose damping is scaled by the time step.
class DampedBody {
public:
    void FUN_141ebfa30(float timeStep);
    float& EffectiveDamping() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x10C); }
};

// Updates the effective damping: (1 - damping) ^ timeStep, clamped at the ends.
void DampedBody::FUN_141ebfa30(float timeStep) {
    hkMonitorTimer("TtUpdate Effective Damping");
    float damping = FUN_141ddaf30(this)->damping;
    if (damping >= 1.0f) {
        EffectiveDamping() = 0.0f;
    } else if (damping == 0.0f) {
        EffectiveDamping() = 1.0f;
    } else {
        EffectiveDamping() = powf(1.0f - damping, timeStep);
    }
    hkMonitorTimer("Et");
}
}   // namespace f4m_141ebfa30
