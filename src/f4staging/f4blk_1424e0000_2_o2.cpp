// src/f4staging/f4blk_1424e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1424e21b0
namespace f4m_1424e21b0 {
class ScrapHeap;
namespace DynamicNavmesh {
class BuildThread {
public:
    struct ValidPortalLink {
        struct Triangle {
            void* navmesh;
            unsigned short triangleIndex;
            Triangle(const Triangle& other)
                : navmesh(other.navmesh), triangleIndex(other.triangleIndex) {}
        };
        struct Edge {
            Triangle triangle;
            unsigned edgeIndex;
        };
        Edge injected, current;
        float distance;
        ValidPortalLink(const ValidPortalLink& link)
            : injected(link.injected), current(link.current), distance(link.distance) {}
    };
};
}
typedef DynamicNavmesh::BuildThread::ValidPortalLink ValidPortalLink;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1424e21b0
void BSTArray<ValidPortalLink, BSScrapArrayAllocator>::ConstructItems<const ValidPortalLink&>(
    unsigned aiStartIndex, unsigned aiCount, const ValidPortalLink& aP0)
{
    ValidPortalLink* next = static_cast<ValidPortalLink*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ValidPortalLink(aP0);
}
}   // namespace f4m_1424e21b0

// @f4 0x1424e2350
namespace f4m_1424e2350 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424e2350Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown1424e2350Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown1424e2350Point {
    float x;
    float y;
    float z;
};

// A rotation, translation and scale.  src: PC_PDB_2019 (NiTransform)
struct Unknown1424e2350Transform {
    __m128 rotate[3];
    Unknown1424e2350Point translate;
    float scale;
};

// An oriented box.  src: PC_PDB_2019 (BSNavmeshMath::OrientedBoundingBox)
struct Unknown1424e2350OrientedBox {
    Unknown1424e2350Transform Transform;
    Unknown1424e2350Point MinLocalPos;
    Unknown1424e2350Point MaxLocalPos;
};

// An axis-aligned box.  src: PC_PDB_2019 (BSNavmeshMath::AxisAlignedBoundingBox)
struct Unknown1424e2350AlignedBox {
    Unknown1424e2350Point Min;
    Unknown1424e2350Point Max;
};

class Unknown1424e2350Navmesh;

// A BSTArray of obstacle pointers on the heap allocator.
struct Unknown1424e2350ObstacleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One queued change of a dynamic navmesh.  src: PC_PDB_2019 (DynamicNavmesh::OperationRecord layout)
struct Unknown1424e2350Record {
    uint32_t uiParentID;
    uint8_t Layer;
    Unknown1424e2350OrientedBox Bounds;
    Unknown1424e2350Navmesh* spNavmeshToInject;
    Unknown1424e2350AlignedBox NavmeshBounds;
    Unknown1424e2350ObstacleArray spObstaclesA;
    Unknown1424e2350ObstacleArray spUndercutObstaclesA;
};

// DynamicNavmesh::OperationRecord::operator=.  src: f4decomp_symbols.json
void FUN_1424d8370(Unknown1424e2350Record* record, const Unknown1424e2350Record& other);

// A position in the array.
class Unknown1424e2350Iterator {
public:
    explicit Unknown1424e2350Iterator(Unknown1424e2350Record* item) : item(item) {}
    Unknown1424e2350Record& operator*() const { return *item; }
    Unknown1424e2350Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1424e2350Iterator& other) const { return item != other.item; }

    Unknown1424e2350Record* item;
};

class Unknown1424e2350Array;

// BSTArray<DynamicNavmesh::OperationRecord>::SetSize and ConstructItems.  src: f4decomp_symbols.json
bool FUN_1424e6610(Unknown1424e2350Array* array, uint32_t size);
void FUN_1424e2080(Unknown1424e2350Array* array, uint32_t index, uint32_t count, const Unknown1424e2350Record& item);

