// src/f4staging/f4blk_140760000_9_f5_mbsintrusiverefcounted-bsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>

// @f4 0x140769e40
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140769e40 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140769e40 (function name, parameter and local names, class layouts of Pathing and the arrays)
// Private stand-ins until include/ has these types; layouts from the offsets this function reads.

class BSNavmeshInfo;
class BSPathingCell;

// src: PDB 1.10.155 (bases, destructor, SetAllocSize, insertion, operator[])
template <class T, class StoragePolicy>
class BSTArray : public StoragePolicy, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (StoragePolicy::QBuffer())
        {
            StoragePolicy::Deallocate();
            size = 0;
        }
    }
    bool SetAllocSize(unsigned int auiCount)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<StoragePolicy>(this), StoragePolicy::QAllocSize(),
                                          auiCount, sizeof(T));
    }
    void InsertAt(unsigned int auiIndex, const T& aItem)
    {
        if (BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<StoragePolicy>(this), StoragePolicy::QBuffer(),
                                              StoragePolicy::QAllocSize(), auiIndex, sizeof(T)))
        {
            new (&static_cast<T*>(StoragePolicy::QBuffer())[auiIndex]) T(aItem);
        }
    }
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int uiIndex) { return static_cast<T*>(StoragePolicy::QBuffer())[uiIndex]; }
    const T& operator[](unsigned int uiIndex) const { return static_cast<const T*>(StoragePolicy::QBuffer())[uiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(unsigned int auiInitialSize)
    {
        this->size = 0;
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiInitialSize, sizeof(T));
    }
};

// The reference-count policy of the smart pointer.
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRef();
        return apObject;
    }
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

// Intrusive reference-counted smart pointer.
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(RefCountPolicy<T>::Acquire(aRhs.pPtr)) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSPathingLocation, 0x30; copy constructor and destructor out of line)
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& aRhs);   // 0x142488de0
    ~BSPathingLocation();                               // 0x1424891c0

    NiPoint3 Location;                                                        // 0x00
    const BSNavmeshInfo* pNavMesh;                                            // 0x10
    const void* pNavMeshes;                                                   // 0x18
    BSPathingCell* pCell;                                                     // 0x20
    unsigned short usTriangle;                                                // 0x28
    unsigned char uiFlags;                                                    // 0x2a
    unsigned char uiClientData;                                               // 0x2b
};

// A cover location: the point behind an edge, the edge and the direction of the cover.
class PathingCoverLocation : public BSPathingLocation
{
public:
    PathingCoverLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavmesh, unsigned short ausTriangle);
    virtual ~PathingCoverLocation() {}

    void SetCoverData(unsigned short ausCoverHeight, unsigned short ausCrouchHeight, unsigned short ausStandHeight,
                      bool abLeanLeft, bool abLeanRight, unsigned char aucEdge);

    NiPoint3 kEdgeStart;            // 0x38
    NiPoint3 kEdgeEnd;              // 0x44
    NiPoint3 kCoverNormal;          // 0x50
    unsigned char usCoverHeight;    // 0x5c
    unsigned char ucCrouchHeight;   // 0x5d
    unsigned char ucStandHeight;    // 0x5e
    bool bLeanLeft;                 // 0x5f
    bool bLeanRight;                // 0x60
    unsigned char ucEdge;           // 0x61
    unsigned char ucFlags;          // 0x62
};

class BSNavmeshCoverEdge
{
public:
    static unsigned char GetCoverHeight(float afHeight, bool abRoundUp, bool abClamp);

    unsigned int uiData0;   // 0x0
    unsigned int uiFlags;   // 0x4
};

struct BSNavmeshEdgeVertices
{
    const NiPoint3* pVertex0;   // 0x0
    const NiPoint3* pVertex1;   // 0x8
};

class BSNavmeshMath
{
public:
    static bool Find2DIntersection(const NiPoint2& arStart0, const NiPoint2& arEnd0, const NiPoint2& arStart1,
                                   const NiPoint2& arEnd1);
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];   // 0x00
    unsigned short Triangles[3];  // 0x06
    unsigned int uiExtraInfo;     // 0x0c
    unsigned int uiFlags;         // 0x10
    unsigned int uiCover;         // 0x14
};


const BSNavmeshInfo* FUN_1424acdf0(const void* apNavmesh);

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    NiPoint3 GetNormal(unsigned short ausTriangle) const;
    unsigned short GetCoverIndexForEdge(unsigned short ausTriangle, int aiEdge) const;
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausCoverIndex) const;
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short ausTriangle, int aiEdge);
    NiPoint3 ComputeTriangleCenter(unsigned short ausTriangle) const
    {
        const BSNavmeshTriangle& tri = Triangles[ausTriangle];
        NiPoint3 center = Vertices[tri.Vertices[0]];
        center += Vertices[tri.Vertices[1]];
        center += Vertices[tri.Vertices[2]];
        center *= 0.333333f;
        return center;
    }

    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;            // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;  // 0x28
};

