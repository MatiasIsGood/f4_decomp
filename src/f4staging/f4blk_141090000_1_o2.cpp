// src/f4staging/f4blk_141090000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x141091040
namespace f4m_141091040 {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add(NiPointer<NiAVObject>&) (0x140174a10); the declarations below are named after that copy's types.

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141091040(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::FUN_141091040(const NiPointer<NiAVObject>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace f4m_141091040

// @f4 0x1410910b0
namespace f4m_1410910b0 {
struct NiPointerCombatThreat;  // NiPointer<CombatThreat>

// BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>
struct NiPointerCombatThreatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerCombatThreatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<CombatThreat>) */);
}
}   // namespace f4m_1410910b0

// @f4 0x1410910f0
namespace f4m_1410910f0 {
struct CombatUnreachableTarget;  // CombatUnreachableTarget

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatUnreachableTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(CombatUnreachableTarget) */);
}
}   // namespace f4m_1410910f0

// @f4 0x141091130
namespace f4m_141091130 {
struct UnreachableLocation;  // UnreachableLocation

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UnreachableLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(UnreachableLocation) */);
}
}   // namespace f4m_141091130

// @f4 0x1410911c0
namespace f4m_1410911c0 {
struct RefCountedObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t refCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&refCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b114b0(void*);

void FUN_1410911c0(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            FUN_141b114b0(array);
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1410911c0

// @f4 0x141091240
namespace f4m_141091240 {
struct RefBase_141091240 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_141091240 {
    RefBase_141091240* obj;
};
struct Elem16_141091240 {
    RefBase_141091240* obj;
    uint64_t unk08;
};

struct ScrapArr_141091240 {
    Elem8_141091240* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141091240(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_141091240::FUN_141091240(bool freeMem) {
    Elem8_141091240* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_141091240

// @f4 0x1410912c0
namespace f4m_1410912c0 {
struct CombatUnreachableTarget;  // CombatUnreachableTarget

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatUnreachableTargetArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1410912c0

// @f4 0x1410912f0
namespace f4m_1410912f0 {
struct UnreachableLocation;  // UnreachableLocation

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UnreachableLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1410912f0

// @f4 0x141091350
namespace f4m_141091350 {
struct Position3 {
    float x, y, z;
    Position3(const Position3 &src) : x(src.x), y(src.y), z(src.z) {}
};

struct EntryHandle {
    unsigned value;
    EntryHandle(const EntryHandle &other) : value(other.value) {}
};
extern EntryHandle DAT_1438cce04;
struct PlacementInfo {
    Position3 point;
    void *object;
    PlacementInfo(const PlacementInfo &other) : point(other.point), object(other.object) {}
};
extern PlacementInfo DAT_1459d6698;
extern float DAT_145ac7a08;

struct PositionEntry {
    EntryHandle handle;
    PlacementInfo placement;
    float initialValue;
    float amount;

    PositionEntry() : handle(DAT_1438cce04), placement(DAT_1459d6698), initialValue(0.0f), amount(DAT_145ac7a08) {}
};

void FUN_141091350(PositionEntry **storage, unsigned first, unsigned count) {
    PositionEntry *next = *storage + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) PositionEntry;
}
}   // namespace f4m_141091350

// @f4 0x141091560
namespace f4m_141091560 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern const NiPoint3 DAT_145c08da0;

struct Location {
    NiPoint3 point;
    void* cell;
    Location() : point(DAT_145c08da0), cell(0) {}
};

class UnreachableLocation {
public:
    UnreachableLocation() : location(), value(0) {}
private:
    Location location;
    unsigned value;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141091560
void BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    UnreachableLocation* next = static_cast<UnreachableLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) UnreachableLocation;
}
}   // namespace f4m_141091560

// @f4 0x1410915b0
namespace f4m_1410915b0 {
class RefCounted_1410915b0 { public: virtual ~RefCounted_1410915b0(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray_1410915b0 { void* owner; RefCounted_1410915b0** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray_1410915b0::ReleaseRange(uint32_t index, uint32_t count) { RefCounted_1410915b0** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted_1410915b0* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace f4m_1410915b0

// @f4 0x141091600
namespace f4m_141091600 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141091600(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_141091600

// @f4 0x141091680
namespace f4m_141091680 {
struct Object;

struct Object
{
	char pad00[0x88];
	float f88;
};

void FUN_14102e5f0();

float FUN_141091680(Object* apThis)
{
	FUN_14102e5f0();
	return apThis->f88;
}
}   // namespace f4m_141091680

// @f4 0x1410916a0
namespace f4m_1410916a0 {
struct Object;

struct Object
{
	char pad00[0x94];
	float f94;
};

void FUN_14102e5f0();

float FUN_1410916a0(Object* apThis)
{
	FUN_14102e5f0();
	return apThis->f94;
}
}   // namespace f4m_1410916a0

// @f4 0x1410916c0
namespace f4m_1410916c0 {
struct NiPointerCombatThreat;  // NiPointer<CombatThreat>

// BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>
struct NiPointerCombatThreatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerCombatThreatArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<CombatThreat>) */);
}
}   // namespace f4m_1410916c0

// @f4 0x1410916f0
namespace f4m_1410916f0 {
struct CombatUnreachableTarget;  // CombatUnreachableTarget

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatUnreachableTargetArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(CombatUnreachableTarget) */);
}
}   // namespace f4m_1410916f0

// @f4 0x141091720
namespace f4m_141091720 {
struct UnreachableLocation;  // UnreachableLocation

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UnreachableLocationArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 32  /* sizeof(UnreachableLocation) */);
}
}   // namespace f4m_141091720

// @f4 0x141091890
namespace f4m_141091890 {
void FUN_141091890(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141091890

// @f4 0x1410918f0
namespace f4m_1410918f0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_1410918f0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_1410918f0(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1410918f0::FUN_1410918f0(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1410918f0

// @f4 0x141091990
namespace f4m_141091990 {
void FUN_141091990(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 32);
    array->elements.size -= count;
}
}   // namespace f4m_141091990

// @f4 0x141091a00
namespace f4m_141091a00 {
struct NiPointerCombatThreat;  // NiPointer<CombatThreat>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>
struct NiPointerCombatThreatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiPointerCombatThreatArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(NiPointer<CombatThreat>) */);
}
}   // namespace f4m_141091a00

// @f4 0x141091a60
namespace f4m_141091a60 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatThreat : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141091a60
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatThreat> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_141091a60

// @f4 0x141091b90
namespace f4m_141091b90 {
struct CombatUnreachableTarget;  // CombatUnreachableTarget
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_141091350(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatUnreachableTargetArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 40  /* sizeof(CombatUnreachableTarget) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 40  /* sizeof(CombatUnreachableTarget) */);
        }
        if (result) {
            FUN_141091350(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_141091350(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141091b90

// @f4 0x141091c30
namespace f4m_141091c30 {
struct UnreachableLocation;  // UnreachableLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_141091560(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool UnreachableLocationArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 32  /* sizeof(UnreachableLocation) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 32  /* sizeof(UnreachableLocation) */);
        }
        if (result) {
            FUN_141091560(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_141091560(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141091c30

// @f4 0x141091de0
namespace f4m_141091de0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141091de0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141091de0

// @f4 0x141091e30
namespace f4m_141091e30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141091e30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141091e30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141091e30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141091e30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141091e30(void* context, Entry141091e30** item)
{
    EntryManager141091e30* manager = DAT_1458cd0a0;
    Entry141091e30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141091e30

// @f4 0x141091ec0
namespace f4m_141091ec0 {
struct Node_141091ec0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141091ec0* a_node, Node_141091ec0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141091ec0
{
    Node_141091ec0* node;
};

uint32_t FUN_141091ec0(NodeRef_141091ec0* a_this, Node_141091ec0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141091ec0

// @f4 0x141091f30
namespace f4m_141091f30 {
struct ConditionOperand
{
    uint16_t value;
    uint8_t kind;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*CompareOperands)(const ConditionOperand*, const ConditionOperand*);
extern const CompareOperands* const* DAT_145a5cf50;

uint32_t FUN_141091f30(const ConditionContext* context, const ConditionOperand* condition)
{
    if (!(condition->flags & 0x80))
    {
        const ConditionOperand* operand = context->operand;
        const bool result = DAT_145a5cf50[condition->kind][operand->kind](condition, operand);
        const bool expected = (condition->flags & 1) != 0;
        if (result == expected)
            return 0;
    }
    return 1;
}
}   // namespace f4m_141091f30

// @f4 0x141091fa0
namespace f4m_141091fa0 {
typedef bool (*FUN_141091fa0_Test)(unsigned char* item, unsigned char* other);

extern FUN_141091fa0_Test** DAT_145a5cf50;

int FUN_141091fa0(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = DAT_145a5cf50[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_141091fa0
