// src/f4staging/f4blk_1405f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x1405f80a0
namespace f4m_1405f80a0 {
struct PairedSlots
{
    void* keys[7];
    void* values[7];
};

void FUN_1405f80a0(PairedSlots* slots, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count)
    {
        const size_t index = first;
        const size_t bytes = static_cast<size_t>(count) * sizeof(void*);
        void** keys = slots->keys + index;
        memmove_s(keys + 1, bytes, keys, bytes);
        memmove_s(slots->values + (index + 1), bytes, slots->values + index, bytes);
    }
}
}   // namespace f4m_1405f80a0

// @f4 0x1405f81a0
namespace f4m_1405f81a0 {
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

inline bool operator==(const ObjectRefHandle& a, const ObjectRefHandle& b) { return a.iBits == b.iBits; }

// BSTSmallArray<BSPointerHandle<TESObjectREFR>,1>: one handle kept inline, more on the heap.
class AliasedHandleArray {
public:
    ObjectRefHandle* QBuffer() { return uiUsingInternalBuffer ? reinterpret_cast<ObjectRefHandle*>(&Buffer) : static_cast<ObjectRefHandle*>(Buffer.pExternalBuffer); }
    ObjectRefHandle& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }

    unsigned int uiAllocSize : 31;            // 0x00
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalBuffer[8];
        void* pExternalBuffer;
    } Buffer;                                 // 0x08
    unsigned int uiSize;                      // 0x10
};

class TESQuest {
public:
    void SwapAliasedRefsAt(unsigned int auiAliasIndex, const ObjectRefHandle& ahOldRef, const ObjectRefHandle& ahNewRef);

    unsigned char ucUnk000[0xb8];
    AliasedHandleArray* hAliasedHandlesA;     // 0xb8: BSTArray<BSTSmallArray<ObjectRefHandle,1>> data
    unsigned int uiAliasedHandlesCapacity;    // 0xc0
    unsigned int uiAliasedHandlesSize;        // 0xc8
};

// src: PC_PDB_2019 0x1405f81a0
void TESQuest::SwapAliasedRefsAt(unsigned int auiAliasIndex, const ObjectRefHandle& ahOldRef, const ObjectRefHandle& ahNewRef)
{
    AliasedHandleArray& kHandles = hAliasedHandlesA[auiAliasIndex];
    unsigned int uiFound = 0xFFFFFFFF;
    for (unsigned int i = 0; i < kHandles.uiSize && uiFound == 0xFFFFFFFF; ++i) {
        if (kHandles[i] == ahOldRef)
            uiFound = i;
    }
    if (uiFound != 0xFFFFFFFF) {
        const ObjectRefHandle kNew = ahNewRef;
        kHandles[uiFound] = kNew;
    }
}
}   // namespace f4m_1405f81a0

// @f4 0x1405f8240
namespace f4m_1405f8240 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_1405f6b70(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_1405f8240(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_1405f6b70(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1405f8240

// @f4 0x1405f83e0
namespace f4m_1405f83e0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_1405f6bd0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_1405f83e0(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_1405f6bd0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1405f83e0

// @f4 0x1405f8580
namespace f4m_1405f8580 {
// src: PC_PDB_2019 0x141b10830
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

// src: PC_PDB_2019, alias load and owning quest types
class TESFile;
class TESForm;
class TESQuest;

// src: PC_PDB_2019, alias name field
class BSFixedString {
    const char* data;
};

// src: PC_PDB_2019 0x1405f8580
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* file) = 0;
    virtual void InitItem(TESForm* owner) = 0;
    // src: reasoned names for the base alias virtual slots
    virtual unsigned int GetVMTypeID() const = 0;
    virtual const char* GetTypeString() const = 0;
    virtual void Clear() = 0;
    // src: PC_PDB_2019 0x14057e0f0, reference alias override
    virtual void UpdateFromExternalAlias() const = 0;

    void UpdateLinkedAliases() const;

private:
    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
    unsigned int uiFlags;
    unsigned short eFillType;
};

// src: PC_PDB_2019 0x140026fa0
template <class T>
struct BSTArrayConstIterator {
    const T& operator*() const { return *element; }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }

    const T* element;
};

// src: PC_PDB_2019, linked alias value type
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        BSTArrayConstIterator<T> iterator = { nullptr };
        if (size) {
            iterator.element = static_cast<const T*>(this->data);
        }
        return iterator;
    }

    BSTArrayConstIterator<T> end() const
    {
        BSTArrayConstIterator<T> iterator = { nullptr };
        if (size) {
            iterator.element = static_cast<const T*>(this->data) + size;
        }
        return iterator;
    }
};

