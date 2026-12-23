// src/f4staging/f4blk_1427d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1427da0a0
namespace f4m_1427da0a0 {
uint64_t FUN_1427d9e70(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t FUN_1427da0a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_1427d9e70(arg1, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x15), static_cast<uint32_t>(arg2), static_cast<uint32_t>(arg3));
    return callResult1;
}
}   // namespace f4m_1427da0a0

// @f4 0x1427da0d0
namespace f4m_1427da0d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct Object_1427da0d0 {
    char pad00[0x18];
    void** entries;  // 18
};
void FUN_1427da240(Object_1427da0d0* object, void* entry, void* a, void* b, void* c);

// Runs FUN_1427da240 on entry index in allocation context 0x1f.
void FUN_1427da0d0(Object_1427da0d0* object, uint32_t index, void* a, void* b, void* c)
{
    const uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x1F;
    FUN_1427da240(object, object->entries[index], a, b, c);
    DAT_146a8c9c0 = savedContext;
}
}   // namespace f4m_1427da0d0

// @f4 0x1427da130
namespace f4m_1427da130 {
// src: PC_PDB_2019 0x1427da130

struct BSTriShape { void* vtable; };

class ImageSpaceEffectParam { public: void* vtable; };

namespace BSGraphics { enum TextureFilterMode : int { FILTER_POINT = 0 }; }

class ImageSpaceTexture {
public:
    ~ImageSpaceTexture();

    bool bFlag0;        // +0x00
    void* pPtr8;        // +0x08
    int64_t iHandle10;  // +0x10
    int iField18;       // +0x18
    int iField1c;       // +0x1c
    int iField20;       // +0x20
    bool bFlag24;       // +0x24
};

void FUN_1428cd920(ImageSpaceTexture* p, int target);

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* param) = 0;
    void SetTexture(int index, ImageSpaceTexture* texture, BSGraphics::TextureFilterMode filter);
    char pad[0xa0];
    bool bDynamic;              // +0xa8
};

struct EffectArray {
    void* unused;
    ImageSpaceEffect** data;    // +8
    void* pad;
};

extern bool DAT_143850cd7;
struct TlsGuard {
    uint32_t old;
    TlsGuard() { old = DAT_146a8c9c0; DAT_146a8c9c0 = 0x1f; }
    void release() { DAT_146a8c9c0 = old; }
};

class ImageSpaceManager {
public:
    enum ImageSpaceEffectEnum : int { EFFECT_NONE = 0 };
    void RenderEffect(ImageSpaceEffectEnum aiEffect, int aiDestTarget, ImageSpaceEffectParam* apParam);

    int scissor[4];                          // 0x00
    EffectArray pEffectList;                 // 0x10 (data at 0x18)
    BSTriShape* spScreenTriShape;            // 0x28
    BSTriShape* spScreenTriShapeColors;      // 0x30
    BSTriShape* spDynamicScreenTriShape;     // 0x38
    BSTriShape* spPartialScreenTriShape;     // 0x40
    bool bEnablePartialRender;               // 0x48
    int iMainTarget;                         // 0x4c
};

void ImageSpaceManager::RenderEffect(ImageSpaceEffectEnum aiEffect, int aiDestTarget,
                                     ImageSpaceEffectParam* apParam) {
    TlsGuard guard;

    ImageSpaceEffect* pEffect = pEffectList.data[(unsigned int)aiEffect];

    __declspec(align(8)) unsigned char destStorage[0x28];
    ImageSpaceTexture& dest = reinterpret_cast<ImageSpaceTexture&>(destStorage);
    dest.bFlag0 = false;
    dest.pPtr8 = nullptr;
    dest.iHandle10 = -1;
    dest.iField18 = -1;
    dest.iField1c = 0;
    dest.iField20 = 0;
    dest.bFlag24 = false;
    FUN_1428cd920(&dest, aiDestTarget);

    if (pEffect) {
        pEffect->SetTexture(0, &dest, (BSGraphics::TextureFilterMode)0);

        BSTriShape** shape = bEnablePartialRender
            ? &spPartialScreenTriShape
            : ((pEffect->bDynamic && DAT_143850cd7)
                ? &spDynamicScreenTriShape
                : &spScreenTriShape);

        pEffect->Render(*shape, apParam);
        pEffect->SetTexture(0, nullptr, (BSGraphics::TextureFilterMode)0);
    }

    dest.~ImageSpaceTexture();
    guard.release();
}
}   // namespace f4m_1427da130

