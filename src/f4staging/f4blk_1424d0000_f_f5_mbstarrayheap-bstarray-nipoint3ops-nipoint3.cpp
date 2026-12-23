// src/f4staging/f4blk_1424d0000_f_f5_mbstarrayheap-bstarray-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1424df160
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424df160 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }

    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the copy constructor, the destructor, the dereference and the arrow)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
class NiPointer;

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the index)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class template BSScrapArray over BSTArray with the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BSPathingCell;
class BSNavmeshObstacleUndoData;
struct BSNavmeshClosedDoorInfo;
class BSNavmeshCoverEdge;
struct BSNavmeshEdgeExtraInfo;
class BSNavmeshInfo;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshWaypoint;
class TESObjectCELL;

// src: PDB 1.10.155 (the members at their offsets, the size, 0x18)
struct BSNavmeshTriangle
{
    bool GetFlag(unsigned int auiFlag) const { return (TriangleFlags >> auiFlag) & 1; }

    unsigned short Vertices[3];     // 00
    unsigned short Triangles[3];    // 06
    float fHeight;                  // 0c
    unsigned int TriangleFlags;     // 10
    unsigned char ucTraversalFlags; // 14
    unsigned char unknown015[0x3];
};

// src: PDB 1.10.155 (member, the size, 0xc)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x30)
struct BSNavmeshGrid
{
    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;
};

// src: PDB 1.10.155 (base, the destructor, virtual slot 1, the members at their offsets and CreatePortal, the size,
// 0x208; the members this function does not touch past the arrays are gaps named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    struct DisabledLink;

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    void CreatePortal(const unsigned short ausTri, const unsigned int accumEdgeOnTri, BSNavmesh* apOtherNavmesh,
                      const unsigned short ausOtherTri, const unsigned int accumOtherEdgeOnTri);   // 0x1424ad350

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    unsigned char unknown0a0[0x30];
    BSNavmeshGrid MeshGrid;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> Obstacles;
    unsigned char unknown118[0x8];
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    unsigned char unknown138[0x90];
    BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
};

// src: PDB 1.10.155 (the destructor, virtual slot 1, the size, 0x8)
class TESChildCell
{
public:
    virtual ~TESChildCell();
    virtual TESObjectCELL* GetSaveParentCell() const = 0;
};

// src: PDB 1.10.155 (bases, the destructor, the overrides of the two bases' pure slots, the size, 0x230)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    virtual ~NavMesh();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual unsigned int QNavmeshID() const;

    // src: PC_PDB_2019 0x14073dab0 (the navmesh's parent cell, resolved from the form reference at +0x208; the pack's
    // callee names call it NavMesh::GetSaveParentCell, the shared map has no name at this address)
    TESObjectCELL* FUN_14073dab0() const;
};

namespace
{
    // src: reasoned name (the squared distance between two navmesh vertices)
    // Q14: the distances go through this inline helper with the difference in a named local; the same products
    // written in place give the game's code except for a swap of two xmm registers in the first distance.
    inline float GetSquaredDistance(const NiPoint3& arPt1, const NiPoint3& arPt2)
    {
        const NiPoint3 kDiff = arPt1 - arPt2;
        return kDiff * kDiff;
    }

    // src: PC_PDB_2019 0x1424df160
    void LinkCrossCellTriangleEdges(BSScrapArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> >& arspNavmeshes)
    {
        const unsigned int uiNavmeshCount = arspNavmeshes.size;
        for (unsigned int uiNavmesh = 0; uiNavmesh < uiNavmeshCount; ++uiNavmesh)
        {
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh = arspNavmeshes[uiNavmesh];
            TESObjectCELL* pParentCell = spNavmesh->FUN_14073dab0();
            if (pParentCell)
            {
                const unsigned short usTriangleCount = static_cast<unsigned short>(spNavmesh->Triangles.size);
                for (unsigned short usTri = 0; usTri < usTriangleCount; ++usTri)
                {
                    BSNavmeshTriangle& tri = spNavmesh->Triangles[usTri];
                    if (!tri.GetFlag(5))
                    {
                        for (unsigned int uiVert = 0; uiVert < 3; ++uiVert)
                        {
                            if ((tri.TriangleFlags & (1u << uiVert)) == 0 && tri.Triangles[uiVert] == 0xffff)
                            {
                                const NiPoint3& ptVert1 = spNavmesh->Vertices[tri.Vertices[uiVert]].Location;
                                const NiPoint3& ptVert2 = spNavmesh->Vertices[tri.Vertices[(uiVert + 1) % 3]].Location;
                                bool bFound = false;
                                for (unsigned int uiOtherNavmesh = uiNavmesh + 1; uiOtherNavmesh < uiNavmeshCount && !bFound; ++uiOtherNavmesh)
                                {
                                    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spOtherNavmesh = arspNavmeshes[uiOtherNavmesh];
                                    if (pParentCell != spOtherNavmesh->FUN_14073dab0())
                                    {
                                        const unsigned short usOtherTriangleCount = static_cast<unsigned short>(spOtherNavmesh->Triangles.size);
                                        for (unsigned short usOtherTri = 0; usOtherTri < usOtherTriangleCount && !bFound; ++usOtherTri)
                                        {
                                            BSNavmeshTriangle& otherTri = spOtherNavmesh->Triangles[usOtherTri];
                                            if (!otherTri.GetFlag(5))
                                            {
                                                for (unsigned int uiOtherVert = 0; uiOtherVert < 3 && !bFound; ++uiOtherVert)
                                                {
                                                    if ((otherTri.TriangleFlags & (1u << uiOtherVert)) == 0 && otherTri.Triangles[uiOtherVert] == 0xffff)
                                                    {
                                                        const NiPoint3& ptOtherVert1 = spOtherNavmesh->Vertices[otherTri.Vertices[uiOtherVert]].Location;
                                                        const NiPoint3& ptOtherVert2 = spOtherNavmesh->Vertices[otherTri.Vertices[(uiOtherVert + 1) % 3]].Location;
                                                        // 25.0f: the .rdata constant 0x142c5c8d8, the squared distance (5 units) under which two
                                                        // edge ends count as the same point
                                                        const float fDist1 = GetSquaredDistance(ptVert1, ptOtherVert1);
                                                        const float fDist2 = GetSquaredDistance(ptVert2, ptOtherVert2);
                                                        const float fDist3 = GetSquaredDistance(ptVert1, ptOtherVert2);
                                                        const float fDist4 = GetSquaredDistance(ptVert2, ptOtherVert1);
                                                        if ((fDist1 <= 25.0f && fDist2 <= 25.0f) ||
                                                            (fDist3 <= 25.0f && fDist4 <= 25.0f))
                                                        {
                                                            spNavmesh->CreatePortal(usTri, uiVert, spOtherNavmesh.pPtr, usOtherTri, uiOtherVert);
                                                            bFound = true;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424df160
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
