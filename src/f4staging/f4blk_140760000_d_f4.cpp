// src/f4staging/f4blk_140760000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x14076d890
namespace f4m_14076d890 {
class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    BSIntrusiveRefCounted refCount;     // 0x08
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->refCount.uiRefCount); }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->refCount.uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager::Release(object);
    }

    T* pPtr;
};

struct BSTObjectArenaScrapAlloc {
    void* pAllocator;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page;

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    void* Reserve();

public:
    Page* pHead;            // 0x08
    Page** ppTail;          // 0x10
    Page* pCurr;            // 0x18
    Page* pAvail;           // 0x20
    char* pCurrAddPos;      // 0x28
    char* pCurrHeadPos;     // 0x30
    unsigned int Size;      // 0x38
};

// src: PC_PDB_2019 0x14076d890
template <>
template <>
unsigned int BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32>::Add<BSTSmartPointer<NavMesh> >(BSTSmartPointer<NavMesh> aP0)
{
    void* memory = Reserve();
    if (memory)
        new (memory) BSTSmartPointer<BSNavmesh>(aP0);
    return Size - 1;
}
}   // namespace f4m_14076d890

// @f4 0x14076df00
namespace f4m_14076df00 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class BSNavmeshInfo;
class BSPathingCell;
template <class T, class A> class BSTArray;

class BSPathingLocation {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation(const BSPathingLocation&);
};

class PathingCoverLocation : public BSPathingLocation {
public:
    virtual ~PathingCoverLocation();
    NiPoint3 LeftVertex, RightVertex, EdgeDirection;
    unsigned char cCoverHeight;
    bool bStandCover, bHigherThanCrouch, bLeftEdgeOpen, bRightEdgeOpen;
    unsigned char cEdge, cState;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x14076df00
void BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::ConstructItems<const PathingCoverLocation&>(unsigned aiStartIndex, unsigned aiCount, const PathingCoverLocation& aP0)
{
    PathingCoverLocation* next = static_cast<PathingCoverLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PathingCoverLocation(aP0);
}
}   // namespace f4m_14076df00
