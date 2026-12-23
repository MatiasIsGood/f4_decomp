// src/f4staging/f4blk_140dc0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140dc6010
namespace f4m_140dc6010 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc6010 {
public:
    BSTEventSource_140dc6010() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145ac68c8;
extern BSTEventSource_140dc6010 DAT_145ac6870;
void FUN_142bdd8f0();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc6010* GetEventSource_140dc6010()
{
    if (!(DAT_145ac68c8 & 1)) {
        DAT_145ac68c8 |= 1;
        DAT_145ac6870.BSTEventSource_140dc6010::BSTEventSource_140dc6010();
        FUN_142936bcc(FUN_142bdd8f0);
    }
    return &DAT_145ac6870;
}
}   // namespace f4m_140dc6010

// @f4 0x140dc60b0
namespace f4m_140dc60b0 {
char* FUN_140dc6010();
void FUN_140decb80(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dc60b0(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    char* result1 = FUN_140dc6010();
    FUN_140decb80(result1, &out1);
}
}   // namespace f4m_140dc60b0

// @f4 0x140dc60e0
namespace f4m_140dc60e0 {
// One sink list of an event source: the heap block of the array plus its element count.
// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct DisarmedSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// The event source that every DisarmedEvent register/notify path shares.
// BSTEventSource<DisarmedEvent::Event>.  src: PDB 1.10.155
// The lock fields are aliased so the count can be touched as the volatile word the real
// BSSpinLock has (src: PDB 1.10.155: volatile uiLockCount) and the pair read back whole.
struct DisarmedEventSource {
    union {
        BSSpinLock mLock;                    // 0x00
        struct {
            unsigned mOwningThread;
            volatile unsigned mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
    DisarmedSinkArray pSinksA;               // 0x08
    DisarmedSinkArray pPendingRegistersA;    // 0x20
    DisarmedSinkArray pPendingUnregistersA;  // 0x38
    unsigned __int8 cNotifying;              // 0x50
};

// BSTArrayBase::BSTArrayBase and BSTArrayHeapAllocator::BSTArrayHeapAllocator are not declared in
// BSTArray.h yet; call them by placeholder as free functions taking the object pointer.
BSTArrayBase* FUN_141b10d00(BSTArrayBase* a);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* a);

// The runtime's atexit and the dynamic atexit destructor of the event source below.
int FUN_142936bcc(void (*fn)(void));
void FUN_142bddad0(void);

extern DisarmedEventSource DAT_145ac68d0;   // the shared event source
extern unsigned DAT_145ac6928;              // one-shot init guard for it

// DisarmedEvent::`anonymous namespace'::QEventSource: hands out the shared DisarmedEvent event source,
// constructing it on first use.  src: PDB 1.10.155
DisarmedEventSource* FUN_140dc60e0()
{
    if (DAT_145ac6928 & 1)
        return &DAT_145ac68d0;
    DAT_145ac6928 |= 1;
    DAT_145ac68d0.mLock.owningThread = 0;
    DAT_145ac68d0.mLockCount = 0;
    (void)DAT_145ac68d0.mLockPair;
    FUN_141b10fd0(&DAT_145ac68d0.pSinksA);
    FUN_141b10d00(&DAT_145ac68d0.pSinksA);
    FUN_141b10fd0(&DAT_145ac68d0.pPendingRegistersA);
    FUN_141b10d00(&DAT_145ac68d0.pPendingRegistersA);
    FUN_141b10fd0(&DAT_145ac68d0.pPendingUnregistersA);
    FUN_141b10d00(&DAT_145ac68d0.pPendingUnregistersA);
    DAT_145ac68d0.cNotifying = 0;
    FUN_142936bcc(&FUN_142bddad0);
    return &DAT_145ac68d0;
}
}   // namespace f4m_140dc60e0

// @f4 0x140dc6180
namespace f4m_140dc6180 {
char* FUN_140dc60e0();
void FUN_140ded480(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dc6180(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    if (arg0 != 0) {
        if (arg1 != 0) {
            out1.f0 = arg0;
            out1.f8 = arg1;
            char* result1 = FUN_140dc60e0();
            FUN_140ded480(result1, &out1);
        }
    }
}
}   // namespace f4m_140dc6180

// @f4 0x140dc61c0
namespace f4m_140dc61c0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t size;
};

struct WorkArray
{
    ArrayStorage storage;
    ArrayCount count;
};

struct WorkLock
{
    struct OwnerState
    {
        uint32_t owner;
        uint32_t depth;
    };

