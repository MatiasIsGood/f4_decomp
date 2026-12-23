// src/f4staging/f4blk_141c90000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c91120
namespace f4m_141c91120 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141c91120 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141c91120 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141c91120* pLeft;
    StreamRequest_141c91120* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141c91120** ppSlot;
    Entry_141c91120* pEntry;
};

struct LightLock_141c91120 {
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

struct AutoLightLock_141c91120 {
    LightLock_141c91120* pLock;
    explicit AutoLightLock_141c91120(LightLock_141c91120& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141c91120() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141c91120 {
    const char* pData;
    BSFixedString_141c91120& operator=(const BSFixedString_141c91120& rhs);
};

struct CArgs_141c91120 {
    uint32_t f0;
    uint32_t f4;
    uint8_t b0 : 1;
    uint8_t b1 : 1;
    uint8_t b2 : 1;
    uint8_t b3 : 1;
    uint8_t b4 : 1;
    uint8_t b5 : 1;
    BSFixedString_141c91120 str;
    CArgs_141c91120& operator=(const CArgs_141c91120& rhs) {
        f0 = rhs.f0; f4 = rhs.f4;
        b0 = rhs.b0; b1 = rhs.b1; b2 = rhs.b2; b3 = rhs.b3; b4 = rhs.b4; b5 = rhs.b5;
        str = rhs.str;
        return *this;
    }
};

} // namespace BSResource

extern bool FUN_14000dd90(void* streamer, BSResource::StreamRequest_141c91120** appDeadHead);
extern BSResource::StreamRequest_141c91120* FUN_140197780(void* streamer, BSResource::StreamRequest_141c91120** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_14000ecd0(BSResource::StreamRequest_141c91120* pReq);
extern void FUN_14000ebd0(void* streamer, BSResource::StreamRequest_141c91120*& arpDeadHead);

inline BSResource::BSFixedString_141c91120& BSResource::BSFixedString_141c91120::operator=(const BSResource::BSFixedString_141c91120& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141c91120 {
    uint8_t pad00[0x10000];
    StreamRequest_141c91120 aRequests[1];
    uint8_t padMid[0x603c0];
    CArgs_141c91120 aArgs[4096];
    LightLock_141c91120 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141c91120* pBestNode;
    StreamRequest_141c91120* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141c91120* PopBestRequest(CArgs_141c91120* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141c91120
Entry_141c91120* Streamer_141c91120::PopBestRequest(CArgs_141c91120* apArgs) {
    Entry_141c91120* pResult = 0;
    StreamRequest_141c91120* pDeadHead = 0;

    FUN_14000dd90(this, &pDeadHead);
    do {
        {
            AutoLightLock_141c91120 guard(kLock);
            StreamRequest_141c91120* pReq = FUN_140197780(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                const CArgs_141c91120& src = aArgs[(uint32_t)(pReq - aRequests)];
                apArgs->f0 = src.f0;
                apArgs->f4 = src.f4;
                apArgs->b0 = src.b0; apArgs->b1 = src.b1; apArgs->b2 = src.b2;
                apArgs->b3 = src.b3; apArgs->b4 = src.b4; apArgs->b5 = src.b5;
                apArgs->str = src.str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141c91120* right = pReq->pRight;
                    StreamRequest_141c91120* cur = pReq;
                    StreamRequest_141c91120* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141c91120* parent = (StreamRequest_141c91120*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141c91120*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_14000ecd0(pReq);
                StreamRequest_141c91120** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141c91120* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_14000dd90(this, &pDeadHead));

    FUN_14000ebd0(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_141c91120
