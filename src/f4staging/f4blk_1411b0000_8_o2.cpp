// src/f4staging/f4blk_1411b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1411b8230
namespace f4m_1411b8230 {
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

class CombatPathingGoalPolicySearchWander {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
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

// src: PC_PDB_2019 0x1411b8230
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411b8230

// @f4 0x1411b83a0
namespace f4m_1411b83a0 {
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

class CombatPathingGoalPolicySearchWander {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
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

// src: PC_PDB_2019 0x1411b83a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >::Search()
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411b83a0

// @f4 0x1411b8c20
namespace f4m_1411b8c20 {
struct FUN_1411b8c20_Ref {
    void* vtable;
    long refCount;
};

struct FUN_1411b8c20_Obj {
    uint64_t unk00;
    FUN_1411b8c20_Ref* ref;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    float unk38;
};

extern "C" void FUN_1411b8c20(FUN_1411b8c20_Obj* self, FUN_1411b8c20_Ref* ref, float value)
{
    FUN_1411b8c20_Ref* old = self->ref;
    if (old != ref) {
        if (ref != nullptr) {
            _InterlockedIncrement(&ref->refCount);
        }
        self->ref = ref;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(FUN_1411b8c20_Ref*)>(vtbl[1])(old);
            }
        }
    }
    self->unk38 = value;
}
}   // namespace f4m_1411b8c20

// @f4 0x1411b8d40
namespace f4m_1411b8d40 {
struct CombatSearchOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct CombatSearchOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    CombatSearchOffsetEntry* entries;
};

struct CombatSearchContext
{
    char unk000[0x128];
    CombatSearchOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) CombatSearchContext* DAT_146a8c8f0;
extern float DAT_145ac7a08;

struct CombatBehaviorContextSearch
{
    char unk000[1];
};

class CombatBehaviorSearchAction : public CombatBehaviorContextSearch
{
public:
    void SetSearchPriority(unsigned int auiPriority);
};

// src: PC_PDB_2019 0x1411b8d40
void CombatBehaviorSearchAction::SetSearchPriority(unsigned int auiPriority)
{
    CombatSearchContext* context = DAT_146a8c8f0;
    CombatSearchOffsetTable* table = context->table;
    uint64_t index = context->index;
    CombatSearchOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (CombatSearchOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    char* entry = table->base + entries[(uint32_t)index].offset;
    *(uint32_t*)(entry + 0x2c) = auiPriority;
    float value = DAT_145ac7a08;
    *(uint32_t*)(entry + 0x28) = *(uint32_t*)&value;
}
}   // namespace f4m_1411b8d40

// @f4 0x1411b8db0
namespace f4m_1411b8db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
};

void FUN_1411b8db0(UnkObject* self, uint16_t value) {
    self->unk24 = value;
}
}   // namespace f4m_1411b8db0

// @f4 0x1411b8dc0
namespace f4m_1411b8dc0 {
uint64_t FUN_14100b1d0(uint64_t, uint64_t);
uint64_t FUN_1411ec750(uint64_t, uint64_t);

void FUN_1411b8dc0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x170);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_14100b1d0(value3, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x170);
    FUN_1411ec750(arg1 + 0x10, value7);
    return;
}
}   // namespace f4m_1411b8dc0

// @f4 0x1411b8e10
namespace f4m_1411b8e10 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_1411b8e10(char* rcx)
{
    return FUN_1411dd4b0(rcx + 304, rcx);
}
}   // namespace f4m_1411b8e10

// @f4 0x1411b8e20
namespace f4m_1411b8e20 {
// FUN_1411b8e20: passes itself to FUN_1411dd480 of its part at +0x140.
// src: reasoned (name unknown)
struct Object_1411b8e20;

struct Part_1411b8e20 {
    uint64_t unk00;  // 00

    void FUN_1411dd480(Object_1411b8e20* a_owner);
};

struct Object_1411b8e20 {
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
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    Part_1411b8e20 part;  // 140

    void FUN_1411b8e20();
};

void Object_1411b8e20::FUN_1411b8e20()
{
    part.FUN_1411dd480(this);
}
}   // namespace f4m_1411b8e20

// @f4 0x1411b8e30
namespace f4m_1411b8e30 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411b8e30(char* rcx)
{
    return FUN_1411dd480(rcx + 288, rcx);
}
}   // namespace f4m_1411b8e30

// @f4 0x1411b8e40
namespace f4m_1411b8e40 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_1411b8e40(char* rcx)
{
    return FUN_1411dd4b0(rcx + 248, rcx);
}
}   // namespace f4m_1411b8e40

// @f4 0x1411b8e50
namespace f4m_1411b8e50 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411b8e50(char* rcx)
{
    return FUN_1411dd480(rcx + 264, rcx);
}
}   // namespace f4m_1411b8e50

// @f4 0x1411b8e60
namespace f4m_1411b8e60 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411b8e60(char* rcx)
{
    return FUN_1411dd480(rcx + 232, rcx);
}
}   // namespace f4m_1411b8e60

// @f4 0x1411b8e70
namespace f4m_1411b8e70 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_1411b8e70(char* rcx)
{
    return FUN_1411dd4b0(rcx + 216, rcx);
}
}   // namespace f4m_1411b8e70

// @f4 0x1411b8e80
namespace f4m_1411b8e80 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411b8e80(char* rcx)
{
    return FUN_1411dd480(rcx + 232, rcx);
}
}   // namespace f4m_1411b8e80

// @f4 0x1411b8e90
namespace f4m_1411b8e90 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411b8e90(char* rcx)
{
    return FUN_1411dd480(rcx + 200, rcx);
}
}   // namespace f4m_1411b8e90

