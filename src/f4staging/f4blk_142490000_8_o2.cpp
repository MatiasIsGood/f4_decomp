// src/f4staging/f4blk_142490000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x142498360
namespace f4m_142498360 {
// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// Three-way comparison used by the array sort and sorted-search helpers: 1 when a > b, -1 when a < b, else 0.
// src: PC_PDB_2019 (name)
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& a, const T& b) const {
        if (a > b) return 1;
        if (a < b) return -1;
        return 0;
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor, bool& arbFoundExact);

// Binary search of a sorted array: the index of an element equal to arValue (arbFoundExact set), otherwise the index
// of the first element greater than arValue (the array's size when there is none).
// src: PC_PDB_2019 0x142498360
template <>
unsigned int FindFirstGreaterEqualSorted<float, ArrayQuickSortFunctor<float>, BSScrapArrayAllocator, float>(
    const BSTArray<float, BSScrapArrayAllocator>& arArray, const float& arValue, const ArrayQuickSortFunctor<float>& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiFound = (unsigned int)-1;
    int iLow = 0;
    unsigned int uiResult = 0;
    if (arArray.GetSize() != 0) {
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiFound == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[uiMid]);
            if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else if (iCmp == 0) {
                uiFound = uiMid;
                arbFoundExact = true;
            } else {
                iLow = uiMid + 1;
            }
        }
        if (uiFound != (unsigned int)-1) {
            uiResult = uiFound;
        } else {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace f4m_142498360

// @f4 0x142498400
namespace f4m_142498400 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: RTTI
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray;

// BSTArray<float, BSScrapArrayAllocator>
template <>
class BSTArray<float, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, T& key);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<float, BSScrapArrayAllocator>(BSTArray<float, BSScrapArrayAllocator>& array, float& key)
{
    ArrayQuickSortFunctor<float> compare;
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            float& item = static_cast<float*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_142498400

// @f4 0x142498920
namespace f4m_142498920 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_142498920(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_142498920

// @f4 0x142498990
namespace f4m_142498990 {
struct Vec3_142498990
{
    Vec3_142498990(float x, float y, float z) throw() : x(x), y(y), z(z) {}
    float x, y, z;
};

struct Element_142498990
{
    Element_142498990(void* target, uint16_t kind, uint32_t flags, float x, float y, float z) throw()
        : target(target), kind(kind), flags(flags), position(x, y, z)
    {
    }

    void* target;               // 0x00
    uint16_t kind;              // 0x08
    char pad0a[6];
    uint32_t flags;             // 0x10
    char pad14[4];
    Vec3_142498990 position;    // 0x18
    char pad24[4];
};

class ScrapArray_142498990 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18

    bool FUN_142498990(uint32_t index, void* target, uint16_t kind, uint32_t flags, const Vec3_142498990* vec);
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ScrapArray_142498990::FUN_142498990(uint32_t index, void* target, uint16_t kind, uint32_t flags, const Vec3_142498990* vec)
{
    uint32_t cap = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = FUN_141b10e10(&base, functor, oldData, cap, index, 0x28);
    if (ok)
    {
        float x = vec->x;
        float y = vec->y;
        float z = vec->z;
        new (&((Element_142498990*)data)[index]) Element_142498990(target, kind, flags, x, y, z);
    }
    return ok;
}
}   // namespace f4m_142498990

// @f4 0x142498a70
namespace f4m_142498a70 {
extern "C" void FUN_141b10d00(void* self);

struct FUN_142498a70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" FUN_142498a70_Struct* FUN_142498a70(FUN_142498a70_Struct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x38);
    return self;
}
}   // namespace f4m_142498a70

// @f4 0x142498ac0
namespace f4m_142498ac0 {
struct InitializedOwner142498ac0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142498ac0* FUN_142498ac0(InitializedOwner142498ac0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142498ac0

// @f4 0x142498af0
namespace f4m_142498af0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_142498af0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_142498af0

// @f4 0x142498b20
namespace f4m_142498b20 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFastNavmeshEdgeLocation>: a BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>.
class BSFastNavmeshEdgeLocationScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeLocationScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeLocationScrapArray* BSFastNavmeshEdgeLocationScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    return this;
}
}   // namespace f4m_142498b20

// @f4 0x142498b90
namespace f4m_142498b90 {
void FUN_142498de0(void* apThis);

void* FUN_142498b90(void* apThis)
{
	FUN_142498de0(apThis);
	return apThis;
}
}   // namespace f4m_142498b90

// @f4 0x142498bb0
namespace f4m_142498bb0 {
struct InitializedOwner142498bb0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142498bb0* FUN_142498bb0(InitializedOwner142498bb0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142498bb0

// @f4 0x142498be0
namespace f4m_142498be0 {
struct Sub_FUN_141b10d00 {
    Sub_FUN_141b10d00() throw();
    void* pad;
};

struct Obj_FUN_142498be0 {
    void* a;
    void* b;
    uint32_t c;
    Sub_FUN_141b10d00 sub;

    Obj_FUN_142498be0(uint32_t x, uint32_t y) throw();
};

void FUN_14249bb00(Obj_FUN_142498be0* self, uint32_t x, uint32_t y) throw();

Obj_FUN_142498be0::Obj_FUN_142498be0(uint32_t x, uint32_t y) throw()
    : a(0), b(0), c(0)
{
    FUN_14249bb00(this, x, y);
}
}   // namespace f4m_142498be0

// @f4 0x142498c30
namespace f4m_142498c30 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>>: a BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>.
class BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray* BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace f4m_142498c30

// @f4 0x142498ca0
namespace f4m_142498ca0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSPathingNode>: a BSTArray<BSPathingNode, BSScrapArrayAllocator>.
class BSPathingNodeScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathingNodeScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathingNodeScrapArray* BSPathingNodeScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 72  /* sizeof(BSPathingNode) */);
    return this;
}
}   // namespace f4m_142498ca0

