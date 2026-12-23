// src/f4staging/f4blk_140360000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140368eb0
namespace f4m_140368eb0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140368eb0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140368eb0 {
    uint8_t pad00[0x18];
    StreamRequest_140368eb0* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_140368eb0** ppSlot;
    Entry_140368eb0* pEntry;
};

struct LightLock_140368eb0 {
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

struct AutoLightLock_140368eb0 {
    LightLock_140368eb0* pLock;
    explicit AutoLightLock_140368eb0(LightLock_140368eb0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140368eb0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_140368eb0* FUN_14036bef0(void* queue);
extern void FUN_140370030(void* streamer, BSResource::StreamRequest_140368eb0* req);

namespace BSResource {

struct Streamer_140368eb0 {
    StreamRequest_140368eb0* aTable[0x4];
    uint8_t padTable[0xe0];
    uint8_t kQueue[0x580];
    LightLock_140368eb0 kLock;
    uint8_t padLock[0x94];
    StreamRequest_140368eb0* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_140368eb0** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140368eb0
bool Streamer_140368eb0::ConsumeToSchedule(StreamRequest_140368eb0** appDeadHead) {
    AutoLightLock_140368eb0 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_140368eb0* pReq = FUN_14036bef0(kQueue); pReq != 0; pReq = FUN_14036bef0(kQueue)) {
        _mm_mfence();
        Entry_140368eb0* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_140370030(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3);
                uint32_t slot = 0x4;
                uint32_t probes = 0x4;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_140368eb0* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3;
                    --probes;
                } while (slot == 0x4);
                bScheduled = true;
                StreamRequest_140368eb0** ppSlot = &aTable[slot];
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
}   // namespace f4m_140368eb0
