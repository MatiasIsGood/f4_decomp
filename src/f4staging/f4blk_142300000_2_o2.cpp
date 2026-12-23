// src/f4staging/f4blk_142300000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1423020a0
namespace f4m_1423020a0 {
class DispatchInterface1423020a0_32 {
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
uint64_t FUN_142137e00(uint64_t);
class DispatchInterface1423020a0_21 {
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

uint64_t FUN_1423020a0(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint32_t atomicValue171 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value61 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue171 != 0)) {
        const uint64_t value231 = DAT_146577eb0;
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value231);
        reinterpret_cast<DispatchInterface1423020a0_21*>(value231)->Invoke((value61 & 0xfffffffffffffffcULL));
    }
    const uint64_t value361 = DAT_146577eb0;
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    reinterpret_cast<DispatchInterface1423020a0_32*>(value361)->Invoke(value431);
    return FUN_142137e00(arg1);
}
}   // namespace f4m_1423020a0

// @f4 0x1423020f0
namespace f4m_1423020f0 {
class DispatchInterface1423020f0_40 {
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
uint64_t FUN_142137e00(uint64_t);
class DispatchInterface1423020f0_2f {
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
uint64_t FUN_14210ec90(uint64_t);

extern uint64_t DAT_146577eb0;

uint64_t FUN_1423020f0(uint64_t arg1)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (!(value91 == 0)) {
        FUN_14210ec90(value91);
    }
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint32_t atomicValue311 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value231 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue311 != 0)) {
        const uint64_t value371 = DAT_146577eb0;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value371);
        reinterpret_cast<DispatchInterface1423020f0_2f*>(value371)->Invoke((value231 & 0xfffffffffffffffcULL));
    }
    const uint64_t value501 = DAT_146577eb0;
    const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    reinterpret_cast<DispatchInterface1423020f0_40*>(value501)->Invoke(value571);
    return FUN_142137e00(arg1);
}
}   // namespace f4m_1423020f0

// @f4 0x142302140
namespace f4m_142302140 {
uint64_t FUN_142423430(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

uint64_t FUN_142302140(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3598);
    if (value1 == 0) {
        const uint64_t callResult1 = FUN_142423430(arg1 + 0x2558);
        const uint64_t callResult2 = FUN_142423430(arg1 + 0x1d00);
        const uint64_t callResult3 = FUN_142423430(arg1 + 0x14c0);
        const uint64_t callResult4 = FUN_142423430(arg1 + 0xc80);
        const uint64_t callResult5 = FUN_142423430(arg1 + 0x840);
        return FUN_142423430(arg1);
    }
    const uint64_t callResult1 = FUN_14210ec90(value1);
    const uint64_t callResult2 = FUN_142423430(arg1 + 0x2558);
    const uint64_t callResult3 = FUN_142423430(arg1 + 0x1d00);
    const uint64_t callResult4 = FUN_142423430(arg1 + 0x14c0);
    const uint64_t callResult5 = FUN_142423430(arg1 + 0xc80);
    FUN_142423430(arg1 + 0x840);
    return FUN_142423430(arg1);
}
}   // namespace f4m_142302140

// @f4 0x1423021c0
namespace f4m_1423021c0 {
extern const void* const DAT_142ee9800[];  // this class's vtable (no RTTI name in the executable)

struct ReleasedObject;
void FUN_14210ec90(ReleasedObject* a_object);  // release

// src: reasoned - destructor of a class without an RTTI name: reset the vtable, release the object at +0x38,
// then run the base destructor.
struct UnnamedHolder
{
	void FUN_142423400();  // base destructor
	void FUN_1423021c0();

	const void* const* vtable;  // 00
	uint64_t           unk08;   // 08
	uint64_t           unk10;   // 10
	uint64_t           unk18;   // 18
	uint64_t           unk20;   // 20
	uint64_t           unk28;   // 28
	uint64_t           unk30;   // 30
	ReleasedObject*    held;    // 38
};

void UnnamedHolder::FUN_1423021c0()
{
	vtable = DAT_142ee9800;
	if (held)
		FUN_14210ec90(held);
	FUN_142423400();
}
}   // namespace f4m_1423021c0

