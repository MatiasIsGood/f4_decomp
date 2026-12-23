// src/f4staging/f4blk_142060000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142068050
namespace f4m_142068050 {
extern "C" void FUN_14206ccf0(void* self);
extern "C" void* DAT_146577eb0;

struct Container_142066610 {
    void* data;
    uint64_t count;
};

extern "C" void FUN_142068050(Container_142066610* self)
{
    uint64_t count = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            FUN_14206ccf0(p);
            p -= 0x30;
        } while (--count);
    }
    void** vtable = *reinterpret_cast<void***>(DAT_146577eb0);
    void* data = self->data;
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(DAT_146577eb0, data);
}
}   // namespace f4m_142068050

// @f4 0x142068120
namespace f4m_142068120 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142068120(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142068120

// @f4 0x142068150
namespace f4m_142068150 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142068150(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142068150

// @f4 0x1420683b0
namespace f4m_1420683b0 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void FUN_14206bb00(Object* obj);
void FUN_142084d90(Object* obj);

void FUN_1420683b0(Object* obj)
{
    FUN_14206bb00(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    FUN_142084d90(obj);
}
}   // namespace f4m_1420683b0

// @f4 0x1420683d0
namespace f4m_1420683d0 {
// The object manager whose vtable slot 0x60 releases one object.  src: reasoned
// name (Scaleform AS2 allocation manager, see DAT_146577eb0)
struct As2Manager {
    virtual void v00();   // 0x00
    virtual void v08();   // 0x08
    virtual void v10();   // 0x10
    virtual void v18();   // 0x18
    virtual void v20();   // 0x20
    virtual void v28();   // 0x28
    virtual void v30();   // 0x30
    virtual void v38();   // 0x38
    virtual void v40();   // 0x40
    virtual void v48();   // 0x48
    virtual void v50();   // 0x50
    virtual void v58();   // 0x58
    virtual void Free(void* object);  // 0x60
};

extern "C" As2Manager* DAT_146577eb0;

// A smart pointer holding one managed object and a pending-release flag.
// src: reasoned name
struct ManagedRef {
    void* object;     // +0x00
    uint8_t flag;     // +0x08
};

// Releases the held object and clears the reference.  A set flag means the
// object's first field also has to be released first.  src: reasoned name
void ManagedRef_Release(ManagedRef* self)
{
    void* object = self->object;
    if (object) {
        if (self->flag) {
            self->flag = 0;
            DAT_146577eb0->Free(*(void**)object);
            DAT_146577eb0->Free(object);
        }
        self->object = 0;
        self->flag = 0;
        return;
    }
    self->flag = 0;
}
}   // namespace f4m_1420683d0

// @f4 0x142068440
namespace f4m_142068440 {
struct ScaleformHeap {
    const void* const* dispatch;

    void Free(void* memory)
    {
        enum { FreeSlot = 12 };
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[FreeSlot])(this, memory);
    }
};

extern ScaleformHeap* DAT_146577eb0;

struct BufferStorage {
    void* data;
};

struct BufferOwner {
    BufferStorage* storage;
    bool ownsStorage;
    void FUN_142068440();
};

void BufferOwner::FUN_142068440()
{
    BufferStorage* current = storage;
    if (current) {
        if (ownsStorage) {
            ownsStorage = false;
            DAT_146577eb0->Free(current->data);
            DAT_146577eb0->Free(current);
        }
        storage = 0;
    }
    ownsStorage = false;
}
}   // namespace f4m_142068440

// @f4 0x1420684b0
namespace f4m_1420684b0 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* object);
};

struct Object
{
    void* pointer;
    bool flag;
};

extern Interface* DAT_146577eb0;

void FUN_1420684b0(Object* object)
{
    void* pointer = object->pointer;
    if (pointer != NULL)
    {
        if (object->flag != 0)
        {
            object->flag = false;
            DAT_146577eb0->unknown060(*(void**)pointer);
            DAT_146577eb0->unknown060(pointer);
        }
        object->pointer = NULL;
        object->flag = false;
    }
    else
    {
        object->flag = false;
    }
}
}   // namespace f4m_1420684b0

