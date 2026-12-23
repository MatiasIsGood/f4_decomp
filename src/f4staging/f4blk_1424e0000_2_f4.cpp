// src/f4staging/f4blk_1424e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x1424e2080
namespace f4m_1424e2080 {
class BSNavmeshObstacleData;
template<class T> class NiPointer { T* ptr; };

class TESForm {
public:
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESChildCell {
public:
    virtual void* GetChildCell() = 0;
};
struct BSIntrusiveRefCounted { long refCount; };
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class P> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) {
        if (rhs.ptr)
            _InterlockedIncrement(&rhs.ptr->refCount);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray&);
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
    NiMatrix3(const NiMatrix3& rhs) {
        _mm_store_ps(rows[0], _mm_load_ps(rhs.rows[0]));
        _mm_store_ps(rows[1], _mm_load_ps(rhs.rows[1]));
        _mm_store_ps(rows[2], _mm_load_ps(rhs.rows[2]));
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    union {
        struct { float x, y, z, scale; };
        float translationAndScale[4];
    };
    NiTransform(const NiTransform& rhs) : rotate(rhs.rotate), scale(1.0f) {
        _mm_store_ps(translationAndScale, _mm_load_ps(rhs.translationAndScale));
    }
};
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};

typedef DynamicNavmesh::OperationRecord Record;
typedef BSTArray<Record, BSTArrayHeapAllocator> OperationArray;

template<> template<>
// src: PC_PDB_2019 0x1424e2080
void OperationArray::ConstructItems<const Record&>(unsigned aiStartIndex, unsigned aiCount, const Record& aP0) {
    Record* next = static_cast<Record*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Record(aP0);
}
}   // namespace f4m_1424e2080
