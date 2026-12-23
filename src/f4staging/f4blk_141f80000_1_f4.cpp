// src/f4staging/f4blk_141f80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f814d0
namespace f4m_141f814d0 {
// FUN_141f814d0: when the weight is above zero, runs one solver pass over a set of links (FUN_141f815c0) with the
// weight as a SIMD scalar, timed by a Havok monitor-stream timer block.
// Written after the Havok 2014.1.0 SDK headers (hkMonitorStream.h and .inl, hkThreadLocalData.h, hkSimdFloat32.h and
// Sse/hkSseSimdReal.inl), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes
// until include/ has them. The thread-local slot of the monitor stream is a placeholder global. The solver's own
// classes are private stand-ins with their fields named by offset.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h and .inl
class hkMonitorStream
{
public:
    static __forceinline hkMonitorStream* getInstancePtr();

    __forceinline char* getEnd() { return m_end; }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
    __forceinline bool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        __forceinline void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }

        uint32_t m_time0;
        uint32_t m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;   // hkMonitorStream__m_instance

hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return DAT_145b02f18.getData();
}

// HK_TIMER_INTERN: appends a timer command (command letter, "t", name) stamped with the time stamp counter, when the
// stream has room for it.
__forceinline void hkTimerIntern(hkMonitorStream& stream, const char* commandAndName)
{
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = commandAndName;
        h->setTime();
        stream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

// Ends the timer of a HK_TIME_CODE_BLOCK when it goes out of scope.
class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper() { hkTimerIntern(*m_streamPtr, "Et"); }

    hkMonitorStream* m_streamPtr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkSimdFloat32.h, Sse/hkSseSimdReal.inl
class hkSimdFloat32
{
public:
    __forceinline hkSimdFloat32(const float& x) { m_real = _mm_set1_ps(x); }

    __m128 m_real;
};

struct LinkBuffers
{
    uint8_t unknown00[0x38];
    void* unknown38;
};

struct SolverInput
{
    uint8_t unknown00[0x10];
    LinkBuffers* unknown10;
    void* unknown18;
};

void FUN_141f815c0(int32_t linkCount, void* positions, void* buffers, void* links, const hkSimdFloat32& weight);

struct LinkSolver
{
    void FUN_141f814d0(SolverInput* input, void* unused1, void* unused2, float weight);

    uint8_t unknown00[0x20];
    void* unknown20;
    int32_t unknown28;
};

void LinkSolver::FUN_141f814d0(SolverInput* input, void* unused1, void* unused2, float weight)
{
    if (weight > 0.0f)
    {
        void* positions = input->unknown18;
        void* buffers = input->unknown10->unknown38;

        // HK_TIME_CODE_BLOCK(name, HK_NULL)
        hkMonitorStream* timerStream = hkMonitorStream::getInstancePtr();
        hkTimerIntern(*timerStream, "TtSolve Compressible Links");
        hkTimeFunctionHelper timer(timerStream);

        FUN_141f815c0(unknown28, positions, buffers, unknown20, weight);
    }
}
}   // namespace f4m_141f814d0
