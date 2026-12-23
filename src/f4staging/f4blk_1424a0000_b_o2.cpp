// src/f4staging/f4blk_1424a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1424ab070
namespace f4m_1424ab070 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1424ab070(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1424ab070

// @f4 0x1424ab0f0
namespace f4m_1424ab0f0 {
void FUN_1424abb20(void* object);

struct Entry16_1424ab0f0
{
    void* object;
    void* unk08;
};

struct Owner_1424ab0f0
{
    Entry16_1424ab0f0* entries;
};

void FUN_1424ab0f0(Owner_1424ab0f0* owner, uint32_t index, uint32_t count)
{
    Entry16_1424ab0f0* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_1424abb20(entry->object);
        ++entry;
    }
}
}   // namespace f4m_1424ab0f0

// @f4 0x1424ab1c0
namespace f4m_1424ab1c0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1424ab1c0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1424ab1c0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1424ab1c0

// @f4 0x1424ab220
namespace f4m_1424ab220 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1424a9e80(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_1424ab220(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_1424a9e80(destination, &found->value);
    return result;
}
}   // namespace f4m_1424ab220

// @f4 0x1424ab2e0
namespace f4m_1424ab2e0 {
// BSTScatterTableEntry<BSPathingRequest*, BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPathingRequest* and values BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1424ab2e0

// @f4 0x1424ab340
namespace f4m_1424ab340 {
// 198 B: spin-locked pop of a refcounted linked-list head with deferred release,
// guarded unlock (mfence + xchg 0), returning whether a head existed.
struct Node {
    volatile long refs;
    unsigned char pad[0x1C];
    Node* next20;
};

struct S {
    unsigned char pad[0x50];
    Node* head50;
    void* field58;
    unsigned char pad60[0x10];
    volatile long lock70;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern void FUN_1424a9f00(void* a, Node* b);

// src: reasoned name (spin-locked head pop with deferred release)
bool FUN_1424ab340(S* self, void* arg2)
{
    unsigned spins = 0;
    if (_InterlockedCompareExchange(&self->lock70, 1, 0) != 0) {
        do {
            if (spins < 10000u) {
                spins++;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&self->lock70, 1, 0) != 0);
    }
    _mm_mfence();
    Node* head = self->head50;
    bool had = head != 0;
    FUN_1424a9f00(arg2, head);
    if (had) {
        _InterlockedDecrement(&head->refs);
        Node* next = head->next20;
        if (next != 0)
            self->head50 = next;
        else {
            self->head50 = 0;
            self->field58 = &self->head50;
        }
    }
    if (&self->lock70 != 0) {
        _mm_mfence();
        _InterlockedExchange(&self->lock70, 0);
    }
    return had;
}
}   // namespace f4m_1424ab340

// @f4 0x1424ab460
namespace f4m_1424ab460 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1424ab460(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1424ab460

// @f4 0x1424ab4f0
namespace f4m_1424ab4f0 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize18(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x20)->MoveItems(items, dest, source, count, 0x18);
}
}   // namespace f4m_1424ab4f0

// @f4 0x1424ab530
namespace f4m_1424ab530 {
struct LockFreeQueue_1424ab530 {
    void* items[0x200];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_1424ab530();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_1424ab530::FUN_1424ab530() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x1ff];
            items[head & 0x1ff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x1ff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x1ff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_1424ab530

// @f4 0x1424ab5f0
namespace f4m_1424ab5f0 {
// Does nothing (an empty override or callback).
void FUN_1424ab5f0()
{
}
}   // namespace f4m_1424ab5f0

// @f4 0x1424ab600
namespace f4m_1424ab600 {
void FUN_1424ab600(void *object) {
  char *bytes = static_cast<char *>(object);
  if (bytes[0x74] == 0) {
    HANDLE event = *reinterpret_cast<HANDLE *>(bytes + 0x68);
    ResetEvent(event);
    bytes[0x74] = 1;
  }
}
}   // namespace f4m_1424ab600

// @f4 0x1424ab650
namespace f4m_1424ab650 {
void FUN_1424ac420();

void FUN_1424ab650(void)
{
    FUN_1424ac420();
    return;
}
}   // namespace f4m_1424ab650

// @f4 0x1424ab660
namespace f4m_1424ab660 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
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
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    volatile long iRefCount;   // 00
};

// src: PC_PDB_2019 (PathingTaskData, reduced to the members used here)
class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    void Process();

