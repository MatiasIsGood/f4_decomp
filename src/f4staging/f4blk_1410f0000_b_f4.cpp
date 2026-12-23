// src/f4staging/f4blk_1410f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1410fb490
namespace f4m_1410fb490 {
// CombatBehaviorTreeCloseMovement, virtual function slot 0: builds the close-range movement behavior tree.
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

class CombatBehaviorContextCloseMovement {
public:
    bool FUN_1410f76e0() const;
    bool FUN_1410f7a60() const;
    bool FUN_1410f7450() const;
};

bool FUN_14087a320(float chance);
float DAT_14123c400();
float FUN_14123c2b0(Actor* actor);
float FUN_14123c1f0(Actor* actor);
float FUN_14123c410(Actor* actor);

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
};

class CombatBehaviorMovementIdle;
class CombatBehaviorBackoff;
class CombatBehaviorCircle;
class CombatBehaviorCircleDistant;
class CombatBehaviorFallback;
class CombatBehaviorFallbackToRanged;
class CombatBehaviorSurround;
class CombatBehaviorReposition;
class CombatBehaviorAdvance;
class CombatBehaviorRepeat;
class NextChildSelector;
class RandomChanceChildSelector;
class ConditionalChildSelector;
template <class S> class CombatBehaviorFallbackSelector;
template <class S> class CombatBehaviorChildSelector;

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

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const> > ContextTest;
typedef CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> AttackerFloatFunc;
typedef CombatBehaviorExpression<AttackerFloatFunc> AttackerFloat;
typedef CombatBehaviorExpression<CombatBehaviorFunc<float (*)()> > PlainFloat;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), PlainFloat> > PlainChance;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), AttackerFloat> > AttackerChance;
typedef CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const> ContextFunc;

inline AttackerFloat AttackerValue(float (*func)(Actor*)) {
    return AttackerFloatFunc(func);
}

inline PlainFloat PlainValue(float (*func)()) {
    return CombatBehaviorFunc<float (*)()>(func);
}

template <class A>
inline CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), A> > ChanceTest(bool (*func)(float), const A& arg) {
    return CombatBehaviorFunc1<bool (*)(float), A>(func, arg);
}

void FUN_1410fb490(CombatBehaviorTree* tree) {
    FUN_1410c96b0(tree,
        TreeBuilder("Close Movement Context", CreateContext<CombatBehaviorContextCloseMovement>()).FUN_1410c94c0(
            TreeBuilder("Movement Repeat", CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
                TreeBuilder("Movement Selector", CreateObject<CombatBehaviorChildSelector<ConditionalChildSelector> >()).FUN_1410c94c0(
                    CreateValueNode<CombatBehaviorFallbackSelector<NextChildSelector>, unsigned int, ContextTest>("Out of Range Movement Selector", ContextFunc(&CombatBehaviorContextCloseMovement::FUN_1410f7450), CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).FUN_1410c94c0(
                        CreateConditional<CombatBehaviorFallbackToRanged, ContextTest>("Fallback To Ranged", ContextFunc(&CombatBehaviorContextCloseMovement::FUN_1410f7a60), true, CreateObject<CombatBehaviorFallbackToRanged>()).FUN_1410c9430(
                            TreeBuilder("Advance", CreateObject<CombatBehaviorAdvance>())).FUN_1410c9430(
                            TreeBuilder("Surround", CreateObject<CombatBehaviorSurround>())).FUN_1410c9430(
                            CreateRandom<CombatBehaviorCircleDistant, AttackerChance>("Circle Distant", ChanceTest(FUN_14087a320, AttackerValue(FUN_14123c410)), true, CreateObject<CombatBehaviorCircleDistant>())).FUN_1410c9430(
                            TreeBuilder("Close Movement Idle", CreateHeld1<CombatBehaviorMovementIdle, float>(0.25f))))
                    .FUN_1410c9430(
                        CreateValueNode<CombatBehaviorFallbackSelector<NextChildSelector>, unsigned int, ContextTest>("Out of Position Movement Selector", ContextFunc(&CombatBehaviorContextCloseMovement::FUN_1410f76e0), CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).FUN_1410c94c0(
                            TreeBuilder("Reposition", CreateObject<CombatBehaviorReposition>()).FUN_1410c9430(
                                TreeBuilder("Surround", CreateObject<CombatBehaviorSurround>())).FUN_1410c9430(
                                TreeBuilder("Close Movement Idle", CreateHeld1<CombatBehaviorMovementIdle, float>(0.25f)))))
                    .FUN_1410c9430(
                        CreateValueNode<CombatBehaviorFallbackSelector<NextChildSelector>, unsigned int, int>("In Range Movement Selector", 1, CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).FUN_1410c94c0(
                            TreeBuilder("Fallback/Circle Selector", CreateObject<CombatBehaviorChildSelector<RandomChanceChildSelector> >()).FUN_1410c94c0(
                                CreateValueNode<CombatBehaviorFallback, float, AttackerFloat>("Fallback", AttackerValue(FUN_14123c1f0), CreateObject<CombatBehaviorFallback>()).FUN_1410c9430(
                                    CreateValueNode<CombatBehaviorCircle, float, AttackerFloat>("Circle", AttackerValue(FUN_14123c2b0), CreateObject<CombatBehaviorCircle>())))
                            .FUN_1410c9430(
                                CreateRandom<CombatBehaviorBackoff, PlainChance>("Backoff", ChanceTest(FUN_14087a320, PlainValue(DAT_14123c400)), true, CreateObject<CombatBehaviorBackoff>()))
                            .FUN_1410c9430(
                                TreeBuilder("Close Movement Idle", CreateHeld1<CombatBehaviorMovementIdle, float>(0.25f))))))))
        .FUN_1410c94f0());
}
}   // namespace f4m_1410fb490
