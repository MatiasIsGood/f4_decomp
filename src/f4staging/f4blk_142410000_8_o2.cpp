// src/f4staging/f4blk_142410000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x142418050
namespace f4m_142418050 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_142418050(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142418050

// @f4 0x1424180c0
namespace f4m_1424180c0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1424180c0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1424180c0

// @f4 0x142418100
namespace f4m_142418100 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_142417d90(void* apThis);

void* FUN_142418100(void* apThis, unsigned int auiFlags)
{
	FUN_142417d90(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142418100

// @f4 0x142418140
namespace f4m_142418140 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_142418140(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142418140

// @f4 0x1424181b0
namespace f4m_1424181b0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1424181b0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1424181b0

// @f4 0x1424181f0
namespace f4m_1424181f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_142417ec0(void* apThis);

void* FUN_1424181f0(void* apThis, unsigned int auiFlags)
{
	FUN_142417ec0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424181f0

// @f4 0x142418230
namespace f4m_142418230 {
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct CollectedObject {
    void FUN_1420c6790();

    void Release()
    {
        if ((refCount & 0x3FFFFF) != 0) {
            --refCount;
            FUN_1420c6790();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

// A counted reference to a collected object; bit 0 of the pointer marks a reference that does not count.
struct CollectedPointer {
    void Release()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }

    CollectedObject* object;
};

// The library's memory heap.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

struct ScriptInstance {
    ~ScriptInstance()
    {
        reference.Release();
        FUN_14206e3c0();
    }

    void FUN_14206e3c0();
    ScriptInstance* FUN_142418230(uint32_t flags);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    CollectedPointer reference;
};

// Destroys the instance (its reference at 0xC8, then the base class's teardown) and, when bit 0 of `flags` is set,
// returns its memory to the global heap; returns the instance's address.
ScriptInstance* ScriptInstance::FUN_142418230(uint32_t flags)
{
    this->~ScriptInstance();
    if (flags & 1) {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_142418230

// @f4 0x1424182a0
namespace f4m_1424182a0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1424182a0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424182a0

// @f4 0x142418320
namespace f4m_142418320 {
struct MovieContext;

struct MovieObject
{
    const void* vtable;
};

struct MovieObjectState
{
    void* firstBinding;
    void* lastBinding;
    bool pendingUpdate;
    void* displayObject;
};

extern const void* DAT_142f19980[];
MovieObject* FUN_142080150(MovieContext* context);
void FUN_142417c10(MovieObject* object, MovieContext* context);

struct MovieObjectHandle
{
    MovieObject* object;

    explicit MovieObjectHandle(MovieObject* value) : object(value) {}
};

MovieObjectHandle FUN_142418320(MovieContext* context)
{
    MovieObject* object = FUN_142080150(context);
    if (object)
    {
        FUN_142417c10(object, context);
        MovieObjectHandle handle(object);
        object->vtable = DAT_142f19980;
        MovieObjectState& state = *reinterpret_cast<MovieObjectState*>(
            reinterpret_cast<unsigned char*>(object) + 0x80);
        state.firstBinding = 0;
        state.lastBinding = 0;
        state.pendingUpdate = false;
        state.displayObject = 0;
        return handle;
    }
    return MovieObjectHandle(object);
}
}   // namespace f4m_142418320

// @f4 0x1424183b0
namespace f4m_1424183b0 {
void *FUN_142080150(void *key);
void *FUN_142417c10(void *parent, void *key);

void **FUN_1424183b0(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_142417c10(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1424183b0

// @f4 0x142418400
namespace f4m_142418400 {
extern uint8_t DAT_142f19980;

void* FUN_142080150(void* arg);
void* FUN_142417c10(void*,void*);
void* FUN_1420be0d0(void* target, void* object);

void* FUN_142418400(void* target, void* arg1, void* arg2)
{
    void* saved = arg1;
    void* object = FUN_142080150(arg2);
    if (object)
    {
        FUN_142417c10(object, arg2);
        *(void**)object = &DAT_142f19980;
        *(void**)((char*)object + 0x80) = 0;
        *(void**)((char*)object + 0x88) = 0;
        *(uint8_t*)((char*)object + 0x90) = 0;
        *(void**)((char*)object + 0x98) = 0;
    }
    else
    {
        object = 0;
    }
    return FUN_1420be0d0(saved, object);
}
}   // namespace f4m_142418400

// @f4 0x142418480
namespace f4m_142418480 {
void* FUN_142080150(void* object);
void* FUN_142417c10(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142418480(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142417c10(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142418480

// @f4 0x1424184f0
namespace f4m_1424184f0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1424184f0
{
    virtual ~NativeBaseA_1424184f0();
};

struct NativeBaseB_1424184f0
{
    virtual ~NativeBaseB_1424184f0();
};

struct NativeTarget_1424184f0 : NativeBaseA_1424184f0, NativeBaseB_1424184f0
{
};

extern void (NativeTarget_1424184f0::*DAT_146593ba8)(bool& result);

struct CallState_1424184f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1424184f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1424184f0* target;  // 0x10
};

struct ResultValue_1424184f0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1424184f0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1424184f0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1424184f0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1424184f0* state;
    ResultSlot_1424184f0* out;
    bool result;
};

void FUN_1424184f0(void* self, CallState_1424184f0* state, CallArgs_1424184f0* args, ResultSlot_1424184f0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593ba8)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1424184f0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1424184f0(flag);
    }
}
}   // namespace f4m_1424184f0

// @f4 0x142418560
namespace f4m_142418560 {
struct SubObject {
    void* vtable;
};

struct ObjectAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual SubObject* Allocate(uint32_t size, uint32_t alignment);
};

struct ConstructionParams {
    uint8_t unknown_00[0x30];
    ObjectAllocator* allocator;
};

// Owning pointer to the object this function builds; returned by value.
struct ObjectHolder {
    explicit ObjectHolder(SubObject* object) : primary(object) {}

    SubObject* primary;
};

extern char DAT_142f19c80;
extern char DAT_142f19e90;
extern char DAT_142f19e10;
extern char DAT_142f19ef0;

void FUN_142216d90(SubObject* object, ConstructionParams* params, void* baseTable);
void FUN_142216df0(SubObject* object, ConstructionParams* params, void* baseTable);
void FUN_1420cfe40(SubObject* primary, SubObject* secondary);
void FUN_14205f840(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder FUN_142418560(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        FUN_142216d90(primary, params, &DAT_142f19c80);
        primary->vtable = &DAT_142f19e90;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        FUN_142216df0(secondary, params, &DAT_142f19c80);
        secondary->vtable = &DAT_142f19e10;
    }
    else
        secondary = 0;
    FUN_1420cfe40(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        FUN_14205f840(detail, holder.primary);
        detail->vtable = &DAT_142f19ef0;
    }
    return holder;
}
}   // namespace f4m_142418560

// @f4 0x142418650
namespace f4m_142418650 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_146593bc0;
extern void (*DAT_146593bb8)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_142418650(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_146593bb8(DAT_146593bc0 + base, request.target, request.amount);
    }
}
}   // namespace f4m_142418650

// @f4 0x1424186e0
namespace f4m_1424186e0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1424186e0
{
    virtual ~NativeBaseA_1424186e0();
};

struct NativeBaseB_1424186e0
{
    virtual ~NativeBaseB_1424186e0();
};

struct NativeTarget_1424186e0 : NativeBaseA_1424186e0, NativeBaseB_1424186e0
{
};

extern void (NativeTarget_1424186e0::*DAT_146593bc8)(bool& result);

struct CallState_1424186e0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1424186e0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1424186e0* target;  // 0x10
};

struct ResultValue_1424186e0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1424186e0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1424186e0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1424186e0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1424186e0* state;
    ResultSlot_1424186e0* out;
    bool result;
};

void FUN_1424186e0(void* self, CallState_1424186e0* state, CallArgs_1424186e0* args, ResultSlot_1424186e0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593bc8)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1424186e0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1424186e0(flag);
    }
}
}   // namespace f4m_1424186e0

// @f4 0x142418750
namespace f4m_142418750 {
void FUN_1420be0d0(void* apThis);

void* FUN_142418750(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_142418750

// @f4 0x142418780
namespace f4m_142418780 {
// FUN_142418780: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142418780 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_142418780 a_pred);

void FUN_142418780(void* a_first, void* a_last, Less_142418780 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_142418780

// @f4 0x1424187a0
namespace f4m_1424187a0 {
struct Object_1424187a0;

void FUN_142216d90(Object_1424187a0* object); // base class constructor

extern void* DAT_142f19e90[]; // the class's vtable (no RTTI name)

struct Object_1424187a0
{
    Object_1424187a0* FUN_1424187a0();

    void** vtable; // 0x00
};

// Constructor: builds the base, then installs the vtable.
Object_1424187a0* Object_1424187a0::FUN_1424187a0()
{
    FUN_142216d90(this);
    vtable = DAT_142f19e90;
    return this;
}
}   // namespace f4m_1424187a0

// @f4 0x1424187d0
namespace f4m_1424187d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19ef0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1424187d0();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1424187d0()
{
    FUN_14205f840(this);
    vftable = DAT_142f19ef0;
    return this;
}
}   // namespace f4m_1424187d0

// @f4 0x142418800
namespace f4m_142418800 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19e10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142418800();
};
// Base class constructor.
void FUN_142216df0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142418800()
{
    FUN_142216df0(this);
    vftable = DAT_142f19e10;
    return this;
}
}   // namespace f4m_142418800

// @f4 0x142418830
namespace f4m_142418830 {
// The subsystem the object registers with.
struct System
{
    unsigned char m_pad000[0x10];  // 0x00
    void* m_field10;               // 0x10
};

// The owner the object hangs off; the system pointer sits far into it.
struct Owner
{
    unsigned char m_pad000[0x2d0];  // 0x000
    System* m_field2d0;             // 0x2d0
};

// The object under construction.
struct TrackedObject
{
    void* m_vtbl;                    // 0x00
    unsigned char m_pad008[0x38];    // 0x08
    Owner* m_field40;                // 0x40
    unsigned char m_pad048[0x10];    // 0x48
    unsigned int m_id;               // 0x58
};

extern "C" void* DAT_142f19d70[];
extern "C" unsigned int DAT_146593ba0;

extern "C" void FUN_142216e20(TrackedObject* self, void* arg);
extern "C" void FUN_14207eff0(System* system, TrackedObject* self);
extern "C" void FUN_142106fe0(void* target, unsigned int id);

// Builds the tracked object on top of its base and registers it with the
// subsystem of the owner it was given.
TrackedObject* FUN_142418830(TrackedObject* self, void* arg)
{
    FUN_142216e20(self, arg);
    self->m_vtbl = DAT_142f19d70;
    self->m_id = DAT_146593ba0++;

    Owner* owner = self->m_field40;
    FUN_14207eff0(owner->m_field2d0, self);
    FUN_142106fe0(owner->m_field2d0->m_field10, self->m_id);
    return self;
}
}   // namespace f4m_142418830

// @f4 0x142418890
namespace f4m_142418890 {
struct MovieBinding
{
    unsigned char bindingState[0x20];
    uint32_t refsAndFlags;
};

struct MovieInstance
{
    unsigned char movieState[0xc8];
    uintptr_t taggedBinding;
};

void FUN_14206e3c0(MovieInstance* movie);
void FUN_1420c6790(MovieBinding* binding);

void FUN_142418890(MovieInstance* movie)
{
    const uintptr_t tagged = movie->taggedBinding;
    if (tagged)
    {
        if (tagged & 1)
        {
            movie->taggedBinding = tagged - 1;
            return FUN_14206e3c0(movie);
        }

        MovieBinding* binding = reinterpret_cast<MovieBinding*>(tagged);
        const uint32_t refsAndFlags = binding->refsAndFlags;
        if (refsAndFlags & 0x3fffff)
        {
            binding->refsAndFlags = refsAndFlags - 1;
            FUN_1420c6790(binding);
        }
    }
    return FUN_14206e3c0(movie);
}
}   // namespace f4m_142418890

// @f4 0x142418910
namespace f4m_142418910 {
struct Object;
struct Type1_40;
struct Type2_2d0;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char DAT_142f19d70[];
void FUN_1420c7540(unsigned int, Object*);
void FUN_14210b7a0(unsigned __int64, unsigned int);
void FUN_142219160(Object*);

void FUN_142418910(Object* apThis)
{
	Type1_40* v0 = apThis->p40;
	apThis->p0 = DAT_142f19d70;
	if (!v0->u9)
	{
	if (!v0->p2d0)
	{
	FUN_1420c7540(0, apThis);
	}
	unsigned __int64 v1 = v0->p2d0->u10;
	if (v1)
	{
	unsigned int v2 = apThis->u58;
	FUN_14210b7a0(v1, apThis->u58);
	}
	}
	FUN_142219160(apThis);
}
}   // namespace f4m_142418910

// @f4 0x142418970
namespace f4m_142418970 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_142418970(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142418970

// @f4 0x1424189e0
namespace f4m_1424189e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1424189e0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424189e0

// @f4 0x142418a20
namespace f4m_142418a20 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142418a20(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142418a20

// @f4 0x142418a60
namespace f4m_142418a60 {
struct Object;
struct Type1_40;
struct Type2_2d0;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

class Type_146577eb0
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
	virtual void V12(Object*);
};

extern char DAT_142f19d70[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_1420c7540(unsigned int, Object*);
void FUN_14210b7a0(unsigned __int64, unsigned int);
void FUN_142219160(Object*);

Object* FUN_142418a60(Object* apThis, unsigned int auiArg1)
{
	Type1_40* v0 = apThis->p40;
	apThis->p0 = DAT_142f19d70;
	if (!v0->u9)
	{
	if (!v0->p2d0)
	{
	FUN_1420c7540(0, apThis);
	}
	unsigned __int64 v1 = v0->p2d0->u10;
	if (v1)
	{
	FUN_14210b7a0(v1, apThis->u58);
	}
	}
	FUN_142219160(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142418a60

// @f4 0x142418b00
namespace f4m_142418b00 {
uint64_t FUN_142080150(uint64_t);
uint64_t FUN_142216e20(uint64_t, uint64_t);
uint64_t FUN_14207eff0(uint64_t, uint64_t);
uint64_t FUN_142106fe0(uint64_t, uint32_t);

extern unsigned char DAT_142f19d70[];
extern uint32_t DAT_146593ba0;

uint64_t FUN_142418b00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142080150(arg2);
    if (!(callResult1 == 0)) {
        FUN_142216e20(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f19d70);
        const uint32_t value4 = DAT_146593ba0;
        *reinterpret_cast<uint32_t*>(callResult1 + 0x58) = value4;
        DAT_146593ba0 = (DAT_146593ba0 + 1);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x40);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        FUN_14207eff0(value8, callResult1);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x58);
        const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value10 + 0x10);
        FUN_142106fe0(value12, value11);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142418b00

// @f4 0x142418ba0
namespace f4m_142418ba0 {
struct Result0;
struct Type1_40;
struct Type2_2d0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char DAT_142f19d70[];
extern unsigned int DAT_146593ba0;
Result0* FUN_142080150(unsigned __int64);
void FUN_142216e20(Result0*, unsigned __int64);
void FUN_14207eff0(Type2_2d0*, Result0*);
void FUN_142106fe0(unsigned __int64, unsigned int);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_142418ba0(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v1;
	if (r0)
	{
	FUN_142216e20(r0, auiArg2);
	r0->p0 = DAT_142f19d70;
	r0->u58 = DAT_146593ba0;
	++DAT_146593ba0;
	Type1_40* v0 = r0->p40;
	FUN_14207eff0(v0->p2d0, r0);
	FUN_142106fe0(v0->p2d0->u10, r0->u58);
	v1 = r0;
	}
	else
	{
	v1 = 0;
	}
	FUN_1420be0d0(auiArg1, v1);
}
}   // namespace f4m_142418ba0

// @f4 0x142418c30
namespace f4m_142418c30 {
struct DisplayObject;
struct DisplayObjectList;
struct ObjectClass;
struct ObjectInitData;

struct ClassReference
{
    ObjectClass* value;
};

struct MovieClasses
{
    unsigned char stateBeforeTrackedClass[0x1e0];
    ObjectClass* trackedClass;
};

struct MovieContext
{
    unsigned char stateBeforeClasses[0x10];
    MovieClasses* classes;
    unsigned char stateBeforeTracker[0x2b8];
    DisplayObjectList* trackedObjects;
};

struct DisplayObject
{
    unsigned char stateBeforeMovie[0x40];
    MovieContext* movie;

    void FUN_142418c30(void* parent, const ClassReference& objectClass, ObjectInitData* init,
                       bool initialize, uint32_t flags, bool update);
};

void FUN_142225860(DisplayObject* object, void* parent, const ClassReference& objectClass,
                   ObjectInitData* init, bool initialize, uint32_t flags, bool update);
void FUN_14207eff0(DisplayObjectList* list, DisplayObject* object);

void DisplayObject::FUN_142418c30(void* parent, const ClassReference& objectClass,
                                 ObjectInitData* init, bool initialize, uint32_t flags, bool update)
{
    FUN_142225860(this, parent, objectClass, init, initialize, flags, update);
    if (movie->classes->trackedClass == objectClass.value)
        FUN_14207eff0(movie->trackedObjects, this);
}
}   // namespace f4m_142418c30

// @f4 0x142418c90
namespace f4m_142418c90 {
uint64_t FUN_142103360(uint64_t);

uint64_t FUN_142418c90(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x2d0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x10);
    const uint64_t callResult1 = FUN_142103360(value4);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_142418c90

// @f4 0x142418cc0
namespace f4m_142418cc0 {
struct Object;
struct Type1_40;
struct Type2_2d0;
struct Arg1;

struct Object
{
	char pad00[0x40];
	Type1_40* p40;
};

struct Type1_40
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned char u0;
};

unsigned char FUN_142103310(unsigned __int64);

void FUN_142418cc0(Object* apThis, Arg1* apArg1)
{
	Type1_40* v0 = apThis->p40;
	unsigned char r0 = FUN_142103310(apThis->p40->p2d0->u10);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned char)v1;
}
}   // namespace f4m_142418cc0

// @f4 0x142418cf0
namespace f4m_142418cf0 {
// The Scaleform value the conversion reads.  src: reasoned name (RTTI family)
struct LookupValue {
    int32_t type;      // +0x00
    uint32_t pad04;    // +0x04
    uint64_t payload;  // +0x08
    double number;     // +0x10
};

// Converts the value and reports the result.  src: traced callee
extern "C" bool* FUN_142087060(LookupValue* value, bool* converted, int32_t* number);

// Releases the value's payload.  src: traced callee
extern "C" void FUN_1420c6b30(LookupValue* value);
extern "C" void FUN_1420c6890(LookupValue* value);

// Forwards the converted number to the value sink.  src: traced callee
extern "C" void FUN_142108fa0(void* sink, int32_t id, int32_t number);

// The object that owns the value sink.  src: reasoned name
struct ValueOwner {
    char pad00[0x40];
    void* field40;   // +0x40
    char pad48[0x10];
    int32_t field58; // +0x58
};

// Converts a double to the owner's number slot and forwards it.  src: reasoned name
void FUN_142418cf0(ValueOwner* self, double unused, double number)
{
    LookupValue value;
    value.number = number;
    value.type = 4;
    value.payload = 0;

    bool converted;
    int32_t result;
    bool ok = *FUN_142087060(&value, &converted, &result);

    if ((value.type & 0x1f) > 9) {
        // Bit 9 of the tag selects which release path the payload needs.
        uint8_t flags = (uint8_t)((uint32_t)value.type >> 9);
        if (flags & 1)
            FUN_1420c6b30(&value);
        else
            FUN_1420c6890(&value);
    }

    if (ok) {
        void* manager = *reinterpret_cast<void**>(static_cast<char*>(self->field40) + 0x2d0);
        void* sink = *reinterpret_cast<void**>(static_cast<char*>(manager) + 0x10);
        FUN_142108fa0(sink, self->field58, result);
    }
}
}   // namespace f4m_142418cf0

// @f4 0x142418d80
namespace f4m_142418d80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142419610(void*);

void FUN_142418d80(Object* apArg1)
{
    FUN_142419610(&apArg1->m8);
}
}   // namespace f4m_142418d80

// @f4 0x142418d90
namespace f4m_142418d90 {
struct Inner142418d90;

struct Outer142418d90 {
    void* unk00;
    uint8_t inner[0x8];
};

void FUN_142419210(void* inner, void* second, void* first);

// Forwards to the inner object with the two arguments in its order.
void FUN_142418d90(Outer142418d90* outer, void* first, void* second)
{
    FUN_142419210(outer->inner, second, first);
}
}   // namespace f4m_142418d90

// @f4 0x142418db0
namespace f4m_142418db0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_142418db0: hash a 64-bit value with the supplied seed.
uint32_t FUN_142418db0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_142418db0

// @f4 0x142418dd0
namespace f4m_142418dd0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_142418dd0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_142418dd0

// @f4 0x142418df0
namespace f4m_142418df0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_141b42c70(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_142418df0(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_141b42c70(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_142418df0

// @f4 0x142418e60
namespace f4m_142418e60 {
struct FixedStrW_142418e60 { const void* pData; };
extern "C" {
void FUN_141b42b90(FixedStrW_142418e60* dst, const FixedStrW_142418e60* src);
void FUN_141b42c70(FixedStrW_142418e60* dst, const FixedStrW_142418e60* src);
}
struct ScatterEntry_142418e60;
struct ScatterTable_142418e60;

extern "C" {
void FUN_142419150(ScatterEntry_142418e60* dst, ScatterEntry_142418e60* next, const FixedStrW_142418e60* key, const FixedStrW_142418e60* value);
}
extern ScatterEntry_142418e60* FUN_1424192b0(ScatterTable_142418e60* table, ScatterEntry_142418e60* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_142418e60 {
    FixedStrW_142418e60 key;
    FixedStrW_142418e60 value;
    ScatterEntry_142418e60* next;

    __forceinline ScatterEntry_142418e60(ScatterEntry_142418e60* nextEntry, const FixedStrW_142418e60& newKey, const FixedStrW_142418e60& newValue) {
        FUN_141b42b90(&key, &newKey); FUN_141b42b90(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_142418e60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142418e60* sentinel;

    bool SetAt(ScatterEntry_142418e60* entries, uint32_t hash, const FixedStrW_142418e60* key, const FixedStrW_142418e60* value);
};

// src: PC_PDB_2019 0x142418e60
bool ScatterTable_142418e60::SetAt(ScatterEntry_142418e60* entries, uint32_t hash, const FixedStrW_142418e60* key, const FixedStrW_142418e60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142418e60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142418e60(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142418e60* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_141b42c70(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142418e60* freeEntry = FUN_1424192b0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142418e60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_142419150(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142418e60), entry, sizeof(ScatterEntry_142418e60));
                        home->next = freeEntry;
                        FUN_142419150(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142418e60

// @f4 0x142418fd0
namespace f4m_142418fd0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1424193a0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142418e60(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142418fd0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142418e60(table, table->entries, keyHash, key, value, extra)) {
        FUN_1424193a0(table);
    }
}
}   // namespace f4m_142418fd0