    union
    {
        volatile OwnerState state;
        volatile uint64_t status;
    };

    void Reset()
    {
        state.owner = 0;
        state.depth = 0;
        (void)status;
    }
};

struct WorkQueues
{
    WorkLock lock;
    WorkArray pending;
    WorkArray active;
    WorkArray completed;
    bool processing;
};

extern WorkQueues DAT_145ac6930;
extern uint32_t DAT_145ac6988;

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArrayCount* FUN_141b10d00(ArrayCount* count);
void FUN_142bddbc0();
int FUN_142936bcc(void (*cleanup)());

inline void InitializeArray(WorkArray& array)
{
    FUN_141b10fd0(&array.storage);
    FUN_141b10d00(&array.count);
}

WorkQueues* FUN_140dc61c0()
{
    if (!(DAT_145ac6988 & 1))
    {
        DAT_145ac6988 |= 1;
        DAT_145ac6930.lock.Reset();
        InitializeArray(DAT_145ac6930.pending);
        InitializeArray(DAT_145ac6930.active);
        InitializeArray(DAT_145ac6930.completed);
        DAT_145ac6930.processing = false;
        FUN_142936bcc(FUN_142bddbc0);
    }
    return &DAT_145ac6930;
}
}   // namespace f4m_140dc61c0

// @f4 0x140dc6260
namespace f4m_140dc6260 {
char* FUN_140dc61c0();
void FUN_140ded780(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dc6260(char* arg0, char* arg1, uint8_t arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint8_t f10;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    out1.f10 = arg2;
    char* result1 = FUN_140dc61c0();
    FUN_140ded780(result1, &out1);
}
}   // namespace f4m_140dc6260

// @f4 0x140dc6290
namespace f4m_140dc6290 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc6290 {
public:
    BSTEventSource_140dc6290() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145ac69e8;
extern BSTEventSource_140dc6290 DAT_145ac6990;
void FUN_142bdd9e0();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc6290* GetEventSource_140dc6290()
{
    if (!(DAT_145ac69e8 & 1)) {
        DAT_145ac69e8 |= 1;
        DAT_145ac6990.BSTEventSource_140dc6290::BSTEventSource_140dc6290();
        FUN_142936bcc(FUN_142bdd9e0);
    }
    return &DAT_145ac6990;
}
}   // namespace f4m_140dc6290

// @f4 0x140dc6330
namespace f4m_140dc6330 {
// An empty tag object.
struct Tag140dc6330 {
};
// Get the target.
void* FUN_140dc6290();
void FUN_140dece80(void* target, const Tag140dc6330& tag);

void FUN_140dc6330()
{
    FUN_140dece80(FUN_140dc6290(), Tag140dc6330());
}
}   // namespace f4m_140dc6330

// @f4 0x140dc6360
namespace f4m_140dc6360 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc6360 {
public:
    BSTEventSource_140dc6360() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145ac6a48;
extern BSTEventSource_140dc6360 DAT_145ac69f0;
void FUN_142bddda0();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc6360* GetEventSource_140dc6360()
{
    if (!(DAT_145ac6a48 & 1)) {
        DAT_145ac6a48 |= 1;
        DAT_145ac69f0.BSTEventSource_140dc6360::BSTEventSource_140dc6360();
        FUN_142936bcc(FUN_142bddda0);
    }
    return &DAT_145ac69f0;
}
}   // namespace f4m_140dc6360

// @f4 0x140dc6400
namespace f4m_140dc6400 {
// An empty tag object.
struct Tag140dc6400 {
};
// Get the target.
void* FUN_140dc6360();
void FUN_140dedd80(void* target, const Tag140dc6400& tag);

void FUN_140dc6400()
{
    FUN_140dedd80(FUN_140dc6360(), Tag140dc6400());
}
}   // namespace f4m_140dc6400

// @f4 0x140dc6430
namespace f4m_140dc6430 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc6430 {
public:
    BSTEventSource_140dc6430() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145ac6aa8;
extern BSTEventSource_140dc6430 DAT_145ac6a50;
void FUN_142bddcb0();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc6430* GetEventSource_140dc6430()
{
    if (!(DAT_145ac6aa8 & 1)) {
        DAT_145ac6aa8 |= 1;
        DAT_145ac6a50.BSTEventSource_140dc6430::BSTEventSource_140dc6430();
        FUN_142936bcc(FUN_142bddcb0);
    }
    return &DAT_145ac6a50;
}
}   // namespace f4m_140dc6430

// @f4 0x140dc64d0
namespace f4m_140dc64d0 {
// An empty tag object.
struct Tag140dc64d0 {
};
// Get the target.
void* FUN_140dc6430();
void FUN_140deda80(void* target, const Tag140dc64d0& tag);

void FUN_140dc64d0()
{
    FUN_140deda80(FUN_140dc6430(), Tag140dc64d0());
}
}   // namespace f4m_140dc64d0

// @f4 0x140dc6520
namespace f4m_140dc6520 {
extern void* DAT_145ac64f0;

struct Source {
    uint8_t pad[0x1c8];
    void* special;
};

struct Alt {
    uint8_t pad[0x30];
    void* value;
};

struct Event {
    Source* source;
    Alt* alt;
    uint8_t pad[8];
    uint32_t id;
};

struct Pair {
    uint32_t kind;
    uint32_t id;
};

struct Handler {
    void* owner;
    void** list;
};

void FUN_140d5b120(void* table, void* owner, void* src, uint32_t id, bool flag);
void FUN_140e79aa0(void* list, Pair* p);
void FUN_140d6df70(void* owner, uint32_t id, void* value);

int FUN_140dc6520(Handler* self, Event* ev)
{
    if (ev->source)
        FUN_140d5b120(DAT_145ac64f0, self->owner, ev->source, ev->id, true);
    Pair p;
    p.kind = 1;
    p.id = ev->id;
    FUN_140e79aa0(*self->list, &p);
    void* v;
    if (ev->alt)
        v = ev->alt->value;
    else
        v = ev->source->special;
    if (v)
        FUN_140d6df70(self->owner, ev->id, v);
    return 1;
}
}   // namespace f4m_140dc6520

// @f4 0x140dc65d0
namespace f4m_140dc65d0 {
struct Manager140dc65d0;
struct Target140dc65d0;
struct Queue140dc65d0;

extern Manager140dc65d0* DAT_145ac64f0;

struct Handler140dc65d0 {
    void* owner;
    Queue140dc65d0** queue;
};

struct Event140dc65d0 {
    void* source;
    uint8_t unk08[0x10];
    uint32_t id;
    uint8_t unk1C[0x4];
    Target140dc65d0* target;
};

struct Message140dc65d0 {
    uint32_t type;
    uint32_t id;
};

void FUN_140d5b120(Manager140dc65d0* manager, void* owner, void* source, uint32_t id, bool flag);
void FUN_140e79aa0(Queue140dc65d0* queue, Message140dc65d0* message);
void FUN_140e6f680(Target140dc65d0* target, uint32_t flags);

// Forwards the event to the manager when it has a source, queues a type-2 message and updates the target.
uint32_t FUN_140dc65d0(Handler140dc65d0* handler, Event140dc65d0* event)
{
    if (event->source)
        FUN_140d5b120(DAT_145ac64f0, handler->owner, event->source, event->id, false);
    Message140dc65d0 message;
    message.type = 2;
    message.id = event->id;
    FUN_140e79aa0(*handler->queue, &message);
    FUN_140e6f680(event->target, 0);
    return 1;
}
}   // namespace f4m_140dc65d0

// @f4 0x140dc6660
namespace f4m_140dc6660 {
struct FUN_140dc6660_Inner;
struct FUN_140dc6660_Target
{
    uint8_t unk00[0x20];
    FUN_140dc6660_Inner* inner; // 0x20
};
void FUN_140e6f680(FUN_140dc6660_Inner* target, uint8_t value);

// Reasoned: applies the referenced byte value to the target; continues.
struct FUN_140dc6660_Functor
{
    int32_t FUN_140dc6660(FUN_140dc6660_Target* target);

