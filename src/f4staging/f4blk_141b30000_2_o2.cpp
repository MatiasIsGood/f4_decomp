// src/f4staging/f4blk_141b30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b32000
namespace f4m_141b32000 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e0e658[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141b32000();
};
// Base class constructor.
void FUN_141b2e200(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141b32000()
{
    FUN_141b2e200(this);
    vftable = DAT_142e0e658;
    return this;
}
}   // namespace f4m_141b32000

// @f4 0x141b32030
namespace f4m_141b32030 {
extern void* DAT_142e0db18[];
void FUN_141b2ffb0(void* apThis);
void FUN_141b2eab0(void* apThis);
void FUN_141b2e9f0(void* apThis);

void FUN_141b32030(void** apThis)
{
	*apThis = DAT_142e0db18;
	FUN_141b2ffb0(apThis);
	FUN_141b2eab0(reinterpret_cast<char*>(apThis) + 0x48);
	FUN_141b2e9f0(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b32030

// @f4 0x141b32060
namespace f4m_141b32060 {
extern void* DAT_142e0db18[];
void FUN_141b2ffb0(void* apThis);
void FUN_141b2eab0(void* apThis);
void FUN_141b2e9f0(void* apThis);

void FUN_141b32060(void** apThis)
{
	*apThis = DAT_142e0db18;
	FUN_141b2ffb0(apThis);
	FUN_141b2eab0(reinterpret_cast<char*>(apThis) + 0x48);
	FUN_141b2e9f0(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b32060

// @f4 0x141b32090
namespace f4m_141b32090 {
class BSInputDevice;

void FUN_141b2ffb0(BSInputDevice* device) throw();

// The device's two button hash maps (BSTHashMap, 0x30 bytes each); only their destructors are used here.
struct BSInputDeviceButtonMap {
    ~BSInputDeviceButtonMap();

    uint32_t unk00;
    uint32_t freeCount;     // 0x04
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t sentinel;      // 0x10
    uint64_t unk18;
    void* entries;          // 0x20
    uint64_t unk28;
};

struct BSInputDeviceCodeMap {
    ~BSInputDeviceCodeMap();

    uint32_t unk00;
    uint32_t freeCount;     // 0x04
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t sentinel;      // 0x10
    uint64_t unk18;
    void* entries;          // 0x20
    uint64_t unk28;
};

void FUN_141b2e9f0(BSInputDeviceButtonMap* map) throw();
void FUN_141b2eab0(BSInputDeviceCodeMap* map) throw();

inline BSInputDeviceButtonMap::~BSInputDeviceButtonMap() { FUN_141b2e9f0(this); }
inline BSInputDeviceCodeMap::~BSInputDeviceCodeMap() { FUN_141b2eab0(this); }

// src: RTTI (BSInputDevice vtable)
class BSInputDevice {
public:
    virtual ~BSInputDevice();

    uint32_t deviceType;                    // 0x08
    uint32_t deviceID;                      // 0x0C
    uint64_t unk10;
    BSInputDeviceButtonMap buttonNameMap;   // 0x18
    BSInputDeviceCodeMap buttonCodeMap;     // 0x48
};

BSInputDevice::~BSInputDevice()
{
    FUN_141b2ffb0(this);
}
}   // namespace f4m_141b32090

// @f4 0x141b320c0
namespace f4m_141b320c0 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b2ffb0(void* p);
    void FUN_141b2eab0(void* p);
    void FUN_141b2e9f0(void* p);
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* FUN_141b320c0(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    FUN_141b2ffb0(self);
    FUN_141b2eab0(&self->m48);
    FUN_141b2e9f0(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b320c0

// @f4 0x141b32140
namespace f4m_141b32140 {
// src: RTTI (??_7BSInputDevice@@6B@ vtable reference in the target).
// The input device base object; only the fields the initializer touches are named.
struct BSInputDevice {
    virtual void vfunc() {}
    void* unk08;
    void* unk10;
    void* field18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* field48;
    void* unk50;
    void* unk58;

    BSInputDevice(int arg);
};

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern void FUN_141b0f450(void* a1, void* a2);
extern void FUN_141b0f2e0(void* a1, void* a2, void* a3);
extern void FUN_141b2ffb0(void* a1);
extern void FUN_141b2eab0(void* a1);
extern void FUN_141b2e9f0(void* a1);

// BSInputDevice base initializer (BSPCGamepadDeviceDelegate, virtual slot 4).
BSInputDevice::BSInputDevice(int arg)
{
    FUN_141b2ffb0(this);
    FUN_141b2eab0(&field48);
    FUN_141b2e9f0(&field18);
    if (arg & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_141b32140

// @f4 0x141b321c0
namespace f4m_141b321c0 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;extern void* DAT_142e0e4d8[];extern void* DAT_142e0db18[];
struct Data{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void DeleteThis(unsigned);};
struct Part18{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void FUN_141b2e9f0();};struct Part48{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void FUN_141b2eab0();};struct Object{void* vtable;void* field08;void* field10;Part18 a;Part48 b;Data* data;void FUN_141b2ffb0();Object* FUN_141b321c0(unsigned);};Object* Object::FUN_141b321c0(unsigned flags){vtable=DAT_142e0e4d8;if(data)data->DeleteThis(1);vtable=DAT_142e0db18;FUN_141b2ffb0();b.FUN_141b2eab0();a.FUN_141b2e9f0();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(this,false);}return this;}
}   // namespace f4m_141b321c0

// @f4 0x141b32260
namespace f4m_141b32260 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b2ffb0(void* p);
    void FUN_141b2eab0(void* p);
    void FUN_141b2e9f0(void* p);
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* FUN_141b32260(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    FUN_141b2ffb0(self);
    FUN_141b2eab0(&self->m48);
    FUN_141b2e9f0(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b32260

// @f4 0x141b322e0
namespace f4m_141b322e0 {
class BSPCGamepadDeviceDelegate;

void FUN_141b322e0(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b322e0

// @f4 0x141b322f0
namespace f4m_141b322f0 {
class BSPCGamepadDeviceDelegate;

void FUN_141b322f0(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b322f0

// @f4 0x141b32300
namespace f4m_141b32300 {
class BSPCGamepadDeviceDelegate;

void FUN_141b32300(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b32300

// @f4 0x141b32310
namespace f4m_141b32310 {
struct Obj {
    char m_pad[0xac];
    unsigned char m_value;
};

void FUN_141b32310(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141b32310

// @f4 0x141b32320
namespace f4m_141b32320 {
struct Object_141b32320
{
    uint8_t unk00[0xC];
    uint32_t value; // 0x0C
};

// Sets the 32-bit field at offset 0xC.
void FUN_141b32320(Object_141b32320* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141b32320

// @f4 0x141b32330
namespace f4m_141b32330 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void FUN_141b32330(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141b32330

// @f4 0x141b32340
namespace f4m_141b32340 {
class BSPCGamepadDeviceDelegate;

void FUN_141b32340(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b32340

// @f4 0x141b32350
namespace f4m_141b32350 {
class BSPCGamepadDeviceDelegate;

void FUN_141b32350(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace f4m_141b32350

// @f4 0x141b32360
namespace f4m_141b32360 {
extern char DAT_143846610;
extern int8_t DAT_143846614;
extern uint64_t DAT_142e0e6d0;
extern void* __restrict DAT_142e0e778;

struct Stream {
    uint8_t data[0x40];
    Stream(const Stream& rhs_) { memcpy(data, rhs_.data, sizeof(data)); }
    Stream() {}
};

void FUN_141b40260(Stream*, const void*, uint32_t) throw();
void FUN_141b2fb80(void*, Stream*);
void FUN_141b40310(Stream*) throw();
struct BSMouseDevice {
    void* vtbl;
    volatile int64_t f08;
    uint8_t pad10[0xc];
    uint32_t f1c;
    int32_t f1c_hi;
    uint32_t f24;
    void* volatile f28;
    uint8_t pad30[8];
    uint64_t f38;
    uint8_t pad40[12];
    int32_t f4c;
    int32_t f4c_hi;
    uint16_t f54;
    uint16_t f54_hi;
    void* f58;
    uint8_t pad60[8];
    int64_t f68;
    BSMouseDevice& operator=(const BSMouseDevice& rhs_) { vtbl = rhs_.vtbl; f08 = rhs_.f08; f1c = rhs_.f1c; f1c_hi = rhs_.f1c_hi; f24 = rhs_.f24; f28 = rhs_.f28; f38 = rhs_.f38; f4c = rhs_.f4c; f4c_hi = rhs_.f4c_hi; f54 = rhs_.f54; f54_hi = rhs_.f54_hi; f58 = rhs_.f58; f68 = rhs_.f68; memcpy(pad10, rhs_.pad10, sizeof(pad10)); memcpy(pad30, rhs_.pad30, sizeof(pad30)); memcpy(pad40, rhs_.pad40, sizeof(pad40)); memcpy(pad60, rhs_.pad60, sizeof(pad60)); return *this; }
};

BSMouseDevice* FUN_141b32360(BSMouseDevice* __restrict self)
{
    
    {
      Stream s;
    
      ((uint64_t*)&self->f1c)[0] = 0;
      (&self->f08)[0] = 0x1;
      (&self->f28)[0] = &DAT_143846610;
      (&self->f24)[0] = 0;
      (&self->f38)[0] = 0;
      (&self->f58)[0] = &DAT_143846614;
      ((uint64_t*)&self->f4c)[0] = 0;
      ((uint32_t*)&self->f54)[0] = 0;
      (&self->f68)[0] = 0;
    
    
      auto t1 = (void**)self;
      (((((t1)))))[0] = &DAT_142e0e778;
    
      FUN_141b40260(&s, &DAT_142e0e6d0, 0x9cu);
      FUN_141b2fb80(self, &s);
      FUN_141b40310(&s);
    }
    return (BSMouseDevice*)(self);
}
}   // namespace f4m_141b32360

// @f4 0x141b323e0
namespace f4m_141b323e0 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b2ffb0(void* p);
    void FUN_141b2eab0(void* p);
    void FUN_141b2e9f0(void* p);
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* FUN_141b323e0(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    FUN_141b2ffb0(self);
    FUN_141b2eab0(&self->m48);
    FUN_141b2e9f0(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b323e0

// @f4 0x141b32460
namespace f4m_141b32460 {
struct DispatchObject141b32460 { const void* dispatch; };
extern const char DAT_142e0e7b8[];
void FUN_141b31600(DispatchObject141b32460* self);

DispatchObject141b32460* FUN_141b32460(DispatchObject141b32460* self)
{
    FUN_141b31600(self);
    self->dispatch = DAT_142e0e7b8;
    return self;
}
}   // namespace f4m_141b32460

// @f4 0x141b32490
namespace f4m_141b32490 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b2ffb0(void* p);
    void FUN_141b2eab0(void* p);
    void FUN_141b2e9f0(void* p);
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* FUN_141b32490(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    FUN_141b2ffb0(self);
    FUN_141b2eab0(&self->m48);
    FUN_141b2e9f0(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b32490

// @f4 0x141b32510
namespace f4m_141b32510 {
struct Object;

struct Object
{
	char pad00[0xb8];
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	unsigned __int64 ue0;
	unsigned __int64 ue8;
	unsigned __int64 uf0;
	unsigned __int64 uf8;
	unsigned __int64 u100;
};

extern unsigned __int64 DAT_1459da210;
void FUN_141b27a00(unsigned __int64, unsigned int);

void FUN_141b32510(Object* apThis)
{
	FUN_141b27a00(DAT_1459da210, 0);
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	apThis->ue0 = 0;
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf8 = 0;
	apThis->u100 = 0;
}
}   // namespace f4m_141b32510

// @f4 0x141b32900
namespace f4m_141b32900 {
class BSPCGamepadDevice;

void FUN_141b32900(BSPCGamepadDevice*)
{
}
}   // namespace f4m_141b32900

// @f4 0x141b32910
namespace f4m_141b32910 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsB8AndC0AndC8AndD0AndD8AndE0AndE8AndF0AndF8And100(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 184) = 0;
    *reinterpret_cast<uint64_t*>(fields + 192) = 0;
    *reinterpret_cast<uint64_t*>(fields + 200) = 0;
    *reinterpret_cast<uint64_t*>(fields + 208) = 0;
    *reinterpret_cast<uint64_t*>(fields + 216) = 0;
    *reinterpret_cast<uint64_t*>(fields + 224) = 0;
    *reinterpret_cast<uint64_t*>(fields + 232) = 0;
    *reinterpret_cast<uint64_t*>(fields + 240) = 0;
    *reinterpret_cast<uint64_t*>(fields + 248) = 0;
    *reinterpret_cast<uint64_t*>(fields + 256) = 0;
}
}   // namespace f4m_141b32910

// @f4 0x141b32960
namespace f4m_141b32960 {
uint64_t FUN_141b2f5da(uint32_t, uint64_t);

uint64_t FUN_141b32960(uint64_t arg1, float arg2, float arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint16_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value1 = static_cast<uint16_t>(static_cast<int64_t>(arg2));
    localState1.value2 = static_cast<uint16_t>(static_cast<int64_t>(arg3));
    const uint64_t callResult1 = FUN_141b2f5da(0, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_141b32960

// @f4 0x141b32990
namespace f4m_141b32990 {
extern "C" __declspec(dllimport) unsigned int __stdcall timeGetDevCaps(void* caps, unsigned int size);

struct TimeCaps_141b32990 {
    unsigned int periodMin;
    unsigned int periodMax;
};

// src: Windows import (timeGetDevCaps); the smallest timer period, at least 1 ms. Name unknown.
unsigned int FUN_141b32990()
{
    unsigned int period = 1;
    TimeCaps_141b32990 caps;
    if (timeGetDevCaps(&caps, 8) == 0) {
        period = caps.periodMin > period ? caps.periodMin : period;
    }
    return period;
}
}   // namespace f4m_141b32990

// @f4 0x141b329e0
namespace f4m_141b329e0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" void FUN_141b35a20(void* self);
extern "C" void FUN_141b35a00(void* self);
extern "C" void FUN_141b35a10(void* self);

struct Cls_141b329e0 {
    uint8_t unk00[4];
    uint32_t field04;
    uint8_t unk08[4];
    uint8_t field0c[0x10];
    uint8_t field1c[0xc];
    uint8_t field28[0x24];
    uint8_t field4c;
};

extern "C" void FUN_141b329e0(Cls_141b329e0* self)
{
    FUN_142936d38(self, 0, 0x78);
    self->field04 = 0x80808080U;
    self->field4c = 0;
    FUN_141b35a20(&self->field0c);
    FUN_141b35a00(&self->field1c);
    FUN_141b35a10(&self->field28);
}
}   // namespace f4m_141b329e0

// @f4 0x141b32a20
namespace f4m_141b32a20 {
extern uint8_t DAT_145b5cdf0;

bool FUN_141b32a20()
{
    return DAT_145b5cdf0 != 0;
}
}   // namespace f4m_141b32a20

// @f4 0x141b32a30
namespace f4m_141b32a30 {
extern "C" uint8_t DAT_145b5cdf0;
extern "C" int FUN_141b357e0();
extern "C" int FUN_141b34a90(int id);
extern "C" void FUN_141b35810();
extern "C" int FUN_141b34e10(int id);

extern "C" int FUN_141b32a30(int id)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (FUN_141b357e0() != 0) {
        return 0x809200ff;
    }
    if (FUN_141b34a90(id) < 0) {
        FUN_141b35810();
        return 0x80920003;
    }
    int result = FUN_141b34e10(id);
    if (result < 0) {
        result = 0x809200ff;
    }
    FUN_141b35810();
    return result;
}
}   // namespace f4m_141b32a30

// @f4 0x141b32aa0
namespace f4m_141b32aa0 {
// scePadGetControllerInformation // src: PDB 1.10.155
// DualShock4 support: fills a controller-information record for a pad handle.

extern const float DAT_142c4b7a8;   // 100.0f touch-pad pixel-density divisor
extern unsigned char DAT_145b5cdf0; // libpad initialized flag

// src: reasoned (fields from the PDB pseudocode, layout from the disassembly)
struct PadReport_141b32aa0 {
    unsigned char connected;      // +0x000
    unsigned char connectionType; // +0x001
    unsigned char pad02[0x12A];
    unsigned int touchResolutionScale; // +0x12c
    unsigned short touchResolutionX;   // +0x130
    unsigned short touchResolutionY;   // +0x132
    unsigned char touchPadInfo;        // +0x134
    unsigned char touchPadMode;        // +0x135
    unsigned char pad136[0x12];
    unsigned __int64 reportData; // +0x148
};

// ScePadControllerInformation // src: reasoned (PS4 libpad layout)
struct PadInfo_141b32aa0 {
    float touchPadPixelDensity;   // +0x00
    unsigned short touchResolutionX; // +0x04
    unsigned short touchResolutionY; // +0x06
    unsigned char touchPadInfo;      // +0x08
    unsigned char connectionType;    // +0x09
    unsigned char connectedCount;    // +0x0a
    unsigned char deviceClass;       // +0x0b
    unsigned char deviceClassData;   // +0x0c
    unsigned char pad0d[15];         // record is 28 bytes
};

extern "C" {
int FUN_141b357e0();                                        // _libpadGiantLock
int FUN_141b34a90(unsigned int handle);                     // _libpadCheckValidHandle
int FUN_141b34ff0(unsigned int handle, PadReport_141b32aa0** report, int block); // _libpadGetReport
void FUN_141b35810();                                       // _libpadGiantUnlock
}

// releases the libpad giant lock on scope exit // src: reasoned
struct GiantLock_141b32aa0 {
    ~GiantLock_141b32aa0() { FUN_141b35810(); }
};

// SCE_PAD_ERROR_* // src: reasoned
int FUN_141b32aa0(unsigned int handle, PadInfo_141b32aa0* info)
{
    if (DAT_145b5cdf0 == 0)
        return (int)0x80920005; // not initialized
    if (info == 0)
        return (int)0x80920001; // invalid argument
    if (FUN_141b357e0() != 0)
        return (int)0x809200ff; // already locked

    PadReport_141b32aa0* report;
    int ret;
    if (FUN_141b34a90(handle) < 0) {
        FUN_141b35810();
        return (int)0x80920003; // invalid handle
    }

    GiantLock_141b32aa0 lock;
    if (FUN_141b34ff0(handle, &report, 0) == 0) {
        memset(info, 0, sizeof(PadInfo_141b32aa0));
        if (report->connected != 0 && report->reportData != 0) {
            info->touchPadPixelDensity = (float)report->touchResolutionScale / DAT_142c4b7a8;
            info->touchResolutionX = report->touchResolutionX;
            info->touchResolutionY = report->touchResolutionY;
            info->touchPadInfo = report->touchPadInfo;
            info->connectionType = report->touchPadMode;
            info->connectedCount = 0;
            info->deviceClass = report->connectionType;
            info->deviceClassData = 1;
            ret = 0;
            return ret;
        }
        info->deviceClassData = 0;
        info->deviceClass = report->connectionType;
        ret = 0;
        return ret;
    }
    ret = (int)0x80920003;
    return ret;
}
}   // namespace f4m_141b32aa0

// @f4 0x141b32bf0
namespace f4m_141b32bf0 {
extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void __cdecl free(void* block);
extern "C" __declspec(dllimport) uint32_t __stdcall timeGetDevCaps(void* caps, uint32_t size);

extern uint8_t DAT_145b5cdf0;
void FUN_141b3c5b0(void* allocFunc);
void FUN_141b3c590(void* freeFunc);
void FUN_141b3c850(uint32_t period);
bool FUN_141b37a10();

struct TimeCaps {
    uint32_t periodMin;
    uint32_t periodMax;
};

uint32_t FUN_141b32bf0()
{
    if (!DAT_145b5cdf0) {
        if (&free == 0 || &malloc == 0)
            return 0x80920001;
        FUN_141b3c5b0((void*)malloc);
        FUN_141b3c590((void*)free);
        uint32_t period = 1;
        TimeCaps caps;
        if (timeGetDevCaps(&caps, period + 7) == 0 && caps.periodMin > period)
            period = caps.periodMin;
        FUN_141b3c850(period);
        if (!FUN_141b37a10())
            return 0x809200ff;
        DAT_145b5cdf0 = 1;
    }
    return 0;
}
}   // namespace f4m_141b32bf0

// @f4 0x141b32c90
namespace f4m_141b32c90 {
extern "C" __declspec(dllimport) unsigned int __stdcall timeGetDevCaps(void* ptc, unsigned int cbtc);

struct TimeCaps { unsigned int wPeriodMin; unsigned int wPeriodMax; };

struct TimerObj { void* handle; void* data; };

extern bool DAT_145b5cdf0;
void FUN_141b3c5b0(void*);
void FUN_141b3c590(void*);
void FUN_141b3c850(unsigned int);
bool FUN_141b37a10();

int FUN_141b32c90(TimerObj* obj)
{
    if (DAT_145b5cdf0)
        return 0;
    if (!obj || !obj->data || !obj->handle)
        return 0x80920001;
    FUN_141b3c5b0(obj->handle);
    FUN_141b3c590(obj->data);
    unsigned int period = 1;
    TimeCaps caps;
    if (timeGetDevCaps(&caps, 8) == 0 && caps.wPeriodMin > period)
        period = caps.wPeriodMin;
    FUN_141b3c850(period);
    if (!FUN_141b37a10())
        return 0x809200ff;
    DAT_145b5cdf0 = true;
    return 0;
}
}   // namespace f4m_141b32c90

// @f4 0x141b32d20
namespace f4m_141b32d20 {
extern "C" {

// Set once the record store this entry point reads from exists; calls that arrive before it
// are refused outright.
extern unsigned char DAT_145b5cdf0;

// Takes and hands back the lock that guards those records. Taking it only fails when the lock
// was never created.
long FUN_141b357e0();
void FUN_141b35810();

// Reserves a record for one of the known ids and writes the handle it is given.
long FUN_141b34fa0(unsigned long record, long* handle);

// Locked request for one of the four known records. Both of the middle arguments have to be
// unused, and the fourth one is not looked at here.
long FUN_141b32d20(unsigned long record, unsigned long a2, unsigned long a3, unsigned long a4)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005L;
    }
    if (a2 != 0) {
        return 0x80920001L;
    }
    if (a3 != 0) {
        return 0x80920001L;
    }
    if (record - 1 > 3) {
        return 0x80920001L;
    }
    if (FUN_141b357e0() != 0) {
        return 0x809200ffL;
    }

    long handle;
    long code = FUN_141b34fa0(record, &handle);
    if (code < 0) {
        code = code == 0x80010001L ? 0x80920004L : 0x809200ffL;
    }
    else {
        code = handle;
    }
    FUN_141b35810();
    return code;
}

}
}   // namespace f4m_141b32d20

// @f4 0x141b32db0
namespace f4m_141b32db0 {
class MotionDevice;
extern unsigned char DAT_145b5cdf0;
extern int FUN_141b357e0();
extern void FUN_141b35810();
extern int FUN_141b34a90(int);
extern int FUN_141b34ff0(int, MotionDevice **, unsigned char);
extern void FUN_141b359d0(int, unsigned *);
extern bool FUN_141b37c90();
extern void FUN_141b329e0(void *);
extern void FUN_141b35a00(unsigned char *);
extern void InitializeFieldsCAnd0And8(unsigned char *);
extern void InitializeFields0And8(unsigned char *);

struct MotionTouch {
    unsigned char id;
    unsigned char pad;
    unsigned short x, y;
};
struct MotionRecord {
    unsigned long long timestamp;
    unsigned char reserved8[4];
    unsigned buttons;
    unsigned char analog[6];
    unsigned char reserved16[3];
    unsigned char touchCount;
    MotionTouch touches[9];
    unsigned char reserved50[4];
    float angularVelocity[3];
    float acceleration[3];
    unsigned char reserved6c[4];
    float orientation[4];
    unsigned char reserved80[8];
};
class MotionDevice {
public:
    unsigned char active, slot;
    unsigned char reserved2[0x4a];
    unsigned char fullPrecision;
    unsigned char reserved4d[0x138 - 0x4d];
    struct Cursor {
        volatile int pending;
        int committed;
        int head;
        unsigned char reserved144[4];
        void *samples;
    } cursor;
    MotionRecord ring[64];
};
struct MotionSampleTouch {
    unsigned short x, y;
    unsigned char id;
    unsigned char pad[3];
};
struct MotionSample {
    unsigned buttons;
    unsigned char analog[6];
    unsigned char reserved0a[2];
    float orientation[4];
    float acceleration[3];
    float angularVelocity[3];
    unsigned char touchCount;
    unsigned char reserved35[7];
    MotionSampleTouch touches[2];
    unsigned char connected;
    unsigned char reserved4d[3];
    unsigned long long timestamp;
    unsigned char reserved58[0x10];
    unsigned char slot;
    unsigned char reserved69[0x78 - 0x69];
};

// Read the newest available samples in chronological order.
int FUN_141b32db0(int handle, MotionSample *out, int count) {
    int result = 0;
    int start = 0;
    if (!DAT_145b5cdf0)
        return 0x80920005;
    if (!out || count < 1 || count > 64)
        return 0x80920001;
    if (FUN_141b357e0())
        return 0x809200ff;
    if (FUN_141b34a90(handle) < 0) {
        FUN_141b35810();
        return 0x80920003;
    }
    MotionDevice *device;
    if (FUN_141b34ff0(handle, &device, 1) == 0) {
        unsigned flags;
        FUN_141b359d0(handle, &flags);
        MotionDevice::Cursor *state = &device->cursor;
        int pending = state->pending;
        if (pending < count)
            count = pending;
        if (state->samples != 0) {
            if (count > 0)
                start = (state->head - count + 64) % 64;
            for (int i = 0; i < count; ++i) {
                int index = (i + start) % 64;
                out[i].buttons = FUN_141b37c90() ? device->ring[index].buttons
                                                 : (device->ring[index].buttons & 0xfffefffe);
                out[i].analog[0] = device->ring[index].analog[0];
                out[i].analog[1] = device->ring[index].analog[1];
                out[i].analog[2] = device->ring[index].analog[2];
                out[i].analog[3] = device->ring[index].analog[3];
                out[i].analog[5] = device->ring[index].analog[5];
                out[i].analog[4] = device->ring[index].analog[4];
                if (device->fullPrecision == 1 && (flags & 8)) {
                    out[i].orientation[0] = device->ring[index].orientation[0];
                    out[i].orientation[1] = device->ring[index].orientation[1];
                    out[i].orientation[2] = device->ring[index].orientation[2];
                    out[i].orientation[3] = device->ring[index].orientation[3];
                    out[i].acceleration[0] = device->ring[index].acceleration[0];
                    out[i].acceleration[1] = device->ring[index].acceleration[1];
                    out[i].acceleration[2] = device->ring[index].acceleration[2];
                    out[i].angularVelocity[0] = device->ring[index].angularVelocity[0];
                    out[i].angularVelocity[1] = device->ring[index].angularVelocity[1];
                    out[i].angularVelocity[2] = device->ring[index].angularVelocity[2];
                } else {
                    InitializeFieldsCAnd0And8(reinterpret_cast<unsigned char *>(out[i].orientation));
                    FUN_141b35a00(reinterpret_cast<unsigned char *>(out[i].acceleration));
                    InitializeFields0And8(reinterpret_cast<unsigned char *>(out[i].angularVelocity));
                }
                out[i].connected = 1;
                out[i].slot = device->slot;
                out[i].timestamp = device->ring[index].timestamp;
                out[i].touchCount = device->ring[index].touchCount > 2 ? 2 : device->ring[index].touchCount;
                const MotionTouch *touches = device->ring[index].touches;
                for (int k = 0; k < device->ring[index].touchCount; ++k) {
                    out[i].touches[k].x = touches[k].x;
                    out[i].touches[k].y = touches[k].y;
                    out[i].touches[k].id = touches[k].id;
                }
                ++result;
            }
            if (count > 0) {
                state->committed = state->head;
                state->pending = 0;
            } else {
                result = 0;
            }
            // Successful reads skip the fallback sample and share the final unlock.
            goto unlock;
        }
    }
    FUN_141b329e0(out);
    result = 1;
unlock:
    FUN_141b35810();
    return result;
}
}   // namespace f4m_141b32db0