    char unk04[0x1c];
    PathingTaskData* pNextTask;   // 20: link in the server's task queue
    char unk28[0x43];
    bool bRequeue;                // 6b: the task wants to run again
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;   // 00
};

namespace {

// src: PC_PDB_2019 (PathManagerServer, BSPathManager.cpp; reduced to the task queue)
class PathManagerServer
{
public:
    void ProcessTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>& aspTask);

    void* unk00[11];
    PathingTaskData** ppTaskQueueTail;   // 58
    void* unk60[2];
    BSNonReentrantSpinLock kTaskQueueLock;   // 70
};

// src: PC_PDB_2019 0x1424ab660
// Runs a task; a task that asks to run again is appended to the queue, which keeps a reference to it.
void PathManagerServer::ProcessTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>& aspTask)
{
    aspTask->Process();
    if (aspTask->bRequeue) {
        BSNonReentrantSpinLock* pLock = &kTaskQueueLock;
        pLock->Lock();
        aspTask->IncRef();
        aspTask->pNextTask = 0;
        aspTask->bRequeue = false;
        *ppTaskQueueTail = aspTask.get();
        ppTaskQueueTail = &aspTask->pNextTask;
        if (pLock)
            pLock->Unlock();
    }
}

}   // namespace
}   // namespace f4m_1424ab660

// @f4 0x1424ab740
namespace f4m_1424ab740 {
void FUN_1424ac4e0();

void FUN_1424ab740(void)
{
    FUN_1424ac4e0();
    return;
}
}   // namespace f4m_1424ab740

// @f4 0x1424ab750
namespace f4m_1424ab750 {
struct Object_1424ab750
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t FUN_1424ab750(const Object_1424ab750* object)
{
    return object->value;
}
}   // namespace f4m_1424ab750

// @f4 0x1424ab760
namespace f4m_1424ab760 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6C;
};

unsigned int FUN_1424ab760(UnkObject* self) {
    return self->unk6C;
}
}   // namespace f4m_1424ab760

// @f4 0x1424ab770
namespace f4m_1424ab770 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1424ab7f0(void*);

void FUN_1424ab770(Object* apArg1)
{
    FUN_1424ab7f0(&apArg1->m8);
}
}   // namespace f4m_1424ab770