    const uint8_t* value; // 0x00
};

int32_t FUN_140dc6660_Functor::FUN_140dc6660(FUN_140dc6660_Target* target)
{
    FUN_140e6f680(target->inner, *value);
    return 1;
}
}   // namespace f4m_140dc6660

// @f4 0x140dc6690
namespace f4m_140dc6690 {
void FUN_140e6f5d0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dc6690(void* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x20));
    FUN_140e6f5d0(value1);
    return 1;
}
}   // namespace f4m_140dc6690

// @f4 0x140dc66b0
namespace f4m_140dc66b0 {
void FUN_140e6f5d0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dc66b0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    FUN_140e6f5d0(value1);
    return 1;
}
}   // namespace f4m_140dc66b0

// @f4 0x140dc66e0
namespace f4m_140dc66e0 {
float FUN_14065cf60(uint32_t);

extern float DAT_143719f68;

float FUN_140dc66e0(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint32_t value91 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1ac);
        const float callResult221 = FUN_14065cf60(value91);
        const float value271 = DAT_143719f68;
        return (value271 * callResult221);
    } else {
        const float callResult221 = FUN_14065cf60(1);
        const float value271 = DAT_143719f68;
        return (value271 * callResult221);
    }
}
}   // namespace f4m_140dc66e0