extern const unsigned int DAT_143744518;
extern const unsigned char DAT_1438a55c8;
extern const unsigned int DAT_1438a5628;
extern const unsigned int DAT_1438a5634;
extern const unsigned int DAT_1438a5638;
extern const unsigned int DAT_1438a5644;
extern const unsigned char DAT_14302faf5;

// The request for cover points.
class PathingRequestCover
{
public:
    virtual ~PathingRequestCover();

    unsigned int uiRefCount;              // 0x08
    BSPathingLocation kStart;             // 0x10
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    float fCoverOffset;                   // 0xc0
    float fCrouchHeight;                  // 0xc4
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    NiPoint3 kThreatLocation;             // 0x140
    float fSearchRadius;                  // 0x14c
    float fStandHeight;                   // 0x150
    float fMaxHeightDifference;           // 0x154
    unsigned int uiMaxLocations;          // 0x158
    bool bUseStandHeight;                 // 0x15c
    bool bAllowBehindThreat;              // 0x15d
    bool bReverseThreatSide;              // 0x15e
    bool bFarthestFirst;                  // 0x15f
    bool bDistanceFromThreat;             // 0x160
    bool bRequireLean;                    // 0x161
    NiPoint3 kPreferredDirection;         // 0x164
    NiPoint3 kSearchLocation;             // 0x170
};

