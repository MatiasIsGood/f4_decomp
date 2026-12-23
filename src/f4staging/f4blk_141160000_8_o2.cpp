// src/f4staging/f4blk_141160000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411680f0
namespace f4m_1411680f0 {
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



struct ActorReference { virtual ~ActorReference(); };
struct ActorState { virtual ~ActorState(); };
struct Actor : ActorReference, ActorState { bool FUN_140e00ee0() const; };
struct ActorCondition { bool (Actor::*test)() const; };
struct IdleNode : TreeNode { float duration; };
struct ConditionalNode : TreeNode { ActorCondition condition; bool enabled; };
struct Attacker {};
struct Target {};
struct ActorChance { float (*evaluate)(Actor*); Attacker attacker; };
struct PairChance { float (*evaluate)(Actor*,Actor*); Attacker attacker; Target target; };
template <class Chance> struct RandomExpression { bool (*test)(float); Chance chance; };
template <class Chance> struct RandomNode : TreeNode { RandomExpression<Chance> condition; bool enabled; };
struct EquipContext;
struct InventoryItem;
struct MeleeContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); int attackType; };
const InventoryItem* FUN_14088d8b0(EquipContext*);
float FUN_14123dfc0(Actor*,Actor*);
float FUN_14123e230(Actor*);
float FUN_14123e340(Actor*);
bool FUN_14087a320(float);
extern float DAT_14371d678, DAT_14371d660;
extern const char DAT_142d0b948;
extern const char DAT_142d6f648;
extern const char DAT_142d71a98;
extern const char DAT_142d0de88;
extern const char DAT_142d719d8;
extern const char DAT_142d698b8;
extern const char DAT_142d71918;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d71858;