// @f4 0x140dc6720
namespace f4m_140dc6720 {
struct ActionReceiver;
struct CommandDescriptor;

struct ActionArguments {
    unsigned char argumentState[0x20];
    ActionReceiver* receiver;
};

void FUN_140e6f680(ActionReceiver* receiver, bool immediate);

int FUN_140dc6720(const CommandDescriptor*, const ActionArguments& arguments)
{
    FUN_140e6f680(arguments.receiver, true);
    return 1;
}
}   // namespace f4m_140dc6720

// @f4 0x140dc6740
namespace f4m_140dc6740 {
extern "C" {
    void FUN_140e6f680(void* param_rcx, uint8_t param_rdx);
}

int32_t FUN_140dc6740(void* param_rcx)
{
    struct ParamRCX {
        uint8_t unk00[0x20];
        void* field_0x20;
    };

    ParamRCX* self = (ParamRCX*)param_rcx;
    void* param_rcx_deref = self->field_0x20;

    FUN_140e6f680(param_rcx_deref, 1);

    return 1;
}
}   // namespace f4m_140dc6740

// @f4 0x140dc6770
namespace f4m_140dc6770 {
// src: PC_PDB_2019 0x140dc6770
// bool `anonymous namespace'::AddLevItemToActor(TESLevItem* apItem, Actor& arActor): rolls the leveled item list at
// the actor's level and adds every resulting bound object to the actor's inventory, with its extra data.

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* manager, int32_t* state);                                    // MemoryManager::UpdateInitState
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);    // MemoryManager::Allocate
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);                        // MemoryManager::Deallocate

