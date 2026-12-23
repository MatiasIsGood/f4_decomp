// src/f4staging/f4blk_1423e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1423e0000
namespace f4m_1423e0000 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t componentX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void componentXGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "componentX" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::componentXGet(UInt32& result)
{
    result = pFilter->componentX;
}

}
}
}
}
}
}   // namespace f4m_1423e0000

// @f4 0x1423e0010
namespace f4m_1423e0010 {
struct Data_1423e0010 { unsigned char unknown[0x28]; unsigned value; };
struct Owner_1423e0010 { unsigned char unknown[0x40]; Data_1423e0010* data; };

void FUN_1423e0010(Owner_1423e0010* self, void*, unsigned value)
{
    self->data->value = value;
}
}   // namespace f4m_1423e0010

// @f4 0x1423e0020
namespace f4m_1423e0020 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t unk28;
    uint32_t componentY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void componentYGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "componentY" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::componentYGet(UInt32& result)
{
    result = pFilter->componentY;
}

}
}
}
}
}
}   // namespace f4m_1423e0020

// @f4 0x1423e0030
namespace f4m_1423e0030 {
struct Data_1423e0030 { unsigned char unknown[0x2c]; unsigned value; };
struct Owner_1423e0030 { unsigned char unknown[0x40]; Data_1423e0030* data; };

void FUN_1423e0030(Owner_1423e0030* self, void*, unsigned value)
{
    self->data->value = value;
}
}   // namespace f4m_1423e0030

// @f4 0x1423e0040
namespace f4m_1423e0040 {
// The scale applied to the object's value.  src: reasoned name
extern "C" float DAT_142c54428;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0xa0];
    void* (*m_pfnA0)(void* aSelf);  // 0xa0
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
};

// The returned object.  src: reasoned name
struct Object
{
    char pad000[0x3c];
    float m_f3c;  // 0x3c
};

// Stores the scaled value as a double.
// src: reasoned name
void FUN_1423e0040(Self* self, double* a2)
{
    Object* obj = (Object*)self->m_pVtbl->m_pfnA0(self);
    *a2 = (double)(obj->m_f3c * 0.05f);
}
}   // namespace f4m_1423e0040

// @f4 0x1423e0070
namespace f4m_1423e0070 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    float distance;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void distanceGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "distance" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::distanceGet(double& result)
{
    result = pFilter->distance * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423e0070

// @f4 0x1423e0090
namespace f4m_1423e0090 {
extern float DAT_142c5b754;

extern "C" float FUN_142936c7a(float);
extern "C" float FUN_142936c80(float);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;
    uint8_t pad08[8 - sizeof(unsigned long)];
    uint64_t Bonus;
    uint64_t value;
};

namespace Instances
{
namespace fl_filters
{
class BevelFilterData
{
public:
    uint8_t pad00[0x28];
    float x;
    float y;
    uint8_t pad30[0xC];
    float magnitude;
    float angle;
};

class BevelFilter
{
public:
    void** vtable;

    BevelFilterData* getData()
    {
        return ((BevelFilterData* (__fastcall*)(BevelFilter*))vtable[0xa0 / 8])(this);
    }

    void distanceSet(const Value& result, double value);
};

// src: PC_PDB_2019 0x1423e0090
void BevelFilter::distanceSet(const Value& result, double value)
{
    BevelFilterData* data = getData();
    float angle = data->angle;
    float magnitude = (float)value * DAT_142c5b754;
    data = getData();
    data->angle = angle;
    data->magnitude = magnitude;
    float x = FUN_142936c7a(angle) * magnitude;
    float y = FUN_142936c80(angle) * magnitude;
    data->x = x;
    data->y = y;
}
}
}
}
}
}
}   // namespace f4m_1423e0090

