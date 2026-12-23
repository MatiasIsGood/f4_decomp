// src/f4staging/f4blk_141b10000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b1c3a0
namespace f4m_141b1c3a0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

void FUN_141b1c940(void* heap);

// src: reasoned; holds a critical section for its scope
struct SectionLock_141b1c3a0 {
    void* section;
    explicit SectionLock_141b1c3a0(void* section) : section(section) { EnterCriticalSection(section); }
    ~SectionLock_141b1c3a0()
    {
        if (section) {
            LeaveCriticalSection(section);
        }
    }
};

struct Heap_141b1c3a0 {
    char unk0000[0x1208];
    char section[0x28];  // 1208
};

// src: Windows import (Enter/LeaveCriticalSection); runs FUN_141b1c940 under the heap lock. Name unknown.
void FUN_141b1c3a0(Heap_141b1c3a0* heap)
{
    SectionLock_141b1c3a0 lock(heap->section);
    FUN_141b1c940(heap);
}
}   // namespace f4m_141b1c3a0
