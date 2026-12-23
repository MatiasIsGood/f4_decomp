// src/f4staging/f4blk_140cb0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140cbf070
namespace f4m_140cbf070 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cbf070 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cbf070 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cbf070* DAT_1458d08a0;
// Queue an entry on the manager's pending list.
void FUN_1400ee940(void* list, Entry140cbf070* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140cbf070(void* context, Entry140cbf070** item)
{
    EntryManager140cbf070* manager = DAT_1458d08a0;
    Entry140cbf070* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400ee940(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cbf070

// @f4 0x140cbf0c0
namespace f4m_140cbf0c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cbf0c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbf0c0

// @f4 0x140cbf140
namespace f4m_140cbf140 {
// Does nothing (an empty override or callback).
void FUN_140cbf140()
{
}
}   // namespace f4m_140cbf140

// @f4 0x140cbf150
namespace f4m_140cbf150 {
// Does nothing (an empty override or callback).
void FUN_140cbf150()
{
}
}   // namespace f4m_140cbf150

// @f4 0x140cbf160
namespace f4m_140cbf160 {
void FUN_141b63210(uint32_t, uint32_t);
void FUN_141b50520(char*);
extern char* DAT_145a6bd30;
extern void* DAT_142c172a0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbf160(char* arg0, uint32_t arg1)
{
    uint32_t value1 = 5 - 4;
    FUN_141b63210(value1, 5);
    char* value3 = DAT_145a6bd30;
    char* value4 = *reinterpret_cast<char**>((value3 + 0x8));
    uint32_t value5 = arg1 | 0xffffffff;
    reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(DAT_142c172a0)(value4, value5, 0);
    FUN_141b50520(value3);
}
}   // namespace f4m_140cbf160

// @f4 0x140cbf1a0
namespace f4m_140cbf1a0 {
extern "C" void FUN_140f9bdb0(void* self);
extern "C" void FUN_1407d77f0(float value);
extern "C" void* FUN_1403b49a0(void* self);
extern "C" void FUN_141d6c840();
extern "C" void FUN_141b50500(void* self, uint32_t a, uint32_t b);

extern "C" void* DAT_1459d6e08;
extern "C" float DAT_146542c2c;
extern "C" void* DAT_145aa4288;
extern "C" void* DAT_1458d0a90;
extern "C" void* DAT_145a6bd30;

extern "C" void FUN_140cbf1a0()
{
    FUN_140f9bdb0(DAT_1459d6e08);
    FUN_1407d77f0(DAT_146542c2c);

    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(DAT_145aa4288) + 0x58);
    void* world;
    if (cell != nullptr) {
        world = FUN_1403b49a0(cell);
    } else {
        world = *reinterpret_cast<void**>(DAT_1458d0a90);
    }

    if (world != nullptr) {
        FUN_141d6c840();
        void** vtbl = *reinterpret_cast<void***>(world);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x28])(world, 0);
    }

    FUN_141b50500(DAT_145a6bd30, 0, 0);
}
}   // namespace f4m_140cbf1a0

// @f4 0x140cbf220
namespace f4m_140cbf220 {
void FUN_1403e1150();

void FUN_140cbf220(void)
{
    FUN_1403e1150();
    return;
}
}   // namespace f4m_140cbf220

// @f4 0x140cbf230
namespace f4m_140cbf230 {
void FUN_140cbf9b0(int, void*);

void FUN_140cbf230(void* apArg1)
{
    FUN_140cbf9b0(0, apArg1);
}
}   // namespace f4m_140cbf230

// @f4 0x140cbf240
namespace f4m_140cbf240 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void FUN_140cbf240(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140cbf240

// @f4 0x140cbf270
namespace f4m_140cbf270 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_140cc0490(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_140cbf270(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_140cc0490(sink->target, node, index);
    }
}
}   // namespace f4m_140cbf270

// @f4 0x140cbf4a0
namespace f4m_140cbf4a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140cbf4a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140cbf4a0