// @f4 0x1423e0130
namespace f4m_1423e0130 {
extern "C" float FUN_142936c7a(float x);
extern "C" float FUN_142936c80(float x);
extern "C" float DAT_142c5b754;

struct Cls_1423e0130 {
    uint8_t unk00[0x40];
    void* unk40;
};

struct Cls_1423e0130_inner {
    uint8_t unk00[0x28];
    float volatile unk28;
    float volatile unk2c;
    uint8_t unk30[0xc];
    float volatile unk3c;
    float volatile unk40;
};

extern "C" void FUN_1423e0130(Cls_1423e0130* self, double a2, double a3)
{
    Cls_1423e0130_inner* rbx = static_cast<Cls_1423e0130_inner*>(self->unk40);
    float xmm7 = rbx->unk40;
    rbx->unk40 = xmm7;
    float xmm8 = static_cast<float>(a3) * DAT_142c5b754;
    rbx->unk3c = xmm8;
    float xmm6 = FUN_142936c7a(xmm7) * xmm8;
    float s = FUN_142936c80(xmm7) * xmm8;
    rbx->unk28 = xmm6;
    rbx->unk2c = s;
}
}   // namespace f4m_1423e0130

// @f4 0x1423e01b0
namespace f4m_1423e01b0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_HideObject = 0x40 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void hideObjectGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "hideObject" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::hideObjectGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_HideObject) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e01b0

// @f4 0x1423e01c0
namespace f4m_1423e01c0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_HideObject = 0x40 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void hideObjectSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "hideObject" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::hideObjectSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_HideObject : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e01c0

// @f4 0x1423e01d0
namespace f4m_1423e01d0 {
// A colour of four bytes: red, green, blue, alpha.
struct Color32_1423e01d0
{
	unsigned char r;  // 00
	unsigned char g;  // 01
	unsigned char b;  // 02
	unsigned char a;  // 03
};

// The record the owner hands out from its twenty-first virtual function: two colours at +0x34 and +0x38.
struct ColorRecord_1423e01d0
{
	void* m_00;                     // 00
	void* m_08;                     // 08
	void* m_10;                     // 10
	void* m_18;                     // 18
	void* m_20;                     // 20
	void* m_28;                     // 28
	unsigned int m_30;              // 30
	Color32_1423e01d0 m_color34;    // 34
	Color32_1423e01d0 m_color38;    // 38
};

// An object whose record comes from virtual slot 20.
struct ColorOwner_1423e01d0
{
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
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual ColorRecord_1423e01d0* GetRecord();
};

// Hands back the alpha of the owner's second colour as a fraction of 255.
void FUN_1423e01d0(ColorOwner_1423e01d0* a_owner, double* a_result)
{
	*a_result = a_owner->GetRecord()->m_color38.a / 255.0;
}
}   // namespace f4m_1423e01d0

// @f4 0x1423e0200
namespace f4m_1423e0200 {
extern double DAT_142d264f8;

struct Result
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
};

struct Object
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual Result* unknown0a0(uint32_t index, double scale);
};

void FUN_1423e0200(Object* object, uint32_t index, double scale)
{
    scale *= DAT_142d264f8;
    int64_t value = (int64_t)scale;
    Result* result = object->unknown0a0(index, scale);
    result->unknown03b = (uint8_t)value;
}
}   // namespace f4m_1423e0200

// @f4 0x1423e0230
namespace f4m_1423e0230 {
class DispatchInterface1423e0230_c {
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
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1423e0230(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e0230_c*>(arg1)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x38);
    *reinterpret_cast<uint32_t*>(arg2) = (value3 & 0xffffff);
    return callResult1;
}
}   // namespace f4m_1423e0230

// @f4 0x1423e0260
namespace f4m_1423e0260 {
struct BSRecord {
    uint8_t pad[0x38];
    union {
        uint32_t value;
        struct {
            uint8_t valueBytes[3];
            uint8_t flags;
        };
    };
};

class BSRecordOwner {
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual BSRecord* GetRecord();
};

BSRecord* FUN_1423e0260(BSRecordOwner* self, int unused, uint32_t value)
{
    BSRecord* record = self->GetRecord();
    uint8_t savedFlags = record->flags;
    record->value = value;
    record->flags = savedFlags;
    return record;
}
}   // namespace f4m_1423e0260