// @f4 0x142068520
namespace f4m_142068520 {
// The engine's global memory heap. Only the slot this code calls is known; the others keep placeholder names.
struct MemoryHeap {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

struct HeldObject;
void FUN_142067a20(HeldObject* object);

// A pointer that may own what it points to.
struct OwningPointer {
    HeldObject* object;
    bool owned;
};

// Drops the pointer, destroying and freeing the object first when it is owned.
void FUN_142068520(OwningPointer* pointer) {
    HeldObject* object = pointer->object;
    if (object) {
        if (pointer->owned) {
            pointer->owned = false;
            FUN_142067a20(object);
            DAT_146577eb0->Free(object);
        }
        pointer->object = 0;
        pointer->owned = false;
    } else {
        pointer->owned = false;
    }
}
}   // namespace f4m_142068520

// @f4 0x142068580
namespace f4m_142068580 {
class DispatchInterface142068580_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface142068580_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

void FUN_142068580(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        if (!(value211 == 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value101);
            if (!(value311 == 0)) {
                const uint64_t value391 = DAT_146577eb0;
                const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value391);
                reinterpret_cast<DispatchInterface142068580_31*>(value391)->Invoke(value311);
            }
            const uint64_t value521 = DAT_146577eb0;
            const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface142068580_41*>(value521)->Invoke(value101);
        }
        *reinterpret_cast<uint64_t*>(arg1) = 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
}
}   // namespace f4m_142068580

// @f4 0x1420685f0
namespace f4m_1420685f0 {
struct FUN_1420685f0_Struct {
    void* ptr;
    uint8_t flag;
};

extern "C" void FUN_1420685f0(FUN_1420685f0_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        if (self->flag != 0) {
            self->flag = 0;
            void** vtable = *reinterpret_cast<void***>(ptr);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(ptr, 1);
        }
        self->ptr = nullptr;
    }
    self->flag = 0;
}
}   // namespace f4m_1420685f0

// @f4 0x142068630
namespace f4m_142068630 {
struct ScopedHandle_142068630
{
    void* handle;
    uint8_t owned;
};

class HandleManager_142068630
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* handle);
};

extern HandleManager_142068630* DAT_146577eb0;

void FUN_142068630(ScopedHandle_142068630* scoped)
{
    if (scoped->handle != 0)
    {
        if (scoped->owned != 0)
        {
            scoped->owned = 0;
            DAT_146577eb0->unk60(scoped->handle);
        }
        scoped->handle = 0;
    }
    else
    {
        scoped->owned = 0;
        return;
    }
    scoped->owned = 0;
}
}   // namespace f4m_142068630

// @f4 0x142068680
namespace f4m_142068680 {
uint64_t FUN_14208f620(uint64_t, uint64_t);
class DispatchInterface142068680_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface142068680_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

void FUN_142068680(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        if (!(value211 == 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value101 + 0x10);
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value101 + 0x8);
            FUN_14208f620(value351, value311);
            const uint64_t value441 = DAT_146577eb0;
            const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value101 + 0x8);
            const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value441);
            reinterpret_cast<DispatchInterface142068680_3a*>(value441)->Invoke(value511);
            const uint64_t value611 = DAT_146577eb0;
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value611);
            reinterpret_cast<DispatchInterface142068680_4a*>(value611)->Invoke(value101);
        }
        *reinterpret_cast<uint64_t*>(arg1) = 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
}
}   // namespace f4m_142068680

// @f4 0x142068700
namespace f4m_142068700 {
extern "C" {
    void FUN_1421cc050(void* param);
    void FUN_14213e730(void* param);
}

void FUN_142068700(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        FUN_1421cc050(rcx_ptr);
    }
    FUN_14213e730(param);
}
}   // namespace f4m_142068700

// @f4 0x1420687d0
namespace f4m_1420687d0 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1420687d0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1420687d0

// @f4 0x142068830
namespace f4m_142068830 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct WideTableEntry_142068830
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0_142068830
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry_142068830 entries[1];
};

struct WideTableOwner_142068830
{
    TableData_1420691b0_142068830* data;
};

void FUN_142068830(WideTableOwner_142068830* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            DAT_146577eb0->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_142068830

// @f4 0x142068970
namespace f4m_142068970 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142068970
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142068970* data;
};

void FUN_142068970(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142068970

// @f4 0x142068a30
namespace f4m_142068a30 {
extern "C" void FUN_142067a20(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_142068a30 {
    uint8_t unk00[8];
    void* ptr08;
    uint8_t flag10;
};

extern "C" void FUN_142068a30(Cls_142068a30* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        if (self->flag10 != 0) {
            self->flag10 = 0;
            FUN_142067a20(p);
            void* obj = DAT_146577eb0;
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, p);
        }
        self->ptr08 = nullptr;
        self->flag10 = 0;
        return;
    }
    self->flag10 = 0;
}
}   // namespace f4m_142068a30

