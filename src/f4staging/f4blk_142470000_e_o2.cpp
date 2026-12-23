// src/f4staging/f4blk_142470000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x14247e3f0
namespace f4m_14247e3f0 {
// src: reasoned - null-checked bit setter at +0x15c
void FUN_14247e3f0(void* self)
{
    if (self) {
        *(unsigned int*)((char*)self + 0x15c) |= 1u;
    }
}
}   // namespace f4m_14247e3f0

// @f4 0x14247e400
namespace f4m_14247e400 {
// The object whose flag is raised.  src: reasoned name
struct FlaggedObject {
    char pad00[0x15C];
    uint32_t flags;    // +0x15C
    char pad160[0x110];
    uint8_t kind;      // +0x270
};

// Raises the flag when the object is of the expected kind.  src: reasoned name
void FUN_14247e400(FlaggedObject* self)
{
    if (self != NULL && self->kind == 0x10)
        self->flags |= 0x10;
}
}   // namespace f4m_14247e400

// @f4 0x14247e420
namespace f4m_14247e420 {
// src: reasoned - small state transition helper on a runtime object.

struct AnimState
{
    // ... object data up to the flag word
    char           pad_000[0x15C];
    unsigned int   flags;      // 0x15C
    char           pad_160[0x270 - 0x160];
    unsigned char  stage;      // 0x270  current stage, must stay below 8
    unsigned char  nextStage;  // 0x271
};

void FUN_14247e420(AnimState *self)
{
    if (self == 0)
        return;

    if (self->stage >= 8)
        return;

    self->flags |= 4u;
    self->nextStage = 8;
}
}   // namespace f4m_14247e420

// @f4 0x14247e440
namespace f4m_14247e440 {
void FUN_14247e440(uint64_t arg1)
{
    if (arg1 == 0) {
        return;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x270);
    if (value1 >= 8) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x15c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x15c) | 0x10000);
    return;
}
}   // namespace f4m_14247e440

// @f4 0x14247e460
namespace f4m_14247e460 {
void FUN_14247e460(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x15c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x15c) | 8);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x2f5) = value2;
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
        *reinterpret_cast<uint8_t*>(arg1 + 0x2f9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    }
}
}   // namespace f4m_14247e460

