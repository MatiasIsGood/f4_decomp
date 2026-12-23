// src/f4staging/f4blk_1424e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1424e55a0
namespace f4m_1424e55a0 {
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* entries = static_cast<T*>(this->data);
        if (entries) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                entries[i].~T();
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};

class BSNavmeshObstacleData : public NiRefObject {};
template<class T>
class NiPointer {
    T* ptr;
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};

class TESFileContainer;
class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESChildCell { public: virtual ~TESChildCell(); };
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    long refCount;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class P>
class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

class NavMeshInfo;
class DynamicNavmesh {
public:
    class BuildThread {
    public:
        struct NavmeshReplacementRecord {
            NavMeshInfo* pInfo;
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNewNavmesh, spOriginalNavmesh;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;
        };
    };
};

typedef DynamicNavmesh::BuildThread::NavmeshReplacementRecord Replacement;
template <>
// src: PC_PDB_2019 0x1424e55a0
void BSTArray<Replacement, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    Replacement* next = static_cast<Replacement*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Replacement();
}
}   // namespace f4m_1424e55a0

// @f4 0x1424e5690
namespace f4m_1424e5690 {
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
class BSNavmeshObstacleData : public NiRefObject {};
template<class T> class NiPointer {
    T* ptr;
public:
    ~NiPointer() {
        T* old = ptr;
        if (old) {
            unsigned newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0)
                old->DeleteThis();
        }
    }
};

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
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* item = static_cast<T*>(this->data);
        if (item) {
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct __declspec(align(16)) NiMatrix3 { float rows[3][4]; };
struct NiTransform { NiMatrix3 rotate; NiPoint3 translate; float scale; };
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

template<>
// src: PC_PDB_2019 0x1424e5690
void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    DynamicNavmesh::OperationRecord* item = static_cast<DynamicNavmesh::OperationRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~OperationRecord();
}
}   // namespace f4m_1424e5690