void FUN_1411680f0(BehaviorTree* tree)
{
    float quickDuration = DAT_14371d678;
    float idleDuration = DAT_14371d660;
    ActorCondition condition = { &Actor::FUN_140e00ee0 };
    IdleNode* quickIdle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = quickDuration;
        quickIdle = storage;
    } else {
        quickIdle = 0;
    }
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = idleDuration;
        idle = storage;
    } else {
        idle = 0;
    }
    ConditionalNode* idleCondition;
    if (ConditionalNode* storage = AllocateNode<ConditionalNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6f648;
        storage->condition = condition;
        storage->enabled = true;
        idleCondition = storage;
    } else {
        idleCondition = 0;
    }
    char idleConditionLabel[260];
    FormatTextBuffer(idleConditionLabel, sizeof(idleConditionLabel), "ConditionalNode - %s", "Attack Idle");
    FixedString idleConditionText;
    FUN_141b41fc0(&idleCondition->name, FUN_141b41d40(&idleConditionText, idleConditionLabel));
    FUN_141b41e60(&idleConditionText);
    FUN_1410cb9e0(idleCondition, idle);
    TreeBranch idleBranch;
    FUN_1410c95a0(&idleBranch, "Attack Idle", idle);
    TreeNode* retarget;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d71a98;
        retarget = storage;
    } else {
        retarget = 0;
    }
    ActorChance retargetChanceInput;
    retargetChanceInput.evaluate = FUN_14123e230;
    RandomExpression<ActorChance> retargetChanceTest = { FUN_14087a320, retargetChanceInput };
    RandomNode<ActorChance>* retargetChance;
    if (RandomNode<ActorChance>* storage = AllocateNode<RandomNode<ActorChance>>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0de88;
        storage->condition = retargetChanceTest;
        storage->enabled = true;
        retargetChance = storage;
    } else {
        retargetChance = 0;
    }
    char retargetChanceLabel[260];
    FormatTextBuffer(retargetChanceLabel, sizeof(retargetChanceLabel), "RandomNode - %s", "RetargetAttack");
    FixedString retargetChanceText;
    FUN_141b41fc0(&retargetChance->name, FUN_141b41d40(&retargetChanceText, retargetChanceLabel));
    FUN_141b41e60(&retargetChanceText);
    FUN_1410cb9e0(retargetChance, retarget);
    TreeBranch retargetBranch;
    FUN_1410c95a0(&retargetBranch, "RetargetAttack", retarget);
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d719d8;
        attack = storage;
    } else {
        attack = 0;
    }
    PairChance attackChanceInput;
    attackChanceInput.evaluate = FUN_14123dfc0;
    RandomExpression<PairChance> attackChanceTest = { FUN_14087a320, attackChanceInput };
    RandomNode<PairChance>* attackChance;
    if (RandomNode<PairChance>* storage = AllocateNode<RandomNode<PairChance>>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d698b8;
        storage->condition = attackChanceTest;
        storage->enabled = true;
        attackChance = storage;
    } else {
        attackChance = 0;
    }
    char attackChanceLabel[260];
    FormatTextBuffer(attackChanceLabel, sizeof(attackChanceLabel), "RandomNode - %s", "Attack");
    FixedString attackChanceText;
    FUN_141b41fc0(&attackChance->name, FUN_141b41d40(&attackChanceText, attackChanceLabel));
    FUN_141b41e60(&attackChanceText);
    FUN_1410cb9e0(attackChance, attack);
    TreeBranch attackBranch;
    FUN_1410c95a0(&attackBranch, "Attack", attack);
    TreeNode* special;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d71918;
        special = storage;
    } else {
        special = 0;
    }
    ActorChance specialChanceInput;
    specialChanceInput.evaluate = FUN_14123e340;
    RandomExpression<ActorChance> specialChanceTest = { FUN_14087a320, specialChanceInput };
    RandomNode<ActorChance>* specialChance;
    if (RandomNode<ActorChance>* storage = AllocateNode<RandomNode<ActorChance>>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0de88;
        storage->condition = specialChanceTest;
        storage->enabled = true;
        specialChance = storage;
    } else {
        specialChance = 0;
    }
    char specialChanceLabel[260];
    FormatTextBuffer(specialChanceLabel, sizeof(specialChanceLabel), "RandomNode - %s", "Special Attack");
    {
        FixedString specialChanceText;
        FUN_141b41fc0(&specialChance->name, FUN_141b41d40(&specialChanceText, specialChanceLabel));
        FUN_141b41e60(&specialChanceText);
    }
    FUN_1410cb9e0(specialChance, special);
    TreeBranch specialBranch;
    FUN_1410c95a0(&specialBranch, "Special Attack", special);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0acd8;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ac18;
        repeat = storage;
    } else {
        repeat = 0;
    }
    MeleeContextNode* context;
    if (MeleeContextNode* storage = AllocateNode<MeleeContextNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d71858;
        storage->item = FUN_14088d8b0;
        storage->attackType = 0;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch quickIdleBranch;
    TreeBranch* quickIdleBranchResult = FUN_1410c95a0(&quickIdleBranch, "Attack Idle Quick", quickIdle);
    TreeBranch* specialBranchChildren = FUN_1410c9430(&specialBranch, &attackBranch);
    specialBranchChildren = FUN_1410c9430(specialBranchChildren, &retargetBranch);
    specialBranchChildren = FUN_1410c9430(specialBranchChildren, &idleBranch);
    specialBranchChildren = FUN_1410c9430(specialBranchChildren, quickIdleBranchResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorBranchResult = FUN_1410c95a0(&selectorBranch, "Attack Selector", selector);
    TreeBranch* selectorBranchChildren = FUN_1410c94c0(selectorBranchResult, specialBranchChildren);
    TreeBranch repeatBranch;
    TreeBranch* repeatBranchResult = FUN_1410c95a0(&repeatBranch, "Attack Repeat", repeat);
    TreeBranch* repeatBranchChildren = FUN_1410c94c0(repeatBranchResult, selectorBranchChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchResult = FUN_1410c95a0(&contextBranch, "Melee Context", context);
    TreeBranch* contextBranchChildren = FUN_1410c94c0(contextBranchResult, repeatBranchChildren);
    TreeNode* root = FUN_1410c94f0(contextBranchChildren);
    FUN_1410c96b0(tree, root);
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    specialBranch.Release();
    attackBranch.Release();
    retargetBranch.Release();
    idleBranch.Release();
    quickIdleBranch.Release();
}
}   // namespace f4m_1411680f0

// @f4 0x1411689a0
namespace f4m_1411689a0 {
struct Node_1411689a0
{
    char pad00[0x20];
    Node_1411689a0** children;        // 0x20
    char pad28[8];
    uint32_t count;                   // 0x30
    char pad34[4];
    uint8_t flags;                    // 0x38
    char pad39[7];
    void* leaf;                       // 0x40

    Node_1411689a0* const* Items() const { return children; }
    Node_1411689a0* At(uint32_t i) const { Node_1411689a0** d = children; return d[i]; }
};

struct Evaluator_1411689a0
{
    bool FUN_1411689a0(Node_1411689a0* node);
};

bool FUN_140df7870(Evaluator_1411689a0* self, void* leaf);

bool Evaluator_1411689a0::FUN_1411689a0(Node_1411689a0* node)
{
    bool result = false;
    if (node->count != 0)
    {
        if (node->flags & 1)
        {
            for (uint32_t i = 0; i < node->count && !result; ++i)
                result = FUN_1411689a0(node->At(i));
        }
        else
        {
            result = true;
            for (uint32_t i = 0; i < node->count && result; ++i)
                result = FUN_1411689a0(node->At(i));
        }
    }
    else if (node->leaf)
    {
        return FUN_140df7870(this, node->leaf);
    }
    return result;
}
}   // namespace f4m_1411689a0

// @f4 0x141168a70
namespace f4m_141168a70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x1c];
    unsigned int m28; // +0x28
    int8_t pad2c[0x24];
    void* m50; // +0x50
};

