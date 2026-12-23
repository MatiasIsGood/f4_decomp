// src/f4staging/f4blk_140880000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x140883040
namespace f4m_140883040 {
struct Node_140883040
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140883040* a_node, Node_140883040* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_140883040
{
    Node_140883040* node;
};

uint32_t FUN_140883040(NodeRef_140883040* a_this, Node_140883040* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140883040

// @f4 0x1408830b0
namespace f4m_1408830b0 {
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
uint32_t FUN_1408830b0(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1408830b0

// @f4 0x140883110
namespace f4m_140883110 {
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


extern const char DAT_142d0cba8;
extern const char DAT_142d0cae8;
extern const char DAT_142d0ca18;
extern const char DAT_142d0cc28;
extern const char DAT_142d0ad98;
extern const char DAT_142d0c9b8;
extern const char DAT_142d0c8f8;
struct MovementContext;
struct Blackboard;
struct Flag;
bool FUN_140885850(MovementContext*);
bool FUN_140885820(const Blackboard*, const Flag*);
extern Flag DAT_145a5c820;
extern FixedString DAT_145ad9ca8;
void FUN_141b41d70(FixedString*,const FixedString*);
struct ResourceNode : TreeNode { FixedString resource; unsigned priority; };
struct EvaluateNode : TreeNode { bool (*evaluate)(MovementContext*); };
struct Expression { bool (*test)(const Blackboard*,const Flag*); const Flag* flag; };
struct ConditionNode : TreeNode { Expression predicate; bool inverted; };

void FUN_140883110(BehaviorTree* tree) {
    TreeNode* movement;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0cba8;
        movement=storage;
    } else {
        movement=0;
    }
    ResourceNode* resource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0cae8;
        FUN_141b41d70(&storage->resource,&DAT_145ad9ca8);
        storage->priority=5;
        resource=storage;
    } else {
        resource=0;
    }
    EvaluateNode* evaluate;
    if (EvaluateNode* storage=AllocateNode<EvaluateNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ca18;
        storage->evaluate=FUN_140885850;
        evaluate=storage;
    } else {
        evaluate=0;
    }
    Expression predicate={FUN_140885820,&DAT_145a5c820};
    ConditionNode* condition;
    if (ConditionNode* storage=AllocateNode<ConditionNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0cc28;
        storage->predicate=predicate;
        storage->inverted=false;
        condition=storage;
    } else {
        condition=0;
    }

    char label[260];
    FormatTextBuffer(label,sizeof(label),"ConditionalNode - %s","Check Movement Request Disabled");
    FixedString text;
    FUN_141b41fc0(&condition->name,FUN_141b41d40(&text,label));
    FUN_141b41e60(&text);
    FUN_1410cb9e0(condition,evaluate);
    TreeBranch checked;
    FUN_1410c95a0(&checked,"Check Movement Request Disabled",evaluate);
    TreeNode* sequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0ad98;
        sequence=storage;
    } else {
        sequence=0;
    }
    TreeNode* wait;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0c9b8;
        wait=storage;
    } else {
        wait=0;
    }
    TreeNode* context;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch=&DAT_142d0c8f8;
        context=storage;
    } else {
        context=0;
    }

    TreeBranch movementBranch,resourceBranch,sequenceBranch,waitBranch,contextBranch;
    TreeBranch* children=FUN_1410c95a0(&movementBranch,"Movement Request",movement);
    children=FUN_1410c94c0(FUN_1410c95a0(&resourceBranch,"Acquire Movement Resource",resource),children);
    children=FUN_1410c9430(&checked,children);
    children=FUN_1410c94c0(FUN_1410c95a0(&sequenceBranch,"Acquire Movement Resource Sequence",sequence),children);
    children=FUN_1410c94c0(FUN_1410c95a0(&waitBranch,"Wait For Movement Request",wait),children);
    children=FUN_1410c94c0(FUN_1410c95a0(&contextBranch,"Movement Request Context",context),children);
    FUN_1410c96b0(tree,FUN_1410c94f0(children));
    contextBranch.Release();
    waitBranch.Release();
    sequenceBranch.Release();
    checked.Release();
    resourceBranch.Release();
    movementBranch.Release();
}
}   // namespace f4m_140883110

