// src/f4staging/f4blk_141f10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141f19900
namespace f4m_141f19900 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19900)

struct hkMemoryAllocator_141f19900 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f19900 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f19900 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f19900*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f19900<Elem_141f19900>;
}   // namespace f4m_141f19900

// @f4 0x141f19960
namespace f4m_141f19960 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// Heap allocator instance used by hkContainerHeapAllocator.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkFindUniquePositionsUtil {
    struct Entry {
        int m_positionIndex;
        int m_nextEntryIndex;
    };
};

template <class T> class hkArrayBase {
public:
    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator> class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// Empties the array and frees its buffer unless the storage is not owned.
template <>
void hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::clearAndDeallocate()
// src: PC_PDB_2019 0x141f19960
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkFindUniquePositionsUtil::Entry)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace f4m_141f19960

// @f4 0x141f199c0
namespace f4m_141f199c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f199c0)

struct hkMemoryAllocator_141f199c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f199c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141f199c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f199c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f199c0<Elem_141f199c0>;
}   // namespace f4m_141f199c0

// @f4 0x141f19a20
namespace f4m_141f19a20 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19a20)

struct hkMemoryAllocator_141f19a20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f19a20 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141f19a20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f19a20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f19a20<Elem_141f19a20>;
}   // namespace f4m_141f19a20

// @f4 0x141f19a80
namespace f4m_141f19a80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19a80)

struct hkMemoryAllocator_141f19a80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f19a80 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f19a80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f19a80*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f19a80<Elem_141f19a80>;
}   // namespace f4m_141f19a80

// @f4 0x141f19af0
namespace f4m_141f19af0 {
// An out-of-line copy of the prelude's inline hkcdPlanarGeometryPredicates::computeApproxDet3 (the real name already
// belongs to the inline in the shared header).
// src: PC_PDB_2019 0x141f19af0
hkBool32 FUN_141f19af0(const hkcdPlanarGeometryPrimitives::Plane& planeA, const hkcdPlanarGeometryPrimitives::Plane& planeB,
                       const hkcdPlanarGeometryPrimitives::Plane& planeC, hkVector4dComparison& det3LessZero,
                       hkVector4dComparison& det3EqualZero)
{
    hkVector4d nBC;             nBC.setCross(planeB.getApproxEquation(), planeC.getApproxEquation());
    const hkSimdDouble64 det3   = nBC.dot<3>(planeA.getApproxEquation());
    hkSimdDouble64 absDet3;     absDet3.setAbs(det3);

    det3LessZero    = det3.lessZero();
    det3EqualZero.set<hkVector4ComparisonMask::MASK_NONE>();
    return absDet3.isGreaterEqual(hkSimdDouble64::fromFloat((19.0f * 0.000000059604644775390625f)));
}
}   // namespace f4m_141f19af0
