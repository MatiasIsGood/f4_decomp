// src/f4staging/f4blk_1410d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x1410d4070
namespace f4m_1410d4070 {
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
class CombatBehaviorContextAcquireObject;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Create();
}   // namespace f4m_1410d4070

// @f4 0x1410d4130
namespace f4m_1410d4130 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d66f48;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_1410d4130(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d66f48;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d4130

// @f4 0x1410d41b0
namespace f4m_1410d41b0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d66e88;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_1410d41b0(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d66e88;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d41b0

// @f4 0x1410d4230
namespace f4m_1410d4230 {
struct MemoryManager;
struct BSFixedString;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern const void* DAT_142d66d08; // virtual function table of the acquire-resource tree node

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void* FUN_141b41d70(void* destination, const BSFixedString* source);

// Tree node that acquires a combat resource: a name, a priority and flags.
struct AcquireResourceNode
{
    const void* vtable;
    uint8_t base[0x20];
    uint8_t name[8];
    int32_t priority;
    int32_t flags;
};

void FUN_1410cb900(AcquireResourceNode* node);

AcquireResourceNode* FUN_1410d4230(const BSFixedString* name, const int32_t* priority, const int32_t* flags)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    AcquireResourceNode* node = (AcquireResourceNode*)FUN_141b0efd0(&DAT_1438cc980, sizeof(AcquireResourceNode), 0, false);
    if (node)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d66d08;
        FUN_141b41d70(node->name, name);
        node->priority = *priority;
        node->flags = *flags;
    }
    return node;
}
}   // namespace f4m_1410d4230

// @f4 0x1410d42d0
namespace f4m_1410d42d0 {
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

class CombatBehaviorFindObject;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::Create();
}   // namespace f4m_1410d42d0

// @f4 0x1410d4340
namespace f4m_1410d4340 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d66dc8;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_1410d4340(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d66dc8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d4340

// @f4 0x1410d43c0
namespace f4m_1410d43c0 {
// FUN_1410d43c0: creates a CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float> from the
// small-block pool holding the given float argument.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void* FUN_141b0efd0(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class CombatBehaviorRepeat;

template <class Behavior, class Arg>
class CombatBehaviorTreeNodeObject1
{
public:
    virtual ~CombatBehaviorTreeNodeObject1() {}

    void FUN_1410cb900();

    unsigned char pad08[0x20];
    Arg argument;
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float> BehaviorNode;

struct BehaviorNodeArgs
{
    BehaviorNode* FUN_1410d43c0();

    float argument;
};

BehaviorNode* BehaviorNodeArgs::FUN_1410d43c0()
{
    if (DAT_1438cce00.state != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    BehaviorNode* node = static_cast<BehaviorNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node) {
        node->FUN_1410cb900();
        node->BehaviorNode::~CombatBehaviorTreeNodeObject1();
        node->argument = argument;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d43c0

// @f4 0x1410d4440
namespace f4m_1410d4440 {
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

class CombatBehaviorUseTurret;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::Create();
}   // namespace f4m_1410d4440

// @f4 0x1410d44b0
namespace f4m_1410d44b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
    uint8_t pad10[0x10];
    Object3* m20; // +0x20
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_1410d44b0(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x40)));
    if (sub->m20 != 0)
    {
        Object3* value2 = sub->m20;
        long count0 = _InterlockedDecrement((long*)&sub->m20->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m8 != 0)
    {
        Object4* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->mc += -0x40;
}
}   // namespace f4m_1410d44b0

// @f4 0x1410d4530
namespace f4m_1410d4530 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    uint8_t pad8[0x10];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_1410d4530(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x48)));
    if (sub->m18 != 0)
    {
        Object3* value2 = sub->m18;
        long count0 = _InterlockedDecrement((long*)&sub->m18->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x48;
}
}   // namespace f4m_1410d4530

// @f4 0x1410d4590
namespace f4m_1410d4590 {
struct AllocHeader_1410d4590
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t alignedSize;
};

struct AllocRegion_1410d4590
{
    uint8_t* base;
    uint32_t unk08;
    uint32_t size;
};

AllocHeader_1410d4590* FUN_1410d8d10();
void FUN_1410d6290(uint8_t* address);

void FUN_1410d4590(AllocRegion_1410d4590* region)
{
    AllocHeader_1410d4590* header = FUN_1410d8d10();
    uint32_t blockSize = (header->alignedSize + 3) & 0xfffffffc;
    blockSize += 0x68;
    uint32_t offset = region->size - blockSize;
    FUN_1410d6290(region->base + offset);
    uint32_t aligned = (blockSize + 3) & 0xfffffffc;
    region->size -= aligned;
}
}   // namespace f4m_1410d4590

// @f4 0x1410d45d0
namespace f4m_1410d45d0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Shared_1410d45d0
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

class EntryArray
{
public:
    void Clear() throw();

    char pad00[0x18];
    Shared_1410d45d0* shared;       // 0x18
};