// @f4 0x1423e0290
namespace f4m_1423e0290 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void innerGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::innerGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Inner) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0290

// @f4 0x1423e02a0
namespace f4m_1423e02a0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void innerGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::innerGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Inner) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e02a0

// @f4 0x1423e02b0
namespace f4m_1423e02b0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void innerSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::innerSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Inner : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e02b0

// @f4 0x1423e02c0
namespace f4m_1423e02c0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void innerSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::innerSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Inner : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e02c0

// @f4 0x1423e02d0
namespace f4m_1423e02d0 {
class DispatchInterface1423e02d0_c {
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
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1423e02d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e02d0_c*>(arg1)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    *reinterpret_cast<uint8_t*>(arg2) = (static_cast<uint8_t>((value3 >> 4)) & 1);
    return callResult1;
}
}   // namespace f4m_1423e02d0

// @f4 0x1423e0300
namespace f4m_1423e0300 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void knockoutGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::knockoutGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Knockout) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0300

// @f4 0x1423e0310
namespace f4m_1423e0310 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void knockoutGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::knockoutGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Knockout) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0310

// @f4 0x1423e0320
namespace f4m_1423e0320 {
struct FUN_1423e0320_Entry
{
    uint8_t  unk00[0x18];
    uint32_t flags; // 0x18
};

// Reasoned: adds flag 0x10 to the looked-up entry when asked.
class FUN_1423e0320_Table
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();    virtual FUN_1423e0320_Entry* Get(void* key); // 0xa0

    void FUN_1423e0320(void* key, bool set);
};

void FUN_1423e0320_Table::FUN_1423e0320(void* key, bool set)
{
    Get(key)->flags |= set ? 0x10 : 0;
}
}   // namespace f4m_1423e0320

// @f4 0x1423e0350
namespace f4m_1423e0350 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void knockoutSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::knockoutSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Knockout : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0350

// @f4 0x1423e0360
namespace f4m_1423e0360 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void knockoutSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::knockoutSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Knockout : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0360

// @f4 0x1423e0370
namespace f4m_1423e0370 {
struct Self;
struct Result;
void FUN_1423e0390(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423e0370(Self* self, Result** out)
{
    *out = 0;
    FUN_1423e0390(self, out);
    return out;
}
}   // namespace f4m_1423e0370

// @f4 0x1423e0390
namespace f4m_1423e0390 {
extern "C" void FUN_1420c6790(void*);

class RefPointed_1423e0390 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

class Holder_1423e0390 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    RefPointed_1423e0390* m_48;

    void FUN_1423e0390(RefPointed_1423e0390** dst);
};

void Holder_1423e0390::FUN_1423e0390(RefPointed_1423e0390** dst)
{
    if (&m_48 == dst)
        return;
    RefPointed_1423e0390* src = m_48;
    if (src)
        src->unk20 = (src->unk20 + 1) & 0x8FBFFFFF;
    RefPointed_1423e0390* old = *dst;
    if (old) {
        if ((uintptr_t)old & 1) {
            *dst = (RefPointed_1423e0390*)((uintptr_t)old - 1);
            goto assign;
        }
        if (old->unk20 & 0x3FFFFF) {
            old->unk20 = old->unk20 - 1;
            FUN_1420c6790(old);
        }
    }
assign:
    *dst = m_48;
}
}   // namespace f4m_1423e0390

// @f4 0x1423e0410
namespace f4m_1423e0410 {
struct DisplayObject;

struct RenderNode {
    virtual void Destroy();
    virtual void AddRef();
    virtual void Release();
};

struct DisplayPointer {
    DisplayObject* object;
    DisplayPointer& FUN_1420d1750(DisplayObject* source);
};

RenderNode* FUN_14225c840(DisplayObject* owner, DisplayObject* source);

struct RenderBinding {
    uint64_t bindingState[3];
    RenderNode* node;

    void SetNode(RenderNode* replacement)
    {
        if (replacement)
            replacement->AddRef();
        if (node)
            node->Release();
        node = replacement;
    }
};

struct DisplayBinding {
    uint64_t displayState[8];
    RenderBinding* renderBinding;
    DisplayPointer source;

