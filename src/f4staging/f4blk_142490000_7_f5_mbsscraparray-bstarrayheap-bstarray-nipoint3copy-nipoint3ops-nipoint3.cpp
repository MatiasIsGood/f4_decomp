// src/f4staging/f4blk_142490000_7_f5_mbsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include <stdlib.h>
#include <intrin.h>
#include <new>

// @f4 0x142497c80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142497c80 {
// src: PC_PDB_2019 0x142497c80
// FindClosestEdgesInternal<BSTObjectArena<BSTSmartPointer<BSNavmesh>,BSTObjectArenaScrapAlloc,32>> (BSPathfinding/BSPathfind.cpp).
// The same template text also compiles to the matched <BSScrapArray<BSTSmartPointer<BSNavmesh>>> instantiation 0x142497600.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmesh;
class BSNavmeshInfo;

// The reference-count policy of BSTSmartPointer (names: PC_PDB_2019 symbols).
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); }
    static void Release(T* apObject) { if (apObject && apObject->DecRefCount() == 0) delete apObject; }
};

// The intrusive smart pointer (name: PC_PDB_2019 symbols; one pointer member).
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) { RefManager<T>::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pObject(arPtr.pObject) { RefManager<T>::Acquire(pObject); }
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// The navmesh's reference count: a vtable, then the count at 0x8 (layout from the bytes; reasoned name).
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted() {}
    unsigned int IncRefCount() { return (unsigned int)_InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount() { return (unsigned int)_InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

// BSTArray and its const iterator (names: PC_PDB_2019 symbols; kit base types from BSTArray.h).
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayConstIterator& arIter) const { return pCurrent != arIter.pCurrent; }

    const T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    BSTArray() {}
    ~BSTArray() {
        T* pData = QData();
        if (pData) {
            for (unsigned int i = 0; i < QSize(); ++i)
                pData[i].~T();
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }

    unsigned int QSize() const { return BSTArrayBase::size; }
    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
    const T* QData() const { return static_cast<const T*>(Allocator::data); }
    T& operator[](unsigned int auiIndex) { return QData()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return QData()[auiIndex]; }

    const_iterator begin() const { return const_iterator(QSize() == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(QSize() == 0 ? 0 : QData() + QSize()); }

    unsigned int AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, Allocator::QAllocSize(), sizeof(T));
    }
    unsigned int Add(const T& arItem) {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != (unsigned int)-1)
            new (&QData()[uiIndex]) T(arItem);
        return uiIndex;
    }
    unsigned int Add(T&& arItem) {
        const unsigned int uiIndex = AddUninitialized();
        new (&QData()[uiIndex]) T(static_cast<T&&>(arItem));
        return uiIndex;
    }
};

// BSScrapArray<T> (name: PC_PDB_2019 symbols).
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
};

// A navmesh triangle, 0x18 bytes (layout from the bytes; reasoned field names).
struct BSNavmeshTriangle {
    unsigned short Vertices[3];        // 0x00
    unsigned short Triangles[3];       // 0x06: the neighbour across each edge, 0xFFFF on a boundary
    unsigned int uiExtraInfo;          // 0x0C
    unsigned int uiFlags;              // 0x10
    unsigned char ucTraversalFlags;    // 0x14

    bool IsDeleted() const { return (uiFlags >> 5) & 1; }
    bool IsEdgeOpen(int aiEdge) const { return Triangles[aiEdge] == 0xFFFF; }
    unsigned short GetVertex(unsigned int auiCorner) const { return Vertices[auiCorner]; }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    bool GetMatchingTri(unsigned short ausTri, int aiEdge, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspMesh, unsigned short& arusTri);

    void GetTriangleCenter(unsigned short ausTri, NiPoint3& arCenter) {
        const BSNavmeshTriangle& tri = Triangles[ausTri];
        arCenter = Vertices[tri.Vertices[0]];
        arCenter += Vertices[tri.Vertices[1]];
        arCenter += Vertices[tri.Vertices[2]];
        arCenter *= 0.333333f;
    }

    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;              // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;    // 0x28
};

// src: PC_PDB_2019 symbols (BSNavmeshMath::ProjectPointOntoSegment)
class BSNavmeshMath {
public:
    static void ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arStart, const NiPoint3& arEnd, NiPoint3& arResult);
};

// The edge handles and locations (names: PC_PDB_2019 symbols; layouts from the bytes; reasoned field names).
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), usTriangle(arHandle.usTriangle) {}
    BSNavmesh* pNavmesh;               // 0x00
    unsigned short usTriangle;         // 0x08
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;                         // 0x10
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                 // 0x18
};

struct BSNavmeshTriHandle {
    BSNavmeshTriHandle() {}
    BSNavmeshTriHandle(const BSNavmeshTriHandle& arHandle) : pNavmeshInfo(arHandle.pNavmeshInfo), usTriangle(arHandle.usTriangle) {}
    const BSNavmeshInfo* pNavmeshInfo; // 0x00
    unsigned short usTriangle;         // 0x08
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdge;                         // 0x10
};

struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle {
    BSNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& arLocation);
    NiPoint3 Location;                 // 0x18
};

// The element of FoundEdges, 0x30 bytes (name: PC_PDB_2019 symbols; layout from its Add, 0x14249ab90).
struct FastNavMeshEdgeLocationProxy : BSFastNavmeshEdgeLocation {
    float fDistSqr;                    // 0x28
    float fZDelta;                     // 0x2C
};

extern const NiPoint3 DAT_1438487e0;
int __cdecl FUN_142494d50(const void* apA, const void* apB);

