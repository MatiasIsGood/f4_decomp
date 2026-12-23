// src/f4staging/f4blk_1403a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x1403a7ad0
namespace f4m_1403a7ad0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    inline ~TLSAutoTag() {
        DAT_146a8c9c0 = prev;
    }
};

struct LoadedLandData {
    uint8_t unk0[0x6570];
    LoadedLandData* next;
};

extern "C" {
    void __fastcall FUN_141b0f450(void* mgr, uint32_t* tlsIdx);
    LoadedLandData* __fastcall FUN_1403a7d70(void* mem);

    extern BSSpinLock DAT_1459d6b98;
    extern LoadedLandData* DAT_1459d6af8;
    extern uint32_t DAT_1459d6af4;
    extern uint32_t DAT_1459d6af0;
    extern uint32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
}

// src: PC_PDB_2019 0x1403a7ad0
LoadedLandData* __fastcall LoadedLandData_Request_1403a7ad0() {
    LoadedLandData* res = nullptr;
    {
        BSAutoLock<BSSpinLock> guard(DAT_1459d6b98);
        LoadedLandData* head = DAT_1459d6af8;
        ++DAT_1459d6af4;
        if (head) {
            res = head;
            LoadedLandData* next = head->next;
            --DAT_1459d6af0;
            DAT_1459d6af8 = next;
        }
    }
    if (!res) {
        TLSAutoTag tag(0x69);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = DAT_1438cc980.Allocate(0x6578, 0, false);
        LoadedLandData* created = nullptr;
        if (mem) {
            created = FUN_1403a7d70(mem);
        }
        return created;
    }
    return res;
}
}   // namespace f4m_1403a7ad0
