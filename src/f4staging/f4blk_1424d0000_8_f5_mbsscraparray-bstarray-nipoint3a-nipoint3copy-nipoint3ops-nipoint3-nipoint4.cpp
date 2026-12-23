// src/f4staging/f4blk_1424d0000_8_f5_mbsscraparray-bstarray-nipoint3a-nipoint3copy-nipoint3ops-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include <math.h>
#include <float.h>
#include <new>

// @f4 0x1424d8bf0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_1424d8bf0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTArray<T, Allocator>; the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& aRhs) const { return pItem != aRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            new (&(*this)[uiIndex]) T(aItem);
        return uiIndex;
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSNavmeshVertex)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

struct BSNavmeshTriangle;

// src: PC_PDB_2019 (BSNavmesh): Vertices at 0x10, Triangles at 0x28
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;      // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// src: PC_PDB_2019 (NavMesh: the form, its cell link, then the navmesh at 0x28)
class NavMeshFormPart
{
public:
    virtual ~NavMeshFormPart();

    uint64_t unk08;   // meaning unknown
    uint64_t unk10;   // meaning unknown
    uint64_t unk18;   // meaning unknown
};

class NavMeshCellPart
{
public:
    virtual ~NavMeshCellPart();
};

class NavMesh : public NavMeshFormPart, public NavMeshCellPart, public BSNavmesh
{
};

class bhkNPCollisionObject;
class BSNavmeshObstacleCoverData;

// src: PC_PDB_2019 (BSNavmeshObstacleData, 336 bytes): the members used here
class BSNavmeshObstacleData : public NiRefObject
{
public:
    BSNavmeshObstacleData();

    bhkNPCollisionObject* pColObj;              // 0x10
    BSNavmeshObstacleCoverData* spCoverData;    // 0x18
    NiPoint3A Center;                           // 0x20
    NiPoint4 unk30;                             // meaning unknown
    NiPoint4 unk40;                             // meaning unknown
    NiPoint4 unk50;                             // meaning unknown
    NiPoint4 unk60;                             // meaning unknown
    NiMatrix3 Orientation;                      // 0x70
    NiPoint4 unkA0;                             // meaning unknown
    NiPoint4 unkB0;                             // meaning unknown
    NiPoint3A BoxMin;                           // 0xc0
    NiPoint3A BoxMax;                           // 0xd0
    NiPoint3A aabbMin;                          // 0xe0
    NiPoint3A aabbMax;                          // 0xf0
    NiPoint4 unk100;                            // meaning unknown
    NiPoint4 unk110;                            // meaning unknown
    NiPoint4 unk120;                            // meaning unknown
    NiPoint4 unk130;                            // meaning unknown
    NiPoint4 unk140;                            // meaning unknown
};

namespace BSNavmeshMath
{
// src: PC_PDB_2019 (BSNavmeshMath::OrientedBoundingBox)
class OrientedBoundingBox
{
public:
    NiTransform Transform;
    NiPoint3 Min;
    NiPoint3 Max;
};

// src: PC_PDB_2019 (BSNavmeshMath::AxisAlignedBoundingBox)
class AxisAlignedBoundingBox
{
public:
    AxisAlignedBoundingBox(const OrientedBoundingBox& arOBB);

    NiPoint3 Min;
    NiPoint3 Max;
};
}

inline void CopyTransform(NiTransform& kDest, const NiTransform& kSrc)
{
    for (int r = 0; r < 3; ++r)
    {
        kDest.m_Rotate.m_pEntry[r].v.x = kSrc.m_Rotate.m_pEntry[r].v.x;
        kDest.m_Rotate.m_pEntry[r].v.y = kSrc.m_Rotate.m_pEntry[r].v.y;
        kDest.m_Rotate.m_pEntry[r].v.z = kSrc.m_Rotate.m_pEntry[r].v.z;
        kDest.m_Rotate.m_pEntry[r].v.w = kSrc.m_Rotate.m_pEntry[r].v.w;
    }
    kDest.m_Translate.x = kSrc.m_Translate.x;
    kDest.m_Translate.y = kSrc.m_Translate.y;
    kDest.m_Translate.z = kSrc.m_Translate.z;
    kDest.m_fScale = kSrc.m_fScale;
}

class DynamicNavmesh
{
public:
    struct NavmeshPartition
    {
        NiPoint3 Normal;
        NiPoint3 MinPos;
        NiPoint3 MaxPos;
    };

private:
    void PartitionNavmeshByNormal(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh, float afMinDot, BSScrapArray<NavmeshPartition>& arPartitionsA);
    void CreateObstaclesForNavmeshUndercut(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh, const NiTransform& arTransform, BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& arOUTUndercutObstaclesA);
};

