// src/f4staging/f4blk_141150000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14115c290
namespace f4m_14115c290 {
// Builds the low combat behavior tree (search, pursue, attack, return to area, flee).
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& FUN_141b41fc0(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

class Actor;
class TESObjectREFR;
class CombatGroup {
public:
    bool FUN_1408a9290() const;
};
class CombatState {
public:
    bool FUN_1406638b0() const;
    bool FUN_14108e3a0() const;
};
class CombatController {
public:
    bool FUN_1408a0b00(Actor* actor) const;
};
float FUN_1410b6a90(const TESObjectREFR* a, const TESObjectREFR* b);
extern float DAT_1437266f0;

class CombatBehaviorTreeNode_FUN_1410cb900;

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

class CombatBehaviorPursueTarget;
class CombatBehaviorAttackLow;
class CombatBehaviorRepeat;
class ConditionalChildSelector;
template <class S> class CombatBehaviorDynamicSelector;
struct OpLessThan {};
struct OpNot {};
struct OpAnd {};
template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {
public:
    CombatBehaviorMemberFunc1(F f) : func(f) {}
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
template <class A, class B, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const A& a, const B& b) : left(a), right(b) {}
    A left;
    B right;
};
template <class A, class Op>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const A& a) : arg(a) {}
    A arg;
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
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, const E& e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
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

template <class T, class A>
inline TreeNode* CreateObject1(const A& arg) {
    return new CombatBehaviorTreeNodeObject1<T, A>(arg);
}

template <class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.FUN_141b41fc0(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class V, class E, class A, class B>
inline TreeBuilder CreateValueNode2(const char* name, const A& a, const B& b, TreeNode* child) {
    E e(a, b);
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, CombatBehaviorExpression<E> >(child, e);
    child->name.FUN_141b41fc0(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class V, class E, class A>
inline TreeBuilder CreateValueNode1(const char* name, const A& a, TreeNode* child) {
    E e(a);
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, CombatBehaviorExpression<E> >(child, e);
    child->name.FUN_141b41fc0(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

typedef CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const> GroupTest;
typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateTest;
typedef CombatBehaviorUnaryExpression<StateTest, OpNot> StateNot;
typedef CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor*) const, CombatBehaviorTree::CombatBehaviorAttacker> ControllerTest;
typedef CombatBehaviorUnaryExpression<ControllerTest, OpNot> ControllerNot;
typedef CombatBehaviorFunc2<float (*)(const TESObjectREFR*, const TESObjectREFR*), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> DistanceFunc;
typedef CombatBehaviorBinaryExpression<DistanceFunc, float, OpLessThan> DistanceLess;
typedef CombatBehaviorExpression<DistanceLess> DistanceLessExpr;
typedef CombatBehaviorBinaryExpression<StateNot, DistanceLessExpr, OpAnd> AttackTest;

void FUN_14115c290(CombatBehaviorTree* tree) {
    float range = DAT_1437266f0;
    range *= range;
    FUN_1410c96b0(tree,
        TreeBuilder("Low Combat Repeat", CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
            TreeBuilder("!Low Combat Selector", CreateObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>(1.0f)).FUN_1410c94c0(
                CreateValueNode<uint32_t, CombatBehaviorExpression<StateTest> >("Flee Link", StateTest(&CombatState::FUN_14108e3a0), FUN_1410c95f0("Flee")).FUN_1410c9430(
                CreateValueNode1<uint32_t, ControllerNot>("Return to Combat Area Link", ControllerTest(&CombatController::FUN_1408a0b00), FUN_1410c95f0("ReturnToCombatArea"))).FUN_1410c9430(
                CreateValueNode2<uint32_t, AttackTest>("Attack", StateNot(StateTest(&CombatState::FUN_1406638b0)), DistanceLessExpr(DistanceLess(DistanceFunc(FUN_1410b6a90), range)), CreateObject<CombatBehaviorAttackLow>())).FUN_1410c9430(
                CreateValueNode<uint32_t, CombatBehaviorExpression<StateNot> >("Pursue", StateNot(StateTest(&CombatState::FUN_1406638b0)), CreateObject<CombatBehaviorPursueTarget>())).FUN_1410c9430(
                CreateValueNode<uint32_t, CombatBehaviorExpression<GroupTest> >("Search Link", GroupTest(&CombatGroup::FUN_1408a9290), FUN_1410c95f0("Search")))))
        .FUN_1410c94f0());
}
}   // namespace f4m_14115c290