    void FUN_1423e0410(void*, DisplayObject* display);
};

void DisplayBinding::FUN_1423e0410(void*, DisplayObject* display)
{
    RenderBinding* binding;
    source.FUN_1420d1750(display);
    RenderNode* replacement = 0;
    if (source.object)
        replacement = FUN_14225c840(display, display);
    binding = renderBinding;
    binding->SetNode(replacement);
}
}   // namespace f4m_1423e0410

// @f4 0x1423e04d0
namespace f4m_1423e04d0 {
namespace Scaleform {
namespace GFx {

struct FilterOffset
{
    float x, y;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FilterOffset offset;
};

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances { namespace fl_geom {
class Point
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
};
} }

namespace Instances {
namespace fl_geom { class Point; }
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void mapPointGet(SPtr<fl_geom::Point>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mapPoint" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::mapPointGet(SPtr<fl_geom::Point>& result)
{
    const FilterParameters* const filter = pFilter;
    fl_geom::Point* const point = result.pObject;
    point->x = filter->offset.x;
    point->y = filter->offset.y;
}

}
}
}
}
}
}   // namespace f4m_1423e04d0

// @f4 0x1423e0500
namespace f4m_1423e0500 {
namespace Scaleform {
namespace GFx {

struct FilterOffset
{
    FilterOffset(float newX, float newY) : x(newX), y(newY) {}
    FilterOffset& operator=(const FilterOffset& other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }

    float x, y;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FilterOffset offset;
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_geom {
class Point
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
};
} }

namespace Instances {
namespace fl_geom { class Point; }
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void mapPointSet(const Value& result, fl_geom::Point* value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mapPoint" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::mapPointSet(const Value&, fl_geom::Point* value)
{
    FilterParameters* const filter = pFilter;
    if (value)
        filter->offset = FilterOffset(static_cast<float>(value->x), static_cast<float>(value->y));
    else
        memset(&filter->offset, 0, sizeof(filter->offset));
}

}
}
}
}
}
}   // namespace f4m_1423e0500

// @f4 0x1423e0530
namespace f4m_1423e0530 {
struct Self;
struct Result;
void FUN_1423e0550(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423e0530(Self* self, Result** out)
{
    *out = 0;
    FUN_1423e0550(self, out);
    return out;
}
}   // namespace f4m_1423e0530

// @f4 0x1423e0700
namespace f4m_1423e0700 {
namespace Scaleform {
namespace Render {

class ColorMatrixFilter {
public:
    unsigned char pad00[0x18];
    float Matrix[20];
};

}  // namespace Render

namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Value {
public:
    unsigned char pad00[0x20];
    CheckResult Convert2Number(double& result) const;
};

namespace Impl {

class SparseArray {
public:
    size_t Length;
    const Value& At(size_t index) const;
};

}  // namespace Impl

namespace Instances {
namespace fl {

class Object {
public:
    unsigned char pad00[0x40];
};

class Array : public Object {
public:
    Impl::SparseArray SA;
};

}  // namespace fl

namespace fl_filters {

class BitmapFilter {
public:
    unsigned char pad00[0x40];
    Render::ColorMatrixFilter* FilterData;
};

class ColorMatrixFilter : public BitmapFilter {
public:
    void matrixSet(const Value& result, fl::Array* value);
};

// src: PC_PDB_2019 0x1423e0700
void ColorMatrixFilter::matrixSet(const Value& result, fl::Array* value) {
    (void)result;
    if (value) {
        Render::ColorMatrixFilter* filter = FilterData;
        for (unsigned int i = 0; i < value->SA.Length; ++i) {
            double n;
            if (!value->SA.At(i).Convert2Number(n)) {
                break;
            }
            if (i < 20) {
                float f = static_cast<float>(n);
                unsigned int row = i / 5;
                unsigned int col = i % 5;
                unsigned int idx;
                if (col == 4) {
                    f /= 255.0f;
                    idx = row + 16;
                } else {
                    idx = i - row;
                }
                filter->Matrix[idx] = f;
            }
        }
    }
}

}  // namespace fl_filters
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423e0700

// @f4 0x1423e07c0
namespace f4m_1423e07c0 {
namespace Scaleform {
namespace GFx {

class ASString
{
public:
    void operator=(const char* text);

