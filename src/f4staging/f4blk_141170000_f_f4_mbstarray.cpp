// src/f4staging/f4blk_141170000_f_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14117fb80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14117fb80 {
#define BSTARRAY_SPECIAL_MEMBERS

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, uint32_t* apFence);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

int BSsprintf(char* apBuffer, uint64_t auiSize, const char* apFormat, ...);

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);

    void* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

class CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode();
    virtual ~CombatBehaviorTreeNode();

    void AddChild(CombatBehaviorTreeNode* apChild);

    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    BSFixedString strName;
    BSTArray<CombatBehaviorTreeNode*> children;
};

template <class T>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNodeObject();
};

class CombatState {
public:
    uint32_t QUnreachableTargetCount() const;
};

struct OpGreaterThan {
};

template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F apFunc) : pFunc(apFunc) {}

    F pFunc;
};

template <class L, class R, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const L& arLeft, const R& arRight) : left(arLeft), right(arRight) {}

    L left;
    R right;
    Op op;
};

template <class E>
class CombatBehaviorExpression {
public:
    CombatBehaviorExpression(const E& arExpression) : expression(arExpression) {}

    E expression;
};

template <class T, class F>
CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<T, F>, int, OpGreaterThan> >
operator>(const CombatBehaviorMemberFunc<T, F>& arLeft, int aiRight)
{
    return CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<T, F>, int, OpGreaterThan>(arLeft, aiRight);
}

template <class E>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& arExpression) : expression(arExpression), bResult(false) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    E expression;
    bool bResult;
};

template <class E>
__forceinline CombatBehaviorTreeNode* CombatBehaviorConditional(const char* apName, const E& arExpression, CombatBehaviorTreeNode* apChild)
{
    CombatBehaviorTreeConditionalNode<E>* pNode = new CombatBehaviorTreeConditionalNode<E>(arExpression);
    char buffer[260];
    BSsprintf(buffer, 260, "ConditionalNode - %s", apName);
    pNode->strName = BSFixedString(buffer);
    pNode->AddChild(apChild);
    return apChild;
}

class CombatBehaviorCheckUnreachableTarget;
class CombatBehaviorSequence;
class CombatUnreachableTargetAddedEvent;
template <class T>
class CombatBehaviorWaitForEvent;

class CombatBehaviorTree {
public:
    class TreeBuilder : public BSTArray<CombatBehaviorTreeNode*> {
    public:
        TreeBuilder& operator,(const TreeBuilder& arBuilder);
        TreeBuilder& operator[](const TreeBuilder& arBuilder);
        CombatBehaviorTreeNode* FUN_1410c94f0() const;
        CombatBehaviorTreeNode* GetNode() const { return FUN_1410c94f0(); }
    };

    static TreeBuilder AddNode(const char* apName, CombatBehaviorTreeNode* apNode);

    virtual ~CombatBehaviorTree();

protected:
    void CreateTree(CombatBehaviorTreeNode* apRoot);

    void* pUnk08;
    void* pUnk10;
};

template <class E>
__forceinline CombatBehaviorTree::TreeBuilder CombatBehaviorConditionalNode(const char* apName, const E& arExpression, CombatBehaviorTreeNode* apChild)
{
    CombatBehaviorTreeConditionalNode<E>* pNode = new CombatBehaviorTreeConditionalNode<E>(arExpression);
    char buffer[260];
    BSsprintf(buffer, 260, "ConditionalNode - %s", apName);
    pNode->strName = BSFixedString(buffer);
    pNode->AddChild(apChild);
    return CombatBehaviorTree::AddNode(apName, apChild);
}

template <class T>
inline CombatBehaviorTreeNode* CreateNode()
{
    return new CombatBehaviorTreeNodeObject<T>;
}

class CombatBehaviorTreeCheckUnreachableTarget : public CombatBehaviorTree {
public:
    virtual void Initialize();
};

void CombatBehaviorTreeCheckUnreachableTarget::Initialize()
{
    CreateTree(
        (AddNode("Check Unreachable Target Sequence", CreateNode<CombatBehaviorSequence>())[
            CombatBehaviorConditionalNode("Check Unreachable Target Initial",
                                              CombatBehaviorMemberFunc<CombatState, uint32_t (CombatState::*)() const>(&CombatState::QUnreachableTargetCount) > 0,
                                              new CombatBehaviorTreeNodeObject<CombatBehaviorCheckUnreachableTarget>),
            AddNode("!Wait For Unreachable Target Event", new CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent> >)[
                AddNode("Check Unreachable Target", new CombatBehaviorTreeNodeObject<CombatBehaviorCheckUnreachableTarget>)
            ]
        ]).GetNode());
}
}   // namespace f4m_14117fb80
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
