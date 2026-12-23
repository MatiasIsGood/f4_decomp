// src/f4staging/f4blk_141b20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141b2c000
namespace f4m_141b2c000 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_141b2c000(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_141b2c000

// @f4 0x141b2c010
namespace f4m_141b2c010 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_141b2c010(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141b2c010

// @f4 0x141b2c020
namespace f4m_141b2c020 {
class Device_141b2c020 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
};

struct Manager_141b2c020 {
    void* vtable;                    // 00
    Device_141b2c020* devices[5];    // 08
};

// src: reasoned; runs slot 5 on each of the five devices that exist. Name unknown.
void FUN_141b2c020(Manager_141b2c020* manager)
{
    for (int i = 0; i < 5; ++i) {
        Device_141b2c020* device = manager->devices[i];
        if (device) {
            device->Slot05();
        }
    }
}
}   // namespace f4m_141b2c020

// @f4 0x141b2c060
namespace f4m_141b2c060 {
extern unsigned char DAT_143846340;

// src: reasoned layout: a pending byte at +0x33 and its flag at +0x34
struct Object_141b2c060 {
    char unk00[0x33];
    unsigned char value;  // 33
    bool pending;         // 34
};

// src: reasoned; publishes the pending byte to the global once. Name unknown.
void FUN_141b2c060(Object_141b2c060* object)
{
    if (object->pending) {
        DAT_143846340 = object->value;
        object->pending = false;
    }
}
}   // namespace f4m_141b2c060

// @f4 0x141b2c080
namespace f4m_141b2c080 {
extern uint32_t DAT_143846370;
extern uint32_t DAT_143846388;
extern uint32_t DAT_1438463a0;
extern uint32_t DAT_1438463b8;
extern uint32_t DAT_1438463d0;
extern uint32_t DAT_1438463e8;
extern uint32_t DAT_143846400;
extern uint32_t DAT_143846418;
extern uint32_t DAT_143846430;

struct ConfigTriple_141b2c080 {
    uint32_t first;                      
    uint32_t second;                     
    uint32_t third;                      
};

struct Interface_141b2c080 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48(ConfigTriple_141b2c080* value) = 0;
    virtual void unk50() = 0;
};

struct Owner_141b2c080 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    Interface_141b2c080* iface;          
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint8_t flags[3];                    
};

void FUN_141b2c080(Owner_141b2c080* self, int index, bool value)
{
    if (self->iface == 0)
        return;

    if (!self->iface->unk18())
        return;

    self->flags[index] = value;

    int count = 0;
    for (int i = 0; i < 3; ++i) {
        if (self->flags[i] != 0) {
            ConfigTriple_141b2c080 config = {};
            switch (count) {
            case 0:
                config.first = DAT_143846370;
                config.second = DAT_143846388;
                config.third = DAT_1438463a0;
                break;
            case 1:
                config.first = DAT_1438463b8;
                config.second = DAT_1438463d0;
                config.third = DAT_1438463e8;
                break;
            case 2:
                config.first = DAT_143846400;
                config.second = DAT_143846418;
                config.third = DAT_143846430;
                break;
            }
            self->iface->unk48(&config);
            return;
        }
        ++count;
    }

    return self->iface->unk50();
}
}   // namespace f4m_141b2c080

// @f4 0x141b2c180
namespace f4m_141b2c180 {
uint64_t FUN_141b2f5e0(uint32_t);
class DispatchInterface141b2c180_76 {
public:

