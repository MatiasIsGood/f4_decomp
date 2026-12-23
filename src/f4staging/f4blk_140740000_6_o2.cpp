// src/f4staging/f4blk_140740000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x140746050
namespace f4m_140746050 {
// An array of 16-bit numbers, laid out as the engine's dynamic array.
struct UInt16Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140746050(const uint16_t& item);
};

// Appends the number and returns its index, or -1 when the array could not grow.
uint32_t UInt16Array::FUN_140746050(const uint16_t& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(uint16_t));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<uint16_t*>(data)[index]) uint16_t(item);
    }
    return index;
}
}   // namespace f4m_140746050

// @f4 0x1407460b0
namespace f4m_1407460b0 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned short u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned short u8;
	char pad0a[0x6];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_1407460b0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->u8 = (unsigned short)apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1407460b0

// @f4 0x140746130
namespace f4m_140746130 {
// One stored element: two words, a half word and a byte.  src: reasoned name
struct Element {
    uint32_t field00;  // +0x00
    uint32_t field04;  // +0x04
    uint16_t field08;  // +0x08
    uint8_t  field0a;  // +0x0a
};

// The heap-backed array of elements.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Appends a copy of an element and returns its index, or -1 when the array
// cannot grow.  src: reasoned name
uint32_t AddElement(ElementArray* self, const Element* value)
{
    uint32_t capacity = self->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);

    uint32_t index = self->base.AddUninitialized(functor, capacity, sizeof(Element));

    if (index != 0xffffffff) {
        Element* element = (Element*)self->allocator.data + index;
        if (element != 0) {
            // The copy may alias the array's block, so the slot is taken again
            // from the allocator before the remaining fields are stored.
            Element* slot = (Element*)self->allocator.data + index;
            element->field00 = value->field00;
            slot->field04 = value->field04;
            slot->field08 = value->field08;
            slot->field0a = value->field0a;
        }
    }

    return index;
}
}   // namespace f4m_140746130

// @f4 0x1407461b0
namespace f4m_1407461b0 {
// BSNavmeshTriangle
struct BSNavmeshTriangle {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
    uint32_t value5;
};

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmeshTriangle& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshTriangleArray::Add(const BSNavmeshTriangle& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshTriangle));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSNavmeshTriangle*>(data)[index]) BSNavmeshTriangle(item);
    }
    return index;
}
}   // namespace f4m_1407461b0

// @f4 0x140746240
namespace f4m_140746240 {
// BSNavmeshTriangleDoorPortal's door smart pointer target.  // src: PDB 1.10.155
struct DoorPortalTarget
{
    char pad[8];
    volatile long refCount; // +0x08 BSIntrusiveRefCounted
};

// BSNavmeshTriangleDoorPortal  // src: PDB 1.10.155
struct BSNavmeshTriangleDoorPortal
{
    DoorPortalTarget* spDoor;      // +0x00 NiPointer<...>::pPtr
    uint16_t iOwningTriangleIndex; // +0x08
};

// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct DoorPortalArray
{
    BSNavmeshTriangleDoorPortal* buffer; // +0x00 pBuffer
    uint32_t allocSize;                  // +0x08 iAllocSize
    uint32_t pad;                        // +0x0c
    BSTArrayBase base;                   // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    DoorPortalArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t FUN_141b10d80(void* base, void* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_140746240(DoorPortalArray* array, const BSNavmeshTriangleDoorPortal* value)
{
    HeapAllocatorFunctor functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = array;
    uint32_t index = FUN_141b10d80(&array->base, &functor, array->allocSize, 0x10u);
    if (index != 0xFFFFFFFFu)
    {
        if (BSNavmeshTriangleDoorPortal* dest = &array->buffer[index])
        {
            dest->spDoor = value->spDoor;
            if (value->spDoor != nullptr)
                _InterlockedIncrement(&value->spDoor->refCount);
            dest->iOwningTriangleIndex = value->iOwningTriangleIndex;
        }
    }
    return index;
}
}   // namespace f4m_140746240

// @f4 0x1407462c0
namespace f4m_1407462c0 {
// BSNavmeshVertex
struct BSNavmeshVertex {
    BSNavmeshVertex(const BSNavmeshVertex& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmeshVertex& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshVertexArray::Add(const BSNavmeshVertex& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshVertex));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSNavmeshVertex*>(data)[index]) BSNavmeshVertex(item);
    }
    return index;
}
}   // namespace f4m_1407462c0

