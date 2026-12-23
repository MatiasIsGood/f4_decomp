// src/f4staging/f4blk_140000000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400060a0
namespace f4m_1400060a0 {
// addr: 0x1400060a0
// src: PC_PDB_2019 0x1400060a0
// src: public symbol name, PC_PDB_2019 0x1400060a0

// BSFixedString
struct BSFixedString_1400060a0
{
    const char* pData;

    ~BSFixedString_1400060a0() { FUN_141b41e60(); }

    // release
    void FUN_141b41e60() throw();
};

// BSResource::EntryBase
struct EntryBase_1400060a0;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_1400060a0* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1400060a0
{
    EntryBase_1400060a0* pHead;
    EntryBase_1400060a0* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_140005140(EntryBase_1400060a0* apEntry) throw();
};

// BSResource::EntryDB for static tri shape buffers
struct EntryDB_1400060a0
{
    uint8_t pad00000[0x240700];
    EntryQueue_1400060a0 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_1400060a0* DAT_1438ccfd8;

// BSResource::RHandleType
struct RHandle_1400060a0
{
    EntryBase_1400060a0* pEntry;

    RHandle_1400060a0(EntryBase_1400060a0* apEntry) : pEntry(apEntry) {}

    ~RHandle_1400060a0()
    {
        EntryBase_1400060a0* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1400060a0* pDB = DAT_1438ccfd8;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_1400060a0*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->FUN_140005140(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_1400060a0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint64_t uiFlags;
    BSFixedString_1400060a0 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_1400060a0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint8_t pad10[0x28];
    EntryBase_1400060a0* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_1400060a0
{
    StreamRequest_1400060a0* cells[0x8000];
    uint8_t areas[0x200];

    // Add
    void FUN_140003890(StreamRequest_1400060a0* apObject) throw();
};

// resource streamer with 16384 request slots
struct Streamer_1400060a0
{
    StreamRequest_1400060a0* pTable[0x8000];
    StreamRequest_1400060a0 objects[0x4000];
    PtrMultiProdCons_1400060a0 freeList;
    PtrMultiProdCons_1400060a0 queue;
    CArgs_1400060a0 cargs[0x4000];

    // ReleaseRequest
    void FUN_1400060a0(StreamRequest_1400060a0* apReq);
};

void Streamer_1400060a0::FUN_1400060a0(StreamRequest_1400060a0* apReq)
{
    RHandle_1400060a0 kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_1400060a0();

    queue.FUN_140003890(apReq);
}
}   // namespace f4m_1400060a0

// @f4 0x1400064a0
namespace f4m_1400064a0 {
struct _1400064a0_Node;
extern "C" bool FUN_140001810(_1400064a0_Node** root, _1400064a0_Node** fixNode, _1400064a0_Node** fixParent);
extern "C" bool FUN_140001a90(_1400064a0_Node** root, _1400064a0_Node** fixNode, _1400064a0_Node** fixParent);

struct _1400064a0_Node {
    uint8_t pad_0[0x10];
    _1400064a0_Node* left;
    _1400064a0_Node* right;
    _1400064a0_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_1400064a0(_1400064a0_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _1400064a0_Node** rootPtr = z->root;
    _1400064a0_Node* leftNode = z->left;
    _1400064a0_Node* y = z;
    _1400064a0_Node* fixNode;
    _1400064a0_Node* fixParent;
    _1400064a0_Node* fn;
    _1400064a0_Node* fp;
    _1400064a0_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_1400064a0_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_1400064a0_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _1400064a0_Node* zParent = (_1400064a0_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? FUN_140001810(rootPtr, &fixNode, &fixParent)
                : FUN_140001a90(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_1400064a0

// @f4 0x140006640
namespace f4m_140006640 {
struct _140006640_Node;
extern "C" bool FUN_140001950(_140006640_Node** root, _140006640_Node** fixNode, _140006640_Node** fixParent);
extern "C" bool FUN_140001bd0(_140006640_Node** root, _140006640_Node** fixNode, _140006640_Node** fixParent);

struct _140006640_Node {
    uint8_t pad_0[0x10];
    _140006640_Node* left;
    _140006640_Node* right;
    _140006640_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_140006640(_140006640_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _140006640_Node** rootPtr = z->root;
    _140006640_Node* leftNode = z->left;
    _140006640_Node* y = z;
    _140006640_Node* fixNode;
    _140006640_Node* fixParent;
    _140006640_Node* fn;
    _140006640_Node* fp;
    _140006640_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_140006640_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_140006640_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _140006640_Node* zParent = (_140006640_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? FUN_140001950(rootPtr, &fixNode, &fixParent)
                : FUN_140001bd0(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_140006640

// @f4 0x140006840
namespace f4m_140006840 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140006840 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_140006840(const Entry_140006840* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_140006840 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_140006840* pNextDead;
    uint8_t pad20[0x18];
    Entry_140006840* pEntry;
};

struct LightLock_140006840 {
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

struct AutoLightLock_140006840 {
    LightLock_140006840* pLock;
    explicit AutoLightLock_140006840(LightLock_140006840& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140006840() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_140006840* __fastcall FUN_140006f70(void* streamer, const BSResource::Entry_140006840* entry);
BSResource::StreamRequest_140006840* __fastcall FUN_140001690(BSResource::StreamRequest_140006840* node);
void __fastcall FUN_1400064a0(BSResource::StreamRequest_140006840* node);
void __fastcall FUN_140006c70(void* streamer, BSResource::StreamRequest_140006840* req);
BSResource::StreamRequest_140006840* __fastcall FUN_140004d30(void* queue);
void __fastcall FUN_140007070(void* streamer, BSResource::StreamRequest_140006840* req);
void __fastcall FUN_140006210(void* streamer, BSResource::StreamRequest_140006840*& deadHead);
}

namespace BSResource {

struct Streamer_140006840 {
    uint8_t pad0[0x140000];
    uint8_t kQueue[0x100400];
    LightLock_140006840 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140006840* pCurrent;

    void RescheduleEntry(Entry_140006840* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x140006840
void Streamer_140006840::RescheduleEntry(Entry_140006840* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_140006840* pDeadHead = 0;
    {
        AutoLightLock_140006840 guard(kLock);
        StreamRequest_140006840* pReq = FUN_140006f70(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = FUN_140001690(pReq);
                }
                FUN_1400064a0(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                FUN_140006c70(this, pReq);
            }
        } else {
            for (StreamRequest_140006840* pQReq = FUN_140004d30(kQueue); pQReq != 0; pQReq = FUN_140004d30(kQueue)) {
                _mm_mfence();
                if (IsPending_140006840(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    FUN_140006c70(this, pQReq);
                    FUN_140007070(this, pQReq);
                    continue;
                }
                StreamRequest_140006840* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    FUN_140006210(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_140006840

// @f4 0x140006a20
namespace f4m_140006a20 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140006a20 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_140006a20(const Entry_140006a20* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_140006a20 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_140006a20* pNextDead;
    uint8_t pad20[0x18];
    Entry_140006a20* pEntry;
};

struct LightLock_140006a20 {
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

struct AutoLightLock_140006a20 {
    LightLock_140006a20* pLock;
    explicit AutoLightLock_140006a20(LightLock_140006a20& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140006a20() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_140006a20* __fastcall FUN_140006ff0(void* streamer, const BSResource::Entry_140006a20* entry);
BSResource::StreamRequest_140006a20* __fastcall FUN_140001700(BSResource::StreamRequest_140006a20* node);
void __fastcall FUN_140006640(BSResource::StreamRequest_140006a20* node);
void __fastcall FUN_140006d00(void* streamer, BSResource::StreamRequest_140006a20* req);
BSResource::StreamRequest_140006a20* __fastcall FUN_140004df0(void* queue);
void __fastcall FUN_1400070e0(void* streamer, BSResource::StreamRequest_140006a20* req);
void __fastcall FUN_140006310(void* streamer, BSResource::StreamRequest_140006a20*& deadHead);
}

namespace BSResource {

struct Streamer_140006a20 {
    uint8_t pad0[0x14000];
    uint8_t kQueue[0xe400];
    LightLock_140006a20 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140006a20* pCurrent;

    void RescheduleEntry(Entry_140006a20* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x140006a20
void Streamer_140006a20::RescheduleEntry(Entry_140006a20* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_140006a20* pDeadHead = 0;
    {
        AutoLightLock_140006a20 guard(kLock);
        StreamRequest_140006a20* pReq = FUN_140006ff0(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = FUN_140001700(pReq);
                }
                FUN_140006640(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                FUN_140006d00(this, pReq);
            }
        } else {
            for (StreamRequest_140006a20* pQReq = FUN_140004df0(kQueue); pQReq != 0; pQReq = FUN_140004df0(kQueue)) {
                _mm_mfence();
                if (IsPending_140006a20(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    FUN_140006d00(this, pQReq);
                    FUN_1400070e0(this, pQReq);
                    continue;
                }
                StreamRequest_140006a20* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    FUN_140006310(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_140006a20

// @f4 0x140006c00
namespace f4m_140006c00 {
extern "C" {
void FUN_140d0a110(void* self, uint32_t capacity);
void FUN_140d09eb0(void* self, const uint8_t* source, uint32_t count,
                   uint32_t itemSize, uint32_t flags);
}

// src: Fallout 4 1.10.163 disassembly
void AppendBytes(void* self, const uint8_t* source, uint32_t count, uint32_t flags)
{
    if (count == 1) {
        uint8_t value = *source;
        uint8_t* object = static_cast<uint8_t*>(self);
        BSTArrayHeapAllocator* allocator =
            reinterpret_cast<BSTArrayHeapAllocator*>(object + 0x08);
        BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(object + 0x14);

        uint32_t newSize = array->size + 1;
        if (newSize > allocator->capacity)
            FUN_140d0a110(self, newSize);

        static_cast<uint8_t*>(allocator->data)[array->size] = value;
        array->size = newSize;
    } else {
        FUN_140d09eb0(self, source, count, 1, flags);
    }
}
}   // namespace f4m_140006c00

// @f4 0x140006c70
namespace f4m_140006c70 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436cb0c0;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void FUN_1400044c0(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x240488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436cb0c0);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_140006c70(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_140006c70(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_1400044c0(pRoot, apReq, pcurr);
}
}   // namespace f4m_140006c70

// @f4 0x140006d00
namespace f4m_140006d00 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436cb080;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void FUN_1400046b0(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x22488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436cb080);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_140006d00(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_140006d00(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_1400046b0(pRoot, apReq, pcurr);
}
}   // namespace f4m_140006d00

// @f4 0x140006e70
namespace f4m_140006e70 {
class IAIWorldLocation {
public:
    virtual void FUN_140006e70();
};

void IAIWorldLocation::FUN_140006e70()
{
}
}   // namespace f4m_140006e70

// @f4 0x140006e80
namespace f4m_140006e80 {
// Private stand-in (Q5 debt): qword flag word behind a 0x28-byte header.
struct Flagged28 {
    char pad0000[0x28];
    unsigned long long flags;    // 0x28
};

// Clears or sets the low flag bit depending on the requested state.
void FUN_140006e80(Flagged28* self, bool on)
{
    if (on) {
        self->flags &= ~1ULL;
    } else {
        self->flags |= 1ULL;
    }
}
}   // namespace f4m_140006e80

// @f4 0x140006e90
namespace f4m_140006e90 {
struct FlagHolder
{
    char     pad[0x28];
    uint64_t flags;
};

void FUN_140006e90(FlagHolder* self, bool set)
{
    if (set)
        self->flags &= ~uint64_t(1);
    else
        self->flags |= uint64_t(1);
}
}   // namespace f4m_140006e90

// @f4 0x140006ea0
namespace f4m_140006ea0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_140006ea0(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_140006ea0

// @f4 0x140006eb0
namespace f4m_140006eb0 {
struct REFR_Data_18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void FUN_140006eb0(REFR_Data_18 *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}
}   // namespace f4m_140006eb0

// @f4 0x140006ec0
namespace f4m_140006ec0 {
struct REFR_Data_20
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void *unk20;
};

// Stores the given pointer in the object's slot at offset 0x20.
void FUN_140006ec0(REFR_Data_20 *pObject, void *pValue)
{
    pObject->unk20 = pValue;
}
}   // namespace f4m_140006ec0

// @f4 0x140006ed0
namespace f4m_140006ed0 {
struct REFR_Data_20B
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void *unk20;
};

// Stores the given pointer in the object's slot at offset 0x20.
void FUN_140006ed0(REFR_Data_20B *pObject, void *pValue)
{
    pObject->unk20 = pValue;
}
}   // namespace f4m_140006ed0

// @f4 0x140006ee0
namespace f4m_140006ee0 {
struct REFR_Data_10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void *unk10;
};

// Stores the given pointer in the object's slot at offset 0x10.
void FUN_140006ee0(REFR_Data_10 *pObject, void *pValue)
{
    pObject->unk10 = pValue;
}
}   // namespace f4m_140006ee0

// @f4 0x140006ef0
namespace f4m_140006ef0 {
struct Object_Slot10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void *unk10;
};

// Stores the given pointer in the object's slot at offset 0x10.
void FUN_140006ef0(Object_Slot10 *pObject, void *pValue)
{
    pObject->unk10 = pValue;
}
}   // namespace f4m_140006ef0

// @f4 0x140006f00
namespace f4m_140006f00 {
struct Object_Slot18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void FUN_140006f00(Object_Slot18 *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}
}   // namespace f4m_140006f00

// @f4 0x140006f10
namespace f4m_140006f10 {
struct Object_Slot18B
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void FUN_140006f10(Object_Slot18B *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}
}   // namespace f4m_140006f10

// @f4 0x140006f20
namespace f4m_140006f20 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Sleeps the current thread briefly for the first ten thousand yields and for a
// full millisecond after that.
void FUN_140006f20(uint32_t* spinCount)
{
    if (*spinCount < 10000)
    {
        ++*spinCount;
        Sleep(0);
    }
    else
    {
        Sleep(1);
    }
}
}   // namespace f4m_140006f20

// @f4 0x140006f50
namespace f4m_140006f50 {
// Empty stub: returns immediately without touching any state.
void FUN_140006f50() {
}
}   // namespace f4m_140006f50

// @f4 0x140006f60
namespace f4m_140006f60 {
// Empty function: does nothing and returns.
void FUN_140006f60()
{
}
}   // namespace f4m_140006f60

// @f4 0x140006f70
namespace f4m_140006f70 {
void* FUN_140006f70(const void* self, uintptr_t key)
{
    const uint8_t* const base = static_cast<const uint8_t*>(self);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(base + 0x2404a0);
    void* result = 0;
    uint32_t probes = 0x8000;
    uint32_t index = static_cast<uint32_t>(key >> 4) & 0x7fff;

    while (remaining != 0 && probes != 0) {
        void* entry = reinterpret_cast<void* const*>(base)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(base + 0x240498)) {
            if (*reinterpret_cast<const uintptr_t*>(static_cast<const uint8_t*>(entry) + 0x38) == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index = (index * 5 + 1) & 0x7fff;
        --probes;
    }

    return result;
}
}   // namespace f4m_140006f70

// @f4 0x140006ff0
namespace f4m_140006ff0 {
void* FUN_140006ff0(void* self, uintptr_t key)
{
    unsigned char* table = static_cast<unsigned char*>(self);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(table + 0x224a0);
    uint32_t index = static_cast<uint32_t>(key >> 4) & 0x7ff;
    void* result = 0;
    uint32_t probes = 0x800;

    while (remaining != 0) {
        if (probes == 0)
            break;

        void* entry = reinterpret_cast<void* const*>(table)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(table + 0x22498)) {
            if (*reinterpret_cast<const uintptr_t*>(
                    static_cast<const unsigned char*>(entry) + 0x38) == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index *= 5;
        --probes;
        ++index;
        index &= 0x7ff;
    }

    return result;
}
}   // namespace f4m_140006ff0
