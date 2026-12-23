// src/f4staging/f4blk_140dd0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140dd1010
namespace f4m_140dd1010 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd1010(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1010

// @f4 0x140dd1060
namespace f4m_140dd1060 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd1060(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1060

// @f4 0x140dd10b0
namespace f4m_140dd10b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd10b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd10b0

// @f4 0x140dd1100
namespace f4m_140dd1100 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd1100(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1100

// @f4 0x140dd1150
namespace f4m_140dd1150 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd1150(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1150

// @f4 0x140dd11a0
namespace f4m_140dd11a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd11a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd11a0

// @f4 0x140dd11f0
namespace f4m_140dd11f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd11f0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd11f0

// @f4 0x140dd1240
namespace f4m_140dd1240 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd1240(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1240

// @f4 0x140dd1290
namespace f4m_140dd1290 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd1290(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1290

// @f4 0x140dd12e0
namespace f4m_140dd12e0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd12e0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd12e0

// @f4 0x140dd1330
namespace f4m_140dd1330 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd1330(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1330

// @f4 0x140dd1380
namespace f4m_140dd1380 {
struct PointerArray {
    void** entries;
    uint32_t allocationSize;
    uint32_t capacity;
    uint32_t size;

    uint32_t FUN_140dd1380(void* const& value, uint32_t first) const;
};

uint32_t PointerArray::FUN_140dd1380(void* const& value, uint32_t first) const {
    uint32_t foundIndex = uint32_t(-1);
    for (uint32_t index = first; index < size && foundIndex == uint32_t(-1); ++index) {
        if (entries[index] == value)
            foundIndex = index;
    }
    return foundIndex;
}
}   // namespace f4m_140dd1380

// @f4 0x140dd13d0
namespace f4m_140dd13d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd13d0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd13d0

// @f4 0x140dd1420
namespace f4m_140dd1420 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd1420(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1420

// @f4 0x140dd1470
namespace f4m_140dd1470 {
// A dynamic array of pointers: the heap allocator owns the block, the base holds the count.
// src: reasoned name (linear element lookup over a BSTArray's block)
class PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    int32_t FindIndex(const void* const& item) const;
};

int32_t PointerArray::FindIndex(const void* const& item) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size; ++i)
    {
        if (index != -1)
            break;
        if (((const void**)data)[i] == item)
            index = (int32_t)i;
    }
    return index;
}
}   // namespace f4m_140dd1470

// @f4 0x140dd14c0
namespace f4m_140dd14c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd14c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd14c0

// @f4 0x140dd1510
namespace f4m_140dd1510 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd1510(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1510

// @f4 0x140dd1560
namespace f4m_140dd1560 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd1560(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1560

// @f4 0x140dd15b0
namespace f4m_140dd15b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd15b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd15b0

// @f4 0x140dd1600
namespace f4m_140dd1600 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd1600(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd1600

// @f4 0x140dd1650
namespace f4m_140dd1650 {
struct ArrayObject;

struct ObjectArray {
    ArrayObject** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t FUN_140dd1650(ArrayObject* const& object);
};

uint32_t ObjectArray::FUN_140dd1650(ArrayObject* const& object)
{
    uint32_t found = uint32_t(-1);
    const uint32_t end = count;
    for (uint32_t index = 0; index < end; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (entries[index] == object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140dd1650

// @f4 0x140dd16a0
namespace f4m_140dd16a0 {
struct Reference;
struct ReferenceArray
{
    void* allocator;
    Reference** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t FUN_140dd16a0(const ReferenceArray* array, Reference* const& target, uint32_t index)
{
    const uint32_t count = array->count;
    const uint32_t notFound = UINT32_MAX;
    uint32_t found = notFound;
    for (; index < count && found == notFound; ++index)
    {
        if (array->entries[index] == target)
            found = index;
    }
    return found;
}
}   // namespace f4m_140dd16a0

// @f4 0x140dd16f0
namespace f4m_140dd16f0 {
// A BSTArray of 64-bit values: the allocator functor's vtable leads the object,
// followed by the heap allocator (data, capacity) and the element count.
struct SearchArrayHeader {
    void* vtable;
};

struct SearchArray : SearchArrayHeader, BSTArrayHeapAllocator, BSTArrayBase {};

// Finds the first index whose element equals the value, or -1 if absent.
// src: reasoned name (linear search over a BSTArray of qwords).
int FUN_140dd16f0(SearchArray* array, const uint64_t* value) {
    int found = -1;
    const uint32_t count = array->size;
    for (uint32_t i = 0; i < count && found == -1; ++i) {
        if (static_cast<const uint64_t*>(array->data)[i] == *value) {
            found = static_cast<int>(i);
        }
    }
    return found;
}
}   // namespace f4m_140dd16f0

// @f4 0x140dd1740
namespace f4m_140dd1740 {
// src: reasoned (an array of pointers at 0x08, its size at 0x18)
struct PointerList_140dd1740
{
    uint32_t FUN_140dd1740(void* const* item, uint32_t start) const;

    uint64_t unk00;
    void**   items; // 0x08
    uint64_t unk10;
    uint32_t size;  // 0x18
};

// The index of the item at or after the start, or 0xFFFFFFFF.
uint32_t PointerList_140dd1740::FUN_140dd1740(void* const* item, uint32_t start) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = start; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (items[i] == *item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140dd1740

// @f4 0x140dd1790
namespace f4m_140dd1790 {
struct PointerArray {
    void** entries;
    void* allocator;
    uint32_t count;
};

uint32_t FUN_140dd1790(const PointerArray* array, void* const* value, uint32_t start)
{
    uint32_t index = UINT32_MAX;
    for (uint32_t current = start; current < array->count && index == UINT32_MAX; ++current) {
        if (array->entries[current] == *value)
            index = current;
    }
    return index;
}
}   // namespace f4m_140dd1790

// @f4 0x140dd17e0
namespace f4m_140dd17e0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_140dd17e0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140dd17e0

// @f4 0x140dd19e0
namespace f4m_140dd19e0 {
class BSScrapArrayOfPointers_140dd0520
{
public:
    unsigned int AddUnique(void* const& element);
};

class SourceArray
{
public:
    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

class ScrapArrayHolder
{
public:
    uint8_t unknown000[0x8];
    BSScrapArrayOfPointers_140dd0520* scrapArray;
};

extern "C" uint32_t FUN_140dd19e0(SourceArray* source, ScrapArrayHolder* destination)
{
    void** current = source->count == 0 ? 0 : source->items;
    void** end = source->count == 0 ? 0 : source->items + source->count;
    for (; current != end; ++current)
    {
        void* element = *current;
        if (element)
            destination->scrapArray->AddUnique(element);
    }
    return 1;
}
}   // namespace f4m_140dd19e0

// @f4 0x140dd1a50
namespace f4m_140dd1a50 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_1404010b0(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_1404010b0(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_140dd1a50(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140dd1a50

// @f4 0x140dd1ae0
namespace f4m_140dd1ae0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd1ae0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd1ae0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd1ae0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd1ae0 {
    explicit ReadLockGuard140dd1ae0(ReadWriteLock140dd1ae0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd1ae0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd1ae0* lock;
};

struct Collection140dd1ae0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd1ae0 lock;  // 78

    void FUN_140dd1ae0(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd1a50(void* items, void* argument) throw();

// Run FUN_140dd1a50 on the items under the read lock.
void Collection140dd1ae0::FUN_140dd1ae0(void* argument)
{
    ReadLockGuard140dd1ae0 guard(&lock);
    FUN_140dd1a50(items, argument);
}
}   // namespace f4m_140dd1ae0

// @f4 0x140dd1b30
namespace f4m_140dd1b30 {
// Each element is tested against two values carried by the caller's context.
int FUN_140dd5ac0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140dd1b30(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140dd5ac0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd1b30

// @f4 0x140dd1bb0
namespace f4m_140dd1bb0 {
// FUN_140dd1bb0: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t FUN_140dc79c0(void* visitor, NiPointer<RefCounted> entry);

uint32_t FUN_140dd1bb0(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return FUN_140dc79c0(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140dd1bb0

// @f4 0x140dd1c50
namespace f4m_140dd1c50 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_140dd1bb0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_140dd1c50(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_140dd1bb0(owner->part, argument);
}
}   // namespace f4m_140dd1c50

// @f4 0x140dd1cc0
namespace f4m_140dd1cc0 {
struct TESForm {
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct TBO_InstanceData {
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct FormArray {
    TESForm** data;
    uint8_t pad8[0x8];
    uint32_t size;

    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : data; }
    TESForm** end() const { return empty() ? 0 : data + size; }
};

struct Actor;
struct ActorEquipManager;
struct BGSEquipSlot;

extern ActorEquipManager* DAT_1459d75c8;

extern bool FUN_14014f2a0(const TESForm* form);
extern BGSObjectInstance* FUN_1402f7b50(BGSObjectInstance* instance, TESForm* form, TBO_InstanceData* data);
extern bool FUN_140e1bcd0(ActorEquipManager* manager, Actor* actor, const BGSObjectInstance& instance, uint32_t stackID, uint32_t number, const BGSEquipSlot* slot, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow, bool locked);

int FUN_140dd1cc0(const FormArray* forms, Actor* const* actorPtr) {
    for (TESForm* form : *forms) {
        if (form && FUN_14014f2a0(form) && form->formType != 0x2b) {
            BGSObjectInstance instance;
            FUN_1402f7b50(&instance, form, 0);
            FUN_140e1bcd0(DAT_1459d75c8, *actorPtr, instance, 0, 1, 0, true, false, false, true, false);
            TBO_InstanceData* data = instance.instanceData;
            if (data && _InterlockedDecrement(&data->refCount) == 0) {
                delete data;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dd1cc0

// @f4 0x140dd1dc0
namespace f4m_140dd1dc0 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void FUN_140011500(void* receiver, Element& element);

int FUN_140dd1dc0(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            FUN_140011500(*context->receiver, element);
    }
    return 1;
}
}   // namespace f4m_140dd1dc0

// @f4 0x140dd1ea0
namespace f4m_140dd1ea0 {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t FUN_1406e9810(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t FUN_140dd1ea0(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140dd1ea0(Context* context)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = context->visitor->FUN_1406e9810(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd1ea0

// @f4 0x140dd1f20
namespace f4m_140dd1f20 {
// addr: 0x140dd1f20
// src: PC_PDB_2019 0x140dd1f20
// src: public symbol name, PC_PDB_2019 0x140dd1f20

struct Actor_140dd1f20;
struct TESObjectWEAP_140dd1f20
{
    uint8_t pad00[0x1a];
    uint8_t ucType;
};

struct BGSEquipIndex_140dd1f20
{
    uint32_t uiValue;
};

struct TaskQueueInterface_140dd1f20
{
    void FUN_140d5b120(Actor_140dd1f20* apActor, const TESObjectWEAP_140dd1f20* apWeap, BGSEquipIndex_140dd1f20 aIndex, bool abFlag) throw();
};

extern TaskQueueInterface_140dd1f20* DAT_145ac64f0;

struct EquippedItem_140dd1f20
{
    TESObjectWEAP_140dd1f20* pObject;
    uint8_t pad08[0x10];
    BGSEquipIndex_140dd1f20 equipIndex;
    uint8_t pad1c[0xc];
};

struct Context_140dd1f20
{
    Actor_140dd1f20* pActor;
    bool* pFlag;
};

struct Functor_140dd1f20
{
    uint8_t* pType;
    Context_140dd1f20** ppContext;
};

struct BSTArray_140dd1f20
{
    EquippedItem_140dd1f20* pData;
    uint64_t uiCapacity;
    uint32_t uiSize;
};

uint32_t FUN_140dd1f20(BSTArray_140dd1f20* apArray, Functor_140dd1f20* apFunctor) throw()
{
    EquippedItem_140dd1f20* pCur = apArray->uiSize == 0 ? 0 : apArray->pData;
    EquippedItem_140dd1f20* pEnd = apArray->uiSize == 0 ? 0 : apArray->pData + apArray->uiSize;
    for (; pCur != pEnd; ++pCur)
    {
        if (pCur->pObject->ucType == *apFunctor->pType)
        {
            Context_140dd1f20* pCtx = *apFunctor->ppContext;
            if (pCur->pObject)
                DAT_145ac64f0->FUN_140d5b120(pCtx->pActor, pCur->pObject, pCur->equipIndex, *pCtx->pFlag);
        }
    }
    return 1;
}
}   // namespace f4m_140dd1f20

// @f4 0x140dd1fc0
namespace f4m_140dd1fc0 {
// src: PC_PDB_2019 0x140dd1fc0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class BipedAnim {};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer {};
class BGSEquipIndex { unsigned int index; };
class NiNode {};

struct TESObjectWEAP {
    char pad[0x1a];
    unsigned char type;
};

struct Component {
    char pad[0x10];
    void* match;
};

struct EquippedItem {
    TESObjectWEAP* object;
    char pad1[0x10];
    BGSEquipIndex equipIndex;
    char pad2[0x4];
    Component* component;
};

struct CheckObj {
    char pad[0xe0];
    void* match;
};
struct InnerObj {
    CheckObj* check;
};
struct Holder {
    InnerObj* inner;
    void* actor;
};

struct LambdaFunctor {
    unsigned char const* type;
    Holder** holder;
};

struct ActorVirtBase {
    virtual void vf000() = 0;
    virtual void vf001() = 0;
    virtual void vf002() = 0;
    virtual void vf003() = 0;
    virtual void vf004() = 0;
    virtual void vf005() = 0;
    virtual void vf006() = 0;
    virtual void vf007() = 0;
    virtual void vf008() = 0;
    virtual void vf009() = 0;
    virtual void vf010() = 0;
    virtual void vf011() = 0;
    virtual void vf012() = 0;
    virtual void vf013() = 0;
    virtual void vf014() = 0;
    virtual void vf015() = 0;
    virtual void vf016() = 0;
    virtual void vf017() = 0;
    virtual void vf018() = 0;
    virtual void vf019() = 0;
    virtual void vf020() = 0;
    virtual void vf021() = 0;
    virtual void vf022() = 0;
    virtual void vf023() = 0;
    virtual void vf024() = 0;
    virtual void vf025() = 0;
    virtual void vf026() = 0;
    virtual void vf027() = 0;
    virtual void vf028() = 0;
    virtual void vf029() = 0;
    virtual void vf030() = 0;
    virtual void vf031() = 0;
    virtual void vf032() = 0;
    virtual void vf033() = 0;
    virtual void vf034() = 0;
    virtual void vf035() = 0;
    virtual void vf036() = 0;
    virtual void vf037() = 0;
    virtual void vf038() = 0;
    virtual void vf039() = 0;
    virtual void vf040() = 0;
    virtual void vf041() = 0;
    virtual void vf042() = 0;
    virtual void vf043() = 0;
    virtual void vf044() = 0;
    virtual void vf045() = 0;
    virtual void vf046() = 0;
    virtual void vf047() = 0;
    virtual void vf048() = 0;
    virtual void vf049() = 0;
    virtual void vf050() = 0;
    virtual void vf051() = 0;
    virtual void vf052() = 0;
    virtual void vf053() = 0;
    virtual void vf054() = 0;
    virtual void vf055() = 0;
    virtual void vf056() = 0;
    virtual void vf057() = 0;
    virtual void vf058() = 0;
    virtual void vf059() = 0;
    virtual void vf060() = 0;
    virtual void vf061() = 0;
    virtual void vf062() = 0;
    virtual void vf063() = 0;
    virtual void vf064() = 0;
    virtual void vf065() = 0;
    virtual void vf066() = 0;
    virtual void vf067() = 0;
    virtual void vf068() = 0;
    virtual void vf069() = 0;
    virtual void vf070() = 0;
    virtual void vf071() = 0;
    virtual void vf072() = 0;
    virtual void vf073() = 0;
    virtual void vf074() = 0;
    virtual void vf075() = 0;
    virtual void vf076() = 0;
    virtual void vf077() = 0;
    virtual void vf078() = 0;
    virtual void vf079() = 0;
    virtual void vf080() = 0;
    virtual void vf081() = 0;
    virtual void vf082() = 0;
    virtual void vf083() = 0;
    virtual void vf084() = 0;
    virtual void vf085() = 0;
    virtual void vf086() = 0;
    virtual void vf087() = 0;
    virtual void vf088() = 0;
    virtual void vf089() = 0;
    virtual void vf090() = 0;
    virtual void vf091() = 0;
    virtual void vf092() = 0;
    virtual void vf093() = 0;
    virtual void vf094() = 0;
    virtual void vf095() = 0;
    virtual void vf096() = 0;
    virtual void vf097() = 0;
    virtual void vf098() = 0;
    virtual void vf099() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void vf116() = 0;
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void vf120() = 0;
    virtual void vf121() = 0;
    virtual void vf122() = 0;
    virtual void vf123() = 0;
    virtual void vf124() = 0;
    virtual void vf125() = 0;
    virtual void vf126() = 0;
    virtual void vf127() = 0;
    virtual void vf128() = 0;
    virtual void vf129() = 0;
    virtual void vf130() = 0;
    virtual void vf131() = 0;
    virtual void vf132() = 0;
    virtual void vf133() = 0;
    virtual void vf134() = 0;
    virtual void vf135() = 0;
    virtual void vf136() = 0;
    virtual void vf137() = 0;
    virtual void vf138() = 0;
    virtual void vf139() = 0;
    virtual void vf140() = 0;
    virtual void vf141() = 0;
    virtual void vf142() = 0;
    virtual void vf143() = 0;
    virtual void vf144() = 0;
    virtual void vf145() = 0;
    virtual void vf146() = 0;
    virtual void vf147() = 0;
    virtual void vf148() = 0;
    virtual void vf149() = 0;
    virtual void vf150() = 0;
    virtual void vf151() = 0;
    virtual void vf152() = 0;
    virtual void vf153() = 0;
    virtual void vf154() = 0;
    virtual void vf155() = 0;
    virtual void vf156() = 0;
    virtual void vf157() = 0;
    virtual void vf158() = 0;
    virtual void vf159() = 0;
    virtual void vf160() = 0;
    virtual void vf161() = 0;
};

class Actor : public ActorVirtBase {
public:
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const* GetBiped() = 0;
    void AdjustArrowsInQuiver(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const&, BGSEquipIndex, NiNode*);
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult FUN_140dd1fc0(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, LambdaFunctor const& functor)
{
    EquippedItem* it = self->begin();
    EquippedItem* last = self->end();
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            Holder* h = *functor.holder;
            if (it->component->match == h->inner->check->match) {
                BGSEquipIndex eqi = it->equipIndex;
                BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const* sp = ((Actor*)h->actor)->GetBiped();
                ((Actor*)h->actor)->AdjustArrowsInQuiver(*sp, eqi, nullptr);
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140dd1fc0