inline void* MemoryManagerAllocate(size_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline void MemoryManagerFree(void* memory) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class ExtraDataList {
public:
    long refCount;  // 00
    uint8_t unknown04[0x24];
};

ExtraDataList* FUN_140080750(ExtraDataList* list);  // ExtraDataList::ExtraDataList
void FUN_140080790(ExtraDataList* list);            // ExtraDataList::~ExtraDataList

class ExtraListPointer {
public:
    ExtraListPointer() : list(0) {}

    ExtraListPointer(const ExtraListPointer& other) : list(other.list) {
        if (list) {
            _InterlockedIncrement(&list->refCount);
        }
    }

    void Release() {
        if (list && _InterlockedExchangeAdd(&list->refCount, -1) - 1 == 0) {
            FUN_140080790(list);
            MemoryManagerFree(list);
        }
    }

    ExtraDataList* list;
};

class TESBoundObject;

struct TESFormVtbl {
    void* unknownSlots[46];
    bool (*IsBoundObject)(TESBoundObject* form);  // 170
};

class TESBoundObject {
public:
    TESFormVtbl* vtable;  // 00
};

class ContainerItemExtra {
public:
    uint8_t data[0x20];
};

bool FUN_14007eaf0(const ContainerItemExtra* extra);                                                 // ContainerItemExtra::IsDefault
void FUN_14007ec90(const ContainerItemExtra* extra, ExtraListPointer list, TESBoundObject* object);  // ContainerItemExtra::AddToExtraDataList
void FUN_14007e940(ContainerItemExtra* extra);                                                       // ContainerItemExtra::~ContainerItemExtra

class BSScrapArrayAllocator {
public:
    void* scrapHeap;    // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

void FUN_141b10d00(BSTArrayBase* base);                                                                  // BSTArrayBase::BSTArrayBase
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);  // InitialReserve
void FUN_141b10fc0(BSTArrayBase* base);                                                                  // BSTArrayBase::~BSTArrayBase
void FUN_141b114b0(BSScrapArrayAllocator* allocator);                                                    // BSScrapArrayAllocator::Deallocate

struct INSTANCE_FILTER;

struct ExtraScrapArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    void Destroy() {
        if (allocator.data) {
            FUN_141b114b0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

struct CALCED_OBJECT {
    TESBoundObject* pForm;             // 00
    uint8_t unknown08[0x8];
    uint32_t iCount;                   // 10
    uint32_t unknown14;
    ContainerItemExtra itemExtra;      // 18
    ExtraScrapArray extraArray;        // 38
};

struct CalcedObjectArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    CalcedObjectArray() {
        allocator.scrapHeap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, 16, sizeof(CALCED_OBJECT));
    }

    void Destroy() {
        CALCED_OBJECT* items = static_cast<CALCED_OBJECT*>(allocator.data);
        if (items) {
            uint32_t size = base.size;
            for (uint32_t index = 0; index < size; ++index) {
                items->extraArray.Destroy();
                FUN_14007e940(&items->itemExtra);
                ++items;
            }
            FUN_141b114b0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    CALCED_OBJECT& operator[](uint32_t index) { CALCED_OBJECT* items = static_cast<CALCED_OBJECT*>(allocator.data); return items[index]; }
};

class TESActorBaseData {
};

uint16_t FUN_1401497f0(const TESActorBaseData* data);  // TESActorBaseData::GetLevel

class TESNPC {
public:
    uint8_t unknown00[0x68];
    TESActorBaseData actorData;  // 68
};

class TESLeveledList {
};

void FUN_14015bdb0(TESLeveledList* list, uint16_t level, uint16_t count, CalcedObjectArray& results, int allBelowForce,
    bool useChanceNone, INSTANCE_FILTER* filter, void* instanceData);  // TESLeveledList::CalculateCurrentFormList

class TESLevItem {
public:
    uint8_t unknown00[0x68];
    TESLeveledList leveledList;  // 68
};

class Actor;

struct ActorVtbl {
    void* unknownSlots[122];
    void (*AddObjectToContainer)(Actor* actor, TESBoundObject* object, ExtraListPointer extraList, int count, void* fromRef, int reason);  // 3d0
};

class Actor {
public:
    ActorVtbl* vtable;            // 000
    uint8_t unknown008[0xd8];
    TESNPC* baseForm;             // 0e0
};

bool FUN_140dc6770(TESLevItem* apItem, Actor& arActor) {
    bool added = false;
    if (apItem) {
        CalcedObjectArray calcobjA;
        FUN_14015bdb0(&apItem->leveledList, FUN_1401497f0(&arActor.baseForm->actorData), 1, calcobjA, 0, true, 0, 0);
        for (uint32_t index = 0; index < calcobjA.base.size; ++index) {
            TESBoundObject* form = calcobjA[index].pForm;
            if (form && form->vtable->IsBoundObject(form)) {
                TESBoundObject* object = calcobjA[index].pForm;
                if (object) {
                    added = true;
                    ExtraListPointer extraList;
                    if (!FUN_14007eaf0(&calcobjA[index].itemExtra)) {
                        void* memory = MemoryManagerAllocate(sizeof(ExtraDataList));
                        if (memory) {
                            ExtraDataList* list = FUN_140080750(static_cast<ExtraDataList*>(memory));
                            if (list) {
                                _InterlockedIncrement(&list->refCount);
                                extraList.list = list;
                            }
                        }
                        FUN_14007ec90(&calcobjA[index].itemExtra, extraList, calcobjA[index].pForm);
                        arActor.vtable->AddObjectToContainer(&arActor, object, extraList, calcobjA[index].iCount, 0, 0);
                        extraList.Release();
                    } else {
                        arActor.vtable->AddObjectToContainer(&arActor, object, ExtraListPointer(), calcobjA[index].iCount, 0, 0);
                    }
                }
            }
        }
        calcobjA.Destroy();
    }
    return added;
}
}   // namespace f4m_140dc6770

// @f4 0x140dc6a50
namespace f4m_140dc6a50 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const void* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data) + size);
    }
};

