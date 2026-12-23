// src/f4staging/f4blk_141ac0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>

// @f4 0x141aca2e0
namespace f4m_141aca2e0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct BackgroundTaskThread {
    char pad00[0x58];
    void* finishedEvent;
    char pad60;
    bool stopped;
};

struct BackgroundTaskOwner {
    char pad000[0x1a0];
    BackgroundTaskThread* thread;
};

extern char DAT_145c08da0[];
void FUN_141acd110(BackgroundTaskOwner* owner, int type, void* arg0, void* arg1, void* arg2, void* arg3, void* callback);

// src: reasoned name (posts a request to the worker thread, then waits on its event)
void BackgroundTaskOwner_PostAndWait(BackgroundTaskOwner* owner)
{
    if (owner->thread && !owner->thread->stopped) {
        FUN_141acd110(owner, 0x20, 0, 0, 0, 0, DAT_145c08da0);
        WaitForSingleObject(owner->thread->finishedEvent, 0xFFFFFFFF);
    }
}
}   // namespace f4m_141aca2e0

// @f4 0x141aca350
namespace f4m_141aca350 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

struct Worker_141aca350 {
    char unk00[0x40];
    int active;        // 40
    char unk44[0xc];
    void* semaphore;   // 50
    char unk58[9];
    bool waiting;      // 61
};

struct Object_141aca350 {
    char unk000[0x1a0];
    Worker_141aca350* worker;  // 1a0
};

// src: Windows import (ReleaseSemaphore); wakes the worker once when it is active and waiting. Name unknown.
void FUN_141aca350(const Object_141aca350* object)
{
    Worker_141aca350* worker = object->worker;
    if (worker && worker->active && worker->waiting) {
        ReleaseSemaphore(worker->semaphore, 1, 0);
    }
}
}   // namespace f4m_141aca350

// @f4 0x141aca390
namespace f4m_141aca390 {
// The part's setting at +0x64.  src: reasoned name
struct Part {
    char unknown000[0x64];
    uint32_t setting;
};

// An object with an optional part at +0x1a0.  src: reasoned name
struct Owner {
    char unknown000[0x1a0];
    Part* part;

    void FUN_141aca390(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_141aca390(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_141aca390

// @f4 0x141aca3b0
namespace f4m_141aca3b0 {
struct Obj {
    char m_pad_0x0[0x1a0];
    char* m_value;
};

int FUN_141aca3b0(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x64) : 0; }
}   // namespace f4m_141aca3b0

// @f4 0x141aca530
namespace f4m_141aca530 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x228];
    void* m228; // +0x228
};

struct Object2
{
    unsigned int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
};

struct StackObj50
{
    void* m0; // +0x0
};

void FUN_141aca5d0(Object*, void*, void*, float, int, void*);

void FUN_141aca530(Object* apArg1, Object2* apArg2, void* apArg3, float apArg4, int apArg5, void* apArg6)
{
    StackObj50 tmp;
    void* value = apArg1->m228;
    tmp.m0 = 0;
    if (value != 0)
    {
        if ((((unsigned char (*)(void*, void*))value)(apArg3, &tmp)) != 0)
        {
            FUN_141aca5d0(apArg1, apArg2, tmp.m0, apArg4, apArg5, apArg6);
            return;
        }
    }
    apArg2->m0 = 0xffffffff;
    apArg2->m4 = 0x0; apArg2->m4_hi = 0x0;
}
}   // namespace f4m_141aca530

// @f4 0x141aca790
namespace f4m_141aca790 {
struct Request {
    uint8_t unk00[0x14];
    uint32_t type;
};

struct Task {
    uint8_t unk00[0x90];
    uint32_t id;
};

struct TaskHandle {
    uint32_t id;
    uint16_t generation;
    uint16_t unk06;
};

extern volatile long DAT_145b0d218;
extern uint8_t DAT_145b0d280;
extern uint8_t DAT_145c08da0;

Task* FUN_141ad3d50(Request* request, uint32_t flags, uint32_t serial);
void FUN_141ad53c0(uint32_t id, uint32_t type, void* table, void* list);

struct TaskQueue {
    bool FUN_141aca790(TaskHandle* handle, Request* request, uint32_t flags);
    void FUN_141acd110(uint32_t message, uint32_t id, void* data, Task* task, void* extra, void* tag);

