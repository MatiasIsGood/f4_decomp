// src/f4staging/f4blk_141130000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14113d060
namespace f4m_14113d060 {
struct Node_14113d060
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14113d060* a_node, Node_14113d060* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_14113d060
{
    Node_14113d060* node;
};

uint32_t FUN_14113d060(NodeRef_14113d060* a_this, Node_14113d060* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14113d060

// @f4 0x14113d0d0
namespace f4m_14113d0d0 {
struct Node_14113d0d0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14113d0d0* a_node, Node_14113d0d0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_14113d0d0
{
    Node_14113d0d0* node;
};

uint32_t FUN_14113d0d0(NodeRef_14113d0d0* a_this, Node_14113d0d0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14113d0d0

// @f4 0x14113d140
namespace f4m_14113d140 {
struct Node_14113d140 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_14113d140)(Node_14113d140*, Node_14113d140*);
extern PredFn_14113d140** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_14113d140(Node_14113d140** a, Node_14113d140* b) {
    if ((b->flags & 0x80) != 0) {
        Node_14113d140* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14113d140

// @f4 0x14113d1d0
namespace f4m_14113d1d0 {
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


extern const char DAT_142d6f288;
extern const char DAT_142d6f228;
extern const char DAT_142d0acd8;
extern const char DAT_142d6f168;
extern const char DAT_142d6f0a8;
extern const char DAT_142d66588;
extern const char DAT_142d6efe8;
extern const char DAT_142d6ef88;
extern const char DAT_142d6ef28;
extern const char DAT_142d6ee68;
extern const char DAT_142d6eda8;
extern const char DAT_142d6ece8;
extern const char DAT_142d6f5e8;
extern const char DAT_142d6ec28;
extern const char DAT_142d0ad98;
extern const char DAT_142d0ac18;
extern const char DAT_142d6ebc8;
extern const char DAT_142d6f588;
extern const char DAT_142d6eb08;

struct CombatContext;
struct GameSetting;
typedef bool (*TestBehavior)(CombatContext*);
struct EvaluationNode : TreeNode { TestBehavior evaluate; };
struct ConditionNode : EvaluationNode { bool inverted; };
struct DurationNode : TreeNode { float duration; };
struct FaceNode : TreeNode { float angle; bool relative; };
struct SettingExpression { float (*evaluate)(GameSetting*); GameSetting* setting; };
struct ChanceExpression { bool (*test)(float); SettingExpression chance; };
struct RandomNode : TreeNode { ChanceExpression expression; bool inverted; };
bool FUN_14108e1f0(CombatContext*);
bool FUN_14113a6e0(CombatContext*);
bool FUN_14113a870(CombatContext*);
extern float DAT_145ad9500;
bool FUN_14087a320(float);
float DAT_141142170(GameSetting*);
extern GameSetting DAT_143722dd0;

void FUN_14113d1d0(BehaviorTree* tree) {
    EvaluationNode* boost;
    if (EvaluationNode* storage=AllocateNode<EvaluationNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6f288;
        storage->evaluate=FUN_14108e1f0;
        boost=storage;
    } else {
        boost=0;
    }
    TreeNode* hide;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6f228;
        hide=storage;
    } else {
        hide=0;
    }
    TreeNode* hideSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0acd8;
        hideSelector=storage;
    } else {
        hideSelector=0;
    }
    FaceNode* turn;
    if (FaceNode* storage=AllocateNode<FaceNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6f168;
        storage->angle=DAT_145ad9500;
        storage->relative=true;
        turn=storage;
    } else {
        turn=0;
    }
    TreeNode* track;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6f0a8;
        track=storage;
    } else {
        track=0;
    }
    TreeNode* parallel;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d66588;
        parallel=storage;
    } else {
        parallel=0;
    }
    EvaluationNode* boostAfterHide;
    if (EvaluationNode* storage=AllocateNode<EvaluationNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6efe8;
        storage->evaluate=FUN_14108e1f0;
        boostAfterHide=storage;
    } else {
        boostAfterHide=0;
    }
    DurationNode* unrestricted;
    if (DurationNode* storage=AllocateNode<DurationNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6ef88;
        storage->duration=1.f;
        unrestricted=storage;
    } else {
        unrestricted=0;
    }
    TreeNode* flee;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6ef28;
        flee=storage;
    } else {
        flee=0;
    }
    TreeNode* cover;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6ee68;
        cover=storage;
    } else {
        cover=0;
    }
    TreeNode* door;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6eda8;
        door=storage;
    } else {
        door=0;
    }
    TreeNode* ally;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6ece8;
        ally=storage;
    } else {
        ally=0;
    }
    TreeNode* fleeSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0acd8;
        fleeSelector=storage;
    } else {
        fleeSelector=0;
    }
    ConditionNode* checkFlee;
    if (ConditionNode* storage=AllocateNode<ConditionNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6f5e8;
        storage->evaluate=FUN_14113a6e0;
        storage->inverted=false;
        checkFlee=storage;
    } else {
        checkFlee=0;
    }
    char checkFleeLabel[260];
    FormatTextBuffer(checkFleeLabel,sizeof(checkFleeLabel),"ConditionalNode - %s","Flee Selector");
    FixedString checkFleeName;
    FUN_141b41fc0(&checkFlee->name,FUN_141b41d40(&checkFleeName,checkFleeLabel));
    FUN_141b41e60(&checkFleeName);
    FUN_1410cb9e0(checkFlee,fleeSelector);
    TreeBranch fleeSelectorBranch;
    FUN_1410c95a0(&fleeSelectorBranch,"Flee Selector",fleeSelector);
    EvaluationNode* start;
    if (EvaluationNode* storage=AllocateNode<EvaluationNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6ec28;
        storage->evaluate=FUN_14113a870;
        start=storage;
    } else {
        start=0;
    }
    TreeNode* sequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ad98;
        sequence=storage;
    } else {
        sequence=0;
    }
    TreeNode* repeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ac18;
        repeat=storage;
    } else {
        repeat=0;
    }
    TreeNode* panic;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6ebc8;
        panic=storage;
    } else {
        panic=0;
    }
    SettingExpression setting={DAT_141142170,&DAT_143722dd0};
    ChanceExpression predicate={FUN_14087a320,setting};
    RandomNode* randomPanic;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6f588;
        storage->expression=predicate;
        storage->inverted=false;
        randomPanic=storage;
    } else {
        randomPanic=0;
    }
    char randomPanicLabel[260];
    FormatTextBuffer(randomPanicLabel,sizeof(randomPanicLabel),"RandomNode - %s","Panic");
    FixedString randomPanicName;
    FUN_141b41fc0(&randomPanic->name,FUN_141b41d40(&randomPanicName,randomPanicLabel));
    FUN_141b41e60(&randomPanicName);
    FUN_1410cb9e0(randomPanic,panic);
    TreeBranch panicBranch;
    FUN_1410c95a0(&panicBranch,"Panic",panic);
    TreeNode* panicSequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ad98;
        panicSequence=storage;
    } else {
        panicSequence=0;
    }
    TreeNode* context;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d6eb08;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch boostBranch;
    TreeBranch* boostBranchLink=FUN_1410c95a0(&boostBranch,"Boost Confidence",boost);
    TreeBranch hideBranch;
    TreeBranch* hideBranchLink=FUN_1410c95a0(&hideBranch,"Hide",hide);
    TreeBranch* hideChildren=FUN_1410c9430(hideBranchLink,boostBranchLink);
    TreeBranch hideSelectorBranch;
    TreeBranch* hideSelectorBranchLink=FUN_1410c95a0(&hideSelectorBranch,"Hide Selector",hideSelector);
    TreeBranch* hideSelectorChildren=FUN_1410c94c0(hideSelectorBranchLink,hideChildren);
    TreeBranch turnBranch;
    TreeBranch* turnBranchLink=FUN_1410c95a0(&turnBranch,"Turn Around",turn);
    TreeBranch trackBranch;
    TreeBranch* trackBranchLink=FUN_1410c95a0(&trackBranch,"Track Target",track);
    TreeBranch* trackChildren=FUN_1410c9430(trackBranchLink,turnBranchLink);
    trackChildren=FUN_1410c9430(trackChildren,hideSelectorChildren);
    TreeBranch parallelBranch;
    TreeBranch* parallelBranchLink=FUN_1410c95a0(&parallelBranch,"Hide Parallel",parallel);
    TreeBranch* parallelChildren=FUN_1410c94c0(parallelBranchLink,trackChildren);
    TreeBranch boostAfterHideBranch;
    TreeBranch* boostAfterHideBranchLink=FUN_1410c95a0(&boostAfterHideBranch,"Boost Confidence",boostAfterHide);
    TreeBranch unrestrictedBranch;
    TreeBranch* unrestrictedBranchLink=FUN_1410c95a0(&unrestrictedBranch,"Unrestricted Flee",unrestricted);
    TreeBranch fleeBranch;
    TreeBranch* fleeBranchLink=FUN_1410c95a0(&fleeBranch,"Flee",flee);
    TreeBranch coverBranch;
    TreeBranch* coverBranchLink=FUN_1410c95a0(&coverBranch,"Flee To Cover",cover);
    TreeBranch doorBranch;
    TreeBranch* doorBranchLink=FUN_1410c95a0(&doorBranch,"Flee Through Door",door);
    TreeBranch allyBranch;
    TreeBranch* allyBranchLink=FUN_1410c95a0(&allyBranch,"Flee To Ally",ally);
    TreeBranch* allyChildren=FUN_1410c9430(allyBranchLink,doorBranchLink);
    allyChildren=FUN_1410c9430(FUN_1410c9430(allyChildren,coverBranchLink),fleeBranchLink);
    allyChildren=FUN_1410c9430(allyChildren,unrestrictedBranchLink);
    allyChildren=FUN_1410c9430(allyChildren,boostAfterHideBranchLink);
    TreeBranch* fleeSelectorChildren=FUN_1410c94c0(&fleeSelectorBranch,allyChildren);
    TreeBranch startBranch;
    TreeBranch* startBranchLink=FUN_1410c95a0(&startBranch,"Start Flee",start);
    TreeBranch* startChildren=FUN_1410c9430(startBranchLink,fleeSelectorChildren);
    startChildren=FUN_1410c9430(startChildren,parallelChildren);
    TreeBranch sequenceBranch;
    TreeBranch* sequenceBranchLink=FUN_1410c95a0(&sequenceBranch,"Flee Sequence",sequence);
    TreeBranch* sequenceChildren=FUN_1410c94c0(sequenceBranchLink,startChildren);
    TreeBranch repeatBranch;
    TreeBranch* repeatBranchLink=FUN_1410c95a0(&repeatBranch,"Flee Repeat",repeat);
    TreeBranch* repeatChildren=FUN_1410c94c0(repeatBranchLink,sequenceChildren);
    TreeBranch* panicChildren=FUN_1410c9430(&panicBranch,repeatChildren);
    TreeBranch panicSequenceBranch;
    TreeBranch* panicSequenceBranchLink=FUN_1410c95a0(&panicSequenceBranch,"Panic Sequence",panicSequence);
    TreeBranch* panicSequenceChildren=FUN_1410c94c0(panicSequenceBranchLink,panicChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=FUN_1410c95a0(&contextBranch,"Flee Context",context);
    TreeBranch* contextChildren=FUN_1410c94c0(contextBranchLink,panicSequenceChildren);
    FUN_1410c96b0(tree,FUN_1410c94f0(contextChildren));
    contextBranch.Release();
    panicSequenceBranch.Release();
    panicBranch.Release();
    repeatBranch.Release();
    sequenceBranch.Release();
    startBranch.Release();
    fleeSelectorBranch.Release();
    allyBranch.Release();
    doorBranch.Release();
    coverBranch.Release();
    fleeBranch.Release();
    unrestrictedBranch.Release();
    boostAfterHideBranch.Release();
    parallelBranch.Release();
    trackBranch.Release();
    turnBranch.Release();
    hideSelectorBranch.Release();
    hideBranch.Release();
    boostBranch.Release();
}
}   // namespace f4m_14113d1d0
