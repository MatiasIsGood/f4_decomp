// src/f4staging/f4blk_140100000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140109740
namespace f4m_140109740 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140109740 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140109740 {
    uint8_t pad00[0x18];
    StreamRequest_140109740* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_140109740** ppSlot;
    Entry_140109740* pEntry;
};

struct LightLock_140109740 {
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

struct AutoLightLock_140109740 {
    LightLock_140109740* pLock;
    explicit AutoLightLock_140109740(LightLock_140109740& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140109740() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_140109740* FUN_14010ab80(void* queue);
extern void FUN_14010d2d0(void* streamer, BSResource::StreamRequest_140109740* req);

namespace BSResource {

struct Streamer_140109740 {
    StreamRequest_140109740* aTable[0x4000];
    uint8_t padTable[0x80000];
    uint8_t kQueue[0x60400];
    LightLock_140109740 kLock;
    uint8_t padLock[0x94];
    StreamRequest_140109740* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_140109740** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140109740
bool Streamer_140109740::ConsumeToSchedule(StreamRequest_140109740** appDeadHead) {
    AutoLightLock_140109740 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_140109740* pReq = FUN_14010ab80(kQueue); pReq != 0; pReq = FUN_14010ab80(kQueue)) {
        _mm_mfence();
        Entry_140109740* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_14010d2d0(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3fff);
                uint32_t slot = 0x4000;
                uint32_t probes = 0x4000;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_140109740* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3fff;
                    --probes;
                } while (slot == 0x4000);
                bScheduled = true;
                StreamRequest_140109740** ppSlot = &aTable[slot];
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
}   // namespace f4m_140109740
