// src/f4staging/f4blk_142460000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142466360
namespace f4m_142466360 {
extern double DAT_142c89528;

uint64_t FUN_142466360(int64_t argument1,int64_t argument2,double *argument3)
{
  if (((argument1 == 0) || (argument2 == 0)) || ((*(uint8_t *)(argument2 + 8) & 1) == 0)) {
    return 0;
  }
  *argument3 = (double)*(int *)(argument2 + 0x34) * DAT_142c89528;
  return 1;
}
}   // namespace f4m_142466360

// @f4 0x142466390
namespace f4m_142466390 {
// Second param: flag dword at +0x08, byte field at +0x38.
struct P2_152 {
    char pad1[8];           // Q4 debt (0x00-0x07)
    uint32_t f08;           // +0x08 flags
    char pad2[0x2C];        // Q4 debt (0x0c-0x37)
    uint8_t f38;            // +0x38 byte field
};

int FUN_142466390(void* p1, P2_152* p2, uint32_t* p3)
{
    if (p1 && p2 && (p2->f08 & 0x800) && p3) {
        *p3 = p2->f38;
        return 0x800;
    }
    return 0;
}
}   // namespace f4m_142466390

// @f4 0x1424663c0
namespace f4m_1424663c0 {
struct ObservedLayout2 {
    uint8_t unknown0[8];
    uint32_t field8;
    uint8_t unknownc[236];
    uint64_t fieldf8;
    uint64_t field100;
    uint32_t field108;
    uint8_t field10c;
};

uint32_t FUN_1424663c0(uint64_t arg1, const ObservedLayout2* typed2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    if (!(arg1 == 0)) {
        if (!(reinterpret_cast<uintptr_t>(typed2) == 0)) {
            const uint32_t value161 = typed2->field8;
            if (!((value161 & 0x1000) == 0)) {
                if (!(arg3 == 0)) {
                    if (!(arg4 == 0)) {
                        if (!(arg5 == 0)) {
                            if (!(arg6 == 0)) {
                                const uint64_t value551 = typed2->fieldf8;
                                *reinterpret_cast<uint64_t*>(arg3) = value551;
                                const uint64_t value701 = typed2->field100;
                                *reinterpret_cast<uint64_t*>(arg5) = value701;
                                const uint32_t value801 = typed2->field108;
                                *reinterpret_cast<uint32_t*>(arg6) = value801;
                                const uint8_t value891 = typed2->field10c;
                                *reinterpret_cast<uint32_t*>(arg4) = static_cast<uint32_t>(value891);
                                return 0x1000;
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_1424663c0

// @f4 0x142466430
namespace f4m_142466430 {
// Stand-in for the large record read by the accessors in this block; fields sit at the
// offsets the machine code uses. // src: reasoned name
struct UnkRecord {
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
    uint64_t handle;   // 0x110
    uint32_t formId;   // 0x118
};

// FUN_142466430: copies the handle out and returns the record's id, or 0 when any argument is null.
uint32_t FUN_142466430(void* owner, UnkRecord* record, uint64_t* out)
{
    if (!owner || !record || !out)
        return 0;
    *out = record->handle;
    return record->formId;
}
}   // namespace f4m_142466430

// @f4 0x142466460
namespace f4m_142466460 {
uint32_t FUN_142466460(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 0x40) == 0)) {
                if (!(arg3 == 0)) {
                    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x98);
                    *reinterpret_cast<uint64_t*>(arg3) = value2;
                    return 0x40;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_142466460

// @f4 0x142466490
namespace f4m_142466490 {
struct Arg1;
struct Arg2;
struct Arg3;
struct Arg4;
struct Arg5;
struct Arg7;
struct Arg8;
struct Arg6;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	char pad08[0x1c];
	unsigned char u24;
	unsigned char u25;
	unsigned char u26;
	unsigned char u27;
	unsigned char u28;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};

struct Arg5
{
	unsigned int u0;
};

struct Arg7
{
	unsigned int u0;
};

struct Arg8
{
	unsigned int u0;
};

struct Arg6
{
	unsigned int u0;
};

void FUN_142459590(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

unsigned int FUN_142466490(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3, Arg4* apArg4, Arg5* apArg5, Arg6* apArg6, Arg7* apArg7, Arg8* apArg8)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	if (apArg2)
	{
	if (apArg3)
	{
	if (apArg4)
	{
	if (apArg5)
	{
	apArg2->u0 = apArg1->u0;
	apArg3->u0 = apArg1->u4;
	apArg4->u0 = apArg1->u24;
	apArg5->u0 = apArg1->u25;
	if (apArg7)
	{
	apArg7->u0 = apArg1->u26;
	}
	if (apArg8)
	{
	apArg8->u0 = apArg1->u27;
	}
	if (apArg6)
	{
	apArg6->u0 = apArg1->u28;
	}
	FUN_142459590(auiArg0, apArg1->u0, apArg1->u4, apArg1->u24, apArg1->u25, apArg1->u28, apArg1->u26, apArg1->u27);
	return 1;
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_142466490

// @f4 0x142466760
namespace f4m_142466760 {
extern "C" double __cdecl atof(const char* text);

struct NumericRangeInfo {
    char pad0[8];
    uint32_t flags;
    char pad0c[0x110];
    uint8_t rangeType;
    char pad11d[3];
    const char* minText;
    const char* maxText;
};

// Reads the range type and bounds when the info carries a numeric range
// src: reasoned name
uint32_t FUN_142466760(void* context, NumericRangeInfo* info, uint32_t* rangeType, double* minValue, double* maxValue)
{
    if (!context || !info || !(info->flags & 0x4000)) {
        return 0;
    }
    *rangeType = info->rangeType;
    *minValue = atof(info->minText);
    *maxValue = atof(info->maxText);
    return 0x4000;
}
}   // namespace f4m_142466760

// @f4 0x1424668a0
namespace f4m_1424668a0 {
uint32_t FUN_1424668a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 2) == 0)) {
                if (!(arg3 == 0)) {
                    *reinterpret_cast<uint64_t*>(arg3) = arg2 + 0x58;
                    return 2;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1424668a0

// @f4 0x1424668d0
namespace f4m_1424668d0 {
struct Arg1;
struct Arg2;
struct Arg3;

struct Arg1
{
	char pad00[0x3c];
	unsigned int u3c;
	char pad40[0x8];
	unsigned __int64 u48;
};

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned int u0;
};



unsigned int FUN_1424668d0(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	if ((int)apArg1->u3c > 0)
	{
	if (apArg2)
	{
	apArg2->u0 = apArg1->u48;
	}
	if (apArg3)
	{
	apArg3->u0 = apArg1->u3c;
	}
	return apArg1->u3c;
	}
	}
	}
	if (apArg3)
	{
	apArg3->u0 = 0;
	}
	return 0;
}
}   // namespace f4m_1424668d0

// @f4 0x142466910
namespace f4m_142466910 {
uint32_t FUN_142466910(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
            if (!((value1 & 0x200) == 0)) {
                if (!(arg3 == 0)) {
                    *reinterpret_cast<uint64_t*>(arg3) = arg2 + 0x50;
                    return 0x200;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_142466910

// @f4 0x142466940
namespace f4m_142466940 {
struct Obj_142466940 {
    char pad00[8];
    uint32_t flags;         // 0x08
    char pad0c[0x22 - 0xC];
    uint16_t word;          // 0x22
    char pad24;
    uint8_t type;           // 0x25
    char pad26[0x60 - 0x26];
    void* first;            // 0x60
    char second[8];         // 0x68
};

uint32_t FUN_142466940(void* context, Obj_142466940* obj, void** outFirst, uint32_t* outWord, void** outSecond)
{
    uint32_t result = 0;
    if (context && obj && (obj->flags & 0x10)) {
        if (obj->type == 3) {
            if (outFirst) {
                *outFirst = obj->first;
                result = 0x10;
            }
            if (outSecond)
                *outSecond = obj->second;
        } else {
            if (outSecond) {
                *outSecond = obj->second;
                result = 0x10;
            }
            if (outFirst)
                *outFirst = 0;
        }
        if (outWord) {
            *outWord = obj->word;
            result |= 0x10;
        }
    }
    return result;
}
}   // namespace f4m_142466940

// @f4 0x1424669c0
namespace f4m_1424669c0 {
uint32_t FUN_1424669c0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            if (!(arg3 == 0)) {
                const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0xe8);
                *reinterpret_cast<uint64_t*>(arg3) = value1;
                const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xf0);
                return value3;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1424669c0

// @f4 0x1424669f0
namespace f4m_1424669f0 {
struct Object;

struct Object
{
	char pad00[0x421];
	unsigned char u421;
};



unsigned char FUN_1424669f0(Object* apThis)
{
	if (apThis)
	{
	return (unsigned char)apThis->u421;
	}
	return 0;
}
}   // namespace f4m_1424669f0

// @f4 0x142466a00
namespace f4m_142466a00 {
uint64_t FUN_142466a00(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x400);
        return value1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_142466a00

// @f4 0x142466a10
namespace f4m_142466a10 {
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt1C0OrZero(const uint32_t* fields) {
    if (fields) {
        return fields[112];
    }
    return 0;
}
}   // namespace f4m_142466a10

// @f4 0x142466a20
namespace f4m_142466a20 {
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt46COrZero(const uint32_t* fields) {
    if (fields) {
        return fields[283];
    }
    return 0;
}
}   // namespace f4m_142466a20

// @f4 0x142466a30
namespace f4m_142466a30 {
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt470OrZero(const uint32_t* fields) {
    if (fields) {
        return fields[284];
    }
    return 0;
}
}   // namespace f4m_142466a30

// @f4 0x142466a40
namespace f4m_142466a40 {
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt474OrZero(const uint32_t* fields) {
    if (fields) {
        return fields[285];
    }
    return 0;
}
}   // namespace f4m_142466a40

// @f4 0x142466a50
namespace f4m_142466a50 {
// FUN_142466a50: returns a stored pointer from the object, or null when the
// object pointer itself is null. The field lives at byte offset 0x478.
struct UnknownObject {
    char pad[0x478];
    void* storedPointer;
};

void* FUN_142466a50(UnknownObject* object) {
    return object ? object->storedPointer : nullptr;
}
}   // namespace f4m_142466a50

// @f4 0x142466a60
namespace f4m_142466a60 {
struct Obj {
    char m_pad_0x0[0x4b0];
    int m_value;
};

int FUN_142466a60(Obj* self) { return self->m_value; }
}   // namespace f4m_142466a60

// @f4 0x142466a70
namespace f4m_142466a70 {
struct Obj {
    char m_pad_0x0[0x210];
    int m_value;
};

int FUN_142466a70(Obj* self) { return self->m_value; }
}   // namespace f4m_142466a70

// @f4 0x142466a80
namespace f4m_142466a80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x210];
    int m210; // +0x210
    uint8_t pad214[0x64];
    unsigned char m278; // +0x278
    unsigned char m279; // +0x279
    unsigned char m27a; // +0x27a
    uint8_t m27b; // +0x27b
    unsigned char m27c; // +0x27c
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_142466a80(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m278;
    int32_t value = apArg1->m210;
    apArg1->m27c = 0;
    sub->m0 = (unsigned int)value >> 0x18;
    apArg1->m279 = (unsigned int)value >> 0x10;
    apArg1->m27b = (*(unsigned char*)&apArg1->m210);
    apArg1->m27a = (unsigned int)value >> 8;
    return sub;
}
}   // namespace f4m_142466a80

// @f4 0x142466ad0
namespace f4m_142466ad0 {
struct PngReadState;
struct PngPaletteEntry;
struct PngTextEntry;

// src: reasoned names from the PNG background color record.
struct PngColor {
    uint8_t index;
    uint16_t red;
    uint16_t green;
    uint16_t blue;
    uint16_t gray;
};

struct PngTime {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
};

struct PngSignificantBits {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t gray;
    uint8_t alpha;
};

// src: reasoned layout from the PNG metadata fields.
struct PngInfo {
    uint32_t width;
    uint32_t height;
    uint32_t valid;
    size_t rowBytes;
    PngPaletteEntry* palette;
    uint16_t paletteSize;
    uint16_t transparencyCount;
    uint8_t bitDepth;
    uint8_t colorType;
    uint8_t compressionType;
    uint8_t filterType;
    uint8_t interlaceType;
    uint8_t channels;
    uint8_t pixelDepth;
    uint8_t spareByte;
    uint32_t signatureFirstHalf;
    uint32_t signatureSecondHalf;
    float gamma;
    uint8_t srgbIntent;
    int textCount;
    int textCapacity;
    PngTextEntry* text;
    PngTime modificationTime;
    PngSignificantBits significantBits;
    uint8_t* transparencyAlpha;
    PngColor transparencyColor;
    PngColor background;
};

static_assert(offsetof(PngInfo, background) == 0x72, "PNG background field offset");

enum { kBackgroundValid = 0x20 };

// src: reasoned identification from the PNG background record and validity bit.
extern "C" void png_set_bKGD(PngReadState* png, PngInfo* info, PngColor* background)
{
    if (!png || !info) {
        return;
    }

    info->background = *background;
    info->valid |= kBackgroundValid;
}
}   // namespace f4m_142466ad0

// @f4 0x142466fc0
namespace f4m_142466fc0 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x28];
    int m34; // +0x34
};

void FUN_14245f8e0(void*, const char*, int);

void FUN_142466fc0(void* apArg1, Object* apArg2, int apArg3, Tag)
{
    if (apArg1 != 0 && apArg2 != 0)
    {
        if (((unsigned int)(apArg3 - 0x10)) <= 0x2540be30)
        {
            apArg2->m34 = apArg3;
            apArg2->m8 |= 1;
            return;
        }
        FUN_14245f8e0(apArg1, "Out of range gamma value ignored", apArg3);
    }
}
}   // namespace f4m_142466fc0