template <class T>
class BSTSmartPointer
{
public:
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace Movement
{
    // Walk and run speeds for each direction; only passed on by reference here.
    struct MaxSpeeds
    {
        float fSpeeds[7][2];
    };
}

namespace MovementUtils
{
    bool CanStrafe(const Movement::MaxSpeeds& arSpeeds);
}

// The part of a form every form type starts with.
class TESForm
{
public:
    void* pVtable;
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t cPad;
    uint32_t uiPad;
};

class BGSMovementType : public TESForm
{
public:
    static BGSMovementType* GetMovementTypeFromID(const BSFixedString& arID);

    BSFixedString MovementTypeID;
    Movement::MaxSpeeds MaxSpeeds;
};

// The per-project data an animation graph shares with others built from the same project.
struct AnimationProjectData
{
    uint64_t qwProjectState[30]; // not read here
    BSTArray<BSFixedString> MovementTypeIDs;
};

class BShkbAnimationGraph
{
public:
    const BSFixedString& FUN_1416269a0() const;

    const BSTArray<BSFixedString>* QMovementTypeIDs() const
    {
        return pProjectData ? &pProjectData->MovementTypeIDs : 0;
    }

    uint64_t qwGraphState[110]; // not read here
    AnimationProjectData* pProjectData;
};

// The project name of the graph that drives movement.
extern BSFixedString DAT_145b02e50;

// Stops at the first movement type that allows strafing.
struct MovementTypeCanStrafeFunctor
{
    MovementTypeCanStrafeFunctor(bool& arbCanStrafe) : rbCanStrafe(arbCanStrafe) {}

    BSContainer::ForEachResult operator()(const BSFixedString& arID) const
    {
        const BGSMovementType* pMovementType = BGSMovementType::GetMovementTypeFromID(arID);
        rbCanStrafe = pMovementType && MovementUtils::CanStrafe(pMovementType->MaxSpeeds);
        return rbCanStrafe ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbCanStrafe;
};

// Visits an actor's animation graphs until one of the main graph's movement types allows strafing.
struct CanStrafeGraphVisitor
{
    bool& bCanStrafe;

