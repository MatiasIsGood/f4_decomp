// src/f4staging/f4blk_1410e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1410e3870
namespace f4m_1410e3870 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObj_1410e3870 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern void FUN_1410e0a50(void* self) throw();
extern RefObj_1410e3870* FUN_14108b190(void* src) throw();
extern void FUN_140e8f110(void* dst, void* src) throw();
extern void FUN_140d06e20(void* src, void* dst, int a, int b) throw();

struct Holder_1410e3870 {
    char pad[0x10];
    RefObj_1410e3870* obj;
    char f18[8];
    char f20[8];
    char f28[8];
    void FUN_1410e3870(void* src);
};

void Holder_1410e3870::FUN_1410e3870(void* src)
{
    FUN_1410e0a50(this);
    RefObj_1410e3870* n = FUN_14108b190(src);
    RefObj_1410e3870* old = obj;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        obj = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    FUN_140e8f110(f18, src);
    FUN_140e8f110(f20, src);
    FUN_140d06e20(src, f28, 4, 4);
}
}   // namespace f4m_1410e3870

// @f4 0x1410e3bf0
namespace f4m_1410e3bf0 {
struct Stream_1410e3bf0;

class WriterBase_1410e3bf0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Write(void* field);

    char pad08[8];
};

class Writer_FUN_140f3fe10 : public WriterBase_1410e3bf0
{
public:
    Writer_FUN_140f3fe10(Stream_1410e3bf0* stream) throw();
};

struct Inner_1410e3bf0
{
    void FUN_140e8f060(Stream_1410e3bf0* stream) throw();
};

struct Object_1410e3bf0
{
    void FUN_1410e3bf0(Stream_1410e3bf0* stream);

    void* header;           // 0x00
    char field08[8];        // 0x08
    Inner_1410e3bf0 inner;  // 0x10
};

void FUN_14108bbf0(Stream_1410e3bf0* stream, void* header) throw();
void FUN_140f3fe30(WriterBase_1410e3bf0* writer) throw();

void Object_1410e3bf0::FUN_1410e3bf0(Stream_1410e3bf0* stream)
{
    FUN_14108bbf0(stream, header);
    {
        Writer_FUN_140f3fe10 writer(stream);
        WriterBase_1410e3bf0& base = writer;
        base.Write(&field08);
        FUN_140f3fe30(&writer);
    }
    inner.FUN_140e8f060(stream);
}
}   // namespace f4m_1410e3bf0

// @f4 0x1410e3c50
namespace f4m_1410e3c50 {
// FUN_1410e3c50: hands the argument to the object itself, then to its member at +0x10.
// src: reasoned (name unknown)

struct Arg_1410e3c50;

struct Member_1410e3c50 {
    uint64_t unk00;  // 00

    void FUN_140e8f110(Arg_1410e3c50* a_arg);
};

struct Object_1410e3c50 {
    uint64_t         unk00;   // 00
    uint64_t         unk08;   // 08
    Member_1410e3c50 member;  // 10

    void FUN_1410e0a50(Arg_1410e3c50* a_arg);
    void FUN_1410e3c50(Arg_1410e3c50* a_arg);
};

void Object_1410e3c50::FUN_1410e3c50(Arg_1410e3c50* a_arg)
{
    FUN_1410e0a50(a_arg);
    member.FUN_140e8f110(a_arg);
}
}   // namespace f4m_1410e3c50