struct Object3
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    uint32_t m30; // +0x30
    uint8_t pad34[0x2c];
    int m60; // +0x60
};

struct Object5
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object6
{
    int m0; // +0x0
};


Object6* FUN_1403fe540(void*, void*, void*);
void FUN_141169130(void*, void*);

int FUN_141168a70(Object3* apArg1, void* apArg2, Object* apArg3)
{
    int8_t tmp;
    void* tmp2;
    void* tmp3;
    if ((((unsigned int)apArg3->m0->m28 >> 1) & 1) == (apArg1->m0->m30 == 1))
    {
        if (apArg3->m0->m50)
        {
            int value = apArg1->m0->m60;
            auto t1 = apArg3->m0->m50;
            auto t2 = apArg1->m8->m8;
            Object6* result = (Object6*)(FUN_1403fe540(t2, &tmp, t1));
            if (result->m0 != value)
            {
                return 1;
            }
        }
        void* value4;
        value4 = apArg3->m0;
        if (apArg3->m0 != 0)
        {
            void* __restrict value3 = apArg3->m0;
            _InterlockedIncrement((long*)&apArg3->m0->m8);
            value4 = value3;
        }
        void* value5 = apArg1->m0;
        tmp2 = value4;
        FUN_141169130(value5, &tmp2);
        if (((1 & (uint8_t)(apArg3->m0->m28 >> 3))) != 0)
        {
            void* value9 = apArg3->m0;
            if (apArg3->m0 != 0)
            {
                void* value8 = apArg3->m0;
                _InterlockedIncrement((long*)&apArg3->m0->m8);
                value9 = value8;
            }
            tmp3 = value9;
            FUN_141169130(&apArg1->m0->m18, &tmp3);
        }
    }
    return 1;
}
}   // namespace f4m_141168a70

// @f4 0x141168b30
namespace f4m_141168b30 {
// An object that holds a handle-like value at +0x18 (its earlier fields are not known here).
struct HandleOwner_141168b30
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_handle;  // 18

	bool FUN_141168b30(void* const& a_handle) const;
};

// Whether the value held at +0x18 equals the one passed by reference.
bool HandleOwner_141168b30::FUN_141168b30(void* const& a_handle) const
{
	return m_handle == a_handle;
}
}   // namespace f4m_141168b30

// @f4 0x141168b50
namespace f4m_141168b50 {
// Compares the 64-bit value at the given address with a candidate value.
bool FUN_141168b50(const void* unused, const uint64_t* value, uint64_t candidate)
{
    return *value == candidate;
}
}   // namespace f4m_141168b50

// @f4 0x141168b60
namespace f4m_141168b60 {
struct UnkObject_141168b60 {
    uint64_t unk00;
};

// Compares the object's 64-bit value with a candidate.
bool FUN_141168b60(UnkObject_141168b60* obj, uint64_t candidate)
{
    return obj->unk00 == candidate;
}
}   // namespace f4m_141168b60

// @f4 0x141168b70
namespace f4m_141168b70 {
void FUN_141168b60();

// Returns the callback.
void (*FUN_141168b70())()
{
    return FUN_141168b60;
}
}   // namespace f4m_141168b70

// @f4 0x141168b80
namespace f4m_141168b80 {
struct FUN_141168b80_Node
{
    uint8_t unk00[0x10];
    void*   key; // 0x10
};

// Reasoned: a predicate: whether the node has the key (the predicate object is not used).
struct FUN_141168b80_Match
{
    bool FUN_141168b80(FUN_141168b80_Node* const* node, void* const* key) const;
};

bool FUN_141168b80_Match::FUN_141168b80(FUN_141168b80_Node* const* node, void* const* key) const
{
    return (*node)->key == *key;
}
}   // namespace f4m_141168b80

// @f4 0x141168ba0
namespace f4m_141168ba0 {
struct FUN_141168ba0_Node
{
    uint8_t unk00[0x10];
    void*   key; // 0x10
};

// Reasoned: whether the node held here has the key.
struct FUN_141168ba0_Ref
{
    FUN_141168ba0_Node* node;
    bool FUN_141168ba0(void* const* key) const;
};

bool FUN_141168ba0_Ref::FUN_141168ba0(void* const* key) const
{
    return node->key == *key;
}
}   // namespace f4m_141168ba0