// @f4 0x142302200
namespace f4m_142302200 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface142302200_46 {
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
uint64_t FUN_142137e00(uint64_t);
class DispatchInterface142302200_64 {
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
class DispatchInterface142302200_35 {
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
uint64_t FUN_14210ec90(uint64_t);

extern uint64_t DAT_146577eb0;

uint64_t FUN_142302200(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (!(value131 == 0)) {
        FUN_14210ec90(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>((value291 & 0xfffffffffffffffcULL))->value));
    if (!(atomicValue371 != 0)) {
        const uint64_t value431 = DAT_146577eb0;
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value431);
        reinterpret_cast<DispatchInterface142302200_35*>(value431)->Invoke((value291 & 0xfffffffffffffffcULL));
    }
    const uint64_t value561 = DAT_146577eb0;
    const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    reinterpret_cast<DispatchInterface142302200_46*>(value561)->Invoke(value631);
    FUN_142137e00(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value871 = DAT_146577eb0;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
        reinterpret_cast<DispatchInterface142302200_64*>(value871)->Invoke(arg1);
    }
    return arg1;
}
}   // namespace f4m_142302200

// @f4 0x142302280
namespace f4m_142302280 {
struct Object;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x30];
	unsigned __int64 u38;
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

extern char DAT_142ee9800[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14210ec90(unsigned __int64);
void FUN_142423400(Object*);

Object* FUN_142302280(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142ee9800;
	unsigned __int64 v0 = apThis->u38;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	FUN_142423400(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142302280

// @f4 0x1423025a0
namespace f4m_1423025a0 {
namespace Scaleform {
typedef struct {
    void Release();
} RefCountVImpl;

namespace Render {
class Palette;
class ImageData {};
}

namespace GFx {
typedef struct {
    unsigned int first;
    unsigned int format;
    unsigned int height;
    unsigned int pitch;
    RefCountVImpl* decoded;
    unsigned int colorTableSize;
} ZlibDecodeParams;

typedef void (*CopyScanline)(unsigned char*, unsigned char const*, unsigned __int64,
                             Render::Palette*, void*);

typedef struct {
    virtual void UnusedVirtual();
    virtual RefCountVImpl* GetImageData(void* data);
} ZlibSupportBase;

class FileImageSource {
public:
    virtual void UnusedVirtual();
    unsigned __int64 baseField08;
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
    unsigned int baseField1c;
    void* sourceData;
    unsigned __int64 baseField28;
    unsigned __int64 baseField30;
};

extern "C" bool FUN_142302b10(ZlibDecodeParams const*, Render::ImageData*,
                                CopyScanline, void*);
extern "C" bool FUN_142302d30(ZlibDecodeParams const*, Render::ImageData*,
                                CopyScanline, void*);
extern "C" bool FUN_142303090(ZlibDecodeParams const*, Render::ImageData*,
                               CopyScanline, void*);
extern "C" bool FUN_1423033b0(ZlibDecodeParams const*, Render::ImageData*,
                               CopyScanline, void*);

extern "C" bool FUN_142303260(ZlibDecodeParams const*, Render::ImageData*,
                               CopyScanline, void*);

class ZlibImageSource : public FileImageSource {
public:
    ZlibSupportBase* Zlib;
    unsigned short ColorTableSize;
    unsigned short formatPadding;
    unsigned int BitmapFormatId;

    // src: PC_PDB_2019 0x1423025a0
    virtual bool Decode(Render::ImageData* pdest, CopyScanline copyScanline,
                        void* arg) const;
};

bool ZlibImageSource::Decode(Render::ImageData* pdest, CopyScanline copyScanline,
                             void* arg) const {
    ZlibDecodeParams params;
    params.first = width;
    unsigned int format = BitmapFormatId;
    params.height = height;
    params.pitch = pitch;
    void** vt = *(void***)Zlib;
    params.format = format;
    params.decoded = ((RefCountVImpl* (*)(ZlibSupportBase*, void*))vt[1])(Zlib, sourceData);
    params.colorTableSize = ColorTableSize;

    bool result = false;
    switch (format) {
    case 0:
        result = FUN_142302b10(&params, pdest, copyScanline, arg);
        break;
    case 1:
        result = FUN_142303090(&params, pdest, copyScanline, arg);
        break;
    case 2:
        result = FUN_142303260(&params, pdest, copyScanline, arg);
        break;
    case 3:
        result = FUN_142302d30(&params, pdest, copyScanline, arg);
        break;
    case 4:
        result = FUN_1423033b0(&params, pdest, copyScanline, arg);
        break;
    default:
        result = false;
        break;
    }

    if (params.decoded)
        params.decoded->Release();
    return result;
}
}
}
}   // namespace f4m_1423025a0

// @f4 0x1423026b0
namespace f4m_1423026b0 {
// Returns zero.
int FUN_1423026b0() { return 0; }
}   // namespace f4m_1423026b0

// @f4 0x1423026c0
namespace f4m_1423026c0 {
// Returns its argument unchanged.
void* FUN_1423026c0(void* object)
{
    return object;
}
}   // namespace f4m_1423026c0

// @f4 0x1423026d0
namespace f4m_1423026d0 {
// Returns its argument unchanged.
void* FUN_1423026d0(void* object)
{
    return object;
}
}   // namespace f4m_1423026d0

// @f4 0x1423026e0
namespace f4m_1423026e0 {
struct Object_1423026e0
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t FUN_1423026e0(const Object_1423026e0* object)
{
    return object->value;
}
}   // namespace f4m_1423026e0

// @f4 0x1423026f0
namespace f4m_1423026f0 {
struct Object_1423026f0
{
    uint8_t unk00[0x28];
    uint32_t value; // 0x28
};

// Returns the 32-bit field at offset 0x28.
uint32_t FUN_1423026f0(const Object_1423026f0* object)
{
    return object->value;
}
}   // namespace f4m_1423026f0

// @f4 0x142302700
namespace f4m_142302700 {
struct Object
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern void* DAT_146577eb0;

void* FUN_142302700(Object* object)
{
    void* result = DAT_146577eb0;
    if (object->unknown008 != nullptr)
        result = object->unknown008;
    return result;
}
}   // namespace f4m_142302700

// @f4 0x142302720
namespace f4m_142302720 {
int FUN_142302720(void* self) { return 1; }
}   // namespace f4m_142302720

// @f4 0x142302730
namespace f4m_142302730 {
int FUN_142302730(void* self) { return 1; }
}   // namespace f4m_142302730

// @f4 0x142302740
namespace f4m_142302740 {
// FUN_142302740: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk142302740 {
    void* f00;
    void* f08;
    void* value10;
};

void* FUN_142302740(Unk142302740* self) {
    return self->value10;
}
}   // namespace f4m_142302740

// @f4 0x142302750
namespace f4m_142302750 {
// FUN_142302750: returns the pointer field at offset 0x20.
// src: reasoned name from the field access shape.
struct Unk142302750 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* value20;
};

void* FUN_142302750(Unk142302750* self) {
    return self->value20;
}
}   // namespace f4m_142302750

// @f4 0x142302760
namespace f4m_142302760 {
// FUN_142302760: returns the pointer field at offset 0x8.
// src: reasoned name from the field access shape.
struct Unk142302760 {
    void* f00;
    void* value08;
};

void* FUN_142302760(Unk142302760* self) {
    return self->value08;
}
}   // namespace f4m_142302760

// @f4 0x142302770
namespace f4m_142302770 {
struct Value
{
    float element1;
    float element2;
};

struct Source
{
    char prefix[20];
    Value value;
};

Value* FUN_142302770(const Source* source, Value* destination)
{
    destination->element1 = source->value.element1;
    destination->element2 = source->value.element2;
    return destination;
}
}   // namespace f4m_142302770

// @f4 0x142302780
namespace f4m_142302780 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x2c];
	unsigned int u2c;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};