    void* pNode;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Mode_Wrap, Mode_Clamp, Mode_Ignore, Mode_Color };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t mode;
};

// The ActionScript name of a displacement mode.
inline const char* GetModeName(uint32_t mode)
{
    switch (mode)
    {
    case FilterParameters::Mode_Wrap:
        return "wrap";
    case FilterParameters::Mode_Clamp:
        return "clamp";
    case FilterParameters::Mode_Ignore:
        return "ignore";
    case FilterParameters::Mode_Color:
        return "color";
    }
    return "wrap";
}

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void modeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mode" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::modeGet(ASString& result)
{
    result = GetModeName(pFilter->mode);
}

}
}
}
}
}
}   // namespace f4m_1423e07c0

// @f4 0x1423e0820
namespace f4m_1423e0820 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    const char* pData;
};

class ASString
{
public:
    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const char* text) const { return strcmp(ToCStr(), text) == 0; }

    ASStringNode* pNode;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t mode;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void modeSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mode" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::modeSet(const Value&, const ASString& value)
{
    // Every name stores the first mode.
    if (value == "wrap")
        pFilter->mode = 0;
    else if (value == "clamp")
        pFilter->mode = 0;
    else if (value == "ignore")
        pFilter->mode = 0;
    else if (value == "color")
        pFilter->mode = 0;
    else
        pFilter->mode = 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0820

// @f4 0x1423e08f0
namespace f4m_1423e08f0 {
class DispatchInterface1423e08f0_c {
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
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1423e08f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e08f0_c*>(arg1)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg2) = value3;
    return callResult1;
}
}   // namespace f4m_1423e08f0

// @f4 0x1423e0910
namespace f4m_1423e0910 {
struct Data_1423e0910 { unsigned char unknown[0x1c]; unsigned value; };
struct Owner_1423e0910 { unsigned char unknown[0x40]; Data_1423e0910* data; };

void FUN_1423e0910(const Owner_1423e0910* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_1423e0910

// @f4 0x1423e0920
namespace f4m_1423e0920 {
struct Data_1423e0920 { unsigned char unknown[0x1c]; unsigned value; };
struct Owner_1423e0920 { unsigned char unknown[0x40]; Data_1423e0920* data; };

void FUN_1423e0920(const Owner_1423e0920* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_1423e0920

// @f4 0x1423e0930
namespace f4m_1423e0930 {
struct Data_1423e0930 { unsigned char unknown[0x1c]; unsigned value; };
struct Owner_1423e0930 { unsigned char unknown[0x40]; Data_1423e0930* data; };

void FUN_1423e0930(const Owner_1423e0930* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_1423e0930

// @f4 0x1423e0940
namespace f4m_1423e0940 {
class DispatchInterface1423e0940_15 {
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
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_1423e0940(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e0940_15*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(callResult1 + 0x1c) = (static_cast<uint32_t>(arg3) < 15) ? static_cast<uint32_t>(arg3) : 15;
    return;
}
}   // namespace f4m_1423e0940

// @f4 0x1423e0970
namespace f4m_1423e0970 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10;
    uint32_t unk18;
    unsigned int passes;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void qualitySet(Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "quality" (property setter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::qualitySet(Value&, SInt32 value)
{
    const unsigned int maxPasses = 15;
    const unsigned int passes = value;
    pFilter->passes = passes < maxPasses ? passes : maxPasses;
}

}
}
}
}
}
}   // namespace f4m_1423e0970

// @f4 0x1423e0990
namespace f4m_1423e0990 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10;
    uint32_t unk18;
    unsigned int passes;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void qualitySet(Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "quality" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::qualitySet(Value&, SInt32 value)
{
    const unsigned int maxPasses = 15;
    const unsigned int passes = value;
    pFilter->passes = passes < maxPasses ? passes : maxPasses;
}

}
}
}
}
}
}   // namespace f4m_1423e0990

