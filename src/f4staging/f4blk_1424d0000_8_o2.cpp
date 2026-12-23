// src/f4staging/f4blk_1424d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424d8370
namespace f4m_1424d8370 {
struct NiPoint4 {
    float x, y, z, w;
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct __declspec(align(16)) OrientedBoundingBox {
    NiTransform Transform;
    NiPoint3 MinLocalPos;
    NiPoint3 MaxLocalPos;
};

struct AxisAlignedBoundingBox {
    NiPoint3 Min;
    NiPoint3 Max;
};

struct NavMesh {
    virtual void dtr_BaseFormComponent(__int64 flags) = 0;  // src: PDB 1.10.155
    char pad[0x28];
    volatile long uiRefCount;
};

struct SmartPtr {
    NavMesh* pPtr;
};

struct ObstacleData;
struct ObstacleRef {
    ObstacleData* pPtr;
};
struct ObstacleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct OperationRecord {
    unsigned int uiParentID;
    unsigned char Layer;
    OrientedBoundingBox Bounds;
    SmartPtr spNavmeshToInject;
    AxisAlignedBoundingBox NavmeshBounds;
    ObstacleArray spObstaclesA;
    ObstacleArray spUndercutObstaclesA;
};

extern "C" void FUN_1424e24d0(const void* src, void* dst);

// src: PDB 1.10.155 DynamicNavmesh::OperationRecord::operator=
OperationRecord* FUN_1424d8370(OperationRecord* thisPtr, const OperationRecord* arOther)
{
    thisPtr->uiParentID = arOther->uiParentID;

    const NiTransform& srcT = arOther->Bounds.Transform;
    NiTransform& dstT = thisPtr->Bounds.Transform;
    {
        float w = srcT.m_Rotate.m_pEntry[0].w;
        float z = srcT.m_Rotate.m_pEntry[0].z;
        float y = srcT.m_Rotate.m_pEntry[0].y;
        float x = srcT.m_Rotate.m_pEntry[0].x;
        dstT.m_Rotate.m_pEntry[0].x = x;
        dstT.m_Rotate.m_pEntry[0].y = y;
        dstT.m_Rotate.m_pEntry[0].z = z;
        dstT.m_Rotate.m_pEntry[0].w = w;
    }
    {
        float x = srcT.m_Rotate.m_pEntry[1].x;
        float y = srcT.m_Rotate.m_pEntry[1].y;
        float z = srcT.m_Rotate.m_pEntry[1].z;
        float w = srcT.m_Rotate.m_pEntry[1].w;
        dstT.m_Rotate.m_pEntry[1].x = x;
        dstT.m_Rotate.m_pEntry[1].y = y;
        dstT.m_Rotate.m_pEntry[1].z = z;
        dstT.m_Rotate.m_pEntry[1].w = w;
    }
    {
        float x = srcT.m_Rotate.m_pEntry[2].x;
        float y = srcT.m_Rotate.m_pEntry[2].y;
        float z = srcT.m_Rotate.m_pEntry[2].z;
        float w = srcT.m_Rotate.m_pEntry[2].w;
        dstT.m_Rotate.m_pEntry[2].x = x;
        dstT.m_Rotate.m_pEntry[2].y = y;
        dstT.m_Rotate.m_pEntry[2].z = z;
        dstT.m_Rotate.m_pEntry[2].w = w;
    }
    dstT.m_Translate.x = srcT.m_Translate.x;
    dstT.m_Translate.y = srcT.m_Translate.y;
    dstT.m_Translate.z = srcT.m_Translate.z;
    dstT.m_fScale = srcT.m_fScale;

    thisPtr->Bounds.MinLocalPos.x = arOther->Bounds.MinLocalPos.x;
    thisPtr->Bounds.MinLocalPos.y = arOther->Bounds.MinLocalPos.y;
    thisPtr->Bounds.MinLocalPos.z = arOther->Bounds.MinLocalPos.z;
    thisPtr->Bounds.MaxLocalPos.x = arOther->Bounds.MaxLocalPos.x;
    thisPtr->Bounds.MaxLocalPos.y = arOther->Bounds.MaxLocalPos.y;
    thisPtr->Bounds.MaxLocalPos.z = arOther->Bounds.MaxLocalPos.z;

    NavMesh* pPtr = arOther->spNavmeshToInject.pPtr;
    NavMesh* oldPtr = thisPtr->spNavmeshToInject.pPtr;
    if (pPtr != oldPtr) {
        if (pPtr != nullptr) {
            _InterlockedIncrement(&pPtr->uiRefCount);
        }
        thisPtr->spNavmeshToInject.pPtr = pPtr;
        if (oldPtr != nullptr && _InterlockedDecrement(&oldPtr->uiRefCount) == 0) {
            oldPtr->dtr_BaseFormComponent(1);
        }
    }

    thisPtr->NavmeshBounds.Min.x = arOther->NavmeshBounds.Min.x;
    thisPtr->NavmeshBounds.Min.y = arOther->NavmeshBounds.Min.y;
    thisPtr->NavmeshBounds.Min.z = arOther->NavmeshBounds.Min.z;
    thisPtr->NavmeshBounds.Max.x = arOther->NavmeshBounds.Max.x;
    thisPtr->NavmeshBounds.Max.y = arOther->NavmeshBounds.Max.y;
    thisPtr->NavmeshBounds.Max.z = arOther->NavmeshBounds.Max.z;

    FUN_1424e24d0(&arOther->spObstaclesA, &thisPtr->spObstaclesA);
    return thisPtr;
}
}   // namespace f4m_1424d8370