// @f4 0x14247e480
namespace f4m_14247e480 {
uint32_t FUN_14247e480(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x26c);
        if (!(value1 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x15c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x15c) | 2);
            return 7;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_14247e480

// @f4 0x14247e4b0
namespace f4m_14247e4b0 {
struct DisplayState;

struct DisplayFlags
{
    uint32_t rendering;
    uint32_t changes;
};

struct RasterSettings
{
    uint8_t rasterType;
    uint8_t sourceMode;
    uint8_t quality;
    uint8_t rasterStyle;
    uint16_t reservedOptions;
    uint8_t effectiveMode;
    uint8_t reservedMode;
    uint16_t rasterFlags;
    uint16_t rasterOptions;
    uint16_t reservedScale;
    uint16_t rasterLimit;
    uint16_t scale;
};

void FUN_14247e4b0(DisplayState* state, uint16_t scale, uint32_t smoothing)
{
    if (state)
    {
        unsigned char* storage = reinterpret_cast<unsigned char*>(state);
        DisplayFlags& flags = *reinterpret_cast<DisplayFlags*>(storage + 0x158);
        RasterSettings& settings = *reinterpret_cast<RasterSettings*>(storage + 0x26e);
        flags.changes |= 0x8000;
        settings.scale = scale;
        if (smoothing == 1)
            flags.rendering |= 0x80;
        else
            flags.rendering &= ~0x80u;

        const uint8_t mode = settings.sourceMode;
        if (mode == 2)
            settings.effectiveMode = 4;
        if (settings.sourceMode == 0 && settings.quality >= 8)
            settings.effectiveMode = 2;
    }
}
}   // namespace f4m_14247e4b0

// @f4 0x14247e510
namespace f4m_14247e510 {
struct ActorState {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    uint32_t moveFlags;    // 0x158
    volatile uint32_t stateFlags;   // 0x15C, shared state bits (always re-read)
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    uint32_t unk268;
    uint16_t unk26C;
    uint8_t unk26E;
    uint8_t knockState;    // 0x26F
    uint8_t lifeLevel;     // 0x270
    uint8_t unk271;
    uint8_t unk272;
    uint8_t unk273;
    uint8_t reaction;      // 0x274
    uint8_t unk275;
    uint16_t unk276;
    uint32_t unk278;
    uint16_t unk27C;
    uint16_t pose;          // 0x27E
};

// Applies a pose with the given mode and refreshes the reaction state.
void FUN_14247e510(ActorState* state, uint16_t pose, int32_t mode)
{
    if (!state)
        return;
    state->stateFlags |= 0x8000;
    uint32_t flags = state->stateFlags;
    state->pose = pose;
    if (mode == 1)
        state->moveFlags |= 0x80;
    else
        state->moveFlags &= ~0x80u;
    if (state->knockState == 2)
        state->reaction = 4;
    if (state->knockState == 0 && state->lifeLevel >= 8)
        state->reaction = 2;
    state->stateFlags = flags | 0x1000000;
}
}   // namespace f4m_14247e510

// @f4 0x14247e580
namespace f4m_14247e580 {
struct Object
{
    uint8_t unknown000[0x15c];
    uint32_t unknown15c;
};

void FUN_14247e580(Object* object)
{
    if (object != nullptr)
        object->unknown15c |= 0x20000;
}
}   // namespace f4m_14247e580

// @f4 0x14247e5a0
namespace f4m_14247e5a0 {
struct Object
{
    uint8_t unknown000[0x15c];
    uint32_t flags;
};

void FUN_14247e5a0(Object* object)
{
    if (object != nullptr)
        object->flags |= 0x80000;
}
}   // namespace f4m_14247e5a0

// @f4 0x14247e5c0
namespace f4m_14247e5c0 {
// src: reasoned - null-checked bit setter at +0x15c (bit 0x20)
void FUN_14247e5c0(void* self)
{
    if (self) {
        *(unsigned int*)((char*)self + 0x15c) |= 0x20u;
    }
}
}   // namespace f4m_14247e5c0

// @f4 0x14247ebb0
namespace f4m_14247ebb0 {
void FUN_14247ebb0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x148) = arg2;
        *reinterpret_cast<uint8_t*>(arg1 + 0x150) = static_cast<uint8_t>(arg3);
        *reinterpret_cast<uint8_t*>(arg1 + 0x151) = static_cast<uint8_t>(arg4);
    }
}
}   // namespace f4m_14247ebb0

// @f4 0x14247ebd0
namespace f4m_14247ebd0 {
struct DisplayResource;

struct DisplayState
{
    std::aligned_storage<0x148, 8>::type renderingState;
    DisplayResource* resource;
};

DisplayResource* FUN_14247ebd0(const DisplayState* display)
{
    if (!display)
        return nullptr;
    return display->resource;
}
}   // namespace f4m_14247ebd0

// @f4 0x14247ebe0
namespace f4m_14247ebe0 {
struct Header
{
    uint8_t unknown000[0x20c];
    uint32_t unknown20c;
};

uint32_t FUN_14247ebe0(const Header* object)
{
    if (object != nullptr)
        return object->unknown20c;
    return -1;
}
}   // namespace f4m_14247ebe0

// @f4 0x14247ebf0
namespace f4m_14247ebf0 {
struct Object;

struct Object
{
	char pad00[0x26d];
	unsigned char u26d;
};



unsigned char FUN_14247ebf0(Object* apThis)
{
	if (apThis)
	{
	return (unsigned char)apThis->u26d;
	}
	return 8;
}
}   // namespace f4m_14247ebf0

// @f4 0x14247ec00
namespace f4m_14247ec00 {
struct Color
{
    uint8_t blue;
    uint8_t green;
    uint8_t red;
    uint8_t alpha;
};

void FUN_14247ec00(Color* color, uint32_t value)
{
    color->blue = static_cast<uint8_t>(value >> 24);
    color->green = static_cast<uint8_t>(value >> 16);
    color->red = static_cast<uint8_t>(value >> 8);
    color->alpha = static_cast<uint8_t>(value);
}
}   // namespace f4m_14247ec00

