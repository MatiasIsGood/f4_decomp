// src/f4staging/f4blk_140850000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x140854050
namespace f4m_140854050 {
// addr: 0x1408765c0
// src: reasoned; PC_PDB_2019 0x1408765c0 (CombatBehaviorTreeValueNodeT::GetValue)

struct ValueEntry1408765c0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408765c0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408765c0* heapEntries;
        ValueEntry1408765c0 localEntries[1];
    };

    ValueEntry1408765c0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408765c0
{
    ValueArray1408765c0* values;
    uint32_t index;
};

struct ThreadContext1408765c0
{
    char pad000[0x128];
    ValueHandle1408765c0 handle;
};

extern __declspec(thread) ThreadContext1408765c0* DAT_146a8c8f0;

inline void* GetValuePointer1408765c0(ValueArray1408765c0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408765c0
{
    uint64_t unk00;
};

struct ContextBaseB1408765c0
{
    uint64_t unk00;
};

struct CombatBehaviorContextChargingMovement : ContextBaseA1408765c0, ContextBaseB1408765c0
{
    bool Test() const;
};

typedef bool (CombatBehaviorContextChargingMovement::*MemberFunc1408765c0)() const;

struct ValueNode1408765c0
{
    MemberFunc1408765c0 func;
    char pad00[0x30];
    
};

uint32_t FUN_140854050(const ValueNode1408765c0* node)
{
    return (((CombatBehaviorContextChargingMovement*)GetValuePointer1408765c0(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*node->func)();
}
}   // namespace f4m_140854050

// @f4 0x1408540b0
namespace f4m_1408540b0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextCloseMovement {};
class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1408540b0
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextCloseMovement::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Function)();
}
}   // namespace f4m_1408540b0

// @f4 0x140854110
namespace f4m_140854110 {
// An object holding a callback pointer first and a sub-object at 0x08.
struct CallbackObject
{
    void (*callback)(void* value);  // 00
    int unk08;                      // 08
    int unk0C;
};

void* FUN_1410c97a0(void* slot);

// Hands the sub-object's value to the object's callback.
void FUN_140854110(CallbackObject* self)
{
    self->callback(FUN_1410c97a0(&self->unk08));
}
}   // namespace f4m_140854110

// @f4 0x140854260
namespace f4m_140854260 {
struct Actor; // opaque: only its address is passed on

// src: PDB 1.10.155
struct CombatBehaviorAttacker
{
    char m_reserved[8];
};

// src: PDB 1.10.155
struct CombatBehaviorFunc1
{
    float (*Function)(Actor *);         // +0x00
    CombatBehaviorAttacker Data1;       // +0x08
};

// CombatBehaviorTree::CombatBehaviorAttacker::operator Actor *
// src: PDB 1.10.155
extern Actor *FUN_1410c97a0(CombatBehaviorAttacker *pAttacker);

// CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>::operator float
// src: PDB 1.10.155
float FUN_140854260(CombatBehaviorFunc1 *pThis)
{
    Actor *pActor = FUN_1410c97a0(&pThis->Data1);
    return pThis->Function(pActor);
}
}   // namespace f4m_140854260

// @f4 0x140854410
namespace f4m_140854410 {
// src: reasoned name. A step: a follow-up to run, and a function applied to the step itself.
struct SelfStep {
    void (*next)();               // 00
    void (*apply)(SelfStep* step);  // 08
};

// src: reasoned name (one instance of a template). Applies the step to itself, then runs the follow-up.
void FUN_140854410(SelfStep* step)
{
    step->apply(step);
    step->next();
}
}   // namespace f4m_140854410

// @f4 0x140854440
namespace f4m_140854440 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry1408893d0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408893d0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408893d0* heapEntries;
        ValueEntry1408893d0 localEntries[1];
    };

    ValueEntry1408893d0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408893d0
{
    ValueArray1408893d0* values;
    uint32_t index;
};

struct ThreadContext1408893d0
{
    char pad000[0x128];
    ValueHandle1408893d0 handle;
};

