// src/f4staging/f4blk_142480000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <float.h>

// @f4 0x14248c440
namespace f4m_14248c440 {
struct BSIntrusiveRefCounted {
    long refCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    operator bool() const { return ptr != nullptr; }
    T* get() const { return ptr; }

private:
    T* ptr;
};

typedef BSTSmartPointer<BSPathingDoor> PathingDoorPtr;

class BSPathingLockData : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingLockData();
    virtual unsigned int GetTypeCRC() const;
    virtual bool CanTraverse(const PathingDoorPtr& door, float& cost) const;
    virtual bool CanTraverse(const PathingDoorPtr& door, float& cost, bool& requiresUnlock) const;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate();

protected:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern "C" void FUN_141b10d00(BSTArrayBase* array); // BSTArrayBase constructor.
extern "C" void FUN_141b10fc0(BSTArrayBase* array); // BSTArrayBase destructor.

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    const T* GetData() const { return static_cast<const T*>(this->data); }

protected:
    void DestructItems(unsigned int start, unsigned int count)
    {
        if (count) {
            T* items = static_cast<T*>(this->data) + start;
            size_t remaining = count;
            do {
                items->~T();
                ++items;
            } while (--remaining);
        }
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class BSNavmesh {
public:
    bool GetClosedDoorInfoForTriangle(unsigned short triangle, BSScrapArray<PathingDoorPtr>& doors);
};

namespace BSPathingLockDataUtils {
// src: PC_PDB_2019 0x14248c440
bool CanActorOpenClosedDoorsOnNavmeshTriangle(BSNavmesh& navmesh, unsigned short triangle,
    const BSTSmartPointer<BSPathingLockData>& lockData, float& cost)
{
    bool canOpen = static_cast<bool>(lockData);
    if (canOpen) {
        BSScrapArray<PathingDoorPtr> doors;
        if (navmesh.GetClosedDoorInfoForTriangle(triangle, doors)) {
            for (unsigned int i = 0; canOpen && i < doors.size; ++i) {
                const BSPathingLockData* actorLock = lockData.get();
                const PathingDoorPtr* doorData = doors.GetData();
                float doorCost = 0.0f;
                canOpen = actorLock->CanTraverse(doorData[i], doorCost);
                cost += doorCost;
            }
        }
    }
    return canOpen;
}
}
}   // namespace f4m_14248c440

// @f4 0x14248c870
namespace f4m_14248c870 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct BSTSmartPointerIntrusiveRefCount;

class BSPathingSolution {
public:
    long refCount;
    char pad[0xa8];
    bool bIncompletePath;
    bool IsValid() const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetTypeID() const;
    long refCount;
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : ptr(aRhs.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    T* ptr;
};

class IPathBuilderFactoryBase {
public:
    virtual ~IPathBuilderFactoryBase();
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                           BSTSmartPointer<BSPathingSolution> aspRetSolution) const;
};

extern void FUN_141b107a0(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
struct FactoryEntry {
    unsigned int key;
    IPathBuilderFactoryBase* value;
    FactoryEntry* next;
};

class BSTFactoryManager {
public:
    char pad00[0xc];
    unsigned int uiCapacity;
    char pad10[0x8];
    FactoryEntry* pSentinel;
    char pad20[0x600];
    FactoryEntry* pEntries;

    __forceinline const FactoryEntry* Find(unsigned int aKey) const
    {
        unsigned int uiHash;
        FUN_141b107a0(uiHash, aKey, 0);
        if (!pEntries)
            return 0;
        const FactoryEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        const FactoryEntry* pFound = 0;
        if (pEntry && pEntry->next) {
            do {
                if (pEntry->key == aKey) {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != pSentinel);
        }
        return pFound;
    }
    __forceinline IPathBuilderFactoryBase* Get(unsigned int aKey) const
    {
        const FactoryEntry* pEntry = Find(aKey);
        return pEntry ? pEntry->value : 0;
    }
};

extern BSTFactoryManager& FUN_14028a4f0();
extern bool FUN_14249ca00(const BSPathingSolution* self);

struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BSPathing {
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                   const BSTSmartPointer<BSPathingSolution>& aspSolution);
};

// src: PC_PDB_2019 0x14248c870
bool BSPathing::BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                          const BSTSmartPointer<BSPathingSolution>& aspSolution)
{
    MemoryContext context;
    bool bResult = false;
    if (aspRequest.ptr && aspSolution.ptr) {
        unsigned int uiTypeID = aspRequest.ptr->GetTypeID();
        IPathBuilderFactoryBase* pBuilder = FUN_14028a4f0().Get(uiTypeID);
        if (pBuilder) {
            bResult = pBuilder->BuildPath(aspRequest, aspSolution);
            if (bResult || aspSolution.ptr->bIncompletePath) {
                if (!FUN_14249ca00(aspSolution.ptr))
                    bResult = false;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14248c870

// @f4 0x14248cb90
namespace f4m_14248cb90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class Unknown14248cb90Object;
class Unknown14248cb90Extra;

// The member at 0x00 of Unknown14248cb90Query; built out of line.
struct Unknown14248cb90Head {
    uint64_t unk00;
};

// The query filled in by the global collector and then handed on.
struct Unknown14248cb90Query {
    Unknown14248cb90Head head;
    void* unk08;
    void** unk10;
    uint64_t unk18;
    __m128i unk20;
    uint64_t unk30;
    uint32_t unk38;
};

// The global collector.
class Unknown145a060e0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18(Unknown14248cb90Object* object, float radius, Unknown14248cb90Query* query);
};

extern Unknown145a060e0* DAT_145a060e0;
extern float DAT_1438a3318;

void FUN_142489a90(Unknown14248cb90Object* object);
bool FUN_142489a60(Unknown14248cb90Object* object);
bool FUN_14248b070(Unknown14248cb90Object* object, bool flag);
void FUN_141b13830(Unknown14248cb90Head* head);
bool FUN_142497c80(Unknown14248cb90Object* object, bool flag, uint32_t value, Unknown14248cb90Query* query, float radius, Unknown14248cb90Extra* extra);
void FUN_14001fe60(Unknown14248cb90Query* query);

struct ContextScope_14248cb90 {
    ContextScope_14248cb90(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_14248cb90() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class Unknown14248cb90 {
public:
    uint32_t FUN_14248cb90(Unknown14248cb90Object* object, bool flag, uint32_t value, Unknown14248cb90Extra* extra);
};

// Returns 1 when the object is handled directly, otherwise collects a query around it and returns 2 when that query
// is handled, 0 when not.
uint32_t Unknown14248cb90::FUN_14248cb90(Unknown14248cb90Object* object, bool flag, uint32_t value, Unknown14248cb90Extra* extra)
{
    ContextScope_14248cb90 context(0x47);
    FUN_142489a90(object);
    uint32_t result;
    if (FUN_142489a60(object) && FUN_14248b070(object, flag)) {
        result = 1;
    } else {
        float radius = DAT_1438a3318;
        Unknown14248cb90Query query;
        FUN_141b13830(&query.head);
        query.unk08 = 0;
        query.unk10 = &query.unk08;
        query.unk18 = 0;
        query.unk20 = _mm_setzero_si128();
        query.unk30 = 0;
        query.unk38 = 0;
        DAT_145a060e0->Unk18(object, radius, &query);
        result = FUN_142497c80(object, flag, value, &query, radius, extra) ? 2 : 0;
        FUN_14001fe60(&query);
    }
    return result;
}
}   // namespace f4m_14248cb90

// @f4 0x14248ce70
namespace f4m_14248ce70 {
// src: PC_PDB_2019 0x14248ce70

struct BSNavmesh;
struct BSNavmeshTriangle;

class NiPoint3
{
public:
    NiPoint3& operator=(NiPoint3 const& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSNavmeshEdgeHandle
{
    BSNavmeshEdgeHandle& operator=(BSNavmeshEdgeHandle const& arOther)
    {
        pMesh = arOther.pMesh;
        usTriangle = arOther.usTriangle;
        uiEdge = arOther.uiEdge;
        return *this;
    }

    void*          pMesh;       // 0x00
    unsigned short usTriangle;  // 0x08
    __declspec(align(8)) unsigned int uiEdge;  // 0x10
};

struct BSNavmeshEdgeLocation
{
    BSNavmeshEdgeHandle Handle;    // 0x00
    NiPoint3            Location;  // 0x18
};

// The functor's dispatch table, owned by the navmesh pathfinding unit.
extern void* const DAT_14302e078[];

// Decides whether an edge that reaches the query point lies inside the search radius.
class FindClosestOpenEdgeFunctor
{
public:
    FindClosestOpenEdgeFunctor(NiPoint3 const& arLocation, float afMaxRadius)
    {
        pDispatch = DAT_14302e078;
        Location = arLocation;
        fMaxRadius = afMaxRadius;
        fClosestDistanceSq = FLT_MAX;
    }

    void* const*          pDispatch;            // 0x00
    NiPoint3              Location;             // 0x08
    float                 fMaxRadius;           // 0x14
    BSNavmeshEdgeLocation ClosestEdge;          // 0x18
    float                 fClosestDistanceSq;   // 0x40
};

// Depth of the edge query this thread is running, tracked in a thread-local slot.
extern "C" __declspec(thread) int g_146a8c9c0;

// Marks the edge query as running on this thread for as long as the search lasts.
class NavmeshEdgeQueryScope
{
public:
    NavmeshEdgeQueryScope()
    {
        iSavedQueryState = g_146a8c9c0;
        g_146a8c9c0 = 0x47;
    }
    ~NavmeshEdgeQueryScope() { g_146a8c9c0 = iSavedQueryState; }

    int iSavedQueryState;
};

typedef bool (*BSEdgePredicate)(BSNavmesh* apMesh, unsigned short ausTriangle, int aiSubIndex,
                                BSNavmeshTriangle const* apTriangle, unsigned char aucTraversalFlags);

bool FUN_1424986e0(BSEdgePredicate apPredicate, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const& aspMesh,
                   NiPoint3 const& arLocation, float afMaxRadius, unsigned char aucTraversalFlags,
                   FindClosestOpenEdgeFunctor& arFunctor);

bool FUN_14249b410(BSNavmesh* apMesh, unsigned short ausTriangle, int aiSubIndex,
                   BSNavmeshTriangle const* apTriangle, unsigned char aucTraversalFlags);

class BSPathing
{
public:
    bool FindClosestOpenEdge(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const& aspMesh,
                             NiPoint3 const& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags,
                             BSNavmeshEdgeLocation& arRetEdge);
};

bool BSPathing::FindClosestOpenEdge(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const& aspMesh,
                                    NiPoint3 const& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags,
                                    BSNavmeshEdgeLocation& arRetEdge)
{
    NavmeshEdgeQueryScope guard;

    FindClosestOpenEdgeFunctor findClosestEdgeFunctor(arLocation, afMaxRadius);
    FUN_1424986e0(FUN_14249b410, aspMesh, arLocation, afMaxRadius, aucActorTraversalFlags, findClosestEdgeFunctor);

    bool bFoundEdge = findClosestEdgeFunctor.fMaxRadius * findClosestEdgeFunctor.fMaxRadius >
                      findClosestEdgeFunctor.fClosestDistanceSq;
    if (bFoundEdge)
    {
        arRetEdge.Handle = findClosestEdgeFunctor.ClosestEdge.Handle;
        arRetEdge.Location = findClosestEdgeFunctor.ClosestEdge.Location;
    }

    return bFoundEdge;
}
}   // namespace f4m_14248ce70
