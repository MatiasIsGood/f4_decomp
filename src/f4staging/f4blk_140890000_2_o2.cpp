// src/f4staging/f4blk_140890000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x140892630
namespace f4m_140892630 {
// src: PC_PDB_2019 0x140892630 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t DAT_146a8c8f0[];
extern uint8_t DAT_145ad9ca8[];
bool FUN_1410c00d0(uint8_t*, uint8_t*, uint8_t*);
void FUN_1410c5c20(uint8_t*, uint8_t*);

void FUN_140892630(uint8_t* self)
{
    uint64_t h18;
    uint64_t t0;
    uint64_t t1;
    bool r2;
    uint64_t t3;
    int32_t r4;
    h18 = (uint64_t)0;
    t0 = *(uint64_t*)(DAT_146a8c8f0);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x158);
    r2 = FUN_1410c00d0((uint8_t*)t1, DAT_145ad9ca8, (uint8_t*)&h18);
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        FUN_1410c5c20((uint8_t*)h18, (uint8_t*)*(uint64_t*)(DAT_146a8c8f0));
    }
    t3 = h18;
    if ((t3 != (uint64_t)0)) {
        r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
        if ((r4 == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
        }
    }
}
}   // namespace f4m_140892630

// @f4 0x1408926b0
namespace f4m_1408926b0 {
extern "C" void FUN_14108bbf0(void* self, void* data);
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Target_1408926b0 {
    uint64_t unk00;
    void* unk08;
    float unk10;
    float unk14;
    float unk18;
};

struct Buffer_1408926b0 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void FUN_1408926b0(Target_1408926b0* self, Buffer_1408926b0* buffer)
{
    FUN_14108bbf0(buffer, self->unk08);
    float x = self->unk10;
    float y = self->unk14;
    float z = self->unk18;
    uint32_t newSize = buffer->unk14 + 0xc;
    if (newSize > buffer->unk10) {
        FUN_140d0a110(buffer, newSize);
    }
    uint8_t* dst = buffer->data + buffer->unk14;
    *reinterpret_cast<float*>(dst) = x;
    *reinterpret_cast<float*>(dst + 4) = y;
    *reinterpret_cast<float*>(dst + 8) = z;
    buffer->unk14 = newSize;
}
}   // namespace f4m_1408926b0

// @f4 0x140892740
namespace f4m_140892740 {
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatObjectSaveLoadManager;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatBehaviorGunReloadBehindCover;
class CombatPath;

class CombatBehaviorGunReloadBehindCover
{
public:
    void LoadGame(BGSLoadFormBuffer*);

    uint8_t unknown000[0x8];
    NiPointer<CombatPath> spPath;
    uint8_t unknown010[0xc];
};

class CombatObject : public NiRefObject
{
public:
};

class CombatPath : public CombatObject
{
public:
};

class BGSLoadGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d06e20
    void LoadDataEndian(void*, unsigned int, unsigned int);
};

template <class, class, class, class> class CombatObjectT;
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    // src: PC_PDB_2019 0x14108b190
    static CombatObject* Load(BGSLoadGameBuffer*);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 0x140892740 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void CombatBehaviorGunReloadBehindCover::LoadGame(BGSLoadFormBuffer* loadGameBuffer)
{
    CombatObject* entry;

    entry = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(loadGameBuffer);
    this->spPath = static_cast<CombatPath*>(entry);
    loadGameBuffer->LoadDataEndian(this->unknown010, 0xc, 4);
}
}   // namespace f4m_140892740

// @f4 0x1408927f0
namespace f4m_1408927f0 {
struct Condition
{
    uint16_t value;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*ConditionTest)(const Condition* condition, const Condition* input);
extern ConditionTest** DAT_145a5cf50;

struct ConditionInput
{
    const Condition* input;

