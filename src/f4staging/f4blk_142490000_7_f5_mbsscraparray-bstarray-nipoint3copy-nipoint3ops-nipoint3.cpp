// src/f4staging/f4blk_142490000_7_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x142497600
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142497600 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPointer(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPointer;
        if (pOld)
            pOld->DecRefCount();
    }
    T* operator->() const { return pPointer; }

    T* pPointer;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    struct iterator {
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const T* apEnd) const { return pItem != apEnd; }
        T* pItem;
    };
    iterator begin() const
    {
        if (!size)
            return 0;
        else
            return static_cast<T*>(this->data);
    }
    T* end() const
    {
        if (!size)
            return 0;
        else
            return static_cast<T*>(this->data) + size;
    }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }
    void Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T(arItem);
    }
    void push_back(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(arItem);
    }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct BSNavmeshVertex {
    NiPoint3 Location;
};
struct BSNavmeshTriangle {
    bool IsTraversable(unsigned char aucActorTraversalFlags) const
    {
        const bool bWater = (ucTraversalFlags >> 4) & 1;
        const bool bLand = ucTraversalFlags & 1;
        const bool bJump = (ucTraversalFlags >> 2) & 1;
        const bool bCanWalk = !(aucActorTraversalFlags & 0x10);
        const bool bCanJump = (aucActorTraversalFlags >> 1) & 1;
        const bool bCanSwim = (aucActorTraversalFlags >> 3) & 1;
        return (!bWater || bCanSwim) && (!bLand || bCanWalk) && (!bJump || bCanJump || bCanSwim);
    }

    bool HasFlag(unsigned int auiBit) const { return ((TriangleFlags >> auiBit) & 1) != 0; }

    unsigned short Vertices[3];   // 0x0
    unsigned short Triangles[3];  // 0x6
    float fHeight;                // 0xc
    unsigned int TriangleFlags;   // 0x10
    unsigned char ucTraversalFlags;   // 0x14
};

class BSIntrusiveRefCounted {
public:
    long iRefCount;
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }
    bool GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh>& aspReturnNavMesh, unsigned short& arOtherTriangleIndex);
    NiPoint3 GetTriangleCenter(unsigned short ausTriangle) const
    {
        const BSNavmeshTriangle& rTriangle = Triangles[ausTriangle];
        NiPoint3 sum = Vertices[rTriangle.Vertices[0]].Location;
        sum += Vertices[rTriangle.Vertices[1]].Location;
        sum += Vertices[rTriangle.Vertices[2]].Location;
        return sum * 0.333333f;
    }

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;   // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

class BSNavmeshMath {
public:
    static void ProjectPointOntoSegment(const NiPoint3& aPoint, const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd, NiPoint3& arRetPoint);
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle) : pNavMesh(apNavMesh), usTriangle(ausTriangle) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle) {}
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle, int aiEdge) : BSFastNavmeshTriHandle(apNavMesh, ausTriangle), iEdge(aiEdge) {}
    int iEdge;
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavMesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& aLocation)
        : BSFastNavmeshEdgeHandle(apNavMesh, ausTriangle, aiEdge), Location(aLocation) {}
    NiPoint3 Location;
};
struct FoundEdge : BSFastNavmeshEdgeLocation {
    FoundEdge(BSNavmesh* apNavMesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& aLocation, float afDistanceSqr, float afHeight)
        : BSFastNavmeshEdgeLocation(apNavMesh, ausTriangle, aiEdge, aLocation), fDistanceSqr(afDistanceSqr), fHeight(afHeight) {}
    float fDistanceSqr;
    float fHeight;
};

class BSNavmeshInfo;
struct BSNavmeshTriangleHandle {
    BSNavmeshTriangleHandle() {}
    BSNavmeshTriangleHandle(const BSNavmeshTriangleHandle& arHandle) : pNavMeshInfo(arHandle.pNavMeshInfo), usTriangle(arHandle.usTriangle) {}
    const BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle : BSNavmeshTriangleHandle {
    int iEdge;
};
struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle {
    BSNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& aFastEdgeLocation);
    NiPoint3 Location;
};