// A BSTArray<DynamicNavmesh::OperationRecord> on the heap allocator.
class Unknown1424e2350Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1424e2350Iterator begin()
    {
        Unknown1424e2350Record* first = nullptr;
        if (size) {
            first = static_cast<Unknown1424e2350Record*>(data);
        }
        return Unknown1424e2350Iterator(first);
    }
    Unknown1424e2350Iterator end()
    {
        Unknown1424e2350Record* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1424e2350Record*>(data) + size;
        }
        return Unknown1424e2350Iterator(last);
    }

    Unknown1424e2350Record& operator[](uint32_t index) { return static_cast<Unknown1424e2350Record*>(data)[index]; }

    // Copies every record of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_1424e2350(Unknown1424e2350Array& arDestArray);
};

bool Unknown1424e2350Array::FUN_1424e2350(Unknown1424e2350Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            Unknown1424e2350Record& dest = arDestArray[index++];
            FUN_1424d8370(&dest, item);
        }
        FUN_1424e6610(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1424e2350Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown1424e2350Record))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                Unknown1424e2350Record& dest = arDestArray[index++];
                FUN_1424d8370(&dest, item);
            } else {
                Unknown1424e2350Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown1424e2350Record));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    FUN_1424e2080(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1424e2350

// @f4 0x1424e24d0
namespace f4m_1424e24d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424e24d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1424e24d0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class Unknown1424e24d0Object {
public:
    virtual ~Unknown1424e24d0Object();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

// Holds a reference to an Unknown1424e24d0Object.
class Unknown1424e24d0Ptr {
public:
    Unknown1424e24d0Ptr(const Unknown1424e24d0Ptr& other) : object(other.object)
    {
        Unknown1424e24d0Object* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }
    Unknown1424e24d0Ptr& operator=(const Unknown1424e24d0Ptr& other)
    {
        Unknown1424e24d0Object* old = object;
        Unknown1424e24d0Object* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRef();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    Unknown1424e24d0Object* object;
};

// A position in the array.
class Unknown1424e24d0Iterator {
public:
    explicit Unknown1424e24d0Iterator(Unknown1424e24d0Ptr* item) : item(item) {}
    Unknown1424e24d0Ptr& operator*() const { return *item; }
    Unknown1424e24d0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1424e24d0Iterator& other) const { return item != other.item; }

    Unknown1424e24d0Ptr* item;
};

class Unknown1424e24d0Array;

void FUN_1424e66d0(Unknown1424e24d0Array* array, uint32_t size);

// A BSTArray of references on the heap allocator.
class Unknown1424e24d0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1424e24d0Iterator begin()
    {
        Unknown1424e24d0Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown1424e24d0Ptr*>(data);
        }
        return Unknown1424e24d0Iterator(first);
    }
    Unknown1424e24d0Iterator end()
    {
        Unknown1424e24d0Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1424e24d0Ptr*>(data) + size;
        }
        return Unknown1424e24d0Iterator(last);
    }

    Unknown1424e24d0Ptr& operator[](uint32_t index) { return static_cast<Unknown1424e24d0Ptr*>(data)[index]; }

    void Add(const Unknown1424e24d0Ptr& item)
    {
        Unknown1424e24d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1424e24d0Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1424e24d0Ptr*>(data) + index) Unknown1424e24d0Ptr(item);
        }
    }

    // Copies every reference of this array into other; false when other cannot grow.
    bool FUN_1424e24d0(Unknown1424e24d0Array& other);
};

