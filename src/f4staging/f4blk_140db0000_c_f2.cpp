// src/f4staging/f4blk_140db0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cmath>

// @f4 0x140dbcfc0
namespace f4m_140dbcfc0 {
// src: PC_PDB_2019 0x140dbcfc0

extern "C" {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern bool DAT_143792a90;
extern const __m128 DAT_142c48f30;
extern float DAT_142c4b198;
extern float DAT_142c48d60;
}

namespace {
struct ActionState_140dbcfc0 { uint8_t unk00[0x434]; uint32_t unk434; uint8_t unk438[0x5]; uint8_t unk43d; };
struct SubObject_140dbcfc0 { void** vtable; };
struct Entity_140dbcfc0
{
    void** vtable;
    uint8_t unk08[0x50];
    SubObject_140dbcfc0 unk58;
    uint8_t unk60[0x2a0];
    void* unk300;
};
struct GlobalData_140dbcfc0 { uint8_t unk00[0x30]; void* unk30; };
typedef bool (__fastcall *CheckFn_140dbcfc0)(Entity_140dbcfc0* obj);
typedef __m128 (__fastcall *ScaleFn_140dbcfc0)(SubObject_140dbcfc0* self, void* arg);
extern "C" {
ActionState_140dbcfc0* FUN_140e72d50(void* context);
bool FUN_140d7d7d0(Entity_140dbcfc0* obj);
bool FUN_140d89e60(Entity_140dbcfc0* obj);
GlobalData_140dbcfc0* FUN_14006b1f0();
}
struct VecOut_140dbcfc0 { float x; float y; float z; };
} // namespace

void FUN_140dbcfc0(Entity_140dbcfc0* obj, void* unused, VecOut_140dbcfc0* out)
{
    if (obj->unk300)
    {
        ActionState_140dbcfc0* state = FUN_140e72d50(obj->unk300);
        if (state && state->unk43d && state->unk434 > 0)
        {
            out->x = DAT_145c08da0;
            out->y = DAT_145c08da4;
            out->z = DAT_145c08da8;
            return;
        }
    }
    if (FUN_140d7d7d0(obj))
    {
        bool first = ((CheckFn_140dbcfc0)obj->vtable[0x115])(obj);
        if (!first)
        {
            bool second = ((CheckFn_140dbcfc0)obj->vtable[0x123])(obj);
            if (!second && DAT_143792a90 != second)
                return;
        }
    }
    if (FUN_140d89e60(obj))
        return;
    GlobalData_140dbcfc0* global = FUN_14006b1f0();
    void** vtable = obj->unk58.vtable;
    SubObject_140dbcfc0* sub = &obj->unk58;
    __m128 raw = ((ScaleFn_140dbcfc0)vtable[1])(sub, global->unk30);
    float scale = fabsf(_mm_cvtss_f32(raw)) * DAT_142c4b198;
    if (scale == 0.0f)
        scale = DAT_142c48d60;
    (&out->x)[0] = (&out->x)[0] * scale;
    (&out->y)[0] = (&out->y)[0] * scale;
    (&out->z)[0] = (&out->z)[0] * scale;
}
}   // namespace f4m_140dbcfc0