// @f4 0x140746340
namespace f4m_140746340 {
// BSNavmeshWaypoint
struct BSNavmeshWaypoint {
    BSNavmeshWaypoint(const BSNavmeshWaypoint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint16_t value3;
    uint32_t value4;
};

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmeshWaypoint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshWaypointArray::Add(const BSNavmeshWaypoint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshWaypoint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSNavmeshWaypoint*>(data)[index]) BSNavmeshWaypoint(item);
    }
    return index;
}
}   // namespace f4m_140746340

// @f4 0x1407463d0
namespace f4m_1407463d0 {
// BSNavmesh::DisabledLink
struct BSNavmesh_DisabledLink {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmesh_DisabledLink& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmesh_DisabledLinkArray::Add(const BSNavmesh_DisabledLink& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmesh_DisabledLink));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSNavmesh_DisabledLink*>(data)[index]) BSNavmesh_DisabledLink(item);
    }
    return index;
}
}   // namespace f4m_1407463d0

// @f4 0x140746450
namespace f4m_140746450 {
// NavMeshWarningData
struct NavMeshWarningData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NavMeshWarningData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NavMeshWarningDataArray::Add(const NavMeshWarningData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMeshWarningData));
    if (index != (uint32_t)-1) {
        new (&static_cast<NavMeshWarningData*>(data)[index]) NavMeshWarningData(item);
    }
    return index;
}
}   // namespace f4m_140746450

// @f4 0x1407464d0
namespace f4m_1407464d0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class BSNavmeshObstacleUndoData : public NiRefObject {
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

// BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>
struct BSNavmeshObstacleUndoDataNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSNavmeshObstacleUndoData>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshObstacleUndoDataNiPtrArray::Add(const NiPointer<BSNavmeshObstacleUndoData>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSNavmeshObstacleUndoData>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSNavmeshObstacleUndoData>*>(data)[index]) NiPointer<BSNavmeshObstacleUndoData>(item);
    }
    return index;
}
}   // namespace f4m_1407464d0

// @f4 0x140746540
namespace f4m_140746540 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140746540(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140746540

// @f4 0x1407465a0
namespace f4m_1407465a0 {
extern "C" void* FUN_1407481c0(void* self);

struct FUN_1407465a0_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct RefCounted_1407465a0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" uint32_t FUN_1407465a0(FUN_1407465a0_Struct* self, void** value)
{
    void* result = FUN_1407481c0(self);
    if (result != nullptr) {
        void* p = *value;
        *reinterpret_cast<void**>(result) = p;
        RefCounted_1407465a0* q = static_cast<RefCounted_1407465a0*>(*value);
        if (q != nullptr) {
            _InterlockedIncrement(&q->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace f4m_1407465a0

// @f4 0x1407465e0
namespace f4m_1407465e0 {
struct Ushort;  // ushort
class ScrapHeap;

// BSTArray<ushort, BSScrapArrayAllocator>
struct UshortArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UshortArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(ushort) */);
}
}   // namespace f4m_1407465e0

// @f4 0x140746620
namespace f4m_140746620 {
struct Ushort;  // ushort

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UshortArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(ushort) */);
}
}   // namespace f4m_140746620

// @f4 0x140746660
namespace f4m_140746660 {
struct BSNavmeshClosedDoorInfo;  // BSNavmeshClosedDoorInfo

// BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>
struct BSNavmeshClosedDoorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshClosedDoorInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSNavmeshClosedDoorInfo) */);
}
}   // namespace f4m_140746660

// @f4 0x1407466a0
namespace f4m_1407466a0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeExtraInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
}
}   // namespace f4m_1407466a0