Arg1* FUN_142302780(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u2c;
	apArg1->u4 = apThis->u30;
	return apArg1;
}
}   // namespace f4m_142302780

// @f4 0x142302790
namespace f4m_142302790 {
struct Object_142302790
{
    uint8_t unk00[0x1C];
    uint32_t value; // 0x1C
};

// Returns the 32-bit field at offset 0x1C.
uint32_t FUN_142302790(const Object_142302790* object)
{
    return object->value;
}
}   // namespace f4m_142302790

// @f4 0x1423027a0
namespace f4m_1423027a0 {
struct Object_1423027a0
{
    uint8_t unk00[0x34];
    uint32_t value; // 0x34
};

// Returns the 32-bit field at offset 0x34.
uint32_t FUN_1423027a0(const Object_1423027a0* object)
{
    return object->value;
}
}   // namespace f4m_1423027a0

// @f4 0x1423027b0
namespace f4m_1423027b0 {
extern const uint16_t DAT_142ee9600[256];



void FUN_1423027b0(uint8_t* rgb, uint8_t alpha)
{
    uint32_t scale = DAT_142ee9600[alpha];
    rgb[0] = static_cast<uint8_t>(((rgb[0] <= alpha ? rgb[0] : alpha) * scale) >> 8);
    rgb[1] = static_cast<uint8_t>(((rgb[1] <= alpha ? rgb[1] : alpha) * scale) >> 8);
    rgb[2] = static_cast<uint8_t>(((rgb[2] <= alpha ? rgb[2] : alpha) * scale) >> 8);
}
}   // namespace f4m_1423027b0

