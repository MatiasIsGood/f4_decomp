// src/f4staging/f4blk_140b30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140b361c0
namespace f4m_140b361c0 {
struct Manager140b361c0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140b361c0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140b361c0* DAT_145a64370;
extern Source140b361c0* DAT_1458cec18;
extern char DAT_145a64a90[];
Manager140b361c0* FUN_140a57010(void* storage, void* source);
void FUN_140b37310(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140b361c0(void* item)
{
    Manager140b361c0* manager = DAT_145a64370;
    if (manager == NULL)
    {
        manager = FUN_140a57010(DAT_145a64a90, DAT_1458cec18->data);
        DAT_145a64370 = manager;
    }
    FUN_140b37310(manager->items, item);
}
}   // namespace f4m_140b361c0

// @f4 0x140b36280
namespace f4m_140b36280 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_140b36280(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140b36280

// @f4 0x140b362e0
namespace f4m_140b362e0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_140b362e0
{
    void* value;
};

// BSTArray<PointerEntry_140b362e0, BSTArrayHeapAllocator>
struct PointerEntryArray_140b362e0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_140b362e0* FUN_140b362e0(PointerEntryArray_140b362e0* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_140b362e0));
    return array;
}
}   // namespace f4m_140b362e0

// @f4 0x140b36370
namespace f4m_140b36370 {
extern uint8_t DAT_142d1d718[];
void FUN_1420f0490(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
FUN_140b36370(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x28;
  }
  FUN_1420f0490((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d1d718;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140b36370

// @f4 0x140b36400
namespace f4m_140b36400 {
// vtable of BSTValueEventSink<ConditionBoyEvent> (src: RTTI)
extern const void* const DAT_142d1d4a8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140b36400 {
    const void* const* vtable;
    SinkVtableSlot140b36400() : vtable(DAT_142d1d4a8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140b36400 {
    bool value;
    SinkFlag140b36400() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140b36400 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140b36400() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<ConditionBoyEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ConditionBoyEvent {
public: // members
    BSTValueEventSink_ConditionBoyEvent();

    SinkVtableSlot140b36400 vtable;
    uint8_t value[8];
    SinkFlag140b36400 hasValue;
    uint8_t pad11[3];
    SinkFlag140b36400 pending;
    uint8_t pad15[3];
    SinkLock140b36400 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64378;
extern char* DAT_145a64370;
extern uint8_t DAT_145a64b00[];
extern uint8_t DAT_145a64a90[];
extern char* DAT_1458cec18;
char* FUN_140a574e0(void* storage, void* heap);
char* FUN_140a57010(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140b37720(void* source, BSTValueEventSink_ConditionBoyEvent* sink);
void FUN_140b37310(void* source, BSTValueEventSink_ConditionBoyEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ConditionBoyEvent> (registers with the value event source)
BSTValueEventSink_ConditionBoyEvent::BSTValueEventSink_ConditionBoyEvent()
{
    char* source = DAT_145a64378;
    if (!source) {
        source = FUN_140a574e0(DAT_145a64b00, DAT_1458cec18 + 0x10);
        DAT_145a64378 = source;
    }
    FUN_140b37720(source + 0x10, this);
    BSTValueEventSink_ConditionBoyEvent* self = this;
    char* requests = DAT_145a64370;
    if (!requests) {
        requests = FUN_140a57010(DAT_145a64a90, DAT_1458cec18 + 0x10);
        DAT_145a64370 = requests;
    }
    FUN_140b37310(requests + 0x10, &self);
}
}   // namespace f4m_140b36400

// @f4 0x140b36550
namespace f4m_140b36550 {
struct Object_140b36550
{
    virtual ~Object_140b36550();
};

void FUN_141b10fc0(BSTArrayBase* base);               // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // destructor

// An array of owned objects.
struct Array_140b36550 : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_140b36550();
};

// Destructor: deletes every element and frees the storage.
void Array_140b36550::FUN_140b36550()
{
    if (data)
    {
        Object_140b36550** element = static_cast<Object_140b36550**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (*element)
                {
                    delete *element;
                }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b36550

// @f4 0x140b365c0
namespace f4m_140b365c0 {
// One element of the released array: a heap object with a virtual deleting
// destructor (the loop calls its vtable slot 0 with the delete flag).
// src: reasoned name
struct ArrayElement {
    virtual ~ArrayElement();
};

// The array object: the heap allocator followed by the element count.
// src: reasoned name (layout from the teardown code)
struct ArrayOwner {
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The array base and allocator teardown routines, bound by address.
// src: traced callees
extern "C" void FUN_141b10fc0(BSTArrayBase* base);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* alloc);

// Destroys every element, frees the block, clears the count, then tears down the
// base and the allocator.  src: reasoned name (array teardown at +0xF8 of its owner)
void FUN_140b365c0(ArrayOwner* self)
{
    ArrayElement** data = static_cast<ArrayElement**>(self->alloc.data);
    if (data)
    {
        if (self->base.size)
        {
            size_t count = self->base.size;
            do
            {
                if (*data)
                    delete *data;
                ++data;
            } while (--count);
        }
        self->alloc.Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(&self->alloc);
}
}   // namespace f4m_140b365c0

// @f4 0x140b36710
namespace f4m_140b36710 {
// FUN_140b36710: runs FUN_140b36550 on its part at +0xF8, then FUN_140a04fa0 on itself.
// src: reasoned (name unknown)
struct Inner_140b36710 {
    uint64_t unk00;  // 00

    void FUN_140b36550();
};

struct Object_140b36710 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    Inner_140b36710 part;  // F8

    void FUN_140a04fa0();
    void FUN_140b36710();
};

void Object_140b36710::FUN_140b36710()
{
    part.FUN_140b36550();
    FUN_140a04fa0();
}
}   // namespace f4m_140b36710

// @f4 0x140b36740
namespace f4m_140b36740 {
// FUN_140b36740: runs FUN_140b365c0 on its part at +0xF8, then FUN_140a04fa0 on itself.
// src: reasoned (name unknown)
struct Inner_140b36740 {
    uint64_t unk00;  // 00

    void FUN_140b365c0();
};

struct Object_140b36740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    Inner_140b36740 part;  // F8

    void FUN_140a04fa0();
    void FUN_140b36740();
};

void Object_140b36740::FUN_140b36740()
{
    part.FUN_140b365c0();
    FUN_140a04fa0();
}
}   // namespace f4m_140b36740

// @f4 0x140b36780
namespace f4m_140b36780 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_140a04fa0(uint64_t);

uint64_t FUN_140b36780(uint64_t arg1)
{
    FUN_141b41e60((arg1 + 0x108));
    return FUN_140a04fa0(arg1);
}
}   // namespace f4m_140b36780

// @f4 0x140b367c0
namespace f4m_140b367c0 {
extern const unsigned char DAT_142d1d490[];
extern const unsigned char DAT_142d1d4a8[];
extern unsigned __int64 DAT_145a64378;

extern "C" void FUN_140a04fa0(void* self);
extern "C" void FUN_140b378e0(void* source, void* sink);
extern "C" void FUN_14210d590(void* object);

struct HUDComponentBase
{
    virtual ~HUDComponentBase();
    unsigned char data[0xF0];
};

struct BSGFxDisplayObject
{
    unsigned char data[0x50];
};

struct BSTValueEventSink
{
    const unsigned char* vftable;
    unsigned char pad0[8];
    unsigned char hasValue;
    unsigned char pad1[0xF];
};

inline void UnregisterConditionBoy(BSTValueEventSink& sink)
{
    sink.vftable = DAT_142d1d4a8;
    unsigned __int64 source = DAT_145a64378;
    if (source)
        FUN_140b378e0((void*)(source + 0x10), &sink);
    if (sink.hasValue)
        sink.hasValue = 0;
    sink.vftable = DAT_142d1d490;
}

struct __declspec(novtable) FlashVaultBoyCondition : HUDComponentBase
{
    BSGFxDisplayObject ConditionBoy_mc;
    BSTValueEventSink ConditionBoy;
    virtual ~FlashVaultBoyCondition();
};

// src: PC_PDB_2019 0x140b367c0
FlashVaultBoyCondition::~FlashVaultBoyCondition()
{
    UnregisterConditionBoy(ConditionBoy);
    FUN_14210d590(&ConditionBoy_mc);
}
}   // namespace f4m_140b367c0

// @f4 0x140b36840
namespace f4m_140b36840 {
// FUN_140b36840: runs FUN_14210d590 on its part at +0xB0, then FUN_1420f16d0 on itself.
// src: reasoned (name unknown)
struct Inner_140b36840 {
    uint64_t unk00;  // 00

    void FUN_14210d590();
};

struct Object_140b36840 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    Inner_140b36840 part;  // B0

    void FUN_1420f16d0();
    void FUN_140b36840();
};

void Object_140b36840::FUN_140b36840()
{
    part.FUN_14210d590();
    FUN_1420f16d0();
}
}   // namespace f4m_140b36840

// @f4 0x140b36870
namespace f4m_140b36870 {
extern "C" void FUN_14210d590(void* self);
extern "C" void FUN_1420f16d0(void* self);

extern "C" void FUN_140b36870(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_14210d590(p + 0x1A0);
    FUN_14210d590(p + 0x150);
    FUN_14210d590(p + 0x100);
    FUN_14210d590(p + 0xB0);
    FUN_1420f16d0(p);
}
}   // namespace f4m_140b36870

// @f4 0x140b36a10
namespace f4m_140b36a10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ConditionBoyEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VConditionBoyEvent@@@@)
template <>
class BSTEventSink<ConditionBoyEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ConditionBoyEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ConditionBoyEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ConditionBoyEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b36a10

// @f4 0x140b36a60
namespace f4m_140b36a60 {
extern const void* const DAT_142d1d718[];
void FUN_1420f0560(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfFlashHitIndicator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfFlashHitIndicator(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d1d718;
    FUN_1420f0560(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140b36a60

// @f4 0x140b36ac0
namespace f4m_140b36ac0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* DAT_145a64378;
extern int DAT_1438cce00;
extern unsigned char DAT_142d1d490[];
extern unsigned char DAT_142d1d4a8[];
extern unsigned char DAT_1438cc980[];
void* FUN_140b378e0(void*, void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140b36ac0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d1d4a8;
    if (DAT_145a64378 != 0)
    {
        FUN_140b378e0(&DAT_145a64378->m10, apArg1);
    }
    if (apArg1->m10 != 0)
    {
        apArg1->m10 = 0;
    }
    apArg1->m0 = DAT_142d1d490;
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
}   // namespace f4m_140b36ac0

// @f4 0x140b36b50
namespace f4m_140b36b50 {
extern "C" void FUN_141b0f450(void* lock, void* threadId);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b36b50_Object {
    void** vtable;
};

extern "C" void* FUN_140b36b50(FUN_140b36b50_Object* self, int flags)
{
    FUN_140b36b50_Object* obj = *reinterpret_cast<FUN_140b36b50_Object**>(self);
    if (obj != nullptr) {
        typedef void (*VFunc)(FUN_140b36b50_Object*, int);
        VFunc fn = reinterpret_cast<VFunc>(obj->vtable[0]);
        fn(obj, 1);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b36b50

// @f4 0x140b36bc0
namespace f4m_140b36bc0 {
extern "C" void FUN_141b0f450(void* lock, void* threadId);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b36b50_Object {
    void** vtable;
};

extern "C" void* FUN_140b36bc0(FUN_140b36b50_Object* self, int flags)
{
    FUN_140b36b50_Object* obj = *reinterpret_cast<FUN_140b36b50_Object**>(self);
    if (obj != nullptr) {
        typedef void (*VFunc)(FUN_140b36b50_Object*, int);
        VFunc fn = reinterpret_cast<VFunc>(obj->vtable[0]);
        fn(obj, 1);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b36bc0

// @f4 0x140b36c30
namespace f4m_140b36c30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Memberf8
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf8];
	Memberf8 kf8;
};
void FUN_140b36550(void* apThis);
void FUN_140a04fa0(Object* apThis);

Object* FUN_140b36c30(Object* apThis, unsigned int auiFlags)
{
	FUN_140b36550(&apThis->kf8);
	FUN_140a04fa0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b36c30

// @f4 0x140b36ca0
namespace f4m_140b36ca0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Memberf8
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf8];
	Memberf8 kf8;
};
void FUN_140b365c0(void* apThis);
void FUN_140a04fa0(Object* apThis);

Object* FUN_140b36ca0(Object* apThis, unsigned int auiFlags)
{
	FUN_140b365c0(&apThis->kf8);
	FUN_140a04fa0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b36ca0

// @f4 0x140b36d10
namespace f4m_140b36d10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FlashHitIndicator;

void FUN_140a04fa0(FlashHitIndicator* object);  // FlashHitIndicator's destructor

// src: RTTI (slot 0 of FlashHitIndicator's vtable, .?AVFlashHitIndicator@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlashHitIndicator* object, unsigned int flags)
{
    FUN_140a04fa0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b36d10

// @f4 0x140b36d70
namespace f4m_140b36d70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

class UIElement_FUN_140a04fa0
{
public:
    virtual ~UIElement_FUN_140a04fa0() throw();

    char pad08[0x100];
};

class FlashLocationText : public UIElement_FUN_140a04fa0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    void* FUN_140b36d70(uint32_t flags);

    BSFixedString_FUN_141b41e60 text;    // 0x108
};

void* FlashLocationText::FUN_140b36d70(uint32_t flags)
{
    this->FlashLocationText::~FlashLocationText();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140b36d70

// @f4 0x140b36de0
namespace f4m_140b36de0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FlashStealth;

void FUN_140a04fa0(FlashStealth* object);  // FlashStealth's destructor

// src: RTTI (slot 0 of FlashStealth's vtable, .?AVFlashStealth@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlashStealth* object, unsigned int flags)
{
    FUN_140a04fa0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b36de0

// @f4 0x140b36e40
namespace f4m_140b36e40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FlashVaultBoyCondition;

void FUN_140b367c0(FlashVaultBoyCondition* object);  // FlashVaultBoyCondition's destructor

// src: RTTI (slot 0 of FlashVaultBoyCondition's vtable, .?AVFlashVaultBoyCondition@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlashVaultBoyCondition* object, unsigned int flags)
{
    FUN_140b367c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b36e40

// @f4 0x140b36ea0
namespace f4m_140b36ea0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
};
void FUN_14210d590(void* apThis);
void FUN_1420f16d0(Object* apThis);

Object* FUN_140b36ea0(Object* apThis, unsigned int auiFlags)
{
	FUN_14210d590(&apThis->kb0);
	FUN_1420f16d0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b36ea0

// @f4 0x140b36f10
namespace f4m_140b36f10 {
extern "C" void FUN_14210d590(void* self);
extern "C" void FUN_1420f16d0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FUN_140b36f10(uint8_t* self, uint32_t flags)
{
    FUN_14210d590(self + 0x1A0);
    FUN_14210d590(self + 0x150);
    FUN_14210d590(self + 0x100);
    FUN_14210d590(self + 0xB0);
    FUN_1420f16d0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b36f10

// @f4 0x140b36fa0
namespace f4m_140b36fa0 {
struct Std_unique_ptrFlashDirectionalHitIndicators_SingleDirectionalHitIndicator;  // std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>

// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>, BSTArrayHeapAllocator>
struct Std_unique_ptrFlashDirectionalHitIndicators_SingleDirectionalHitIndicatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrFlashDirectionalHitIndicators_SingleDirectionalHitIndicatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>) */);
}
}   // namespace f4m_140b36fa0

// @f4 0x140b36fe0
namespace f4m_140b36fe0 {
struct Std_unique_ptrFlashExplosiveIndicators_SingleExplosiveIndicator;  // std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator>

// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator>, BSTArrayHeapAllocator>
struct Std_unique_ptrFlashExplosiveIndicators_SingleExplosiveIndicatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrFlashExplosiveIndicators_SingleExplosiveIndicatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator>) */);
}
}   // namespace f4m_140b36fe0
