// src/f4staging/f4blk_142500000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x14250e010
namespace f4m_14250e010 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_14250e010(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14250e010

// @f4 0x14250e070
namespace f4m_14250e070 {
// A grid cell; the grid stores them 0x18 bytes apart.  src: reasoned name
struct Cell
{
    char pad0[0x18];
};

// The lookup grid: its width and the cell block.  src: reasoned name
struct Grid
{
    int m_iWidth;      // +0x00
    char pad04[0x24];
    Cell* m_pCells;    // +0x28
};

// The list of cells reached so far.  src: reasoned name
struct CellList
{
    BSTArrayHeapAllocator m_allocator;  // +0x00
    BSTArrayBase m_base;                // +0x10
};

// Records the cell at (x, y) in the list, if the coordinates are inside the grid.
// src: reasoned name
void FUN_14250e070(CellList* self, Grid* grid, int x, int y)
{
    if (x < 0)
        return;
    int width = grid->m_iWidth;
    if (x >= width)
        return;
    if (y < 0)
        return;
    if (y >= width)
        return;

    unsigned int cellIndex = (unsigned int)(y * width + x);
    Cell* cell = &grid->m_pCells[cellIndex];

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&self->m_allocator);
    uint32_t index = self->m_base.AddUninitialized(allocator, self->m_allocator.capacity, sizeof(Cell*));
    Cell** slot = &((Cell**)self->m_allocator.data)[index];
    if (slot)
        *slot = cell;
}
}   // namespace f4m_14250e070

// @f4 0x14250e0f0
namespace f4m_14250e0f0 {
struct BSTArrayUshortBSTArrayHeapAllocator;  // BSTArray<ushort,BSTArrayHeapAllocator>

// BSTArray<BSTArray<ushort,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayUshortBSTArrayHeapAllocatorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayUshortBSTArrayHeapAllocatorPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTArrayUshortBSTArrayHeapAllocator*));
}
}   // namespace f4m_14250e0f0

// @f4 0x14250e140
namespace f4m_14250e140 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize2(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x2);
}
}   // namespace f4m_14250e140

// @f4 0x14250e170
namespace f4m_14250e170 {
void FUN_14250e170(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x2);
    base->size -= count;
}
}   // namespace f4m_14250e170

// @f4 0x14250e200
namespace f4m_14250e200 {
struct Stream_14250e200;

struct StreamVtbl_14250e200 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    bool (*unk20)(Stream_14250e200* self, uint32_t count);
    void* unk28;
    void (*unk30)(Stream_14250e200* self, uint16_t value);
};

struct Stream_14250e200 {
    StreamVtbl_14250e200* vtbl;
};

struct Source_14250e200 {
    uint16_t* values;
    uint8_t unk08[0x08];
    uint32_t count;
};

bool FUN_14250e200(Stream_14250e200* stream, Source_14250e200* source)
{
    uint32_t count = source->count;
    stream->vtbl->unk20(stream, count);
    for (uint32_t i = 0; i < count; i++)
        stream->vtbl->unk30(stream, source->values[i]);
    return true;
}
}   // namespace f4m_14250e200

// @f4 0x14250e270
namespace f4m_14250e270 {
// src: PC_PDB_2019 0x14250e270
// BSPathfinding/BSNavmeshInfo.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;
class BSPathingDoor;
class BSPathingCell;
class BSNavmesh;
class BSCompressedNavmeshBounds;

class BSNavmeshInfo
{
public:
    BSNavmeshInfo();

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

BSNavmeshInfo::BSNavmeshInfo()
    : NavMeshID(0), ApproxLocation(DAT_145c08da0), pConnectedDoorsA(0), pAdjacentMeshesA(0), usConnectedDoorCount(0),
      usAdjacentMeshCount(0), fPreferredPercent(0.0f), pNavMesh(0), pBounds(0), usPreferredStartIndex(0), uiFlags(0)
{
}
}   // namespace f4m_14250e270

// @f4 0x14250e300
namespace f4m_14250e300 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void FUN_141b10fc0(BSTArrayBase* base);               // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // destructor

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_14250e300
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

struct Owned_14250e300
{
    void FUN_142510ea0(); // destructor
};

struct Array_14250e300
{
    // Destructor body: frees the storage.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Object_14250e300
{
    void FUN_14250e300();

    uint8_t                unk00[0x20];
    Array_14250e300        items;  // 0x20
    uint8_t                unk38[0x10];
    Owned_14250e300*       owned;  // 0x48
    NiRefObject_14250e300* shared; // 0x50
};

// Destructor: deletes the owned object, releases the shared one and frees the array.
void Object_14250e300::FUN_14250e300()
{
    Owned_14250e300* object = owned;
    if (object)
    {
        object->FUN_142510ea0();
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), object, false);
    }
    NiRefObject_14250e300* reference = shared;
    if (reference && _InterlockedDecrement(&reference->refCount) == 0)
    {
        reference->DeleteThis(1);
    }
    items.Destroy();
}
}   // namespace f4m_14250e300

