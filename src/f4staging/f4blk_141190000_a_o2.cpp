// src/f4staging/f4blk_141190000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14119a060
namespace f4m_14119a060 {
struct Node_14119a060 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_14119a060)(Node_14119a060*, Node_14119a060*);
extern PredFn_14119a060** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_14119a060(Node_14119a060** a, Node_14119a060* b) {
    if ((b->flags & 0x80) != 0) {
        Node_14119a060* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14119a060

// @f4 0x14119a1f0
namespace f4m_14119a1f0 {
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
struct SearchContext;
struct CoverLocation;
struct Actor;
struct ActorState;
struct CombatGroup;
typedef bool (*BehaviorCallback)(SearchContext*);
struct GameSetting;
struct PredicateNode : TreeNode { BehaviorCallback predicate; };
struct ConditionNode : TreeNode { bool (*predicate)(const ActorState*); bool inverted; };
struct SettingExpression { float (*predicate)(GameSetting*); GameSetting* setting; };
struct SettingNode : TreeNode { SettingExpression expression; };
struct TimedNode : TreeNode { float duration; };
struct ActionExpression { void (*evaluate)(SearchContext*, CoverLocation*); decltype(nullptr) target; };
struct ActionNode : TreeNode { ActionExpression expression; };
struct FlagNode : TreeNode { uint32_t flags; };
struct SearchPriority { uint32_t (*evaluate)(const SearchContext*); };
struct ComparisonExpression { SearchPriority priority; uint32_t operand; };
struct ConditionalComparison : TreeNode { ComparisonExpression expression; bool inverted; };
struct Attacker {};
struct Target {};
struct ActorPair { Attacker attacker; Target target; };
struct ActorPairExpression { float (*evaluate)(Actor*, Actor*); ActorPair pair; };
struct TargetExpression { bool (*evaluate)(const CombatGroup*, Actor*); Target target; };
struct TargetCondition : TreeNode { TargetExpression expression; bool inverted; };
struct ActorPairNode : TreeNode { ActorPairExpression expression; };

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
TreeNode* FUN_1410c95f0(const char*);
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


extern const char DAT_142d770c8;
bool FUN_1411ab380(SearchContext*);
void DAT_141196240(SearchContext*, CoverLocation*);
extern const char DAT_142d77068;
float DAT_141142170(GameSetting*);
extern GameSetting DAT_143724030;
extern const char DAT_142d73a78;
extern GameSetting DAT_143724018;
uint32_t DAT_1411b5ec0(const SearchContext*);
extern const char DAT_142d77208;
extern const char DAT_142d77008;
extern const char DAT_142d76f48;
extern const char DAT_142d771a8;
bool DAT_14088d520(const ActorState*);
extern const char DAT_142d0acd8;
extern const char DAT_142d0b6a8;
extern const char DAT_142d69eb8;
extern const char DAT_142d0ad98;
extern const char DAT_142d76e88;
extern const char DAT_142d76dc8;
extern const char DAT_142d76c48;
extern const char DAT_142d76d08;
extern const char DAT_142d66588;
extern const char DAT_142d0ac18;
extern const char DAT_142d6f528;
extern const char DAT_142d76b88;
bool FUN_1410286f0(const CombatGroup*, Actor*);
extern const char DAT_142d77148;
float FUN_14123f170(Actor*, Actor*);
extern const char DAT_142d76ac8;
bool FUN_1410287b0(const CombatGroup*, Actor*);
extern const char DAT_142d76a68;

void FUN_14119a1f0(BehaviorTree* tree) {
    PredicateNode* findSearchLocationNode;
    if (PredicateNode* storage = AllocateNode<PredicateNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d770c8;
        storage->predicate = FUN_1411ab380;
        findSearchLocationNode = storage;
    } else {
        findSearchLocationNode = 0;
    }
    ActionExpression clearCoverLocationNodeExpression = { DAT_141196240, nullptr };
    ActionNode* clearCoverLocationNode;
    if (ActionNode* storage = AllocateNode<ActionNode>()) {
        FUN_1410cb900(storage);
        storage->expression = clearCoverLocationNodeExpression;
        storage->dispatch = &DAT_142d77068;
        clearCoverLocationNode = storage;
    } else {
        clearCoverLocationNode = 0;
    }
    SettingExpression lookingNodeExpression = { DAT_141142170, &DAT_143724030 };
    SettingNode* lookingNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        FUN_1410cb900(storage);
        storage->expression = lookingNodeExpression;
        storage->dispatch = &DAT_142d73a78;
        lookingNode = storage;
    } else {
        lookingNode = 0;
    }
    SettingExpression investigatingNodeExpression = { DAT_141142170, &DAT_143724018 };
    SettingNode* investigatingNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        FUN_1410cb900(storage);
        storage->expression = investigatingNodeExpression;
        storage->dispatch = &DAT_142d73a78;
        investigatingNode = storage;
    } else {
        investigatingNode = 0;
    }
    SearchPriority priority = { DAT_1411b5ec0 };
    ComparisonExpression conditionNodeExpression = { priority, 2 };
    ConditionalComparison* conditionNode;
    if (ConditionalComparison* storage = AllocateNode<ConditionalComparison>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d77208;
        storage->expression = conditionNodeExpression;
        storage->inverted = true;
        conditionNode = storage;
    } else {
        conditionNode = 0;
    }
    char investigatingName[260];
    FormatTextBuffer(investigatingName, sizeof(investigatingName), "ConditionalNode - %s", "Investigating");
    FixedString temporaryName;
    FUN_141b41fc0(&conditionNode->name, FUN_141b41d40(&temporaryName, investigatingName));
    FUN_141b41e60(&temporaryName);
    FUN_1410cb9e0(conditionNode, investigatingNode);
    TreeBranch investigatingBranch;
    FUN_1410c95a0(&investigatingBranch, "Investigating", investigatingNode);
    TreeNode* investigatingDoorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d77008;
        investigatingDoorNode = storage;
    } else {
        investigatingDoorNode = 0;
    }
    SettingExpression investigatingFromCoverNodeExpression = { DAT_141142170, &DAT_143724018 };
    SettingNode* investigatingFromCoverNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d76f48;
        storage->expression = investigatingFromCoverNodeExpression;
        investigatingFromCoverNode = storage;
    } else {
        investigatingFromCoverNode = 0;
    }
    ConditionNode* conditionNode2;
    if (ConditionNode* storage = AllocateNode<ConditionNode>()) {
        FUN_1410cb900(storage);
        storage->inverted = true;
        storage->dispatch = &DAT_142d771a8;
        storage->predicate = DAT_14088d520;
        conditionNode2 = storage;
    } else {
        conditionNode2 = 0;
    }
    char investigatingFromCoverName[260];
    FormatTextBuffer(investigatingFromCoverName, sizeof(investigatingFromCoverName), "ConditionalNode - %s", "Investigating From Cover");
    FixedString temporaryName2;
    FUN_141b41fc0(&conditionNode2->name, FUN_141b41d40(&temporaryName2, investigatingFromCoverName));
    FUN_141b41e60(&temporaryName2);
    FUN_1410cb9e0(conditionNode2, investigatingFromCoverNode);
    TreeBranch investigatingFromCoverBranch;
    FUN_1410c95a0(&investigatingFromCoverBranch, "Investigating From Cover", investigatingFromCoverNode);
    TreeNode* investigateSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0acd8;
        investigateSelectorNode = storage;
    } else {
        investigateSelectorNode = 0;
    }
    TreeNode* failSearchNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0b6a8;
        failSearchNode = storage;
    } else {
        failSearchNode = 0;
    }
    TimedNode* searchIdleNode;
    if (TimedNode* storage = AllocateNode<TimedNode>()) {
        FUN_1410cb900(storage);
        storage->duration = 0.25f;
        storage->dispatch = &DAT_142d69eb8;
        searchIdleNode = storage;
    } else {
        searchIdleNode = 0;
    }
    TreeNode* idleSequenceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ad98;
        idleSequenceNode = storage;
    } else {
        idleSequenceNode = 0;
    }
    FlagNode* searchCenterNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        FUN_1410cb900(storage);
        storage->flags = 1;
        storage->dispatch = &DAT_142d76e88;
        searchCenterNode = storage;
    } else {
        searchCenterNode = 0;
    }
    FlagNode* searchWanderNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        FUN_1410cb900(storage);
        storage->flags = 1;
        storage->dispatch = &DAT_142d76dc8;
        searchWanderNode = storage;
    } else {
        searchWanderNode = 0;
    }
    FlagNode* searchUnimportantLocationNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d76c48;
        storage->flags = 1;
        searchUnimportantLocationNode = storage;
    } else {
        searchUnimportantLocationNode = 0;
    }
    FlagNode* searchNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        FUN_1410cb900(storage);
        storage->flags = 2;
        storage->dispatch = &DAT_142d76d08;
        searchNode = storage;
    } else {
        searchNode = 0;
    }
    FlagNode* searchLocationNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d76c48;
        storage->flags = 2;
        searchLocationNode = storage;
    } else {
        searchLocationNode = 0;
    }
    TreeNode* searchSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0acd8;
        searchSelectorNode = storage;
    } else {
        searchSelectorNode = 0;
    }
    TreeNode* searchSequenceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ad98;
        searchSequenceNode = storage;
    } else {
        searchSequenceNode = 0;
    }
    TreeNode* searchParallelNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d66588;
        searchParallelNode = storage;
    } else {
        searchParallelNode = 0;
    }
    TreeNode* searchRepeatNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ac18;
        searchRepeatNode = storage;
    } else {
        searchRepeatNode = 0;
    }
    TreeNode* forceSuccessNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6f528;
        forceSuccessNode = storage;
    } else {
        forceSuccessNode = 0;
    }
    TreeNode* takeCoverNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d76b88;
        takeCoverNode = storage;
    } else {
        takeCoverNode = 0;
    }
    TargetExpression conditionNode3Expression = { FUN_1410286f0, Target() };
    TargetCondition* conditionNode3;
    if (TargetCondition* storage = AllocateNode<TargetCondition>()) {
        FUN_1410cb900(storage);
        storage->inverted = true;
        storage->dispatch = &DAT_142d77148;
        storage->expression = conditionNode3Expression;
        conditionNode3 = storage;
    } else {
        conditionNode3 = 0;
    }
    char takeCoverName[260];
    FormatTextBuffer(takeCoverName, sizeof(takeCoverName), "ConditionalNode - %s", "Take Cover");
    FixedString temporaryName3;
    FUN_141b41fc0(&conditionNode3->name, FUN_141b41d40(&temporaryName3, takeCoverName));
    FUN_141b41e60(&temporaryName3);
    FUN_1410cb9e0(conditionNode3, takeCoverNode);
    TreeBranch takeCoverBranch;
    FUN_1410c95a0(&takeCoverBranch, "Take Cover", takeCoverNode);
    ActorPairExpression waitToStartSearchNodeExpression;
    waitToStartSearchNodeExpression.evaluate = FUN_14123f170;
    ActorPairNode* waitToStartSearchNode;
    if (ActorPairNode* storage = AllocateNode<ActorPairNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d76ac8;
        storage->expression = waitToStartSearchNodeExpression;
        waitToStartSearchNode = storage;
    } else {
        waitToStartSearchNode = 0;
    }
    TargetExpression conditionNode4Expression = { FUN_1410287b0, Target() };
    TargetCondition* conditionNode4;
    if (TargetCondition* storage = AllocateNode<TargetCondition>()) {
        FUN_1410cb900(storage);
        storage->inverted = true;
        storage->dispatch = &DAT_142d77148;
        storage->expression = conditionNode4Expression;
        conditionNode4 = storage;
    } else {
        conditionNode4 = 0;
    }
    char waitToStartSearchName[260];
    FormatTextBuffer(waitToStartSearchName, sizeof(waitToStartSearchName), "ConditionalNode - %s", "Wait to Start Search");
    FixedString temporaryName4;
    FUN_141b41fc0(&conditionNode4->name, FUN_141b41d40(&temporaryName4, waitToStartSearchName));
    FUN_141b41e60(&temporaryName4);
    FUN_1410cb9e0(conditionNode4, waitToStartSearchNode);
    TreeBranch waitToStartSearchBranch;
    FUN_1410c95a0(&waitToStartSearchBranch, "Wait to Start Search", waitToStartSearchNode);
    TreeNode* searchStartSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0acd8;
        searchStartSelectorNode = storage;
    } else {
        searchStartSelectorNode = 0;
    }
    TreeNode* searchSequenceNode2;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ad98;
        searchSequenceNode2 = storage;
    } else {
        searchSequenceNode2 = 0;
    }
    TreeNode* searchContextNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d76a68;
        searchContextNode = storage;
    } else {
        searchContextNode = 0;
    }
    TreeBranch findSearchLocationBranch;
    TreeBranch* findSearchLocationBranchResult = FUN_1410c95a0(&findSearchLocationBranch, "!Find Search Location", findSearchLocationNode);
    TreeBranch clearCoverLocationBranch;
    TreeBranch* clearCoverLocationBranchResult = FUN_1410c95a0(&clearCoverLocationBranch, "!Clear Cover Location", clearCoverLocationNode);
    TreeBranch lookingBranch;
    TreeBranch* lookingBranchResult = FUN_1410c95a0(&lookingBranch, "Looking", lookingNode);
    TreeBranch investigatingDoorBranch;
    TreeBranch* investigatingDoorBranchResult = FUN_1410c95a0(&investigatingDoorBranch, "Investigating Door", investigatingDoorNode);
    TreeBranch* investigatingFromCoverBranchTree = FUN_1410c9430(&investigatingFromCoverBranch, investigatingDoorBranchResult);
    investigatingFromCoverBranchTree = FUN_1410c9430(investigatingFromCoverBranchTree, &investigatingBranch);
    investigatingFromCoverBranchTree = FUN_1410c9430(investigatingFromCoverBranchTree, lookingBranchResult);
    TreeBranch investigateSelectorBranch;
    TreeBranch* investigateSelectorBranchResult = FUN_1410c95a0(&investigateSelectorBranch, "Investigate Selector", investigateSelectorNode);
    TreeBranch* investigateSelectorBranchTree = FUN_1410c94c0(investigateSelectorBranchResult, investigatingFromCoverBranchTree);
    TreeBranch failSearchBranch;
    TreeBranch* failSearchBranchResult = FUN_1410c95a0(&failSearchBranch, "Fail Search", failSearchNode);
    TreeBranch searchIdleBranch;
    TreeBranch* searchIdleBranchResult = FUN_1410c95a0(&searchIdleBranch, "Search Idle", searchIdleNode);
    TreeBranch* searchIdleBranchTree = FUN_1410c9430(searchIdleBranchResult, failSearchBranchResult);
    TreeBranch idleSequenceBranch;
    TreeBranch* idleSequenceBranchResult = FUN_1410c95a0(&idleSequenceBranch, "Idle Sequence", idleSequenceNode);
    TreeBranch* idleSequenceBranchTree = FUN_1410c94c0(idleSequenceBranchResult, searchIdleBranchTree);
    TreeBranch searchCenterBranch;
    TreeBranch* searchCenterBranchResult = FUN_1410c95a0(&searchCenterBranch, "Search Center", searchCenterNode);
    TreeBranch searchWanderBranch;
    TreeBranch* searchWanderBranchResult = FUN_1410c95a0(&searchWanderBranch, "Search Wander", searchWanderNode);
    TreeBranch searchUnimportantLocationBranch;
    TreeBranch* searchUnimportantLocationBranchResult = FUN_1410c95a0(&searchUnimportantLocationBranch, "Search Unimportant Location", searchUnimportantLocationNode);
    TreeBranch searchBranch;
    TreeBranch* searchBranchResult = FUN_1410c95a0(&searchBranch, "Search", searchNode);
    TreeBranch searchLocationBranch;
    TreeBranch* searchLocationBranchResult = FUN_1410c95a0(&searchLocationBranch, "Search Location", searchLocationNode);
    TreeBranch* searchLocationBranchTree = FUN_1410c9430(searchLocationBranchResult, searchBranchResult);
    searchLocationBranchTree = FUN_1410c9430(searchLocationBranchTree, searchUnimportantLocationBranchResult);
    searchLocationBranchTree = FUN_1410c9430(searchLocationBranchTree, searchWanderBranchResult);
    searchLocationBranchTree = FUN_1410c9430(searchLocationBranchTree, searchCenterBranchResult);
    searchLocationBranchTree = FUN_1410c9430(searchLocationBranchTree, idleSequenceBranchTree);
    TreeBranch searchSelectorBranch;
    TreeBranch* searchSelectorBranchResult = FUN_1410c95a0(&searchSelectorBranch, "Search Selector", searchSelectorNode);
    TreeBranch* searchSelectorBranchTree = FUN_1410c94c0(searchSelectorBranchResult, searchLocationBranchTree);
    searchSelectorBranchTree = FUN_1410c9430(searchSelectorBranchTree, investigateSelectorBranchTree);
    searchSelectorBranchTree = FUN_1410c9430(searchSelectorBranchTree, clearCoverLocationBranchResult);
    TreeBranch searchSequenceBranch;
    TreeBranch* searchSequenceBranchResult = FUN_1410c95a0(&searchSequenceBranch, "Search Sequence", searchSequenceNode);
    TreeBranch* searchSequenceBranchTree = FUN_1410c94c0(searchSequenceBranchResult, searchSelectorBranchTree);
    searchSequenceBranchTree = FUN_1410c9430(searchSequenceBranchTree, findSearchLocationBranchResult);
    TreeBranch searchParallelBranch;
    TreeBranch* searchParallelBranchResult = FUN_1410c95a0(&searchParallelBranch, "Search Parallel", searchParallelNode);
    TreeBranch* searchParallelBranchTree = FUN_1410c94c0(searchParallelBranchResult, searchSequenceBranchTree);
    TreeBranch searchRepeatBranch;
    TreeBranch* searchRepeatBranchResult = FUN_1410c95a0(&searchRepeatBranch, "Search Repeat", searchRepeatNode);
    TreeBranch* searchRepeatBranchTree = FUN_1410c94c0(searchRepeatBranchResult, searchParallelBranchTree);
    TreeBranch forceSuccessBranch;
    TreeBranch* forceSuccessBranchResult = FUN_1410c95a0(&forceSuccessBranch, "Force Success", forceSuccessNode);
    TreeBranch* waitToStartSearchBranchTree = FUN_1410c9430(&waitToStartSearchBranch, &takeCoverBranch);
    waitToStartSearchBranchTree = FUN_1410c9430(waitToStartSearchBranchTree, forceSuccessBranchResult);
    TreeBranch searchStartSelectorBranch;
    TreeBranch* searchStartSelectorBranchResult = FUN_1410c95a0(&searchStartSelectorBranch, "Search Start Selector", searchStartSelectorNode);
    TreeBranch* searchStartSelectorBranchTree = FUN_1410c94c0(searchStartSelectorBranchResult, waitToStartSearchBranchTree);
    searchStartSelectorBranchTree = FUN_1410c9430(searchStartSelectorBranchTree, searchRepeatBranchTree);
    TreeBranch searchSequenceBranch2;
    TreeBranch* searchSequenceBranch2Result = FUN_1410c95a0(&searchSequenceBranch2, "Search Sequence", searchSequenceNode2);
    TreeBranch* searchSequenceBranch2Tree = FUN_1410c94c0(searchSequenceBranch2Result, searchStartSelectorBranchTree);
    TreeBranch searchContextBranch;
    TreeBranch* searchContextBranchResult = FUN_1410c95a0(&searchContextBranch, "Search Context", searchContextNode);
    TreeBranch* searchContextBranchTree = FUN_1410c94c0(searchContextBranchResult, searchSequenceBranch2Tree);
    TreeNode* root = FUN_1410c94f0(searchContextBranchTree);
    FUN_1410c96b0(tree, root);
    searchContextBranch.Release();
    searchSequenceBranch2.Release();
    searchStartSelectorBranch.Release();
    waitToStartSearchBranch.Release();
    takeCoverBranch.Release();
    forceSuccessBranch.Release();
    searchRepeatBranch.Release();
    searchParallelBranch.Release();
    searchSequenceBranch.Release();
    searchSelectorBranch.Release();
    searchLocationBranch.Release();
    searchBranch.Release();
    searchUnimportantLocationBranch.Release();
    searchWanderBranch.Release();
    searchCenterBranch.Release();
    idleSequenceBranch.Release();
    searchIdleBranch.Release();
    failSearchBranch.Release();
    investigateSelectorBranch.Release();
    investigatingFromCoverBranch.Release();
    investigatingDoorBranch.Release();
    investigatingBranch.Release();
    lookingBranch.Release();
    clearCoverLocationBranch.Release();
    findSearchLocationBranch.Release();
}
}   // namespace f4m_14119a1f0