// @f4 0x142068ad0
namespace f4m_142068ad0 {
// Destructor of a small Scaleform AS3 record (name unknown) holding a counted object (+8) and a Value (+0x10):
// releases the value (a weak reference drops its proxy and clears the value; other reference kinds go through
// ReleaseInternal), then drops the object's reference (FUN_1421aca00 frees it on the last one).

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

class Value;
void FUN_1420c6890(Value* value) throw();  // ReleaseInternal

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
    int32_t RefCount;
};

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, then the value storage)
class Value
{
public:
    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void ReleaseWeakRef() throw()
    {
        WeakProxy* p = proxy;
        if (--p->RefCount == 0)
            DAT_146577eb0->Free(p);
        proxy = 0;
        value = 0;
        value2 = 0;
        kind = 0;
        weakRef = 0;
    }

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    bool IsWeakRef() const { return weakRef != 0; }

    WeakProxy* proxy;   // 08
    void* value;        // 10
    void* value2;       // 18
};

// src: Scaleform SDK (AS3 RefCountBaseGC: the count at +0x18)
class RefCountBaseGC142068ad0
{
public:
    void Release() throw()
    {
        if (--RefCount == 0)
            FUN_1421aca00();
    }
    void FUN_1421aca00() throw();

    char unk00[0x18];
    int32_t RefCount;   // 18
};

// A held reference that is always set.
struct ObjectRef142068ad0
{
    ~ObjectRef142068ad0() throw() { object->Release(); }

    RefCountBaseGC142068ad0* object;
};

struct Record142068ad0
{
    ~Record142068ad0();

    void* unk00;                 // 00
    ObjectRef142068ad0 owner;    // 08
    Value value;                 // 10
};

Record142068ad0::~Record142068ad0()
{
}

}}  // GFx::AS3
}   // Scaleform
}   // namespace f4m_142068ad0

// @f4 0x142068b70
namespace f4m_142068b70 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject142068b70 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void FUN_1420c6790(GcObject142068b70* object);

struct Owner142068b70 {
    char pad00[0x18];
    int32_t users;  // 18
};
// Release the owner once its last user is gone.
void FUN_1421aca00(Owner142068b70* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Value142068b70 {
    Owner142068b70* owner;  // 00
    uintptr_t object;       // 08

    void FUN_142068b70();
};

// Release the held object and the owner.
void Value142068b70::FUN_142068b70()
{
    uintptr_t held = object;
    if (held != 0)
    {
        if (held & 1)
        {
            object = held - 1;
        }
        else
        {
            GcObject142068b70* gcObject = reinterpret_cast<GcObject142068b70*>(held);
            uint32_t count = gcObject->refCount;
            if (count & 0x3fffff)
            {
                gcObject->refCount = count - 1;
                FUN_1420c6790(gcObject);
            }
        }
    }
    Owner142068b70* valueOwner = owner;
    if (--valueOwner->users == 0)
    {
        FUN_1421aca00(valueOwner);
    }
}
}   // namespace f4m_142068b70

// @f4 0x142068bc0
namespace f4m_142068bc0 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject142068bc0 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void FUN_1420c6790(GcObject142068bc0* object);

struct Owner142068bc0 {
    char pad00[0x18];
    int32_t users;  // 18
};
// Release the owner once its last user is gone.
void FUN_1421aca00(Owner142068bc0* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Value142068bc0 {
    Owner142068bc0* owner;  // 00
    uintptr_t object;       // 08

    void FUN_142068bc0();
};

// Release the held object and the owner.
void Value142068bc0::FUN_142068bc0()
{
    uintptr_t held = object;
    if (held != 0)
    {
        if (held & 1)
        {
            object = held - 1;
        }
        else
        {
            GcObject142068bc0* gcObject = reinterpret_cast<GcObject142068bc0*>(held);
            uint32_t count = gcObject->refCount;
            if (count & 0x3fffff)
            {
                gcObject->refCount = count - 1;
                FUN_1420c6790(gcObject);
            }
        }
    }
    Owner142068bc0* valueOwner = owner;
    if (--valueOwner->users == 0)
    {
        FUN_1421aca00(valueOwner);
    }
}
}   // namespace f4m_142068bc0

// @f4 0x142068c40
namespace f4m_142068c40 {
class Allocator_142068c40
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_142068c40* DAT_146577eb0;

struct Shared_142068c40
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
};

void FUN_1421aca00(Shared_142068c40* s) throw();

struct Variant_142068c40
{
    uint32_t flags;                     // 0x08 of owner
    uint32_t pad04;
    int32_t* block;                     // 0x10
    void* f18;
    void* f20;

    void FUN_1420c6890() throw();


    void Clear() throw()
    {
        uint32_t f = flags;
        bool heap = (f >> 9) & 1;
        if ((int)(f & 0x1f) > 9)
        {
            if (heap)
            {
                int32_t* b = block;
                if (--*b == 0)
                    DAT_146577eb0->Free(b);
                block = 0;
                flags &= 0xfffffde0;
                f18 = 0;
                f20 = 0;
            }
            else
            {
                FUN_1420c6890();
            }
        }
    }
};