// src: PC_PDB_2019, linked alias map entry type
typedef BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> LinkedAliases;

struct LinkedAliasEntry {
    const BGSBaseAlias* source;
    LinkedAliases* aliases;
    LinkedAliasEntry* next;
};

// src: reasoned roles in the linked alias table, bucket count, chain terminator, and buckets
extern unsigned int DAT_14371416c;
extern LinkedAliasEntry* DAT_143714178;
extern LinkedAliasEntry* DAT_143714188;

namespace {

// src: reasoned name, pointer hash for the linked alias map
inline unsigned int HashAlias(const BGSBaseAlias* const& alias)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(alias), 0);
    return hash;
}

// src: reasoned name, kernel lookup in the linked alias map
// Q14: Keep the scatter-table kernel lookup inline.
__forceinline const LinkedAliasEntry* FindLinkedAliasEntry(const LinkedAliasEntry* buckets,
    unsigned int bucketCount, unsigned int hash, const BGSBaseAlias* const& alias)
{
    if (!buckets) {
        return nullptr;
    }

    const LinkedAliasEntry* entry = buckets + (static_cast<uint64_t>(bucketCount - 1) & hash);
    if (!entry || !entry->next) {
        return nullptr;
    }

    const LinkedAliasEntry* sentinel = DAT_143714178;
    do {
        if (entry->source == alias) {
            break;
        }

        // Q14: The lookup shares the result path for a null link and a matching entry.
        entry = entry->next;
        if (entry && entry == sentinel) {
            return nullptr;
        }
    } while (entry);

    return entry;
}

// src: reasoned name, retrieves the mapped alias array
inline bool GetLinkedAliases(const BGSBaseAlias* const& alias, LinkedAliases*& aliases)
{
    const unsigned int hash = HashAlias(alias);
    const LinkedAliasEntry* entry = FindLinkedAliasEntry(DAT_143714188, DAT_14371416c, hash, alias);
    if (!entry) {
        return false;
    }
    aliases = entry->aliases;
    return true;
}

} // namespace

// src: PC_PDB_2019 0x1405f8580
void BGSBaseAlias::UpdateLinkedAliases() const
{
    LinkedAliases* aliases;
    if (!GetLinkedAliases(this, aliases) || !aliases) {
        return;
    }

    for (BGSBaseAlias* alias : *aliases) {
        if (alias) {
            alias->UpdateFromExternalAlias();
        }
    }
}
}   // namespace f4m_1405f8580

// @f4 0x1405f88e0
namespace f4m_1405f88e0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1405f88e0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1405f88e0

// @f4 0x1405f8d70
namespace f4m_1405f8d70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405f8d70(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405f8d70

// @f4 0x1405f8dc0
namespace f4m_1405f8dc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1405f8dc0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405f8dc0

// @f4 0x1405f8e10
namespace f4m_1405f8e10 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned short u18;
	unsigned char u1a;
};
void FUN_141b10fd0(Object* apThis);
void FUN_141b10d00(void* apThis);

Object* FUN_1405f8e10(Object* apThis)
{
	FUN_141b10fd0(apThis);
	FUN_141b10d00(&apThis->k10);
	apThis->u18 = 0;
	apThis->u1a = 0;
	return apThis;
}
}   // namespace f4m_1405f8e10

