// src/f4staging/f4blk_140670000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140674180
namespace f4m_140674180 {
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_FG_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_FG_DBTraits* g_1459de828;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSingleton::KillSDM()
{
    if (g_1459de828) {
        g_1459de828->~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
        g_1459de828 = nullptr;
    }
}
}   // namespace f4m_140674180

// @f4 0x1406741b0
namespace f4m_1406741b0 {
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_TRI_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_TRI_DBTraits* g_1458d08a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSingleton::KillSDM()
{
    if (g_1458d08a0) {
        g_1458d08a0->~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
        g_1458d08a0 = nullptr;
    }
}
}   // namespace f4m_1406741b0

// @f4 0x1406741e0
namespace f4m_1406741e0 {
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_FG_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_FG_DBTraits* g_1459de828;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>>>>
struct BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSDMBase::KillSDM()
{
    if (g_1459de828) {
        g_1459de828->~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
        g_1459de828 = nullptr;
    }
}
}   // namespace f4m_1406741e0

// @f4 0x140674210
namespace f4m_140674210 {
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_TRI_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_TRI_DBTraits* g_1458d08a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>>>
struct BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSDMBase::KillSDM()
{
    if (g_1458d08a0) {
        g_1458d08a0->~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
        g_1458d08a0 = nullptr;
    }
}
}   // namespace f4m_140674210

// @f4 0x1406743f0
namespace f4m_1406743f0 {
// Fixed-size lock-free ring of 1024 pointer slots with read, write and reclaim cursors.
struct Ring1406743f0
{
    void* slots[0x400];
    volatile long readIndex;      // 2000
    uint8_t pad2004[0x2080 - 0x2004];
    volatile long reclaimIndex;   // 2080
    uint8_t pad2084[0x2100 - 0x2084];
    volatile long writeIndex;     // 2100

    void* FUN_1406743f0();
};

// src: reasoned name unknown; kept as the placeholder.
// Takes the next item out of the ring, then advances the reclaim cursor over emptied slots.
void* Ring1406743f0::FUN_1406743f0()
{
    long idx;
    for (;;)
    {
        idx = readIndex;
        if (idx == writeIndex)
            return 0;
        if (_InterlockedCompareExchange(&readIndex, idx + 1, idx) == idx)
            break;
    }
    void* item = slots[(uint32_t)idx & 0x3ff];
    slots[(uint32_t)idx & 0x3ff] = 0;

    long cur = reclaimIndex;
    while (slots[(uint32_t)reclaimIndex & 0x3ff] == 0 && reclaimIndex != readIndex)
    {
        if (_InterlockedCompareExchange(&reclaimIndex, cur + 1, cur) != cur)
            break;
        cur = reclaimIndex;
    }
    return item;
}
}   // namespace f4m_1406743f0

// @f4 0x1406744b0
namespace f4m_1406744b0 {
// Does nothing (an empty override or callback).
void FUN_1406744b0()
{
}
}   // namespace f4m_1406744b0

// @f4 0x1406744c0
namespace f4m_1406744c0 {
// Does nothing (an empty override or callback).
void FUN_1406744c0()
{
}
}   // namespace f4m_1406744c0

