// src/f4staging/f4blk_140870000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140870000
namespace f4m_140870000 {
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

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x10-byte entry, which releases the object it holds, then pops it.
void FUN_140870000(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x10))->~ObjectStackEntry();
    stack->top -= 0x10;
}
}   // namespace f4m_140870000

// @f4 0x140870040
namespace f4m_140870040 {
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

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x18-byte entry, which releases the object it holds, then pops it.
void FUN_140870040(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x18))->~ObjectStackEntry();
    stack->top -= 0x18;
}
}   // namespace f4m_140870040

// @f4 0x140870080
namespace f4m_140870080 {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x140863590 destroys one.
struct StackElement_140863590 {
    char bytes[0x40];

    void FUN_140863590();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it; the
// first argument is unused.
void FUN_140870080(void* unused, ByteStack* stack)
{
    reinterpret_cast<StackElement_140863590*>(stack->block + (stack->used - 0x40))->FUN_140863590();
    stack->used -= 0x40;
}
}   // namespace f4m_140870080

// @f4 0x1408700b0
namespace f4m_1408700b0 {
// src: RTTI — vtable of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>, virtual function slot 3.

struct CombatBehaviorTreeNodeObjectPool
{
    // src: reasoned — a block of node objects the pool hands out
    void* unk00;
    int unk08;
    int unk0C; // next free offset within the block
};

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void FUN_1408700b0(CombatBehaviorTreeNodeObjectPool* pool);
};

// Returns a four-byte slot from the pool.
void CombatBehaviorTreeNodeObjectBase::FUN_1408700b0(CombatBehaviorTreeNodeObjectPool* pool)
{
    pool->unk0C -= 4;
}
}   // namespace f4m_1408700b0

// @f4 0x1408700c0
namespace f4m_1408700c0 {
// Virtual slot 3 of the combat idle behavior node
// (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorIdle, from the game's own type information).
// Lowers the 32-bit state word at offset 0xC of the node's state by 8.
void FUN_1408700c0(void* a, int* b)
{
    b[3] -= 8;
}
}   // namespace f4m_1408700c0

// @f4 0x1408700d0
namespace f4m_1408700d0 {
// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorRepeat
class CombatBehaviorRepeat;

// Execution state handed to the node; the dword at 0x0C tracks allocated bytes.
struct CombatBehaviorNodeState
{
    void* unk00;
    int   unk08;
    int   unk0C;
};
static_assert(offsetof(CombatBehaviorNodeState, unk0C) == 0x0C, "");

template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void FUN_1408700d0(CombatBehaviorNodeState* state);
};

template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::FUN_1408700d0(CombatBehaviorNodeState* state)
{
    state->unk0C += -16;
}
}   // namespace f4m_1408700d0

// @f4 0x1408700e0
namespace f4m_1408700e0 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_1410f83e0(void* entry);  // called on the marked entry
void FUN_1408633d0(void* entry);  // destroys one 0x20-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x20-byte entry and pops it.
void FUN_1408700e0(void* owner, EntryByteStack* stack)
{
    FUN_1410f83e0(stack->data + stack->markOffset);
    FUN_1408633d0(stack->data + (stack->top - 0x20));
    stack->top -= 0x20;
}
}   // namespace f4m_1408700e0

// @f4 0x140870110
namespace f4m_140870110 {
// Memory block the combat behavior tree nodes allocate from.
struct CombatBehaviorTreeMemory
{
    void* base;   // 0x00
    int unk08;    // 0x08
    int offset;   // 0x0C
};

class CombatBehaviorSequence;

// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSequence
template <class T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void FUN_140870110(CombatBehaviorTreeMemory* memory);
};

// Rewinds the block's offset by four bytes.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::FUN_140870110(CombatBehaviorTreeMemory* memory)
{
    memory->offset -= 4;
}
}   // namespace f4m_140870110

