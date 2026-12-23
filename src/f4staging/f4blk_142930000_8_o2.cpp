// src/f4staging/f4blk_142930000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>

// @f4 0x142938060
namespace f4m_142938060 {
extern unsigned char DAT_146734dec;
extern unsigned char DAT_146734d80;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);

void InitCriticalSection()
{
    int guard = DAT_146734dec;
    if (guard == 0) {
        InitializeCriticalSection(&DAT_146734d80);
        DAT_146734dec = static_cast<unsigned char>(guard | 1);
    }
}
}   // namespace f4m_142938060

// @f4 0x142938090
namespace f4m_142938090 {
struct Tag {};

extern unsigned char DAT_146734dec[];
extern unsigned char DAT_146734d80[];

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

void DeInitCriticalSection(Tag)
{
    DAT_146734dec[0] = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    DeleteCriticalSection(DAT_146734d80);
}
}   // namespace f4m_142938090