// @f4 0x1423e09b0
namespace f4m_1423e09b0 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10;
    uint32_t unk18;
    unsigned int passes;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void qualitySet(Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "quality" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::qualitySet(Value&, SInt32 value)
{
    const unsigned int maxPasses = 15;
    const unsigned int passes = value;
    pFilter->passes = passes < maxPasses ? passes : maxPasses;
}

}
}
}
}
}
}   // namespace f4m_1423e09b0

// @f4 0x1423e09d0
namespace f4m_1423e09d0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    float scaleX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleX" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleXGet(double& result)
{
    result = pFilter->scaleX;
}

}
}
}
}
}
}   // namespace f4m_1423e09d0

// @f4 0x1423e09f0
namespace f4m_1423e09f0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    float scaleX;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleX" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleXSet(const Value&, double value)
{
    pFilter->scaleX = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace f4m_1423e09f0

// @f4 0x1423e0a10
namespace f4m_1423e0a10 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    float scaleY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleY" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleYGet(double& result)
{
    result = pFilter->scaleY;
}

}
}
}
}
}
}   // namespace f4m_1423e0a10

// @f4 0x1423e0a30
namespace f4m_1423e0a30 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    float scaleY;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleY" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleYSet(const Value&, double value)
{
    pFilter->scaleY = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace f4m_1423e0a30

// @f4 0x1423e0a50
namespace f4m_1423e0a50 {
// A colour of four bytes: red, green, blue, alpha.
struct Color32_1423e01d0
{
	unsigned char r;  // 00
	unsigned char g;  // 01
	unsigned char b;  // 02
	unsigned char a;  // 03
};

// The record the owner hands out from its twenty-first virtual function: two colours at +0x34 and +0x38.
struct ColorRecord_1423e01d0
{
	void* m_00;                     // 00
	void* m_08;                     // 08
	void* m_10;                     // 10
	void* m_18;                     // 18
	void* m_20;                     // 20
	void* m_28;                     // 28
	unsigned int m_30;              // 30
	Color32_1423e01d0 m_color34;    // 34
	Color32_1423e01d0 m_color38;    // 38
};

// An object whose record comes from virtual slot 20.
struct ColorOwner_1423e01d0
{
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
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual ColorRecord_1423e01d0* GetRecord();
};

// Hands back the alpha of the owner's first colour as a fraction of 255.
void FUN_1423e0a50(ColorOwner_1423e01d0* a_owner, double* a_result)
{
	*a_result = a_owner->GetRecord()->m_color34.a / 255.0;
}
}   // namespace f4m_1423e0a50

// @f4 0x1423e0a80
namespace f4m_1423e0a80 {
class Scalable {
public:
    virtual void* Slot00() = 0;
    virtual void* Slot01() = 0;
    virtual void* Slot02() = 0;
    virtual void* Slot03() = 0;
    virtual void* Slot04() = 0;
    virtual void* Slot05() = 0;
    virtual void* Slot06() = 0;
    virtual void* Slot07() = 0;
    virtual void* Slot08() = 0;
    virtual void* Slot09() = 0;
    virtual void* Slot10() = 0;
    virtual void* Slot11() = 0;
    virtual void* Slot12() = 0;
    virtual void* Slot13() = 0;
    virtual void* Slot14() = 0;
    virtual void* Slot15() = 0;
    virtual void* Slot16() = 0;
    virtual void* Slot17() = 0;
    virtual void* Slot18() = 0;
    virtual void* Slot19() = 0;
    virtual void* Slot20() = 0;
};

void FUN_1423e0a80(Scalable* apSelf, int32_t, double aValue)
{
    int64_t scaled = static_cast<int64_t>(aValue * 255.0);
    uint8_t* target = reinterpret_cast<uint8_t*>(apSelf->Slot20());
    target[0x37] = static_cast<uint8_t>(scaled);
}
}   // namespace f4m_1423e0a80

// @f4 0x1423e0ab0
namespace f4m_1423e0ab0 {
class DispatchInterface1423e0ab0_c {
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
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1423e0ab0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e0ab0_c*>(arg1)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x34);
    *reinterpret_cast<uint32_t*>(arg2) = (value3 & 0xffffff);
    return callResult1;
}
}   // namespace f4m_1423e0ab0

