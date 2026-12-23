// src/f4staging/f4blk_1411d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1411d6030
namespace f4m_1411d6030 {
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

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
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

extern int32_t FUN_1411c7b40(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_1411c7b40(Shapes, fn) == 1;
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
            if (FUN_1411c7b40(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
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

// src: PC_PDB_2019 0x1411d6030
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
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
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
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

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace f4m_1411d6030

// @f4 0x1411d65c0
namespace f4m_1411d65c0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411d65c0(char* rcx)
{
    return FUN_1411dd480(rcx + 264, rcx);
}
}   // namespace f4m_1411d65c0

// @f4 0x1411d65d0
namespace f4m_1411d65d0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411d65d0(char* rcx)
{
    return FUN_1411dd480(rcx + 208, rcx);
}
}   // namespace f4m_1411d65d0

// @f4 0x1411d65e0
namespace f4m_1411d65e0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411d65e0(char* rcx)
{
    return FUN_1411dd480(rcx + 176, rcx);
}
}   // namespace f4m_1411d65e0

// @f4 0x1411d65f0
namespace f4m_1411d65f0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1411d65f0(char* rcx)
{
    return FUN_1411dd480(rcx + 120, rcx);
}
}   // namespace f4m_1411d65f0

// @f4 0x1411d6600
namespace f4m_1411d6600 {
// Does nothing (an empty override or callback).
void FUN_1411d6600()
{
}
}   // namespace f4m_1411d6600

// @f4 0x1411d6610
namespace f4m_1411d6610 {
// Does nothing (an empty override or callback).
void FUN_1411d6610()
{
}
}   // namespace f4m_1411d6610

// @f4 0x1411d6620
namespace f4m_1411d6620 {
// Does nothing (an empty override or callback).
void FUN_1411d6620()
{
}
}   // namespace f4m_1411d6620

// @f4 0x1411d6630
namespace f4m_1411d6630 {
// Does nothing (an empty override or callback).
void FUN_1411d6630()
{
}
}   // namespace f4m_1411d6630

// @f4 0x1411d6640
namespace f4m_1411d6640 {
// Does nothing (an empty override or callback).
void FUN_1411d6640()
{
}
}   // namespace f4m_1411d6640

// @f4 0x1411d6650
namespace f4m_1411d6650 {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct RefObj_1411d6650 {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};
struct SmartPtr_1411d6650 {
    RefObj_1411d6650* ptr;
    SmartPtr_1411d6650& operator=(const SmartPtr_1411d6650& rhs) {
        RefObj_1411d6650* oldObj = ptr;
        RefObj_1411d6650* newObj = rhs.ptr;
        if (oldObj != newObj) {
            if (newObj) {
                _InterlockedIncrement(&newObj->refCount);
            }
            ptr = newObj;
            if (oldObj) { long cnt = _InterlockedDecrement(&oldObj->refCount); if (cnt == 0) {
                oldObj->DeleteThis();
            } }
        }
        return *this;
    }
};
struct GoalPol_1411d6650 {
    uint64_t f00;
    SmartPtr_1411d6650 pObj;
    uint32_t f10;
};
struct SearchPol_1411d6650 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};
extern "C" bool FUN_1411eda30(void* self, CombatNavmeshSearch* search);
extern "C" GoalPol_1411d6650* FUN_1411c8510(CombatNavmeshSearch* search);
extern "C" SearchPol_1411d6650* FUN_141016240(CombatNavmeshSearch* search);

struct SetupReq_1411d6650 {
    uint8_t unk00[0x168];
    GoalPol_1411d6650 goal;
    SearchPol_1411d6650 searchPol;

    bool SetupSearch_1411d6650(CombatNavmeshSearch* search);
};

