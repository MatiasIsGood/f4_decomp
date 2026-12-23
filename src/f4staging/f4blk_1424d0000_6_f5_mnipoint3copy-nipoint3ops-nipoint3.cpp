// src/f4staging/f4blk_1424d0000_6_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTSingletonSDM.h"
#include "NiTransform.h"
#include "BSIntrusiveRefCounted.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x1424d6c20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424d6c20 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const float DAT_142c4b1b8;  // Five units of padding around the triangle bounds.
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern unsigned __int64 DAT_145b5b6d8;

class MemoryContextScope {
public:
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

private:
    unsigned int uiPrevious;
};

static inline void SetRow(NiPoint4& row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}

static inline void AssignRow(NiPoint4& dest, const NiPoint4& src) {
    SetRow(dest, src.v.x, src.v.y, src.v.z, src.v.w);
}

static inline void AssignRotation(NiMatrix3& dest, const NiMatrix3& src) {
    for (int i = 0; i < 3; ++i)
        AssignRow(dest.m_pEntry[i], src.m_pEntry[i]);
}

static inline void CopyRow(NiPoint4& dest, const NiPoint4& src) {
    dest.v.x = src.v.x;
    dest.v.y = src.v.y;
    dest.v.z = src.v.z;
    dest.v.w = src.v.w;
}

struct TransformedBounds {
    NiTransform Transform;
    NiPoint3 MinLocalPos, MaxLocalPos;
};

struct AxisBounds {
    NiPoint3 Min, Max;
};

namespace BSNavmeshMath {
class OrientedBoundingBox : public TransformedBounds {};
struct AxisAlignedBoundingBox {
    NiPoint3 Min, Max;
};
}

extern AxisBounds& ComputeWorldBoxBounds(AxisBounds& arResult, const TransformedBounds& arBounds);

template <class T>
inline T& GetAt(const BSTArray<T, BSTArrayHeapAllocator>& arArray, unsigned int auiIndex) {
    return static_cast<T*>(arArray.data)[auiIndex];
}

template <class T>
inline unsigned int Add(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& arItem) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray);
    unsigned int uiIndex = arArray.AddUninitialized(functor, arArray.capacity, sizeof(T));
    if (uiIndex != 0xffffffff)
        new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
    return uiIndex;
}

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject) : m_pObject(pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    // Q14: The copy stores the pointer on both sides of the reference increment.
    NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = ptr.m_pObject;
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    BSNavmeshObstacleData();
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 16, true); }

    void* pColObj;
    void* spCoverData;
    NiPoint3A Center;
    NiPoint4 hkRot;
    NiMatrix3 OriginalOrientation;
    NiMatrix3 Orientation;
    NiPoint3A OriginalMin, OriginalMax;
    NiPoint3A BoxMin, BoxMax;
    NiPoint3A aabbMin, aabbMax;
    unsigned char remainder[0x50];
};