// @f4 0x1423e0ae0
namespace f4m_1423e0ae0 {
struct FUN_1423e0ae0_Entry
{
    uint8_t  unk00[0x34];
    union
    {
        uint32_t value;    // 0x34 (low 24 bits)
        uint8_t  bytes[4];
    };
};

// Reasoned: sets the 24-bit value of the looked-up entry.
class FUN_1423e0ae0_Table
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();    virtual FUN_1423e0ae0_Entry* Get(void* key); // 0xa0

    void FUN_1423e0ae0(void* key, uint32_t value);
};

void FUN_1423e0ae0_Table::FUN_1423e0ae0(void* key, uint32_t value)
{
    FUN_1423e0ae0_Entry* entry = Get(key);
    uint8_t top = entry->bytes[3];
    entry->value = value;
    entry->bytes[3] = top;
}
}   // namespace f4m_1423e0ae0

// @f4 0x1423e0b10
namespace f4m_1423e0b10 {
struct FUN_1423e0b10_Entry
{
    uint8_t unk00[0x30];
    float   value; // 0x30
};

// Reasoned: writes the entry's value (0x30) as a double.
class FUN_1423e0b10_Table
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();    virtual FUN_1423e0b10_Entry* Get(double* key); // 0xa0

    void FUN_1423e0b10(double* out);
};

void FUN_1423e0b10_Table::FUN_1423e0b10(double* out)
{
    *out = Get(out)->value;
}
}   // namespace f4m_1423e0b10

// @f4 0x1423e0b40
namespace f4m_1423e0b40 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void strengthGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::strengthGet(double& result)
{
    result = pFilter->strength;
}

}
}
}
}
}
}   // namespace f4m_1423e0b40

// @f4 0x1423e0b60
namespace f4m_1423e0b60 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void strengthGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::strengthGet(double& result)
{
    result = pFilter->strength;
}

}
}
}
}
}
}   // namespace f4m_1423e0b60

// @f4 0x1423e0b80
namespace f4m_1423e0b80 {
struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual void U18();
  virtual void U20();
  virtual void U28();
  virtual void U30();
  virtual void U38();
  virtual void U40();
  virtual void U48();
  virtual void U50();
  virtual void U58();
  virtual void U60();
  virtual void U68();
  virtual void U70();
  virtual void U78();
  virtual void U80();
  virtual void U88();
  virtual void U90();
  virtual void U98();
  virtual void *SlotA0();
};

void FUN_1423e0b80(VirtualObject *object, void *, double value) {
  void *result = object->SlotA0();
  float converted = static_cast<float>(value);
  *reinterpret_cast<float *>(static_cast<char *>(result) + 0x30) = converted;
}
}   // namespace f4m_1423e0b80