// @f4 0x1407466e0
namespace f4m_1407466e0 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshTriangleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSNavmeshTriangle) */);
}
}   // namespace f4m_1407466e0

// @f4 0x140746720
namespace f4m_140746720 {
struct BSNavmeshTriangleDoorPortal;  // BSNavmeshTriangleDoorPortal

// BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>
struct BSNavmeshTriangleDoorPortalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshTriangleDoorPortalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSNavmeshTriangleDoorPortal) */);
}
}   // namespace f4m_140746720

// @f4 0x140746760
namespace f4m_140746760 {
struct BSNavmeshVertex;  // BSNavmeshVertex

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshVertexArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSNavmeshVertex) */);
}
}   // namespace f4m_140746760

// @f4 0x1407467a0
namespace f4m_1407467a0 {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshWaypointArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(BSNavmeshWaypoint) */);
}
}   // namespace f4m_1407467a0

// @f4 0x1407467e0
namespace f4m_1407467e0 {
struct BSNavmesh_DisabledLink;  // BSNavmesh::DisabledLink

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmesh_DisabledLinkArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSNavmesh::DisabledLink) */);
}
}   // namespace f4m_1407467e0

// @f4 0x140746820
namespace f4m_140746820 {
struct NavMeshWarningData;  // NavMeshWarningData

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshWarningDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(NavMeshWarningData) */);
}
}   // namespace f4m_140746820

// @f4 0x140746860
namespace f4m_140746860 {
struct NiPointerBSNavmeshObstacleUndoData;  // NiPointer<BSNavmeshObstacleUndoData>

// BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>
struct NiPointerBSNavmeshObstacleUndoDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSNavmeshObstacleUndoDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSNavmeshObstacleUndoData>) */);
}
}   // namespace f4m_140746860

// @f4 0x1407468a0
namespace f4m_1407468a0 {
struct BSNavmeshCoverEdge;  // BSNavmeshCoverEdge

// BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>
struct BSNavmeshCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshCoverEdgeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSNavmeshCoverEdge) */);
}
}   // namespace f4m_1407468a0

// @f4 0x1407468e0
namespace f4m_1407468e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1407468e0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407468e0