    uint8_t unk00[0x58];
    uint8_t list[8];
};

// Creates a task for the request and posts its start message.
bool TaskQueue::FUN_141aca790(TaskHandle* handle, Request* request, uint32_t flags) {
    uint32_t serial = _InterlockedIncrement(&DAT_145b0d218);
    Task* task = FUN_141ad3d50(request, flags, serial);
    if (task) {
        FUN_141ad53c0(task->id, request->type, &DAT_145b0d280, list);
        FUN_141acd110(0x16, task->id, 0, task, 0, &DAT_145c08da0);
        TaskHandle result;
        result.id = task->id;
        result.generation = 0;
        *handle = result;
    }
    return task != 0;
}
}   // namespace f4m_141aca790

// @f4 0x141acab90
namespace f4m_141acab90 {
class NiAVObject;              // src: PDB 1.10.155
class BSISoundOutputModel;     // src: PDB 1.10.155

// CRC of the object pointer, written to apCRC.  src: PC_PDB_2019 0x141b10830
void FUN_141b10830(unsigned int* apCRC, NiAVObject const* apValue, unsigned int auiSeed);

// Value functor that drops the value it replaced.  src: PC_PDB_2019
struct NoOpPreviousValueFunctor {};

// Stores aKey/aValue in the entry the hash selects.  src: PC_PDB_2019 0x141ada930
char FUN_141ada930(void* apKernel, void* apEntries, unsigned int auiHash,
                   NiAVObject const* const* apKey, BSISoundOutputModel const* const* apValue,
                   NoOpPreviousValueFunctor* apPreviousValueFunctor);

// Grows the entry table.  src: PC_PDB_2019 0x141ae7200
void FUN_141ae7200(void* apKernel);

// The table a scatter-table map keeps; its kernel follows the map's traits base.
class BSTScatterTableKernel {
public:
    unsigned char ucTraits;   // +0x00
    unsigned int uiSize;      // +0x04
    unsigned int uiFree;      // +0x08
    unsigned int uiLastFree;  // +0x0C
    void* pTerminator;        // +0x10
    void* pvAllocator;        // +0x18
    void* pTable;             // +0x20
};

// src: PC_PDB_2019 (BSTHashMap<Key,Value,BSTDefaultScatterTable>)
template <class Key, class Value>
class BSTHashMap {
public:
    void* pTraits;                 // +0x00
    BSTScatterTableKernel Table;   // +0x08
};

class BSGameSound;    // src: PDB 1.10.155
class BSSoundInfo;    // src: PDB 1.10.155

class BSAudioManager {
public:
    void RegisterObjectOutputOverride(NiAVObject const* apObj, BSISoundOutputModel const* apAlternateOutput);
    // src: PC_PDB_2019 0x141acab90

    int iMessageListIndex;                                     // 0x000
    int iMessageProcessingListIndex;                           // 0x004
    void* pMessages[2];                                        // 0x008
    void* pFreeMessages;                                       // 0x018
    void* pGarbageMessages;                                    // 0x020
    BSTHashMap<unsigned int, BSGameSound*> SoundMap;           // 0x028
    BSTHashMap<unsigned int, BSSoundInfo*> SoundStateMap;      // 0x058
    BSTHashMap<unsigned int, void*> MovingRefrMap;             // 0x088
    BSTHashMap<NiAVObject const*, BSISoundOutputModel const*> OutputOverrideMap;  // 0x0B8
};

// The lock the output override map is written under.  src: PC_PDB_2019 (anonymous namespace, 0x145b0d400)
extern BSSpinLock DAT_145b0d400;

void BSAudioManager::RegisterObjectOutputOverride(NiAVObject const* apObj, BSISoundOutputModel const* apAlternateOutput)
{
    if (!apObj)
        return;

    unsigned int uiCRC;
    NoOpPreviousValueFunctor previousValueFunctor;

    NiAVObject const* pObject = apObj;          // the object the hash is taken from
    DAT_145b0d400.Lock();
    BSTScatterTableKernel& table = OutputOverrideMap.Table;
    FUN_141b10830(&uiCRC, pObject, 0);
    unsigned int uiHash = uiCRC;                // the hash the table probes with
    while (!FUN_141ada930(&table, table.pTable, uiHash, &apObj, &apAlternateOutput, &previousValueFunctor))
        FUN_141ae7200(&table);
    DAT_145b0d400.Unlock();
}
}   // namespace f4m_141acab90

