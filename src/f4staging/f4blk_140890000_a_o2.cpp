// src/f4staging/f4blk_140890000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x14089a310
namespace f4m_14089a310 {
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
struct ChanceExpression { float (*evaluate)(const Actor*);  };
struct RandomExpression { bool (*test)(float); ChanceExpression input; };
struct RandomNode : TreeNode { RandomExpression chance; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool FUN_14087a320(float chance);
const InventoryItem* FUN_14088d8b0(EquipContext*);
float FUN_140899dc0(const Actor*);
extern const char DAT_142d0b948;
extern const char DAT_142d0e1f8;
extern const char DAT_142d0e258;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d0e138;

void FUN_14089a310(BehaviorTree* tree)
{
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = 0.5f;
        idle = storage;
    } else {
        idle = 0;
    }
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0e1f8;
        attack = storage;
    } else {
        attack = 0;
    }
    ChanceExpression chance;
    chance.evaluate = FUN_140899dc0;
    RandomExpression condition = { FUN_14087a320, chance };
    RandomNode* random;
    if (RandomNode* storage = AllocateNode<RandomNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0e258;
        storage->chance = condition;
        storage->enabled = true;
        random = storage;
    } else {
        random = 0;
    }
    char label[260];
    FormatTextBuffer(label, sizeof(label), "RandomNode - %s", "Throw");
    FixedString labelText;
    FUN_141b41fc0(&random->name, FUN_141b41d40(&labelText, label));
    FUN_141b41e60(&labelText);
    FUN_1410cb9e0(random, attack);
    TreeBranch attackBranch;
    FUN_1410c95a0(&attackBranch, "Throw", attack);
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
        storage->dispatch = &DAT_142d0e138;
        storage->item = FUN_14088d8b0;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* children = FUN_1410c9430(&attackBranch, FUN_1410c95a0(&idleBranch, "Throw Idle", idle));
    TreeBranch selectorBranch;
    children = FUN_1410c94c0(FUN_1410c95a0(&selectorBranch, "Throw Attack Selector", selector), children);
    TreeBranch repeatBranch;
    children = FUN_1410c94c0(FUN_1410c95a0(&repeatBranch, "Throw Repeat", repeat), children);
    TreeBranch contextBranch;
    children = FUN_1410c94c0(FUN_1410c95a0(&contextBranch, "Throw Context", context), children);
    FUN_1410c96b0(tree, FUN_1410c94f0(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    attackBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_14089a310

// @f4 0x14089a750
namespace f4m_14089a750 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14089a750(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14089a750

// @f4 0x14089a7d0
namespace f4m_14089a7d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14089a7d0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14089a7d0

// @f4 0x14089a860
namespace f4m_14089a860 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14089a860(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14089a860

// @f4 0x14089a880
namespace f4m_14089a880 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14089a880(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14089a880

// @f4 0x14089a8d0
namespace f4m_14089a8d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14089a8d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14089a8d0

// @f4 0x14089a920
namespace f4m_14089a920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14089a920(ManagedObject* const& object)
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
}   // namespace f4m_14089a920

// @f4 0x14089aa20
namespace f4m_14089aa20 {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextThrow {
public:
    float GetFloat() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

template <class F, class A>
class CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > {
public:
    template <class R>
    operator R() const {
        return kFunction.pFunction(kFunction.kArgument);
    }

    CombatBehaviorFunc1<F, A> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const> ThrowFloatFunc;

typedef CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<ThrowFloatFunc> > Func1Type;

// src: PC_PDB_2019 0x14089aa20
template CombatBehaviorExpression<Func1Type>::operator bool() const;
}   // namespace f4m_14089aa20

// @f4 0x14089aa80
namespace f4m_14089aa80 {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextThrow {
public:
    float GetFloat() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const> ThrowFloatFunc;

// src: PC_PDB_2019 0x14089aa80
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<ThrowFloatFunc> >::operator bool() const;
}   // namespace f4m_14089aa80

// @f4 0x14089abf0
namespace f4m_14089abf0 {
uint64_t FUN_14089c270();
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_14089b270(uint64_t);
uint64_t FUN_1402f7b50(uint64_t, uint32_t, uint32_t);

uint64_t FUN_14089abf0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_14089c270();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (((((value2 + 3) & 0xfffffffcu) + 0x20) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 0x20) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    FUN_14089b270((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    FUN_1402f7b50((static_cast<uint64_t>(value5) + value9) + 0x8, 0, 0);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x18) = 0xffffffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x1c) = 0xff7fffffu;
    return arg2;
}
}   // namespace f4m_14089abf0

// @f4 0x14089ac80
namespace f4m_14089ac80 {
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

    Ret FUN_14089ac80(Callback* cb);
};

Info* FUN_14089c270(Buffer* b) throw();
void FUN_14086c050(Buffer* b, uint32_t size) throw();
void FUN_140899840(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::FUN_14089ac80(Callback* cb)
{
    Info* info = FUN_14089c270(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x20) + this->used;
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
        FUN_140899840(ptr, *res);
    }
    return r;
}
}   // namespace f4m_14089ac80

// @f4 0x14089ad40
namespace f4m_14089ad40 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_14089ad40(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_14089ad40

// @f4 0x14089ad90
namespace f4m_14089ad90 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void FUN_1410cb900(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* DAT_142d0e258[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        FUN_1410cb900(this);
        vtable = DAT_142d0e258;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* FUN_14089ad90(const NodeExpression* condition, bool negated)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*condition, negated) : nullptr;
}
}   // namespace f4m_14089ad90

// @f4 0x14089ae30
namespace f4m_14089ae30 {
struct MemoryManager;
struct BehaviorNode
{
    const void* dispatchTable;
    void* configuration;
    BehaviorNode* parent;
    const char* name;
    uint32_t flags;
};

struct ThrowContextNode
{
    BehaviorNode node;
    const void* equipmentExpression;
};

struct ThrowContextFactory
{
    const void* equipmentExpression;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d0e138[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BehaviorNode* FUN_1410cb900(BehaviorNode* node);

ThrowContextNode* FUN_14089ae30(const ThrowContextFactory* factory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ThrowContextNode* result = static_cast<ThrowContextNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ThrowContextNode), 0, false));
    if (result)
    {
        FUN_1410cb900(&result->node);
        result->node.dispatchTable = DAT_142d0e138;
        result->equipmentExpression = factory->equipmentExpression;
        return result;
    }
    return 0;
}
}   // namespace f4m_14089ae30

// @f4 0x14089aed0
namespace f4m_14089aed0 {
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

class CombatBehaviorThrow;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorThrow>::Create();
}   // namespace f4m_14089aed0

// @f4 0x14089af40
namespace f4m_14089af40 {
struct Header
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t size;
};

struct Info
{
    uint8_t unknown000[0x18];
    uint32_t length;
};

Info* FUN_14089c270();

void FUN_14089b500(void* buffer);

void FUN_14089af40(Header* object)
{
    Info* info = FUN_14089c270();
    uint32_t blockSize = (info->length + 3) & 0xfffffffc;
    blockSize += 0x20;
    void* buffer = object->base + (object->size - blockSize);
    FUN_14089b500(buffer);
    object->size -= (blockSize + 3) & 0xfffffffc;
}
}   // namespace f4m_14089af40
