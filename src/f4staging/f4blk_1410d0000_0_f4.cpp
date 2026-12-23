// src/f4staging/f4blk_1410d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1410d0fe0
namespace f4m_1410d0fe0 {
// Acquire-object combat behavior tree, virtual function slot 0: builds the acquire-object behavior tree.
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

class CombatAcquireObject;
class CombatPath;
template <class T> class NiPointer;

class AIProcess {
public:
    bool FUN_140e75ff0() const;
};

class CombatBehaviorContextAcquireObject {
public:
    bool DAT_1410d8820();
    bool DAT_1410d8d00() const;
    const CombatAcquireObject& DAT_1410d8e10() const;
    const CombatAcquireObject& DAT_1410d8e60() const;
    NiPointer<CombatPath> FUN_1410d8e70();
};

class CombatBehaviorResource {
public:
    enum PRIORITY { PRIORITY_0, PRIORITY_1, PRIORITY_2, PRIORITY_3 };
};

class CombatBehaviorAcquireResource {
public:
    enum FLAGS { FLAGS_0, FLAGS_1, FLAGS_2, FLAGS_3, FLAGS_4 };
};

extern BSFixedString DAT_145ad8c30;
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

class CombatBehaviorAcquireFurniture;
class CombatBehaviorAcquireItem;
class CombatBehaviorFollowPath;
class CombatBehaviorFindObject;
class CombatBehaviorUseTurret;
class CombatBehaviorSequence;
class CombatBehaviorRepeat;
class CombatBehaviorIdle;
class IndexChildSelector;
template <class S> class CombatBehaviorChildSelector;
struct OpEquals;

template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {
public:
    CombatBehaviorMemberFunc1(F f) : func(f) {}
    F func;
    A arg;
};
template <class E, class V, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const E& e, V v) : expr(e), value(v) {}
    E expr;
    V value;
};
template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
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
template <class T, class A, class B, class C>
class CombatBehaviorTreeNodeObject3 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject3(const A& a, B b, C c) : arg1(a), arg2(b), arg3(c) {}
    virtual void Unk00();
    A arg1;
    B arg2;
    C arg3;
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

typedef CombatBehaviorContextAcquireObject Context;
typedef CombatBehaviorMemberFunc<Context, bool (Context::*)()> ContextFunc;
typedef CombatBehaviorBinaryExpression<ContextFunc, bool, OpEquals> ContextEqualsOp;
typedef CombatBehaviorExpression<ContextEqualsOp> ContextEquals;
typedef CombatBehaviorMemberFunc<Context, bool (Context::*)() const> ContextConstFunc;
typedef CombatBehaviorExpression<ContextConstFunc> ContextTest;
typedef CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const> ProcessFunc;
typedef CombatBehaviorExpression<ProcessFunc> ProcessTest;
typedef CombatBehaviorMemberFunc<Context, const CombatAcquireObject& (Context::*)() const> ObjectFunc;
typedef CombatBehaviorExpression<ObjectFunc> ObjectValue;
typedef CombatBehaviorMemberFunc<Context, NiPointer<CombatPath> (Context::*)()> PathFunc;
typedef CombatBehaviorExpression<PathFunc> PathValue;
typedef CombatBehaviorChildSelector<IndexChildSelector> IndexSelector;

template <class T, class A>
inline NodeHolder CreateHeldRef1(const A& arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

template <class T, class A, class B, class C>
inline NodeHolder CreateHeld3(const A& arg1, B arg2, C arg3) {
    return NodeHolder(new CombatBehaviorTreeNodeObject3<T, A, B, C>(arg1, arg2, arg3));
}

inline ContextEquals ContextIs(bool (Context::*func)(), bool value) {
    return ContextEqualsOp(ContextFunc(func), value);
}

inline ContextTest ContextCall(bool (Context::*func)() const) {
    return ContextConstFunc(func);
}

inline ProcessTest ProcessCall(bool (AIProcess::*func)() const) {
    return ProcessFunc(func);
}

inline ObjectValue ObjectCall(const CombatAcquireObject& (Context::*func)() const) {
    return ObjectFunc(func);
}

inline PathValue PathCall(NiPointer<CombatPath> (Context::*func)()) {
    return PathFunc(func);
}

void FUN_1410d0fe0(CombatBehaviorTree* tree) {
    FUN_1410c96b0(tree,
        TreeBuilder("!Acquire Object Repeat", CreateHeld1<CombatBehaviorRepeat, float>(0.25f)).FUN_1410c94c0(
            TreeBuilder("Acquire Object Context", CreateContext<Context>()).FUN_1410c94c0(
                TreeBuilder("Find Object Sequence", CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                    TreeBuilder("Find Object", CreateObject<CombatBehaviorFindObject>()).FUN_1410c9430(
                        TreeBuilder("Acquire Movement Resource", CreateHeld3<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>(DAT_145ad9ca8, CombatBehaviorResource::PRIORITY_3, CombatBehaviorAcquireResource::FLAGS_4)).FUN_1410c94c0(
                            CreateValueNode<IndexSelector, unsigned int, ContextEquals>("Acquire Object Selector", ContextIs(&Context::DAT_1410d8820, true), CreateObject<IndexSelector>()).FUN_1410c94c0(
                                TreeBuilder("Acquire Weapon Sequence", CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Move to Weapon", CreateHeldRef1<CombatBehaviorFollowPath, PathValue>(PathCall(&Context::FUN_1410d8e70))).FUN_1410c9430(
                                        TreeBuilder("Acquire Action Resource", CreateHeld3<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>(DAT_145ad8c30, CombatBehaviorResource::PRIORITY_3, CombatBehaviorAcquireResource::FLAGS_4)).FUN_1410c94c0(
                                            TreeBuilder("Acquire Weapon/Ammo Sequence", CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                                TreeBuilder("Acquire Weapon", CreateHeldRef1<CombatBehaviorAcquireItem, ObjectValue>(ObjectCall(&Context::DAT_1410d8e10))).FUN_1410c9430(
                                                    CreateConditional<CombatBehaviorAcquireItem, ContextTest>("Acquire Ammo", ContextCall(&Context::DAT_1410d8d00), false, CreateHeldRef1<CombatBehaviorAcquireItem, ObjectValue>(ObjectCall(&Context::DAT_1410d8e60)))).FUN_1410c9430(
                                                    TreeBuilder("Acquire Idle", CreateHeld1<CombatBehaviorIdle, float>(0.01f)))))))
                                .FUN_1410c9430(
                                    TreeBuilder("Acquire Furniture Sequence", CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                        CreateConditional<CombatBehaviorAcquireItem, ContextTest>("Acquire Furniture Object", ContextCall(&Context::DAT_1410d8d00), false, CreateHeldRef1<CombatBehaviorAcquireItem, ObjectValue>(ObjectCall(&Context::DAT_1410d8e60))).FUN_1410c9430(
                                            TreeBuilder("Acquire Furniture", CreateHeldRef1<CombatBehaviorAcquireFurniture, ObjectValue>(ObjectCall(&Context::DAT_1410d8e10)))).FUN_1410c9430(
                                            CreateConditional<CombatBehaviorUseTurret, ProcessTest>("Use Turret", ProcessCall(&AIProcess::FUN_140e75ff0), false, CreateObject<CombatBehaviorUseTurret>())).FUN_1410c9430(
                                            TreeBuilder("Acquire Idle", CreateHeld1<CombatBehaviorIdle, float>(0.01f)))))))))))
        .FUN_1410c94f0());
}
}   // namespace f4m_1410d0fe0