    virtual uint64_t Invoke() = 0;
};

void FUN_141b2c180(uint64_t arg1)
{
    const uint64_t callResult151 = FUN_141b2f5e0(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult151;
    const uint64_t callResult291 = FUN_141b2f5e0(4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult291;
    const uint64_t callResult431 = FUN_141b2f5e0(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult431;
    const uint64_t callResult571 = FUN_141b2f5e0(2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult571;
    const uint64_t callResult711 = FUN_141b2f5e0(2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = callResult711;
    uint64_t loopValue1 = callResult711;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arg1 + (loopValue2 * 8) + 0x8);
        if (!(value821 == 0)) {
            if (!(loopValue2 != 3)) {
                const uint64_t value961 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
                loopValue1 = value961;
                *reinterpret_cast<uint32_t*>(loopValue1 + 0xa8) = 1;
            }
            const uint64_t value1101 = *reinterpret_cast<const uint64_t*>(arg1 + (loopValue2 * 8) + 0x8);
            const uint64_t value1151 = *reinterpret_cast<const uint64_t*>(value1101);
            loopValue1 = value1151;
            const uint64_t callResult1181 = reinterpret_cast<DispatchInterface141b2c180_76*>(value1101)->Invoke();
            loopValue1 = callResult1181;
        }
        loopValue2 = (loopValue2 + 1);
        if (!(static_cast<int64_t>(loopValue2) < static_cast<int64_t>(5))) {
            break;
        }
    }
}
}   // namespace f4m_141b2c180

// @f4 0x141b2c220
namespace f4m_141b2c220 {
struct Cls_141b2c220 {
    uint8_t unk00[8];
    void* slots[5];
};

extern "C" void FUN_141b2c220(Cls_141b2c220* self)
{
    void** slot = &self->slots[0];
    uint64_t count = 5;
    do {
        void* obj = *slot;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[2])(obj);
            obj = *slot;
            if (obj != nullptr) {
                vtable = *reinterpret_cast<void***>(obj);
                reinterpret_cast<void(*)(void*, int)>(vtable[4])(obj, 1);
            }
            *slot = nullptr;
        }
        ++slot;
    } while (--count);
}
}   // namespace f4m_141b2c220

// @f4 0x141b2c850
namespace f4m_141b2c850 {
extern void* DAT_142e0d7e0[]; // ??_7CursorMoveEvent@@6B@

void FUN_140b43fd0(void* event); // base constructor

// A pointer-sized handle, cleared by value-initialisation.
struct Handle_141b2c850
{
    void* value;
};

// src: RTTI
class CursorMoveEvent
{
public:
    CursorMoveEvent* FUN_141b2c850(); // constructor

    void**   vtable; // 0x00
    uint32_t unk08;  // 0x08
    uint32_t unk0C;
    uint32_t unk10;  // 0x10
    uint8_t  unk14[0x1c];
    uint32_t unk30;  // 0x30
    uint32_t unk34;
    Handle_141b2c850 unk38; // 0x38
};

CursorMoveEvent* CursorMoveEvent::FUN_141b2c850()
{
    FUN_140b43fd0(this);
    vtable = DAT_142e0d7e0;
    unk08 = 1;
    unk38 = Handle_141b2c850();
    unk10 = 2;
    unk30 = 0xa00;
    return this;
}
}   // namespace f4m_141b2c850

// @f4 0x141b2c8d0
namespace f4m_141b2c8d0 {
struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x24];
	Member38 k38;
};
void FUN_140b43fd0(Object* apThis);
extern void* DAT_142e0d860[];
void FUN_141b41ca0(void* apThis);

Object* FUN_141b2c8d0(Object* apThis)
{
	FUN_140b43fd0(apThis);
	apThis->pVtable = DAT_142e0d860;
	FUN_141b41ca0(&apThis->k38);
	apThis->u8 = 3;
	apThis->u10 = 6;
	return apThis;
}
}   // namespace f4m_141b2c8d0

// @f4 0x141b2c910
namespace f4m_141b2c910 {
extern void* DAT_142e0d7c0[]; // ??_7MouseMoveEvent@@6B@

void FUN_140b43fd0(void* event); // base constructor

// A pointer-sized handle, cleared by value-initialisation.
struct Handle_141b2c910
{
    void* value;
};

// src: RTTI
class MouseMoveEvent
{
public:
    MouseMoveEvent* FUN_141b2c910(); // constructor

    void**   vtable; // 0x00
    uint32_t unk08;  // 0x08
    uint32_t unk0C;
    uint32_t unk10;  // 0x10
    uint8_t  unk14[0x1c];
    uint32_t unk30;  // 0x30
    uint32_t unk34;
    Handle_141b2c910 unk38; // 0x38
};

MouseMoveEvent* MouseMoveEvent::FUN_141b2c910()
{
    FUN_140b43fd0(this);
    vtable = DAT_142e0d7c0;
    unk08 = 1;
    unk38 = Handle_141b2c910();
    unk10 = 1;
    unk30 = 0xa00;
    return this;
}
}   // namespace f4m_141b2c910

// @f4 0x141b2c950
namespace f4m_141b2c950 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x24];
	unsigned __int64 u38;
	unsigned __int64 u40;
};
extern void* DAT_142e0d800[];
void FUN_140b43fd0(Object* apThis);

Object* FUN_141b2c950(Object* apThis)
{
	FUN_140b43fd0(apThis);
	apThis->pVtable = DAT_142e0d800;
	apThis->u8 = 2;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u10 = 4;
	return apThis;
}
}   // namespace f4m_141b2c950

