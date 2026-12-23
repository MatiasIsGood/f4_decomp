// src/f4staging/f4blk_1408b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1408be0a0
namespace f4m_1408be0a0 {
extern uint8_t DAT_145a5cfb4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(DAT_145a5cfb4), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t FUN_1408b1760(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_1408b1760(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (FUN_1408b1760(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyStandard {
public:
    uint8_t unk00[0x8];
    BSFastNavmeshTriLocation Goal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408be0a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->Goal.Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1408be0a0

// @f4 0x1408be7f0
namespace f4m_1408be7f0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_1408be7f0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1408be7f0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_1408be7f0

// @f4 0x1408be830
namespace f4m_1408be830 {
struct CombatMathUtilities_GenericShape;  // CombatMathUtilities::GenericShape

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
struct CombatMathUtilities_GenericShapeArraySmall320 : BSTSmallArrayHeapAllocator<320>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void CombatMathUtilities_GenericShapeArraySmall320::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 160  /* sizeof(CombatMathUtilities::GenericShape) */);
}
}   // namespace f4m_1408be830

// @f4 0x1408be8c0
namespace f4m_1408be8c0 {
// src: reasoned name. Three 32-bit words (a point or direction).
struct ThreeWords {
    uint32_t x;  // 00
    uint32_t y;  // 04
    uint32_t z;  // 08
};

float FUN_141b8f780(const void* direction);  // the heading of a direction

// src: reasoned name. An object with a position at +0x18 and a heading at +0x24.
struct PositionAndHeading {
    char unk00[0x18];
    ThreeWords position;  // 18
    float heading;        // 24
};

// src: reasoned name. Sets the position and the heading from the direction.
void FUN_1408be8c0(PositionAndHeading* object, const ThreeWords* position, const void* direction)
{
    object->position.x = position->x;
    object->position.y = position->y;
    object->position.z = position->z;
    object->heading = FUN_141b8f780(direction);
}
}   // namespace f4m_1408be8c0

// @f4 0x1408be970
namespace f4m_1408be970 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x158.  src: reasoned name
struct Holder {
    char unknown000[0x158];
    RefObject* object;

    void FUN_1408be970(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_1408be970(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1408be970

// @f4 0x1408be9b0
namespace f4m_1408be9b0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatCoverSearchDebugData
{
public:
    virtual ~CombatCoverSearchDebugData();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && AtomicDecrement(&pObject->m_uiRefCount) == 0)
            pObject->DeleteThis();
    }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

bool FUN_141b10ff0(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);   // BSTArrayHeapAllocator::Allocate
bool FUN_141b11070(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);   // BSTArrayHeapAllocator::Reallocate

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> > DebugDataEntry;

// src: PC_PDB_2019 0x1408be9b0
template <>
bool BSTArray<DebugDataEntry, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DebugDataEntry* it = (DebugDataEntry*)data;
            uint32_t n = size;
            if (n) {
                size_t i = n;
                do {
                    it->~DebugDataEntry();
                    ++it;
                } while (--i);
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, aiNewSize, sizeof(DebugDataEntry));
            else
                ok = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(DebugDataEntry));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_1408be9b0

// @f4 0x1408beae0
namespace f4m_1408beae0 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSFastNavmeshEdgeHandleArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1408beae0

// @f4 0x1408beb70
namespace f4m_1408beb70 {
extern "C" {
bool __fastcall FUN_141b10ff0(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall FUN_141b11070(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_1408beb70 {
    uint8_t pad[0x20];
    uint64_t a;
    Elem_1408beb70() : a(0) {}
};

struct Arr_1408beb70 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_1408beb70* p = reinterpret_cast<Elem_1408beb70*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_1408beb70();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1408beb70
bool Arr_1408beb70::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_1408beb70*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = FUN_141b10ff0(this, auiNewSize, sizeof(Elem_1408beb70));
            } else {
                bResult = FUN_141b11070(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_1408beb70));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1408beb70

// @f4 0x1408bec60
namespace f4m_1408bec60 {
extern "C" {
bool __fastcall FUN_141b119a0(void* alloc, uint32_t newCap, uint32_t elemSize, uint32_t localBytes);
bool __fastcall FUN_141b11a60(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize, uint32_t localBytes);
void __fastcall FUN_1408b73a0(void* arr, uint32_t start, uint32_t count);
}

struct Arr_1408bec60 {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        uint8_t localBuf[0x140];
        void* heapData;
    };
    uint32_t uiSize;

    void* GetData() { return local ? static_cast<void*>(localBuf) : heapData; }


    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1408bec60
bool Arr_1408bec60::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (GetData()) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = FUN_141b119a0(this, auiNewSize, 0xa0, 0x140);
            } else {
                bResult = FUN_141b11a60(this, auiNewSize, uiSize, 0, 0, 0xa0, 0x140);
            }
            if (bResult) {
                FUN_1408b73a0(this, uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            FUN_1408b73a0(this, uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1408bec60

// @f4 0x1408bee00
namespace f4m_1408bee00 {
uint64_t FUN_1411ecd60();
float FUN_1409b9eb0(uint64_t);

float FUN_1408bee00(uint64_t arg1)
{
    FUN_1411ecd60();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x170);
    const float callResult2 = FUN_1409b9eb0(value3);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = 0;
    *reinterpret_cast<float*>(arg1 + 0x18) = callResult2;
    return callResult2;
}
}   // namespace f4m_1408bee00

// @f4 0x1408bee50
namespace f4m_1408bee50 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1408bee50(char* rcx)
{
    return FUN_1411dd480(rcx + 248, rcx);
}
}   // namespace f4m_1408bee50

// @f4 0x1408bee60
namespace f4m_1408bee60 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1408bee60(char* rcx)
{
    return FUN_1411dd480(rcx + 192, rcx);
}
}   // namespace f4m_1408bee60

// @f4 0x1408bee70
namespace f4m_1408bee70 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1408bee70(char* rcx)
{
    return FUN_1411dd480(rcx + 160, rcx);
}
}   // namespace f4m_1408bee70

// @f4 0x1408bee80
namespace f4m_1408bee80 {
// FUN_1408bee80: passes itself to FUN_1411dd480 of its part at +0x68.
// src: reasoned (name unknown)
struct Object_1408bee80;

struct Part_1408bee80 {
    uint64_t unk00;  // 00

    void FUN_1411dd480(Object_1408bee80* a_owner);
};

struct Object_1408bee80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    Part_1408bee80 part;  // 68

    void FUN_1408bee80();
};

void Object_1408bee80::FUN_1408bee80()
{
    part.FUN_1411dd480(this);
}
}   // namespace f4m_1408bee80

// @f4 0x1408bee90
namespace f4m_1408bee90 {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Membere8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	Membere0_Object ke0;
	Membere8_Object ke8;
};

void FUN_1408adb10(unsigned __int64, unsigned __int64, void*, void*);

void FUN_1408bee90(Object* apThis)
{
	FUN_1408adb10(apThis->ud0, apThis->ud8, &apThis->ke0, &apThis->ke8);
}
}   // namespace f4m_1408bee90

// @f4 0x1408beec0
namespace f4m_1408beec0 {
struct Object;

struct Membera8_Object
{
	char data[0x8];
};

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x98];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	Membera8_Object ka8;
	Memberb0_Object kb0;
};

void FUN_1408adb10(unsigned __int64, unsigned __int64, void*, void*);

void FUN_1408beec0(Object* apThis)
{
	FUN_1408adb10(apThis->u98, apThis->ua0, &apThis->ka8, &apThis->kb0);
}
}   // namespace f4m_1408beec0

// @f4 0x1408beef0
namespace f4m_1408beef0 {
// src: reasoned name. The fields this function touches.
struct Record_1408beef0 {
    char unk0[0x78];
    void* first;  // 78
    void* second;  // 80
    void* third;  // 88
    void* fourth;  // 90
};

void FUN_1408adb10(void* first, void* second, void* third, void* fourth);  // the call

// src: reasoned name. Calls 0x1408adb10 with the two pointers and the addresses of the next two fields.
void FUN_1408beef0(Record_1408beef0* record)
{
    FUN_1408adb10(record->first, record->second, &record->third, &record->fourth);
}
}   // namespace f4m_1408beef0

// @f4 0x1408bef10
namespace f4m_1408bef10 {
class RequestTarget;
class RequestKey;

void* FUN_1408adb10(RequestTarget* target, RequestKey* key, void* result, void* extra);  // runs the request

// src: reasoned name. A stored request: target at +0x40, key at +0x48, result storage at +0x50, extra at +0x58.
class StoredRequest {
public:
    void* FUN_1408bef10();

    char unk00[0x40];
    RequestTarget* target;  // 40
    RequestKey* key;        // 48
    char result[8];         // 50
    char extra[8];          // 58
};

// Runs the stored request.
void* StoredRequest::FUN_1408bef10()
{
    return FUN_1408adb10(target, key, result, extra);
}
}   // namespace f4m_1408bef10

// @f4 0x1408bef30
namespace f4m_1408bef30 {
void FUN_14108b190();

void FUN_1408bef30(void)
{
    FUN_14108b190();
    return;
}
}   // namespace f4m_1408bef30