// @f4 0x1424ab780
namespace f4m_1424ab780 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1424ab780
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1424ab780(HashTableHeader_1424ab780* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1424ab780

// @f4 0x1424ab7f0
namespace f4m_1424ab7f0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1424ab7f0 { uint64_t key; void* value; ScatterEntry_1424ab7f0* next; };

struct ScatterTable_1424ab7f0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1424ab7f0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1424ab7f0* entries;

    __forceinline ScatterEntry_1424ab7f0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_1424ab7f0* result = 0;
        if (entries) {
            ScatterEntry_1424ab7f0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_1424ab7f0(ScatterTable_1424ab7f0* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_1424ab7f0

// @f4 0x1424aba10
namespace f4m_1424aba10 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1424abe40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1424aba10(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_1424abe40(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1424aba10

// @f4 0x1424abb20
namespace f4m_1424abb20 {
class MemoryManager;

struct ReferencedResourceStorag1424abb20 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1424a53b0(ReferencedResourceStorag1424abb20* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1424abb20(ReferencedResourceStorag1424abb20* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_1424a53b0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1424abb20

// @f4 0x1424abb70
namespace f4m_1424abb70 {
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer {
    unsigned char InternalA[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    SmallArrayBuffer Buffer;
};

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>  // src: PDB 1.10.155
struct BSTArray_BSActorPathingMessage {
    SmallArrayCore Core;
    char pad[0x10];
    BSTArrayBase Base;
};

extern "C" {
// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::DestructItems  // src: PDB 1.10.155
void FUN_14000df10(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany);
}

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::Remove  // src: PDB 1.10.155
void FUN_1424abb70(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t iSize = pThis->Base.size;
    if (aiHowMany == iSize) {
        void* pBuffer;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pBuffer = (void*)&pThis->Core.Buffer;
        else
            pBuffer = pThis->Core.Buffer.pExternal;

        if (pBuffer != nullptr) {
            FUN_14000df10(pThis, 0, iSize);
            pThis->Base.size = 0;
        }
    } else {
        FUN_14000df10(pThis, aiIndex, aiHowMany);
        uint32_t count = pThis->Base.size - aiIndex - aiHowMany;
        unsigned __int64 pExternal;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pExternal = reinterpret_cast<unsigned __int64>(&pThis->Core.Buffer);
        else
            pExternal = reinterpret_cast<unsigned __int64>(pThis->Core.Buffer.pExternal);

        pThis->Base.MoveItems(reinterpret_cast<void*>(pExternal), aiIndex, aiIndex + aiHowMany, count, 0x18u);
        pThis->Base.size -= aiHowMany;
    }
}
}   // namespace f4m_1424abb70

// @f4 0x1424abc20
namespace f4m_1424abc20 {
struct UnkTable_1424abc20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1424abc20
{
    uint64_t unk00;
    UnkTable_1424abc20 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1424a87d0(UnkTable_1424abc20* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1424abc20(UnkOwner_1424abc20* owner, uint64_t* key)
{
    UnkTable_1424abc20* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1424a87d0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1424abc20

// @f4 0x1424abc70
namespace f4m_1424abc70 {
uintptr_t FUN_1424a87d0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1424abc70(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1424a87d0(self, a, b, c, scratch);
}
}   // namespace f4m_1424abc70

// @f4 0x1424abc90
namespace f4m_1424abc90 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_1424abc90(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1424abc90

// @f4 0x1424abd10
namespace f4m_1424abd10 {
struct HashMap_1424abd10
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1424a87d0(HashMap_1424abd10* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1424abd10(HashMap_1424abd10* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1424a87d0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1424abd10

// @f4 0x1424abd60
namespace f4m_1424abd60 {
struct PoolBlock_1424abd60
{
    void* items[32];
    PoolBlock_1424abd60* next;
};

struct BlockPool_1424abd60
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1424abd60** tailLink;
    PoolBlock_1424abd60* current;
    PoolBlock_1424abd60* freeList;
    void** cursor;
    PoolBlock_1424abd60* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_1424abd60* pool, size_t size);

void** FUN_1424abd60(BlockPool_1424abd60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1424abd60* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1424abd60*)FUN_141b138a0(pool, sizeof(PoolBlock_1424abd60));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1424abd60

// @f4 0x1424abdf0
namespace f4m_1424abdf0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_1424abdf0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1424abdf0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 72);
}
}   // namespace f4m_1424abdf0

// @f4 0x1424abe40
namespace f4m_1424abe40 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1424ab2e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1424abe40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1424ab2e0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1424abe40

// @f4 0x1424abf90
namespace f4m_1424abf90 {
struct HashMap_1424abf90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1424a9180(HashMap_1424abf90* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1424aba10(HashMap_1424abf90* map);

void FUN_1424abf90(HashMap_1424abf90* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1424a9180(map, map->entries, keyHash, key, value, &result))
        FUN_1424aba10(map);
}
}   // namespace f4m_1424abf90
