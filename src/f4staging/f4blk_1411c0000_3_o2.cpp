// src/f4staging/f4blk_1411c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1411c3560
namespace f4m_1411c3560 {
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
struct CoverContext;
typedef bool (*BehaviorCallback)(const CoverContext*);
struct GameSetting;
struct PredicateNode : TreeNode { BehaviorCallback predicate; };
struct ConditionNode : PredicateNode { bool inverted; };
struct SettingExpression { float (*evaluate)(GameSetting*); GameSetting* setting; };
struct SettingNode : TreeNode { SettingExpression expression; };
template<class Value> struct ComputedValueNode : TreeNode { TreeNode* child; Value (*evaluate)(const CoverContext*); };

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

extern const char DAT_142d6f528;
extern const char DAT_142d79378;
bool DAT_1411bbbb0(const CoverContext*);
extern const char DAT_142d78c58;
float DAT_141142170(GameSetting*);
extern const char DAT_142d791f8;
extern GameSetting DAT_1437212b8;
float FUN_1411bb150(const CoverContext*);
extern const char DAT_142d79318;
extern const char DAT_142d79198;
float FUN_1411babd0(const CoverContext*);
extern const char DAT_142d790d8;
float FUN_1411bab60(const CoverContext*);
extern const char DAT_142d79018;
extern const char DAT_142d78f58;
extern const char DAT_142d0acd8;
float FUN_1411badf0(const CoverContext*);
extern const char DAT_142d78e98;
float FUN_1411bb010(const CoverContext*);
extern const char DAT_142d78dd8;
float FUN_1411bb1b0(const CoverContext*);
extern const char DAT_142d78d18;
extern const char DAT_142d78b98;
extern const char DAT_142d0d708;
extern const char DAT_142d793d8;
bool FUN_1411bb7a0(const CoverContext*);
extern const char DAT_142d78ad8;
bool FUN_1411bb8b0(const CoverContext*);
extern const char DAT_142d0ad98;

void FUN_1411c3560(BehaviorTree* tree) {
    TreeNode* forceSuccessNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6f528;
        forceSuccessNode = storage;
    } else {
        forceSuccessNode = 0;
    }
    ConditionNode* conditionNode;
    if (ConditionNode* storage = AllocateNode<ConditionNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d79378;
        storage->predicate = DAT_1411bbbb0;
        storage->inverted = true;
        conditionNode = storage;
    } else {
        conditionNode = 0;
    }
    char forceSuccessName[260];
    FormatTextBuffer(forceSuccessName, sizeof(forceSuccessName), "ConditionalNode - %s", "Force Success");
    FixedString temporaryName;
    FUN_141b41fc0(&conditionNode->name, FUN_141b41d40(&temporaryName, forceSuccessName));
    FUN_141b41e60(&temporaryName);
    FUN_1410cb9e0(conditionNode, forceSuccessNode);
    TreeBranch forceSuccessBranch;
    FUN_1410c95a0(&forceSuccessBranch, "Force Success", forceSuccessNode);
    TreeNode* changeDirectionNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d78c58;
        changeDirectionNode = storage;
    } else {
        changeDirectionNode = 0;
    }
    SettingExpression coverDistance = {DAT_141142170, &DAT_1437212b8};
    SettingNode* findCoverNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        FUN_1410cb900(storage);
        storage->expression = coverDistance;
        storage->dispatch = &DAT_142d791f8;
        findCoverNode = storage;
    } else {
        findCoverNode = 0;
    }
    ComputedValueNode<float>* changeCoverNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        FUN_1410cb900(storage);
        storage->child = findCoverNode;
        storage->evaluate = FUN_1411bb150;
        storage->dispatch = &DAT_142d79318;
        changeCoverNode = storage;
    } else {
        changeCoverNode = 0;
    }
    FixedString temporaryName2;
    FUN_141b41fc0(&findCoverNode->name, FUN_141b41d40(&temporaryName2, "Change Cover"));
    FUN_141b41e60(&temporaryName2);
    char changeCoverName[260];
    FormatTextBuffer(changeCoverName, sizeof(changeCoverName), "ValueNode - %s", "Change Cover");
    TreeBranch changeCoverBranch;
    FUN_1410c95a0(&changeCoverBranch, changeCoverName, changeCoverNode);
    TreeNode* changeCoverPositionNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d79198;
        changeCoverPositionNode = storage;
    } else {
        changeCoverPositionNode = 0;
    }
    ComputedValueNode<float>* changeCoverPositionNode2;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        FUN_1410cb900(storage);
        storage->child = changeCoverPositionNode;
        storage->evaluate = FUN_1411babd0;
        storage->dispatch = &DAT_142d79318;
        changeCoverPositionNode2 = storage;
    } else {
        changeCoverPositionNode2 = 0;
    }
    FixedString temporaryName3;
    FUN_141b41fc0(&changeCoverPositionNode->name, FUN_141b41d40(&temporaryName3, "Change Cover Position"));
    FUN_141b41e60(&temporaryName3);
    char changeCoverPositionName[260];
    FormatTextBuffer(changeCoverPositionName, sizeof(changeCoverPositionName), "ValueNode - %s", "Change Cover Position");
    TreeBranch changeCoverPositionBranch;
    FUN_1410c95a0(&changeCoverPositionBranch, changeCoverPositionName, changeCoverPositionNode2);
    TreeNode* changeCoverStanceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d790d8;
        changeCoverStanceNode = storage;
    } else {
        changeCoverStanceNode = 0;
    }
    ComputedValueNode<float>* changeCoverStanceNode2;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        FUN_1410cb900(storage);
        storage->child = changeCoverStanceNode;
        storage->evaluate = FUN_1411bab60;
        storage->dispatch = &DAT_142d79318;
        changeCoverStanceNode2 = storage;
    } else {
        changeCoverStanceNode2 = 0;
    }
    FixedString temporaryName4;
    FUN_141b41fc0(&changeCoverStanceNode->name, FUN_141b41d40(&temporaryName4, "Change Cover Stance"));
    FUN_141b41e60(&temporaryName4);
    char changeCoverStanceName[260];
    FormatTextBuffer(changeCoverStanceName, sizeof(changeCoverStanceName), "ValueNode - %s", "Change Cover Stance");
    TreeBranch changeCoverStanceBranch;
    FUN_1410c95a0(&changeCoverStanceBranch, changeCoverStanceName, changeCoverStanceNode2);
    TreeNode* rushFromCoverNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d79018;
        rushFromCoverNode = storage;
    } else {
        rushFromCoverNode = 0;
    }
    ConditionNode* conditionNode2;
    if (ConditionNode* storage = AllocateNode<ConditionNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d79378;
        storage->predicate = DAT_1411bbbb0;
        storage->inverted = true;
        conditionNode2 = storage;
    } else {
        conditionNode2 = 0;
    }
    char rushFromCoverName[260];
    FormatTextBuffer(rushFromCoverName, sizeof(rushFromCoverName), "ConditionalNode - %s", "Rush From Cover");
    FixedString temporaryName5;
    FUN_141b41fc0(&conditionNode2->name, FUN_141b41d40(&temporaryName5, rushFromCoverName));
    FUN_141b41e60(&temporaryName5);
    FUN_1410cb9e0(conditionNode2, rushFromCoverNode);
    TreeBranch rushFromCoverBranch;
    FUN_1410c95a0(&rushFromCoverBranch, "Rush From Cover", rushFromCoverNode);
    TreeNode* advanceCoverNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d78f58;
        advanceCoverNode = storage;
    } else {
        advanceCoverNode = 0;
    }
    TreeNode* fallbackSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0acd8;
        fallbackSelectorNode = storage;
    } else {
        fallbackSelectorNode = 0;
    }
    ComputedValueNode<float>* advanceRushSelectorNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        FUN_1410cb900(storage);
        storage->child = fallbackSelectorNode;
        storage->evaluate = FUN_1411badf0;
        storage->dispatch = &DAT_142d79318;
        advanceRushSelectorNode = storage;
    } else {
        advanceRushSelectorNode = 0;
    }
    FixedString temporaryName6;
    FUN_141b41fc0(&fallbackSelectorNode->name, FUN_141b41d40(&temporaryName6, "Advance/Rush Selector"));
    FUN_141b41e60(&temporaryName6);
    char advanceRushSelectorName[260];
    FormatTextBuffer(advanceRushSelectorName, sizeof(advanceRushSelectorName), "ValueNode - %s", "Advance/Rush Selector");
    TreeBranch advanceRushSelectorBranch;
    FUN_1410c95a0(&advanceRushSelectorBranch, advanceRushSelectorName, advanceRushSelectorNode);
    TreeNode* coverFlankNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d78e98;
        coverFlankNode = storage;
    } else {
        coverFlankNode = 0;
    }
    ComputedValueNode<float>* flankCoverNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        FUN_1410cb900(storage);
        storage->child = coverFlankNode;
        storage->evaluate = FUN_1411bb010;
        storage->dispatch = &DAT_142d79318;
        flankCoverNode = storage;
    } else {
        flankCoverNode = 0;
    }
    FixedString temporaryName7;
    FUN_141b41fc0(&coverFlankNode->name, FUN_141b41d40(&temporaryName7, "Flank Cover"));
    FUN_141b41e60(&temporaryName7);
    char flankCoverName[260];
    FormatTextBuffer(flankCoverName, sizeof(flankCoverName), "ValueNode - %s", "Flank Cover");
    TreeBranch flankCoverBranch;
    FUN_1410c95a0(&flankCoverBranch, flankCoverName, flankCoverNode);
    TreeNode* coverPairedRushNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d78dd8;
        coverPairedRushNode = storage;
    } else {
        coverPairedRushNode = 0;
    }
    ComputedValueNode<float>* pairedRushNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        FUN_1410cb900(storage);
        storage->child = coverPairedRushNode;
        storage->evaluate = FUN_1411bb1b0;
        storage->dispatch = &DAT_142d79318;
        pairedRushNode = storage;
    } else {
        pairedRushNode = 0;
    }
    FixedString temporaryName8;
    FUN_141b41fc0(&coverPairedRushNode->name, FUN_141b41d40(&temporaryName8, "Paired Rush"));
    FUN_141b41e60(&temporaryName8);
    char pairedRushName[260];
    FormatTextBuffer(pairedRushName, sizeof(pairedRushName), "ValueNode - %s", "Paired Rush");
    TreeBranch pairedRushBranch;
    FUN_1410c95a0(&pairedRushBranch, pairedRushName, pairedRushNode);
    TreeNode* moveInCoverChanceSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d78d18;
        moveInCoverChanceSelectorNode = storage;
    } else {
        moveInCoverChanceSelectorNode = 0;
    }
    TreeNode* moveInCoverSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0acd8;
        moveInCoverSelectorNode = storage;
    } else {
        moveInCoverSelectorNode = 0;
    }
    TreeNode* changeDirectionNode2;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d78c58;
        changeDirectionNode2 = storage;
    } else {
        changeDirectionNode2 = 0;
    }
    TreeNode* ignoreChangeDirectionFailureNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d78b98;
        ignoreChangeDirectionFailureNode = storage;
    } else {
        ignoreChangeDirectionFailureNode = 0;
    }
    TreeNode* childSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0d708;
        childSelectorNode = storage;
    } else {
        childSelectorNode = 0;
    }
    ComputedValueNode<bool>* checkShouldMoveInCoverNode;
    if (ComputedValueNode<bool>* storage = AllocateNode<ComputedValueNode<bool>>()) {
        FUN_1410cb900(storage);
        storage->child = childSelectorNode;
        storage->dispatch = &DAT_142d793d8;
        storage->evaluate = FUN_1411bb7a0;
        checkShouldMoveInCoverNode = storage;
    } else {
        checkShouldMoveInCoverNode = 0;
    }
    FixedString temporaryName9;
    FUN_141b41fc0(&childSelectorNode->name, FUN_141b41d40(&temporaryName9, "Check Should Move In Cover"));
    FUN_141b41e60(&temporaryName9);
    char checkShouldMoveInCoverName[260];
    FormatTextBuffer(checkShouldMoveInCoverName, sizeof(checkShouldMoveInCoverName), "ValueNode - %s", "Check Should Move In Cover");
    TreeBranch checkShouldMoveInCoverBranch;
    FUN_1410c95a0(&checkShouldMoveInCoverBranch, checkShouldMoveInCoverName, checkShouldMoveInCoverNode);
    PredicateNode* updateCoverLocationDataNode;
    if (PredicateNode* storage = AllocateNode<PredicateNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d78ad8;
        storage->predicate = FUN_1411bb8b0;
        updateCoverLocationDataNode = storage;
    } else {
        updateCoverLocationDataNode = 0;
    }
    TreeNode* moveInCoverSequenceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ad98;
        moveInCoverSequenceNode = storage;
    } else {
        moveInCoverSequenceNode = 0;
    }
    TreeBranch changeDirectionBranch;
    TreeBranch* changeDirectionBranchResult = FUN_1410c95a0(&changeDirectionBranch, "Change Direction", changeDirectionNode);
    TreeBranch advanceCoverBranch;
    TreeBranch* advanceCoverBranchResult = FUN_1410c95a0(&advanceCoverBranch, "Advance Cover", advanceCoverNode);
    TreeBranch* advanceCoverBranchTree = FUN_1410c9430(advanceCoverBranchResult, &rushFromCoverBranch);
    TreeBranch* advanceRushSelectorBranchTree = FUN_1410c94c0(&advanceRushSelectorBranch, advanceCoverBranchTree);
    TreeBranch* pairedRushBranchTree = FUN_1410c9430(&pairedRushBranch, &flankCoverBranch);
    pairedRushBranchTree = FUN_1410c9430(pairedRushBranchTree, advanceRushSelectorBranchTree);
    pairedRushBranchTree = FUN_1410c9430(pairedRushBranchTree, &changeCoverStanceBranch);
    pairedRushBranchTree = FUN_1410c9430(pairedRushBranchTree, &changeCoverPositionBranch);
    pairedRushBranchTree = FUN_1410c9430(pairedRushBranchTree, &changeCoverBranch);
    TreeBranch moveInCoverChanceSelectorBranch;
    TreeBranch* moveInCoverChanceSelectorBranchResult = FUN_1410c95a0(&moveInCoverChanceSelectorBranch, "Move In Cover Chance Selector", moveInCoverChanceSelectorNode);
    TreeBranch* moveInCoverChanceSelectorBranchTree = FUN_1410c94c0(moveInCoverChanceSelectorBranchResult, pairedRushBranchTree);
    moveInCoverChanceSelectorBranchTree = FUN_1410c9430(moveInCoverChanceSelectorBranchTree, changeDirectionBranchResult);
    moveInCoverChanceSelectorBranchTree = FUN_1410c9430(moveInCoverChanceSelectorBranchTree, &forceSuccessBranch);
    TreeBranch moveInCoverSelectorBranch;
    TreeBranch* moveInCoverSelectorBranchResult = FUN_1410c95a0(&moveInCoverSelectorBranch, "Move In Cover Selector", moveInCoverSelectorNode);
    TreeBranch* moveInCoverSelectorBranchTree = FUN_1410c94c0(moveInCoverSelectorBranchResult, moveInCoverChanceSelectorBranchTree);
    TreeBranch changeDirectionBranch2;
    TreeBranch* changeDirectionBranch2Result = FUN_1410c95a0(&changeDirectionBranch2, "Change Direction", changeDirectionNode2);
    TreeBranch ignoreChangeDirectionFailureBranch;
    TreeBranch* ignoreChangeDirectionFailureBranchResult = FUN_1410c95a0(&ignoreChangeDirectionFailureBranch, "Ignore Change Direction Failure", ignoreChangeDirectionFailureNode);
    TreeBranch* ignoreChangeDirectionFailureBranchTree = FUN_1410c94c0(ignoreChangeDirectionFailureBranchResult, changeDirectionBranch2Result);
    ignoreChangeDirectionFailureBranchTree = FUN_1410c9430(ignoreChangeDirectionFailureBranchTree, moveInCoverSelectorBranchTree);
    TreeBranch* checkShouldMoveInCoverBranchTree = FUN_1410c94c0(&checkShouldMoveInCoverBranch, ignoreChangeDirectionFailureBranchTree);
    TreeBranch updateCoverLocationDataBranch;
    TreeBranch* updateCoverLocationDataBranchResult = FUN_1410c95a0(&updateCoverLocationDataBranch, "Update Cover Location Data", updateCoverLocationDataNode);
    TreeBranch* updateCoverLocationDataBranchTree = FUN_1410c9430(updateCoverLocationDataBranchResult, checkShouldMoveInCoverBranchTree);
    TreeBranch moveInCoverSequenceBranch;
    TreeBranch* moveInCoverSequenceBranchResult = FUN_1410c95a0(&moveInCoverSequenceBranch, "Move In Cover Sequence", moveInCoverSequenceNode);
    TreeBranch* moveInCoverSequenceBranchTree = FUN_1410c94c0(moveInCoverSequenceBranchResult, updateCoverLocationDataBranchTree);
    TreeNode* root = FUN_1410c94f0(moveInCoverSequenceBranchTree);
    FUN_1410c96b0(tree, root);
    moveInCoverSequenceBranch.Release();
    updateCoverLocationDataBranch.Release();
    checkShouldMoveInCoverBranch.Release();
    ignoreChangeDirectionFailureBranch.Release();
    changeDirectionBranch2.Release();
    moveInCoverSelectorBranch.Release();
    moveInCoverChanceSelectorBranch.Release();
    pairedRushBranch.Release();
    flankCoverBranch.Release();
    advanceRushSelectorBranch.Release();
    advanceCoverBranch.Release();
    rushFromCoverBranch.Release();
    changeCoverStanceBranch.Release();
    changeCoverPositionBranch.Release();
    changeCoverBranch.Release();
    changeDirectionBranch.Release();
    forceSuccessBranch.Release();
}
}   // namespace f4m_1411c3560