struct Stack_1410d45d0
{
    char* data;                     // 0x00
    char pad08[4];
    uint32_t used;                  // 0x0c

    void FUN_1410d45d0();
};

void Stack_1410d45d0::FUN_1410d45d0()
{
    EntryArray* entry = (EntryArray*)(data + (used - 0x20));
    Shared_1410d45d0* s = entry->shared;
    if (s)
    {
        if (AtomicDecrement(&s->refCount) == 0)
            s->Destroy();
    }
    entry->Clear();
    used -= 0x20;
}
}   // namespace f4m_1410d45d0

// @f4 0x1410d4620
namespace f4m_1410d4620 {
extern "C" {
    void FUN_14116e6e0(void* param);
}

void FUN_1410d4620(void* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = *(void**)self;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    FUN_14116e6e0(target_ptr);
    *field_ptr -= 8;
}
}   // namespace f4m_1410d4620

// @f4 0x1410d4660
namespace f4m_1410d4660 {
bool FUN_1409cb2f0(void* object);

struct Entry_1410d4660
{
    void* object;       // 0x00
    void* extra;        // 0x08
};

struct Result_1410d4660
{
    void* value;
};

struct EntryList_1410d4660
{
    Entry_1410d4660* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_1410d4660* begin() { return size == 0 ? 0 : data; }
    Entry_1410d4660* end() { return size == 0 ? 0 : data + size; }
};

// Finds the first entry whose object passes the check; returns 1 when none matched.
int FUN_1410d4660(EntryList_1410d4660* list, Result_1410d4660** out)
{
    Entry_1410d4660* it = list->begin();
    Entry_1410d4660* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        void* found = FUN_1409cb2f0(it->object) ? it->object : 0;
        (*out)->value = found;
        result = (*out)->value == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410d4660

// @f4 0x1410d46f0
namespace f4m_1410d46f0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1410d46f0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1410d46f0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1410d46f0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1410d46f0 {
    explicit ReadLockGuard1410d46f0(ReadWriteLock1410d46f0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1410d46f0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1410d46f0* lock;
};

struct Collection1410d46f0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1410d46f0 lock;  // 78

    void FUN_1410d46f0(void* argument);
};
// Work on the items with `argument`.
void FUN_1410d4660(void* items, void* argument) throw();

// Run FUN_1410d4660 on the items under the read lock.
void Collection1410d46f0::FUN_1410d46f0(void* argument)
{
    ReadLockGuard1410d46f0 guard(&lock);
    FUN_1410d4660(items, argument);
}
}   // namespace f4m_1410d46f0

// @f4 0x1410d4750
namespace f4m_1410d4750 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    uint8_t storage[0x10];
};

namespace ActorUtils {
// Adds up the armor rating of inventory items.  src: modding community (Buffout 4 PDB)
class ArmorRatingVisitorBase {
public:
    // ActorUtils::ArmorRatingVisitorBase::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140ca7130(BGSInventoryItem& item, uint32_t stackIndex);
};

// The visitor for every stack of an item.  src: modding community (Buffout 4 PDB)
class ArmorRatingVisitor : public ArmorRatingVisitorBase {
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& item) { return FUN_140ca7130(item, 0xffffffff); }
};
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1410d4750

// @f4 0x1410d47d0
namespace f4m_1410d47d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1410d47d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1410d47d0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1410d47d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1410d47d0 {
    explicit ReadLockGuard1410d47d0(ReadWriteLock1410d47d0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1410d47d0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1410d47d0* lock;
};

struct Collection1410d47d0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1410d47d0 lock;  // 78

    void FUN_1410d47d0(void* argument);
};
// Work on the items with `argument`.
void FUN_1410d4750(void* items, void* argument) throw();

// Run FUN_1410d4750 on the items under the read lock.
void Collection1410d47d0::FUN_1410d47d0(void* argument)
{
    ReadLockGuard1410d47d0 guard(&lock);
    FUN_1410d4750(items, argument);
}
}   // namespace f4m_1410d47d0

// @f4 0x1410d4820
namespace f4m_1410d4820 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESBoundObject;
class ExtraDataList;
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
template<class T>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;}};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
namespace ActorUtils { class ArmorRatingVisitorBase {public:BSContainer::ForEachResult operator()(const BGSInventoryItem&,unsigned int);}; }
struct ContainerArmorVisitor {
 BGSInventoryItem& item;ActorUtils::ArmorRatingVisitorBase& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item,~0u);
  }
  return result;
 }
};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// src: PC_PDB_2019 0x1410d4820
// src: reasoned name for the container armor visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerArmorVisitor>(const ContainerArmorVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_1410d4820