// @f4 0x1410e3cd0
namespace f4m_1410e3cd0 {
struct Node_1410e3cd0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410e3cd0* a_node, Node_1410e3cd0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410e3cd0
{
    Node_1410e3cd0* node;
};

uint32_t FUN_1410e3cd0(NodeRef_1410e3cd0* a_this, Node_1410e3cd0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410e3cd0

// @f4 0x1410e3d40
namespace f4m_1410e3d40 {
struct Node_1410e3d40
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410e3d40* a_node, Node_1410e3d40* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410e3d40
{
    Node_1410e3d40* node;
};

uint32_t FUN_1410e3d40(NodeRef_1410e3d40* a_this, Node_1410e3d40* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410e3d40

// @f4 0x1410e3db0
namespace f4m_1410e3db0 {
struct CombatCondition
{
    uint16_t conditionId;
    uint8_t type;
    uint8_t flags;
};

struct CombatOperand
{
    uint16_t operandId;
    uint8_t type;
};

struct CombatConditionContext
{
    const CombatOperand* operand;
};

typedef uint8_t (*ConditionEvaluator)(const CombatCondition*, const CombatOperand*);
extern ConditionEvaluator** DAT_145a5cf50;

uint32_t FUN_1410e3db0(const CombatConditionContext* context, const CombatCondition* condition)
{
    if (condition->flags & 0x80)
    {
        const CombatOperand* operand = context->operand;
        const uint8_t result = DAT_145a5cf50[condition->type][operand->type](condition, operand);
        if (result != static_cast<uint8_t>(condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1410e3db0

// @f4 0x1410e3e10
namespace f4m_1410e3e10 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void FUN_141b11250(BSTArrayHeapAllocator*);
void FUN_141b10fc0(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);
void FUN_1410cb900(TreeNode*);
TreeBranch* FUN_1410c95a0(TreeBranch*, const char*, TreeNode*);
TreeBranch* FUN_1410c9430(TreeBranch*, TreeBranch*);
TreeBranch* FUN_1410c94c0(TreeBranch*, TreeBranch*);
TreeNode* FUN_1410c94f0(TreeBranch*);
void FUN_1410cb9e0(TreeNode*, TreeNode*);
void FUN_1410c96b0(BehaviorTree*, TreeNode*);
FixedString* FUN_141b41d40(FixedString*, const char*);
void FUN_141b41fc0(FixedString*, const FixedString*);
void FUN_141b41e60(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(T), 0, false));
}


extern const char DAT_142d68f58;
extern const char DAT_142d68e98;
extern const char DAT_142d0ad98;
extern const char DAT_142d68dd8;
extern const char DAT_142d68fb8;
extern const char DAT_142d0acd8;
extern const char DAT_142d66d08;
extern const char DAT_142d68d18;
extern const char DAT_142d0d708;
extern const char DAT_142d69018;
extern const char DAT_142d68c58;
extern const char DAT_142d68b98;
extern const char DAT_142d68b38;
extern const char DAT_142d68a78;
extern const char DAT_142d68a18;

struct AvoidContext;
typedef bool (*TestThreat)(AvoidContext*);
struct NamedNode : TreeNode { FixedString resource; };
struct ResourceNode : NamedNode { unsigned priority,flags; };
struct TestNode : TreeNode { TestThreat test; };
struct ConditionalNode : TestNode { bool enabled; };
struct ValueNode : TreeNode { TreeNode* child; TestThreat test; };
extern FixedString DAT_145ad9ca8;
void FUN_141b41d70(FixedString*,const FixedString*);
bool FUN_1410e06d0(AvoidContext*);
bool FUN_1410e0590(AvoidContext*);
bool FUN_1410e0360(AvoidContext*);
bool FUN_1410e0190(AvoidContext*);
bool FUN_1410e0000(AvoidContext*);

void FUN_1410e3e10(BehaviorTree* tree) {
    NamedNode* reset;
    if (NamedNode* storage=AllocateNode<NamedNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68f58;
        FUN_141b41d70(&storage->resource,&DAT_145ad9ca8);
        reset=storage;
    } else {
        reset=0;
    }
    TreeNode* movement;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68e98;
        movement=storage;
    } else {
        movement=0;
    }
    TreeNode* sequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ad98;
        sequence=storage;
    } else {
        sequence=0;
    }
    TreeNode* cover;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68dd8;
        cover=storage;
    } else {
        cover=0;
    }
    ConditionalNode* useCover;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68fb8;
        storage->test=FUN_1410e06d0;
        storage->enabled=true;
        useCover=storage;
    } else {
        useCover=0;
    }
    char useCoverLabel[260];
    FormatTextBuffer(useCoverLabel,sizeof(useCoverLabel),"ConditionalNode - %s","Avoid Threat Using Cover");
    FixedString useCoverName;
    FUN_141b41fc0(&useCover->name,FUN_141b41d40(&useCoverName,useCoverLabel));
    FUN_141b41e60(&useCoverName);
    FUN_1410cb9e0(useCover,cover);
    TreeBranch coverBranch;
    FUN_1410c95a0(&coverBranch,"Avoid Threat Using Cover",cover);
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0acd8;
        selector=storage;
    } else {
        selector=0;
    }
    ResourceNode* avoidResource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d66d08;
        FUN_141b41d70(&storage->resource,&DAT_145ad9ca8);
        storage->priority=5;
        storage->flags=1;
        avoidResource=storage;
    } else {
        avoidResource=0;
    }
    ConditionalNode* shouldAvoid;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68fb8;
        storage->test=FUN_1410e0590;
        storage->enabled=true;
        shouldAvoid=storage;
    } else {
        shouldAvoid=0;
    }
    char shouldAvoidLabel[260];
    FormatTextBuffer(shouldAvoidLabel,sizeof(shouldAvoidLabel),"ConditionalNode - %s","Check Should Avoid");
    FixedString shouldAvoidName;
    FUN_141b41fc0(&shouldAvoid->name,FUN_141b41d40(&shouldAvoidName,shouldAvoidLabel));
    FUN_141b41e60(&shouldAvoidName);
    FUN_1410cb9e0(shouldAvoid,avoidResource);
    TreeBranch avoidResourceBranch;
    FUN_1410c95a0(&avoidResourceBranch,"Check Should Avoid",avoidResource);
    TreeNode* dodgeCover;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68dd8;
        dodgeCover=storage;
    } else {
        dodgeCover=0;
    }
    TreeNode* dodge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68d18;
        dodge=storage;
    } else {
        dodge=0;
    }
    TreeNode* chooseDodge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d708;
        chooseDodge=storage;
    } else {
        chooseDodge=0;
    }
    ValueNode* dodgeValue;
    if (ValueNode* storage=AllocateNode<ValueNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d69018;
        storage->child=chooseDodge;
        storage->test=FUN_1410e06d0;
        dodgeValue=storage;
    } else {
        dodgeValue=0;
    }
    FixedString dodgeValueName;
    FUN_141b41fc0(&chooseDodge->name,FUN_141b41d40(&dodgeValueName,"Dodge Selector"));
    FUN_141b41e60(&dodgeValueName);
    char dodgeValueLabel[260];
    FormatTextBuffer(dodgeValueLabel,sizeof(dodgeValueLabel),"ValueNode - %s","Dodge Selector");
    TreeBranch dodgeValueBranch;
    FUN_1410c95a0(&dodgeValueBranch,dodgeValueLabel,dodgeValue);
    ResourceNode* dodgeResource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d66d08;
        FUN_141b41d70(&storage->resource,&DAT_145ad9ca8);
        storage->priority=5;
        storage->flags=1;
        dodgeResource=storage;
    } else {
        dodgeResource=0;
    }
    ConditionalNode* shouldDodge;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68fb8;
        storage->test=FUN_1410e0360;
        storage->enabled=true;
        shouldDodge=storage;
    } else {
        shouldDodge=0;
    }
    char shouldDodgeLabel[260];
    FormatTextBuffer(shouldDodgeLabel,sizeof(shouldDodgeLabel),"ConditionalNode - %s","Check Should Dodge");
    FixedString shouldDodgeName;
    FUN_141b41fc0(&shouldDodge->name,FUN_141b41d40(&shouldDodgeName,shouldDodgeLabel));
    FUN_141b41e60(&shouldDodgeName);
    FUN_1410cb9e0(shouldDodge,dodgeResource);
    TreeBranch dodgeResourceBranch;
    FUN_1410c95a0(&dodgeResourceBranch,"Check Should Dodge",dodgeResource);
    TreeNode* evade;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68c58;
        evade=storage;
    } else {
        evade=0;
    }
    ResourceNode* evadeResource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d66d08;
        FUN_141b41d70(&storage->resource,&DAT_145ad9ca8);
        storage->priority=5;
        storage->flags=1;
        evadeResource=storage;
    } else {
        evadeResource=0;
    }
    ConditionalNode* shouldEvade;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68fb8;
        storage->test=FUN_1410e0190;
        storage->enabled=true;
        shouldEvade=storage;
    } else {
        shouldEvade=0;
    }
    char shouldEvadeLabel[260];
    FormatTextBuffer(shouldEvadeLabel,sizeof(shouldEvadeLabel),"ConditionalNode - %s","Check Should Evade");
    FixedString shouldEvadeName;
    FUN_141b41fc0(&shouldEvade->name,FUN_141b41d40(&shouldEvadeName,shouldEvadeLabel));
    FUN_141b41e60(&shouldEvadeName);
    FUN_1410cb9e0(shouldEvade,evadeResource);
    TreeBranch evadeResourceBranch;
    FUN_1410c95a0(&evadeResourceBranch,"Check Should Evade",evadeResource);
    TestNode* process;
    if (TestNode* storage=AllocateNode<TestNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68b98;
        storage->test=FUN_1410e0000;
        process=storage;
    } else {
        process=0;
    }
    TreeNode* threatSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68b38;
        threatSelector=storage;
    } else {
        threatSelector=0;
    }
    TreeNode* context;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68a78;
        context=storage;
    } else {
        context=0;
    }
    TreeNode* wait;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d68a18;
        wait=storage;
    } else {
        wait=0;
    }
    TreeBranch resetBranch;
    TreeBranch* resetBranchLink=FUN_1410c95a0(&resetBranch,"Reset Movement Resource",reset);
    TreeBranch movementBranch;
    TreeBranch* movementBranchLink=FUN_1410c95a0(&movementBranch,"Avoid Threat",movement);
    TreeBranch* movementChildren=FUN_1410c9430(movementBranchLink,resetBranchLink);
    TreeBranch sequenceBranch;
    TreeBranch* sequenceBranchLink=FUN_1410c95a0(&sequenceBranch,"Avoid Threat Sequence",sequence);
    TreeBranch* sequenceChildren=FUN_1410c94c0(sequenceBranchLink,movementChildren);
    TreeBranch* coverChildren=FUN_1410c9430(&coverBranch,sequenceChildren);
    TreeBranch selectorBranch;
    TreeBranch* selectorBranchLink=FUN_1410c95a0(&selectorBranch,"Avoid Threat Selector",selector);
    TreeBranch* selectorChildren=FUN_1410c94c0(selectorBranchLink,coverChildren);
    TreeBranch* avoidResourceChildren=FUN_1410c94c0(&avoidResourceBranch,selectorChildren);
    TreeBranch dodgeCoverBranch;
    TreeBranch* dodgeCoverBranchLink=FUN_1410c95a0(&dodgeCoverBranch,"Dodge Threat Using Cover",dodgeCover);
    TreeBranch dodgeBranch;
    TreeBranch* dodgeBranchLink=FUN_1410c95a0(&dodgeBranch,"Dodge Threat",dodge);
    TreeBranch* dodgeChildren=FUN_1410c9430(dodgeBranchLink,dodgeCoverBranchLink);
    TreeBranch* dodgeValueChildren=FUN_1410c94c0(&dodgeValueBranch,dodgeChildren);
    TreeBranch* dodgeResourceChildren=FUN_1410c94c0(&dodgeResourceBranch,dodgeValueChildren);
    TreeBranch evadeBranch;
    TreeBranch* evadeBranchLink=FUN_1410c95a0(&evadeBranch,"Evade Threat",evade);
    TreeBranch* evadeResourceChildren=FUN_1410c94c0(&evadeResourceBranch,evadeBranchLink);
    TreeBranch processBranch;
    TreeBranch* processBranchLink=FUN_1410c95a0(&processBranch,"Process Threats",process);
    TreeBranch* processChildren=FUN_1410c9430(processBranchLink,evadeResourceChildren);
    TreeBranch* dodgeAndEvade=FUN_1410c9430(processChildren,dodgeResourceChildren);
    TreeBranch* allThreatResponses=FUN_1410c9430(dodgeAndEvade,avoidResourceChildren);
    TreeBranch threatSelectorBranch;
    
    TreeBranch* threatSelectorChildren=FUN_1410c94c0(FUN_1410c95a0(&threatSelectorBranch,"Avoid Threat Selector",threatSelector),allThreatResponses);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=FUN_1410c95a0(&contextBranch,"Avoid Threat Context",context);
    TreeBranch* contextChildren=FUN_1410c94c0(contextBranchLink,threatSelectorChildren);
    TreeBranch waitBranch;
    TreeBranch* waitBranchLink=FUN_1410c95a0(&waitBranch,"Wait For Threat",wait);
    TreeBranch* waitChildren=FUN_1410c94c0(waitBranchLink,contextChildren);
    FUN_1410c96b0(tree,FUN_1410c94f0(waitChildren));
    waitBranch.Release();
    contextBranch.Release();
    threatSelectorBranch.Release();
    processBranch.Release();
    evadeResourceBranch.Release();
    evadeBranch.Release();
    dodgeResourceBranch.Release();
    dodgeValueBranch.Release();
    dodgeBranch.Release();
    dodgeCoverBranch.Release();
    avoidResourceBranch.Release();
    selectorBranch.Release();
    coverBranch.Release();
    sequenceBranch.Release();
    movementBranch.Release();
    resetBranch.Release();
}
}   // namespace f4m_1410e3e10