// src: PDB 1.10.155 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>; layout, iterator, begin and end)
template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        T* operator->() const { return pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class BSPathing
{
public:
    virtual ~BSPathing();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class BSPathingCellManager
{
public:
    virtual ~BSPathingCellManager();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    // slot 7: the loaded navmeshes within a radius of a point
    virtual void GetNavmeshesInRadius(const NiPoint3& arCenter, float afRadius,
                                      BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32>& arNavmeshes);
};

class Pathing : public BSPathing, public BSPathingCellManager
{
public:
    unsigned int GetCoverPoints(const BSTSmartPointer<PathingRequestCover, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                                BSScrapArray<PathingCoverLocation>& arReturnArray);
};

// src: PC_PDB_2019 0x140769e40
// The cover points of a request: for each triangle with cover in the navmeshes around the start, near enough and on the
// wanted side of the threat, each covered edge that is high enough gives a point behind the edge's middle, kept when the
// line from it to the threat crosses the edge; the points are kept sorted by their weighted distance, up to the maximum.
unsigned int Pathing::GetCoverPoints(const BSTSmartPointer<PathingRequestCover, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                                     BSScrapArray<PathingCoverLocation>& arReturnArray)
{
    unsigned int uiCount = 0;
    arReturnArray.SetAllocSize(aspRequest->uiMaxLocations);
    BSScrapArray<float> distanceArray(32);

    bool bHasSearchLocation = true;
    NiPoint3 searchLocation = aspRequest->kSearchLocation;
    NiPoint3 startLocation = aspRequest->kStart.Location;
    if (searchLocation == NiPoint3::ZERO)
    {
        searchLocation = startLocation;
        bHasSearchLocation = false;
    }

    NiPoint3 threatPos = aspRequest->kThreatLocation;
    NiPoint2 threatPos2D = { threatPos.x, threatPos.y };
    NiPoint2 threatDir2D = { searchLocation.x - threatPos.x, searchLocation.y - threatPos.y };

    unsigned short usStandHeight = BSNavmeshCoverEdge::GetCoverHeight(aspRequest->fStandHeight, true, false);
    unsigned short usCrouchHeight = BSNavmeshCoverEdge::GetCoverHeight(aspRequest->fCrouchHeight, true, false);
    float fRadiusSq = aspRequest->fSearchRadius * aspRequest->fSearchRadius;

    BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> navmeshes;
    GetNavmeshesInRadius(aspRequest->kStart.Location, aspRequest->fSearchRadius, navmeshes);

    bool bUseStandHeight = aspRequest->bUseStandHeight;
    bool bRequireLean = aspRequest->bRequireLean;
    NiPoint3 normal;
    for (BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32>::Iterator it = navmeshes.begin(),
                                                                                         itEnd = navmeshes.end();
         it != itEnd; ++it)
    {
        BSTSmartPointer<BSNavmesh> spNavmesh(*it);
        unsigned short usNumTriangles = static_cast<unsigned short>(spNavmesh->Triangles.GetSize());
        for (unsigned short usTriangle = 0; usTriangle < usNumTriangles; ++usTriangle)
        {
            const BSNavmeshTriangle& triangle = spNavmesh->Triangles[usTriangle];
            if (!((triangle.uiFlags & DAT_143744518) > 0))
                continue;

            NiPoint3 center = spNavmesh->ComputeTriangleCenter(usTriangle);
            NiPoint3 toSearch = searchLocation - center;
            float fDistance = toSearch * toSearch;
            if (bHasSearchLocation)
            {
                NiPoint3 toStart = startLocation - center;
                if (toStart * toStart > fRadiusSq)
                    continue;
            }
            else if (fDistance > fRadiusSq)
            {
                continue;
            }

            NiPoint3 preferred = aspRequest->kPreferredDirection;
            if (aspRequest->bDistanceFromThreat)
            {
                NiPoint3 toThreat = threatPos - center;
                fDistance = toThreat * toThreat;
                if (preferred != NiPoint3::ZERO)
                {
                    float fDot = toThreat * preferred;
                    fDistance += fDot * fDot / fDistance * 2.0f;
                }
            }
            else
            {
                if (preferred != NiPoint3::ZERO)
                {
                    float fDot = preferred * toSearch;
                    fDistance += fDot * fDot / fDistance * 2.0f;
                }
            }

            if (fabsf(searchLocation.z - center.z) > aspRequest->fMaxHeightDifference)
                continue;

            float fSide = (center.x - threatPos2D.x) * threatDir2D.x + (center.y - threatPos2D.y) * threatDir2D.y;
            if (aspRequest->bReverseThreatSide)
                fSide = -fSide;
            if (!aspRequest->bAllowBehindThreat && fSide <= 0.0f)
                continue;

            normal = spNavmesh->GetNormal(usTriangle);
            for (unsigned short usEdge = 0; usEdge < 2; ++usEdge)
            {
                unsigned short usCoverIndex = spNavmesh->GetCoverIndexForEdge(usTriangle, usEdge);
                if (usCoverIndex != 0xFFFF)
                {
                    const BSNavmeshCoverEdge& coverEdge = spNavmesh->QCoverEdge(usCoverIndex);
                    unsigned short usCoverHeight = static_cast<unsigned char>(coverEdge.uiFlags) & DAT_1438a55c8;
                    bool bLeanLeft = ((coverEdge.uiFlags & DAT_1438a5628) >> DAT_1438a5634) != 0;
                    bool bLeanRight = ((coverEdge.uiFlags & DAT_1438a5638) >> DAT_1438a5644) != 0;
                    if (static_cast<unsigned char>(usCoverHeight) == DAT_14302faf5)
                    {
                        if (bRequireLean)
                            continue;
                    }
                    else if (usCoverHeight < (bUseStandHeight ? usStandHeight : usCrouchHeight))
                    {
                        continue;
                    }
                    if (!bLeanLeft && !bLeanRight && usCoverHeight > usStandHeight && !bRequireLean)
                        continue;
                    BSNavmeshEdgeVertices edge = spNavmesh->GetEdgeVertices(usTriangle, usEdge);
                    NiPoint3 edgeDir = *edge.pVertex1 - *edge.pVertex0;
                    NiPoint3 middle = *edge.pVertex0 + edgeDir * 0.5f;
                    NiPoint3 coverNormal;
                    coverNormal = edgeDir.Cross(normal);
                    coverNormal.z = 0.0f;
                    coverNormal.Unitize();
                    float fCoverOffset = aspRequest->fCoverOffset;
                    NiPoint3 checkPoint = middle - coverNormal * fCoverOffset;
                    NiPoint2 checkPoint2D = { checkPoint.x, checkPoint.y };
                    NiPoint2 edge0 = { edge.pVertex0->x, edge.pVertex0->y };
                    NiPoint2 edge1 = { edge.pVertex1->x, edge.pVertex1->y };
                    if (BSNavmeshMath::Find2DIntersection(checkPoint2D, threatPos2D, edge0, edge1))
                    {
                        PathingCoverLocation newLoc(checkPoint, FUN_1424acdf0(spNavmesh.pPtr), usTriangle);
                        newLoc.kEdgeStart = *edge.pVertex1;
                        newLoc.kEdgeEnd = *edge.pVertex0;
                        newLoc.kCoverNormal = coverNormal;
                        newLoc.SetCoverData(usCoverHeight, usCrouchHeight, usStandHeight, bLeanLeft, bLeanRight,
                                            static_cast<unsigned char>(usEdge));

                        unsigned int uiIndex = 0;
                        for (; uiIndex < uiCount; ++uiIndex)
                        {
                            if (aspRequest->bFarthestFirst ? fDistance > distanceArray[uiIndex]
                                                           : fDistance < distanceArray[uiIndex])
                                break;
                        }
                        distanceArray.InsertAt(uiIndex, fDistance);
                        arReturnArray.InsertAt(uiIndex, newLoc);
                        ++uiCount;
                        if (uiCount >= aspRequest->uiMaxLocations)
                            return uiCount;
                    }
                }
            }
        }
    }
    return uiCount;
}
}   // namespace f4m_140769e40
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
