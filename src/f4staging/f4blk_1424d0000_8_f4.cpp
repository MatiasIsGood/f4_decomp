// src/f4staging/f4blk_1424d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1424d8240
namespace f4m_1424d8240 {
// The pathfinding side of a navmesh form; only the slot used here is named (name reasoned: it gives the form ID).
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t QFormID() const;   // 0x08
};

// src: PC_PDB_2019 (NavMesh: the form part up to 0x28, then BSNavmesh; only that base is modelled)
class NavMesh
{
public:
    unsigned char pad_0000[0x28];
    BSNavmesh kNavmesh;   // 0x28
};

template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<class T0, template<class> class T1 = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T0* operator->() const { return pPtr; }

    T0* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (DynamicNavmesh; the arrays not used here are kept as opaque blocks)
class DynamicNavmesh
{
public:
    unsigned char SingletonBase[0x8];                                 // 0x00
    unsigned char PrecutTogglesA[0x18];                               // 0x08
    BSTArray<uint32_t, BSTArrayHeapAllocator> NewNavmeshesToPrecutA;  // 0x20
    unsigned char ActivePrecutIDsA[0x30];                             // 0x38
    unsigned char OperationsA[0x18];                                  // 0x68
    BSSpinLock kUpdatePrecutLock;                                     // 0x80
    void ApplyActivePrecutsToNavmesh(const BSTSmartPointer<NavMesh>& arspNavmesh);
};

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};


// src: PC_PDB_2019 0x1424d8240
void DynamicNavmesh::ApplyActivePrecutsToNavmesh(const BSTSmartPointer<NavMesh>& arspNavmesh)
{
    MemoryContextScope kContext(0x4a);
    BSAutoLock<BSSpinLock> kLock(kUpdatePrecutLock);
    const uint32_t uiFormID = arspNavmesh->kNavmesh.QFormID();
    BSTArray<uint32_t, BSTArrayHeapAllocator>& rArray = NewNavmeshesToPrecutA;
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = rArray.size;
    for (uint32_t i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (rArray[i] == uiFormID)
            uiIndex = i;
    }
    if (uiIndex == 0xFFFFFFFF)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(&rArray);
        const uint32_t uiNew = rArray.AddUninitialized(kAllocator, rArray.capacity, sizeof(uint32_t));
        if (uiNew != 0xFFFFFFFF)
            new (&rArray[uiNew]) uint32_t(uiFormID);
    }
}
}   // namespace f4m_1424d8240