// @f4 0x1427da560
namespace f4m_1427da560 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct Object_1427da560 {
    char pad00[0x18];
    void** entries;  // 18
};
void FUN_1427da780(Object_1427da560* object, void* entry, void* a, void* b, void* c);

// Runs FUN_1427da780 on entry index in allocation context 0x1f.
void FUN_1427da560(Object_1427da560* object, uint32_t index, void* a, void* b, void* c)
{
    const uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x1F;
    FUN_1427da780(object, object->entries[index], a, b, c);
    DAT_146a8c9c0 = savedContext;
}
}   // namespace f4m_1427da560

// @f4 0x1427da8f0
namespace f4m_1427da8f0 {
struct Holder
{
    uint8_t unknown000[0x240];
    uint64_t unknown240;
};

struct Root
{
    uint8_t unknown000[0x18];
    Holder* unknown018;
};

extern Root* DAT_1467220e8;

void FUN_142801cd0(uint64_t object, void* context, uint32_t value);

void FUN_1427da8f0(uint32_t value, void* context)
{
    Root* root = DAT_1467220e8;
    Holder* holder = root->unknown018;
    uint64_t field = holder->unknown240;
    if (field == 0)
        return;
    uint64_t adjusted = field - 0x118;
    if (adjusted == 0)
        return;
    FUN_142801cd0(adjusted, context, value);
}
}   // namespace f4m_1427da8f0

// @f4 0x1427da930
namespace f4m_1427da930 {
struct Type_1467220e8;
struct Type1_18;

struct Type_1467220e8
{
	char pad00[0x18];
	Type1_18* p18;
};

struct Type1_18
{
	unsigned __int64 a0[1];
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern Type_1467220e8* DAT_1467220e8;
void FUN_1427da240(Type_1467220e8*, unsigned __int64, unsigned int, unsigned int, unsigned __int64);

void FUN_1427da930(unsigned int auiArg0, unsigned int auiArg1, unsigned char auiArg2)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x1f;
	FUN_1427da240(DAT_1467220e8, DAT_1467220e8->p18->a0[(unsigned __int64)((unsigned char)auiArg2 ? 0x10 : 0xe)], (unsigned int)auiArg0, (unsigned int)auiArg1, 0);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_1427da930

// @f4 0x1427daa70
namespace f4m_1427daa70 {
// FUN_1427daa70: 8-byte field setter at offset 0x60.
// src: reasoned â€” plain qword setter shape.
struct Self1427daa70 {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28;
    void* f30; void* f38; void* f40; void* f48; void* f50; void* f58;
    long long value;
};

void FUN_1427daa70(Self1427daa70* self, long long value) {
    self->value = value;
}
}   // namespace f4m_1427daa70

// @f4 0x1427daa80
namespace f4m_1427daa80 {
struct UnkObject {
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
    void* unk68;
};

void FUN_1427daa80(UnkObject* self, void* value) {
    self->unk68 = value;
}
}   // namespace f4m_1427daa80

// @f4 0x1427daa90
namespace f4m_1427daa90 {
struct UnkObject {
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
    void* unk70;
};

void FUN_1427daa90(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_1427daa90

// @f4 0x1427dabe0
namespace f4m_1427dabe0 {
uint64_t FUN_141b10930(uint64_t);
uint64_t FUN_14284cb20(uint64_t);
uint64_t FUN_14284cb60(uint64_t, uint64_t);
uint64_t FUN_141b10bf0(uint64_t);

extern unsigned char DAT_146722148[];

uint64_t FUN_1427dabe0(uint64_t arg1)
{
    FUN_141b10930(reinterpret_cast<uintptr_t>(DAT_146722148));
    FUN_14284cb20(arg1 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (value3 != 0) {
        const uint64_t callResult3 = FUN_14284cb60(arg1 + 0x80, value3);
        const uint64_t callResult4 = FUN_14284cb20(arg1 + 0x80);
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1a8);
        *reinterpret_cast<uint32_t*>(arg1 + 0x124) = value6;
        *reinterpret_cast<uint8_t*>(arg1 + 0x1b6) = 0;
        return FUN_141b10bf0(reinterpret_cast<uintptr_t>(DAT_146722148));
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t callResult3 = FUN_14284cb60(arg1 + 0x80, value4);
    const uint64_t callResult4 = FUN_14284cb20(arg1 + 0x80);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1a8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x124) = value7;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1b6) = 0;
    return FUN_141b10bf0(reinterpret_cast<uintptr_t>(DAT_146722148));
}
}   // namespace f4m_1427dabe0

// @f4 0x1427dac60
namespace f4m_1427dac60 {
extern char DAT_146722150[];
struct Object_1427dac60 {
    char pad00[0x80];
    char block[0xb0];  // 80
};

// Copies the 0xb0-byte block at +0x80 into the global at 0x146722150.
void FUN_1427dac60(Object_1427dac60* object)
{
    memcpy_s(DAT_146722150, 0xB0, object->block, 0xB0);
}
}   // namespace f4m_1427dac60

// @f4 0x1427dad40
namespace f4m_1427dad40 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14284cf90(void*);

void FUN_1427dad40(Object* apArg1)
{
    FUN_14284cf90(&apArg1->m80);
}
}   // namespace f4m_1427dad40

// @f4 0x1427dad50
namespace f4m_1427dad50 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14284d0d0(void*);

void FUN_1427dad50(Object* apArg1)
{
    FUN_14284d0d0(&apArg1->m80);
}
}   // namespace f4m_1427dad50

// @f4 0x1427dad60
namespace f4m_1427dad60 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14284cc30(void*);

void FUN_1427dad60(Object* apArg1)
{
    FUN_14284cc30(&apArg1->m80);
}
}   // namespace f4m_1427dad60

