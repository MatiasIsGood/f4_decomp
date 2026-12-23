// src/f4staging/f4blk_1407b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407bdd20
namespace f4m_1407bdd20 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407bdd20 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407bdd20 {
    uint8_t pad00[0x18];
    StreamRequest_1407bdd20* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1407bdd20** ppSlot;
    Entry_1407bdd20* pEntry;
};

struct LightLock_1407bdd20 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1407bdd20 {
    LightLock_1407bdd20* pLock;
    explicit AutoLightLock_1407bdd20(LightLock_1407bdd20& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407bdd20() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_1407bdd20* FUN_1407bea60(void* queue);
extern void FUN_1407c0650(void* streamer, BSResource::StreamRequest_1407bdd20* req);

namespace BSResource {

struct Streamer_1407bdd20 {
    StreamRequest_1407bdd20* aTable[0x400];
    uint8_t padTable[0x8000];
    uint8_t kQueue[0x9400];
    LightLock_1407bdd20 kLock;
    uint8_t padLock[0x94];
    StreamRequest_1407bdd20* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_1407bdd20** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1407bdd20
bool Streamer_1407bdd20::ConsumeToSchedule(StreamRequest_1407bdd20** appDeadHead) {
    AutoLightLock_1407bdd20 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_1407bdd20* pReq = FUN_1407bea60(kQueue); pReq != 0; pReq = FUN_1407bea60(kQueue)) {
        _mm_mfence();
        Entry_1407bdd20* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_1407c0650(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3ff);
                uint32_t slot = 0x400;
                uint32_t probes = 0x400;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_1407bdd20* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3ff;
                    --probes;
                } while (slot == 0x400);
                bScheduled = true;
                StreamRequest_1407bdd20** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace f4m_1407bdd20