// @f4 0x142498d10
namespace f4m_142498d10 {
struct InitializedOwner142498d10 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142498d10* FUN_142498d10(InitializedOwner142498d10* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142498d10

// @f4 0x142498d40
namespace f4m_142498d40 {
struct InitializedOwner142498d40 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142498d40* FUN_142498d40(InitializedOwner142498d40* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142498d40

// @f4 0x142498d70
namespace f4m_142498d70 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>
class BSFastNavmeshEdgeLocationScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeLocationScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeLocationScrapBSTArray* BSFastNavmeshEdgeLocationScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    return this;
}
}   // namespace f4m_142498d70

// @f4 0x142498de0
namespace f4m_142498de0 {
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* FUN_142498de0(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::FUN_142498de0(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (FUN_141b10d50(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_142498de0

// @f4 0x142498e70
namespace f4m_142498e70 {
struct InitializedOwner142498e70 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142498e70* FUN_142498e70(InitializedOwner142498e70* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142498e70

// @f4 0x142498ea0
namespace f4m_142498ea0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_14302e0d8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);
extern void FUN_141b117a0(void*);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedScrapArrayFor40ByteEntries(uint8_t* fields, uint32_t count) {
    FUN_141b117a0(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_14302e0d8, fields};
    FUN_141b10d50(entries, callback, count, 0x40);
    return fields;
}
}   // namespace f4m_142498ea0

// @f4 0x142498f00
namespace f4m_142498f00 {
template <int Alignment>
class BSTAlignedScrapArrayAllocator
{
public:
    void* scrapHeap;
    void* entries;
    uint32_t capacity;

    BSTAlignedScrapArrayAllocator();

    struct AllocatorFunctor
    {
        virtual bool Reserve(uint32_t capacity, uint32_t elementSize);
        BSTAlignedScrapArrayAllocator* allocator;

        explicit AllocatorFunctor(BSTAlignedScrapArrayAllocator* source) : allocator(source) {}
    };
};

typedef BSTAlignedScrapArrayAllocator<16> AlignedAllocator;

struct ArrayCount
{
    uint32_t size;

    ArrayCount();
};

AlignedAllocator* FUN_141b117a0(AlignedAllocator* allocator);
ArrayCount* FUN_141b10d00(ArrayCount* count);
bool FUN_141b10d50(ArrayCount* count, AlignedAllocator::AllocatorFunctor* allocator,
    uint32_t capacity, uint32_t elementSize);

template <int Alignment>
inline BSTAlignedScrapArrayAllocator<Alignment>::BSTAlignedScrapArrayAllocator()
{
    FUN_141b117a0(this);
}

inline ArrayCount::ArrayCount()
{
    FUN_141b10d00(this);
}

struct AlignedScrapArray : AlignedAllocator
{
    ArrayCount count;

    AlignedScrapArray(uint32_t capacity)
    {
        AllocatorFunctor reserve(this);
        FUN_141b10d50(&count, &reserve, capacity, 32);
    }

    AlignedScrapArray* FUN_142498f00(uint32_t capacity);
};

AlignedScrapArray* AlignedScrapArray::FUN_142498f00(uint32_t capacity)
{
    this->AlignedScrapArray::AlignedScrapArray(capacity);
    return this;
}
}   // namespace f4m_142498f00

// @f4 0x142498f60
namespace f4m_142498f60 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_14249bb00(Object* object, uint32_t count, uint32_t flags);

Object* FUN_142498f60(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_14249bb00(object, count, flags);
    return object;
}
}   // namespace f4m_142498f60

// @f4 0x142498fb0
namespace f4m_142498fb0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
class BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace f4m_142498fb0
