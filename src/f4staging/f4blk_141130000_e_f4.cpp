// src/f4staging/f4blk_141130000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14113e460
namespace f4m_14113e460 {
// CombatBehaviorTreeHide, virtual function slot 0: builds the hiding behavior tree.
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

class TESObjectREFR;
class CombatBlackboardFlag;
extern CombatBlackboardFlag DAT_145ad94f0;

// Angle to turn by when hiding, and how close to the player to hide.
extern float DAT_145ad9500;
extern float DAT_143722e20;

class ActorState {
public:
    virtual void Unk00();
};
class ActorValueOwner {
public:
    virtual void Unk00();
};
// Two bases, so that pointers to its members carry an adjustment.
class Actor : public ActorState, public ActorValueOwner {
public:
    bool DAT_1400439d0() const;
};

// Gives the reference to hide near.
TESObjectREFR* DAT_14113edd0();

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

class CombatBehaviorTree {};

class CombatBehaviorHide;
class CombatBehaviorFaceAngle;
class CombatBehaviorTrackTarget;
class CombatBehaviorParallel;
class CombatBehaviorForceSuccess;
class CombatBehaviorFlee;
class CombatBehaviorMoveToReference;
class CombatBehaviorFleeToCover;
class CombatBehaviorSequence;
class CombatBehaviorRepeat;
class CombatBehaviorEnableBlackboardFlag;
class CombatBehaviorContextHide;
class NextChildSelector;
template <class S> class CombatBehaviorFallbackSelector;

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
    CombatBehaviorTreeNodeObject1(const A& a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, const B& b) : arg1(a), arg2(b) {}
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

template <class T, class A>
inline TreeNode* CreateObject1(const A& a) {
    return new CombatBehaviorTreeNodeObject1<T, A>(a);
}

template <class T, class A, class B>
inline TreeNode* CreateObject2(const A& a, const B& b) {
    return new CombatBehaviorTreeNodeObject2<T, A, B>(a, b);
}

template <class C>
inline TreeNode* CreateContext() {
    return new CombatBehaviorTreeCreateContextNode<C>;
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

typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorTestFunc;
typedef CombatBehaviorExpression<ActorTestFunc> ActorTest;
typedef CombatBehaviorFunc<TESObjectREFR* (*)()> ReferenceFunc;
typedef CombatBehaviorExpression<ReferenceFunc> Reference;
typedef CombatBehaviorFallbackSelector<NextChildSelector> NextFallback;

void FUN_14113e460(CombatBehaviorTree* tree) {
    FUN_1410c96b0(tree,
        TreeBuilder("Hide Context", CreateContext<CombatBehaviorContextHide>()).FUN_1410c94c0(
            TreeBuilder("Enable Hiding Flag", CreateObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>(&DAT_145ad94f0)).FUN_1410c94c0(
                TreeBuilder("Hide Repeat", CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
                    TreeBuilder("Hide Sequence", CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                        TreeBuilder("Hide Selector", CreateObject<NextFallback>()).FUN_1410c94c0(
                            TreeBuilder("Hide Behind Cover", CreateObject<CombatBehaviorFleeToCover>()).FUN_1410c9430(
                                CreateConditional<CombatBehaviorMoveToReference, ActorTest>("Hide Near Player", ActorTestFunc(&Actor::DAT_1400439d0), true, CreateObject2<CombatBehaviorMoveToReference, Reference, float>(ReferenceFunc(DAT_14113edd0), -DAT_143722e20))).FUN_1410c9430(
                                TreeBuilder("Find Hiding Place", CreateObject<CombatBehaviorFlee>())).FUN_1410c9430(
                                TreeBuilder("Force Success", CreateObject<CombatBehaviorForceSuccess>())))
                        .FUN_1410c9430(
                            TreeBuilder("Hide Parallel", CreateObject<CombatBehaviorParallel>()).FUN_1410c94c0(
                                TreeBuilder("Track Target", CreateObject<CombatBehaviorTrackTarget>()).FUN_1410c9430(
                                    TreeBuilder("Turn Around", CreateObject2<CombatBehaviorFaceAngle, float, bool>(DAT_145ad9500, true))).FUN_1410c9430(
                                    TreeBuilder("Hide", CreateObject<CombatBehaviorHide>()))))))))
        .FUN_1410c94f0());
}
}   // namespace f4m_14113e460