// @f4 0x141acac80
namespace f4m_141acac80 {
// Acquires the global lock.  src: reasoned name
extern "C" void FUN_1400244d0(BSSpinLock* aLock, unsigned int aUnused);

// Computes the lookup hash into the caller's slot.  src: reasoned name
extern "C" void FUN_141b10830(unsigned int* aOut, unsigned long long aKey, bool aFlag);

// The global table lock.  src: reasoned name
extern "C" BSSpinLock DAT_145b0d400;

// One chained hash node: key, payload, next link.
// src: reasoned name
struct HashNode
{
    unsigned long long m_uiKey;  // +0x00
    void* m_pValue;              // +0x08
    HashNode* m_pNext;           // +0x10
};

// The chained hash table.
// src: reasoned name
struct HashTable
{
    char pad0[0xC4];
    unsigned int m_uiMask;       // +0xC4
    unsigned int m_uiCount;      // +0xC8
    char padCC[0x04];
    HashNode* m_pSentinel;       // +0xD0
    char padD8[0x08];
    HashNode* m_pBuckets;        // +0xE0
};

// Removes the node holding the key from the table's bucket chain.
// src: reasoned name
void FUN_141acac80(HashTable* self, unsigned long long aKey)
{
    FUN_1400244d0(&DAT_145b0d400, 0);

    unsigned int hash;
    FUN_141b10830(&hash, aKey, false);

    HashNode* buckets = self->m_pBuckets;
    if (buckets != NULL)
    {
        unsigned int index = hash & (self->m_uiMask - 1);
        HashNode* bucket = &buckets[index];
        if (bucket->m_pNext != NULL)
        {
            HashNode* previous = NULL;
            HashNode* node = bucket;
            do
            {
                if (node->m_uiKey == aKey)
                    goto found;
                previous = node;
                node = node->m_pNext;
            } while (node != self->m_pSentinel);
            goto unlock;

        found:

            HashNode* next = node->m_pNext;
            HashNode* sentinel = self->m_pSentinel;
            if (next == sentinel)
            {
                if (previous != NULL)
                    previous->m_pNext = sentinel;
                node->m_pNext = NULL;
            }
            else
            {
                node->m_pNext = NULL;
                memcpy_s(node, sizeof(HashNode), next, sizeof(HashNode));
                next->m_pNext = NULL;
            }
            ++self->m_uiCount;
        }
    }

unlock:
    uint32_t oldCount = DAT_145b0d400.lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        DAT_145b0d400.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145b0d400.lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145b0d400.lockCount);
    }
}
}   // namespace f4m_141acac80

// @f4 0x141acaee0
namespace f4m_141acaee0 {
struct Member141acaee0 {
    uint64_t value;
};
struct Owner141acaee0 {
    uint8_t pad00[0xf0];
    Member141acaee0 member;   // f0
};
void FUN_141ae3eb0(Member141acaee0* member, void* const* item);

void FUN_141acaee0(Owner141acaee0* owner, void* item)
{
    FUN_141ae3eb0(&owner->member, &item);
}
}   // namespace f4m_141acaee0

// @f4 0x141acaf10
namespace f4m_141acaf10 {
uint64_t FUN_141acd110(uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t);

void FUN_141acaf10(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == 0) {
        return;
    }
    FUN_141acd110(arg1, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x32), 0, 0, arg2, 0, arg3);
    return;
}
}   // namespace f4m_141acaf10

// @f4 0x141acaf50
namespace f4m_141acaf50 {
template <int N>
struct F4Skip {
    F4Skip<N / 2> a;
    F4Skip<N - N / 2> b;
};

template <>
struct F4Skip<1> {
    uint8_t x;
};

struct RenderCommand;

struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

struct S141acaf50 {
    int32_t m_o0;
    F4Skip<4> s4;
    RenderCommandList* m_o8[1];
    F4Skip<0x1fc> s10;
    uint8_t m_o20c;
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t DAT_145c08da0;
RenderCommand* FUN_141ad2080(S141acaf50* a1, uint32_t a2, void* a3, void* a4, void* a5, uint64_t a6, void* a7);

void FUN_141acaf50(S141acaf50* a1, void* a2) {
    if (!a2) {
        return;
    }
    if (a1->m_o20c & 1) {
        DAT_145b0d300.Lock(nullptr);
        RenderCommand* cmd = FUN_141ad2080(a1, 0x33, nullptr, nullptr, a2, 0, &DAT_145c08da0);
        a1->m_o8[a1->m_o0]->PushBack(cmd);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acaf50
