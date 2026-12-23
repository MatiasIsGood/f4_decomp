// src/f4staging/f4blk_140000000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140003b90
namespace f4m_140003b90 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140003b90 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140003b90 {
    uint8_t pad00[0x18];
    StreamRequest_140003b90* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_140003b90** ppSlot;
    Entry_140003b90* pEntry;
};

struct LightLock_140003b90 {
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

struct AutoLightLock_140003b90 {
    LightLock_140003b90* pLock;
    explicit AutoLightLock_140003b90(LightLock_140003b90& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140003b90() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_140003b90* FUN_140004d30(void* queue);
extern void FUN_140006c70(void* streamer, BSResource::StreamRequest_140003b90* req);

namespace BSResource {

struct Streamer_140003b90 {
    StreamRequest_140003b90* aTable[0x8000];
    uint8_t pad40000[0x100000];
    uint8_t kQueue[0x100400];
    LightLock_140003b90 kLock;
    uint8_t pad240404[0x94];
    StreamRequest_140003b90* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_140003b90** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140003b90
bool Streamer_140003b90::ConsumeToSchedule(StreamRequest_140003b90** appDeadHead) {
    AutoLightLock_140003b90 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_140003b90* pReq = FUN_140004d30(kQueue); pReq != 0; pReq = FUN_140004d30(kQueue)) {
        _mm_mfence();
        Entry_140003b90* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_140006c70(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x7FFF);
                uint32_t slot = 0x8000;
                uint32_t probes = 0x8000;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_140003b90* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7FFF;
                    --probes;
                } while (slot == 0x8000);
                bScheduled = true;
                StreamRequest_140003b90** ppSlot = &aTable[slot];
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
}   // namespace f4m_140003b90

// @f4 0x140003d00
namespace f4m_140003d00 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140003d00 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140003d00 {
    uint8_t pad00[0x18];
    StreamRequest_140003d00* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_140003d00** ppSlot;
    Entry_140003d00* pEntry;
};

struct LightLock_140003d00 {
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

struct AutoLightLock_140003d00 {
    LightLock_140003d00* pLock;
    explicit AutoLightLock_140003d00(LightLock_140003d00& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140003d00() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_140003d00* FUN_140004df0(void* queue);
extern void FUN_140006d00(void* streamer, BSResource::StreamRequest_140003d00* req);

namespace BSResource {

struct Streamer_140003d00 {
    StreamRequest_140003d00* aTable[0x800];
    uint8_t padTable[0x10000];
    uint8_t kQueue[0xe400];
    LightLock_140003d00 kLock;
    uint8_t padLock[0x94];
    StreamRequest_140003d00* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_140003d00** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140003d00
bool Streamer_140003d00::ConsumeToSchedule(StreamRequest_140003d00** appDeadHead) {
    AutoLightLock_140003d00 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_140003d00* pReq = FUN_140004df0(kQueue); pReq != 0; pReq = FUN_140004df0(kQueue)) {
        _mm_mfence();
        Entry_140003d00* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_140006d00(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x7ff);
                uint32_t slot = 0x800;
                uint32_t probes = 0x800;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_140003d00* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7ff;
                    --probes;
                } while (slot == 0x800);
                bScheduled = true;
                StreamRequest_140003d00** ppSlot = &aTable[slot];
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
}   // namespace f4m_140003d00
