// src/f4staging/f4blk_1424b0000_6_f5_mbsintrusiverefcounted-bsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <cmath>
#include <new>

// @f4 0x1424b65f0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424b65f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

static const uint32_t kInvalidArrayIndex = UINT32_MAX;

template <class T, class Allocator>
class NavmeshArray : public BSTArray<T, Allocator> {
public:
    ~NavmeshArray() {
        if (Allocator::data) {
            for (uint32_t index = 0; index < size; ++index) {
                (*this)[index].~T();
            }
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(Allocator::data)[index]; }

    uint32_t AddUninitialized() {
        const BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, Allocator::capacity, sizeof(T));
    }

    uint32_t Add(const T& value) {
        const uint32_t index = AddUninitialized();
        if (index != kInvalidArrayIndex) {
            void* slot = &(*this)[index];
            if (slot) {
                ::new (slot) T(value);
            }
        }
        return index;
    }
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
    virtual uint32_t GetType() = 0;
    virtual uint32_t GetDoorID() const = 0;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Attach(T* pointer) {
        if (pointer) {
            _InterlockedIncrement(reinterpret_cast<long*>(&pointer->uiRefCount));
        }
    }

    static void Detach(T* pointer) {
        if (pointer && pointer->DecRef() == 0) {
            delete pointer;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer) { RefCount<T>::Attach(pointer); }
    ~BSTSmartPointer() { RefCount<T>::Detach(pointer); }

    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        if (pointer != other.pointer) {
            // Q14: Cache the replacement after the identity check.
            T* current = other.pointer;
            RefCount<T>::Attach(current);
            RefCount<T>::Detach(pointer);
            pointer = current;
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return get(); }

private:
    T* pointer;
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    uint8_t obstacleOwner[0x10];
    NiPoint3A origin;
    uint8_t obstacleTransform[0x40];
    NiMatrix3 orientation;
    uint8_t obstacleBounds[0x20];
    hkAabb bounds;
};

struct BSNavmeshTriangle {
    enum { kClosedDoor = 0x08 };

    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

struct BSNavmeshClosedDoorInfo {
    BSTSmartPointer<BSPathingDoor> door;
    uint16_t triangleIndex;
};

class BSNavmeshClosedDoorInfoArray : public NavmeshArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> {};

struct BSNavmeshVertex;

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    bool AddClosedDoor(const BSTSmartPointer<BSPathingDoor>& aspDoor, const NiPointer<BSNavmeshObstacleData>& aspData);

protected:
    template <class Allocator>
    // Q14: The callee receives the fudge address and has no aliasing side effects.
    __declspec(noalias) void GetOverlappedTriangleList_Priv(const NiPointer<BSNavmeshObstacleData>& aspData, const NiPoint3& fudge,
                                       BSTArray<uint16_t, Allocator>& triangles);

private:
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    NavmeshArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    uint8_t ExtraEdgeInfo[0x18];
    uint8_t DoorPortals[0x18];
    BSNavmeshClosedDoorInfoArray ClosedDoors;
};

static_assert(sizeof(BSNavmeshTriangle) == 0x18, "Navmesh triangle stride");
static_assert(sizeof(BSNavmeshClosedDoorInfo) == 0x10, "Closed door record stride");
static_assert(sizeof(BSTArray<uint16_t, BSScrapArrayAllocator>) == 0x20, "Scrap array size");
static_assert(sizeof(BSNavmeshClosedDoorInfoArray) == 0x18, "Heap array size");

enum MEM_CONTEXT { kPathing = 0x48 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class ScopedPathingMemoryContext {
public:
    ScopedPathingMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = kPathing; }
    ~ScopedPathingMemoryContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

// src: PC_PDB_2019 0x1424b65f0
bool BSNavmesh::AddClosedDoor(const BSTSmartPointer<BSPathingDoor>& aspDoor,
                             const NiPointer<BSNavmeshObstacleData>& aspData) {
    const ScopedPathingMemoryContext memoryContext;

    // Q14: Compute the extents before initializing the inset vector.
    hkVector4f dimensions;
    dimensions.setSub(aspData->bounds.m_max, aspData->bounds.m_min);
    NiPoint3 fudge(NiPoint3::ZERO);
    // Inset both faces of the obstacle along its shortest axis.
    const float inset = -0.49f;
    if (fabsf(dimensions(0)) < fabsf(dimensions(1))) {
        if (fabsf(dimensions(0)) < fabsf(dimensions(2)))
            fudge.x = fabsf(dimensions(0)) * inset;
        else
            fudge.z = fabsf(dimensions(2)) * inset;
    } else {
        if (fabsf(dimensions(1)) < fabsf(dimensions(2)))
            fudge.y = fabsf(dimensions(1)) * inset;
        else
            fudge.z = fabsf(dimensions(2)) * inset;
    }

    NavmeshArray<uint16_t, BSScrapArrayAllocator> overlappedTriangles;
    GetOverlappedTriangleList_Priv<BSScrapArrayAllocator>(aspData, fudge, overlappedTriangles);
    for (uint32_t index = 0; index < overlappedTriangles.size; ++index) {
        Triangles[overlappedTriangles[index]].flags |= BSNavmeshTriangle::kClosedDoor;

        BSNavmeshClosedDoorInfo doorInfo;
        doorInfo.door = aspDoor;
        doorInfo.triangleIndex = overlappedTriangles[index];

        // Q14: Keep the array reference local to the duplicate check and insertion.
        BSNavmeshClosedDoorInfoArray& doors = ClosedDoors;
        uint32_t found = kInvalidArrayIndex;
        const uint32_t doorCount = doors.size;
        for (uint32_t doorIndex = 0; doorIndex < doorCount && found == kInvalidArrayIndex; ++doorIndex) {
            const BSNavmeshClosedDoorInfo& existing = doors[doorIndex];
            const BSPathingDoor* existingDoor = existing.door.get();
            const uint32_t doorID = doorInfo.door->GetDoorID();
            if (doorID == existingDoor->GetDoorID() && doorInfo.triangleIndex == existing.triangleIndex) {
                found = doorIndex;
            }
        }
        if (found == kInvalidArrayIndex) {
            doors.Add(doorInfo);
        }
    }
    return true;
}
}   // namespace f4m_1424b65f0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
