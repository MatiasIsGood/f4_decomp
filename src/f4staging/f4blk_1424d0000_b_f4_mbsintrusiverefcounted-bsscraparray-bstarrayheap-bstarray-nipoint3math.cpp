// src/f4staging/f4blk_1424d0000_b_f4_mbsintrusiverefcounted-bsscraparray-bstarrayheap-bstarray-nipoint3math.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x1424dbe00
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
namespace f4m_1424dbe00 {
// src: PC_PDB_2019 0x1424dbe00
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

template <class T>
struct BSTArrayConstIterator {
    explicit BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() {
        pCurrent += 1;
        return *this;
    }

    const T* pCurrent;
};

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T> {
    explicit BSTArrayIterator(T* current) : BSTArrayConstIterator<T>(current) {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    typedef BSTArrayIterator<T> iterator;

    BSTArray() {}
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned index) { return static_cast<T*>(this->QBuffer())[index]; }
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->QBuffer())[index]; }
    iterator begin() { return iterator(FirstElement()); }
    iterator end() { return iterator(PastLastElement()); }
    const_iterator begin() const { return const_iterator(FirstElementConst()); }
    const_iterator end() const { return const_iterator(PastLastElement()); }

    void Add(const T& item) {
        unsigned index;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = AddUninitialized(allocator, this->capacity, sizeof(T));
        }
        if (index != UINT32_MAX) {
            T* pItem = &(*this)[index];
            new (pItem) T(item);
        }
    }

    void RemoveAt(unsigned index) {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }

private:
    T* FirstElement() const {
        return size == 0 ? nullptr : static_cast<T*>(this->data);
    }
    const T* FirstElementConst() const {
        return size == 0 ? nullptr : static_cast<const T*>(this->data);
    }
    T* PastLastElement() const {
        return size == 0 ? nullptr : static_cast<T*>(this->data) + size;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace BSTArrayInternal {
    void SwapElements(void* first, void* second, void* buffer, unsigned itemSize);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSIntrusiveRefCounted*>(object)->uiRefCount)); }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T* object) : pPtr(object) {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr)
            RefManager<T>::Acquire(other.pPtr);
    }
    ~BSTSmartPointer() { if (pPtr) { if (pPtr->DecRef() == 0) delete pPtr; } }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSNavmesh;

// src: PDB 1.10.155
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other) {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
        return *this;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other) {
        BSFastNavmeshTriHandle::operator=(other);
        iEdgeIndex = other.iEdgeIndex;
        return *this;
    }
    bool operator==(const BSFastNavmeshEdgeHandle& other) const {
        return pNavMesh == other.pNavMesh && usTriangle == other.usTriangle && iEdgeIndex == other.iEdgeIndex;
    }

    int iEdgeIndex;
};

// src: PDB 1.10.155
struct BSNavmeshTriangleEdgePortal {
    unsigned int OtherMeshID;
    unsigned short sTriangle;
    unsigned char EdgeIndex;
};

// src: PDB 1.10.155
struct BSNavmeshEdgeExtraInfo {
    int eType;
    BSNavmeshTriangleEdgePortal Portal;
};

// A navmesh vertex position.  src: PDB 1.10.155 (the size, 0xc)
struct NavPoint3 {
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (the member at its offset, the size, 0xc)
struct BSNavmeshVertex {
    NavPoint3 Location;
};
// src: PDB 1.10.155 (members at their offsets, the size, 0x18)
struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};
struct BSNavmeshInfo;

// src: PDB 1.10.155
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
    BSNavmeshInfo* FUN_1424acdf0() const;   // the navmesh's info record
    void CreatePortal(unsigned short triangle, unsigned int edge, BSNavmesh* otherNavmesh, unsigned short otherTriangle,
                      unsigned int otherEdge);

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
};

// src: PDB 1.10.155
class TESChildCell {
public:
    virtual ~TESChildCell();
};

class TESObjectCELL;
class NavMeshArray;

// src: PDB 1.10.155
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsIgnored() const { return (iFormFlags >> 11) & 1; }
};

typedef BSTSmartPointer<NavMesh> NavMeshPtr;

// src: PDB 1.10.155
struct BSNavmeshInfo {
    unsigned int NavMeshID;
};