// @f4 0x1411b8ea0
namespace f4m_1411b8ea0 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_1411b8ea0(char* rcx)
{
    return FUN_1411dd4b0(rcx + 160, rcx);
}
}   // namespace f4m_1411b8ea0

// @f4 0x1411b8eb0
namespace f4m_1411b8eb0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411b8eb0(char* rcx)
{
    return FUN_1411dd480(rcx + 176, rcx);
}
}   // namespace f4m_1411b8eb0

// @f4 0x1411b8ec0
namespace f4m_1411b8ec0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411b8ec0(char* rcx)
{
    return FUN_1411dd480(rcx + 144, rcx);
}
}   // namespace f4m_1411b8ec0

// @f4 0x1411b8ed0
namespace f4m_1411b8ed0 {
// Does nothing (an empty override or callback).
void FUN_1411b8ed0()
{
}
}   // namespace f4m_1411b8ed0

// @f4 0x1411b8ee0
namespace f4m_1411b8ee0 {
// Does nothing (an empty override or callback).
void FUN_1411b8ee0()
{
}
}   // namespace f4m_1411b8ee0

// @f4 0x1411b8ef0
namespace f4m_1411b8ef0 {
// Does nothing (an empty override or callback).
void FUN_1411b8ef0()
{
}
}   // namespace f4m_1411b8ef0

// @f4 0x1411b8f00
namespace f4m_1411b8f00 {
// Does nothing (an empty override or callback).
void FUN_1411b8f00()
{
}
}   // namespace f4m_1411b8f00

// @f4 0x1411b8f10
namespace f4m_1411b8f10 {
// Does nothing (an empty override or callback).
void FUN_1411b8f10()
{
}
}   // namespace f4m_1411b8f10

// @f4 0x1411b8f20
namespace f4m_1411b8f20 {
// Does nothing (an empty override or callback).
void FUN_1411b8f20()
{
}
}   // namespace f4m_1411b8f20

// @f4 0x1411b8f30
namespace f4m_1411b8f30 {
// Does nothing (an empty override or callback).
void FUN_1411b8f30()
{
}
}   // namespace f4m_1411b8f30

// @f4 0x1411b8f40
namespace f4m_1411b8f40 {
// Does nothing (an empty override or callback).
void FUN_1411b8f40()
{
}
}   // namespace f4m_1411b8f40

// @f4 0x1411b8f50
namespace f4m_1411b8f50 {
// Does nothing (an empty override or callback).
void FUN_1411b8f50()
{
}
}   // namespace f4m_1411b8f50

// @f4 0x1411b8f60
namespace f4m_1411b8f60 {
// Does nothing (an empty override or callback).
void FUN_1411b8f60()
{
}
}   // namespace f4m_1411b8f60

// @f4 0x1411b8f70
namespace f4m_1411b8f70 {
// Does nothing (an empty override or callback).
void FUN_1411b8f70()
{
}
}   // namespace f4m_1411b8f70

// @f4 0x1411b8f80
namespace f4m_1411b8f80 {
// Does nothing (an empty override or callback).
void FUN_1411b8f80()
{
}
}   // namespace f4m_1411b8f80

// @f4 0x1411b8f90
namespace f4m_1411b8f90 {
// Does nothing (an empty override or callback).
void FUN_1411b8f90()
{
}
}   // namespace f4m_1411b8f90

// @f4 0x1411b8fa0
namespace f4m_1411b8fa0 {
// Does nothing (an empty override or callback).
void FUN_1411b8fa0()
{
}
}   // namespace f4m_1411b8fa0

// @f4 0x1411b8fb0
namespace f4m_1411b8fb0 {
// Does nothing (an empty override or callback).
void FUN_1411b8fb0()
{
}
}   // namespace f4m_1411b8fb0

// @f4 0x1411b8fc0
namespace f4m_1411b8fc0 {
// Callees (names from the pack's call graph; real names from the 1.10.155 PDB).
bool FUN_1411eda30(void* self, void* apSearch);      // CombatPathingRequest::SetupSearch
void* FUN_14119f5c0(void* apSearch);                 // CombatNavmeshSearch::GetGoalPolicy<InvestigateLocation>
void FUN_1411a5370(void* goal, void* goalData);      // CombatPathingGoalPolicyInvestigateLocation::operator=
void* FUN_141016240(void* apSearch);                 // CombatNavmeshSearch::GetSearchPolicy<Standard>

// CombatPathingGoalPolicyInvestigateLocation  // src: PDB 1.10.155
struct GoalPolicyInvestigateLocation
{
    char data[0x40];
};

// CombatPathingSearchPolicyStandard  // src: PDB 1.10.155
struct SearchPolicyStandard
{
    void* pSearch;     // from CombatPathingSearchPolicy
    void* pRequest;
    int64_t flags;     // bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat
};

// CombatPathingRequestGeneric<InvestigateLocation,Standard>  // src: PDB 1.10.155
struct Request
{
    char base[0x168];
    GoalPolicyInvestigateLocation GoalData;
    SearchPolicyStandard SearchData;
};

// CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::SetupSearch  // src: PDB 1.10.155
bool FUN_1411b8fc0(Request* self, void* apSearch)
{
    bool result = FUN_1411eda30(self, apSearch);
    if (result)
    {
        GoalPolicyInvestigateLocation* goal = (GoalPolicyInvestigateLocation*)FUN_14119f5c0(apSearch);
        if (goal)
            FUN_1411a5370(goal, &self->GoalData);

        SearchPolicyStandard* search = (SearchPolicyStandard*)FUN_141016240(apSearch);
        if (search)
        {
            search->pSearch = self->SearchData.pSearch;
            search->pRequest = self->SearchData.pRequest;
            search->flags = self->SearchData.flags;
        }
    }
    return result;
}
}   // namespace f4m_1411b8fc0