bool Unknown1424e24d0Array::FUN_1424e24d0(Unknown1424e24d0Array& other)
{
    if (other.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        FUN_1424e66d0(&other, size);
        return true;
    } else {
        if (other.capacity < size) {
            Unknown1424e24d0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &other;
            if (!FUN_141b10f40(&other, functor, other.capacity, size, sizeof(Unknown1424e24d0Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown1424e24d0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &other;
                uint32_t added = other.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), other.capacity, sizeof(Unknown1424e24d0Ptr));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown1424e24d0Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1424e24d0

// @f4 0x1424e26b0
namespace f4m_1424e26b0 {
int32_t FUN_1424e26b0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1424e26b0

// @f4 0x1424e2700
namespace f4m_1424e2700 {
// BSTArray<BSTSmartPointer<NavMesh>,BSScrapArrayAllocator> // src: PDB 1.10.155
struct BSTArray_NavMesh_BSScrapArrayAllocator {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTSmartPointer<NavMesh> - single pointer member // src: PDB 1.10.155
struct BSTSmartPointer_NavMesh {
    void* pPtr;
};

// Find<BSTSmartPointer<NavMesh>,BSScrapArrayAllocator,BSTSmartPointer<NavMesh>> // src: PDB 1.10.155
int FUN_1424e2700(const BSTArray_NavMesh_BSScrapArrayAllocator* arArray, const BSTSmartPointer_NavMesh* arValue) {
    uint32_t iSize = arArray->base.size;
    int result = -1;
    uint32_t v4 = 0;
    __int64 v5 = 0;

    if (iSize != 0) {
        v5 = 0;
        do {
            if (result != -1)
                break;
            if (*(void**)((char*)arArray->allocator.data + v5) == arValue->pPtr)
                result = v4;
            ++v4;
            v5 += 8;
        } while (v4 < iSize);
    }
    return result;
}
}   // namespace f4m_1424e2700

// @f4 0x1424e2750
namespace f4m_1424e2750 {
// FUN_1424e2750: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to FUN_1424df8c0
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** FUN_1401d2d00(Grid* grid, uint32_t column, uint32_t row);
uint32_t FUN_1424df8c0(Visitor* visitor, Occupant* occupant);

uint32_t FUN_1424e2750(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *FUN_1401d2d00(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = FUN_1424df8c0(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_1424e2750

// @f4 0x1424e2800
namespace f4m_1424e2800 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 FUN_1424e2750(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 FUN_1424df8c0(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 FUN_1424e2800(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* DAT_145aa4288;
TESObjectCELL_140cf5760* FUN_1400f5350(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::FUN_1424e2800(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = DAT_145aa4288->pInteriorCell;
    if (cell)
        result = FUN_1424df8c0(arFunc, cell);
    else
    {
        result = FUN_1424e2750(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = FUN_1400f5350(this);
            if (cell && cell->IsAttached())
                result = FUN_1424df8c0(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1424e2800

// @f4 0x1424e2900
namespace f4m_1424e2900 {
struct SortItem;
struct SortContext;

// Array of item pointers sorted in place.
struct SortArray
{
    void* allocator;
    SortItem** items;  // 0x08
    uint32_t capacity; // 0x10
    uint32_t pad14;
    uint32_t count;    // 0x18

    void FUN_1424e2900(SortContext* context);
};

void FUN_1424e18e0(SortArray* array, int index, uint32_t count, SortContext* context);

// Heap sort: builds the heap, then repeatedly moves the top item to the end and restores the heap.
void SortArray::FUN_1424e2900(SortContext* context)
{
    if (count <= 1)
        return;

    for (int i = (int)(count >> 1) - 1; i >= 0; --i)
        FUN_1424e18e0(this, i, count, context);

    for (int last = (int)count - 1; last > 0; --last)
    {
        SortItem*& first = items[0];
        SortItem*& end = items[last];
        SortItem* top = first;
        first = end;
        end = top;
        FUN_1424e18e0(this, 0, last, context);
    }
}
}   // namespace f4m_1424e2900

// @f4 0x1424e29b0
namespace f4m_1424e29b0 {
// src: PC_PDB_2019 0x1424e29b0

struct ValidPortalLink
{
	uint8_t data[0x38];
};

struct ValidPortalLinkArray
{
	void* allocatorHeader;   // 0x00
	ValidPortalLink* data;   // 0x08
	uint32_t capacity;       // 0x10
	uint32_t pad14;          // 0x14
	uint32_t size;           // 0x18
};

typedef int (*ValidPortalLinkCompare)(const ValidPortalLink&, const ValidPortalLink&);

void FUN_141b11260(void* first, void* second, void* scratch, uint32_t elementSize);
void FUN_1424e19a0(ValidPortalLinkArray& array, uint32_t root, uint32_t count, ValidPortalLinkCompare& compare);

void FUN_1424e29b0(ValidPortalLinkArray& array, ValidPortalLinkCompare& compare)
{
	uint32_t count = array.size;
	if (count > 1)
	{
		for (int32_t root = (int32_t)(count / 2) - 1; root >= 0; --root)
			FUN_1424e19a0(array, root, array.size, compare);

		for (int32_t last = (int32_t)array.size - 1; last > 0; --last)
		{
			ValidPortalLink scratch;
			FUN_141b11260(array.data, &array.data[(uint32_t)last], &scratch, sizeof(ValidPortalLink));
			FUN_1424e19a0(array, 0, last, compare);
		}
	}
}
}   // namespace f4m_1424e29b0

// @f4 0x1424e2a40
namespace f4m_1424e2a40 {
// Element: 0x10 stride, clear-flag dword at +0x08.
struct Elem119 {
    char pad1[8];           // Q4 debt (0x00-0x07)
    uint64_t f08;           // +0x08
};

typedef void (*Cb119)(Elem119*, void*);

extern void FUN_141b14580(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1424e2a40 {
public:
    char pad1[4];           // Q4 debt (0x00-0x03)
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08 mirror
    uint32_t f0c;           // +0x0c mirror
    char pad2[8];           // Q4 debt (0x10-0x17)
    void* f18;              // +0x18 allocator
    void* f20;              // +0x20 data

    uint32_t FUN_1424e2a40(Cb119 cb, uint8_t flag);
};

uint32_t Cls1424e2a40::FUN_1424e2a40(Cb119 cb, uint8_t flag)
{
    Elem119* e = (Elem119*)f20;
    if (e) {
        uint32_t i = f04;
        while (i != 0) {
            --i;
            if (e->f08 != 0) {
                cb(e, (char*)e + 2);
                e->f08 = 0;
            }
            ++e;
        }
        if (flag) {
            FUN_141b14580(f18, f20);
            f04 = 0;
            f20 = 0;
        }
    } else {
        f04 = 0;
    }
    uint32_t r = f04;
    f08 = r;
    f0c = r;
    return r;
}
}   // namespace f4m_1424e2a40

// @f4 0x1424e2ae0
namespace f4m_1424e2ae0 {
struct ScatterEntry_1424e2ae0 {
    uint16_t key;
    uint16_t value;
    ScatterEntry_1424e2ae0* next;

    void Set(const uint16_t& newKey, const uint16_t& newValue, ScatterEntry_1424e2ae0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1424e2ae0;
extern ScatterEntry_1424e2ae0* FUN_1424e59d0(ScatterTable_1424e2ae0* table, ScatterEntry_1424e2ae0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_1424e2ae0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424e2ae0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1424e2ae0* entries, uint32_t hash, const uint16_t* key, const uint16_t* value);
};

bool ScatterTable_1424e2ae0::InsertEntry(ScatterEntry_1424e2ae0* entries, uint32_t hash, const uint16_t* key, const uint16_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424e2ae0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424e2ae0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1424e2ae0* freeEntry = FUN_1424e59d0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1424e2ae0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424e2ae0), entry, sizeof(ScatterEntry_1424e2ae0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1424e2ae0

// @f4 0x1424e2c70
namespace f4m_1424e2c70 {
extern "C" void FUN_141b107a0(void* out, uint32_t value, uint32_t zero);
extern "C" bool FUN_1424e2ae0(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void FUN_1424e5c50(void* self);

extern "C" void FUN_1424e2c70(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    FUN_141b107a0(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!FUN_1424e2ae0(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        FUN_1424e5c50(self);
    }
}
}   // namespace f4m_1424e2c70

// @f4 0x1424e2d00
namespace f4m_1424e2d00 {
struct InitializedOwner1424e2d00 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1424e2d00* FUN_1424e2d00(InitializedOwner1424e2d00* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2d00

// @f4 0x1424e2d30
namespace f4m_1424e2d30 {
struct InitializedOwner1424e2d30 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1424e2d30* FUN_1424e2d30(InitializedOwner1424e2d30* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2d30

// @f4 0x1424e2d60
namespace f4m_1424e2d60 {
struct InitializedOwner1424e2d60 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1424e2d60* FUN_1424e2d60(InitializedOwner1424e2d60* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2d60

// @f4 0x1424e2d90
namespace f4m_1424e2d90 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424e2d90: construct the array allocator and base, then return it.
void* FUN_1424e2d90(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2d90

// @f4 0x1424e2db0
namespace f4m_1424e2db0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424e2db0: construct the array allocator and base, then return it.
void* FUN_1424e2db0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2db0

// @f4 0x1424e2dd0
namespace f4m_1424e2dd0 {
struct InitializedOwner1424e2dd0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1424e2dd0* FUN_1424e2dd0(InitializedOwner1424e2dd0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2dd0

// @f4 0x1424e2e00
namespace f4m_1424e2e00 {
struct InitializedOwner1424e2e00 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1424e2e00* FUN_1424e2e00(InitializedOwner1424e2e00* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2e00

// @f4 0x1424e2e30
namespace f4m_1424e2e30 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424e2e30: construct the array allocator and base, then return it.
void* FUN_1424e2e30(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2e30

// @f4 0x1424e2e50
namespace f4m_1424e2e50 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424e2e50: construct the array allocator and base, then return it.
void* FUN_1424e2e50(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2e50

// @f4 0x1424e2e70
namespace f4m_1424e2e70 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424e2e70: construct the array allocator and base, then return it.
void* FUN_1424e2e70(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2e70

// @f4 0x1424e2e90
namespace f4m_1424e2e90 {
struct InitializedOwner1424e2e90 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1424e2e90* FUN_1424e2e90(InitializedOwner1424e2e90* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2e90

// @f4 0x1424e2ec0
namespace f4m_1424e2ec0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424e2ec0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1424e2ec0Functor& functor, uint32_t count, uint32_t itemSize);

// The obstacle data of a dynamic navmesh; a reference-counted object.  src: PC_PDB_2019 (class name), RTTI (NiRefObject)
class BSNavmeshObstacleData {
public:
    virtual ~BSNavmeshObstacleData();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// A NiPointer<BSNavmeshObstacleData>.  src: PC_PDB_2019 (class name)
class Unknown1424e2ec0Ptr {
public:
    Unknown1424e2ec0Ptr(const Unknown1424e2ec0Ptr& other) : pObject(other.pObject)
    {
        BSNavmeshObstacleData* held = other.pObject;
        if (held) {
            held->IncRefCount();
        }
        pObject = held;
    }

    BSNavmeshObstacleData* pObject;
};

// A BSTArray<NiPointer<BSNavmeshObstacleData> > on the heap allocator.  src: PC_PDB_2019 0x1424e2ec0
class Unknown1424e2ec0 {
public:
    const Unknown1424e2ec0Ptr* begin() const
    {
        const Unknown1424e2ec0Ptr* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown1424e2ec0Ptr*>(allocator.data);
        }
        return first;
    }
    const Unknown1424e2ec0Ptr* end() const
    {
        const Unknown1424e2ec0Ptr* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown1424e2ec0Ptr*>(allocator.data) + base.size;
        }
        return last;
    }

    void Add(const Unknown1424e2ec0Ptr& item)
    {
        Unknown1424e2ec0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1424e2ec0Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1424e2ec0Ptr*>(allocator.data) + index) Unknown1424e2ec0Ptr(item);
        }
    }

    // Builds the array as a copy of aCopy.  src: PC_PDB_2019 0x1424e2ec0 (copy constructor)
    Unknown1424e2ec0* FUN_1424e2ec0(const Unknown1424e2ec0& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown1424e2ec0* Unknown1424e2ec0::FUN_1424e2ec0(const Unknown1424e2ec0& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    Unknown1424e2ec0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &allocator;
    FUN_141b10d50(&base, functor, aCopy.base.size, sizeof(Unknown1424e2ec0Ptr));
    const Unknown1424e2ec0Ptr* item = aCopy.begin();
    const Unknown1424e2ec0Ptr* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_1424e2ec0
