// src/f4staging/f4blk_140bc0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140bc63d0
namespace f4m_140bc63d0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct Slot16 {
    void* block;
    uint64_t other;
};

struct SlotArray {
    Slot16* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Holder_140bc63d0 {
    char pad[0x128];
    SlotArray slots;

    void FUN_140bc63d0();
};

extern void* DAT_143782878;
extern const char DAT_142d26914[];
void FUN_140bc66d0(void*, const char*, SlotArray*, void*);

void Holder_140bc63d0::FUN_140bc63d0()
{
    SlotArray* arr = &slots;
    if (arr->data) {
        uint32_t count = arr->size;
        if (count != 0) {
            Slot16* it = arr->data;
            uint64_t i = count;
            do {
                void* block = it->block;
                if (block) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(block, false);
                    it->block = 0;
                }
                ++it;
                --i;
            } while (i != 0);
        }
        arr->size = 0;
    }
    FUN_140bc66d0(DAT_143782878, DAT_142d26914, arr, 0);
}
}   // namespace f4m_140bc63d0

// @f4 0x140bc64a0
namespace f4m_140bc64a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bc64a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc64a0

// @f4 0x140bc6520
namespace f4m_140bc6520 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bc6520(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc6520

// @f4 0x140bc65b0
namespace f4m_140bc65b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bc65b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bc65b0

// @f4 0x140bc65d0
namespace f4m_140bc65d0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bc65d0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bc65d0

// @f4 0x140bc6620
namespace f4m_140bc6620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bc6620(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bc6620

// @f4 0x140bc6670
namespace f4m_140bc6670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bc6670(ManagedObject* const& object)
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
}   // namespace f4m_140bc6670

// @f4 0x140bc6990
namespace f4m_140bc6990 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f19b0(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140bc6990(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f19b0(memory, first, second) : 0));
}
}   // namespace f4m_140bc6990

// @f4 0x140bc6a50
namespace f4m_140bc6a50 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140bc6b80(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the StreamingInstallMenu creator with the UI, creating the UI on first use.  src: STRING "StreamingInstallMenu"
Registration* FUN_140bc6a50(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "StreamingInstallMenu", FUN_140bc6b80, argument);
    return registration;
}
}   // namespace f4m_140bc6a50

// @f4 0x140bc6ac0
namespace f4m_140bc6ac0 {
extern "C" void FUN_140bc58b0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140bc6ac0(unsigned int flag);
};

void *ObjectStub::FUN_140bc6ac0(unsigned int flag)
{
    FUN_140bc58b0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140bc6ac0

// @f4 0x140bc6b00
namespace f4m_140bc6b00 {
struct Tag {};

struct Value_140bc6b00
{
    void* unk00;     
    uint16_t unk08;  
    uint16_t unk0a;  
};

struct ValueArray_140bc6b00 : BSTArrayHeapAllocator, BSTArrayBase
{
};

uint32_t FUN_140bc6b00(ValueArray_140bc6b00* array, Value_140bc6b00* value, Tag)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(Value_140bc6b00));
    Value_140bc6b00* slot = static_cast<Value_140bc6b00*>(array->data) + index;
    if (slot)
    {
        slot->unk00 = 0;
        slot->unk08 = value->unk08;
        slot->unk0a = value->unk0a;
        void* oldPointer = value->unk00;
        value->unk00 = 0;
        slot->unk00 = oldPointer;
        value->unk08 = 0;
        value->unk0a = 0;
    }
    return index;
}
}   // namespace f4m_140bc6b00

// @f4 0x140bc6cd0
namespace f4m_140bc6cd0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bc6cd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc6cd0

// @f4 0x140bc6d20
namespace f4m_140bc6d20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bc6d20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bc6d20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bc6d20* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140bc6d20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140bc6d20(void* context, Entry140bc6d20** item)
{
    EntryManager140bc6d20* manager = DAT_1458cd0a0;
    Entry140bc6d20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bc6d20

// @f4 0x140bc6d70
namespace f4m_140bc6d70 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140bc6d70: notify the optional object, then report success.
int FUN_140bc6d70(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140bc6d70

// @f4 0x140bc6da0
namespace f4m_140bc6da0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140bc6da0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140bc6da0
