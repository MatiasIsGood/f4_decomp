// src/f4staging/f4blk_140180000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"

// @f4 0x14018b0d0
namespace f4m_14018b0d0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_14018b0d0(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_14018b0d0

// @f4 0x14018b190
namespace f4m_14018b190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14018b190(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_14018b190

// @f4 0x14018b230
namespace f4m_14018b230 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual __int64 Unk_02();
};

extern unsigned char DAT_145a05ea8[];
void FUN_140732200(__int64);

int FUN_14018b230(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    unsigned int value2;
    ptr = *(__int64*)obj2;
    if (ptr != 0) {
        if (((VObject*)ptr)->Unk_02() == (__int64)DAT_145a05ea8) {
            value = *(__int64*)obj;
            ptr2 = *(__int64*)obj2;
            if (value != 0) {
                if (value != *(__int64*)((char*)ptr2 + 0x48)) {
                    value2 = 0;
                    goto done;
                }
            }
            value2 = 1;
            done:
            *(unsigned char*)obj3 = (unsigned char)value2;
            if ((unsigned char)value2 != 0) {
                FUN_140732200(ptr2);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14018b230

// @f4 0x14018b2a0
namespace f4m_14018b2a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14018a790(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_14018b2a0(void* apArg1, int apArg2)
{
    FUN_14018a790(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_14018b2a0

// @f4 0x14018b300
namespace f4m_14018b300 {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArray::Add(uint32_t&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(static_cast<uint32_t&&>(item));
    return index;
}
}   // namespace f4m_14018b300

// @f4 0x14018b370
namespace f4m_14018b370 {
struct NiRTTI;
extern const NiRTTI DAT_1458d4668;

class BGSDecalNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BGSDecalNode::GetRTTI() const
{
    return &DAT_1458d4668;
}
}   // namespace f4m_14018b370

// @f4 0x14018b380
namespace f4m_14018b380 {
// movzx eax, byte ptr [rcx + 0xca]. // src: reasoned name

unsigned char FUN_14018b380(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xca);
}
}   // namespace f4m_14018b380

// @f4 0x14018b390
namespace f4m_14018b390 {
class BGSDecalNode;

BGSDecalNode* FUN_14018b390(BGSDecalNode* self)
{
    return self;
}
}   // namespace f4m_14018b390

// @f4 0x14018b3a0
namespace f4m_14018b3a0 {
class BGSDecalNode;

BGSDecalNode* FUN_14018b3a0(BGSDecalNode* self)
{
    return self;
}
}   // namespace f4m_14018b3a0

// @f4 0x14018b3b0
namespace f4m_14018b3b0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    unsigned char padb8;
    unsigned char padb9;
    unsigned char padba;
    unsigned char padbb;
    unsigned int unkbc;
};

unsigned int FUN_14018b3b0(C* self)
{
    return self->unkbc;
}
}   // namespace f4m_14018b3b0

// @f4 0x14018b3c0
namespace f4m_14018b3c0 {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(uint) */);
}
}   // namespace f4m_14018b3c0

// @f4 0x14018b460
namespace f4m_14018b460 {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14018b460(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void UintArray::FUN_14018b460(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(uint) */);
    size -= count;
}
}   // namespace f4m_14018b460

// @f4 0x14018b4c0
namespace f4m_14018b4c0 {
uint64_t * FUN_14018b4c0(uint64_t *argument1)



{

  *argument1 = 0xffffff00ffffff;

  argument1[1] = 0xffffff00ffffff;

  argument1[2] = 0xffffff00ffffff;

  *(uint32_t *)(argument1 + 3) = 0;

  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x3f800000;

  return argument1;

}
}   // namespace f4m_14018b4c0

// @f4 0x14018b4f0
namespace f4m_14018b4f0 {
void FUN_1401317f0(void*, void*, int);

void FUN_14018b4f0(void* apArg1, void* apArg2)
{
    FUN_1401317f0(apArg2, apArg1, 0x20);
}
}   // namespace f4m_14018b4f0

// @f4 0x14018b510
namespace f4m_14018b510 {
struct Record_14018b510
{
    void* first;        // 0x00
    void* second;       // 0x08
    void* third;        // 0x10
    uint32_t value;     // 0x18
};

// Copies the record.
void FUN_14018b510(Record_14018b510* destination, const Record_14018b510* source)
{
    destination->first = source->first;
    destination->second = source->second;
    destination->third = source->third;
    destination->value = source->value;
}
}   // namespace f4m_14018b510

// @f4 0x14018b540
namespace f4m_14018b540 {
extern "C" {
    int32_t FUN_142936d3e(const void* param1, const void* param2, size_t param3);
}

bool FUN_14018b540(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = FUN_142936d3e(param_rdi, param_rsi, compare_size);
    
    return (result != 0);
}
}   // namespace f4m_14018b540

// @f4 0x14018b5e0
namespace f4m_14018b5e0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14018b5e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14018b5e0

// @f4 0x14018b630
namespace f4m_14018b630 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14018b630(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14018b630

// @f4 0x14018b680
namespace f4m_14018b680 {
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

struct StoredArray_14018b680 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_14018b680() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

class QueuedTaskBase_FUN_141ca4c30
{
public:
    virtual ~QueuedTaskBase_FUN_141ca4c30() throw();
    char pad[0x38];
};

// src: RTTI (vtable ??_7QueuedPromoteReferencesTask@@6B@)
class QueuedPromoteReferencesTask : public QueuedTaskBase_FUN_141ca4c30
{
public:
    virtual ~QueuedPromoteReferencesTask();

    StoredArray_14018b680 first;    // 0x40
    StoredArray_14018b680 second;   // 0x58
};

QueuedPromoteReferencesTask::~QueuedPromoteReferencesTask()
{
}
}   // namespace f4m_14018b680

// @f4 0x14018b710
namespace f4m_14018b710 {
extern uint8_t DAT_145c05fe4;
extern void* DAT_1458d0888;

struct Owner_14018b710 {
    uint8_t unk00[0x40];
    uint8_t unk40[0x18];
    uint8_t unk58[0x18];
    void* unk70;
};

bool FUN_141b6d6c0();
void FUN_14018b9d0(void* context, void* a, void* b, void* c);

void FUN_14018b710(Owner_14018b710* owner)
{
    uint8_t saved = 1;
    if (FUN_141b6d6c0())
    {
        saved = DAT_145c05fe4;
        DAT_145c05fe4 = 0;
    }

    FUN_14018b9d0(DAT_1458d0888, &owner->unk40, owner->unk70, &owner->unk58);

    bool stillSet = FUN_141b6d6c0();
    uint8_t current = DAT_145c05fe4;
    DAT_145c05fe4 = stillSet ? saved : current;
}
}   // namespace f4m_14018b710

// @f4 0x14018b780
namespace f4m_14018b780 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14018e690(void*);

void FUN_14018b780(Object* apArg1)
{
    FUN_14018e690(&apArg1->m40);
}
}   // namespace f4m_14018b780

// @f4 0x14018b790
namespace f4m_14018b790 {
extern void* DAT_1458d0888;
void FUN_14018c460(void*, void*);

void FUN_14018b790(void* apArg1)
{
    FUN_14018c460(DAT_1458d0888, apArg1);
}
}   // namespace f4m_14018b790

// @f4 0x14018b7b0
namespace f4m_14018b7b0 {
extern void* DAT_1458d0888;
void FUN_14018c510(void*, void*);

void FUN_14018b7b0(void* apArg1)
{
    FUN_14018c510(DAT_1458d0888, apArg1);
}
}   // namespace f4m_14018b7b0

// @f4 0x14018b7d0
namespace f4m_14018b7d0 {
// Cancels the task: unless the state is 5, the object at DAT_1458d0888 drops it (FUN_14018c510).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class QueuedPromoteReferencesTask;

// The object at DAT_1458d0888 (its type is not named by an allowed source)
class Unknown1458d0888
{
public:
    void FUN_14018c510(QueuedPromoteReferencesTask* task);
};

extern Unknown1458d0888* DAT_1458d0888;

// src: RTTI (IOTask)
class IOTask
{
public:
    virtual ~IOTask();
};

// src: RTTI (QueuedPromoteReferencesTask; IOTask first)
class QueuedPromoteReferencesTask : public IOTask
{
public:
    void FUN_14018b7d0(int32_t state, void* data);   // IOTask slot 04 of the symbol map's QueuedPromoteReferencesTask vtable
};

void QueuedPromoteReferencesTask::FUN_14018b7d0(int32_t state, void*)
{
    if (state != 5)
        DAT_1458d0888->FUN_14018c510(this);
}
}   // namespace f4m_14018b7d0

// @f4 0x14018b7f0
namespace f4m_14018b7f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" long volatile DAT_145fff094;
extern "C" long volatile DAT_145fff098;

enum BS_TASK_STATE : int;

class IOTask {
public:
    virtual void GenerateKey_14018b7f0();

protected:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint16_t serialLow;
            uint16_t serialHigh;
            uint8_t type;
            uint8_t priority;
        } keyFields;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class CellLoaderTask : public IOTask {
public:
    void GenerateKey_14018b7f0() override;
};

// src: PC_PDB_2019 0x14018b7f0
void CellLoaderTask::GenerateKey_14018b7f0()
{
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = keyFields.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    iKey = (int64_t(serial) << 16) + (uint64_t(priority) << 56) + static_cast<unsigned short>(sequence);
}
}   // namespace f4m_14018b7f0

// @f4 0x14018b830
namespace f4m_14018b830 {
// The two dwords at +0x18, also read as one qword.  src: reasoned name
union Pair
{
    struct { volatile uint32_t a; volatile uint32_t b; };
    volatile uint64_t q;
};

// The constructed array holder.  src: reasoned name
struct Object
{
    BSTArrayHeapAllocator alloc;   // +0x00
    BSTArrayBase         base;     // +0x10
    uint32_t             pad14;    // +0x14
    Pair                 pair18;   // +0x18
    uint32_t             field20;  // +0x20
};

// Initialises an array allocator.  src: BSTArray
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
// Initialises an array size.  src: BSTArray
extern "C" void FUN_141b10d00(BSTArrayBase* base);
// The last constructed holder.  src: reasoned name
extern "C" Object* DAT_1458d0888;

// Constructs the holder and its array.  src: reasoned name
Object* FUN_14018b830(Object* self)
{
    DAT_1458d0888 = self;
    FUN_141b10fd0(&self->alloc);
    FUN_141b10d00(&self->base);
    self->pair18.a = 0;
    self->pair18.b = 0;
    uint64_t v = self->pair18.q;
    (void)v;
    self->field20 = 0;
    return self;
}
}   // namespace f4m_14018b830

// @f4 0x14018b870
namespace f4m_14018b870 {
extern void* DAT_1458d0888;
void FUN_14018e050();

void FUN_14018b870()
{
    FUN_14018e050();
    DAT_1458d0888 = 0;
}
}   // namespace f4m_14018b870

// @f4 0x14018b890
namespace f4m_14018b890 {
// The thread's memory-context id (the .tls slot the heap routes allocations through).
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// The manager's instance pointer (set by the singleton base) and the manager pointer.
extern void* DAT_1458d0888;
extern void* DAT_1458d46a0;

class BGSDynamicPersistenceManager;

// The engine heap.
class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* heap, unsigned int* state);
    friend class BGSDynamicPersistenceManager;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// The array constructors are not in the shared headers yet; call them by placeholder.
extern void FUN_141b10fd0(void* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern void FUN_141b10d00(void* base);       // BSTArrayBase::BSTArrayBase

// The manager's task queue: BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>.
// Stand-in: the shared headers do not carry the full BSTArray template yet.
struct TaskQueueArray {
    BSTArrayHeapAllocator TaskHeapAllocator;   // the block and its capacity
    BSTArrayBase TaskCount;                     // the element count
};

class BGSDynamicPersistenceManager {
public:
    static void Create();

private:
    TaskQueueArray TaskArray;     // the queued promotion tasks
    union {
        BSSpinLock TaskArrayLock;                    // guards TaskArray
        volatile unsigned __int64 TaskArrayLockPair; // the lock's two words, read as one
    };
    volatile int iPauseCount;     // pauses promotion while non-zero
};

// The saved memory-context id for the duration of a guarded allocation.
struct SavedMemoryContext {
    unsigned int id;
};

// src: PC_PDB_2019 0x14018b890
void BGSDynamicPersistenceManager::Create()
{
    SavedMemoryContext saved;
    saved.id = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    BGSDynamicPersistenceManager* mgr = (BGSDynamicPersistenceManager*)DAT_1438cc980.Allocate(sizeof(BGSDynamicPersistenceManager), 0, false);
    if (mgr)
    {
        DAT_1458d0888 = mgr;
        FUN_141b10fd0(&mgr->TaskArray);
        FUN_141b10d00(&mgr->TaskArray.TaskCount);
        mgr->TaskArrayLock.owningThread = 0;
        mgr->TaskArrayLock.lockCount = 0;
        mgr->TaskArrayLockPair;
        mgr->iPauseCount = 0;
        DAT_1458d46a0 = mgr;
    }
    else
    {
        DAT_1458d46a0 = mgr;
    }
    DAT_146a8c9c0 = saved.id;
}
}   // namespace f4m_14018b890

// @f4 0x14018b960
namespace f4m_14018b960 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1458d0888;
extern void* DAT_1458d46a0;

void FUN_14018e050(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_14018b960()
{
    void* value = DAT_1458d46a0;
    if (value != 0) {
        FUN_14018e050(value);
        DAT_1458d0888 = 0;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
    DAT_1458d46a0 = 0;
}
}   // namespace f4m_14018b960