    BSContainer::ForEachResult FUN_140dc6a50(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const;
};

// src: PC_PDB_2019 0x140dc6a50
BSContainer::ForEachResult CanStrafeGraphVisitor::FUN_140dc6a50(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const
{
    if (arspGraph && arspGraph->FUN_1416269a0() == DAT_145b02e50)
    {
        const BSTArray<BSFixedString>* pMovementTypeIDs = arspGraph->QMovementTypeIDs();
        if (pMovementTypeIDs)
        {
            MovementTypeCanStrafeFunctor kFunctor(bCanStrafe);
            for (const BSFixedString& rID : *pMovementTypeIDs)
            {
                if (kFunctor(rID) != BSContainer::kContinue)
                {
                    break;
                }
            }
        }
    }
    return bCanStrafe ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140dc6a50

// @f4 0x140dc6b40
namespace f4m_140dc6b40 {
// FUN_140dc6b40: records whether the current movement type allows strafing.

extern void* FUN_14056cf30(const void* id);
extern bool FUN_1424ea5a0(const void* speeds);

int FUN_140dc6b40(uint8_t** flagOut, const void* id)
{
    void* movement = FUN_14056cf30(id);
    int result = 0;
    **flagOut = (uint8_t)((movement != nullptr && FUN_1424ea5a0((const char*)movement + 0x28)) ? 1 : 0);
    result = (**flagOut == 0);
    return result;
}
}   // namespace f4m_140dc6b40

// @f4 0x140dc6bb0
namespace f4m_140dc6bb0 {
struct Object_140dc6bb0;
struct Object2_140dc6bb0;
struct Object3_140dc6bb0;
struct Object4_140dc6bb0;
struct Object5_140dc6bb0;

struct Object_140dc6bb0
{
    Object4_140dc6bb0* m0; 
};

struct Object2_140dc6bb0
{
    Object3_140dc6bb0* m0; 
    Object5_140dc6bb0* m8; 
};

struct Object3_140dc6bb0
{
    int m0; 
};

struct Object4_140dc6bb0
{
    virtual void* unk0(int, int, void*);
    int m8; 
    uint8_t padc[0x4];
    int m10; 
};

struct Object5_140dc6bb0
{
    unsigned char m0; 
};

int FUN_140dc6bb0(Object2_140dc6bb0* apArg1, Object_140dc6bb0* apArg2)
{
    if (apArg2->m0->m10 == apArg1->m0->m0)
    {
        int value3 = apArg1->m0->m0;
        apArg1->m8->m0 = 1;
        Object4_140dc6bb0* value = apArg2->m0;
        if (value != 0)
        {
            if (_InterlockedDecrement((long*)&value->m8) == 0)
            {
                value->unk0(1, value3, apArg1);
            }
        }
        return 0;
    }
    if (apArg2->m0 != 0)
    {
        Object4_140dc6bb0* value5 = apArg2->m0;
        int value7 = apArg1->m0->m0;
        if (_InterlockedDecrement((long*)&apArg2->m0->m8) == 0)
        {
            value5->unk0(1, value7, apArg1);
        }
    }
    return 1;
}
}   // namespace f4m_140dc6bb0

// @f4 0x140dc6f60
namespace f4m_140dc6f60 {
extern "C" {
    void FUN_140dbb0d0(void* param_rcx, uint32_t param_edx);
}

struct TargetStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

int32_t FUN_140dc6f60(TargetStruct* self, TargetStruct* param_rdx)
{
    uint32_t val = param_rdx->unk18;
    void* target = *(void**)((uint8_t*)self);
    FUN_140dbb0d0(target, val);
    return 1;
}
}   // namespace f4m_140dc6f60

// @f4 0x140dc6f90
namespace f4m_140dc6f90 {
void FUN_140d5b220(char*, char*, char*, uint32_t);
extern char* DAT_145ac64f0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dc6f90(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    char* value2 = *reinterpret_cast<char**>(arg1);
    char* value3 = *reinterpret_cast<char**>(arg0);
    char* value4 = DAT_145ac64f0;
    FUN_140d5b220(value4, value3, value2, value1);
    return 1;
}
}   // namespace f4m_140dc6f90

// @f4 0x140dc6fc0
namespace f4m_140dc6fc0 {
extern float DAT_145b5b6d0;
void FUN_1408422f0(void*, float);

int FUN_140dc6fc0(void* apArg1, void* apArg2)
{
    FUN_1408422f0(apArg2, DAT_145b5b6d0);
    return 1;
}
}   // namespace f4m_140dc6fc0

// @f4 0x140dc6ff0
namespace f4m_140dc6ff0 {
extern float DAT_145b5b6d0;
void FUN_1408422f0(void*, float);

int FUN_140dc6ff0(void* apArg1)
{
    FUN_1408422f0(apArg1, DAT_145b5b6d0);
    return 1;
}
}   // namespace f4m_140dc6ff0
