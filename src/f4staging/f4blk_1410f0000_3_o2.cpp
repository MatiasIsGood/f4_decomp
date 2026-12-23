// src/f4staging/f4blk_1410f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1410f31f0
namespace f4m_1410f31f0 {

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
TreeNode* FUN_1410cb900(TreeNode*);
TreeBranch* FUN_1410c95a0(TreeBranch*, const char*, TreeNode*);
TreeBranch* FUN_1410c9430(TreeBranch*, TreeBranch*);
TreeBranch* FUN_1410c94c0(TreeBranch*, TreeBranch*);
TreeNode* FUN_1410c94f0(TreeBranch*);
void FUN_1410cb9e0(TreeNode*, TreeNode*);
void FUN_1410c96b0(BehaviorTree*, TreeNode*);
FixedString* FUN_141b41d40(FixedString*, const char*);
FixedString* FUN_141b41fc0(FixedString*, FixedString*);
void FUN_141b41e60(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(T), 0, false));
}


extern const char DAT_142d0b948;
extern const char DAT_142d697f8;
extern const char DAT_142d0de88;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d69738;
extern const char DAT_142d695b8;
extern const char DAT_142d698b8;
extern const char DAT_142d69678;
extern const char DAT_142d694f8;
extern const char DAT_142d0d708;
extern const char DAT_142d69858;
extern const char DAT_142d69438;

