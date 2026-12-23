// src/f4staging/f4blk_1427b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1427b8f60
namespace f4m_1427b8f60 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1427b8f60 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1427b8f60 {
    uint8_t pad00[0x18];
    StreamRequest_1427b8f60* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1427b8f60** ppSlot;
    Entry_1427b8f60* pEntry;
};

struct LightLock_1427b8f60 {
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

struct AutoLightLock_1427b8f60 {
    LightLock_1427b8f60* pLock;
    explicit AutoLightLock_1427b8f60(LightLock_1427b8f60& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1427b8f60() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_1427b8f60* FUN_1427b9a70(void* queue);
extern void FUN_1427bb130(void* streamer, BSResource::StreamRequest_1427b8f60* req);

namespace BSResource {

struct Streamer_1427b8f60 {
    StreamRequest_1427b8f60* aTable[0x80];
    uint8_t padTable[0x1000];
    uint8_t kQueue[0x1000];
    LightLock_1427b8f60 kLock;
    uint8_t padLock[0x94];
    StreamRequest_1427b8f60* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_1427b8f60** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1427b8f60
bool Streamer_1427b8f60::ConsumeToSchedule(StreamRequest_1427b8f60** appDeadHead) {
    AutoLightLock_1427b8f60 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_1427b8f60* pReq = FUN_1427b9a70(kQueue); pReq != 0; pReq = FUN_1427b9a70(kQueue)) {
        _mm_mfence();
        Entry_1427b8f60* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_1427bb130(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x7f);
                uint32_t slot = 0x80;
                uint32_t probes = 0x80;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_1427b8f60* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7f;
                    --probes;
                } while (slot == 0x80);
                bScheduled = true;
                StreamRequest_1427b8f60** ppSlot = &aTable[slot];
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
}   // namespace f4m_1427b8f60