// @f4 0x14250ed10
namespace f4m_14250ed10 {
class Visitor_14250ed10
{
public:
    virtual void unk00();
    virtual void unk08(void* value);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* context);
    virtual void unk28(void* context);
};

class Item_14250ed10
{
public:
    virtual void unk00();
    virtual void unk08(void* context);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* context);
};

struct Owner_14250ed10
{
    uint8_t unk00[0x10];
    Item_14250ed10** items;      
    uint32_t* values;            
    uint8_t unk20[0x18];
    uint16_t itemCount;          
    uint16_t valueCount;         
    uint8_t unk3e[0x12];
    Visitor_14250ed10* tail;     
};

void FUN_14250ed10(Owner_14250ed10* owner, Visitor_14250ed10* visitor)
{
    visitor->unk08(owner);

    uint32_t valueCount = owner->valueCount;
    uint32_t* value = owner->values;
    for (uint32_t i = 0; i < valueCount; ++i)
    {
        visitor->unk08(value);
        ++value;
    }

    uint32_t itemCount = owner->itemCount;
    Item_14250ed10** item = owner->items;
    for (uint32_t i = 0; i < itemCount; ++i)
    {
        (*item)->unk28(visitor);
        ++item;
    }

    owner->tail->unk20(visitor);
}
}   // namespace f4m_14250ed10

// @f4 0x14250edb0
namespace f4m_14250edb0 {
struct Counted_14250edb0 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Hands out the reference-counted object held at +0x40 through *out (a reference taken, the old one released);
// answers whether there is one.
bool FUN_14250edb0(const char* object, Counted_14250edb0** out)
{
    Counted_14250edb0* held = *reinterpret_cast<Counted_14250edb0* const*>(object + 0x40);
    if (held) {
        _InterlockedIncrement(&held->refCount);
    }
    Counted_14250edb0* old = *out;
    if (old != held) {
        *out = held;
        held = old;
    }
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeletingDestructor(1);
    }
    return *out != 0;
}
}   // namespace f4m_14250edb0

// @f4 0x14250ee00
namespace f4m_14250ee00 {
// Copies the object's pointer at offset 0x40 into *out and answers whether it is set.
bool FUN_14250ee00(char* object, void** out)
{
    *out = *reinterpret_cast<void**>(object + 0x40);
    return *reinterpret_cast<void**>(object + 0x40) != 0;
}
}   // namespace f4m_14250ee00

// @f4 0x14250ee20
namespace f4m_14250ee20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void FUN_14250ee20(UnkObject* self, void* value) {
    self->unk40 = value;
}
}   // namespace f4m_14250ee20

// @f4 0x14250ee30
namespace f4m_14250ee30 {
struct NavigationQuery;

struct NavigationContext
{
    uint8_t queryState[0x48];
    NavigationQuery* query;
};

void FUN_142511180(NavigationQuery* query);

uint32_t FUN_14250ee30(NavigationContext* context)
{
    NavigationQuery* query = context->query;
    const bool available = query != 0;
    if (available)
        FUN_142511180(query);
    return available;
}
}   // namespace f4m_14250ee30

// @f4 0x14250ef40
namespace f4m_14250ef40 {
struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};
class BSNavmeshInfo {
public:
    void RemoveAdjacentMeshByIndex(unsigned short auiIndex);
    char pad0[0x18];
    unsigned int* pAdjacentMeshesA;
    char pad1[0x30 - 0x20];
    unsigned short usA;
    char pad2[0x3a - 0x32];
    unsigned short usAdjacentCount;
    char pad3[0x58 - 0x3c];
    unsigned short usB;
};

// src: PC_PDB_2019 0x14250ef40
void BSNavmeshInfo::RemoveAdjacentMeshByIndex(unsigned short auiIndex)
{
    if (!pAdjacentMeshesA)
        return;
    unsigned short n = usA + usAdjacentCount;
    if (auiIndex < n) {
        unsigned short newCount = n - 1;
        unsigned int* newArr = 0;
        if (newCount) {
            newArr = new unsigned int[newCount];
            memcpy_s(newArr, (unsigned short)(auiIndex * 4), pAdjacentMeshesA, (unsigned short)(auiIndex * 4));
            if (auiIndex < newCount)
                memcpy_s(newArr + auiIndex, (unsigned short)((newCount - auiIndex) * 4), pAdjacentMeshesA + auiIndex + 1, (unsigned short)((newCount - auiIndex) * 4));
        }
        if (auiIndex < usB)
            --usB;
        unsigned int* old = pAdjacentMeshesA;
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(old, false);
        pAdjacentMeshesA = newArr;
        usAdjacentCount = newCount;
    }
}
}   // namespace f4m_14250ef40
