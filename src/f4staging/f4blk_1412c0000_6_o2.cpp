// src/f4staging/f4blk_1412c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1412c6040
namespace f4m_1412c6040 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412c6040 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412c6040 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412c6040* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1412c6040* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412c6040(void* context, Entry1412c6040** item)
{
    EntryManager1412c6040* manager = DAT_1438ccfd0;
    Entry1412c6040* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412c6040

// @f4 0x1412c6090
namespace f4m_1412c6090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412c6090(ManagedObject* const& object)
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
}   // namespace f4m_1412c6090

// @f4 0x1412c6110
namespace f4m_1412c6110 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412c6110(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412c6110

// @f4 0x1412c6130
namespace f4m_1412c6130 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1412c6130(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1412c6130

// @f4 0x1412c6160
namespace f4m_1412c6160 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_1412c6160(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_1412c6160

// @f4 0x1412c6230
namespace f4m_1412c6230 {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void FUN_1426e3bc0(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void FUN_1412c6230(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            FUN_1426e3bc0(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace f4m_1412c6230

// @f4 0x1412c6300
namespace f4m_1412c6300 {
void FUN_1412c5bc0(void* apThis);

void* FUN_1412c6300(void* apThis)
{
	FUN_1412c5bc0(apThis);
	return apThis;
}
}   // namespace f4m_1412c6300

// @f4 0x1412c6320
namespace f4m_1412c6320 {
void FUN_1412c5df0(void* apThis);

void* FUN_1412c6320(void* apThis)
{
	FUN_1412c5df0(apThis);
	return apThis;
}
}   // namespace f4m_1412c6320

// @f4 0x1412c64a0
namespace f4m_1412c64a0 {
struct Object
{
	unsigned __int64 u0;
	unsigned short u8;
};


Object* FUN_1412c64a0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1412c64a0

// @f4 0x1412c64c0
namespace f4m_1412c64c0 {
uint64_t FUN_1412e37c0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d3308;

uint64_t FUN_1412c64c0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(0);
    const uint64_t value3 = DAT_1458d3308;
    outputValue1 = static_cast<uint64_t>(0);
    FUN_1412e37c0((value3 + 0x1e0), arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x8, arg1);
    const uint64_t value6 = outputValue1;
    if (value6 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = value6;
    return arg1;
}
}   // namespace f4m_1412c64c0

// @f4 0x1412c6520
namespace f4m_1412c6520 {
struct Obj {
    void* m_value;
    unsigned short m_type;
};

void* FUN_1412c6520(Obj* self) { return self->m_type == 0 ? self->m_value : 0; }
}   // namespace f4m_1412c6520

// @f4 0x1412c6540
namespace f4m_1412c6540 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412c6540(char* arg0)
{
    uint16_t value1 = *reinterpret_cast<uint16_t*>((arg0 + 0x8));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>(value2);
        return (*reinterpret_cast<uint32_t (***)(char*)>(value2))[51](value2);
    }
    return 0;
}
}   // namespace f4m_1412c6540

// @f4 0x1412c6560
namespace f4m_1412c6560 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int FUN_1412c6560(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1412c6560

// @f4 0x1412c6570
namespace f4m_1412c6570 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned short u10;
};


Object* FUN_1412c6570(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1412c6570

// @f4 0x1412c6590
namespace f4m_1412c6590 {
class TESObjectREFR;
// The script machine's handle policy (a polymorphic object).  src: modding community (F4SE IObjectHandlePolicy)
class HandlePolicy {
public:
    void* vtable;
};

// What a script object handle refers to: the reference (may be null), its owner and a unique id.  src: modding community (F4SE VMRefHandle)
struct VMRefHandle {
    TESObjectREFR* refr;
    TESObjectREFR* owner;
    uint16_t uniqueId;
};

// The game's script machine: its handle policy object at 0x1e0.  src: modding community (F4SE GameVM)
class GameVM {
public:
    char unk000[0x1e0];
    HandlePolicy handlePolicy;
};

extern GameVM* DAT_1458d3308;

void FUN_1412e3960(HandlePolicy* policy, uint64_t handle, TESObjectREFR** owner, uint16_t* uniqueId, TESObjectREFR** refr);

// Resolves a script object handle into the reference it stands for (all empty when it resolves to nothing).  src: modding community (F4SE 0.6.23)
VMRefHandle* GetRefFromHandle(VMRefHandle* ref, uint64_t handle)
{
    ref->refr = 0;
    ref->owner = 0;
    ref->uniqueId = 0;
    FUN_1412e3960(&DAT_1458d3308->handlePolicy, handle, &ref->owner, &ref->uniqueId, &ref->refr);
    return ref;
}
}   // namespace f4m_1412c6590

// @f4 0x1412c6d20
namespace f4m_1412c6d20 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
	unsigned short u8;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual unsigned __int64 V51();
};



unsigned char FUN_1412c6d20(Object* apThis)
{
	if (apThis->u8)
	{
	unsigned __int64 r0 = apThis->p0->V51();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	if (apThis->u8)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1412c6d20

// @f4 0x1412c6d60
namespace f4m_1412c6d60 {
// Reasoned: whether there is an object (0x08) and a nonzero count (0x10).
struct FUN_1412c6d60_Object
{
    bool FUN_1412c6d60() const;

    uint64_t unk00;
    void*    object; // 0x08
    uint16_t count;  // 0x10
};

bool FUN_1412c6d60_Object::FUN_1412c6d60() const
{
    if (object && count)
        return true;
    return false;
}
}   // namespace f4m_1412c6d60

// @f4 0x1412c6d80
namespace f4m_1412c6d80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1412c6d80(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1412c6d80

// @f4 0x1412c6d90
namespace f4m_1412c6d90 {
// The registry the visitor hands items to: a table at 0x200.

struct ItemRegistry
{
    uint8_t unk000[0x200];
    uint8_t table[0x10];  // 0x200
};

extern ItemRegistry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* item, uint32_t key);

// Visitor: registers a present item under its key; always returns false.
bool FUN_1412c6d90(const uint32_t* key, void* const* item)
{
    if (*item)
        FUN_140006a20(DAT_1438ccfd0->table, *item, *key);
    return false;
}
}   // namespace f4m_1412c6d90

// @f4 0x1412c6e10
namespace f4m_1412c6e10 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412c6e10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c6e10