struct NavMeshInfo : BSNavmeshInfo {};

class BSPathingCell;
class BSNavmeshObstacleData;

extern BSReadWriteLock DAT_145a05fd0;   // NavMeshArray::ArrayAccessLock

// src: PDB 1.10.155
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PDB 1.10.155
class NavMeshArray {
public:
    NavMeshPtr GetNavMeshByIndex(unsigned index) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(DAT_145a05fd0);
        if (index >= NavMeshes.size)
            return NavMeshPtr();
        return NavMeshes[index];
    }

    BSTArray<NavMeshPtr> NavMeshes;
};

class TESObjectCELL {
public:
    NavMeshArray* GetNavMeshArray();
};

TESObjectCELL* FUN_14073dab0(NavMesh* navmesh);   // NavMesh::GetSaveParentCell

namespace {
    // src: PC_PDB_2019 0x1424defc0 (declaration only: defined later in the same unit)
    __declspec(noalias) void GatherOpenEdges(const NavMeshPtr& arspNavmesh, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA,
                         unsigned short aStartTriIndex, unsigned short aEndTriIndex);
}

bool AreEdgesConnectable(const BSFastNavmeshEdgeHandle& first, const BSFastNavmeshEdgeHandle& second);

// src: PC_PDB_2019 (signature)
void ClosestPointsOnNavSegments(const NavPoint3& segment1Start, const NavPoint3& segment1End, const NavPoint3& segment2Start,
                                const NavPoint3& segment2End, float& parameter1, NavPoint3& point1, float& parameter2,
                                NavPoint3& point2);

// A pair of open edges that can be joined by a portal, with its score.  src: PDB 1.10.155
struct ValidPortalLink {
    ValidPortalLink(const BSFastNavmeshEdgeHandle& edgeA, const BSFastNavmeshEdgeHandle& edgeB)
        : EdgeA(edgeA), EdgeB(edgeB), Score(-FLT_MAX) {}

    // src: PC_PDB_2019 0x1424e0ea0
    float CalculateScore()
    {
        Score = -FLT_MAX;
        BSNavmesh* navmeshA = EdgeA.pNavMesh;
        BSNavmesh* navmeshB = EdgeB.pNavMesh;
        if (navmeshA && navmeshB) {
            const BSNavmeshTriangle* triangleA = &navmeshA->Triangles[EdgeA.usTriangle];
            const BSNavmeshTriangle* triangleB = &navmeshB->Triangles[EdgeB.usTriangle];
            if (triangleA && triangleB) {
                const NavPoint3* startA = &navmeshA->Vertices[triangleA->Vertices[EdgeA.iEdgeIndex]].Location;
                const NavPoint3* endA = &navmeshA->Vertices[triangleA->Vertices[(EdgeA.iEdgeIndex + 1) % 3]].Location;
                const NavPoint3* startB = &navmeshB->Vertices[triangleB->Vertices[EdgeB.iEdgeIndex]].Location;
                const NavPoint3* endB = &navmeshB->Vertices[triangleB->Vertices[(EdgeB.iEdgeIndex + 1) % 3]].Location;
                if (startA && endA && startB && endB) {
                    const NavPoint3 segmentAStart = *startA;
                    const NavPoint3 segmentAEnd = *endA;
                    NiPoint3 directionA;
                    directionA.x = segmentAEnd.x - segmentAStart.x;
                    const float lengthA = directionA.UnitizeGetLength();
                    directionA.y = segmentAEnd.y - segmentAStart.y;
                    directionA.z = segmentAEnd.z - segmentAStart.z;

                    const NavPoint3 segmentBStart = *startB;
                    const NavPoint3 segmentBEnd = *endB;
                    NiPoint3 directionB;
                    auto t1 = segmentBStart.x;
                    directionB.x = segmentBEnd.x - t1;
                    directionB.y = segmentBEnd.y - segmentBStart.y;
                    directionB.z = segmentBEnd.z - segmentBStart.z;
                    const float lengthB = directionB.UnitizeGetLength();

                    const float alignment = fabsf(directionB.Dot(directionA));

                    float parameterA = FLT_MAX;
                    float parameterB = FLT_MAX;
                    NavPoint3 closestA = { FLT_MAX, FLT_MAX, FLT_MAX };
                    NavPoint3 closestB = { FLT_MAX, FLT_MAX, FLT_MAX };
                    ClosestPointsOnNavSegments(segmentAStart, segmentAEnd, segmentBStart, segmentBEnd, parameterA, closestA,
                                               parameterB, closestB);

                    const float deltaX = closestA.x - closestB.x;
                    const float deltaY = closestA.y - closestB.y;
                    const float lengthDifference = fabsf(lengthB - lengthA);
                    const float separation = sqrtf(deltaY * deltaY + deltaX * deltaX);
                    if (lengthDifference > 256.0f || separation > 64.0f) {
                        Score = -FLT_MAX;
                    } else {
                        float lengthScore = 256.0f - lengthDifference;
                        if (lengthScore < 0.0f)
                            lengthScore = 0.0f;
                        float separationScore = 64.0f - separation;
                        if (separationScore < 0.0f)
                            separationScore = 0.0f;
                        Score = alignment * 512.0f + lengthScore + separationScore;
                    }
                }
            }
        }
        return Score;
    }

