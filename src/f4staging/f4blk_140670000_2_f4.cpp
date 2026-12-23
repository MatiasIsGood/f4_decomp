// src/f4staging/f4blk_140670000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406725e0
namespace f4m_1406725e0 {
// A pooled, case-insensitive string handle.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct EntryList : BSTArrayHeapAllocator, BSTArrayBase {
    ~EntryList() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// A named entry with a list of its own.
struct NamedEntry {
    BSFixedString name;
    uint64_t unk08;
    uint64_t unk10;
    EntryList list;
};

struct NamedEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Destroys every entry; frees the array's block too when release is set.
void FUN_1406725e0(NamedEntryArray* array, bool release) {
    NamedEntry* entries = static_cast<NamedEntry*>(array->data);
    if (entries) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i) {
            entries->~NamedEntry();
            ++entries;
        }
        if (release) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1406725e0

// @f4 0x140672c80
namespace f4m_140672c80 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140672c80 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140672c80 {
    uint8_t pad00[0x18];
    StreamRequest_140672c80* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_140672c80** ppSlot;
    Entry_140672c80* pEntry;
};

struct LightLock_140672c80 {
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

struct AutoLightLock_140672c80 {
    LightLock_140672c80* pLock;
    explicit AutoLightLock_140672c80(LightLock_140672c80& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140672c80() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_140672c80* FUN_1406743f0(void* queue);
extern void FUN_140677400(void* streamer, BSResource::StreamRequest_140672c80* req);

namespace BSResource {

struct Streamer_140672c80 {
    StreamRequest_140672c80* aTable[0x400];
    uint8_t padTable[0x8000];
    uint8_t kQueue[0x6400];
    LightLock_140672c80 kLock;
    uint8_t padLock[0x94];
    StreamRequest_140672c80* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_140672c80** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140672c80
bool Streamer_140672c80::ConsumeToSchedule(StreamRequest_140672c80** appDeadHead) {
    AutoLightLock_140672c80 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_140672c80* pReq = FUN_1406743f0(kQueue); pReq != 0; pReq = FUN_1406743f0(kQueue)) {
        _mm_mfence();
        Entry_140672c80* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_140677400(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3ff);
                uint32_t slot = 0x400;
                uint32_t probes = 0x400;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_140672c80* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3ff;
                    --probes;
                } while (slot == 0x400);
                bScheduled = true;
                StreamRequest_140672c80** ppSlot = &aTable[slot];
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
}   // namespace f4m_140672c80
