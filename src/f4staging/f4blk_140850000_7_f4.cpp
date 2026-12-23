// src/f4staging/f4blk_140850000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1408570e0
namespace f4m_1408570e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void FUN_1411e5170(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { FUN_1411e5170(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
class CombatPathingGoalPolicyCharge {};
// src: RTTI
class CombatPathingSearchPolicyCharge {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>* FUN_1408570e0(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_1408570e0

// @f4 0x1408571e0
namespace f4m_1408571e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void FUN_1411e6330(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { FUN_1411e6330(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
class CombatPathingGoalPolicyWithdraw {};
// src: RTTI
class CombatPathingSearchPolicyWithdraw {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>* FUN_1408571e0(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_1408571e0

// @f4 0x140857880
namespace f4m_140857880 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_140857880(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// src: RTTI; its default constructor is FUN_1410cb900.
class CombatBehaviorTreeNode_FUN_1410cb900
{
public:
    CombatBehaviorTreeNode_FUN_1410cb900();
    virtual ~CombatBehaviorTreeNode_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

class ContextBaseA_140857880
{
public:
    void* a;
};

class ContextBaseB_140857880
{
public:
    void* b;
};

class CombatBehaviorContextChargingMovement : public ContextBaseA_140857880, public ContextBaseB_140857880
{
};

template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function;
};

template <class Function, class Argument>
class CombatBehaviorFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

class CombatBehaviorTreeNode;

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate)
        : expression(expression), negate(negate)
    {
    }
    virtual ~CombatBehaviorTreeConditionalNode();

    static void* operator new(size_t size) { return Allocate_140857880(size); }

    Expression expression;   // 0x28
    bool negate;             // 0x40
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float),
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, float (CombatBehaviorContextChargingMovement::*)() const> > > >
    ChargingExpression_140857880;

class CombatBehaviorTree
{
public:
    template <class Expression>
    static CombatBehaviorTreeNode* CreateConditionalNode(const Expression& arCondition, bool abFail);
};

// src: PC_PDB_2019 0x140857880
template <>
CombatBehaviorTreeNode* CombatBehaviorTree::CreateConditionalNode<ChargingExpression_140857880>(const ChargingExpression_140857880& arCondition, bool abFail)
{
    return (CombatBehaviorTreeNode*)new CombatBehaviorTreeConditionalNode<ChargingExpression_140857880>(arCondition, abFail);
}
}   // namespace f4m_140857880