// src: PC_PDB_2019 0x1424d8bf0
void DynamicNavmesh::CreateObstaclesForNavmeshUndercut(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh, const NiTransform& arTransform, BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& arOUTUndercutObstaclesA)
{
    if (!arspNavmesh || arspNavmesh->Triangles.size <= 0)
        return;

    BSScrapArray<NavmeshPartition> partitions;
    PartitionNavmeshByNormal(arspNavmesh, 0.96592581f, partitions);

    for (NavmeshPartition& kPartition : partitions)
    {
        NiPoint3 kExtent = kPartition.MaxPos - kPartition.MinPos;
        NiPoint3 kAlongX(0.0f, 1.0f, 0.0f);
        NiPoint3 kAlongY(1.0f, 0.0f, 0.0f);
        float fAlongX = fabsf(-kPartition.Normal.Cross(kAlongX).z);
        float fAlongY = fabsf(-kPartition.Normal.Cross(kAlongY).z);

        int iSlices = static_cast<int>(ceilf((fAlongX >= fAlongY ? kExtent.x * fAlongX : kExtent.y * fAlongY) * 0.03125f));
        if (iSlices < 1)
            iSlices = 1;
        float fStep = 1.0f / static_cast<float>(iSlices);
        float fStepX = fStep * kExtent.x;
        float fStepY = fStep * kExtent.y;

        int iCreated = 0;
        for (int i = 0; i < iSlices; ++i)
        {
            NiPoint3 kMin, kMax;
            if (fAlongX >= fAlongY)
            {
                kMin.y = kPartition.MinPos.y;
                kMax.y = kPartition.MaxPos.y;
                kMin.x = static_cast<float>(i) * fStepX + kPartition.MinPos.x;
                kMax.x = kMin.x + fStepX;
            }
            else
            {
                kMin.x = kPartition.MinPos.x;
                kMax.x = kPartition.MaxPos.x;
                kMin.y = static_cast<float>(i) * fStepY + kPartition.MinPos.y;
                kMax.y = kMin.y + fStepY;
            }

            kMin.z = FLT_MAX;
            kMax.z = -FLT_MAX;
            bool bFound = false;
            for (BSNavmeshVertex& kVert : arspNavmesh->Vertices)
            {
                const NiPoint3& kVertex = kVert.Location;
                if (kVertex.x >= kMin.x && kVertex.x <= kMax.x && kVertex.y >= kMin.y && kVertex.y <= kMax.y)
                {
                    if (kVertex.y == kMin.z) { if (kMin.z >= kVertex.z) kMin.z = kVertex.z; }
                    else { if (kMin.z >= kVertex.z) kMin.z = kVertex.z; }
                    kMax.z = kVertex.z;
                    bFound = true;
                }
            }

            if (bFound)
            {
                if (iCreated > 0)
                {
                    BSNavmeshObstacleData* pLast = arOUTUndercutObstaclesA[arOUTUndercutObstaclesA.size - 1];
                    if (pLast->BoxMin.z > kMax.z)
                        kMax.z = pLast->BoxMin.z;
                    else if (pLast->BoxMax.z < kMin.z)
                        kMin.z = pLast->BoxMax.z;
                }

                NiPointer<BSNavmeshObstacleData> spObstacle = new (MemoryManager::Instance().Allocate(sizeof(BSNavmeshObstacleData), 16, true)) BSNavmeshObstacleData;
                spObstacle->Orientation = arTransform.m_Rotate;
                spObstacle->Center = arTransform.m_Translate;

                kMin.x += 2.0f;
                kMin.y += 2.0f;
                kMin.z += 2.0f;
                kMax.x += -2.0f;
                kMax.y += -2.0f;
                kMax.z += -2.0f;
                spObstacle->BoxMin.x = kMin.x;
                spObstacle->BoxMin.y = kMin.y;
                spObstacle->BoxMin.z = kMin.z;
                spObstacle->BoxMax.x = kMax.x;
                spObstacle->BoxMax.y = kMax.y;
                spObstacle->BoxMax.z = kMax.z;

                BSNavmeshMath::OrientedBoundingBox obb;
                CopyTransform(obb.Transform, arTransform);
                obb.Min.x = kMin.x;
                obb.Min.y = kMin.y;
                obb.Min.z = kMin.z;
                obb.Max.x = kMax.x;
                obb.Max.y = kMax.y;
                obb.Max.z = kMax.z;
                BSNavmeshMath::AxisAlignedBoundingBox aabb(obb);
                spObstacle->aabbMin = aabb.Min;
                spObstacle->aabbMax = aabb.Max;

                arOUTUndercutObstaclesA.Add(spObstacle);
                ++iCreated;
            }
            else if (iCreated > 0)
            {
                NiPointer<BSNavmeshObstacleData>& spLast = arOUTUndercutObstaclesA[arOUTUndercutObstaclesA.size - 1];
                kMin.x += 2.0f;
                kMin.y += 2.0f;
                kMax.x += -2.0f;
                kMax.y += -2.0f;
                BSNavmeshObstacleData* pLast = spLast;
                if (kMin.x >= pLast->BoxMin.x)
                    kMin.x = pLast->BoxMin.x;
                if (kMin.y >= pLast->BoxMin.y)
                    kMin.y = pLast->BoxMin.y;
                kMin.z = pLast->BoxMin.z;
                if (kMax.x <= pLast->BoxMax.x)
                    kMax.x = pLast->BoxMax.x;
                if (kMax.y <= pLast->BoxMax.y)
                    kMax.y = pLast->BoxMax.y;
                kMax.z = pLast->BoxMax.z;
                pLast->BoxMin = kMin;
                pLast->BoxMax = kMax;

                BSNavmeshMath::OrientedBoundingBox obb;
                CopyTransform(obb.Transform, arTransform);
                obb.Min.x = kMin.x;
                obb.Min.y = kMin.y;
                obb.Min.z = kMin.z;
                obb.Max.x = kMax.x;
                obb.Max.y = kMax.y;
                obb.Max.z = kMax.z;
                BSNavmeshMath::AxisAlignedBoundingBox aabb(obb);
                spLast->aabbMin = aabb.Min;
                spLast->aabbMax = aabb.Max;
            }
        }
    }
}
}   // namespace f4m_1424d8bf0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