// @f4 0x14247ec20
namespace f4m_14247ec20 {
// Writes a 32-bit value into four bytes, most significant byte first.
void FUN_14247ec20(unsigned char* bytes, int value)
{
    bytes[0] = (unsigned char)(value >> 24);
    bytes[1] = (unsigned char)(value >> 16);
    bytes[2] = (unsigned char)(value >> 8);
    bytes[3] = (unsigned char)value;
}
}   // namespace f4m_14247ec20

// @f4 0x14247ec40
namespace f4m_14247ec40 {
void png_save_uint_16(uint8_t* buf, unsigned int i) { buf[0] = (uint8_t)((i >> 8) & 0xff); buf[1] = (uint8_t)(i & 0xff); }
}   // namespace f4m_14247ec40

// @f4 0x14247edd0
namespace f4m_14247edd0 {
void FUN_142458ba0(void*, void*, void*);
void FUN_1424654c0();

void FUN_14247edd0(void* object, void* object2, void* object3)
{
    if (object != 0) {
        if (object2 != 0) {
            if (object3 != 0) {
                FUN_1424654c0();
                FUN_142458ba0(object, object2, object3);
            }
        }
    }
}
}   // namespace f4m_14247edd0

// @f4 0x14247ee20
namespace f4m_14247ee20 {
void FUN_1424654c0(void* target, uint8_t* bytes, int count);

struct Node14247ee20
{
    uint8_t unk000[0x254];
    uint32_t value;
    uint8_t unk258[0x4b0 - 0x258];
    uint32_t state;
};

void FUN_14247ee20(Node14247ee20* node)
{
    if (node == 0)
        return;

    uint8_t bytes[4];
    uint32_t shifted = node->value;

    node->state = 0x82;

    bytes[0] = (uint8_t)(shifted >> 24);
    bytes[1] = (uint8_t)(shifted >> 16);
    bytes[2] = (uint8_t)(shifted >> 8);
    bytes[3] = (uint8_t)shifted;

    FUN_1424654c0(node, bytes, 4);
}
}   // namespace f4m_14247ee20

// @f4 0x14247ee70
namespace f4m_14247ee70 {
struct PngState_14247ee70
{
    uint8_t unk000[0x254];   
    uint32_t unk254;         
    uint8_t unk258[0x258];   
    uint32_t unk4b0;         
};

extern char DAT_14302cd50[];

void FUN_14245fc40(void* context, const char* message);
void FUN_14247ecd0(void* context, void* data, uint32_t length);
void FUN_1424654c0(void* context, const void* data, uint64_t length);
void FUN_142458ba0(void* context, const void* data, uint64_t length);

void FUN_14247ee70(PngState_14247ee70* context, void* data, const void* extra, uint64_t length)
{
    if (context == 0)
        return;

    if (length > 0xFFFFFFFFull) {
        FUN_14245fc40(context, DAT_14302cd50);
        __debugbreak();
        __assume(0);
    }

    FUN_14247ecd0(context, data, (uint32_t)length);

    if (extra != 0 && length != 0) {
        FUN_1424654c0(context, extra, length);
        FUN_142458ba0(context, extra, length);
    }

    uint32_t value = context->unk254;
    uint8_t bytes[4];
    bytes[0] = (uint8_t)(value >> 24);
    bytes[1] = (uint8_t)(value >> 16);
    bytes[2] = (uint8_t)(value >> 8);
    bytes[3] = (uint8_t)value;
    context->unk4b0 = 0x82;
    FUN_1424654c0(context, bytes, 4);
}
}   // namespace f4m_14247ee70

// @f4 0x14247ef30
namespace f4m_14247ef30 {
uint64_t FUN_14247ee70(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_14247ef30(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x3);
    return FUN_14247ee70(arg1, (static_cast<uint32_t>(value4) | (((((static_cast<uint32_t>(value2) << 8) | static_cast<uint32_t>(value1)) << 8) | static_cast<uint32_t>(value3)) << 8)), arg3, arg4);
}
}   // namespace f4m_14247ef30
