// src/f4staging/f4blk_140420000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x14042d1b0
namespace f4m_14042d1b0 {
// src: PC_PDB_2019 0x14042d1b0

class TESTopic;
class TESTopicInfo;

struct TOPIC_INFO_DATA
{
    unsigned short uiFlags;  // +0x00
    unsigned char m_ucPad0[0x02];
};

class TESTopicInfo
{
public:
    bool QHasCustomOutputModel() const;

private:
    char m_kUnused00[0x20];            // +0x00
    TESTopic* pParentTopic;            // +0x20
    void* pResetGlobal;                // +0x28
    TESTopicInfo* pDataInfo;           // +0x30
    char m_kConditions[0x08];          // +0x38
    unsigned short iInfoIndex;         // +0x40
    unsigned char ucSubtitlePriority;  // +0x42
    bool bSaidOnce;                    // +0x43
    TOPIC_INFO_DATA m_Data;            // +0x44
};

bool TESTopicInfo::QHasCustomOutputModel() const
{
    unsigned short usShifted;

    bool bCustom = (usShifted = m_Data.uiFlags >> 13, (usShifted & 1) != 0);

    if (!bCustom)
    {
        if (pDataInfo != 0)
        {
            const bool bDataCustom = (usShifted = pDataInfo->m_Data.uiFlags >> 13, (usShifted & 1) != 0);

            if (bDataCustom)
                bCustom = true;
            else
                return false;
        }
        else
        {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_14042d1b0

// @f4 0x14042d1e0
namespace f4m_14042d1e0 {
struct Form;
struct ExtraData;
struct InventoryList;
struct LoadedReference;
struct EventSink;

template<class T>
struct GameArray
{
    T* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

};

struct EventSource
{
    uint64_t sinkLock;
    GameArray<EventSink*> sinks;
    GameArray<EventSink*> pendingRegistrations;
    GameArray<EventSink*> pendingRemovals;
    uint8_t notifying;
};

struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraDataRecords
{
    ExtraData* head;
    ExtraData** tail;
    const uint8_t* presenceBits;
};

struct ExtraDataList
{
    uint32_t referenceCount;
    ExtraDataRecords records;
    ReadWriteLock lock;
};

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formRevision;
    uint8_t formType;
    void* referenceCountVtable;
    uint32_t referenceCount;
    void* graphInactiveSink;
    void* animationGraphSink;
    void* inventoryListSink;
    void* animationGraphHolder;
    void* keywordInterface;
    void* actorValueInterface;
    EventSource actorValueEvents;
    void* parentCell;
    float pitch, roll, yaw;
    uint32_t angleAlignment;
    float x, y, z;
    uint32_t locationAlignment;
    Form* baseForm;
    uint64_t transformAlignment;
    LoadedReference* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraData;
};

bool FUN_140080710(const ExtraDataRecords* records, uint8_t type);
void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);

struct ExtraDataReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& recordsLock)
    {
        lock = &recordsLock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

static_assert(offsetof(ObjectReference, extraData) == 0x100, "extra data offset");
static_assert(offsetof(ExtraDataList, lock) == 0x20, "extra data lock offset");

bool FUN_14042d1e0(const ObjectReference* reference, uint8_t extraType)
{
    ExtraDataList* extras = reference->extraData;
    ExtraDataReadScope scope;
    scope.Enter(extras->lock);
    const bool present = FUN_140080710(&extras->records, extraType);
    scope.Leave();
    return present;
}
}   // namespace f4m_14042d1e0

// @f4 0x14042d480
namespace f4m_14042d480 {
// FUN_14042d480: the pointer at +0x158 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14042d480 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    void*    value;  // 158
};

Inner_14042d480* FUN_14006b1f0();

void* FUN_14042d480()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14042d480

// @f4 0x14042d7f0
namespace f4m_14042d7f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_14042d7f0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14042d7f0

// @f4 0x14042d9a0
namespace f4m_14042d9a0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_14042d9a0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14042d9a0

// @f4 0x14042db50
namespace f4m_14042db50 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_14042db50
{
    unsigned short key;
    unsigned short pad02;
    unsigned int pad04;
    Entry_FUN_14042db50* next;
};

struct Table_FUN_14042db50
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14042db50* entries;
};

void FUN_14042e950(Table_FUN_14042db50* table, Entry_FUN_14042db50* entries, unsigned int hash, Entry_FUN_14042db50* source);

void FUN_14042db50(Table_FUN_14042db50* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14042db50* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14042db50* entries = (Entry_FUN_14042db50*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14042db50), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14042db50* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_14042e950(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14042db50

// @f4 0x14042dc60
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14042dc60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14042eaf0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14042dc60(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14042eaf0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14042dc60
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14042dd70
namespace f4m_14042dd70 {
// FUN_14042dd70: drops one reference to a shared block; the last reference destroys its
// contents and returns the block to the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedBlock
{
    volatile long refCount;
};

void FUN_140080790(SharedBlock* a_block);

void FUN_14042dd70(SharedBlock* a_block)
{
    if (a_block && _InterlockedDecrement(&a_block->refCount) == 0) {
        FUN_140080790(a_block);
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, a_block, 0);
    }
}
}   // namespace f4m_14042dd70

// @f4 0x14042ddc0
namespace f4m_14042ddc0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void FUN_14042ddc0(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_14042ddc0

// @f4 0x14042de30
namespace f4m_14042de30 {
struct UnkMap_14042de30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14042de30
{
    uint64_t unk00;
    UnkMap_14042de30 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_14041a410(UnkMap_14042de30* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_14042de30(UnkOwner_14042de30* a_this, const uint32_t* a_key)
{
    UnkMap_14042de30* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_14041a410(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14042de30

// @f4 0x14042de80
namespace f4m_14042de80 {
uintptr_t FUN_14041a410(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14042de80(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14041a410(self, a, b, c, scratch);
}
}   // namespace f4m_14042de80

// @f4 0x14042dea0
namespace f4m_14042dea0 {
class BSPortal;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class T> class NiTPointerAllocator {};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    NiTListItem<T>* m_pkHead;
};

typedef NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal*> PortalList;

// src: PC_PDB_2019 0x14042dea0
template <>
BSPortal* PortalList::Remove(BSPortal* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}
}   // namespace f4m_14042dea0

// @f4 0x14042def0
namespace f4m_14042def0 {
// src: New Vegas Hash-map clear; third address reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall FUN_14042def0();
};
void __thiscall PointerMap::FUN_14042def0()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace f4m_14042def0

// @f4 0x14042dfa0
namespace f4m_14042dfa0 {
struct BSReadWriteLock
{
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_14042dfa0
{
    explicit BSAutoWriteLock_14042dfa0(BSReadWriteLock* l) throw() : lock(l) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_14042dfa0() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

void FUN_140080160(void* table, uint8_t flag) throw();

struct Registry_14042dfa0
{
    uint8_t pad00[8];
    uint8_t table[0x18];        // 0x08
    BSReadWriteLock lock;       // 0x20

    void FUN_14042dfa0(uint8_t flag);
};

void Registry_14042dfa0::FUN_14042dfa0(uint8_t flag)
{
    BSAutoWriteLock_14042dfa0 guard(&lock);
    FUN_140080160(table, flag);
}
}   // namespace f4m_14042dfa0

// @f4 0x14042dff0
namespace f4m_14042dff0 {
// The write lock.  src: traced callee
extern "C" void FUN_141b109b0(void* lock);

// The locked update.  src: traced callee
extern "C" void FUN_140080230(void* p, bool a2);

// The read/write lock.  src: reasoned name
class BSReadWriteLock {
public:
    void UnlockWrite();
};

// Holds the write lock for a scope.  src: reasoned name
struct LockGuard {
    BSReadWriteLock* m_pLock;

    LockGuard(BSReadWriteLock* lock) : m_pLock(lock)
    {
        FUN_141b109b0(lock);
    }

    ~LockGuard()
    {
        if (m_pLock)
            m_pLock->UnlockWrite();
    }
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[8];
    uint8_t m_field8[0x18];
    BSReadWriteLock m_lock;   // +0x20
};

// Updates the object under its write lock.  src: reasoned name
void FUN_14042dff0(Self* self, bool a2)
{
    LockGuard guard(&self->m_lock);
    FUN_140080230(self->m_field8, a2);
}
}   // namespace f4m_14042dff0