// @f4 0x1406744d0
namespace f4m_1406744d0 {
extern "C" bool FUN_141b6e600(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void FUN_140673ba0(void* self, void* arg2, void* arg3);

extern "C" void FUN_1406744d0(void* self, void* arg2, uint8_t arg3, uint32_t arg4, void* arg5)
{
    if (!FUN_141b6e600(arg2, arg3, arg4, arg5)) {
        FUN_140673ba0(self, arg2, arg5);
    }
}
}   // namespace f4m_1406744d0

// @f4 0x140674520
namespace f4m_140674520 {
extern "C" bool FUN_141b6e600(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void FUN_140673c50(void* self, void* arg2, void* arg3);

extern "C" void FUN_140674520(void* self, void* arg2, uint8_t arg3, uint32_t arg4, void* arg5)
{
    if (!FUN_141b6e600(arg2, arg3, arg4, arg5)) {
        FUN_140673c50(self, arg2, arg5);
    }
}
}   // namespace f4m_140674520

// @f4 0x140674570
namespace f4m_140674570 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void FUN_141b3f290(void* self, void* a);
extern "C" char DAT_142c9e550[];

struct Cls_140674570 {
    uint8_t unk00[0x208];
    void* ptr208;
};

extern "C" void FUN_140674570(Cls_140674570* self, void* arg)
{
    void* r = FUN_141b41fe0(reinterpret_cast<uint8_t*>(arg) + 8);
    uint32_t n = *reinterpret_cast<uint32_t*>(arg);
    FUN_1400431d0(reinterpret_cast<char*>(self), 0x208, DAT_142c9e550, n - 1, r);
    void* p = self->ptr208;
    FUN_141b3f290(p, self);
}
}   // namespace f4m_140674570

// @f4 0x140674610
namespace f4m_140674610 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool FUN_140674610(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_140674610

// @f4 0x1406746b0
namespace f4m_1406746b0 {
extern "C" __declspec(dllimport) void Sleep(unsigned long dwMilliseconds);

struct WaitNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    WaitNode* next;
};

struct SpinQueue {
    volatile long lock;
    uint32_t unk04;
    WaitNode* head;
    WaitNode** tail;
};

// Pop the first queued node while holding the queue's spin lock.
bool FUN_1406746b0(SpinQueue* q, WaitNode** out) {
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&q->lock, 1, 0) != 0) {
        if (spins < 10000u) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    WaitNode* node = q->head;
    bool got;
    if (node != nullptr) {
        *out = node;
        q->head = node->next;
        node->next = nullptr;
        got = true;
        if (q->head == nullptr)
            q->tail = &q->head;
    } else {
        got = false;
    }
    _mm_mfence();
    _InterlockedExchange(&q->lock, 0);
    return got;
}
}   // namespace f4m_1406746b0

// @f4 0x140674c80
namespace f4m_140674c80 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674c80 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674c80 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_140674c80* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_140674c80** ppSlot;
    Entry_140674c80* pEntry;
};

struct LightLock_140674c80 {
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

struct AutoLightLock_140674c80 {
    LightLock_140674c80* pLock;
    explicit AutoLightLock_140674c80(LightLock_140674c80& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674c80() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_140674c80 {
    const char* pData;
    BSFixedString_140674c80& operator=(const BSFixedString_140674c80& rhs);
};

struct CArgs_140674c80 {
    uint8_t bFlag;
    BSFixedString_140674c80 str;
};

} // namespace BSResource

extern "C" {
void __fastcall FUN_140672c80(void* streamer, BSResource::StreamRequest_140674c80** appDeadHead);
BSResource::StreamRequest_140674c80* __fastcall FUN_140677b40(void* streamer, const BSResource::Entry_140674c80* entry);
void* __fastcall FUN_141b41ed0(void* dst, const void* src);
BSResource::StreamRequest_140674c80* __fastcall FUN_14066e160(BSResource::StreamRequest_140674c80* node);
void __fastcall FUN_140675b30(BSResource::StreamRequest_140674c80* node);
void __fastcall FUN_140675a40(void* streamer, BSResource::StreamRequest_140674c80*& arpDeadHead);
}

inline BSResource::BSFixedString_140674c80& BSResource::BSFixedString_140674c80::operator=(const BSResource::BSFixedString_140674c80& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_140674c80 {
    uint8_t pad00[0x2000];
    StreamRequest_140674c80 aRequests[1];
    uint8_t padMid[0xc3c0];
    CArgs_140674c80 aArgs[512];
    LightLock_140674c80 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674c80* pBestNode;
    StreamRequest_140674c80* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674c80* PopMatchingEntry(const Entry_140674c80* apEntry, CArgs_140674c80& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x140674c80
Entry_140674c80* Streamer_140674c80::PopMatchingEntry(const Entry_140674c80* apEntry, CArgs_140674c80& arArgs) {
    Entry_140674c80* pResult = 0;
    StreamRequest_140674c80* pDeadHead = 0;
    FUN_140672c80(this, &pDeadHead);
    {
        AutoLightLock_140674c80 guard(kLock);
        StreamRequest_140674c80* pReq = FUN_140677b40(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            arArgs = aArgs[static_cast<uint32_t>(pReq - aRequests)];
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = FUN_14066e160(pReq);
            }
            FUN_140675b30(pReq);
            StreamRequest_140674c80** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_140674c80* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    FUN_140675a40(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674c80
