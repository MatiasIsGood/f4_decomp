// src/f4staging/f4blk_140880000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140888760
namespace f4m_140888760 {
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


extern const char DAT_142d0b948;
extern const char DAT_142d0d1d8;
extern const char DAT_142d0d118;
extern const char DAT_142d0d058;
extern const char DAT_142d0d298;
extern const char DAT_142d0d238;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d0cf98;

class Actor;
struct BehaviorContext { virtual ~BehaviorContext(); };
struct GrenadeState { virtual ~GrenadeState(); };
struct GrenadeContext : BehaviorContext, GrenadeState { float FUN_140887680() const; };
class EquipContext;
struct InventoryItem;
struct Attacker {};
struct ChanceExpression { float (GrenadeContext::*evaluate)() const; };
struct RandomExpression { bool (*test)(float); ChanceExpression chance; };
struct AdvanceExpression { bool (*test)(Actor*); Attacker subject; };
struct AdvanceNode : TreeNode { AdvanceExpression expression; bool enabled; };
struct RandomNode : TreeNode { RandomExpression expression; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool DAT_140888720(Actor*);
bool FUN_14087a320(float);

const InventoryItem* FUN_14088d8b0(EquipContext*);

void FUN_140888760(BehaviorTree* tree) {
    ChanceExpression chance = { &GrenadeContext::FUN_140887680 };
    Attacker attacker;
    IdleNode* idle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0b948;
        storage->duration=0.5f;
        idle=storage;
    } else {
        idle=0;
    }
    TreeNode* group;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d1d8;
        group=storage;
    } else {
        group=0;
    }
    TreeNode* flush;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d118;
        flush=storage;
    } else {
        flush=0;
    }
    TreeNode* advanceThrow;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d058;
        advanceThrow=storage;
    } else {
        advanceThrow=0;
    }
    AdvanceExpression advancePredicate={DAT_140888720,attacker};
    AdvanceNode* advance;
    if (AdvanceNode* storage=AllocateNode<AdvanceNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d298;
        storage->expression=advancePredicate;
        storage->enabled=true;
        advance=storage;
    } else {
        advance=0;
    }
    char advanceLabel[260];
    FormatTextBuffer(advanceLabel,sizeof(advanceLabel),"ConditionalNode - %s","Throw Grenade Advancing");
    FixedString advanceName;
    FUN_141b41fc0(&advance->name,FUN_141b41d40(&advanceName,advanceLabel));
    FUN_141b41e60(&advanceName);
    FUN_1410cb9e0(advance,advanceThrow);
    TreeBranch advanceBranch;
    FUN_1410c95a0(&advanceBranch,"Throw Grenade Advancing",advanceThrow);
    TreeNode* regularThrow;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d058;
        regularThrow=storage;
    } else {
        regularThrow=0;
    }
    RandomExpression predicate={FUN_14087a320,chance};
    RandomNode* random;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d238;
        storage->expression=predicate;
        storage->enabled=true;
        random=storage;
    } else {
        random=0;
    }
    char randomLabel[260];
    FormatTextBuffer(randomLabel,sizeof(randomLabel),"RandomNode - %s","Throw Grenade");
    FixedString randomName;
    FUN_141b41fc0(&random->name,FUN_141b41d40(&randomName,randomLabel));
    FUN_141b41e60(&randomName);
    FUN_1410cb9e0(random,regularThrow);
    TreeBranch regularBranch;
    FUN_1410c95a0(&regularBranch,"Throw Grenade",regularThrow);
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0acd8;
        selector=storage;
    } else {
        selector=0;
    }
    TreeNode* repeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ac18;
        repeat=storage;
    } else {
        repeat=0;
    }
    ContextNode* context;
    if (ContextNode* storage=AllocateNode<ContextNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0cf98;
        storage->item=FUN_14088d8b0;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch idleBranch,groupBranch,flushBranch;
    TreeBranch* idleChild=FUN_1410c95a0(&idleBranch,"Grenade Idle",idle);
    TreeBranch* groupChild=FUN_1410c95a0(&groupBranch,"Throw Grenade At Group",group);
    TreeBranch* flushChild=FUN_1410c95a0(&flushBranch,"Flush Target",flush);
    TreeBranch* children=FUN_1410c9430(&regularBranch,&advanceBranch);
    children=FUN_1410c9430(children,flushChild);
    children=FUN_1410c9430(children,groupChild);
    children=FUN_1410c9430(children,idleChild);
    TreeBranch selectorBranch;
    children=FUN_1410c94c0(FUN_1410c95a0(&selectorBranch,"Grenade Attack Selector",selector),children);
    TreeBranch repeatBranch;
    children=FUN_1410c94c0(FUN_1410c95a0(&repeatBranch,"Grenade Repeat",repeat),children);
    TreeBranch contextBranch;
    children=FUN_1410c94c0(FUN_1410c95a0(&contextBranch,"Grenade Context",context),children);
    FUN_1410c96b0(tree,FUN_1410c94f0(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    regularBranch.Release();
    advanceBranch.Release();
    flushBranch.Release();
    groupBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_140888760

// @f4 0x140888f30
namespace f4m_140888f30 {
// src: PC_PDB_2019 0x140888f30
//
// The predicate a grenade behaviour runs once per candidate target location: it asks the explosion code for a
// line of sight from the grenade's origin to the candidate's position, counts a hit, and reports whether the
// scan may continue (the hit count is still below the limit).

struct NiPoint3A {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    float x;
    float y;
    float z;
};

class TESObjectREFR;

template <class T>
struct BSUntypedPointerHandle {
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : handle(arOther.handle) {}

    uint32_t handle;
};

template <class T, class H>
struct BSPointerHandle {
    H handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<TESObjectREFR> > REFRHandle;

// One candidate target: the reference to test and the point on it to test against.
struct TargetLocation {
    TESObjectREFR* ref;
    NiPoint3A location;
};

// The state the lambda captures: the grenade's origin and the hit counter with its limit.
struct RangedGrenadePickState {
    const NiPoint3A* origin;
    uint32_t* count;
    uint32_t* countMax;
};

extern const NiPoint3A DAT_1438487c0;
extern const REFRHandle DAT_1438cce04;

bool FUN_140faf550(const void* explosion, const NiPoint3A& arFrom, TESObjectREFR* target,
                   const NiPoint3A& arPosition, const NiPoint3A& arUp, const REFRHandle& arHandle);

int FUN_140888f30(RangedGrenadePickState* self, const TargetLocation& arTargetLocation)
{
    const NiPoint3A up(DAT_1438487c0);
    const NiPoint3A position(arTargetLocation.location);
    const NiPoint3A from(*self->origin);
    const REFRHandle handle(DAT_1438cce04);

    if (FUN_140faf550(0, from, arTargetLocation.ref, position, up, handle))
        ++*self->count;
    return *self->count < *self->countMax;
}
}   // namespace f4m_140888f30
