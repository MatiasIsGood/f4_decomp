// src/f4staging/f4blk_1425f0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <chrono>
#include <thread>

// @f4 0x1425fb0b0
namespace f4m_1425fb0b0 {
// Source: PDB 1.10.155 name InternalBNet::PumpJobProcessor. Kept as the pack placeholder (Q9).
// src: PC_PDB_2019 0x1425fb0b0
struct PumpState {
    uint8_t unk00[0x1a94c];
    int sleepMs;
    uint8_t unk01[0x1c5f0 - 0x1a950];
    uint8_t queue;
};

extern "C" bool FUN_142642890(void*);

void FUN_1425fb0b0(PumpState* aThis)
{
    if (FUN_142642890(&aThis->queue))
        return;
    do {
        std::this_thread::sleep_for(std::chrono::milliseconds(aThis->sleepMs));
    } while (!FUN_142642890(&aThis->queue));
}
}   // namespace f4m_1425fb0b0

// @f4 0x1425fb1e0
namespace f4m_1425fb1e0 {
// Source: PDB 1.10.155 name InternalBNet::PumpUserProcessor. Kept as the pack placeholder (Q9).
// src: PC_PDB_2019 0x1425fb1e0
struct PumpState {
    uint8_t unk00[0x1a94c];
    int sleepMs;
    uint8_t queue;
};

extern "C" bool FUN_142642890(void*);

void FUN_1425fb1e0(PumpState* aThis)
{
    if (FUN_142642890(&aThis->queue))
        return;
    do {
        std::this_thread::sleep_for(std::chrono::milliseconds(aThis->sleepMs));
    } while (!FUN_142642890(&aThis->queue));
}
}   // namespace f4m_1425fb1e0