// @f4 0x142302820
namespace f4m_142302820 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp (reduced to what this function needs)
const unsigned short DAT_142ee9600[256] =
{
    65280,65280,32640,21760,16320,13056,10880, 9325, 8160, 7253, 6528, 5934, 5440, 5021, 4662, 4352,
     4080, 3840, 3626, 3435, 3264, 3108, 2967, 2838, 2720, 2611, 2510, 2417, 2331, 2251, 2176, 2105,
     2040, 1978, 1920, 1865, 1813, 1764, 1717, 1673, 1632, 1592, 1554, 1518, 1483, 1450, 1419, 1388,
     1360, 1332, 1305, 1280, 1255, 1231, 1208, 1186, 1165, 1145, 1125, 1106, 1088, 1070, 1052, 1036,
     1020, 1004,  989,  974,  960,  946,  932,  919,  906,  894,  882,  870,  858,  847,  836,  826,
      816,  805,  796,  786,  777,  768,  759,  750,  741,  733,  725,  717,  709,  701,  694,  687,
      680,  672,  666,  659,  652,  646,  640,  633,  627,  621,  615,  610,  604,  598,  593,  588,
      582,  577,  572,  567,  562,  557,  553,  548,  544,  539,  535,  530,  526,  522,  518,  514,
      510,  506,  502,  498,  494,  490,  487,  483,  480,  476,  473,  469,  466,  462,  459,  456,
      453,  450,  447,  444,  441,  438,  435,  432,  429,  426,  423,  421,  418,  415,  413,  410,
      408,  405,  402,  400,  398,  395,  393,  390,  388,  386,  384,  381,  379,  377,  375,  373,
      370,  368,  366,  364,  362,  360,  358,  356,  354,  352,  350,  349,  347,  345,  343,  341,
      340,  338,  336,  334,  333,  331,  329,  328,  326,  324,  323,  321,  320,  318,  316,  315,
      313,  312,  310,  309,  307,  306,  305,  303,  302,  300,  299,  298,  296,  295,  294,  292,
      291,  290,  288,  287,  286,  285,  283,  282,  281,  280,  278,  277,  276,  275,  274,  273,
      272,  270,  269,  268,  267,  266,  265,  264,  263,  262,  261,  260,  259,  258,  257,  256
};

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef size_t UPInt;

template <class T> class Ptr {
public:
	T* pPtr;
};

namespace Render {

class Palette;

enum ImageFormat {
	Image_None = 0
};

namespace JPEG {
	class Input;
}

class ImageScanlineBufferImpl {
	typedef void (__stdcall* CopyFunc)(UByte* pd, const UByte* ps, UPInt size, Palette* psrcColorMap, void* arg);

	ImageFormat ReadFormat, ConvertSourceFormat;
	unsigned Width;
	UByte *pReadScanline, *pConvertScanline;
	UPInt ReadScanlineSize, ConvertScanlineSize;
	CopyFunc pConvertFunc;
	bool BuffersAllocated;

public:
	UByte* GetReadBuffer() const { return pReadScanline; }
	UPInt GetReadSize() const { return ReadScanlineSize; }
};

template <int SZ>
class ImageScanlineBuffer : public ImageScanlineBufferImpl {
	UByte TempBuffer[SZ];

public:
	ImageScanlineBuffer() {}
};

} // namespace Render