bool SetupReq_1411d6650::SetupSearch_1411d6650(CombatNavmeshSearch* search) {
    bool ok = FUN_1411eda30(this, search);
    if (ok) {
        GoalPol_1411d6650* dstGoal = FUN_1411c8510(search);
        if (dstGoal) {
            *dstGoal = goal;
        }
        SearchPol_1411d6650* dstSearch = FUN_141016240(search);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace f4m_1411d6650

// @f4 0x1411d6800
namespace f4m_1411d6800 {
// src: reasoned name

void* FUN_1411d6720(void*, void*);

void* FUN_1411d6800(char* rcx)
{
    return FUN_1411d6720(rcx + 208, rcx);
}
}   // namespace f4m_1411d6800

// @f4 0x1411d6810
namespace f4m_1411d6810 {
// src: reasoned name

void* FUN_1411d6720(void*, void*);

void* FUN_1411d6810(char* rcx)
{
    return FUN_1411d6720(rcx + 152, rcx);
}
}   // namespace f4m_1411d6810

// @f4 0x1411d6820
namespace f4m_1411d6820 {
// src: reasoned name

void* FUN_1411d6720(void*, void*);

void* FUN_1411d6820(char* rcx)
{
    return FUN_1411d6720(rcx + 120, rcx);
}
}   // namespace f4m_1411d6820

// @f4 0x1411d6830
namespace f4m_1411d6830 {
// src: reasoned name

void* FUN_1411d6720(void*, void*);

void* FUN_1411d6830(char* rcx)
{
    return FUN_1411d6720(rcx + 64, rcx);
}
}   // namespace f4m_1411d6830

// @f4 0x1411d6840
namespace f4m_1411d6840 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void FUN_14100ad90(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool FUN_1411d6840(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        FUN_14100ad90(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1411d6840

// @f4 0x1411d68a0
namespace f4m_1411d68a0 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void FUN_14100ad90(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool FUN_1411d68a0(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        FUN_14100ad90(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1411d68a0

// @f4 0x1411d6900
namespace f4m_1411d6900 {
class CombatCoverLocation;
class CombatConnectedCoverLocation {
    const CombatCoverLocation* location;
    float distance;
    bool forward;
};

static_assert(sizeof(CombatConnectedCoverLocation) == 0x10, "connected cover location stride");

namespace BSTArrayInternal {
    void SwapElements(void* first, void* second, void* scratch, uint32_t size);
}

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

protected:
    void* GetData()
    {
        return usesLocalStorage ? local : heap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetData())[index]; }

public:
    void Swap(uint32_t first, uint32_t second);
};

// src: PC_PDB_2019 0x1411d6900
template <>
void BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256> >::Swap(uint32_t first, uint32_t second)
{
    unsigned char scratch[sizeof(CombatConnectedCoverLocation)];
    BSTArrayInternal::SwapElements(&(*this)[first], &(*this)[second], scratch, sizeof(scratch));
}
}   // namespace f4m_1411d6900

// @f4 0x1411d6950
namespace f4m_1411d6950 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_1411d6950(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_1411d6950

// @f4 0x1411d6970
namespace f4m_1411d6970 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void FUN_1410c7fd0(ThreadState* state, bool flag);  // the first step
void FUN_1410c7be0(ThreadState* state);  // the second step
void FUN_1411d0270(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void FUN_1411d6970(void* object)
{
    ThreadState* state = DAT_146a8c8f0;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        FUN_1410c7be0(state);
    } else {
        FUN_1410c7fd0(state, false);
        FUN_1411d0270(object);
    }
}
}   // namespace f4m_1411d6970

// @f4 0x1411d69c0
namespace f4m_1411d69c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1411d69c0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update_1411d69c0

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* g_146a8c8f0;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update_1411d69c0(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update_1411d69c0(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(g_146a8c8f0);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace f4m_1411d69c0

// @f4 0x1411d6a50
namespace f4m_1411d6a50 {
struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// Makes the current node's parent the running thread's current node.
void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent.
void FUN_1411d6a50(void* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411d6a50

// @f4 0x1411d6a80
namespace f4m_1411d6a80 {
// FUN_1411d6a80: looks at the record at a byte buffer's current offset: when the thread's current context is in state
// 1 it runs FUN_1410c7fd0 on the context and hands the record to FUN_1411d0270, otherwise it runs FUN_1410c7be0 on
// the context. The context is a thread-local placeholder global; the buffer, the context and the caller are private
// stand-ins in own words.

struct ThreadContext
{
    uint8_t unknown000[0x148];
    int32_t state;
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;

struct RecordBuffer
{
    uint8_t* data;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void FUN_1410c7fd0(ThreadContext* context, bool flag);
void FUN_1410c7be0(ThreadContext* context);
void FUN_1411d0270(void* record);

struct RecordVisitor
{
    void FUN_1411d6a80(RecordBuffer* buffer);
};

void RecordVisitor::FUN_1411d6a80(RecordBuffer* buffer)
{
    void* record = buffer->data + buffer->offset;
    ThreadContext* context = DAT_146a8c8f0;
    if (context->state != 1)
    {
        FUN_1410c7be0(context);
    }
    else
    {
        FUN_1410c7fd0(context, false);
        FUN_1411d0270(record);
    }
}
}   // namespace f4m_1411d6a80

// @f4 0x1411d6ae0
namespace f4m_1411d6ae0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6ae0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411c0d30(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6ae0 {
    void FUN_1411d6ae0(BehaviorThread1411d6ae0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6ae0::FUN_1411d6ae0(BehaviorThread1411d6ae0* thread)
{
    FUN_1411c0d30(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6ae0

// @f4 0x1411d6af0
namespace f4m_1411d6af0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6af0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411c1780(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6af0 {
    void FUN_1411d6af0(BehaviorThread1411d6af0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6af0::FUN_1411d6af0(BehaviorThread1411d6af0* thread)
{
    FUN_1411c1780(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6af0

// @f4 0x1411d6b00
namespace f4m_1411d6b00 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b00 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411c2860(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b00 {
    void FUN_1411d6b00(BehaviorThread1411d6b00* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b00::FUN_1411d6b00(BehaviorThread1411d6b00* thread)
{
    FUN_1411c2860(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b00

// @f4 0x1411d6b10
namespace f4m_1411d6b10 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b10 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411c0540(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b10 {
    void FUN_1411d6b10(BehaviorThread1411d6b10* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b10::FUN_1411d6b10(BehaviorThread1411d6b10* thread)
{
    FUN_1411c0540(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b10

// @f4 0x1411d6b20
namespace f4m_1411d6b20 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b20 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411c24d0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b20 {
    void FUN_1411d6b20(BehaviorThread1411d6b20* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b20::FUN_1411d6b20(BehaviorThread1411d6b20* thread)
{
    FUN_1411c24d0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b20

// @f4 0x1411d6b30
namespace f4m_1411d6b30 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b30 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411bcf40(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b30 {
    void FUN_1411d6b30(BehaviorThread1411d6b30* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b30::FUN_1411d6b30(BehaviorThread1411d6b30* thread)
{
    FUN_1411bcf40(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b30

// @f4 0x1411d6b40
namespace f4m_1411d6b40 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b40 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411be890(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b40 {
    void FUN_1411d6b40(BehaviorThread1411d6b40* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b40::FUN_1411d6b40(BehaviorThread1411d6b40* thread)
{
    FUN_1411be890(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b40

// @f4 0x1411d6b50
namespace f4m_1411d6b50 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b50 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411bf540(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b50 {
    void FUN_1411d6b50(BehaviorThread1411d6b50* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b50::FUN_1411d6b50(BehaviorThread1411d6b50* thread)
{
    FUN_1411bf540(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b50

// @f4 0x1411d6b60
namespace f4m_1411d6b60 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b60 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411bee00(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b60 {
    void FUN_1411d6b60(BehaviorThread1411d6b60* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b60::FUN_1411d6b60(BehaviorThread1411d6b60* thread)
{
    FUN_1411bee00(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b60

// @f4 0x1411d6b70
namespace f4m_1411d6b70 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b70 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411bcf40(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b70 {
    void FUN_1411d6b70(BehaviorThread1411d6b70* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b70::FUN_1411d6b70(BehaviorThread1411d6b70* thread)
{
    FUN_1411bcf40(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b70

// @f4 0x1411d6b80
namespace f4m_1411d6b80 {
uint64_t FUN_1410c7fd0(uint64_t, uint32_t);
uint64_t FUN_1410c7be0(uint64_t);

extern __declspec(thread) uint64_t DAT_146a8c8f0;

uint64_t FUN_1411d6b80()
{
    const uint64_t value321 = DAT_146a8c8f0;
    FUN_1410c7fd0(value321, 0);
    return FUN_1410c7be0(value321);
}
}   // namespace f4m_1411d6b80

// @f4 0x1411d6bc0
namespace f4m_1411d6bc0 {
void FUN_1410c40e0(void *adjusted);

void FUN_1411d6bc0(void *, void *object) {
  char *bytes = static_cast<char *>(object);
  uint32_t offset = *reinterpret_cast<const uint32_t *>(bytes + 0x120);
  char *base = static_cast<char *>(*reinterpret_cast<void **>(object));
  FUN_1410c40e0(base + offset);
}
}   // namespace f4m_1411d6bc0

// @f4 0x1411d6bd0
namespace f4m_1411d6bd0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6bd0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411c1d00(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6bd0 {
    void FUN_1411d6bd0(BehaviorThread1411d6bd0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6bd0::FUN_1411d6bd0(BehaviorThread1411d6bd0* thread)
{
    FUN_1411c1d00(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6bd0

// @f4 0x1411d6be0
namespace f4m_1411d6be0 {
uint64_t FUN_1410c7fd0(uint64_t, uint32_t);
uint64_t FUN_1410c7be0(uint64_t);

extern __declspec(thread) uint64_t DAT_146a8c8f0;

uint64_t FUN_1411d6be0()
{
    const uint64_t value321 = DAT_146a8c8f0;
    FUN_1410c7fd0(value321, 0);
    return FUN_1410c7be0(value321);
}
}   // namespace f4m_1411d6be0

// @f4 0x1411d6e20
namespace f4m_1411d6e20 {
extern __declspec(thread) void* DAT_146a8c8f0; // the thread's current combat behaviour node

void FUN_1411b9eb0(void* context);

// src: RTTI (CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>)
struct CreateCoverContextNode_1411d6e20
{
    void FUN_1411d6e20(void* node, void* context);
};

// Virtual slot 10: runs the context update with the node as the thread's current node.
void CreateCoverContextNode_1411d6e20::FUN_1411d6e20(void* node, void* context)
{
    void* previous = DAT_146a8c8f0;
    DAT_146a8c8f0 = node;
    FUN_1411b9eb0(context);
    DAT_146a8c8f0 = previous;
}
}   // namespace f4m_1411d6e20

// @f4 0x1411d6e70
namespace f4m_1411d6e70 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_1411d6e70(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_1411d6e70

// @f4 0x1411d6ea0
namespace f4m_1411d6ea0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_1411d6ea0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_1411d6ea0

// @f4 0x1411d6ed0
namespace f4m_1411d6ed0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_1411d6ed0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_1411d6ed0

// @f4 0x1411d6f00
namespace f4m_1411d6f00 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_1411d6f00(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_1411d6f00

// @f4 0x1411d6f30
namespace f4m_1411d6f30 {
bool FUN_1410bf200(void* apThis);
bool FUN_1410c4080(void* apThis);

bool FUN_1411d6f30(void* apThis)
{
	bool bA = FUN_1410bf200(apThis);
	if (!FUN_1410c4080(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_1411d6f30

// @f4 0x1411d6f70
namespace f4m_1411d6f70 {
bool FUN_1410bf200(void* apThis);
bool FUN_1410c3b60(void* apThis);

bool FUN_1411d6f70(void* apThis)
{
	bool bA = FUN_1410bf200(apThis);
	if (!FUN_1410c3b60(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_1411d6f70

// @f4 0x1411d6fb0
namespace f4m_1411d6fb0 {
// FUN_1411d6fb0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411d6fb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411d6fb0 {
    uint64_t unk00;  // 00

    bool FUN_1411d6fb0(const Other_1411d6fb0* a_other);
};

bool Object_1411d6fb0::FUN_1411d6fb0(const Other_1411d6fb0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411d6fb0

// @f4 0x1411d6fc0
namespace f4m_1411d6fc0 {
// FUN_1411d6fc0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411d6fc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411d6fc0 {
    uint64_t unk00;  // 00

    bool FUN_1411d6fc0(const Other_1411d6fc0* a_other);
};

bool Object_1411d6fc0::FUN_1411d6fc0(const Other_1411d6fc0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411d6fc0

// @f4 0x1411d6fd0
namespace f4m_1411d6fd0 {
// FUN_1411d6fd0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411d6fd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411d6fd0 {
    uint64_t unk00;  // 00

    bool FUN_1411d6fd0(const Other_1411d6fd0* a_other);
};

bool Object_1411d6fd0::FUN_1411d6fd0(const Other_1411d6fd0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411d6fd0

// @f4 0x1411d6fe0
namespace f4m_1411d6fe0 {
// FUN_1411d6fe0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411d6fe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411d6fe0 {
    uint64_t unk00;  // 00

    bool FUN_1411d6fe0(const Other_1411d6fe0* a_other);
};

bool Object_1411d6fe0::FUN_1411d6fe0(const Other_1411d6fe0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411d6fe0

// @f4 0x1411d6ff0
namespace f4m_1411d6ff0 {
// src: PDB 1.10.155
extern "C" bool FUN_1410bf200(const void* apNode);
// src: PDB 1.10.155
extern "C" bool FUN_1410c4080(const void* apNode);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Validate  // src: PDB 1.10.155
bool FUN_1411d6ff0(const void* unusedThis, const void* apNode)
{
    bool nodeValid = FUN_1410bf200(apNode);
    bool childValid = FUN_1410c4080(apNode);
    bool result = nodeValid;
    if (!childValid)
        return false;
    return result;
}
}   // namespace f4m_1411d6ff0