// @f4 0x1410d48c0
namespace f4m_1410d48c0 {
// src: PC_PDB_2019 0x1410d48c0

class TESBoundObject;

namespace BSContainer
{
	enum ForEachResult
	{
		kBreak    = 0,
		kContinue = 1
	};
}

namespace PowerArmor
{
	bool IsPowerArmorBattery(TESBoundObject const* apObject);
}

// One entry of a container: how many of it the container holds and the form itself.
class ContainerObject
{
public:
	uint32_t        level;      // 0x00
	uint32_t        unk04;      // 0x04
	TESBoundObject* object;     // 0x08
};

// The part of the owning item that keeps the stack count used by the search.
class ObjectLimit
{
public:
	uint64_t unk00;             // 0x00
	uint64_t unk08;             // 0x08
	uint64_t unk10;             // 0x10
	uint64_t unk18;             // 0x18
	uint32_t level;             // 0x20
};

// The match found so far and the item that owns it.
class FoundObjectSlot
{
public:
	TESBoundObject* object;     // 0x00
	ObjectLimit*    limit;      // 0x08
};

// What the search remembers between container entries.
struct AcquireFunctor
{
	FoundObjectSlot* pSlot;         // 0x00
	TESBoundObject*** ppFound;      // 0x08

	int operator()(ContainerObject* pObject) const
	{
		FoundObjectSlot* pSlot = this->pSlot;
		uint32_t level = pObject->level;

		pSlot->object = pObject->object;
		if (pSlot->limit)
			pSlot->limit->level = level < 1 ? 1 : level;

		FoundObjectSlot* pCallSlot = this->pSlot;
		TESBoundObject*** ppFound = this->ppFound;
		**ppFound = PowerArmor::IsPowerArmorBattery(pCallSlot->object) ? pCallSlot->object : nullptr;
		return **ppFound == nullptr;
	}
};

class TESContainer
{
public:
	uint64_t          unk00;                  // 0x00 (BaseFormComponent)
	ContainerObject** pContainerObjectsA;     // 0x08
	uint32_t          uiNumContainerObjects;  // 0x10
	uint32_t          unk14;                  // 0x14

	BSContainer::ForEachResult FUN_1410d48c0(AcquireFunctor const& arFunc);
};

BSContainer::ForEachResult TESContainer::FUN_1410d48c0(AcquireFunctor const& arFunc)
{
	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;

	for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
	{
		ContainerObject* pObject = pContainerObjectsA[i];
		BSContainer::ForEachResult eIterResult = BSContainer::ForEachResult::kContinue;

		if (pObject)
			eIterResult = static_cast<BSContainer::ForEachResult>(arFunc(pObject));

		eResult = eIterResult;

		if (eIterResult != BSContainer::ForEachResult::kContinue)
			i = uiNumContainerObjects;
	}

	return eResult;
}
}   // namespace f4m_1410d48c0

// @f4 0x1410d4b90
namespace f4m_1410d4b90 {
class LockedKeyCollection;
class KeyTable1410d4b90;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_1410d4980(KeyTable1410d4b90* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_1410d4b90(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable1410d4b90* table = reinterpret_cast<KeyTable1410d4b90*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_1410d4980(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_1410d4b90

// @f4 0x1410d4d20
namespace f4m_1410d4d20 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_1410d8d10();

extern "C" uint32_t FUN_1410d4d20()
{
    UnkStruct_1410d8d10* ptr = FUN_1410d8d10();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x68;
    return val;
}
}   // namespace f4m_1410d4d20

// @f4 0x1410d4d40
namespace f4m_1410d4d40 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_1410d8d10();

extern "C" uint32_t FUN_1410d4d40()
{
    UnkStruct_1410d8d10* ptr = FUN_1410d8d10();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x68;
    return val;
}
}   // namespace f4m_1410d4d40

// @f4 0x1410d4dc0
namespace f4m_1410d4dc0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1410d3af0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1410d3c50(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1410d4dc0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1410d3af0(list, key, 0, last);
            if (found != 0) {
                FUN_1410d3c50(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1410d3c50(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1410d4dc0

// @f4 0x1410d4e40
namespace f4m_1410d4e40 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void FUN_1410d4e40();
};

uint32_t FUN_1410d3af0(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void FUN_1410d3c50(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = FUN_1410d3af0(array, compare, 0, high);
            if (0 < pivot)
                FUN_1410d3c50(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                FUN_1410d3c50(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::FUN_1410d4e40()
{
    SortAll(this, &Less());
}
}   // namespace f4m_1410d4e40

// @f4 0x1410d4ec0
namespace f4m_1410d4ec0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d66b20;
extern char DAT_142d66b60;
extern unsigned int DAT_145ad8b70;
extern unsigned int DAT_145ad8b74;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410d4ec0(Registrant* object)
{
    if ((DAT_145ad8b74 & 1) == 0) {
        DAT_145ad8b74 |= 1;
        DAT_145ad8b70 = FUN_14108a550("CombatAcquireSearchDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8b70;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d66b20;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d66b60;
    return object;
}
}   // namespace f4m_1410d4ec0

// @f4 0x1410d4fb0
namespace f4m_1410d4fb0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAcquireSearchDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410d4fb0