// @f4 0x1405f8e40
namespace f4m_1405f8e40 {
extern "C" void FUN_1405f9c80(void* self, uint8_t flag);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);

struct Container_1405f8e40 {
    BSTArrayHeapAllocator allocator;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase base;
};

extern "C" void FUN_1405f8e40(Container_1405f8e40* self)
{
    FUN_1405f9c80(self, 1);
    if (self->allocator.data != nullptr) {
        FUN_141b111f0(&self->allocator);
        self->unk10 = 0;
    }
    FUN_141b10fc0(&self->unk10);
    FUN_141b11250(self);
}
}   // namespace f4m_1405f8e40

// @f4 0x1405f8e90
namespace f4m_1405f8e90 {
// The array object: the heap block and its capacity, followed by the element count.
struct PointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one pointer, growing the array first when it is full.
void FUN_1405f8e90(PointerArray* array, void* value)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX)
    {
        new (static_cast<void**>(array->storage.data) + index) void*(value);
    }
}
}   // namespace f4m_1405f8e90

// @f4 0x1405f8ef0
namespace f4m_1405f8ef0 {
// An array of pointers with its count at +0x10.  src: reasoned name
struct List {
    void** items;
    char unknown008[8];
    uint32_t count;

    void* FUN_1405f8ef0(uint32_t index) const;
};

// The item at the index, or null past the end.
void* List::FUN_1405f8ef0(uint32_t index) const
{
    return count > index ? items[index] : 0;
}
}   // namespace f4m_1405f8ef0

// @f4 0x1405f8f10
namespace f4m_1405f8f10 {
class TESQuestStageItem
{
public:
    void* objConditions;
    void* m_pNextQuest;
    uint32_t LogEntry;
    unsigned char m_Data;
    unsigned char ucIndex;
    bool m_bHasLogEntry;
    void* m_pOwner;
    void* pOwningStage;
};

struct StageItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESQuestStageItem** GetData() const { return static_cast<TESQuestStageItem**>(data); }
    uint32_t FindIndex(unsigned char acIndex) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (GetData()[i]->ucIndex == acIndex)
                index = i;
        }
        return index;
    }
};

class TESQuestStage
{
public:
    TESQuestStageItem* GetStageItem(unsigned char acIndex) const;

    StageItemArray ListStageItemsA;
    uint64_t m_Data;
};

// src: PC_PDB_2019 0x1405f8f10
TESQuestStageItem* TESQuestStage::GetStageItem(unsigned char acIndex) const
{
    uint32_t index = ListStageItemsA.FindIndex(acIndex);
    return index != 0xFFFFFFFF ? ListStageItemsA.GetData()[index] : 0;
}
}   // namespace f4m_1405f8f10

// @f4 0x1405f8f80
namespace f4m_1405f8f80 {
struct PluginFile
{
    uint16_t FormatVersion() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + versionOffset);
    }
};

struct IndexRecord
{
    uint16_t index;
    uint8_t variation;
    uint8_t flags;
};

struct IndexedForm
{
    void* formDispatch;
    void* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    IndexRecord indexRecord;

    void FUN_1405f8f80(PluginFile* file);
};

uint32_t FUN_1401316e0(PluginFile* file);
bool FUN_1401317f0(PluginFile* file, void* data, uint32_t size);

void IndexedForm::FUN_1405f8f80(PluginFile* file)
{
    const uint32_t indexChunk = 0x58444e49; // INDX
    if (file && FUN_1401316e0(file) == indexChunk)
    {
        if (file->FormatVersion() > 23)
            return static_cast<void>(FUN_1401317f0(file, &indexRecord, sizeof(indexRecord)));

        {
            struct LegacyIndex
            {
                uint8_t index;
                uint8_t variation;
            };
            LegacyIndex legacy;
            legacy.index = 0;
            legacy.variation = 0;
            FUN_1401317f0(file, &legacy, sizeof(legacy));
            indexRecord.index = legacy.index;
            indexRecord.variation = legacy.variation;
        }
    }
}
}   // namespace f4m_1405f8f80