extern const NiPoint3 DAT_1438487e0;
extern int FUN_142494d50(const void* apFirst, const void* apSecond);

template <class Meshes>
bool FindClosestEdgesInternal(BSPathingLocation& aLocation, unsigned char aucActorTraversalFlags, unsigned int aiMaxCount,
                              const Meshes& arMeshesArray, float afDistance, BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges);

// src: PC_PDB_2019 0x142497600
template <>
bool FindClosestEdgesInternal<BSScrapArray<BSTSmartPointer<BSNavmesh> > >(
    BSPathingLocation& aLocation, unsigned char aucActorTraversalFlags, unsigned int aiMaxCount,
    const BSScrapArray<BSTSmartPointer<BSNavmesh> >& arMeshesArray, float afDistance, BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges)
{
    const float fDistanceSqr = afDistance * afDistance;
    BSScrapArray<FoundEdge> FoundEdges;
    BSScrapArray<BSTSmartPointer<BSNavmesh> >::iterator iter = arMeshesArray.begin();
    BSTSmartPointer<BSNavmesh>* const pEnd = arMeshesArray.end();
    for (; iter != pEnd; ++iter) {
        // Q14: the mesh is held as a raw pointer with explicit reference counting; a BSTSmartPointer copy takes another register.
        BSNavmesh* const pMesh = (*iter).pPointer;
        if (pMesh)
            pMesh->IncRefCount();
        for (unsigned int i = 0; i < pMesh->Triangles.size; ++i) {
            const unsigned short usTriangle = static_cast<unsigned short>(i);
            const BSNavmeshTriangle& rTriangle = pMesh->Triangles[usTriangle];
            if (rTriangle.HasFlag(5))
                continue;
            if (!rTriangle.IsTraversable(aucActorTraversalFlags))
                continue;
            for (int iEdge = 0; iEdge < 3; ++iEdge) {
                bool bOpen = rTriangle.Triangles[iEdge] == 0xffff;
                if (!bOpen) {
                    bOpen = true;
                    BSTSmartPointer<BSNavmesh> spotherMesh;
                    unsigned short usotherTri = 0xffff;
                    if (pMesh->GetMatchingTri(usTriangle, iEdge, spotherMesh, usotherTri)) {
                        const BSNavmeshTriangle* pOther = &spotherMesh->Triangles[usotherTri];
                        if (pOther)
                            bOpen = !pOther->IsTraversable(aucActorTraversalFlags);
                    }
                }
                if (!bOpen)
                    continue;

                NiPoint3 closestPoint = DAT_1438487e0;
                BSNavmeshMath::ProjectPointOntoSegment(aLocation.Location, pMesh->Vertices[rTriangle.Vertices[iEdge]].Location,
                                                       pMesh->Vertices[rTriangle.Vertices[static_cast<unsigned int>((iEdge + 1) % 3)]].Location, closestPoint);
                const NiPoint3 delta = aLocation.Location - closestPoint;
                const float fEdgeDistanceSqr = delta.x * delta.x + delta.y * delta.y;
                if (fEdgeDistanceSqr < fDistanceSqr) {
                    FoundEdges.Add(FoundEdge(pMesh, usTriangle, iEdge,
                                             closestPoint + (pMesh->GetTriangleCenter(usTriangle) - closestPoint) * 0.1f,
                                             fEdgeDistanceSqr, delta.z));
                }
            }
        }
        pMesh->DecRefCount();
    }

    if (FoundEdges.size) {
        qsort(FoundEdges.data, FoundEdges.size, sizeof(FoundEdge), FUN_142494d50);
        const unsigned int uiCount = aiMaxCount < FoundEdges.size ? aiMaxCount : FoundEdges.size;
        for (unsigned int i = 0; i < uiCount; ++i)
            aRetEdges.push_back(BSNavmeshEdgeLocation(FoundEdges[i]));
    }
    return aRetEdges.size != 0;
}
}   // namespace f4m_142497600
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