    BSFastNavmeshEdgeHandle EdgeA;
    BSFastNavmeshEdgeHandle EdgeB;
    float Score;
};


int FUN_1424e0d70(const ValidPortalLink& first, const ValidPortalLink& second);   // ValidPortalLink::CompareScores
void FUN_1424e19a0(BSTArray<ValidPortalLink, BSScrapArrayAllocator>& array, unsigned start, unsigned count,
                   int (&compare)(const ValidPortalLink&, const ValidPortalLink&));   // ArrayBuildHeap

class BSThread {
public:
    virtual ~BSThread();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

namespace DynamicNavmesh {
    class BuildTask;

    class BuildThread : public BSThread {
    public:
        // src: PDB 1.10.155
        struct NavmeshReplacementRecord {
            NavMeshInfo* pInfo;
            NavMeshPtr spNewNavmesh;
            NavMeshPtr spOriginalNavmesh;
            BSTArray<BSNavmeshObstacleData*> spObstaclesA;
        };

        // src: PDB 1.10.155
        struct InjectedNavmeshRecord {
            unsigned int uiNavmeshID;
            BSPathingCell* spParentCell;
            NavMeshInfo* pInfo;
            NavMeshPtr spNavmesh;
        };

    private:
        NavmeshReplacementRecord* GetNavmeshReplacementRecord(const NavMeshPtr& navmesh);
        NavmeshReplacementRecord* GetNavmeshReplacementRecord(unsigned int navmeshID);
        void ConnectExternalPortals();

        BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
        BSTArray<InjectedNavmeshRecord> InjectedNavmeshesA;
    };
}

// src: PC_PDB_2019 0x1424da130
// @f4-second-body 0x1424da130
DynamicNavmesh::BuildThread::NavmeshReplacementRecord* DynamicNavmesh::BuildThread::GetNavmeshReplacementRecord(const NavMeshPtr& navmesh)
{
    const int count = CurrentNavmeshReplacementsA.size;
    for (int index = 0; index < count; ++index) {
        const NavmeshReplacementRecord& record = CurrentNavmeshReplacementsA[index];
        if (record.spOriginalNavmesh.pPtr == navmesh.pPtr || record.spNewNavmesh.pPtr == navmesh.pPtr ||
            record.pInfo == navmesh->FUN_1424acdf0())
            return &CurrentNavmeshReplacementsA[index];
    }
    return nullptr;
}

// src: PC_PDB_2019 0x1424da1f0
// @f4-second-body 0x1424da1f0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord* DynamicNavmesh::BuildThread::GetNavmeshReplacementRecord(unsigned int navmeshID)
{
    const int count = CurrentNavmeshReplacementsA.size;
    for (int index = 0; index < count; ++index) {
        const NavmeshReplacementRecord& record = CurrentNavmeshReplacementsA[index];
        if (record.spOriginalNavmesh->QNavmeshID() == navmeshID ||
            (record.spNewNavmesh.pPtr && record.spNewNavmesh->QNavmeshID() == navmeshID) || record.pInfo->NavMeshID == navmeshID)
            return &CurrentNavmeshReplacementsA[index];
    }
    return nullptr;
}

// src: PC_PDB_2019 0x1424dbe00
void DynamicNavmesh::BuildThread::ConnectExternalPortals()
{
    

    BSScrapArray<ValidPortalLink> validLinks;
    for (const InjectedNavmeshRecord& injected : InjectedNavmeshesA) {
        if (injected.spNavmesh && injected.spNavmesh->Triangles.size > 0) {
            BSScrapArray<BSFastNavmeshEdgeHandle> injectedOpenEdgesA;
            GatherOpenEdges(injected.spNavmesh, injectedOpenEdgesA, 0, 0xFFFF);
            NavMeshArray* navmeshes = FUN_14073dab0(injected.spNavmesh)->GetNavMeshArray();
            if (navmeshes) {
                const unsigned navmeshCount = navmeshes->NavMeshes.size;   // Q14: the count read once before the loop
                for (unsigned index = 0; index < navmeshCount; ++index) {
                    NavMeshPtr spnavmesh = navmeshes->GetNavMeshByIndex(index);
                    if (spnavmesh != injected.spNavmesh && !spnavmesh->IsDeleted() && !spnavmesh->IsIgnored()) {
                        NavmeshReplacementRecord* record = GetNavmeshReplacementRecord(spnavmesh);
                        if (record && record->spNewNavmesh) {
                            NavMeshPtr spcurrentNavmesh = record->spNewNavmesh;
                            BSScrapArray<BSFastNavmeshEdgeHandle> currentOpenEdgesA;
                            GatherOpenEdges(spcurrentNavmesh, currentOpenEdgesA, 0, 0xFFFF);
                            for (const BSFastNavmeshEdgeHandle& injectedEdge : injectedOpenEdgesA) {
                                for (const BSFastNavmeshEdgeHandle& currentEdge : currentOpenEdgesA) {
                                    if (AreEdgesConnectable(injectedEdge, currentEdge)) {
                                        ValidPortalLink newLink(injectedEdge, currentEdge);
                                        newLink.CalculateScore();
                                        validLinks.Add(newLink);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (validLinks.size > 1) {
        for (int start = (validLinks.size >> 1) - 1; start >= 0; --start)
            FUN_1424e19a0(validLinks, start, validLinks.size, FUN_1424e0d70);
        for (int last = validLinks.size - 1; last > 0; --last) {
            char apBufferTemp[sizeof(ValidPortalLink)];
            BSTArrayInternal::SwapElements(validLinks.QBuffer(), &validLinks[last], apBufferTemp, sizeof(ValidPortalLink));
            FUN_1424e19a0(validLinks, 0, last, FUN_1424e0d70);
        }
    }

    for (unsigned index = 0; index < validLinks.size; ++index) {
        ValidPortalLink& link = validLinks[index];
        if (!(link.Score < 0.0f)) {
            link.EdgeA.pNavMesh->CreatePortal(link.EdgeA.usTriangle, link.EdgeA.iEdgeIndex, link.EdgeB.pNavMesh,
                                              link.EdgeB.usTriangle, link.EdgeB.iEdgeIndex);
            for (unsigned other = index + 1; other < validLinks.size; ++other) {
                const ValidPortalLink& otherLink = validLinks[other];
                if (otherLink.EdgeA == link.EdgeA || otherLink.EdgeA == link.EdgeB || otherLink.EdgeB == link.EdgeA ||
                    otherLink.EdgeB == link.EdgeB) {
                    validLinks.RemoveAt(other);
                    --other;
                }
            }
            validLinks.RemoveAt(index);
            --index;
        }
    }

    for (const InjectedNavmeshRecord& injected : InjectedNavmeshesA) {
        const unsigned short edgeCount = static_cast<unsigned short>(injected.spNavmesh->ExtraEdgeInfo.size);
        for (unsigned short edge = 0; edge < edgeCount; ++edge) {
            BSNavmeshEdgeExtraInfo* extraInfo = &injected.spNavmesh->ExtraEdgeInfo[edge];
            if (extraInfo) {
                NavmeshReplacementRecord* record = GetNavmeshReplacementRecord(extraInfo->Portal.OtherMeshID);
                if (record)
                    extraInfo->Portal.OtherMeshID = record->pInfo->NavMeshID;
            }
        }
    }
}
}   // namespace f4m_1424dbe00
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
