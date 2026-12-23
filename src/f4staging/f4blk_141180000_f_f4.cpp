// src/f4staging/f4blk_141180000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14118f070
namespace f4m_14118f070 {
// CombatBehaviorTreeRangedMovement, virtual function slot 0: builds the ranged movement behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    BSFixedString& FUN_141b41fc0(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

class Actor;

class ActorState {
public:
    virtual void Unk00();
    bool DAT_141195110() const;
};

class CombatBehaviorContextRangedMovement {
public:
    bool FUN_14118b300();
};

class CombatBehaviorResource {
public:
    enum PRIORITY { PRIORITY_0, PRIORITY_1 };
};

bool FUN_14087a320(float chance);
float FUN_141241270(Actor* actor);
float FUN_1412414c0(Actor* actor);
float FUN_141241460(Actor* actor);
float FUN_141241340(Actor* attacker, Actor* target);
extern float DAT_14371eb00;
extern BSFixedString DAT_145ad9ca8;

class CombatBehaviorTreeNode_FUN_1410cb900;
void FUN_1410cb9e0(CombatBehaviorTreeNode_FUN_1410cb900* parent, CombatBehaviorTreeNode_FUN_1410cb900* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_FUN_1410cb900 {
public:
    CombatBehaviorTreeNode_FUN_1410cb900() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_FUN_1410cb900* parent;
    CombatBehaviorTreeNode_FUN_1410cb900** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_FUN_1410cb900 TreeNode;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
    class CombatBehaviorTarget {};
};

class CombatBehaviorMovementIdle;
class CombatBehaviorCheckRangedTarget;
class CombatBehaviorCrouch;
class CombatBehaviorChangeResourcePriority;
class CombatBehaviorForceSuccess;
class CombatBehaviorAdjustRange;
class CombatBehaviorStrafe;
class CombatBehaviorAcquireOptimalRange;
class CombatBehaviorMaintainOptimalRange;
class CombatBehaviorSequence;
class CombatBehaviorRepeat;
class CombatBehaviorIdle;
class CombatBehaviorWaitForCondition;
class NextChildSelector;
class RandomChanceChildSelector;
template <class S> class CombatBehaviorFallbackSelector;
template <class S> class CombatBehaviorChildSelector;
template <class A, class B> class CombatBehaviorComposite;
struct OpNot;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F>
class CombatBehaviorFunc {
public:
    CombatBehaviorFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f) : func(f) {}
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class F, class A, class B>
class CombatBehaviorFunc2 {
public:
    CombatBehaviorFunc2(F f) : func(f) {}
    F func;
    A arg1;
    B arg2;
};
template <class E, class Op>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const E& e) : expr(e) {}
    E expr;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A>
class CombatBehaviorTreeNodeObject1 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject1(A a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, B b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};
template <class C>
class CombatBehaviorTreeCreateContextNode : public TreeNode {
public:
    CombatBehaviorTreeCreateContextNode() {}
    virtual void Unk00();
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_FUN_1410c95a0 {
public:
    TreeBuilder_FUN_1410c95a0(const char* name, TreeNode* node) throw();
    ~TreeBuilder_FUN_1410c95a0() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
    TreeBuilder_FUN_1410c95a0& FUN_1410c9430(const TreeBuilder_FUN_1410c95a0& sibling) throw();
    TreeBuilder_FUN_1410c95a0& FUN_1410c94c0(const TreeBuilder_FUN_1410c95a0& children) throw();
    TreeNode* FUN_1410c94f0() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_FUN_1410c95a0 TreeBuilder;
void FUN_1410c96b0(CombatBehaviorTree* tree, TreeNode* root) throw();
TreeNode* FUN_1410c95f0(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class C>
inline TreeNode* CreateContext() {
    return new CombatBehaviorTreeCreateContextNode<C>;
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A>
inline NodeHolder CreateHeld1(A arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

template <class T, class A, class B>
inline NodeHolder CreateHeld2(const A& arg1, B arg2) {
    return NodeHolder(new CombatBehaviorTreeNodeObject2<T, A, B>(arg1, arg2));
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.FUN_141b41fc0(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateConditional(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    node->name.FUN_141b41fc0(BSFixedString(buffer));
    FUN_1410cb9e0(node, child);
    return TreeBuilder(name, child);
}

template <class T, class E>
inline TreeBuilder CreateRandom(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "RandomNode - %s", name);
    node->name.FUN_141b41fc0(BSFixedString(buffer));
    FUN_1410cb9e0(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> AttackerFloatFunc;
typedef CombatBehaviorExpression<AttackerFloatFunc> AttackerFloat;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), AttackerFloat> > AttackerChance;
typedef CombatBehaviorFunc2<float (*)(Actor*, Actor*), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> PairFloatFunc;
typedef CombatBehaviorExpression<PairFloatFunc> PairFloat;
typedef CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()> ContextFunc;
typedef CombatBehaviorExpression<ContextFunc> ContextTest;
typedef CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const> StateFunc;
typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<StateFunc, OpNot> > NotState;
typedef CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget> IdleCheckTarget;
typedef CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget> CrouchCheckTarget;
typedef CombatBehaviorFallbackSelector<NextChildSelector> NextFallback;

inline AttackerFloat AttackerValue(float (*func)(Actor*)) {
    return AttackerFloatFunc(func);
}

inline PairFloat PairValue(float (*func)(Actor*, Actor*)) {
    return PairFloatFunc(func);
}

template <class A>
inline CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), A> > ChanceTest(bool (*func)(float), const A& arg) {
    return CombatBehaviorFunc1<bool (*)(float), A>(func, arg);
}

void FUN_14118f070(CombatBehaviorTree* tree) {
    float initialDelay = DAT_14371eb00;
    AttackerFloat waitCheck = AttackerValue(FUN_141241270);
    FUN_1410c96b0(tree,
        TreeBuilder("Ranged Movement Context", CreateContext<CombatBehaviorContextRangedMovement>()).FUN_1410c94c0(
            TreeBuilder("Ranged Movement Sequence", CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                CreateValueNode<CombatBehaviorWaitForCondition, unsigned int, NotState>("Wait To Draw Weapon", CombatBehaviorUnaryExpression<StateFunc, OpNot>(StateFunc(&ActorState::DAT_141195110)), CreateObject<CombatBehaviorWaitForCondition>()).FUN_1410c9430(
                    TreeBuilder("Initial Ranged Movement Delay", CreateHeld1<CombatBehaviorIdle, float>(initialDelay))).FUN_1410c9430(
                    TreeBuilder("Ranged Movement Repeat", CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
                        TreeBuilder("Ranged Movement Selector", CreateObject<NextFallback>()).FUN_1410c94c0(
                            TreeBuilder("Use Cover", FUN_1410c95f0("UseCover")).FUN_1410c9430(
                                TreeBuilder("Find Attack Location", FUN_1410c95f0("FindAttackLocation"))).FUN_1410c9430(
                                TreeBuilder("Ranged Movement Sequence", CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Ranged Movement Primary Selector", CreateObject<NextFallback>()).FUN_1410c94c0(
                                        CreateConditional<NextFallback, ContextTest>("Maintain Optimal Range Selector", ContextFunc(&CombatBehaviorContextRangedMovement::FUN_14118b300), true, CreateObject<NextFallback>()).FUN_1410c94c0(
                                            TreeBuilder("Maintain Optimal Range", CreateObject<CombatBehaviorMaintainOptimalRange>()).FUN_1410c9430(
                                                TreeBuilder("Acquire Optimal Range", CreateObject<CombatBehaviorAcquireOptimalRange>())))
                                        .FUN_1410c9430(
                                            TreeBuilder("Ranged Movement Secondary Selector", CreateObject<CombatBehaviorChildSelector<RandomChanceChildSelector> >()).FUN_1410c94c0(
                                                CreateValueNode<CombatBehaviorStrafe, float, PairFloat>("Strafe", PairValue(FUN_141241340), CreateObject<CombatBehaviorStrafe>()).FUN_1410c9430(
                                                    CreateValueNode<CombatBehaviorAdjustRange, float, AttackerFloat>("Adjust Range", AttackerValue(FUN_141241460), CreateObject<CombatBehaviorAdjustRange>()))))
                                        .FUN_1410c9430(
                                            TreeBuilder("Force Success", CreateObject<CombatBehaviorForceSuccess>())))
                                    .FUN_1410c9430(
                                        TreeBuilder("Change Movement Resource Priority", CreateHeld2<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>(DAT_145ad9ca8, CombatBehaviorResource::PRIORITY_1)).FUN_1410c94c0(
                                            TreeBuilder("Ranged Movement Idle Selector", CreateObject<NextFallback>()).FUN_1410c94c0(
                                                CreateRandom<CrouchCheckTarget, AttackerChance>("Crouch", ChanceTest(FUN_14087a320, AttackerValue(FUN_1412414c0)), true, CreateObject<CrouchCheckTarget>()).FUN_1410c9430(
                                                    TreeBuilder("Wait", new CombatBehaviorTreeNodeObject1<IdleCheckTarget, AttackerFloat>(waitCheck)))))))))))))
        .FUN_1410c94f0());
}
}   // namespace f4m_14118f070
