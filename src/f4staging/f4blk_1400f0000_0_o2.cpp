// src/f4staging/f4blk_1400f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1400f0110
namespace f4m_1400f0110 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400f0110 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1400f0110 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400f0110* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1400f0110** ppSlot;
    Entry_1400f0110* pEntry;
};

struct LightLock_1400f0110 {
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

struct AutoLightLock_1400f0110 {
    LightLock_1400f0110* pLock;
    explicit AutoLightLock_1400f0110(LightLock_1400f0110& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400f0110() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1400f0110 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall FUN_1400ede80(void* streamer, BSResource::StreamRequest_1400f0110** appDeadHead);
BSResource::StreamRequest_1400f0110* __fastcall FUN_1400f39e0(void* streamer, const BSResource::Entry_1400f0110* entry);
BSResource::Entry_1400f0110* __fastcall FUN_1400ecef0(void* streamer, BSResource::StreamRequest_1400f0110* req, BSResource::CArgs_1400f0110* dst);
BSResource::StreamRequest_1400f0110* __fastcall FUN_1400e76f0(BSResource::StreamRequest_1400f0110* node);
void __fastcall FUN_1400f24a0(BSResource::StreamRequest_1400f0110* node);
void __fastcall FUN_1400f2010(void* streamer, BSResource::StreamRequest_1400f0110*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1400f0110 {
    uint8_t pad00[0x11400];
    LightLock_1400f0110 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400f0110* pBestNode;
    StreamRequest_1400f0110* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1400f0110* PopMatchingEntry(const Entry_1400f0110* apEntry, CArgs_1400f0110& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400f0110
Entry_1400f0110* Streamer_1400f0110::PopMatchingEntry(const Entry_1400f0110* apEntry, CArgs_1400f0110& arArgs) {
    Entry_1400f0110* pResult = 0;
    StreamRequest_1400f0110* pDeadHead = 0;
    FUN_1400ede80(this, &pDeadHead);
    {
        AutoLightLock_1400f0110 guard(kLock);
        StreamRequest_1400f0110* pReq = FUN_1400f39e0(this, apEntry);
        if (pReq) {
            pResult = FUN_1400ecef0(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = FUN_1400e76f0(pReq);
            }
            FUN_1400f24a0(pReq);
            StreamRequest_1400f0110** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1400f0110* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    FUN_1400f2010(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1400f0110

// @f4 0x1400f0230
namespace f4m_1400f0230 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400f0230 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1400f0230 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400f0230* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1400f0230** ppSlot;
    Entry_1400f0230* pEntry;
};

struct LightLock_1400f0230 {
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

struct AutoLightLock_1400f0230 {
    LightLock_1400f0230* pLock;
    explicit AutoLightLock_1400f0230(LightLock_1400f0230& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400f0230() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1400f0230 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall FUN_1400edff0(void* streamer, BSResource::StreamRequest_1400f0230** appDeadHead);
BSResource::StreamRequest_1400f0230* __fastcall FUN_1400f3a60(void* streamer, const BSResource::Entry_1400f0230* entry);
BSResource::Entry_1400f0230* __fastcall FUN_1400ecf90(void* streamer, BSResource::StreamRequest_1400f0230* req, BSResource::CArgs_1400f0230* dst);
BSResource::StreamRequest_1400f0230* __fastcall FUN_1400e7760(BSResource::StreamRequest_1400f0230* node);
void __fastcall FUN_1400f2640(BSResource::StreamRequest_1400f0230* node);
void __fastcall FUN_1400f2120(void* streamer, BSResource::StreamRequest_1400f0230*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1400f0230 {
    uint8_t pad00[0x22400];
    LightLock_1400f0230 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400f0230* pBestNode;
    StreamRequest_1400f0230* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1400f0230* PopMatchingEntry(const Entry_1400f0230* apEntry, CArgs_1400f0230& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400f0230
Entry_1400f0230* Streamer_1400f0230::PopMatchingEntry(const Entry_1400f0230* apEntry, CArgs_1400f0230& arArgs) {
    Entry_1400f0230* pResult = 0;
    StreamRequest_1400f0230* pDeadHead = 0;
    FUN_1400edff0(this, &pDeadHead);
    {
        AutoLightLock_1400f0230 guard(kLock);
        StreamRequest_1400f0230* pReq = FUN_1400f3a60(this, apEntry);
        if (pReq) {
            pResult = FUN_1400ecf90(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = FUN_1400e7760(pReq);
            }
            FUN_1400f2640(pReq);
            StreamRequest_1400f0230** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1400f0230* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    FUN_1400f2120(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1400f0230

// @f4 0x1400f0350
namespace f4m_1400f0350 {
class DispatchInterface1400f0350_83 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140405e50(uint64_t);
uint64_t FUN_140405810(uint64_t, uint64_t, uint8_t);
uint64_t FUN_1400faac0(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t, uint64_t);
uint64_t FUN_1403f4d20(uint64_t, uint8_t);

extern uint64_t DAT_145aa4288;

void FUN_1400f0350(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_140405e50(value1);
        if (!(callResult1 != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            FUN_140405810(value4, value3, 1);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            const uint64_t value7 = DAT_145aa4288;
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6 + 0xb8);
            FUN_1400faac0(value7, value6, value8, 0, 0, 0);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            FUN_1403f4d20(value10, 1);
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        if (!(value3 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
            const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue5 != 0)) {
                const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value3);
                reinterpret_cast<DispatchInterface1400f0350_83*>(value3)->Invoke();
                return;
            }
            return;
        }
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value2 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
        const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue4 != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value2);
            reinterpret_cast<DispatchInterface1400f0350_83*>(value2)->Invoke();
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_1400f0350

// @f4 0x1400f0440
namespace f4m_1400f0440 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400f0440 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400f0440* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400f0440 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400f0440* head;         // +0x08
    LinkNode_1400f0440** tail;        // +0x10 slot the next node is linked into
};

void FUN_1400f0440(LinkQueue_1400f0440* queue, LinkNode_1400f0440* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400f0440

// @f4 0x1400f04e0
namespace f4m_1400f04e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueItem
{
    void* payload[3];
    QueueItem* next;
};

struct WorkQueue
{
    volatile long lockWord;
    QueueItem* head;
    QueueItem** tailLink;

    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&lockWord, 1, 0) != 0)
        {
            if (attempts < 10000)
            {
                ++attempts;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lockWord, 0);
    }
};

void FUN_1400f04e0(WorkQueue* queue, QueueItem* item)
{
    if (item)
    {
        queue->Lock();
        *queue->tailLink = item;
        queue->tailLink = &item->next;
        queue->Unlock();
    }
}
}   // namespace f4m_1400f04e0

// @f4 0x1400f0580
namespace f4m_1400f0580 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400f0580 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400f0580* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400f0580 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400f0580* head;         // +0x08
    LinkNode_1400f0580** tail;        // +0x10 slot the next node is linked into
};

void FUN_1400f0580(LinkQueue_1400f0580* queue, LinkNode_1400f0580* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400f0580

// @f4 0x1400f0620
namespace f4m_1400f0620 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400f0620 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400f0620* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400f0620 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400f0620* head;         // +0x08
    LinkNode_1400f0620** tail;        // +0x10 slot the next node is linked into
};

void FUN_1400f0620(LinkQueue_1400f0620* queue, LinkNode_1400f0620* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400f0620

// @f4 0x1400f06c0
namespace f4m_1400f06c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400f06c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400f06c0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400f06c0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400f06c0* head;         // +0x08
    LinkNode_1400f06c0** tail;        // +0x10 slot the next node is linked into
};

void FUN_1400f06c0(LinkQueue_1400f06c0* queue, LinkNode_1400f06c0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400f06c0

// @f4 0x1400f08f0
namespace f4m_1400f08f0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1400f08f0: returns a static object that is built on first use; a state word makes the first use thread-safe
// (0 not started, 1 being built, 2 done): the first caller marks it busy, the others wait until it is done.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class StaticObject;

void FUN_140d54140(StaticObject* object);   // the object's constructor

extern uint32_t DAT_1458d0844;       // the state of the first use
extern uint32_t DAT_1458d085c;       // guard bit of the object
extern StaticObject DAT_1458d0848;   // the object
void FUN_142b554b0();                // the object's destructor, run at exit
int FUN_142936bcc(void (*function)());          // atexit

StaticObject* FUN_1400f08f0()
{
    uint32_t state = DAT_1458d0844;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(&DAT_1458d0844), 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            do
            {
                uint32_t milliseconds;
                if (spinCount < 10000)
                {
                    ++spinCount;
                    milliseconds = 0;
                }
                else
                {
                    milliseconds = 1;
                }
                Sleep(milliseconds);
                state = DAT_1458d0844;
            } while (state == 1);
        }
    }
    if ((DAT_1458d085c & 1) == 0)
    {
        DAT_1458d085c |= 1;
        FUN_140d54140(&DAT_1458d0848);
        FUN_142936bcc(FUN_142b554b0);
    }
    if (state == 0)
    {
        _mm_mfence();
        DAT_1458d0844 = 2;
    }
    return &DAT_1458d0848;
}
}   // namespace f4m_1400f08f0
