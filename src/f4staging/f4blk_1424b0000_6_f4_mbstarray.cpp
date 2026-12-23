// src/f4staging/f4blk_1424b0000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424b6be0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424b6be0 {
#define BSTARRAY_SPECIAL_MEMBERS


struct BSIntrusiveRefCounted {
    long refCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Attach(T* pointer) {
        if (pointer) {
            _InterlockedIncrement(&pointer->refCount);
        }
    }

    template <class T>
    static void Detach(T* pointer) {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0) {
            delete pointer;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer) { RefCount::Attach(other.pointer); }
    ~BSTSmartPointer() { RefCount::Detach(pointer); }

    bool operator==(const BSTSmartPointer& other) const { return pointer == other.pointer; }

private:
    T* pointer;
};


static const uint32_t kInvalidArrayIndex = UINT32_MAX;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(Allocator::data)[index]; }

    void Clear() {
        if (Allocator::data) {
            if (size) {
                T* items = static_cast<T*>(Allocator::data);
                size_t remaining = size;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            size = 0;
        }
    }

    void ReserveAdditional(uint32_t additional) {
        
        if (size + additional > Allocator::capacity) {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            BSTArrayBase::SetAllocSize(functor, Allocator::capacity, size + additional, sizeof(T));
        }
        
    }

    uint32_t Add(const T& value) {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = BSTArrayBase::AddUninitialized(functor, Allocator::capacity, sizeof(T));
        }
        if (index != kInvalidArrayIndex) {
            
            void* slot = &(*this)[index];
            if (slot) {
                ::new (slot) T(value);
            }
            
        }
        return index;
    }
};

template <class T, class Allocator>
uint32_t Find(const BSTArray<T, Allocator>& array, const T& value) {
    uint32_t found = kInvalidArrayIndex;
    const uint32_t count = array.GetSize();
    for (uint32_t index = 0; index < count; ++index) {
        if (found != kInvalidArrayIndex) {
            break;
        }
        if (array[index] == value) {
            found = index;
        }
    }
    return found;
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct BSNavmeshClosedDoorInfo {
    BSTSmartPointer<BSPathingDoor> door;
    uint16_t triangleIndex;
};

struct BSNavmeshVertex;
struct BSNavmeshTriangle;
struct BSNavmeshEdgeExtraInfo;
struct BSNavmeshTriangleDoorPortal;

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    bool GetClosedDoorInfoForTriangle(uint16_t aiTriangle, BSScrapArray<BSTSmartPointer<BSPathingDoor>>& arOutClosedDoors);

private:
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo> ClosedDoors;
};

// src: PC_PDB_2019 0x1424b6be0
bool BSNavmesh::GetClosedDoorInfoForTriangle(uint16_t aiTriangle, BSScrapArray<BSTSmartPointer<BSPathingDoor>>& arOutClosedDoors) {
    bool found = false;
    for (uint32_t index = 0; index < ClosedDoors.GetSize(); ++index) {
        
        if (ClosedDoors[index].triangleIndex == aiTriangle) {
        
            if (!found) {
                arOutClosedDoors.Clear();
                arOutClosedDoors.ReserveAdditional(ClosedDoors.GetSize());
                found = true;
            }
            
            const BSTSmartPointer<BSPathingDoor>& door = ClosedDoors[index].door;
            if (Find(arOutClosedDoors, door) == kInvalidArrayIndex) {
                arOutClosedDoors.Add(door);
            }
            
        }
    }
    return found;
}
}   // namespace f4m_1424b6be0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