    int32_t FUN_1408927f0(const Condition* condition) const;
};

int32_t ConditionInput::FUN_1408927f0(const Condition* condition) const
{
    if (!(condition->flags & 0x80))
    {
        const Condition* argument = input;
        const size_t conditionType = condition->type;
        const size_t argumentType = argument->type;
        const bool result = DAT_145a5cf50[conditionType][argumentType](condition, argument);
        if (result == (condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1408927f0

// @f4 0x140892860
namespace f4m_140892860 {
struct Node_140892860
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140892860* a_node, Node_140892860* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_140892860
{
    Node_140892860* node;
};

uint32_t FUN_140892860(NodeRef_140892860* a_this, Node_140892860* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140892860

// @f4 0x1408928d0
namespace f4m_1408928d0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        DAT_145a5cf50[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t FUN_1408928d0(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1408928d0

// @f4 0x140892930
namespace f4m_140892930 {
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
extern const char DAT_142d0ddc8;
extern const char DAT_142d0dd08;
extern const char DAT_142d0de88;
extern const char DAT_142d0acd8;
extern const char DAT_142d0dee8;
extern const char DAT_142d0dc48;
extern const char DAT_142d0db88;
extern const char DAT_142d0dac8;
extern const char DAT_142d0da08;
extern const char DAT_142d0d7c8;
extern const char DAT_142d0d948;
extern const char DAT_142d0d888;
extern const char DAT_142d0d708;
extern const char DAT_142d0de28;
extern const char DAT_142d0ac18;
extern const char DAT_142d0d648;

struct Actor;
struct EquipContext;
struct InventoryItem;
struct GunContext;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(Actor*); Attacker subject; };
struct RandomExpression { bool (*test)(float); ChanceExpression chance; };
struct RandomNode : TreeNode { RandomExpression expression; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ConditionNode : TreeNode { bool (*test)(const GunContext*); bool enabled; };
struct ValueNode : TreeNode { TreeNode* child; unsigned (*select)(const GunContext*); };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool FUN_14087a320(float);
const InventoryItem* FUN_14088d8b0(EquipContext*);
unsigned FUN_14088efe0(const GunContext*);
bool FUN_14088fb00(const GunContext*);
float FUN_141240610(Actor*);
float FUN_14123f760(Actor*);

void FUN_140892930(BehaviorTree* tree) {
    IdleNode* idle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0b948;
        storage->duration=0.25f;
        idle=storage;
    } else {
        idle=0;
    }
    TreeNode* reload;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ddc8;
        reload=storage;
    } else {
        reload=0;
    }
    TreeNode* coveredReload;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0dd08;
        coveredReload=storage;
    } else {
        coveredReload=0;
    }
    ChanceExpression randomReloadChance;
    randomReloadChance.evaluate=FUN_141240610;
    RandomExpression randomReloadPredicate={FUN_14087a320,randomReloadChance};
    RandomNode* randomReload;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomReloadPredicate;
        storage->enabled=true;
        randomReload=storage;
    } else {
        randomReload=0;
    }
    char randomReloadLabel[260];
    FormatTextBuffer(randomReloadLabel,sizeof(randomReloadLabel),"RandomNode - %s","Reload Behind Cover");
    FixedString randomReloadName;
    FUN_141b41fc0(&randomReload->name,FUN_141b41d40(&randomReloadName,randomReloadLabel));
    FUN_141b41e60(&randomReloadName);
    FUN_1410cb9e0(randomReload,coveredReload);
    TreeBranch coveredReloadBranch;
    FUN_1410c95a0(&coveredReloadBranch,"Reload Behind Cover",coveredReload);
    TreeNode* reloadSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0acd8;
        reloadSelector=storage;
    } else {
        reloadSelector=0;
    }
    ConditionNode* checkReload;
    if (ConditionNode* storage=AllocateNode<ConditionNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0dee8;
        storage->test=FUN_14088fb00;
        storage->enabled=true;
        checkReload=storage;
    } else {
        checkReload=0;
    }
    char checkReloadLabel[260];
    FormatTextBuffer(checkReloadLabel,sizeof(checkReloadLabel),"ConditionalNode - %s","Reload Selector");
    FixedString checkReloadName;
    FUN_141b41fc0(&checkReload->name,FUN_141b41d40(&checkReloadName,checkReloadLabel));
    FUN_141b41e60(&checkReloadName);
    FUN_1410cb9e0(checkReload,reloadSelector);
    TreeBranch reloadSelectorBranch;
    FUN_1410c95a0(&reloadSelectorBranch,"Reload Selector",reloadSelector);
    TreeNode* suppressCharge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0dc48;
        suppressCharge=storage;
    } else {
        suppressCharge=0;
    }
    TreeNode* fireCharge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0db88;
        fireCharge=storage;
    } else {
        fireCharge=0;
    }
    TreeNode* chargeSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0acd8;
        chargeSelector=storage;
    } else {
        chargeSelector=0;
    }
    ChanceExpression randomChargeChance;
    randomChargeChance.evaluate=FUN_14123f760;
    RandomExpression randomChargePredicate={FUN_14087a320,randomChargeChance};
    RandomNode* randomCharge;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomChargePredicate;
        storage->enabled=true;
        randomCharge=storage;
    } else {
        randomCharge=0;
    }
    char randomChargeLabel[260];
    FormatTextBuffer(randomChargeLabel,sizeof(randomChargeLabel),"RandomNode - %s","Fire Charge Selector");
    FixedString randomChargeName;
    FUN_141b41fc0(&randomCharge->name,FUN_141b41d40(&randomChargeName,randomChargeLabel));
    FUN_141b41e60(&randomChargeName);
    FUN_1410cb9e0(randomCharge,chargeSelector);
    TreeBranch chargeSelectorBranch;
    FUN_1410c95a0(&chargeSelectorBranch,"Fire Charge Selector",chargeSelector);
    TreeNode* suppressBurst;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0dac8;
        suppressBurst=storage;
    } else {
        suppressBurst=0;
    }
    TreeNode* fireBurst;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0da08;
        fireBurst=storage;
    } else {
        fireBurst=0;
    }
    TreeNode* burstSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d7c8;
        burstSelector=storage;
    } else {
        burstSelector=0;
    }
    ChanceExpression randomBurstChance;
    randomBurstChance.evaluate=FUN_14123f760;
    RandomExpression randomBurstPredicate={FUN_14087a320,randomBurstChance};
    RandomNode* randomBurst;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomBurstPredicate;
        storage->enabled=true;
        randomBurst=storage;
    } else {
        randomBurst=0;
    }
    char randomBurstLabel[260];
    FormatTextBuffer(randomBurstLabel,sizeof(randomBurstLabel),"RandomNode - %s","Burst Fire Selector");
    FixedString randomBurstName;
    FUN_141b41fc0(&randomBurst->name,FUN_141b41d40(&randomBurstName,randomBurstLabel));
    FUN_141b41e60(&randomBurstName);
    FUN_1410cb9e0(randomBurst,burstSelector);
    TreeBranch burstSelectorBranch;
    FUN_1410c95a0(&burstSelectorBranch,"Burst Fire Selector",burstSelector);
    TreeNode* suppressFire;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d948;
        suppressFire=storage;
    } else {
        suppressFire=0;
    }
    TreeNode* fire;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d888;
        fire=storage;
    } else {
        fire=0;
    }
    TreeNode* fireSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0d7c8;
        fireSelector=storage;
    } else {
        fireSelector=0;
    }
    ChanceExpression randomFireChance;
    randomFireChance.evaluate=FUN_14123f760;
    RandomExpression randomFirePredicate={FUN_14087a320,randomFireChance};
    RandomNode* randomFire;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomFirePredicate;
        storage->enabled=true;
        randomFire=storage;
    } else {
        randomFire=0;
    }
    char randomFireLabel[260];
    FormatTextBuffer(randomFireLabel,sizeof(randomFireLabel),"RandomNode - %s","Fire Selector");
    FixedString randomFireName;
    FUN_141b41fc0(&randomFire->name,FUN_141b41d40(&randomFireName,randomFireLabel));
    FUN_141b41e60(&randomFireName);
    FUN_1410cb9e0(randomFire,fireSelector);
    TreeBranch fireSelectorBranch;
    FUN_1410c95a0(&fireSelectorBranch,"Fire Selector",fireSelector);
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
        storage->dispatch=&DAT_142d0de28;
        storage->child=selector;
        storage->select=FUN_14088efe0;
        mode=storage;
    } else {
        mode=0;
    }
    FixedString modeName;
    FUN_141b41fc0(&selector->name,FUN_141b41d40(&modeName,"Gun Attack Type Selector"));
    FUN_141b41e60(&modeName);
    char modeLabel[260];
    FormatTextBuffer(modeLabel,sizeof(modeLabel),"ValueNode - %s","Gun Attack Type Selector");
    TreeBranch modeBranch;
    FUN_1410c95a0(&modeBranch,modeLabel,mode);
    TreeNode* attackSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0acd8;
        attackSelector=storage;
    } else {
        attackSelector=0;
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
        storage->dispatch=&DAT_142d0d648;
        storage->item=FUN_14088d8b0;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch idleBranch;
    TreeBranch* idleBranchLink=FUN_1410c95a0(&idleBranch,"Gun Attack Idle",idle);
    TreeBranch reloadBranch;
    TreeBranch* reloadBranchLink=FUN_1410c95a0(&reloadBranch,"Reload",reload);
    TreeBranch* coveredReloadChildren=FUN_1410c9430(&coveredReloadBranch,reloadBranchLink);
    TreeBranch* reloadSelectorChildren=FUN_1410c94c0(&reloadSelectorBranch,coveredReloadChildren);
    TreeBranch suppressChargeBranch;
    TreeBranch* suppressChargeBranchLink=FUN_1410c95a0(&suppressChargeBranch,"Suppressive Fire Charge",suppressCharge);
    TreeBranch fireChargeBranch;
    TreeBranch* fireChargeBranchLink=FUN_1410c95a0(&fireChargeBranch,"Fire Charge",fireCharge);
    TreeBranch* fireChargeChildren=FUN_1410c9430(fireChargeBranchLink,suppressChargeBranchLink);
    TreeBranch* chargeSelectorChildren=FUN_1410c94c0(&chargeSelectorBranch,fireChargeChildren);
    TreeBranch suppressBurstBranch;
    TreeBranch* suppressBurstBranchLink=FUN_1410c95a0(&suppressBurstBranch,"Suppressive Burst Fire",suppressBurst);
    TreeBranch fireBurstBranch;
    TreeBranch* fireBurstBranchLink=FUN_1410c95a0(&fireBurstBranch,"Burst Fire",fireBurst);
    TreeBranch* fireBurstChildren=FUN_1410c9430(fireBurstBranchLink,suppressBurstBranchLink);
    TreeBranch* burstSelectorChildren=FUN_1410c94c0(&burstSelectorBranch,fireBurstChildren);
    TreeBranch suppressFireBranch;
    TreeBranch* suppressFireBranchLink=FUN_1410c95a0(&suppressFireBranch,"Suppressive Fire",suppressFire);
    TreeBranch fireBranch;
    TreeBranch* fireBranchLink=FUN_1410c95a0(&fireBranch,"Fire",fire);
    TreeBranch* fireChildren=FUN_1410c9430(fireBranchLink,suppressFireBranchLink);
    TreeBranch* fireSelectorChildren=FUN_1410c94c0(&fireSelectorBranch,fireChildren);
    fireSelectorChildren=FUN_1410c9430(fireSelectorChildren,burstSelectorChildren);
    fireSelectorChildren=FUN_1410c9430(fireSelectorChildren,chargeSelectorChildren);
    TreeBranch* modeChildren=FUN_1410c94c0(&modeBranch,fireSelectorChildren);
    modeChildren=FUN_1410c9430(modeChildren,reloadSelectorChildren);
    modeChildren=FUN_1410c9430(modeChildren,idleBranchLink);
    TreeBranch attackSelectorBranch;
    TreeBranch* attackSelectorBranchLink=FUN_1410c95a0(&attackSelectorBranch,"Gun Attack Selector",attackSelector);
    TreeBranch* attackSelectorChildren=FUN_1410c94c0(attackSelectorBranchLink,modeChildren);
    TreeBranch repeatBranch;
    TreeBranch* repeatBranchLink=FUN_1410c95a0(&repeatBranch,"Gun Attack Repeat",repeat);
    TreeBranch* repeatChildren=FUN_1410c94c0(repeatBranchLink,attackSelectorChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=FUN_1410c95a0(&contextBranch,"Gun Context",context);
    TreeBranch* contextChildren=FUN_1410c94c0(contextBranchLink,repeatChildren);
    FUN_1410c96b0(tree,FUN_1410c94f0(contextChildren));
    contextBranch.Release();
    repeatBranch.Release();
    attackSelectorBranch.Release();
    modeBranch.Release();
    fireSelectorBranch.Release();
    fireBranch.Release();
    suppressFireBranch.Release();
    burstSelectorBranch.Release();
    fireBurstBranch.Release();
    suppressBurstBranch.Release();
    chargeSelectorBranch.Release();
    fireChargeBranch.Release();
    suppressChargeBranch.Release();
    reloadSelectorBranch.Release();
    coveredReloadBranch.Release();
    reloadBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_140892930