// @f4 0x1423e0bb0
namespace f4m_1423e0bb0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void strengthSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::strengthSet(const Value&, double value)
{
    pFilter->strength = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace f4m_1423e0bb0

// @f4 0x1423e0bd0
namespace f4m_1423e0bd0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void strengthSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::strengthSet(const Value&, double value)
{
    pFilter->strength = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace f4m_1423e0bd0

// @f4 0x1423e0bf0
namespace f4m_1423e0bf0 {
class DispatchInterface1423e0bf0_c {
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
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1421ab6f0(uint64_t, uint64_t);

extern unsigned char DAT_142f0e2a0[];
extern unsigned char DAT_142f0e620[];

uint64_t FUN_1423e0bf0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e0bf0_c*>(arg1)->Invoke();
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x18);
    if ((value3 & 0x20) != 0) {
        return FUN_1421ab6f0(arg2, reinterpret_cast<uintptr_t>(DAT_142f0e2a0));
    }
    return FUN_1421ab6f0(arg2, reinterpret_cast<uintptr_t>(DAT_142f0e620));
}
}   // namespace f4m_1423e0bf0

// @f4 0x1423e0c30
namespace f4m_1423e0c30 {
extern const char DAT_142f0e630[];

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3
{
class Value;

class FlashUI
{
public:
    virtual void Unknown0();
    virtual void Output(unsigned level, const char* pMessage);
};

struct AS3VM
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    FlashUI* pUI;
};

struct ClassTraits
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    AS3VM* pVM;
};

namespace Instances
{
namespace fl_filters
{
struct BevelFilterData
{
    unsigned long unk00;
    unsigned long unk04;
    unsigned long unk08;
    unsigned long unk0C;
    unsigned long unk10;
    unsigned long unk14;
    unsigned long Mode;
};

class BitmapFilter
{
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual BevelFilterData* GetBevelFilterData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    ClassTraits* pTraits;
};

class BevelFilter : public BitmapFilter
{
public:
    void typeSet(const AS3::Value& result, const ASString& value);
};
} // namespace fl_filters
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1423e0c30
void Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::typeSet(const Scaleform::GFx::AS3::Value& result,
                                                                     const Scaleform::GFx::ASString& value)
{
    const char* pType = value.pNode->pData;

    if (strcmp(pType, "inner") == 0)
        GetBevelFilterData()->Mode |= 0x20;
    else if (strcmp(pType, "outer") == 0)
        GetBevelFilterData()->Mode &= ~0x20;
    else if (strcmp(pType, "full") == 0)
        pTraits->pVM->pUI->Output(2, DAT_142f0e630);
}
}   // namespace f4m_1423e0c30

// @f4 0x1423e0d00
namespace f4m_1423e0d00 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_1423e0d00(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1423e0d00

// @f4 0x1423e0d40
namespace f4m_1423e0d40 {
struct SortedEntry_1423e0d40 {
    void* key;
    void* value;
};

int FUN_1423e5860(void* context, void* entryKey, void* key);

SortedEntry_1423e0d40* FUN_1423e0d40(void* context, void* key, SortedEntry_1423e0d40* entries, int64_t count)
{
    int64_t low = 0;
    int64_t remaining = count;
    while (remaining > 0) {
        int64_t half = remaining >> 1;
        int64_t mid = low + half;
        if (-FUN_1423e5860(context, entries[mid].key, key) < 0) {
            low = mid + 1;
            remaining -= half + 1;
        } else {
            remaining = half;
        }
    }
    if ((uint64_t)low < (uint64_t)count) {
        if (-FUN_1423e5860(context, entries[low].key, key) == 0)
            return &entries[low];
    }
    return 0;
}
}   // namespace f4m_1423e0d40

// @f4 0x1423e0e10
namespace f4m_1423e0e10 {
struct Cls_1423e0e10 {
    void* data;
};

extern "C" void* FUN_1423e0e10(Cls_1423e0e10* self, void* first, void* last, void* value, void* cmp)
{
    typedef int (*CmpFn)(void*, void*);
    CmpFn compare = reinterpret_cast<CmpFn>(cmp);
    intptr_t count = reinterpret_cast<intptr_t>(last) - reinterpret_cast<intptr_t>(first);
    void* result = first;
    if (count > 0) {
        do {
            intptr_t half = count >> 1;
            void* mid = reinterpret_cast<void*>(reinterpret_cast<intptr_t>(first) + half);
            void* elem = reinterpret_cast<void*>(reinterpret_cast<intptr_t>(self->data) + (reinterpret_cast<intptr_t>(mid) << 4));
            if (compare(elem, value) != 0) {
                first = reinterpret_cast<void*>(reinterpret_cast<intptr_t>(mid) + 1);
                count = count + (-1 - half);
            } else {
                count = half;
            }
        } while (count > 0);
        result = first;
    }
    return result;
}
}   // namespace f4m_1423e0e10
