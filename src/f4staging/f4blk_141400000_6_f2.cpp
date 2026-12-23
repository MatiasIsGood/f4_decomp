// src/f4staging/f4blk_141400000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <xmmintrin.h>

// @f4 0x141406a60
namespace f4m_141406a60 {
// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ICachedErrorMessage holding a C string.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const char* message;         // +0x08
    BSFixedString sCachedValue;  // +0x10
};

// TESObjectREFR orientation and location fields.  // src: PDB 1.10.155
struct TESObjectREFR
{
    char _pad0[0xc8];
    float angleZ;      // data.Angle.z, +0xc8
    char _pad1[4];
    float location[4]; // data.Location, +0xd0
};

// vftable of CachedErrorMessageImpl<char const *>.  // src: PDB 1.10.155
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142da8428[];  // "Cannot get the heading angle to a None object"
extern const float DAT_142c54434;   // 180.0
extern const float DAT_142c66a6c;   // 360.0
extern const float DAT_142d4bc40;   // -180.0
extern float DAT_14381d0f4;         // RAD_TO_DEG

extern "C" {
void FUN_14270a120(CachedErrorMessage* apThis);      // ICachedErrorMessage ctor
void FUN_14270a140(CachedErrorMessage* apThis);      // ICachedErrorMessage dtor
void FUN_141b41ca0(BSFixedString* apThis);           // BSFixedString ctor
void FUN_141b41e60(BSFixedString* apThis);           // BSFixedString dtor
float FUN_141b8f780(const __m128* apVector);         // NiPoint3::GetZAngleFromVector
float FUN_142936d50(float aValue, float aModulus);   // fmodf
}

// GameScript::`anonymous namespace'::mem_ObjectReference_GetHeadingAngle
// Returns the heading angle, in degrees, from one reference toward another.
// src: PC_PDB_2019 0x141406a60
extern "C" float mem_ObjectReference_GetHeadingAngle(
    IVirtualMachine* apVM,
    unsigned int auiStackID,
    TESObjectREFR* apSelf,
    TESObjectREFR* arg1)
{
    union {
        __m128 direction;
        CachedErrorMessage error;
    } local;

    TESObjectREFR* self = apSelf;
    unsigned int stackID = auiStackID;
    IVirtualMachine* vm = apVM;
    __m128 zeroVec = _mm_setzero_ps();
    float zero = _mm_cvtss_f32(zeroVec);

    if (arg1 != nullptr)
    {
        __m128 delta = _mm_sub_ps(_mm_load_ps(arg1->location), _mm_load_ps(apSelf->location));
        float dx = delta.m128_f32[0];
        float dy = delta.m128_f32[1];
        local.direction.m128_f32[0] = dx;
        local.direction.m128_f32[1] = dy;
        local.direction.m128_f32[2] = delta.m128_f32[2];
        if (dx == zero && dy == zero)
            return zero;

        float angle = FUN_141b8f780(&local.direction);
        float halfTurn = DAT_142c54434;
        angle = angle - self->angleZ;
        angle = angle * DAT_14381d0f4;
        if (angle > halfTurn)
            return FUN_142936d50(angle - DAT_142d4bc40, DAT_142c66a6c) - halfTurn;
        if (angle < DAT_142d4bc40)
            return FUN_142936d50(angle - DAT_142d4bc40, DAT_142c66a6c) + halfTurn;
        return angle;
    }

    FUN_14270a120(&local.error);
    local.error.vftable = DAT_142d8dce0;
    local.error.message = DAT_142da8428;
    FUN_141b41ca0(&local.error.sCachedValue);

    // PostCachedErrorToLogger lives at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))vm->__vftable[60])(
        vm, &local.error, stackID, 2);

    FUN_141b41e60(&local.error.sCachedValue);
    FUN_14270a140(&local.error);
    return zero;
}
}   // namespace f4m_141406a60