struct BSNavmeshVertex {
    NiPoint3 Location;
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

class TESChildCell {
public:
    virtual void* GetChildCell() = 0;
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) { _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
    static void Release(T* apPtr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

static inline float NiMin(float a, float b) { return a < b ? a : b; }
static inline float NiMax(float a, float b) { return a > b ? a : b; }

template <class T>
inline T& GetAtP(BSTArray<T, BSTArrayHeapAllocator>* apArray, unsigned int auiIndex) {
    return static_cast<T*>(apArray->data)[auiIndex];
}

class DynamicNavmesh : public BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer> {
    class BuildThread;
public:
    struct OperationRecord {
        unsigned int uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spUndercutObstaclesA;
    };

    void AddNavmeshForObject(const TESObjectREFR* const apRef,
                             BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                             const BSNavmeshMath::OrientedBoundingBox& arBounds, unsigned char aLayer);

private:
    void CreateObstaclesForNavmeshUndercut(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                           const NiTransform& arTransform,
                                           BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& arOUTUndercutObstaclesA);

    struct PrecutActivationRecord;
    BSTArray<PrecutActivationRecord, BSTArrayHeapAllocator> PrecutTogglesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> NewNavmeshesToPrecutA;
    unsigned char ActivePrecutIDsA[0x30];
    BSTArray<OperationRecord, BSTArrayHeapAllocator> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// The array is the sole argument to the no-argument Add member.
extern unsigned int FUN_1424e4960(BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>* self);

// src: PC_PDB_2019 0x1424d6c20
void DynamicNavmesh::AddNavmeshForObject(const TESObjectREFR* const apRef,
                                         BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                         const BSNavmeshMath::OrientedBoundingBox& arBounds, unsigned char aLayer) {
    MemoryContextScope context(74);
    const TESForm* pBaseObject = reinterpret_cast<const TESForm*>(apRef->data.pObjectReference);
    if (!pBaseObject)
        return;
    int eFormType = pBaseObject->cFormType;
    if (eFormType == 0x20 || eFormType == 0x29)
        return;
    if (arBounds.MaxLocalPos.z - arBounds.MinLocalPos.z >= 16.0f ||
        (arspNavmesh && arspNavmesh->Triangles.size > 0)) {
        unsigned int uiParentID = apRef->iFormID;
        BSAutoLock<BSSpinLock> lock(kUpdateOperationsLock);
        unsigned int uiIndex;
        unsigned int uiCount = OperationsA.size;
        for (uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
            if (static_cast<OperationRecord*>(OperationsA.data)[uiIndex].uiParentID == uiParentID)
                break;
        }
        BSTArray<OperationRecord, BSTArrayHeapAllocator>* pOps;
        if (uiIndex < uiCount) {
            pOps = &OperationsA;
        } else {
            pOps = &OperationsA;
            uiIndex = FUN_1424e4960(pOps);
        }
        OperationRecord& rRecord = GetAtP(pOps, uiIndex);
        BSNavmeshMath::AxisAlignedBoundingBox aabb = {NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX), NiPoint3(-FLT_MAX, -FLT_MAX, -FLT_MAX)};
        rRecord.uiParentID = uiParentID;
        rRecord.Layer = aLayer;
        AssignRotation(rRecord.Bounds.Transform.m_Rotate, arBounds.Transform.m_Rotate);
        rRecord.Bounds.Transform.m_Translate = arBounds.Transform.m_Translate;
        rRecord.Bounds.Transform.m_fScale = arBounds.Transform.m_fScale;
        rRecord.Bounds.MinLocalPos = arBounds.MinLocalPos;
        rRecord.Bounds.MaxLocalPos = arBounds.MaxLocalPos;
        rRecord.Bounds.MinLocalPos -= NiPoint3(5.0f, 5.0f, 5.0f);
        rRecord.Bounds.MaxLocalPos += NiPoint3(5.0f, 5.0f, 5.0f);
        if (arspNavmesh && arspNavmesh->Triangles.size > 0) {
            rRecord.spNavmeshToInject = arspNavmesh;
            int iTriangleCount = static_cast<unsigned short>(arspNavmesh->Triangles.size);
            for (unsigned short usTriangle = 0; usTriangle < iTriangleCount; ++usTriangle) {
                const BSNavmeshTriangle& rTriangle = GetAt(arspNavmesh->Triangles, usTriangle);
                for (int iVertex = 0; iVertex < 3; ++iVertex) {
                    const NiPoint3& rPoint = GetAt(arspNavmesh->Vertices, rTriangle.Vertices[iVertex]).Location;
                    if (rPoint.x < aabb.Min.x)
                        aabb.Min.x = rPoint.x;
                    if (rPoint.y < aabb.Min.y)
                        aabb.Min.y = rPoint.y;
                    if (rPoint.z < aabb.Min.z)
                        aabb.Min.z = rPoint.z;
                    if (rPoint.x > aabb.Max.x)
                        aabb.Max.x = rPoint.x;
                    if (rPoint.y > aabb.Max.y)
                        aabb.Max.y = rPoint.y;
                    if (rPoint.z > aabb.Max.z)
                        aabb.Max.z = rPoint.z;
                }
            }
            if (aabb.Max.z - aabb.Min.z >= 155.0f) {
                CreateObstaclesForNavmeshUndercut(arspNavmesh, arBounds.Transform, rRecord.spUndercutObstaclesA);
            } else {
                const float minPadding = -2.0f;
                NiPoint3 kBoxMin(aabb.Min.x - minPadding, aabb.Min.y - minPadding, aabb.Min.z - minPadding);
                NiPoint3 kBoxMax(aabb.Max.x - 2.0f, aabb.Max.y - 2.0f, aabb.Max.z - 2.0f);
                TransformedBounds obb;
                CopyRow(obb.Transform.m_Rotate.m_pEntry[0], arBounds.Transform.m_Rotate.m_pEntry[0]);
                CopyRow(obb.Transform.m_Rotate.m_pEntry[1], arBounds.Transform.m_Rotate.m_pEntry[1]);
                CopyRow(obb.Transform.m_Rotate.m_pEntry[2], arBounds.Transform.m_Rotate.m_pEntry[2]);
                obb.Transform.m_Translate = arBounds.Transform.m_Translate;
                obb.Transform.m_fScale = arBounds.Transform.m_fScale;
                obb.MinLocalPos = kBoxMin;
                obb.MaxLocalPos = kBoxMax;
                AxisBounds kWorldBounds;
                ComputeWorldBoxBounds(kWorldBounds, obb);
                NiPointer<BSNavmeshObstacleData> spObstacle(new BSNavmeshObstacleData);
                AssignRotation(spObstacle->Orientation, arBounds.Transform.m_Rotate);
                static_cast<NiPoint3&>(spObstacle->Center) = arBounds.Transform.m_Translate;
                static_cast<NiPoint3&>(spObstacle->BoxMin) = kBoxMin;
                static_cast<NiPoint3&>(spObstacle->BoxMax) = kBoxMax;
                static_cast<NiPoint3&>(spObstacle->aabbMin) = kWorldBounds.Min;
                static_cast<NiPoint3&>(spObstacle->aabbMax) = kWorldBounds.Max;
                Add(rRecord.spUndercutObstaclesA, spObstacle);
            }
            aabb.Min += NiPoint3(-5.0f, -5.0f, -5.0f);
            aabb.Max += NiPoint3(DAT_142c4b1b8, DAT_142c4b1b8, DAT_142c4b1b8);
            rRecord.Bounds.MinLocalPos.x = NiMin(aabb.Min.x, rRecord.Bounds.MinLocalPos.x);
            rRecord.Bounds.MinLocalPos.y = NiMin(aabb.Min.y, rRecord.Bounds.MinLocalPos.y);
            rRecord.Bounds.MinLocalPos.z = NiMin(aabb.Min.z, rRecord.Bounds.MinLocalPos.z);
            rRecord.Bounds.MaxLocalPos.x = NiMax(aabb.Max.x, rRecord.Bounds.MaxLocalPos.x);
            rRecord.Bounds.MaxLocalPos.y = NiMax(aabb.Max.y, rRecord.Bounds.MaxLocalPos.y);
            rRecord.Bounds.MaxLocalPos.z = NiMax(aabb.Max.z, rRecord.Bounds.MaxLocalPos.z);
        }
        rRecord.NavmeshBounds.Min = aabb.Min;
        rRecord.NavmeshBounds.Max = aabb.Max;
        LastModificationTime = static_cast<float>(DAT_145b5b6d8) * 0.001f;
        bNeedsBuild = true;
    }
}
}   // namespace f4m_1424d6c20
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