extern __declspec(thread) ThreadContext1408893d0* DAT_146a8c8f0;

inline void* GetValuePointer1408893d0(ValueArray1408893d0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408893d0
{
    uint64_t unk00;
};

struct ContextBaseB1408893d0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA1408893d0, ContextBaseB1408893d0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc1408893d0)() const;

struct Expression1408893d0
{
    bool (*func)(float);
    MemberFunc1408893d0 member;
};

bool FUN_140854440(const Expression1408893d0* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer1408893d0(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*expr->member)());
}
}   // namespace f4m_140854440

// @f4 0x1408544b0
namespace f4m_1408544b0 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry1408893d0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408893d0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408893d0* heapEntries;
        ValueEntry1408893d0 localEntries[1];
    };

    ValueEntry1408893d0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408893d0
{
    ValueArray1408893d0* values;
    uint32_t index;
};

struct ThreadContext1408893d0
{
    char pad000[0x128];
    ValueHandle1408893d0 handle;
};

extern __declspec(thread) ThreadContext1408893d0* DAT_146a8c8f0;

inline void* GetValuePointer1408893d0(ValueArray1408893d0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408893d0
{
    uint64_t unk00;
};

struct ContextBaseB1408893d0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA1408893d0, ContextBaseB1408893d0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc1408893d0)() const;

struct Expression1408893d0
{
    bool (*func)(float);
    MemberFunc1408893d0 member;
};

bool FUN_1408544b0(const Expression1408893d0* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer1408893d0(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*expr->member)());
}
}   // namespace f4m_1408544b0

// @f4 0x140854520
namespace f4m_140854520 {
// src: reasoned name. A step: a follow-up to run, and a function applied to the step itself.
struct SelfStep {
    void (*next)();               // 00
    void (*apply)(SelfStep* step);  // 08
};

// src: reasoned name (one instance of a template). Applies the step to itself, then runs the follow-up.
void FUN_140854520(SelfStep* step)
{
    step->apply(step);
    step->next();
}
}   // namespace f4m_140854520

// @f4 0x140854540
namespace f4m_140854540 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class FunctionType, class A> class CombatBehaviorMemberFunc1 {
public:
    FunctionType Function;
    A Arg1;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x140854540
template<> template<>
CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, float (CombatBehaviorContextChargingMovement::*)(bool) const, bool> > >::operator bool() const {
    return Function((CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Arg1.Expression.Function)(Arg1.Expression.Arg1));
}
}   // namespace f4m_140854540

// @f4 0x1408545b0
namespace f4m_1408545b0 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry1408893d0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408893d0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408893d0* heapEntries;
        ValueEntry1408893d0 localEntries[1];
    };

    ValueEntry1408893d0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408893d0
{
    ValueArray1408893d0* values;
    uint32_t index;
};

struct ThreadContext1408893d0
{
    char pad000[0x128];
    ValueHandle1408893d0 handle;
};

extern __declspec(thread) ThreadContext1408893d0* DAT_146a8c8f0;

inline void* GetValuePointer1408893d0(ValueArray1408893d0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408893d0
{
    uint64_t unk00;
};

struct ContextBaseB1408893d0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA1408893d0, ContextBaseB1408893d0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc1408893d0)() const;

struct Expression1408893d0
{
    bool (*func)(float);
    MemberFunc1408893d0 member;
};

bool FUN_1408545b0(const Expression1408893d0* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer1408893d0(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*expr->member)());
}
}   // namespace f4m_1408545b0

// @f4 0x140854620
namespace f4m_140854620 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry1408893d0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408893d0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408893d0* heapEntries;
        ValueEntry1408893d0 localEntries[1];
    };

    ValueEntry1408893d0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408893d0
{
    ValueArray1408893d0* values;
    uint32_t index;
};

struct ThreadContext1408893d0
{
    char pad000[0x128];
    ValueHandle1408893d0 handle;
};

extern __declspec(thread) ThreadContext1408893d0* DAT_146a8c8f0;

