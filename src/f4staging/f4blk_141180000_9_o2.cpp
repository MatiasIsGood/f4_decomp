// src/f4staging/f4blk_141180000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1411891d0
namespace f4m_1411891d0 {
void FUN_140e8f060(void* apThis);
void FUN_140e8f180(void* apThis, void* apArg);

void FUN_1411891d0(char* apThis, void* apArg)
{
	FUN_140e8f060(apThis);
	FUN_140e8f180(apThis + 8, apArg);
}
}   // namespace f4m_1411891d0

// @f4 0x141189210
namespace f4m_141189210 {
void FUN_140e8f110(void* apThis);
void FUN_140e8f200(void* apThis, void* apArg);

void FUN_141189210(char* apThis, void* apArg)
{
	FUN_140e8f110(apThis);
	FUN_140e8f200(apThis + 8, apArg);
}
}   // namespace f4m_141189210

// @f4 0x141189250
namespace f4m_141189250 {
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


class Actor;
class EquipContext;
struct InventoryItem;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(const Actor*); Attacker attacker; };
struct RandomExpression { bool (*test)(float); ChanceExpression input; };
struct RandomNode : TreeNode { RandomExpression chance; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool FUN_14087a320(float chance);
const InventoryItem* FUN_14088d8b0(EquipContext*);
float FUN_14123f610(const Actor*);
extern const char DAT_142d0b948;
extern const char DAT_142d74168;
extern const char DAT_142d0de88;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d740a8;

void FUN_141189250(BehaviorTree* tree)
{
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = 0.25f;
        idle = storage;
    } else {
        idle = 0;
    }
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d74168;
        attack = storage;
    } else {
        attack = 0;
    }
    ChanceExpression chance;
    chance.evaluate = FUN_14123f610;
    RandomExpression condition = { FUN_14087a320, chance };
    RandomNode* random;
    if (RandomNode* storage = AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0de88;
        storage->chance = condition;
        storage->enabled = true;
        random = storage;
    } else {
        random = 0;
    }
    char label[260];
    FormatTextBuffer(label, sizeof(label), "RandomNode - %s", "Bow Attack");
    FixedString labelText;
    FUN_141b41fc0(&random->name, FUN_141b41d40(&labelText, label));
    FUN_141b41e60(&labelText);
    FUN_1410cb9e0(random, attack);
    TreeBranch attackBranch;
    FUN_1410c95a0(&attackBranch, "Bow Attack", attack);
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
    ContextNode* context;
    if (ContextNode* storage = AllocateNode<ContextNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d740a8;
        storage->item = FUN_14088d8b0;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* children = FUN_1410c9430(&attackBranch, FUN_1410c95a0(&idleBranch, "Bow Attack Idle", idle));
    TreeBranch selectorBranch;
    children = FUN_1410c94c0(FUN_1410c95a0(&selectorBranch, "Bow Attack Selector", selector), children);
    TreeBranch repeatBranch;
    children = FUN_1410c94c0(FUN_1410c95a0(&repeatBranch, "Bow Attack Repeat", repeat), children);
    TreeBranch contextBranch;
    children = FUN_1410c94c0(FUN_1410c95a0(&contextBranch, "Bow Context", context), children);
    FUN_1410c96b0(tree, FUN_1410c94f0(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    attackBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_141189250

// @f4 0x1411896a0
namespace f4m_1411896a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411896a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411896a0

// @f4 0x141189720
namespace f4m_141189720 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141189720(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141189720

// @f4 0x1411897a0
namespace f4m_1411897a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411897a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411897a0

// @f4 0x141189830
namespace f4m_141189830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141189830(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141189830

// @f4 0x141189850
namespace f4m_141189850 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141189850(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141189850

// @f4 0x1411898a0
namespace f4m_1411898a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411898a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411898a0

// @f4 0x1411898f0
namespace f4m_1411898f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411898f0(ManagedObject* const& object)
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
}   // namespace f4m_1411898f0

// @f4 0x141189950
namespace f4m_141189950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141189950(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141189950

// @f4 0x1411899a0
namespace f4m_1411899a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411899a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411899a0

// @f4 0x141189a00
namespace f4m_141189a00 {
struct ScrapBuffer;

struct BufferSlot {
    ScrapBuffer* buffer;
    uint32_t offset;
};

struct NearestEntry {
    __forceinline NearestEntry() : x(-3.402823466e+38f), y(-3.402823466e+38f), z(-3.402823466e+38f) {}

    float x;
    float y;
    float z;
};

struct ScrapBuffer {
    BufferSlot FUN_141189a00();
    void FUN_14086c050(uint32_t size);

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// Appends a point at -FLT_MAX and returns where it was placed.
BufferSlot ScrapBuffer::FUN_141189a00() {
    uint32_t newSize = size + sizeof(NearestEntry);
    FUN_14086c050(newSize);
    BufferSlot slot;
    slot.buffer = this;
    slot.offset = size;
    size = newSize;
    new (data + slot.offset) NearestEntry();
    return slot;
}
}   // namespace f4m_141189a00

// @f4 0x141189a60
namespace f4m_141189a60 {
uint64_t FUN_14118ad70();
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_141189ed0(uint64_t);

uint64_t FUN_141189a60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_14118ad70();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    FUN_141189ed0((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x8) = 0xffffffffu;
    return arg2;
}
}   // namespace f4m_141189a60

// @f4 0x141189ae0
namespace f4m_141189ae0 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* DAT_146a8c8f0;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret FUN_141189ae0(Callback* cb);
};

Info* FUN_14118ad70(Buffer* b) throw();
void FUN_14086c050(Buffer* b, uint32_t size) throw();
void FUN_141188490(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::FUN_141189ae0(Callback* cb)
{
    Info* info = FUN_14118ad70(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x10) + this->used;
    FUN_14086c050(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = DAT_146a8c8f0;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        FUN_141188490(ptr, *res);
    }
    return r;
}
}   // namespace f4m_141189ae0

// @f4 0x141189ba0
namespace f4m_141189ba0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d740a8;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_141189ba0(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d740a8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_141189ba0

// @f4 0x141189c20
namespace f4m_141189c20 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBowAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::Create();
}   // namespace f4m_141189c20

// @f4 0x141189ca0
namespace f4m_141189ca0 {
extern "C" void* FUN_14118ad70(void* self);
extern "C" void FUN_14118a170(void* ptr);

extern "C" void FUN_141189ca0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* info = FUN_14118ad70(self);
    uint32_t size = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(info) + 0x18);
    uint32_t aligned = (size + 3) & 0xFFFFFFFC;
    uint32_t total = aligned + 0x10;
    uint32_t offset = *reinterpret_cast<uint32_t*>(p + 0xC) - total;
    FUN_14118a170(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p)) + offset);
    *reinterpret_cast<uint32_t*>(p + 0xC) -= (total + 3) & 0xFFFFFFFC;
}
}   // namespace f4m_141189ca0

// @f4 0x141189d70
namespace f4m_141189d70 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* FUN_14118ad70();

unsigned int FUN_141189d70()
{
	Result0* r0 = FUN_14118ad70();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace f4m_141189d70

// @f4 0x141189d90
namespace f4m_141189d90 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* FUN_14118ad70();

unsigned int FUN_141189d90()
{
	Result0* r0 = FUN_14118ad70();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace f4m_141189d90

// @f4 0x141189dc0
namespace f4m_141189dc0 {
void FUN_141189ed0(void* apThis);

void* FUN_141189dc0(void* apThis)
{
	FUN_141189ed0(apThis);
	return apThis;
}
}   // namespace f4m_141189dc0

// @f4 0x141189de0
namespace f4m_141189de0 {
void FUN_141189ed0(void* apThis);

void* FUN_141189de0(void* apThis)
{
	FUN_141189ed0(apThis);
	return apThis;
}
}   // namespace f4m_141189de0

// @f4 0x141189e00
namespace f4m_141189e00 {
// Base constructor, declared by address like the rest of the engine's unmodelled functions.
extern "C" void FUN_1410cb900(void* self, void* arg);

// vftable of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, ...> (src: RTTI symbol).
extern "C" char DAT_142d740a8;

// CombatBehaviorTreeCreateContextNode1 instance layout (src: RTTI / this function's stores).
struct ContextNode {
    void* vfptr;      // +0x00
    int unk08;        // +0x08
    int unk0C;        // +0x0c
    int unk10;        // +0x10
    int unk14;        // +0x14
    int unk18;        // +0x18
    int unk1C;        // +0x1c
    int unk20;        // +0x20
    int unk24;        // +0x24
    void* context;    // +0x28
};

// Constructor: runs the base constructor, installs the derived vftable and copies the context pointer.
ContextNode* FUN_141189e00(ContextNode* self, void** arg) {
    FUN_1410cb900(self, arg);
    self->vfptr = &DAT_142d740a8;
    self->context = *arg;
    return self;
}
}   // namespace f4m_141189e00

// @f4 0x141189e40
namespace f4m_141189e40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74048[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141189e40();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141189e40()
{
    FUN_1410cb900(this);
    vftable = DAT_142d74048;
    return this;
}
}   // namespace f4m_141189e40

// @f4 0x141189e70
namespace f4m_141189e70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74168[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141189e70();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141189e70()
{
    FUN_1410cb900(this);
    vftable = DAT_142d74168;
    return this;
}
}   // namespace f4m_141189e70

// @f4 0x141189ea0
namespace f4m_141189ea0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74108[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141189ea0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141189ea0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d74108;
    return this;
}
}   // namespace f4m_141189ea0

// @f4 0x141189ed0
namespace f4m_141189ed0 {
struct QueryResult {
    void** entries;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    uint32_t byteCount;
};

struct QueryItem {
    virtual void fn0() {}
    virtual void fn1() {}
    virtual void fn2() {}
    virtual void apply(void* base) {}
    uint64_t unk08;
    uint32_t offset;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t buffer;
};

QueryResult* FUN_14118ad70(Target* self);


Target* FUN_141189ed0(Target* self)
{
    QueryResult* result = FUN_14118ad70(self);
    if (result->count != 0) {
        memset(&self->buffer, 0, result->byteCount);
        for (uint32_t i = 0; i < result->count; ++i) {
            QueryItem* item = static_cast<QueryItem*>(result->entries[i]);
            item->apply(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) + item->offset));
        }
    }
    return self;
}
}   // namespace f4m_141189ed0

// @f4 0x141189f50
namespace f4m_141189f50 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141189f50(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141189f50

// @f4 0x141189f90
namespace f4m_141189f90 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBow {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeBow (src: RTTI)
extern const void* const DAT_142d73fd0[];
// tree name "Bow"
extern const char DAT_142c6be74[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Bow": constructor of CombatBehaviorTreeBow
CombatBehaviorTreeBow* ConstructCombatBehaviorTreeBow(CombatBehaviorTreeBow* tree)
{
    FUN_1410c9500(tree, DAT_142c6be74);
    tree->vtable = DAT_142d73fd0;
    return tree;
}
}   // namespace f4m_141189f90

// @f4 0x141189fd0
namespace f4m_141189fd0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14118ad70(void* object);

void FUN_141189fd0(void* object) {
    PointerArray* children = FUN_14118ad70(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141189fd0