// The traversal test of a triangle for an actor's traversal flags.
inline bool CanActorTraverse(const BSNavmeshTriangle& arTri, unsigned char aucActorTraversalFlags)
{
    const unsigned char ucTri = arTri.ucTraversalFlags;
    const unsigned char ucTri0 = ucTri & 1;
    const unsigned char ucTri2 = (ucTri >> 2) & 1;
    const unsigned char ucB = (aucActorTraversalFlags >> 3) & 1;
    const unsigned char ucC = !((aucActorTraversalFlags >> 4) & 1);
    const unsigned char ucA = (aucActorTraversalFlags >> 1) & 1;
    return (!(ucTri & 0x10) || ucB) && (!ucTri0 || ucC) && (!ucTri2 || ucA || ucB);
}

class ScrapHeap;

// The arena's scrap allocator, the base at 0x0 (name: PC_PDB_2019).
struct BSTObjectArenaScrapAlloc {
    ScrapHeap* pScrapHeap;
};

// BSTObjectArena: fields from PC_PDB_2019; Begin/End as their kept copies 0x140026fe0 and 0x1400ee520.
template <class T, class Allocator, unsigned int PAGE_SIZE>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char* GetStart() { return Buffer; }
        char* GetEnd() { return Buffer + sizeof(Buffer); }

        char Buffer[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    struct Iterator {
        Iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        Iterator& operator++() {
            pPos += sizeof(T);
            if (pPos >= pPage->GetEnd()) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->GetStart();
            }
            return *this;
        }
        bool operator!=(const Iterator& arIter) const { return pPos != arIter.pPos; }

        char* pPos;
        Page* pPage;
    };

    Iterator Begin() const { return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? pCurrHeadPos : 0, pHead); }
    Iterator End() const {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->GetEnd() && pCurr->pNext)
            pPos = pCurr->pNext->GetStart();
        return Iterator(pPos, 0);
    }
    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

    Page* pHead;           // 0x08
    Page** ppTail;         // 0x10
    Page* pCurr;           // 0x18
    Page* pAvail;          // 0x20
    char* pCurrAddPos;     // 0x28
    char* pCurrHeadPos;    // 0x30
    unsigned int Size;     // 0x38
};

template <class T>
bool FindClosestEdgesInternal(BSPathingLocation& aLocation, unsigned char aucActorTraversalFlags, unsigned int aiMaxCount, const T& arMeshesArray, float afDistance, BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges)
{
    const float fMaxDistSqr = afDistance * afDistance;
    BSScrapArray<FastNavMeshEdgeLocationProxy> FoundEdges;

    for (const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& rspMesh : arMeshesArray) {
        BSNavmesh* pMesh = rspMesh.get();
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spMesh(pMesh);
        for (unsigned int i = 0; i < pMesh->Triangles.QSize(); ++i) {
            const unsigned short usTri = (unsigned short)i;
            const BSNavmeshTriangle& tri = pMesh->Triangles[usTri];
            if (tri.IsDeleted() || !CanActorTraverse(tri, aucActorTraversalFlags))
                continue;

            for (int iEdge = 0; iEdge < 3; ++iEdge) {
                bool bBoundary = tri.IsEdgeOpen(iEdge);
                if (!bBoundary) {
                    bBoundary = true;
                    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
                    unsigned short usotherTri = 0xFFFF;
                    if (pMesh->GetMatchingTri(usTri, iEdge, spotherMesh, usotherTri)) {
                        const BSNavmeshTriangle* pOtherTri = &spotherMesh->Triangles[usotherTri];
                        if (pOtherTri)
                            bBoundary = !CanActorTraverse(*pOtherTri, aucActorTraversalFlags);
                    }
                }
                if (!bBoundary)
                    continue;

                NiPoint3 closestPoint = DAT_1438487e0;
                BSNavmeshMath::ProjectPointOntoSegment(aLocation.Location, pMesh->Vertices[tri.GetVertex(iEdge)], pMesh->Vertices[tri.GetVertex((iEdge + 1) % 3)], closestPoint);
                const NiPoint3 kDelta = aLocation.Location - closestPoint;
                const float fDistSqr = kDelta.x * kDelta.x + kDelta.y * kDelta.y;
                if (fDistSqr < fMaxDistSqr) {
                    NiPoint3 kCenter;
                    pMesh->GetTriangleCenter(usTri, kCenter);

                    FastNavMeshEdgeLocationProxy kProxy;
                    kProxy.pNavmesh = pMesh;
                    kProxy.usTriangle = usTri;
                    kProxy.iEdge = iEdge;
                    kProxy.Location = closestPoint + (kCenter - closestPoint) * 0.1f;
                    kProxy.fDistSqr = fDistSqr;
                    kProxy.fZDelta = kDelta.z;
                    FoundEdges.Add(kProxy);
                }
            }
        }
    }

    if (FoundEdges.QSize()) {
        qsort(FoundEdges.QData(), FoundEdges.QSize(), sizeof(FastNavMeshEdgeLocationProxy), FUN_142494d50);
        const unsigned int uiCount = aiMaxCount < FoundEdges.QSize() ? aiMaxCount : FoundEdges.QSize();
        for (unsigned int i = 0; i < uiCount; ++i)
            aRetEdges.Add(BSNavmeshEdgeLocation(FoundEdges[i]));
    }
    return aRetEdges.QSize() != 0;
}
template bool FindClosestEdgesInternal<BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> >(BSPathingLocation&, unsigned char, unsigned int, const BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>&, float, BSScrapArray<BSNavmeshEdgeLocation>&);
}   // namespace f4m_142497c80
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