class Actor;
struct EquipContext;
struct InventoryItem;
struct BlockContext;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(Actor*); Attacker subject; };
struct RandomExpression { bool (*test)(float); ChanceExpression chance; };
struct Target {};
struct ActorPair { Attacker attacker; Target target; };
struct PairChanceExpression { float (*evaluate)(Actor*, Actor*); ActorPair subjects; };
struct PairRandomExpression { bool (*test)(float); PairChanceExpression chance; };
struct PairRandomNode : TreeNode { PairRandomExpression expression; bool enabled; };
struct RandomNode : TreeNode { RandomExpression expression; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ValueNode : TreeNode { TreeNode* child; bool (*select)(BlockContext*); };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); unsigned attackType; };
bool FUN_14087a320(float);
const InventoryItem* FUN_14088d8b0(EquipContext*);
bool DAT_1410f1ae0(BlockContext*);
float FUN_14123e780(Actor*);
float FUN_14123e3f0(Actor*);
float FUN_14123e600(Actor*,Actor*);
float FUN_14123e420(Actor*);
float FUN_14123e660(Actor*,Actor*);
float FUN_14123e370(Actor*);

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
};
template<class F, class A> class CombatBehaviorFunc1 {
public:
    F evaluate;
    A argument;
};
template<class F> class CombatBehaviorExpression {
public:
    F function;
};
typedef CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker>> Chance;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), Chance>> Predicate;
class BehaviorNode {
public:
    virtual ~BehaviorNode();
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
template<class E> class CombatBehaviorTreeConditionalNode : public BehaviorNode {
public:
    CombatBehaviorTreeConditionalNode(const E& value) : expression(value), enabled(true) {}
    E expression;
    bool enabled;
};
typedef CombatBehaviorTreeConditionalNode<Predicate> ParryCondition;

inline ParryCondition* MakeParryCondition(const Predicate& predicate) {
    ParryCondition* node;
    if (ParryCondition* storage = AllocateNode<ParryCondition>()) {
        FUN_1410cb900(reinterpret_cast<TreeNode*>(storage));
        node = new (storage) ParryCondition(predicate);
    } else {
        node = nullptr;
    }
    return node;
}
// src: branch names identify the parry and block behavior tree.
void BuildBlockBehaviorTree(BehaviorTree* tree) {
    IdleNode* parryIdle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0b948;
        storage->duration=0.1f;
        parryIdle=storage;
    } else {
        parryIdle=0;
    }
    TreeNode* parry;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d697f8;
        parry=storage;
    } else {
        parry=0;
    }
    Chance randomParryChance;
    randomParryChance.function.evaluate = FUN_14123e780;
    Predicate randomParryPredicate;
    randomParryPredicate.function.argument = randomParryChance;
    randomParryPredicate.function.evaluate = FUN_14087a320;
    ParryCondition* randomParry = MakeParryCondition(randomParryPredicate);
    char randomParryLabel[260];
    FormatTextBuffer(randomParryLabel,sizeof(randomParryLabel),"RandomNode - %s","Parry");
    FixedString randomParryName;
    FUN_141b41fc0(&randomParry->name,FUN_141b41d40(&randomParryName,randomParryLabel));
    FUN_141b41e60(&randomParryName);
    FUN_1410cb9e0(reinterpret_cast<TreeNode*>(randomParry), parry);
    TreeBranch parryBranch;
    FUN_1410c95a0(&parryBranch,"Parry",parry);
    TreeNode* parrySelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0acd8;
        parrySelector=storage;
    } else {
        parrySelector=0;
    }
    TreeNode* parryRepeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ac18;
        parryRepeat=storage;
    } else {
        parryRepeat=0;
    }
    IdleNode* blockIdle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0b948;
        storage->duration=0.25f;
        blockIdle=storage;
    } else {
        blockIdle=0;
    }
    TreeNode* threat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d69738;
        threat=storage;
    } else {
        threat=0;
    }
    ChanceExpression randomThreatChance;
    randomThreatChance.evaluate=FUN_14123e3f0;
    RandomExpression randomThreatPredicate={FUN_14087a320,randomThreatChance};
    RandomNode* randomThreat;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomThreatPredicate;
        storage->enabled=true;
        randomThreat=storage;
    } else {
        randomThreat=0;
    }
    char randomThreatLabel[260];
    FormatTextBuffer(randomThreatLabel,sizeof(randomThreatLabel),"RandomNode - %s","Block Threat");
    FixedString randomThreatName;
    FUN_141b41fc0(&randomThreat->name,FUN_141b41d40(&randomThreatName,randomThreatLabel));
    FUN_141b41e60(&randomThreatName);
    FUN_1410cb9e0(randomThreat,threat);
    TreeBranch threatBranch;
    FUN_1410c95a0(&threatBranch,"Block Threat",threat);
    TreeNode* bash;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d695b8;
        bash=storage;
    } else {
        bash=0;
    }
    PairChanceExpression randomBashChance;
    randomBashChance.evaluate=FUN_14123e600;
    PairRandomExpression randomBashPredicate={FUN_14087a320,randomBashChance};
    PairRandomNode* randomBash;
    if (PairRandomNode* storage=AllocateNode<PairRandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d698b8;
        storage->expression=randomBashPredicate;
        storage->enabled=true;
        randomBash=storage;
    } else {
        randomBash=0;
    }
    char randomBashLabel[260];
    FormatTextBuffer(randomBashLabel,sizeof(randomBashLabel),"RandomNode - %s","Bash");
    FixedString randomBashName;
    FUN_141b41fc0(&randomBash->name,FUN_141b41d40(&randomBashName,randomBashLabel));
    FUN_141b41e60(&randomBashName);
    FUN_1410cb9e0(randomBash,bash);
    TreeBranch bashBranch;
    FUN_1410c95a0(&bashBranch,"Bash",bash);
    TreeNode* block;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d69678;
        block=storage;
    } else {
        block=0;
    }
    ChanceExpression randomBlockChance;
    randomBlockChance.evaluate=FUN_14123e420;
    RandomExpression randomBlockPredicate={FUN_14087a320,randomBlockChance};
    RandomNode* randomBlock;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomBlockPredicate;
        storage->enabled=true;
        randomBlock=storage;
    } else {
        randomBlock=0;
    }
    char randomBlockLabel[260];
    FormatTextBuffer(randomBlockLabel,sizeof(randomBlockLabel),"RandomNode - %s","Block");
    FixedString randomBlockName;
    FUN_141b41fc0(&randomBlock->name,FUN_141b41d40(&randomBlockName,randomBlockLabel));
    FUN_141b41e60(&randomBlockName);
    FUN_1410cb9e0(randomBlock,block);
    TreeBranch blockBranch;
    FUN_1410c95a0(&blockBranch,"Block",block);
    TreeNode* offensive;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d695b8;
        offensive=storage;
    } else {
        offensive=0;
    }
    PairChanceExpression randomOffensiveChance;
    randomOffensiveChance.evaluate=FUN_14123e660;
    PairRandomExpression randomOffensivePredicate={FUN_14087a320,randomOffensiveChance};
    PairRandomNode* randomOffensive;
    if (PairRandomNode* storage=AllocateNode<PairRandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d698b8;
        storage->expression=randomOffensivePredicate;
        storage->enabled=true;
        randomOffensive=storage;
    } else {
        randomOffensive=0;
    }
    char randomOffensiveLabel[260];
    FormatTextBuffer(randomOffensiveLabel,sizeof(randomOffensiveLabel),"RandomNode - %s","Offensive Bash");
    FixedString randomOffensiveName;
    FUN_141b41fc0(&randomOffensive->name,FUN_141b41d40(&randomOffensiveName,randomOffensiveLabel));
    FUN_141b41e60(&randomOffensiveName);
    FUN_1410cb9e0(randomOffensive,offensive);
    TreeBranch offensiveBranch;
    FUN_1410c95a0(&offensiveBranch,"Offensive Bash",offensive);
    TreeNode* defensive;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d695b8;
        defensive=storage;
    } else {
        defensive=0;
    }
    PairChanceExpression randomDefensiveChance;
    randomDefensiveChance.evaluate=FUN_14123e600;
    PairRandomExpression randomDefensivePredicate={FUN_14087a320,randomDefensiveChance};
    PairRandomNode* randomDefensive;
    if (PairRandomNode* storage=AllocateNode<PairRandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d698b8;
        storage->expression=randomDefensivePredicate;
        storage->enabled=true;
        randomDefensive=storage;
    } else {
        randomDefensive=0;
    }
    char randomDefensiveLabel[260];
    FormatTextBuffer(randomDefensiveLabel,sizeof(randomDefensiveLabel),"RandomNode - %s","Bash");
    FixedString randomDefensiveName;
    FUN_141b41fc0(&randomDefensive->name,FUN_141b41d40(&randomDefensiveName,randomDefensiveLabel));
    FUN_141b41e60(&randomDefensiveName);
    FUN_1410cb9e0(randomDefensive,defensive);
    TreeBranch defensiveBranch;
    FUN_1410c95a0(&defensiveBranch,"Bash",defensive);
    TreeNode* attack;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d694f8;
        attack=storage;
    } else {
        attack=0;
    }
    ChanceExpression randomAttackChance;
    randomAttackChance.evaluate=FUN_14123e370;
    RandomExpression randomAttackPredicate={FUN_14087a320,randomAttackChance};
    RandomNode* randomAttack;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomAttackPredicate;
        storage->enabled=true;
        randomAttack=storage;
    } else {
        randomAttack=0;
    }
    char randomAttackLabel[260];
    FormatTextBuffer(randomAttackLabel,sizeof(randomAttackLabel),"RandomNode - %s","Block Attack");
    FixedString randomAttackName;
    FUN_141b41fc0(&randomAttack->name,FUN_141b41d40(&randomAttackName,randomAttackLabel));
    FUN_141b41e60(&randomAttackName);
    FUN_1410cb9e0(randomAttack,attack);
    TreeBranch attackBranch;
    FUN_1410c95a0(&attackBranch,"Block Attack",attack);
    TreeNode* blockSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0acd8;
        blockSelector=storage;
    } else {
        blockSelector=0;
    }
    TreeNode* blockRepeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ac18;
        blockRepeat=storage;
    } else {
        blockRepeat=0;
    }
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d708;
        selector=storage;
    } else {
        selector=0;
    }
    ValueNode* mode;
    if (ValueNode* storage=AllocateNode<ValueNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d69858;
        storage->child=selector;
        storage->select=DAT_1410f1ae0;
        mode=storage;
    } else {
        mode=0;
    }
    FixedString modeName;
    FUN_141b41fc0(&selector->name,FUN_141b41d40(&modeName,"Block/Parry Selector"));
    FUN_141b41e60(&modeName);
    char modeLabel[260];
    FormatTextBuffer(modeLabel,sizeof(modeLabel),"ValueNode - %s","Block/Parry Selector");
    TreeBranch modeBranch;
    FUN_1410c95a0(&modeBranch,modeLabel,mode);
    ContextNode* context;
    if (ContextNode* storage=AllocateNode<ContextNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d69438;
        storage->item=FUN_14088d8b0;
        storage->attackType=1;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch parryIdleBranch;
    TreeBranch* parryIdleBranchLink=FUN_1410c95a0(&parryIdleBranch,"Parry Idle",parryIdle);
    TreeBranch* parryChildren=FUN_1410c9430(&parryBranch,parryIdleBranchLink);
    TreeBranch parrySelectorBranch;
    TreeBranch* parrySelectorBranchLink=FUN_1410c95a0(&parrySelectorBranch,"Parry Selector",parrySelector);
    TreeBranch* parrySelectorChildren=FUN_1410c94c0(parrySelectorBranchLink,parryChildren);
    TreeBranch parryRepeatBranch;
    TreeBranch* parryRepeatBranchLink=FUN_1410c95a0(&parryRepeatBranch,"Parry Repeat",parryRepeat);
    TreeBranch* parryRepeatChildren=FUN_1410c94c0(parryRepeatBranchLink,parrySelectorChildren);
    TreeBranch blockIdleBranch;
    TreeBranch* blockIdleBranchLink=FUN_1410c95a0(&blockIdleBranch,"Block Idle",blockIdle);
    TreeBranch* blockChildren=FUN_1410c94c0(&blockBranch,&bashBranch);
    TreeBranch* attackChildren=FUN_1410c94c0(&attackBranch,&defensiveBranch);
    attackChildren=FUN_1410c9430(attackChildren,&offensiveBranch);
    attackChildren=FUN_1410c9430(attackChildren,blockChildren);
    attackChildren=FUN_1410c9430(attackChildren,&threatBranch);
    attackChildren=FUN_1410c9430(attackChildren,blockIdleBranchLink);
    TreeBranch blockSelectorBranch;
    TreeBranch* blockSelectorBranchLink=FUN_1410c95a0(&blockSelectorBranch,"Block Selector",blockSelector);
    TreeBranch* blockSelectorChildren=FUN_1410c94c0(blockSelectorBranchLink,attackChildren);
    TreeBranch blockRepeatBranch;
    TreeBranch* blockRepeatBranchLink=FUN_1410c95a0(&blockRepeatBranch,"Block Repeat",blockRepeat);
    TreeBranch* blockRepeatChildren=FUN_1410c94c0(blockRepeatBranchLink,blockSelectorChildren);
    blockRepeatChildren=FUN_1410c9430(blockRepeatChildren,parryRepeatChildren);
    TreeBranch* modeChildren=FUN_1410c94c0(&modeBranch,blockRepeatChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=FUN_1410c95a0(&contextBranch,"Block Context",context);
    TreeBranch* contextChildren=FUN_1410c94c0(contextBranchLink,modeChildren);
    FUN_1410c96b0(tree,FUN_1410c94f0(contextChildren));
    contextBranch.Release();
    modeBranch.Release();
    blockRepeatBranch.Release();
    blockSelectorBranch.Release();
    attackBranch.Release();
    defensiveBranch.Release();
    offensiveBranch.Release();
    blockBranch.Release();
    bashBranch.Release();
    threatBranch.Release();
    blockIdleBranch.Release();
    parryRepeatBranch.Release();
    parrySelectorBranch.Release();
    parryBranch.Release();
    parryIdleBranch.Release();
}

}   // namespace f4m_1410f31f0