// @f4 0x141b2c9f0
namespace f4m_141b2c9f0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142d1e1f8;
extern "C" void* DAT_145a5fa60;

struct Cls_141b2c9f0 {
    uint8_t unk00[0x788];
};

extern "C" void FUN_141b2c9f0(Cls_141b2c9f0* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* vft = &DAT_142d1e1f8;

    uint8_t* rbx = base + 0xf00;
    int esi = 2;
    do {
        rbx -= 0x40;
        FUN_141b41e60(rbx + 0x10);
        FUN_141b41e60(rbx);
        --esi;
        *reinterpret_cast<void**>(rbx - 0x28) = vft;
    } while (esi >= 0);

    uint8_t* rax = base + 0xe18;
    int ecx = 2;
    do {
        --ecx;
        rax -= 0x30;
        *reinterpret_cast<void**>(rax) = vft;
    } while (ecx >= 0);

    rbx = base + 0xd88;
    esi = 5;
    do {
        rbx -= 0x48;
        FUN_141b41e60(rbx + 0x28);
        --esi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (esi >= 0);

    rbx = base + 0xbd8;
    esi = 2;
    do {
        rbx -= 0x40;
        FUN_141b41e60(rbx + 0x28);
        --esi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (esi >= 0);

    rbx = base + 0xb18;
    int edi = 2;
    do {
        rbx -= 0x40;
        FUN_141b41e60(rbx + 0x28);
        --edi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (edi >= 0);

    rax = base + 0xa58;
    ecx = 0xe;
    do {
        --ecx;
        rax -= 0x30;
        *reinterpret_cast<void**>(rax) = vft;
    } while (ecx >= 0);

    rbx = base + 0x788;
    edi = 0x1d;
    do {
        rbx -= 0x40;
        FUN_141b41e60(rbx + 0x28);
        --edi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (edi >= 0);

    DAT_145a5fa60 = nullptr;
}
}   // namespace f4m_141b2c9f0

// @f4 0x141b2cb40
namespace f4m_141b2cb40 {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct DerivedEvent : InputEvent
{
    BSFixedString unknown028;
};

void FUN_141b2cb40(DerivedEvent* event)
{
    event->unknown028.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace f4m_141b2cb40

// @f4 0x141b2cb80
namespace f4m_141b2cb80 {
// The engine's fixed string; only its destructor is used here.  src: RTTI
class BSFixedString {
public:
    ~BSFixedString();

    void* m_data;
};

// The input event object whose two strings are released.  src: reasoned name
struct InputEvent {
    void* m_vtbl;           // +0x00
    uint8_t m_pad08[0x20];
    BSFixedString m_str28;  // +0x28
    uint8_t m_pad30[8];
    BSFixedString m_str38;  // +0x38
};

// The base input-event vtable.  src: RTTI
extern "C" uint8_t DAT_142d1e1f8[];

// Releases the two strings and installs the base event's vtable.
// src: reasoned name
void DestroyInputEvent(InputEvent* self)
{
    self->m_str38.~BSFixedString();
    self->m_str28.~BSFixedString();
    self->m_vtbl = DAT_142d1e1f8;
}
}   // namespace f4m_141b2cb80

// @f4 0x141b2cbb0
namespace f4m_141b2cbb0 {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct DerivedEvent : InputEvent
{
    BSFixedString unknown028;
};

void FUN_141b2cbb0(DerivedEvent* event)
{
    event->unknown028.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace f4m_141b2cbb0

// @f4 0x141b2cbe0
namespace f4m_141b2cbe0 {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct DerivedEvent : InputEvent
{
    BSFixedString unknown028;
};

void FUN_141b2cbe0(DerivedEvent* event)
{
    event->unknown028.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace f4m_141b2cbe0

// @f4 0x141b2cc10
namespace f4m_141b2cc10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b2c9f0(void*, int);

void* FUN_141b2cc10(void* apArg1, int apArg2)
{
    FUN_141b2c9f0(apArg1, apArg2);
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
}   // namespace f4m_141b2cc10

// @f4 0x141b2cc70
namespace f4m_141b2cc70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVInputEvent@@)
class InputEvent {
public:
    virtual ~InputEvent() {}
};

// src: RTTI (.?AVCharacterEvent@@)
class CharacterEvent : public InputEvent {
public:
    virtual ~CharacterEvent() {}
};

// src: RTTI (slot 0 of CharacterEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CharacterEvent* object, unsigned int flags)
{
    object->CharacterEvent::~CharacterEvent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b2cc70

// @f4 0x141b2ccc0
namespace f4m_141b2ccc0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InputEvent_140b44750 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent_140b44750* FUN_141b2ccc0(InputEvent_140b44750* self, uint32_t flags)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b2ccc0

// @f4 0x141b2cd30
namespace f4m_141b2cd30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVInputEvent@@)
class InputEvent {
public:
    virtual ~InputEvent() {}
};

// src: RTTI (.?AVDeviceConnectEvent@@)
class DeviceConnectEvent : public InputEvent {
public:
    virtual ~DeviceConnectEvent() {}
};

// src: RTTI (slot 0 of DeviceConnectEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeviceConnectEvent* object, unsigned int flags)
{
    object->DeviceConnectEvent::~DeviceConnectEvent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b2cd30

// @f4 0x141b2cd80
namespace f4m_141b2cd80 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct InputEvent_141b2cd80 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

extern "C" InputEvent_141b2cd80* FUN_141b2cd80(InputEvent_141b2cd80* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141b41e60(p + 0x38);
    FUN_141b41e60(p + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b2cd80

// @f4 0x141b2cdf0
namespace f4m_141b2cdf0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InputEvent_140b44750 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent_140b44750* FUN_141b2cdf0(InputEvent_140b44750* self, uint32_t flags)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b2cdf0

// @f4 0x141b2ce60
namespace f4m_141b2ce60 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InputEvent_140b44750 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent_140b44750* FUN_141b2ce60(InputEvent_140b44750* self, uint32_t flags)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b2ce60

// @f4 0x141b2cf00
namespace f4m_141b2cf00 {
extern unsigned char DAT_145b5be80[];
extern void* DAT_145a5fa60;
void* FUN_141b2c360(void*);

void FUN_141b2cf00()
{
    if (DAT_145a5fa60 == 0)
    {
        DAT_145a5fa60 = FUN_141b2c360(DAT_145b5be80);
    }
}
}   // namespace f4m_141b2cf00

// @f4 0x141b2cf30
namespace f4m_141b2cf30 {
extern unsigned char DAT_145b5be80[];
extern void* DAT_145a5fa60;
void* FUN_141b2c360(void*);

void FUN_141b2cf30()
{
    if (DAT_145a5fa60 == 0)
    {
        DAT_145a5fa60 = FUN_141b2c360(DAT_145b5be80);
    }
}
}   // namespace f4m_141b2cf30

// @f4 0x141b2cf60
namespace f4m_141b2cf60 {
extern void* DAT_145a5fa60;
void FUN_141b2c9f0(void*);

void FUN_141b2cf60()
{
    if (DAT_145a5fa60 != 0)
    {
        FUN_141b2c9f0(DAT_145a5fa60);
        DAT_145a5fa60 = 0;
    }
}
}   // namespace f4m_141b2cf60

// @f4 0x141b2cf90
namespace f4m_141b2cf90 {
extern void* DAT_145a5fa60;
void FUN_141b2c9f0(void*);

void FUN_141b2cf90()
{
    if (DAT_145a5fa60 != 0)
    {
        FUN_141b2c9f0(DAT_145a5fa60);
        DAT_145a5fa60 = 0;
    }
}
}   // namespace f4m_141b2cf90

// @f4 0x141b2cfe0
namespace f4m_141b2cfe0 {
struct Object;
struct Arg1;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x10];
	unsigned int u24;
	Member28_Object k28;
	unsigned int u30;
	unsigned char u34;
	char pad35[0x3];
	unsigned int u38;
	unsigned int u3c;
};

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x18];
	unsigned int u24;
	Member28_Arg1 k28;
	unsigned int u30;
	unsigned char u34;
	char pad35[0x3];
	unsigned int u38;
	unsigned int u3c;
};

extern void* DAT_142d1e238[];
void FUN_140b43fd0();
void FUN_141b41ed0(void*, void*);

Object* FUN_141b2cfe0(Object* apThis, Arg1* apArg1)
{
	FUN_140b43fd0();
	apThis->u10 = 0;
	apThis->pVtable = DAT_142d1e238;
	apThis->u8 = apArg1->u8;
	apThis->u24 = apArg1->u24;
	apThis->u30 = apArg1->u30;
	apThis->u38 = apArg1->u38;
	apThis->u3c = apArg1->u3c;
	FUN_141b41ed0(&apThis->k28, &apArg1->k28);
	apThis->u34 = (unsigned char)apArg1->u34;
	return apThis;
}
}   // namespace f4m_141b2cfe0