// @f4 0x140746930
namespace f4m_140746930 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140746930(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140746930

// @f4 0x140746980
namespace f4m_140746980 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140746980(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140746980

// @f4 0x1407469d0
namespace f4m_1407469d0 {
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
        char* limit = container->field_18 + 0x100;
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
Cursor* FUN_1407469d0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1407469d0

// @f4 0x140746b00
namespace f4m_140746b00 {
struct BSNavmeshInfo;  // BSNavmeshInfo

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshInfoPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746b00

// @f4 0x140746b30
namespace f4m_140746b30 {
class ArrayReferenceObject {
public:
    virtual ~ArrayReferenceObject();

    volatile long referenceCount;
};

struct ArrayReferenceEntry {
    ArrayReferenceObject* object;
    uint64_t associatedData;
};

struct ArrayReferenceStorage : BSTArrayHeapAllocator, BSTArrayBase {
    void ReleaseEntries(bool releaseStorage);
};

// src: REASONED releases stored references and optionally deallocates the backing storage.
void ArrayReferenceStorage::ReleaseEntries(bool releaseStorage) {
    auto entry = static_cast<ArrayReferenceEntry*>(data);
    if (entry) {
        const uint32_t count = size;
        if (count != 0) {
            for (size_t remaining = count; remaining != 0; --remaining, ++entry) {
                ArrayReferenceObject* object = entry->object;
                if (object && _InterlockedDecrement(&object->referenceCount) == 0) {
                    delete object;
                }
            }
        }
        if (releaseStorage) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746b30

// @f4 0x140746bb0
namespace f4m_140746bb0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshEdgeExtraInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746bb0

// @f4 0x140746be0
namespace f4m_140746be0 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshTriangleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746be0

// @f4 0x140746c10
namespace f4m_140746c10 {
// Empties an array of navmesh door portals: each portal releases its door (the last reference deletes it), the block
// goes back to the heap when asked, and the count drops to zero. An array without a block is left alone.
// Names from the PDB (src: PDB 1.10.155): BSTArray::Clear and QBuffer, BSNavmeshTriangleDoorPortal with its members,
// BSTSmartPointer with pPtr and the intrusive reference-count policy, BSIntrusiveRefCounted with uiRefCount and DecRef;
// BSPathingDoor also from RTTI. BSTArrayHeapAllocator::Deallocate is bound by name. The array and the other types are
// private stand-ins over include/ BSTArray.h until include/ has them.

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// src: RTTI; base from PDB 1.10.155
class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
};

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};

// src: PDB 1.10.155
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager<T>::Release(object);
    }

    T* pPtr;
};

// src: PDB 1.10.155 (members)
struct BSNavmeshTriangleDoorPortal
{
    BSTSmartPointer<BSPathingDoor> spDoor;
    uint16_t                       iOwningTriangleIndex;
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    T* QBuffer() { return static_cast<T*>(this->data); }

    void Clear(bool freeMemory);
};

template <>
void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::Clear(bool freeMemory)
{
    BSNavmeshTriangleDoorPortal* items = QBuffer();
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~BSNavmeshTriangleDoorPortal();
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140746c10

// @f4 0x140746c90
namespace f4m_140746c90 {
struct BSNavmeshVertex;  // BSNavmeshVertex

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshVertexArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746c90

// @f4 0x140746cc0
namespace f4m_140746cc0 {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshWaypointArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746cc0

// @f4 0x140746cf0
namespace f4m_140746cf0 {
struct BSNavmesh_DisabledLink;  // BSNavmesh::DisabledLink

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmesh_DisabledLinkArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746cf0

// @f4 0x140746d20
namespace f4m_140746d20 {
struct RefBase_140746d20 {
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

struct Elem8_140746d20 {
    RefBase_140746d20* obj;
};
struct Elem16_140746d20 {
    RefBase_140746d20* obj;
    uint64_t unk08;
};

struct ScrapArr_140746d20 {
    Elem8_140746d20* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140746d20(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140746d20::FUN_140746d20(bool freeMem) {
    Elem8_140746d20* p = data;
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
}   // namespace f4m_140746d20

// @f4 0x140746da0
namespace f4m_140746da0 {
struct BSNavmeshCoverEdge;  // BSNavmeshCoverEdge

// BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>
struct BSNavmeshCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshCoverEdgeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746da0

// @f4 0x140746e70
namespace f4m_140746e70 {
struct BSNavmeshClosedDoorInfo
{
    uint64_t unk00;
    unsigned short unk08;     // 0x08: 0xffff when not set

    BSNavmeshClosedDoorInfo() : unk00(0), unk08(0xffff) {}
};

struct ClosedDoorArrayData
{
    BSNavmeshClosedDoorInfo* items;     // 0x00
};

// Builds new entries in place; called by BSTArray<BSNavmeshClosedDoorInfo>::SetSize when the array grows.
void FUN_140746e70(ClosedDoorArrayData* doors, unsigned int first, unsigned int count)
{
    BSNavmeshClosedDoorInfo* door = doors->items + first;
    for (unsigned int i = 0; i < count; ++i, ++door)
        new (door) BSNavmeshClosedDoorInfo();
}
}   // namespace f4m_140746e70

// @f4 0x140746eb0
namespace f4m_140746eb0 {
void FUN_140746eb0(int64_t *argument1,uint64_t argument2,uint32_t argument3)



{

  uint8_t *destination1;

  uint32_t *destination2;

  uint64_t value3;

  

  destination2 = (uint32_t *)(*argument1 + (argument2 & 0xffffffff) * 0xc);

  if (argument3 != 0) {

    value3 = (uint64_t)argument3;

    destination1 = (uint8_t *)((int64_t)destination2 + 10);

    do {

      if (destination2 != (uint32_t *)0x0) {

        *(uint32_t *)(destination1 + -6) = 0;

        *(uint16_t *)(destination1 + -2) = 0xffff;

        *destination1 = 3;

        *destination2 = 0xffffffff;

      }

      destination2 = destination2 + 3;

      destination1 = destination1 + 0xc;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}
}   // namespace f4m_140746eb0

// @f4 0x140746f00
namespace f4m_140746f00 {
// Does nothing (an empty override or callback).
void FUN_140746f00()
{
}
}   // namespace f4m_140746f00

// @f4 0x140746f10
namespace f4m_140746f10 {
// BSNavmeshTriangleDoorPortal  // src: PDB 1.10.155
struct BSNavmeshTriangleDoorPortal
{
    void* spDoor;                   // src: PDB 1.10.155
    uint16_t iOwningTriangleIndex;  // src: PDB 1.10.155
};

// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct DoorPortalArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PDB 1.10.155
    void FUN_140746f10(unsigned int aiStartIndex, unsigned int aiCount);
};

void DoorPortalArray::FUN_140746f10(unsigned int aiStartIndex, unsigned int aiCount)
{
    BSNavmeshTriangleDoorPortal* items = (BSNavmeshTriangleDoorPortal*)data + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            if (items != nullptr)
            {
                items->spDoor = nullptr;
                items->iOwningTriangleIndex = (uint16_t)0xFFFF;
            }
            ++items;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace f4m_140746f10

// @f4 0x140746f50
namespace f4m_140746f50 {
// Does nothing (an empty override or callback).
void FUN_140746f50()
{
}
}   // namespace f4m_140746f50

// @f4 0x140746f60
namespace f4m_140746f60 {
// Does nothing (an empty override or callback).
void FUN_140746f60()
{
}
}   // namespace f4m_140746f60

// @f4 0x140746f70
namespace f4m_140746f70 {
// Does nothing (an empty override or callback).
void FUN_140746f70()
{
}
}   // namespace f4m_140746f70

// @f4 0x140746f80
namespace f4m_140746f80 {
// FUN_140746f80: fills a run of slots of an array of object pointers with empty pointers, building each in place. The
// pointer and the array are private stand-ins in own words.

struct ObjectPointer
{
    ObjectPointer() : object(0) {}

    void* object;
};

struct PointerArray
{
    void FUN_140746f80(uint32_t start, uint32_t count);

    ObjectPointer* entries;
};

void PointerArray::FUN_140746f80(uint32_t start, uint32_t count)
{
    ObjectPointer* slot = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        new (&slot[i]) ObjectPointer();
}
}   // namespace f4m_140746f80

// @f4 0x140746fb0
namespace f4m_140746fb0 {
// Does nothing (an empty override or callback).
void FUN_140746fb0()
{
}
}   // namespace f4m_140746fb0

// @f4 0x140746fc0
namespace f4m_140746fc0 {
struct FUN_140746fc0_Target
{
    uint16_t unk00;
    uint16_t unk02;
    uint64_t unk08;
};

extern "C" void FUN_140746fc0(FUN_140746fc0_Target* self, uint64_t val_rdx, uint16_t* val_r8, uint16_t* val_r9)
{
    if (self != nullptr)
    {
        uint16_t r8_val = *val_r8;
        self->unk00 = r8_val;
        uint16_t r9_val = *val_r9;
        self->unk08 = val_rdx;
        self->unk02 = r9_val;
    }
}
}   // namespace f4m_140746fc0

// @f4 0x140746fe0
namespace f4m_140746fe0 {
struct RefCounted
{
    uint8_t unknown000[8];
    long unknown008;
};

struct Target
{
    uint16_t unknown000;
    uint8_t unknown002[6];
    RefCounted* unknown008;
    void* unknown010;
};

void FUN_140746fe0(Target* object, void* owner, const uint16_t* value, RefCounted* const* shared)
{
    if (object != nullptr)
    {
        object->unknown000 = *value;
        object->unknown008 = *shared;
        RefCounted* current = *shared;
        if (current != nullptr)
            _InterlockedIncrement(&current->unknown008);
        object->unknown008 = current;
        object->unknown010 = owner;
    }
}
}   // namespace f4m_140746fe0