// @f4 0x140870120
namespace f4m_140870120 {
// src: RTTI — virtual function slot 3 of the class
// CombatBehaviorTreeNodeObjectBase<VCombatBehaviorSetBlackboardFlag>.
// Removes a 4-byte payload node from the node chain by moving the chain's
// offset past it; the first parameter is the node set, the second the node.
struct BehaviorTreeNode
{
    void* unk00;
    int   unk08;
    int   unk0c;
};

void FUN_140870120(void* a1, BehaviorTreeNode* a2)
{
    a2->unk0c -= 4;
}
}   // namespace f4m_140870120

// @f4 0x140870130
namespace f4m_140870130 {
// src: reasoned name. A 0x38-byte element of a byte stack; 0x140863640 destroys one.
struct StackElement_140863640 {
    char bytes[0x38];

    void FUN_140863640();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x38-byte element and pops it; the
// first argument is unused.
void FUN_140870130(void* unused, ByteStack* stack)
{
    reinterpret_cast<StackElement_140863640*>(stack->block + (stack->used - 0x38))->FUN_140863640();
    stack->used -= 0x38;
}
}   // namespace f4m_140870130

// @f4 0x140870160
namespace f4m_140870160 {
// src: reasoned name. A 0x18-byte element of a byte stack; 0x140863720 destroys one.
struct StackElement_140863720 {
    char bytes[0x18];

    void FUN_140863720();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x18-byte element and pops it; the
// first argument is unused.
void FUN_140870160(void* unused, ByteStack* stack)
{
    reinterpret_cast<StackElement_140863720*>(stack->block + (stack->used - 0x18))->FUN_140863720();
    stack->used -= 0x18;
}
}   // namespace f4m_140870160

// @f4 0x140870190
namespace f4m_140870190 {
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

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x8-byte entry, which releases the object it holds, then pops it.
void FUN_140870190(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x8))->~ObjectStackEntry();
    stack->top -= 0x8;
}
}   // namespace f4m_140870190

// @f4 0x1408701d0
namespace f4m_1408701d0 {
// src: reasoned name. A 0x30-byte element of the stack; 0x140863820 destroys one.
struct StackElement30 {
    char bytes[0x30];

    void FUN_140863820();
};

// src: reasoned name. A byte stack: the block at +0 and the used size at +0xc.
struct ByteStack30 {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x30-byte element and pops it.
void FUN_1408701d0(void* unused, ByteStack30* stack)
{
    reinterpret_cast<StackElement30*>(stack->block + (stack->used - 0x30))->FUN_140863820();
    stack->used -= 0x30;
}
}   // namespace f4m_1408701d0

// @f4 0x140870210
namespace f4m_140870210 {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

__declspec(thread) extern ScrapStack* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack* stack, bool flag);
void FUN_1410c7be0(ScrapStack* stack);
void FUN_1410c7e40(ScrapStack* stack);

void FUN_140870210(void* address)
{
    ScrapStack* stack = DAT_146a8c8f0;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        FUN_1410c7fd0(stack, true);
        FUN_1410c7be0(stack);
    }
    else
    {
        FUN_1410c7e40(stack);
    }
}
}   // namespace f4m_140870210

// @f4 0x140870280
namespace f4m_140870280 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

void FUN_1410c7fd0(ThreadState* state, bool flag);  // the first step
void FUN_1410c7be0(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object.
void FUN_140870280()
{
    ThreadState* state = DAT_146a8c8f0;
    FUN_1410c7fd0(state, true);
    FUN_1410c7be0(state);
}
}   // namespace f4m_140870280