// @f4 0x141168bc0
namespace f4m_141168bc0 {
// A global singleton instance.
extern char DAT_141168ba0[];

// Returns the global instance at DAT_141168ba0.
void* FUN_141168bc0()
{
    return DAT_141168ba0;
}
}   // namespace f4m_141168bc0

// @f4 0x141168bd0
namespace f4m_141168bd0 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* FUN_141168bd0(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_141168bd0

// @f4 0x141168bf0
namespace f4m_141168bf0 {
// src: PC_PDB_2019 0x141168bf0

class Actor {
public:
    bool CanMeleeAttack() const;
};
class CombatGroup {
public:
    bool GetTargetKnown(Actor* apTarget) const;
};
class CombatController {
public:
    void SetTarget(Actor* apTarget);
};
class CombatDialogueManager {
public:
    bool StartDialogue(CombatController* controller, int a3, int a4, bool a5, float a6) const;
};
class AttackFlags {
public:
    uint8_t pad28[0x28];
    uint32_t uiFlags;
    bool QB2() const { return (uiFlags >> 2) & 1; }
    bool QB3() const { return (uiFlags >> 3) & 1; }
};
class CombatAttackData {
public:
    AttackFlags* pData;
};
class CombatBehaviorContextMelee {
public:
    const CombatAttackData* StartAttack(Actor& a, Actor& b);
};

extern CombatDialogueManager* DAT_145a5c978;
extern float DAT_142c4b1f0;
extern float DAT_142c4b1f4;
extern float DAT_14371d528;
extern float DAT_145ac7a08;

struct AttackerHolder {
    uint8_t pad8[8];
    Actor* attacker;
};
struct AttackHolder {
    uint8_t pad8[8];
    const CombatAttackData* attackData;
    float field10;
    float field14;
};
struct ControllerHolder {
    uint8_t pad68[0x68];
    CombatController* controller;
};
struct PoolEntry {
    uint64_t pad0;
    uint32_t id;
    uint32_t pad12;
};
struct Pool {
    uint64_t base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    union {
        PoolEntry* ptr;
        PoolEntry inlineBuf[1];
    };
};
struct BigObject {
    uint8_t pad128[0x128];
    Pool* pool;
    uint32_t index130;
    uint32_t pad134;
    uint8_t pad138[0x20];
    ControllerHolder* holder158;
};


extern __declspec(thread) BigObject* DAT_146a8c8f0;

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda_6c9e92a3ac8059111caa1eac5ddce15f {
    BSContainer::ForEachResult operator()(Actor* apTarget) const;
    AttackerHolder* field0;
    CombatGroup** field8;
    AttackHolder* field10;
};

BSContainer::ForEachResult Lambda_6c9e92a3ac8059111caa1eac5ddce15f::operator()(Actor* apTarget) const {
    bool result = false;
    Actor* pactor = field0->attacker;
    if (pactor->CanMeleeAttack()) {
        if ((*field8)->GetTargetKnown(apTarget)) {
            Actor* attacker = field0->attacker;
            Pool* pool = DAT_146a8c8f0->pool;
            PoolEntry* data = (pool->flags & 0x80000000) ? pool->inlineBuf : pool->ptr;
            uint32_t id = data[DAT_146a8c8f0->index130].id;
            CombatBehaviorContextMelee* ctx = reinterpret_cast<CombatBehaviorContextMelee*>(pool->base + id);
            field10->attackData = ctx->StartAttack(*attacker, *apTarget);
            if (field10->attackData != nullptr) {
                DAT_146a8c8f0->holder158->controller->SetTarget(apTarget);
                DAT_145a5c978->StartDialogue(
                    DAT_146a8c8f0->holder158->controller,
                    3,
                    field10->attackData->pData->QB2() ? 26 : 25,
                    result,
                    DAT_142c4b1f0);
                AttackHolder* pholder = field10;
                const float fdelay = pholder->attackData->pData->QB3() ? DAT_14371d528 : DAT_142c4b1f4;
                const float fvalue = DAT_145ac7a08;
                pholder->field14 = fdelay;
                pholder->field10 = fvalue;
            }
        }
    }
    return field10->attackData == nullptr ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141168bf0

// @f4 0x141168d90
namespace f4m_141168d90 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141168d90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141168d90

// @f4 0x141168e10
namespace f4m_141168e10 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141168e10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141168e10

// @f4 0x141168ea0
namespace f4m_141168ea0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141168ea0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141168ea0

// @f4 0x141168ec0
namespace f4m_141168ec0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141168ec0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141168ec0

// @f4 0x141168f10
namespace f4m_141168f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141168f10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141168f10

// @f4 0x141168f60
namespace f4m_141168f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141168f60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141168f60
