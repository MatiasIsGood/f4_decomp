// src/f4staging/f4blk_141c80000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c8b5d0
namespace f4m_141c8b5d0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141c8b5d0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141c8b5d0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141c8b5d0* pLeft;
    StreamRequest_141c8b5d0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141c8b5d0** ppSlot;
    Entry_141c8b5d0* pEntry;
};

struct LightLock_141c8b5d0 {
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

struct AutoLightLock_141c8b5d0 {
    LightLock_141c8b5d0* pLock;
    explicit AutoLightLock_141c8b5d0(LightLock_141c8b5d0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141c8b5d0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141c8b5d0 {
    const char* pData;
    BSFixedString_141c8b5d0& operator=(const BSFixedString_141c8b5d0& rhs);
};

struct CArgs_141c8b5d0 {
    uint64_t f0;
    uint32_t f8;
    uint32_t fc;
    uint32_t f10;
    uint8_t f14;
    BSFixedString_141c8b5d0 str;
};

} // namespace BSResource

extern bool FUN_140003b90(void* streamer, BSResource::StreamRequest_141c8b5d0** appDeadHead);
extern BSResource::StreamRequest_141c8b5d0* FUN_141c8bad0(void* streamer, BSResource::StreamRequest_141c8b5d0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
struct _1400064a0_Node;
extern void UnlinkRBNode_1400064a0(_1400064a0_Node* pReq);
extern void FUN_140006210(void* streamer, BSResource::StreamRequest_141c8b5d0*& arpDeadHead);

inline BSResource::BSFixedString_141c8b5d0& BSResource::BSFixedString_141c8b5d0::operator=(const BSResource::BSFixedString_141c8b5d0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141c8b5d0 {
    uint8_t pad00[0x40000];
    StreamRequest_141c8b5d0 aRequests[1];
    uint8_t padMid[0x1803c0];
    CArgs_141c8b5d0 aArgs[16384];
    LightLock_141c8b5d0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141c8b5d0* pBestNode;
    StreamRequest_141c8b5d0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141c8b5d0* PopBestRequest(CArgs_141c8b5d0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141c8b5d0
Entry_141c8b5d0* Streamer_141c8b5d0::PopBestRequest(CArgs_141c8b5d0* apArgs) {
    Entry_141c8b5d0* pResult = 0;
    StreamRequest_141c8b5d0* pDeadHead = 0;

    FUN_140003b90(this, &pDeadHead);
    do {
        {
            AutoLightLock_141c8b5d0 guard(kLock);
            StreamRequest_141c8b5d0* pReq = FUN_141c8bad0(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141c8b5d0* right = pReq->pRight;
                    StreamRequest_141c8b5d0* cur = pReq;
                    StreamRequest_141c8b5d0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141c8b5d0* parent = (StreamRequest_141c8b5d0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141c8b5d0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                UnlinkRBNode_1400064a0(reinterpret_cast<_1400064a0_Node*>(pReq));
                StreamRequest_141c8b5d0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141c8b5d0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140003b90(this, &pDeadHead));

    FUN_140006210(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_141c8b5d0

// @f4 0x141c8b880
namespace f4m_141c8b880 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141c8b880 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141c8b880 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141c8b880* pLeft;
    StreamRequest_141c8b880* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141c8b880** ppSlot;
    Entry_141c8b880* pEntry;
};

struct LightLock_141c8b880 {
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

struct AutoLightLock_141c8b880 {
    LightLock_141c8b880* pLock;
    explicit AutoLightLock_141c8b880(LightLock_141c8b880& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141c8b880() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141c8b880 {
    const char* pData;
    BSFixedString_141c8b880& operator=(const BSFixedString_141c8b880& rhs);
};

struct CArgs_141c8b880 {
    uint64_t f0;
    uint32_t f8;
    uint32_t fc;
    uint32_t f10;
    uint8_t f14;
    BSFixedString_141c8b880 str;
};

} // namespace BSResource

extern bool FUN_140003b90(void* streamer, BSResource::StreamRequest_141c8b880** appDeadHead);
extern BSResource::StreamRequest_141c8b880* FUN_141c8bad0(void* streamer, BSResource::StreamRequest_141c8b880** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
struct _1400064a0_Node;
extern void UnlinkRBNode_1400064a0(_1400064a0_Node* pReq);
extern void FUN_140006210(void* streamer, BSResource::StreamRequest_141c8b880*& arpDeadHead);

inline BSResource::BSFixedString_141c8b880& BSResource::BSFixedString_141c8b880::operator=(const BSResource::BSFixedString_141c8b880& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141c8b880 {
    uint8_t pad00[0x40000];
    StreamRequest_141c8b880 aRequests[1];
    uint8_t padMid[0x1803c0];
    CArgs_141c8b880 aArgs[16384];
    LightLock_141c8b880 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141c8b880* pBestNode;
    StreamRequest_141c8b880* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141c8b880* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_141c8b880* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x141c8b880
Entry_141c8b880* Streamer_141c8b880::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_141c8b880* apArgs) {
    Entry_141c8b880* pResult = 0;
    StreamRequest_141c8b880* pDeadHead = 0;

    FUN_140003b90(this, &pDeadHead);
    do {
        {
            AutoLightLock_141c8b880 guard(kLock);
            StreamRequest_141c8b880* pReq = FUN_141c8bad0(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141c8b880* right = pReq->pRight;
                    StreamRequest_141c8b880* cur = pReq;
                    StreamRequest_141c8b880* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141c8b880* parent = (StreamRequest_141c8b880*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141c8b880*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                UnlinkRBNode_1400064a0(reinterpret_cast<_1400064a0_Node*>(pReq));
                StreamRequest_141c8b880** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141c8b880* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140003b90(this, &pDeadHead));

    FUN_140006210(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_141c8b880