namespace GFx {

class File;



// Helper routine to undo pre-multiply by alpha, stored in SWF files.
// src: Scaleform GFx 4.3.28 GFx_ImageSupport.cpp:68
inline static void UndoPremultiplyAlpha(UByte* prgb, UByte a)
{
	unsigned undoVal = DAT_142ee9600[a];
	prgb[0] = UByte((undoVal * ((prgb[0] <= a) ? prgb[0] : a)) >> 8);
	prgb[1] = UByte((undoVal * ((prgb[1] <= a) ? prgb[1] : a)) >> 8);
	prgb[2] = UByte((undoVal * ((prgb[2] <= a) ? prgb[2] : a)) >> 8);
}

namespace {
struct Params
{
	Render::ImageScanlineBuffer<1024*2> SourceScanline;
	Render::ImageScanlineBuffer<1024> AlphaScanline;

	Render::ImageScanlineBuffer<1024*2> ScanlineWithAlpha0;
	Render::ImageScanlineBuffer<1024*2> ScanlineWithAlpha1;
	Render::ImageScanlineBuffer<1024*2> ScanlineWithAlpha2;
	Render::ImageScanlineBuffer<1024*2>* ScanlineWithAlphas[3];
	Render::ImageScanlineBuffer<1024*4> FinalScanline;
	Ptr<File> ZlibFile;
	Render::JPEG::Input* Jin;
	unsigned Width;
	bool Success;
};
}

// A special filter to restore lost colors after the alpha-premultiplication operation per scanline.
// src: PC_PDB_2019 0x142302820; Scaleform GFx 4.3.28 GFx_ImageSupport.cpp:116
void UndoPremultiplyAlphaScanline(Params& params)
{
	UByte* imgSl = params.FinalScanline.GetReadBuffer();
	const UByte* line0 = params.ScanlineWithAlphas[0]->GetReadBuffer();
	const UByte* line1 = params.ScanlineWithAlphas[1]->GetReadBuffer();
	const UByte* line2 = params.ScanlineWithAlphas[2]->GetReadBuffer();
	memcpy(imgSl, line1 + 4, params.FinalScanline.GetReadSize());
	for (unsigned x = 0; x < params.Width; ++x)
	{
		const UByte* pl1 = line1 + x * 4 + 4;
		const UByte* p5 = pl1;
		UByte* pi = imgSl + x * 4;

		if (pi[3] < 16)
		{
			const UByte* pl0 = line0 + x * 4 + 4;
			const UByte* pl2 = line2 + x * 4 + 4;
			const UByte* p1 = pl0 - 4;
			const UByte* p2 = pl0;
			const UByte* p3 = pl0 + 4;
			const UByte* p4 = pl1 - 4;
			const UByte* p6 = pl1 + 4;
			const UByte* p7 = pl2 - 4;
			const UByte* p8 = pl2;
			const UByte* p9 = pl2 + 4;

			unsigned den = unsigned(p1[3]) + p2[3] + p3[3] + p4[3] + p5[3] + p6[3] + p7[3] + p8[3] + p9[3];
			if (den)
			{
				unsigned r = ((p1[0] + p2[0] + p3[0] + p4[0] + p5[0] + p6[0] + p7[0] + p8[0] + p9[0]) << 8) / den;
				unsigned g = ((p1[1] + p2[1] + p3[1] + p4[1] + p5[1] + p6[1] + p7[1] + p8[1] + p9[1]) << 8) / den;
				unsigned b = ((p1[2] + p2[2] + p3[2] + p4[2] + p5[2] + p6[2] + p7[2] + p8[2] + p9[2]) << 8) / den;
				pi[0] = UByte((r <= 255) ? r : 255);
				pi[1] = UByte((g <= 255) ? g : 255);
				pi[2] = UByte((b <= 255) ? b : 255);
			}
		}
		else
		{
			UndoPremultiplyAlpha(pi, pi[3]);
		}
	}
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142302820