// @f4 0x140883600
namespace f4m_140883600 {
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
bool FUN_140883600(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140883600

// @f4 0x140883680
namespace f4m_140883680 {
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
bool FUN_140883680(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140883680

// @f4 0x140883710
namespace f4m_140883710 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140883710(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140883710

// @f4 0x140883730
namespace f4m_140883730 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140883730(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140883730

// @f4 0x140883780
namespace f4m_140883780 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140883780 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140883780 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140883780* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140883780* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140883780(void* context, Entry140883780** item)
{
    EntryManager140883780* manager = DAT_1438ccfd0;
    Entry140883780* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140883780

// @f4 0x1408837d0
namespace f4m_1408837d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408837d0(ManagedObject* const& object)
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
}   // namespace f4m_1408837d0

// @f4 0x140883870
namespace f4m_140883870 {
struct CallbackContext;
struct Callback
{
    void (*invoke)(CallbackContext* context, void* payload);
    void* payload;
};

CallbackContext* FUN_1410c0c60();

void FUN_140883870(const Callback* callback)
{
    CallbackContext* context = FUN_1410c0c60();
    return callback->invoke(context, callback->payload);
}
}   // namespace f4m_140883870

// @f4 0x1408838e0
namespace f4m_1408838e0 {
struct Callback {
    void* (*fn)(void*, void*);
    void* arg;
    void* FUN_1408838e0();
};

void* FUN_1410c0c60();

void* Callback::FUN_1408838e0()
{
    void* r = FUN_1410c0c60();
    return fn(r, arg);
}
}   // namespace f4m_1408838e0

// @f4 0x140883a00
namespace f4m_140883a00 {
// class key unknown (no RTTI)
class CombatBehaviorAcquireResource {
public:
    // CombatBehaviorAcquireResource::CombatBehaviorAcquireResource  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireResource* FUN_1410c62f0();

    uint8_t data[0x18];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireResource) + 3) & ~3u);
    FUN_14086c050(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireResource* object = reinterpret_cast<CombatBehaviorAcquireResource*>(buffer + handle.offset);
    if (object) {
        object->FUN_1410c62f0();
    }
    return handle;
}
}   // namespace f4m_140883a00

// @f4 0x140883a50
namespace f4m_140883a50 {
// Appends a 0x18-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `value` (FUN_1410c6310 with a trailing 0, skipped for
// a null address like a placement new). Real names unknown.

struct Source140883a50;

struct Record140883a50
{
    void FUN_1410c6310(Source140883a50* source, uint32_t value, uint32_t flags);   // constructor

    char data[0x18];
};

struct ByteBuffer140883a50;

struct RecordRef140883a50
{
    ByteBuffer140883a50* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer140883a50
{
    RecordRef140883a50 Append(Source140883a50* source, const uint32_t& value);
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef140883a50 ByteBuffer140883a50::Append(Source140883a50* source, const uint32_t& value)
{
    uint32_t newSize = size + sizeof(Record140883a50);
    FUN_14086c050(newSize);
    RecordRef140883a50 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record140883a50* record = (Record140883a50*)(data + ref.offset);
    if (record)
        record->FUN_1410c6310(source, value, 0);
    return ref;
}
}   // namespace f4m_140883a50

// @f4 0x140883ad0
namespace f4m_140883ad0 {
// Stand-in for the descriptor returned by the element-info query.
struct ItemInfo {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t itemSize;
};

// Stand-in for the growable container stored at the first argument.
struct Container {
    void* data;
    uint32_t unk08;
    uint32_t count;
};

struct RangeOut {
    Container* container;
    uint32_t start;
};

ItemInfo* FUN_140886900(Container* container);
void FUN_14086c050(Container* container, uint32_t size);
void FUN_140884800(void* block);

RangeOut* FUN_140883ad0(Container* container, RangeOut* out) {
    ItemInfo* info = FUN_140886900(container);
    uint32_t size = (info->itemSize + 3) & ~3u;
    size = (size + 8) & ~3u;
    size += container->count;

    FUN_14086c050(container, size);

    uint32_t start = container->count;
    container->count = size;

    out->container = container;
    out->start = start;

    void* oldBlock = (char*)container->data + start;
    if (oldBlock) {
        FUN_140884800(oldBlock);
        *(void**)oldBlock = 0;
    }
    return out;
}
}   // namespace f4m_140883ad0

// @f4 0x140883b40
namespace f4m_140883b40 {
struct Elem8_140883b40 { uint64_t unk00_64; };

struct Iter_140883b40 {
    void* arr;
    uint32_t off;
    Iter_140883b40(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_140883b40 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_140883b40 FUN_140883b40();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_140883b40 Arr_140883b40::FUN_140883b40() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_140883b40 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_140883b40* p = reinterpret_cast<Elem8_140883b40*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_140883b40

// @f4 0x140883b90
namespace f4m_140883b90 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_140884480(void* ptr);

struct Cls_140883b90 {
    void* data;
    uint32_t unk08;
    uint32_t offset;
};

struct Out_140883b90 {
    Cls_140883b90* owner;
    uint32_t offset;
};

extern "C" Out_140883b90* FUN_140883b90(Cls_140883b90* self, Out_140883b90* out)
{
    uint32_t newOffset = self->offset + 8;
    FUN_14086c050(self, newOffset);
    uint32_t oldOffset = self->offset;
    self->offset = newOffset;
    out->owner = self;
    out->offset = oldOffset;
    uint8_t* p = static_cast<uint8_t*>(self->data) + oldOffset;
    if (p != nullptr) {
        FUN_140884480(p + 1);
        *reinterpret_cast<uint32_t*>(p + 4) = 3;
    }
    return out;
}
}   // namespace f4m_140883b90

// @f4 0x140883bf0
namespace f4m_140883bf0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

class CombatBlackboardFlag
{
};

class CombatBlackboard
{
};

template <class Context, class Function, class Argument>
class CombatBehaviorMemberFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate) throw() : expression(expression), negate(negate) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(const CombatBlackboardFlag*) const, CombatBlackboardFlag*> > FlagExpression_140883bf0;

// Allocates a conditional node for the flag expression.
CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* FUN_140883bf0(const FlagExpression_140883bf0* expression, bool negate)
{
    return new CombatBehaviorTreeConditionalNode<FlagExpression_140883bf0>(*expression, negate);
}
}   // namespace f4m_140883bf0

// @f4 0x140883c90
namespace f4m_140883c90 {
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

// src: RTTI
class CombatBehaviorContextMovementRequest;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Create();
}   // namespace f4m_140883c90

// @f4 0x140883d20
namespace f4m_140883d20 {
extern uint8_t DAT_142d0cae8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_1410cb900(uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint32_t, uint64_t, uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b41d70(uint64_t, uint64_t);

uint64_t * FUN_140883d20(uint64_t arg1,uint32_t *arg2)
{
  uint64_t *value1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)&DAT_1438cce00));
  }
  value1 = (uint64_t *)FUN_141b0efd0((uint64_t)(DAT_1438cc980), (uint32_t)(0x38), (uint64_t)(0), (uint64_t)(0));
  if (value1 != (uint64_t *)0x0) {
    FUN_1410cb900((uint64_t)(value1));
    *value1 = (uint64_t)DAT_142d0cae8;
    FUN_141b41d70((uint64_t)(value1 + 5), (uint64_t)(arg1));
    *(uint32_t *)(value1 + 6) = *arg2;
    return value1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_140883d20

// @f4 0x140883dc0
namespace f4m_140883dc0 {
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

class CombatBehaviorMovementRequest;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::Create();
}   // namespace f4m_140883dc0

// @f4 0x140883e30
namespace f4m_140883e30 {
struct MemoryManager;
class CombatBehaviorWaitForMovementRequest;
class CombatBehaviorTreeNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(CombatBehaviorTreeNode* node) throw();

class __declspec(novtable) CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() throw() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode() {}

private:
    const char* name;
    CombatBehaviorTreeNode* child;
    CombatBehaviorTreeNode* sibling;
    uint32_t state;
};

template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObject() throw() {}
    virtual ~CombatBehaviorTreeNodeObject() {}
};

CombatBehaviorTreeNode* FUN_140883e30()
{
    typedef CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest> WaitNode;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(WaitNode), 0, false);
    return memory ? new (memory) WaitNode : 0;
}
}   // namespace f4m_140883e30

// @f4 0x140883ea0
namespace f4m_140883ea0 {
// src: reasoned name. A 0x18-byte element of a byte stack; 0x1410c6370 destroys one.
struct StackElement_1410c6370 {
    char bytes[0x18];

    void FUN_1410c6370();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x18-byte element and pops it.
void FUN_140883ea0(ByteStack* stack)
{
    reinterpret_cast<StackElement_1410c6370*>(stack->block + (stack->used - 0x18))->FUN_1410c6370();
    stack->used -= 0x18;
}
}   // namespace f4m_140883ea0

// @f4 0x140883ed0
namespace f4m_140883ed0 {
// Global block allocator returned by the shared accessor.
struct BlockAllocator {
    uint32_t unknown0;
    uint32_t unknown4;
    uint32_t unknown8;
    uint32_t unknownC;
    uint32_t unknown10;
    uint32_t unknown14;
    uint32_t overhead;   // +0x18
};

BlockAllocator* FUN_140886900();
void FUN_140884d30(void* block);

// A bump allocator working downwards through its buffer.  src: reasoned name
struct BlockPool {
    char* base;            // +0x0
    uint32_t unknown8;     // +0x8
    uint32_t remaining;    // +0xc

    void Release();
};

void BlockPool::Release()
{
    uint32_t size = ((FUN_140886900()->overhead + 3) & ~3u) + 8;
    FUN_140884d30(base + (remaining - size));
    remaining -= (size + 3) & ~3u;
}
}   // namespace f4m_140883ed0

// @f4 0x140883f10
namespace f4m_140883f10 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry, which releases the object it
// holds, then pops it.
void FUN_140883f10(EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x8))->~ObjectStackEntry();
    stack->top -= 0x8;
}
}   // namespace f4m_140883f10

// @f4 0x140883f40
namespace f4m_140883f40 {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void FUN_140885530(void* entry, uint32_t unk);  // destroys one 0x8-byte entry

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry and pops it.
void FUN_140883f40(EntryByteStackTop* stack)
{
    FUN_140885530(stack->data + (stack->top - 0x8), 0);
    stack->top -= 0x8;
}
}   // namespace f4m_140883f40

// @f4 0x140883f70
namespace f4m_140883f70 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d0ca18;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_140883f70(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d0ca18;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_140883f70

// @f4 0x140883ff0
namespace f4m_140883ff0 {
class CombatBlackboardMemberBase {};
class CombatStaticBlackboardMemberBase : public CombatBlackboardMemberBase {};
class BSFixedString;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

template<class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef bool MemberPredicate(const CombatBlackboardMemberBase*, const BSFixedString&);

template<>
// src: PC_PDB_2019 0x140883ff0
unsigned Find<const CombatStaticBlackboardMemberBase*, MemberPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<const CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue,
    unsigned aiStartIndex, MemberPredicate& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const CombatStaticBlackboardMemberBase* const* entries = static_cast<const CombatStaticBlackboardMemberBase* const*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_140883ff0
