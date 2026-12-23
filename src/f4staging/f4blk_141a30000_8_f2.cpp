// src/f4staging/f4blk_141a30000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <ctype.h>

// @f4 0x141a383e0
namespace f4m_141a383e0 {
// src: PC_PDB_2019 0x141a383e0
// hkbInternal::hks::base_tonumber (lib-base.cpp), ref: Lua 5.1.5 lbaselib.c luaB_tonumber (MIT), the base of Havok Script
namespace hkbInternal {
    struct HksObject { unsigned int t; unsigned int pad; union { float number; void* ptr; } v; };
    struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
    struct lua_State { char pad[0x48]; ApiStack m_apistack; };
    void luaL_checkany(hkbInternal::lua_State * s, int narg);
    int luaL_optinteger(hkbInternal::lua_State * s, int narg, int d);
    float hks_obj_tonumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj);
    int hks_obj_isnumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * x);
    char const * luaL_checklstring(hkbInternal::lua_State * s, int narg, unsigned __int64 * l);
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, char const * extramsg);
}
namespace hkbInternal { namespace hks {
inline int hkl_type(lua_State* s)
{
    HksObject* o = s->m_apistack.base;
    if (o >= s->m_apistack.top)
        return -1;
    return o->t & 0xf;
}
inline float hkl_tonumber(lua_State* s)
{
    HksObject* o = s->m_apistack.base;
    if (o >= s->m_apistack.top)
        return 0.0f;
    return hks_obj_tonumber(s, o);
}
int base_tonumber(lua_State* s)
{
    luaL_checkany(s, 1);
    int base = luaL_optinteger(s, 2, 10);
    HksObject* newTop = s->m_apistack.base + 1;
    for (HksObject* t = s->m_apistack.top; t < newTop; ++t)
        t->t = 0;
    s->m_apistack.top = newTop;
    if (base == 10)
    {
        if (hkl_type(s) == 3)
            return 1;
        float n = hkl_tonumber(s);
        if (n == 0.0f)
        {
            if (!(s->m_apistack.base < s->m_apistack.top && hks_obj_isnumber(s, s->m_apistack.base)))
                goto pushnil;
        }
        {
            HksObject* top = s->m_apistack.top;
            top->v.number = n;
            top->t = 3;
            s->m_apistack.top = top + 1;
            return 1;
        }
    }
    else
    {
        const char* s1 = luaL_checklstring(s, 1, 0);
        luaL_argcheck(s, (unsigned)(base - 2) <= 34u, 2, "base out of range");
        char* s2;
        unsigned long n = strtoul(s1, &s2, base);
        if (s1 != s2)
        {
            while (isspace(*s2))
                s2++;
            if (*s2 == 0)
            {
                HksObject* top = s->m_apistack.top;
                top->t = 3;
                top->v.number = (float)n;
                s->m_apistack.top = top + 1;
                return 1;
            }
        }
    }
pushnil:
    HksObject* nilTop = s->m_apistack.top;
    nilTop->t = 0;
    s->m_apistack.top = nilTop + 1;
    return 1;
}
}}
}   // namespace f4m_141a383e0