struct Value_142068c40
{
    Shared_142068c40* shared;           // 0x00
    Variant_142068c40 variant;          // 0x08

    void FUN_142068c40();
};

void Value_142068c40::FUN_142068c40()
{
    variant.Clear();
    Shared_142068c40* s = shared;
    if (--s->refCount == 0)
        FUN_1421aca00(s);
}
}   // namespace f4m_142068c40

// @f4 0x142068ce0
namespace f4m_142068ce0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142068ce0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142068ce0* data;
};

void FUN_142068ce0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142068ce0

// @f4 0x142068d40
namespace f4m_142068d40 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142068d40
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142068d40* data;
};

void FUN_142068d40(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142068d40

// @f4 0x142068dc0
namespace f4m_142068dc0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142068dc0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142068dc0* data;
};

void FUN_142068dc0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142068dc0

// @f4 0x142068e20
namespace f4m_142068e20 {
// Scaleform memory heap (Free is vtable slot 12).
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* p);
};

extern MemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap

// Scaleform Memory::Free: frees through the global heap, ignoring null.
inline void MemoryFree(void* p)
{
    if (p) {
        DAT_146577eb0->Free(p);
    }
}

// Scaleform HashSet storage: entry count and size mask, then 32-byte entries.
struct HashEntry
{
    int64_t  nextInChain;  // 00: -2 when empty
    uint64_t hashValue;    // 08
    uint64_t key;          // 10
    uint64_t value;        // 18

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear() { nextInChain = -2; }
};

struct HashTable
{
    uint64_t  entryCount;  // 00
    uint64_t  sizeMask;    // 08
    HashEntry entries[1];  // 10
};

struct HashSetBase
{
    HashTable* pTable;

    void Clear();
};

// src: reasoned name (Scaleform HashSetBase::Clear shape: empty every entry, free the table).
void HashSetBase::Clear()
{
    if (pTable) {
        for (uint64_t i = 0, n = pTable->sizeMask; i <= n; ++i) {
            HashEntry* e = &pTable->entries[i];
            if (!e->IsEmpty()) {
                e->Clear();
            }
        }
        MemoryFree(pTable);
        pTable = 0;
    }
}
}   // namespace f4m_142068e20

// @f4 0x142068f10
namespace f4m_142068f10 {
struct Allocator_142068f10
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_142068f10* DAT_146577eb0;

struct Slot_142068f10
{
    uint64_t key; // 0xFFFFFFFFFFFFFFFE when the slot is empty
    uint64_t unk08;
    uint64_t unk10;
};

struct Table_142068f10
{
    uint64_t       unk00;
    uint64_t       mask;  // 0x08, slot count minus one
    Slot_142068f10 slots[1]; // 0x10
};

struct Map_142068f10
{
    void FUN_142068f10();

    Table_142068f10* table; // 0x00
};

// Empties every slot and frees the table.
void Map_142068f10::FUN_142068f10()
{
    if (table)
    {
        uint64_t last = table->mask;
        for (uint64_t i = 0; i <= last; ++i)
        {
            if (table->slots[i].key != 0xFFFFFFFFFFFFFFFE)
            {
                table->slots[i].key = 0xFFFFFFFFFFFFFFFE;
            }
        }
        DAT_146577eb0->Free(table);
        table = NULL;
    }
}
}   // namespace f4m_142068f10

// @f4 0x142068f70
namespace f4m_142068f70 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142068f70
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142068f70* data;
};

void FUN_142068f70(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142068f70

// @f4 0x142068fd0
namespace f4m_142068fd0 {
class MemoryManager_142068fd0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct Object_142068fd0;

struct Slot_142068fd0 {
    int64_t key;            // 0x00
    uint64_t unk08;         // 0x08
    Object_142068fd0* obj;  // 0x10
    uint8_t owned;          // 0x18
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
};

struct Table_142068fd0 {
    uint64_t unk00;
    uint64_t lastIndex;     // 0x08
    Slot_142068fd0 slots[1];    // 0x10
};

class HandleManager_142068630;

extern HandleManager_142068630* DAT_146577eb0;

void FUN_142067a20(Object_142068fd0* obj);

void FUN_142068fd0(Table_142068fd0** self)
{
    Table_142068fd0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142068fd0& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Object_142068fd0* obj = slot.obj;
                if (obj) {
                    if (slot.owned) {
                        slot.owned = 0;
                        FUN_142067a20(obj);
                        ((MemoryManager_142068fd0*)DAT_146577eb0)->unk60(obj);
                    }
                    slot.obj = 0;
                }
                slot.owned = 0;
                slot.key = -2;
            }
        }
        ((MemoryManager_142068fd0*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142068fd0