// @f4 0x140cbf580
namespace f4m_140cbf580 {
// src: PC_PDB_2019 0x140cbf580
// JobListManager::ManagerJL::ManagerJL (Game/Misc/JobListManager.cpp): a job list that signals its own "jobs done"
// event flag, with no end function yet.

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes, int bManualReset,
                                                              int bInitialState, const char* lpName);

// src: PC_PDB_2019 (BSEventFlag)
class BSEventFlag
{
public:
    BSEventFlag() { hEvent = CreateEventA(0, 0, 0, 0); }

    void* hEvent;
};

namespace BSJobs
{
    // src: PC_PDB_2019 (BSJobs::JobList, reduced)
    class JobList
    {
    public:
        JobList(const BSFixedString& arName, unsigned char aPriority, unsigned int aNumThreads, unsigned int auiMaxJobs,
                unsigned int auiMaxSyncs, bool abStatic, BSEventFlag* apDoneFlag, bool abUnk);

        void* pImpl;   // 00
    };
}

namespace JobListManager
{
    struct JOBFUNC;

    // src: PC_PDB_2019 (JobListManager::ManagerJL)
    class ManagerJL : public BSJobs::JobList
    {
    public:
        ManagerJL(const BSFixedString& arName, unsigned char aPrioritiy, unsigned int aNumThreads, unsigned int auiMaxJobs,
                  unsigned int auiMaxSyncs, bool abStatic);

        BSEventFlag JobsDone;        // 08
        const JOBFUNC* pEndFunc;     // 10
    };

    ManagerJL::ManagerJL(const BSFixedString& arName, unsigned char aPrioritiy, unsigned int aNumThreads,
                         unsigned int auiMaxJobs, unsigned int auiMaxSyncs, bool abStatic)
        : BSJobs::JobList(arName, aPrioritiy, aNumThreads, auiMaxJobs, auiMaxSyncs, abStatic, &JobsDone, false),
          pEndFunc(0)
    {
    }
}
}   // namespace f4m_140cbf580

// @f4 0x140cbf6c0
namespace f4m_140cbf6c0 {
struct JobListManager_ManagerJL;  // JobListManager::ManagerJL
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<JobListManager::ManagerJL*, BSTArrayHeapAllocator>
struct JobListManager_ManagerJLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140cbf6c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void JobListManager_ManagerJLPtrArray::FUN_140cbf6c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140cbf6c0

// @f4 0x140cbf760
namespace f4m_140cbf760 {
void FUN_141b50370(char*);
void FUN_141b0f450(char*, uint32_t*);
void FUN_141b0f2e0(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_142c17508;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbf760(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x8));
        reinterpret_cast<void (*)(char*)>(DAT_142c17508)(value2);
        FUN_141b50370(value1);
        uint32_t value5 = DAT_1438cce00;
        if (value5 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value1, 0);
    }
}
}   // namespace f4m_140cbf760

// @f4 0x140cbf7c0
namespace f4m_140cbf7c0 {
void FUN_141b50370(char*);
extern void* DAT_142c17508;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cbf7c0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    reinterpret_cast<void (*)(char*)>(DAT_142c17508)(value1);
    FUN_141b50370(arg0);
}
}   // namespace f4m_140cbf7c0

// @f4 0x140cbf7e0
namespace f4m_140cbf7e0 {
void FUN_141b159c0(char*);
extern char DAT_142d35458[];
extern char* DAT_145a6bd88;
extern void* DAT_142c17508;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cbf7e0(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d35458;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    reinterpret_cast<void (*)(char*)>(DAT_142c17508)(value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x58));
    reinterpret_cast<void (*)(char*)>(DAT_142c17508)(value3);
    DAT_145a6bd88 = 0;
    FUN_141b159c0(arg0);
}
}   // namespace f4m_140cbf7e0

// @f4 0x140cbf820
namespace f4m_140cbf820 {
void FUN_140cc0970(void*, int);

void* FUN_140cbf820(void* apArg1)
{
    FUN_140cc0970(apArg1, 0);
    return apArg1;
}
}   // namespace f4m_140cbf820

