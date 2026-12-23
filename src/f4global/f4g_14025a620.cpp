#include "f4_common.h"
#include <windows.h>
#include <map>
#include <list>
#include <utility>

extern "C" __declspec(dllimport) int __stdcall nvtxRangePop();

// The game heap: a static buffer that is set up on first use.
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game routes the global delete to its own heap.
inline void __cdecl operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

namespace NVFlex
{
    double getTimeDouble();

    namespace timer
    {
        class CPU;
    }

    template <class T>
    struct Timer
    {
        ~Timer();

        const char* name;
        double enterTime;
        bool myTimerOff;
    };
}

// Shared timer state (guessed roles from the use below).
extern CRITICAL_SECTION DAT_1458e1298;                              // timer lock
extern std::map<const char*, double> DAT_1458e13a8;                 // total time per timer name
extern std::map<const char*, std::pair<long, double> > DAT_1458e13b8; // call count and last time per name
extern std::list<std::pair<double, double> > DAT_1458e13c8;         // stack of open timers: (child time, start time)

// src: PC_PDB_2019 0x14025a620
template <>
NVFlex::Timer<NVFlex::timer::CPU>::~Timer()
{
    nvtxRangePop();
    if (myTimerOff)
        return;

    EnterCriticalSection(&DAT_1458e1298);

    std::pair<double, double> top = DAT_1458e13c8.back();
    DAT_1458e13c8.pop_back();

    double now = getTimeDouble();
    double elapsed = now - top.second + top.first;
    DAT_1458e13a8[name] += elapsed;
    DAT_1458e13b8[name] = std::make_pair(DAT_1458e13b8[name].first + 1, elapsed);

    if (!DAT_1458e13c8.empty())
        DAT_1458e13c8.back().second = now;

    LeaveCriticalSection(&DAT_1458e1298);
}