// @f4 0x140870310
namespace f4m_140870310 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void FUN_140870310(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_140870310

// @f4 0x140870340
namespace f4m_140870340 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void FUN_140870340(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_140870340

// @f4 0x140870370
namespace f4m_140870370 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void FUN_140870370(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_140870370

// @f4 0x1408703a0
namespace f4m_1408703a0 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void FUN_1408703a0(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408703a0

// @f4 0x1408703f0
namespace f4m_1408703f0 {
void FUN_1411edae0();

void FUN_1408703f0(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_1408703f0

// @f4 0x140870400
namespace f4m_140870400 {
void FUN_1411edae0();

void FUN_140870400(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_140870400

// @f4 0x140870410
namespace f4m_140870410 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t FUN_140870410(const char* name)
{
    uint32_t id = 0;
    FUN_141b10470(&id, name, 0, 0);
    return id;
}
}   // namespace f4m_140870410

// @f4 0x140870440
namespace f4m_140870440 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t FUN_140870440(const char* name)
{
    uint32_t id = 0;
    FUN_141b10470(&id, name, 0, 0);
    return id;
}
}   // namespace f4m_140870440

// @f4 0x140870470
namespace f4m_140870470 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t FUN_140870470(const char* name)
{
    uint32_t id = 0;
    FUN_141b10470(&id, name, 0, 0);
    return id;
}
}   // namespace f4m_140870470

// @f4 0x1408704f0
namespace f4m_1408704f0 {
// One entry of the hash map: key, value, chain link.
struct Entry1408704f0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1408704f0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1408704f0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1408704f0* sentinel;   // 10 (end of chain)

    Entry1408704f0* FUN_1408704f0(Entry1408704f0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1408704f0* ScatterTable1408704f0::FUN_1408704f0(Entry1408704f0* entries, uint32_t hash, const uint32_t& key)
{
    Entry1408704f0* result = NULL;
    if (entries != NULL)
    {
        Entry1408704f0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1408704f0

// @f4 0x1408705a0
namespace f4m_1408705a0 {
struct BTreeEntry_1408705a0
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode_1408705a0
{
    BTreeEntry_1408705a0 entries[84];   // 000
    BTreeNode_1408705a0* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap_1408705a0
{
    uint64_t unk00;   // 00
    BTreeNode_1408705a0* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool FUN_1408705a0(const BTreeMap_1408705a0* map, const uint64_t& key, uint64_t& value)
{
    if (map->root)
    {
        BTreeNode_1408705a0* node = map->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->entries[mid].key)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->entries[hi].key == key)
            {
                value = node->entries[hi].value;
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1408705a0

// @f4 0x140870670
namespace f4m_140870670 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_140870670(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140870670

// @f4 0x140870700
namespace f4m_140870700 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct SmallHashEntry_140870700 {
    uint32_t key;       
    uint8_t flagA;      
    uint8_t flagB;      
    uint8_t pad06[2];   
    uint64_t unk08;     
};

struct SmallHashTable_140870700 {
    uint32_t unk00;     
    uint32_t mask;      
    uint64_t unk08;     
    SmallHashEntry_140870700* end;   
    uint64_t unk18;     
    SmallHashEntry_140870700* buckets; 
};

bool FUN_140870700(SmallHashTable_140870700* table, const uint32_t* key, uint8_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    SmallHashEntry_140870700* found = 0;
    SmallHashEntry_140870700* buckets = table->buckets;
    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        SmallHashEntry_140870700* entry = &buckets[index];
        if (entry && entry->unk08) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = (SmallHashEntry_140870700*)entry->unk08;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        uint8_t* src = (uint8_t*)found + 4;
        if (src != out) {
            out[0] = src[0];
            out[1] = src[1];
        }
    }

    return result;
}
}   // namespace f4m_140870700

// @f4 0x140870860
namespace f4m_140870860 {
// CombatPathingRequestStandard_140870860::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x140870860

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void FUN_141b10470(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char DAT_142d090b8[];  // "CombatPathBuilderStandard"
extern unsigned int DAT_145a59514;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int DAT_145a59518;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard_140870860  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard_140870860::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiFirstClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiLastClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiNoneClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return DAT_145a59514;
}
}   // namespace f4m_140870860

// @f4 0x140870940
namespace f4m_140870940 {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t FUN_140870940(uint8_t *self);

extern uint32_t DAT_145a5951c;
extern uint32_t DAT_145a59520;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t FUN_140870940(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((DAT_145a59520 & 1) == 0) {
                DAT_145a59520 = DAT_145a59520 | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                DAT_145a5951c = home_18;
                return home_18;
            }
        }
        else if ((DAT_145a59520 & 1) == 0) {
            DAT_145a59520 = DAT_145a59520 | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            DAT_145a5951c = home_10;
            return home_10;
        }
    }
    else if ((DAT_145a59520 & 1) == 0) {
        DAT_145a59520 = DAT_145a59520 | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        DAT_145a5951c = home_8;
        return home_8;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_140870940

// @f4 0x140870a20
namespace f4m_140870a20 {
struct Vec3_140870a20
{
    float x, y, z;
    Vec3_140870a20() {}
    Vec3_140870a20(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Triangle_140870a20
{
    uint16_t v0, v1, v2;        // 0x00
    char pad06[0x18 - 0x6];
};

struct Mesh_140870a20
{
    char pad00[0x10];
    Vec3_140870a20* vertices;   // 0x10
    char pad18[0x28 - 0x18];
    Triangle_140870a20* triangles;  // 0x28
};

struct TriangleRef_140870a20
{
    Mesh_140870a20* mesh;       // 0x00
    uint16_t index;             // 0x08
};

extern float DAT_142c4b19c;

Vec3_140870a20 FUN_140870a20(TriangleRef_140870a20* ref)
{
    Mesh_140870a20* mesh = ref->mesh;
    Vec3_140870a20* verts = mesh->vertices;
    const Triangle_140870a20& t = mesh->triangles[ref->index];
    const Vec3_140870a20& a = verts[t.v0];
    const Vec3_140870a20& b = verts[t.v1];
    const Vec3_140870a20& c = verts[t.v2];
    return Vec3_140870a20((b.x + a.x + c.x) * DAT_142c4b19c, (b.y + a.y + c.y) * DAT_142c4b19c, (b.z + a.z + c.z) * DAT_142c4b19c);
}
}   // namespace f4m_140870a20

// @f4 0x140870b20
namespace f4m_140870b20 {
extern int DAT_145a5c7b0;
extern unsigned char DAT_145a5c7a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4ef0();

void* FUN_140870b20()
{
    if ((DAT_145a5c7b0 & 1) == 0)
    {
        DAT_145a5c7b0 = DAT_145a5c7b0 | 1;
        FUN_141b41d40(DAT_145a5c7a8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc4ef0);
    }
    return DAT_145a5c7a8;
}
}   // namespace f4m_140870b20

// @f4 0x140870b80
namespace f4m_140870b80 {
extern int DAT_145a5c7a0;
extern unsigned char DAT_145a5c798[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f00();

void* FUN_140870b80()
{
    if ((DAT_145a5c7a0 & 1) == 0)
    {
        DAT_145a5c7a0 = DAT_145a5c7a0 | 1;
        FUN_141b41d40(DAT_145a5c798, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc4f00);
    }
    return DAT_145a5c798;
}
}   // namespace f4m_140870b80

// @f4 0x140870be0
namespace f4m_140870be0 {
extern int DAT_145a5c790;
extern unsigned char DAT_145a5c788[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f10();

void* FUN_140870be0()
{
    if ((DAT_145a5c790 & 1) == 0)
    {
        DAT_145a5c790 = DAT_145a5c790 | 1;
        FUN_141b41d40(DAT_145a5c788, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc4f10);
    }
    return DAT_145a5c788;
}
}   // namespace f4m_140870be0

// @f4 0x140870c40
namespace f4m_140870c40 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145a5c780;
extern FixedString DAT_145a5c778;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bc4f20();

// The node type name, built on first use and released at exit.
const FixedString* FUN_140870c40()
{
    if (!(DAT_145a5c780 & 1))
    {
        DAT_145a5c780 |= 1;
        FUN_141b41d40(&DAT_145a5c778, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(DAT_142bc4f20);
    }
    return &DAT_145a5c778;
}
}   // namespace f4m_140870c40

// @f4 0x140870ca0
namespace f4m_140870ca0 {
extern int DAT_145a5c698;
extern unsigned char DAT_145a5c690[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f30();

void* FUN_140870ca0()
{
    if ((DAT_145a5c698 & 1) == 0)
    {
        DAT_145a5c698 = DAT_145a5c698 | 1;
        FUN_141b41d40(DAT_145a5c690, "CombatBehaviorTreeNodeExecuteFunction");
        FUN_142936bcc(FUN_142bc4f30);
    }
    return DAT_145a5c690;
}
}   // namespace f4m_140870ca0

// @f4 0x140870d00
namespace f4m_140870d00 {
extern int DAT_145a5c658;
extern unsigned char DAT_145a5c650[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f40();

void* FUN_140870d00()
{
    if ((DAT_145a5c658 & 1) == 0)
    {
        DAT_145a5c658 = DAT_145a5c658 | 1;
        FUN_141b41d40(DAT_145a5c650, "CombatBehaviorTreeNodeExecuteFunction");
        FUN_142936bcc(FUN_142bc4f40);
    }
    return DAT_145a5c650;
}
}   // namespace f4m_140870d00

// @f4 0x140870d60
namespace f4m_140870d60 {
extern int DAT_145a5c738;
extern unsigned char DAT_145a5c730[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f50();

void* FUN_140870d60()
{
    if ((DAT_145a5c738 & 1) == 0)
    {
        DAT_145a5c738 = DAT_145a5c738 | 1;
        FUN_141b41d40(DAT_145a5c730, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4f50);
    }
    return DAT_145a5c730;
}
}   // namespace f4m_140870d60

// @f4 0x140870dc0
namespace f4m_140870dc0 {
extern int DAT_145a5c6d8;
extern unsigned char DAT_145a5c6d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f60();

void* FUN_140870dc0()
{
    if ((DAT_145a5c6d8 & 1) == 0)
    {
        DAT_145a5c6d8 = DAT_145a5c6d8 | 1;
        FUN_141b41d40(DAT_145a5c6d0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4f60);
    }
    return DAT_145a5c6d0;
}
}   // namespace f4m_140870dc0

// @f4 0x140870e20
namespace f4m_140870e20 {
extern int DAT_145a5c618;
extern unsigned char DAT_145a5c610[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f70();

void* FUN_140870e20()
{
    if ((DAT_145a5c618 & 1) == 0)
    {
        DAT_145a5c618 = DAT_145a5c618 | 1;
        FUN_141b41d40(DAT_145a5c610, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4f70);
    }
    return DAT_145a5c610;
}
}   // namespace f4m_140870e20

// @f4 0x140870e80
namespace f4m_140870e80 {
extern int DAT_145a5c678;
extern unsigned char DAT_145a5c670[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f80();

void* FUN_140870e80()
{
    if ((DAT_145a5c678 & 1) == 0)
    {
        DAT_145a5c678 = DAT_145a5c678 | 1;
        FUN_141b41d40(DAT_145a5c670, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4f80);
    }
    return DAT_145a5c670;
}
}   // namespace f4m_140870e80

// @f4 0x140870ee0
namespace f4m_140870ee0 {
extern int DAT_145a5c6f8;
extern unsigned char DAT_145a5c6f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f90();

void* FUN_140870ee0()
{
    if ((DAT_145a5c6f8 & 1) == 0)
    {
        DAT_145a5c6f8 = DAT_145a5c6f8 | 1;
        FUN_141b41d40(DAT_145a5c6f0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4f90);
    }
    return DAT_145a5c6f0;
}
}   // namespace f4m_140870ee0

// @f4 0x140870f40
namespace f4m_140870f40 {
extern int DAT_145a5c638;
extern unsigned char DAT_145a5c630[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4fa0();

void* FUN_140870f40()
{
    if ((DAT_145a5c638 & 1) == 0)
    {
        DAT_145a5c638 = DAT_145a5c638 | 1;
        FUN_141b41d40(DAT_145a5c630, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fa0);
    }
    return DAT_145a5c630;
}
}   // namespace f4m_140870f40

// @f4 0x140870fa0
namespace f4m_140870fa0 {
extern int DAT_145a5c768;
extern unsigned char DAT_145a5c760[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4fb0();

void* FUN_140870fa0()
{
    if ((DAT_145a5c768 & 1) == 0)
    {
        DAT_145a5c768 = DAT_145a5c768 | 1;
        FUN_141b41d40(DAT_145a5c760, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fb0);
    }
    return DAT_145a5c760;
}
}   // namespace f4m_140870fa0