// @f4 0x140cbf8e0
namespace f4m_140cbf8e0 {
void FUN_141b63210(uint32_t, uint32_t);
void FUN_141b50520(char*);
extern char* DAT_145a6bd30;
extern void* DAT_142c172a0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbf8e0(char* arg0, uint32_t arg1)
{
    uint32_t value1 = 5 - 4;
    FUN_141b63210(value1, 5);
    char* value3 = DAT_145a6bd30;
    char* value4 = *reinterpret_cast<char**>((value3 + 0x8));
    uint32_t value5 = arg1 | 0xffffffff;
    reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(DAT_142c172a0)(value4, value5, 0);
    FUN_141b50520(value3);
}
}   // namespace f4m_140cbf8e0

// @f4 0x140cbf920
namespace f4m_140cbf920 {
class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

// Context holding the current cell at offset 0x58.
struct CellContext {
    void* unk00;
    void* unk01;
    void* unk02;
    void* unk03;
    void* unk04;
    void* unk05;
    void* unk06;
    void* unk07;
    void* unk08;
    void* unk09;
    void* unk0a;
    TESObjectCELL* cell;
};

// Vtable layout: the dispatched method lives at offset 0x140.
struct HavokVTable {
    void* fn00;
    void* fn01;
    void* fn02;
    void* fn03;
    void* fn04;
    void* fn05;
    void* fn06;
    void* fn07;
    void* fn08;
    void* fn09;
    void* fn0a;
    void* fn0b;
    void* fn0c;
    void* fn0d;
    void* fn0e;
    void* fn0f;
    void* fn10;
    void* fn11;
    void* fn12;
    void* fn13;
    void* fn14;
    void* fn15;
    void* fn16;
    void* fn17;
    void* fn18;
    void* fn19;
    void* fn1a;
    void* fn1b;
    void* fn1c;
    void* fn1d;
    void* fn1e;
    void* fn1f;
    void* fn20;
    void* fn21;
    void* fn22;
    void* fn23;
    void* fn24;
    void* fn25;
    void* fn26;
    void* fn27;
    void (*dispatch)(void* self, int flags);
};

extern void* DAT_1459d6e08;
extern "C" void FUN_140f9bdb0(void* p);
extern "C" void FUN_1407d77f0(float amount);
extern float DAT_146542c2c;
extern CellContext* DAT_145aa4288;
extern bhkWorld** DAT_1458d0a90;
extern void* DAT_145a6bd30;

extern "C" void FUN_141d6c840();
extern "C" void FUN_141b50500(void* target, int a, int b);

// Named after its address; no provenance is known for this entry point.
void FUN_140cbf920() {
    FUN_140f9bdb0(DAT_1459d6e08);
    FUN_1407d77f0(DAT_146542c2c);

    TESObjectCELL* cell = DAT_145aa4288->cell;
    bhkWorld* world;
    if (cell)
        world = cell->GetHavokWorld();
    else
        world = *DAT_1458d0a90;

    if (world) {
        FUN_141d6c840();
        HavokVTable* vt = *(HavokVTable**)world;
        vt->dispatch(world, 0);
    }

    return FUN_141b50500(DAT_145a6bd30, 0, 0);
}
}   // namespace f4m_140cbf920

