// src/f4staging/f4blk_140000000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14000dd90
namespace f4m_14000dd90 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14000dd90 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14000dd90 {
    uint8_t pad00[0x18];
    StreamRequest_14000dd90* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_14000dd90** ppSlot;
    Entry_14000dd90* pEntry;
};

struct LightLock_14000dd90 {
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

struct AutoLightLock_14000dd90 {
    LightLock_14000dd90* pLock;
    explicit AutoLightLock_14000dd90(LightLock_14000dd90& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14000dd90() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_14000dd90* FUN_14000e4d0(void* queue);
extern void FUN_14000f080(void* streamer, BSResource::StreamRequest_14000dd90* req);

namespace BSResource {

struct Streamer_14000dd90 {
    StreamRequest_14000dd90* aTable[0x2000];
    uint8_t padTable[0x40000];
    uint8_t kQueue[0x38400];
    LightLock_14000dd90 kLock;
    uint8_t padLock[0x94];
    StreamRequest_14000dd90* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_14000dd90** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x14000dd90
bool Streamer_14000dd90::ConsumeToSchedule(StreamRequest_14000dd90** appDeadHead) {
    AutoLightLock_14000dd90 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_14000dd90* pReq = FUN_14000e4d0(kQueue); pReq != 0; pReq = FUN_14000e4d0(kQueue)) {
        _mm_mfence();
        Entry_14000dd90* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_14000f080(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x1fff);
                uint32_t slot = 0x2000;
                uint32_t probes = 0x2000;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_14000dd90* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x1fff;
                    --probes;
                } while (slot == 0x2000);
                bScheduled = true;
                StreamRequest_14000dd90** ppSlot = &aTable[slot];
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
}   // namespace f4m_14000dd90

// @f4 0x14000df10
namespace f4m_14000df10 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char * apInstanceBuffer, unsigned int * apuiInitFence);

class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution*);
class BSPathingSolution {
    long refCount;
public:
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            FUN_14249c4f0(this);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(this, false);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() { T* solution = ptr; if (solution) solution->DecRef(); }
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;

};

template<> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
    BSPathingRequest* ptr;
public:
    ~BSTSmartPointer() {
        BSPathingRequest* request = ptr;
        if (request && _InterlockedDecrement(&request->refCount) == 0)
            delete request;
    }
};

class BSActorPathingMessage {
    unsigned type;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> solution;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14000df10
void BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> >::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSActorPathingMessage* first = static_cast<BSActorPathingMessage*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BSActorPathingMessage();
}
}   // namespace f4m_14000df10