// @f4 0x1427dad70
namespace f4m_1427dad70 {
struct Object_1427dad70 {
    char pad00[0x130];
    char member[1];  // 130
};
void FUN_1427e1510(void* member, void* argument);

// Calls FUN_1427e1510 on the member at +0x130 when an argument is given.
void FUN_1427dad70(Object_1427dad70* object, void* argument)
{
    if (argument) {
        FUN_1427e1510(object->member, argument);
    }
}
}   // namespace f4m_1427dad70

// @f4 0x1427dad90
namespace f4m_1427dad90 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct Handle
{
    void* data;
};

struct Resolved
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* value;
};

extern void* DAT_146542018;

void FUN_141b41ed0(Handle* a_dst, const Handle* a_src);
int FUN_141b42170(const Handle* a_handle);
void FUN_1427db200(Resolved** a_dst, const Handle* a_src);

struct SlotSet
{
    Handle handles[4];
    uint32_t flags[4];
    Resolved* resolved[4];
    void* values[4];
};

SlotSet* FUN_14048e8b0(SlotSet* a_this);
void FUN_14048eb00(SlotSet* a_this);

struct Owner
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    SlotSet* slots;
};

void FUN_1427e1510(SlotSet* a_dst, const SlotSet* a_src);

void FUN_1427dad90(Owner* a_owner, const SlotSet* a_src)
{
    if (a_src) {
        if (!a_owner->slots) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            SlotSet* mem = (SlotSet*)DAT_1438cc980.Allocate(sizeof(SlotSet), 0, false);
            a_owner->slots = mem ? FUN_14048e8b0(mem) : 0;
            for (uint32_t i = 0; i < 4; ++i) {
                a_owner->slots->flags[i] = a_src->flags[i];
                FUN_141b41ed0(&a_owner->slots->handles[i], &a_src->handles[i]);
                if (FUN_141b42170(&a_src->handles[i])) {
                    FUN_1427db200(&a_owner->slots->resolved[i], &a_src->handles[i]);
                    a_owner->slots->values[i] = a_owner->slots->resolved[i]->value;
                } else {
                    a_owner->slots->values[i] = DAT_146542018;
                }
            }
        } else {
            FUN_1427e1510(a_owner->slots, a_src);
        }
    } else {
        SlotSet* old = a_owner->slots;
        if (old) {
            FUN_14048eb00(old);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
        a_owner->slots = 0;
    }
}
}   // namespace f4m_1427dad90

// @f4 0x1427daf50
namespace f4m_1427daf50 {
void* FUN_14289a0b0(void* a, void* b, void* scratch);

// Calls FUN_14289a0b0 with a scratch value in the third argument's slot.
void* FUN_1427daf50(void* a, void* b)
{
    char scratch;
    return FUN_14289a0b0(a, b, &scratch);
}
}   // namespace f4m_1427daf50