inline void* GetValuePointer1408893d0(ValueArray1408893d0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408893d0
{
    uint64_t unk00;
};

struct ContextBaseB1408893d0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA1408893d0, ContextBaseB1408893d0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc1408893d0)() const;

struct Expression1408893d0
{
    bool (*func)(float);
    MemberFunc1408893d0 member;
};

bool FUN_140854620(const Expression1408893d0* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer1408893d0(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*expr->member)());
}
}   // namespace f4m_140854620

// @f4 0x140854690
namespace f4m_140854690 {
// src: PC_PDB_2019 0x140854690

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

extern float DAT_14371ffd0;   // the problematic-target timeout (5.0)

// The combat group's list of targets it cannot reach.  src: PC_PDB_2019 (CombatProblematicTargets)
class CombatProblematicTargets {
public:
    // One problematic target and the time it stays flagged (8 bytes).  src: PC_PDB_2019 (CombatProblematicTargets::Target)
    class Target {
    public:
        Target(BSPointerHandle<TESObjectREFR> ahTarget) : hTarget(ahTarget), fTimer(DAT_14371ffd0) {}
        BSPointerHandle<TESObjectREFR> hTarget;
        float fTimer;
    };
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends a target built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x140854690
template <>
template <>
unsigned int BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR> >(BSPointerHandle<TESObjectREFR> aP0)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(CombatProblematicTargets::Target));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPointerHandle<TESObjectREFR> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace f4m_140854690

// @f4 0x140854700
namespace f4m_140854700 {
// src: PC_PDB_2019 0x140854700

class BSNavmesh;

// A navmesh triangle reference.  src: PC_PDB_2019 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}
};

// A point on a navmesh triangle.  src: PC_PDB_2019 (BSFastNavmeshTriLocation)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;  // +0x10
};

// A navmesh triangle edge.  src: PC_PDB_2019 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdge;  // +0x10
};

// One node of a combat navmesh search.  src: PC_PDB_2019 (CombatNavmeshSearchNode)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& a) : BSFastNavmeshTriLocation(a), fDistance(a.fDistance), usUserData(a.usUserData), ucGoalIndex(a.ucGoalIndex), ucFlags(a.ucFlags) {}
};

// A pair of values.  src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a (node, edge) pair built in place; returns its index, or -1.  src: PC_PDB_2019 0x140854700
template <>
template <>
unsigned int BSTArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>, BSScrapArrayAllocator>::Add<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>(CombatNavmeshSearchNode aP0, BSFastNavmeshEdgeHandle aP1)
{
    unsigned int uiCapacity = capacity;
    unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), uiCapacity, sizeof(BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_140854700

// @f4 0x140854d60
namespace f4m_140854d60 {
void FUN_140854e00(void* apThis);

void* FUN_140854d60(void* apThis)
{
	FUN_140854e00(apThis);
	return apThis;
}
}   // namespace f4m_140854d60

// @f4 0x140854d80
namespace f4m_140854d80 {
void FUN_140854ef0(void* apThis);

void* FUN_140854d80(void* apThis)
{
	FUN_140854ef0(apThis);
	return apThis;
}
}   // namespace f4m_140854d80

// @f4 0x140854da0
namespace f4m_140854da0 {
void FUN_140854ff0(void* apThis);

void* FUN_140854da0(void* apThis)
{
	FUN_140854ff0(apThis);
	return apThis;
}
}   // namespace f4m_140854da0

// @f4 0x140854dc0
namespace f4m_140854dc0 {
void FUN_1408550f0(void* apThis);

void* FUN_140854dc0(void* apThis)
{
	FUN_1408550f0(apThis);
	return apThis;
}
}   // namespace f4m_140854dc0

// @f4 0x140854de0
namespace f4m_140854de0 {
void FUN_1408551e0(void* apThis);

void* FUN_140854de0(void* apThis)
{
	FUN_1408551e0(apThis);
	return apThis;
}
}   // namespace f4m_140854de0
