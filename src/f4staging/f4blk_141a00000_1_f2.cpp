// src/f4staging/f4blk_141a00000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a01520
namespace f4m_141a01520 {
namespace hkbInternal
{
    struct lua_State;
}

float FUN_1419fbe90(hkbInternal::lua_State* state, int index);

class hkbLuaBase
{
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* state, int index);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* state, const hkQsTransformf& value);
    static int hklua_error(hkbInternal::lua_State* state, bool condition, const char* format, ...);
    static int hkQsTransform___pow(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a01520
int hkbLuaBase::hkQsTransform___pow(hkbInternal::lua_State* L)
{
    const hkQsTransformf& transform = hkQsTransform_check(L, 1);
    const float exponent = FUN_1419fbe90(L, 2);
    hklua_error(L, exponent == -1.0f,
        "QsTransform power operator can currently only handle the power -1.  Found %f instead.",
        exponent);

    hkQsTransformf tmp;
    tmp.setInverse(transform);
    hkQsTransform_push(L, tmp);
    return 1;
}
}   // namespace f4m_141a01520