// @f4 0x140cbf9b0
namespace f4m_140cbf9b0 {
struct Type_145a6bd40;

struct Type_145a6bd40
{
	unsigned __int64 a0[1];
};

extern unsigned __int64 DAT_145aa4278;
extern unsigned int DAT_145a6bcd8;
extern Type_145a6bd40* DAT_145a6bd40;
extern unsigned int DAT_145a6bce0;
extern unsigned int DAT_145a6bcd4;
extern unsigned int DAT_145a6bcd0;
void FUN_141b63170(unsigned int);
void FUN_1403ac480(unsigned int);
void FUN_140f0c4b0();
void FUN_1403c95c0();
void FUN_140d3a560(unsigned __int64);
void FUN_141b50520(unsigned __int64);
void FUN_140d39c70(unsigned __int64);

void FUN_140cbf9b0()
{
	FUN_141b63170(1);
	FUN_1403ac480(0);
	FUN_140f0c4b0();
	FUN_1403c95c0();
	FUN_140d3a560(DAT_145aa4278);
	FUN_141b50520(DAT_145a6bd40->a0[(unsigned __int64)DAT_145a6bcd8]);
	FUN_141b50520(DAT_145a6bd40->a0[(unsigned __int64)DAT_145a6bce0]);
	FUN_141b50520(DAT_145a6bd40->a0[(unsigned __int64)DAT_145a6bcd4]);
	FUN_141b50520(DAT_145a6bd40->a0[(unsigned __int64)DAT_145a6bcd0]);
	FUN_140d39c70(DAT_145aa4278);
}
}   // namespace f4m_140cbf9b0

// @f4 0x140cbfa50
namespace f4m_140cbfa50 {
void FUN_141b50370(char*);
void FUN_141b0f450(char*, uint32_t*);
void FUN_141b0f2e0(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_142c17508;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbfa50(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg1 + 0x8));
        reinterpret_cast<void (*)(char*)>(DAT_142c17508)(value1);
        FUN_141b50370(arg1);
        uint32_t value4 = DAT_1438cce00;
        if (value4 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_140cbfa50

// @f4 0x140cbfac0
namespace f4m_140cbfac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b6d030(void*, int);

void* FUN_140cbfac0(void* apArg1, int apArg2)
{
    FUN_141b6d030(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cbfac0

// @f4 0x140cbfb20
namespace f4m_140cbfb20 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void FUN_141b50370(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c17508;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_140cbfb20 {
    void* vtable;
    void* handle;
};

extern "C" Cls_140cbfb20* FUN_140cbfb20(Cls_140cbfb20* self, uint32_t flags)
{
    CloseHandle(self->handle);
    FUN_141b50370(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140cbfb20

// @f4 0x140cbfb90
namespace f4m_140cbfb90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    void* m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d35458[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a6bd88;
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b159c0(void*);

void* FUN_140cbfb90(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d35458;
    CloseHandle(apArg1->m60);
    CloseHandle(apArg1->m58);
    DAT_145a6bd88 = 0;
    FUN_141b159c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cbfb90

// @f4 0x140cbfc20
namespace f4m_140cbfc20 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_140cbfc20(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140cbfc20

// @f4 0x140cbfc80
namespace f4m_140cbfc80 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140cbfc80(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cbfc80

// @f4 0x140cbfce0
namespace f4m_140cbfce0 {
struct JobListManager_ManagerJL;  // JobListManager::ManagerJL

// BSTArray<JobListManager::ManagerJL*, BSTArrayHeapAllocator>
struct JobListManager_ManagerJLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t JobListManager_ManagerJLPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(JobListManager_ManagerJL*));
}
}   // namespace f4m_140cbfce0

// @f4 0x140cbfd80
namespace f4m_140cbfd80 {
struct JobListManager_ManagerJL;  // JobListManager::ManagerJL

// BSTArray<JobListManager::ManagerJL*, BSTArrayHeapAllocator>
struct JobListManager_ManagerJLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void JobListManager_ManagerJLPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cbfd80

// @f4 0x140cbfdd0
namespace f4m_140cbfdd0 {
struct OwnedObject;
struct OwnedObject_140cbfac0;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b6d030(OwnedObject_140cbfac0*);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

// Runs the finaliser and hands the block to the default allocator.
void FUN_140cbfdd0(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_141b6d030((OwnedObject_140cbfac0*)object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, false);
}
}   // namespace f4m_140cbfdd0

// @f4 0x140cbfe20
namespace f4m_140cbfe20 {
// Does nothing (an empty override or callback).
void FUN_140cbfe20()
{
}
}   // namespace f4m_140cbfe20
