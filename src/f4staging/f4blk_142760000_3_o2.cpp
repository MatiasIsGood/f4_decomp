// src/f4staging/f4blk_142760000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x142763000
namespace f4m_142763000 {
void FUN_1427696e0(uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_142763000(int64_t *argument1,char argument2)



{

  uint64_t *value1;

  uint64_t value2;

  

  value1 = (uint64_t *)*argument1;

  if (value1 != (uint64_t *)0x0) {

    if (*(uint32_t *)(argument1 + 2) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);

      do {

        FUN_1427696e0((uint64_t)(*value1));

        value1 = value1 + 1;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      FUN_141b111f0((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 2) = 0;

  }

  return;

}
}   // namespace f4m_142763000

// @f4 0x142763070
namespace f4m_142763070 {
// The heap instance and its one-time initialisation guard.  src: reasoned names
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// Prepares the heap before its first use.  src: traced callee
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// Destroys the object once its reference count reaches zero.  src: traced callee
extern "C" void FUN_14271b7e0(void* object);

// A reference-counted object; the count is the first dword.  src: reasoned name
struct RefObject {
    volatile long refCount;  // 0x00
};

// The array of reference-counted pointers.  src: reasoned name
struct RefArray : BSTArrayHeapAllocator {
    uint32_t count;  // 0x10
};

// Releases every element, optionally frees the block, and resets the count.
// src: reasoned name
void FUN_142763070(RefArray* self, bool freeMemory)
{
    RefObject** data = (RefObject**)self->data;
    if (data == NULL)
        return;

    uint32_t count = self->count;
    if (count != 0) {
        uint64_t remaining = count;
        do {
            RefObject* object = *data;
            if (object != NULL &&
                _InterlockedDecrement(&object->refCount) == 0) {
                FUN_14271b7e0(object);

                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                ((MemoryManager*)DAT_1438cc980)->Deallocate(object, false);
            }
            ++data;
        } while (--remaining != 0);
    }

    if (freeMemory)
        self->Deallocate();
    self->count = 0;
}
}   // namespace f4m_142763070

// @f4 0x142763120
namespace f4m_142763120 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct NameHolder;
void FUN_1426f0960(NameHolder* holder);

struct NameHolder {
    __forceinline ~NameHolder() {
        FUN_1426f0960(this);
    }

    void* data;
};

struct NamedItem {
    uint64_t unk00;
    NameHolder name;
};

struct NamedItemArray {
    void FUN_142763120(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Destroys and frees every item, then empties the array.
void NamedItemArray::FUN_142763120(bool release) {
    NamedItem** items = static_cast<NamedItem**>(allocator.data);
    if (items) {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i) {
            NamedItem* item = items[i];
            if (item) {
                item->name.~NameHolder();
                GetMemoryManager()->Deallocate(item, false);
            }
        }
        if (release) {
            allocator.Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_142763120

// @f4 0x1427632d0
namespace f4m_1427632d0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

// Reference-counted payload with a non-virtual destructor and heap delete.
struct SharedData_FUN_142703a20 {
    volatile long refCount;

    ~SharedData_FUN_142703a20() throw();

    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(memory, false);
    }
};

// Reference-counted object with a virtual destructor.
class RefObject_1427632d0 {
public:
    virtual ~RefObject_1427632d0() throw();

    volatile long refCount;
};

struct DequeEntry_1427632d0 {
    uint64_t key;
    SharedData_FUN_142703a20* data;
    RefObject_1427632d0* object;

    ~DequeEntry_1427632d0() throw() {
        RefObject_1427632d0* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            delete o;
        SharedData_FUN_142703a20* d = data;
        if (d && _InterlockedDecrement(&d->refCount) == 0)
            delete d;
    }
};

struct DequeBlock_1427632d0 {
    DequeEntry_1427632d0 entries[32];
    DequeBlock_1427632d0* next;
};

// Paged deque of entries (blocks of 32, spare blocks kept for reuse).
struct BlockDeque_1427632d0 {
    typedef DequeBlock_1427632d0 Block;

    void* allocator;
    Block* firstBlock;          // 0x08
    Block** lastLink;           // 0x10
    Block* lastBlock;           // 0x18
    Block* spareBlocks;         // 0x20
    DequeEntry_1427632d0* back; // 0x28
    DequeEntry_1427632d0* front;// 0x30
    uint32_t count;             // 0x38

    void FUN_141b138c0(Block* block) throw();
    void FUN_1427632d0(bool release);
};

void BlockDeque_1427632d0::FUN_1427632d0(bool release) {
    while (count != 0) {
        front->~DequeEntry_1427632d0();
        Block* first = firstBlock;
        ++front;
        if (front >= first->entries + 32) {
            Block* next = first->next;
            if (first == lastBlock) {
                back = 0;
                front = 0;
                lastLink = &firstBlock;
                lastBlock = 0;
            } else {
                front = next->entries;
            }
            if (release) {
                FUN_141b138c0(first);
            } else {
                first->next = spareBlocks;
                spareBlocks = firstBlock;
            }
            firstBlock = next;
        }
        --count;
    }

    while (firstBlock != 0) {
        Block* next = firstBlock->next;
        if (firstBlock == lastBlock) {
            back = 0;
            front = 0;
            lastLink = &firstBlock;
            lastBlock = 0;
        } else {
            front = next->entries;
        }
        if (release) {
            FUN_141b138c0(firstBlock);
        } else {
            firstBlock->next = spareBlocks;
            spareBlocks = firstBlock;
        }
        firstBlock = next;
    }

    lastBlock = 0;
    back = 0;
    front = 0;
    lastLink = &firstBlock;
    if (release) {
        while (spareBlocks != 0) {
            Block* next = spareBlocks->next;
            FUN_141b138c0(spareBlocks);
            spareBlocks = next;
        }
    }
}
}   // namespace f4m_1427632d0

// @f4 0x142763480
namespace f4m_142763480 {
// src: checked FO4 owned-array teardown reference; target count1 inline storage, low-bit tagging, ownership query/destructor and heap bindings recovered independently.
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Heap DAT_1438cc980;
inline void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}struct Item{int FUN_1426ed210();void FUN_1426ebfa0();};struct Storage{uintptr_t* entries;void FUN_142761180(unsigned);};struct Object{unsigned count,field4;Storage storage;void FUN_142763480();};
void Object::FUN_142763480(){if(count==1){storage.FUN_142761180(0);count=0;}else if(count>1){for(unsigned i=0;i<count;++i){uintptr_t& slot=storage.entries[i];slot&=~(uintptr_t)1;Item* p=(Item*)slot;if(p&&p->FUN_1426ed210()==0){p->FUN_1426ebfa0();Free(p);}}Free(storage.entries);count=0;}else count=0;}
}   // namespace f4m_142763480

// @f4 0x142763570
namespace f4m_142763570 {
// FUN_142763570: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_142763570 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_142763570 {
    void FUN_142763570();

    uint64_t         table[0x100];  // 000
    Bucket_142763570 buckets[4];    // 800
};

void Object_142763570::FUN_142763570()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_142763570

// @f4 0x1427635b0
namespace f4m_1427635b0 {
// One entry of the ring: 24 bytes, stepped over by this routine.
struct RingEntry {
    uint64_t words[3];
};

// Fixed block of 32 entries, its current cursor and a pending counter.
struct EntryRing {
    uint8_t reserved00[0x08];
    RingEntry* blockBegin;
    uint8_t reserved10[0x20];
    RingEntry* cursor;
    uint32_t pending;
};

void FUN_14275c820(RingEntry* entry);
void FUN_14276a5e0(EntryRing* self, bool flag);

// Consumes the entry at the cursor and advances it, refilling the ring once it runs past the block.
void FUN_1427635b0(EntryRing* self, bool flag)
{
    FUN_14275c820(self->cursor);
    self->cursor++;
    if (self->cursor >= self->blockBegin + 32) {
        FUN_14276a5e0(self, flag);
    }
    self->pending--;
}
}   // namespace f4m_1427635b0

// @f4 0x142763600
namespace f4m_142763600 {
struct Node_142763600 {
    char pad[0x30];
    Node_142763600* next;
};

struct Table_142763600 {
    char pad0[8];
    uint32_t count;
    char pad1[4];
    char member[8];
    Node_142763600* head;
    void FUN_14274e9a0(void* member, void* out, bool flag) throw();
    void FUN_141b138c0(Node_142763600* node) throw();
    void FUN_142763600(bool flag);
};

void Table_142763600::FUN_142763600(bool flag) {
    char tmp;
    FUN_14274e9a0(member, &tmp, flag);
    if (flag) {
        Node_142763600* n = head;
        while (n) {
            Node_142763600* cur = n;
            n = cur->next;
            FUN_141b138c0(cur);
        }
    }
    count = 0;
}
}   // namespace f4m_142763600

// @f4 0x1427636e0
namespace f4m_1427636e0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock_1427636e0
{
    volatile long refCount;
};

// An object holding a reference-counted block at +0xa0.
struct BlockOwner_1427636e0
{
    uint64_t unk00[20];
    RefCountedBlock_1427636e0* block;
};

void FUN_142703a20(RefCountedBlock_1427636e0* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Detaches the held block; the last owner runs its finaliser and hands the
// block to the default allocator.
void FUN_1427636e0(BlockOwner_1427636e0* owner)
{
    RefCountedBlock_1427636e0* object = owner->block;
    if (object == nullptr)
        return;

    owner->block = nullptr;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_142703a20(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1427636e0

// @f4 0x1427637c0
namespace f4m_1427637c0 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_1427637c0(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_1427637c0

// @f4 0x142763810
namespace f4m_142763810 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_142763810(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_142763810

// @f4 0x142763890
namespace f4m_142763890 {
struct Object_142763890 {
    char pad00[0x18];
    void* extra;  // 18
};
void FUN_142758bd0(Object_142763890* object, void* first, void* second);

// Constructs the object (when there is one) through FUN_142758bd0, then stores extra at +0x18.
void FUN_142763890(Object_142763890* object, void* extra, void* first, void* second)
{
    if (object) {
        FUN_142758bd0(object, first, second);
        object->extra = extra;
    }
}
}   // namespace f4m_142763890

// @f4 0x142763900
namespace f4m_142763900 {
struct Object_142763900 {
    void* first;   // 00
    void* second;  // 08
    void* extra;   // 10
};
void FUN_1426ed160(void* second);

// Constructs the object (when there is storage): both pointers (a reference added to the second through FUN_1426ed160) and extra.
void FUN_142763900(Object_142763900* object, void* extra, void** first, void** second)
{
    if (object) {
        object->first = *first;
        object->second = *second;
        if (*second) {
            FUN_1426ed160(*second);
        }
        object->extra = extra;
    }
}
}   // namespace f4m_142763900

// @f4 0x1427639a0
namespace f4m_1427639a0 {
// src: reasoned name — intrusive, lock-protected free-list push.

struct ListNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ListNode* next;   // 0x18
};

struct ListHead {
    void* vtbl;        // 0x00
    BSSpinLock lock;   // 0x08
    ListNode* head;    // 0x10
};

void FUN_14275c820(ListNode* node);

void FUN_1427639a0(ListHead* self, ListNode** slot)
{
    FUN_14275c820(*slot);

    while (_InterlockedCompareExchange((long*)&self->lock, 1, 0) != 0) {
    }
    _mm_mfence();

    (*slot)->next = self->head;
    self->head = *slot;
    *slot = NULL;

    _mm_mfence();
    _InterlockedCompareExchange((long*)&self->lock, 0, 1);
}
}   // namespace f4m_1427639a0

// @f4 0x142763a00
namespace f4m_142763a00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763a00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763a00

// @f4 0x142763a40
namespace f4m_142763a40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763a40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763a40

// @f4 0x142763a80
namespace f4m_142763a80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763a80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763a80

// @f4 0x142763ac0
namespace f4m_142763ac0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763ac0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763ac0

// @f4 0x142763b00
namespace f4m_142763b00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763b00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763b00

// @f4 0x142763b40
namespace f4m_142763b40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763b40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763b40

// @f4 0x142763b80
namespace f4m_142763b80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763b80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763b80

// @f4 0x142763bc0
namespace f4m_142763bc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763bc0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763bc0

// @f4 0x142763c00
namespace f4m_142763c00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763c00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763c00

// @f4 0x142763c40
namespace f4m_142763c40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763c40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763c40

// @f4 0x142763c80
namespace f4m_142763c80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142763c80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763c80

// @f4 0x142763cf0
namespace f4m_142763cf0 {
void FUN_141b138c0(void);

void FUN_142763cf0(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_142763cf0

// @f4 0x142763d60
namespace f4m_142763d60 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void FUN_142763d60(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_142763d60

// @f4 0x142763db0
namespace f4m_142763db0 {
struct FixedString
{
    const char* text;
};

struct ReferencedObject
{
    virtual void Destroy(uint32_t deletionFlags);

    volatile long references;
};

struct ResourceBinding
{
    FixedString name;
    ReferencedObject* resource;
    void* binding;
};

void FUN_141b41e60(FixedString* name);

void FUN_142763db0(ResourceBinding* entry)
{
    entry->binding = 0;
    ReferencedObject* resource = entry->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        resource->Destroy(1);
    return FUN_141b41e60(&entry->name);
}
}   // namespace f4m_142763db0

// @f4 0x142763f50
namespace f4m_142763f50 {
class MemoryManager {
public:
    void FUN_141b0f450(unsigned*);
    void Deallocate(void*, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

namespace BSScript {
class Object {
public:
    unsigned FUN_1426ed210();
    void FUN_1426ebfa0();

    ~Object() { FUN_1426ebfa0(); }
    static void operator delete(void* object)
    {
        if (DAT_1438cce00 != 2)
            DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
        DAT_1438cc980.Deallocate(object, false);
    }
};
}

template<class T>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && object->FUN_1426ed210() == 0)
            delete object;
    }
};

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    struct QueuedUnbindRefs {
        BSTSmartPointer<Object> obj;
        unsigned refCount;
    };
};
} }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x142763f50
void BSTArray<BSScript::Internal::VirtualMachine::QueuedUnbindRefs, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSScript::Internal::VirtualMachine::QueuedUnbindRefs QueuedUnbindRefs;
    QueuedUnbindRefs* next = static_cast<QueuedUnbindRefs*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~QueuedUnbindRefs();
}
}   // namespace f4m_142763f50

// @f4 0x142763fe0
namespace f4m_142763fe0 {
// A reference-counted object whose count is its first field.  src: reasoned name
struct RefObject {
    volatile long refCount;  // 0x00
};

// A reference-counted payload whose count sits at +0x08.  src: reasoned name
struct Payload {
    uint8_t pad000[0x08];
    volatile long refCount;  // 0x08
};

// One table slot: a payload and a reference-counted object.  src: reasoned name
struct Slot {
    RefObject* object;  // 0x00
    Payload* payload;   // 0x08
};

// The table whose slots start at +0x08.  src: reasoned name
struct SlotTable {
    uint8_t pad000[0x08];
    Slot* slots;  // 0x08
};

extern "C" void FUN_142703a20(RefObject* object);

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void FUN_141b0f450(void* manager, int* state);

// Releases the payload and the object of each of the count slots from the given index.
// src: reasoned name
void FUN_142763fe0(SlotTable* self, uint32_t index, uint32_t count)
{
    Slot* slot = &self->slots[index];
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        Payload* payload = slot->payload;
        if (payload != NULL && _InterlockedDecrement(&payload->refCount) == 0) {
            void** vtbl = *(void***)payload;
            ((void (*)(Payload*, uint32_t))vtbl[0])(payload, 1);
        }

        RefObject* object = slot->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0) {
            FUN_142703a20(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(object, false);
        }

        ++slot;
    } while (--remaining);
}
}   // namespace f4m_142763fe0
