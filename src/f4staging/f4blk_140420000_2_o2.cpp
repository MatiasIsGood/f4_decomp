// src/f4staging/f4blk_140420000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <atomic>

// @f4 0x140422040
namespace f4m_140422040 {
struct SubMap_140422040 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140422040* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_140422040* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_140421e40(SubMap_140422040* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_140422040() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140422040 {
    void* lock;
    AutoWriteLock_140422040(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_140422040() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_140422040 {
    uint32_t prev;
    AutoTag_140422040(uint32_t v) { prev = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~AutoTag_140422040() { DAT_146a8c9c0 = prev; }
};

struct Handler_140422040 {
    uint64_t unk00[4];
    SubMap_140422040* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_140422040::Dispatch(void* a2, void* a3) {
    AutoTag_140422040 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_140422040(), sizeof(SubMap_140422040), 0, false);
        SubMap_140422040* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_140422040 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_140422040(), created, false);
        }
    }
    FUN_140421e40(subMap, a2, a3);
}
}   // namespace f4m_140422040

// @f4 0x140422300
namespace f4m_140422300 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkActorValueEvents_ActorValueChangedEvent* a, const BSTEventSinkActorValueEvents_ActorValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140422300(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& array, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& key, BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140422300

// @f4 0x140422360
namespace f4m_140422360 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140422360(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& array, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140422360

// @f4 0x1404223c0
namespace f4m_1404223c0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1404223c0(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key, BSTEventSinkBSAnimationGraphEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404223c0

// @f4 0x140422420
namespace f4m_140422420 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140422420(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140422420

// @f4 0x140422480
namespace f4m_140422480 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTEventSink<InventoryInterface::CountChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_CountChangedEvent* a, const BSTEventSinkInventoryInterface_CountChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140422480(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& array, BSTEventSinkInventoryInterface_CountChangedEvent*& key, BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140422480

// @f4 0x1404224e0
namespace f4m_1404224e0 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404224e0(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& array, BSTEventSinkInventoryInterface_CountChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404224e0

// @f4 0x140422540
namespace f4m_140422540 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Activation::Event>*, BSTEventSink<Activation::Event>*>: tells whether two items are the same.
struct BSTEventSinkActivation_EventEqualFunctor {
    bool operator()(const BSTEventSinkActivation_Event* a, const BSTEventSinkActivation_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140422540(BSTEventSinkActivation_EventPtrArray& array, BSTEventSinkActivation_Event*& key, BSTEventSinkActivation_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActivation_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140422540

// @f4 0x1404225a0
namespace f4m_1404225a0 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404225a0(BSTEventSinkActivation_EventPtrArray& array, BSTEventSinkActivation_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActivation_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404225a0

// @f4 0x140422600
namespace f4m_140422600 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140422600 {
    void* items[32];
    PointerBlock140422600* next;
};

struct SegmentIterator140422600 {
    void** current;
    PointerBlock140422600* block;

    SegmentIterator140422600(void** position, PointerBlock140422600* owner) : current(position), block(owner) {}
    SegmentIterator140422600(const SegmentIterator140422600& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140422600 {
    void* unk00;
    PointerBlock140422600* readBlock;
    void* unk10;
    PointerBlock140422600* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140422600* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140422600 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140422600(Normalize(writeCursor), 0)
                                         : SegmentIterator140422600(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains_140422600(SegmentedPointerArray140422600* array, void* const* value)
{
    SegmentIterator140422600 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140422600* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace f4m_140422600

// @f4 0x1404226e0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404226e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1404226e0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 2);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1404226e0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404227a0
namespace f4m_1404227a0 {
void FUN_141b0f2e0(void*,void*,bool);
void FUN_141b0f450(void*,int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct SharedBlock_1404227a0 {
    long refCount;
};

struct CacheEntry_1404227a0 {
    uint32_t key;
    uint32_t unk04;
    SharedBlock_1404227a0* shared;
    int64_t handle;
};

struct CacheTable_1404227a0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    CacheEntry_1404227a0* entries;
};

typedef void (*ReleaseCallback_1404227a0)(uint32_t* key, SharedBlock_1404227a0** shared);

int FUN_1404227a0(CacheTable_1404227a0* self, ReleaseCallback_1404227a0 release, bool freeAll)
{
    CacheEntry_1404227a0* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->handle != 0)
            {
                uint32_t key = entry->key;
                release(&key, &entry->shared);
                SharedBlock_1404227a0* shared = entry->shared;
                entry->handle = 0;
                if (shared != nullptr)
                {
                    if (_InterlockedDecrement(&shared->refCount) == 0)
                    {
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, shared, false);
                    }
                }
            }
            ++entry;
        }
        if (freeAll)
        {
            CacheEntry_1404227a0* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, released, false);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_1404227a0

// @f4 0x1404229e0
namespace f4m_1404229e0 {
struct Object;
struct Arg1;
struct Blob2;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Blob2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

void FUN_140d0a110(Object*, unsigned int);

unsigned int FUN_1404229e0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u14 + 0x10;
	if ((v0) > apThis->u10)
	{
	FUN_140d0a110(apThis, v0);
	}
	Blob2* v1 = (Blob2*)((char*)apThis->u8 + (unsigned __int64)apThis->u14);
	(*(Blob2*)((char*)apThis->u8 + (unsigned __int64)apThis->u14)).u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	v1->u8 = apArg1->u8;
	unsigned int v2 = apArg1->uc;
	v1->uc = v2;
	apThis->u14 = v0;
	return v2;
}
}   // namespace f4m_1404229e0

// @f4 0x140422a40
namespace f4m_140422a40 {
// src: PC_PDB_2019 0x140422a40

struct Entry_140422a40 {
    uint16_t key;
    bool     value;
    uint8_t  pad03[5];
    Entry_140422a40* next;
};

struct Table_140422a40 {
    uint32_t uiUnknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry_140422a40* pTerminator;
};

namespace BSCRC32 { void GenerateCRC(uint32_t& auiResult, uint32_t auiKey, uint32_t auiMode); }
extern "C" Entry_140422a40* FUN_14042b3b0(Table_140422a40* apThis, Entry_140422a40* apTable);

bool FUN_140422a40(Table_140422a40* apThis, Entry_140422a40* apTable, uint32_t auiHashValue, uint16_t const& arKey, bool const& arValue, void* apFunctor)
{
    (void)apFunctor;
    bool result = false;
    if (apTable)
    {
        uint32_t uiIndex = (apThis->uiSize - 1) & auiHashValue;
        Entry_140422a40* pEntry = &apTable[uiIndex];
        uint16_t wanted = arKey;

        if (!pEntry->next)
        {
            Entry_140422a40* pOld = pEntry;
            Entry_140422a40* pTerm = apThis->pTerminator;
            pOld->key = wanted;
            pOld->value = arValue;
            pOld->next = pTerm;
            --apThis->uiFree;
            result = true;
        }
        else
        {
            Entry_140422a40* pCur = pEntry;
            do
            {
                if (pCur->key == wanted)
                {
                    pCur->value = arValue;
                    result = true;
                    goto done;
                }
                pCur = pCur->next;
            } while (pCur != apThis->pTerminator);

            Entry_140422a40* pNew = FUN_14042b3b0(apThis, apTable);
            if (pNew)
            {
                uint32_t crc;
                BSCRC32::GenerateCRC(crc, pEntry->key, 0);
                uint32_t uiNewIndex = (apThis->uiSize - 1) & crc;
                Entry_140422a40* pNewEntry = &apTable[uiNewIndex];

                if (pEntry == pNewEntry)
                {
                    Entry_140422a40* pOld = pEntry;
                    Entry_140422a40* pNext = pOld->next;
                    pNew->key = arKey;
                    pNew->value = arValue;
                    pNew->next = pNext;
                    pOld->next = pNew;
                }
                else
                {
                    Entry_140422a40* pPrev = pNewEntry;
                    while (pPrev->next != pEntry)
                        pPrev = pPrev->next;

                    memcpy_s(pNew, sizeof(Entry_140422a40), pEntry, sizeof(Entry_140422a40));
                    pPrev->next = pNew;
                    Entry_140422a40* pOld = pEntry;
                    uint16_t k = arKey;
                    Entry_140422a40* pTerm = apThis->pTerminator;
                    pOld->key = k;
                    pOld->value = arValue;
                    pOld->next = pTerm;
                }
                result = true;
            }
        }
    }
done:
    return result;
}
}   // namespace f4m_140422a40

// @f4 0x140422bd0
namespace f4m_140422bd0 {
struct RefObj_140422bd0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr_140422bd0 {
    RefObj_140422bd0* ptr;

    __forceinline SmartPtr_140422bd0& operator=(const SmartPtr_140422bd0& other) {
        RefObj_140422bd0* old = ptr;
        RefObj_140422bd0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_140422bd0(const SmartPtr_140422bd0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_140422bd0 {
    uint32_t key;
    SmartPtr_140422bd0 value;
    ScatterEntry_140422bd0* next;

    ScatterEntry_140422bd0(const uint32_t& newKey, const SmartPtr_140422bd0& newValue, ScatterEntry_140422bd0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140422bd0;
extern ScatterEntry_140422bd0* FUN_14042b400(ScatterTable_140422bd0* table, ScatterEntry_140422bd0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140422bd0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140422bd0* sentinel;

    bool FUN_140422bd0(ScatterEntry_140422bd0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140422bd0* value);
};

// src: PC_PDB_2019 0x140422bd0
bool ScatterTable_140422bd0::FUN_140422bd0(ScatterEntry_140422bd0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140422bd0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140422bd0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140422bd0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140422bd0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140422bd0* freeEntry = FUN_14042b400(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140422bd0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140422bd0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140422bd0), entry, sizeof(ScatterEntry_140422bd0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140422bd0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140422bd0

// @f4 0x140422db0
namespace f4m_140422db0 {
// FUN_140422db0: inserts a key and its value into a scatter table keyed by 16-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.


void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint16_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 16-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool FUN_140422a40(Entry* table, uint32_t hash, const uint16_t& key, const TableValue& value, bool& flag);
    void FUN_14042db50();  // grows the table
    void FUN_140422db0(const uint16_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_140422db0(const uint16_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!FUN_140422a40(entries, hash, key, value, flag))
        FUN_14042db50();
}
}   // namespace f4m_140422db0

// @f4 0x140422e40
namespace f4m_140422e40 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140422bd0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14042dc60(Object* object);

// Retries an operation until it succeeds.
void FUN_140422e40(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140422bd0(object, object->field_20, value, id, arg, extra))
        FUN_14042dc60(object);
}
}   // namespace f4m_140422e40

// @f4 0x140422fc0
namespace f4m_140422fc0 {
// src: PDB 1.10.155 -- TESObjectREFR::FinishLoadGame traversal lambda
enum BSVisitControl140422fc0 {
    kVisitContinue = 0,
    kVisitStop = 1,
    kVisitSkip = 2
};

class HandleRef140422fc0 {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

class ChildEntry140422fc0 {
public:
    virtual void Unknown0();
    ChildEntry140422fc0* next;
};

class SceneNode140422fc0 {
public:
    virtual void Unknown0();
    char pad08[0x18];
    HandleRef140422fc0 handleRef;
    char pad30[0x18];
    char graphHolder[0xb8];
    void* extraList;
};

struct VisitVisitor140422fc0 {
    unsigned char* active;
};

struct SmartPtr140422fc0 {
    SceneNode140422fc0* m_pObject;
};

bool FUN_14081cdb0(void* graphHolder);
ChildEntry140422fc0* FUN_14008c660(void* extraList);
void FUN_14000ac90(ChildEntry140422fc0* entry, SmartPtr140422fc0* child);

// Walks a node and its attached children depth first until the visitor stops.
int FUN_140422fc0(SceneNode140422fc0* node, VisitVisitor140422fc0* visitor)
{
    if (node != nullptr) {
        SceneNode140422fc0* child;
        ChildEntry140422fc0* link;
        SmartPtr140422fc0 spattachChild;
        unsigned int active = FUN_14081cdb0(node->graphHolder);
        *visitor->active = static_cast<unsigned char>(active);
        int result = *visitor->active != 0;
        if (result == kVisitSkip)
            return 0;

        link = FUN_14008c660(node->extraList);
        while (link != nullptr) {
            if (result == kVisitStop)
                break;
            spattachChild.m_pObject = nullptr;
            FUN_14000ac90(link, &spattachChild);

            // The smart-pointer copy is sequenced before reading its object.
            SmartPtr140422fc0 resolved = spattachChild;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            child = resolved.m_pObject;

            if (child != nullptr)
                result = FUN_140422fc0(child, visitor);
            link = link->next;
            if (child != nullptr)
                child->handleRef.DecRef();
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_140422fc0
