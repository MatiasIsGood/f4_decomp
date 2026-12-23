// src/f4staging/f4blk_141a10000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a10f10
namespace f4m_141a10f10 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// hkbInternal::hks::as_lower (0x141a13270)
static char FUN_141a13270(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

// hkbInternal::hks::same_char (0x141a13290)
static int FUN_141a13290(char a, char b)
{
    if (FUN_141a13270(a) == FUN_141a13270(b))
        return 1;
    if (a == '\\' && b == '/')
        return 1;
    if (a == '/' && b == '\\')
        return 1;
    return 0;
}

class Breakpoint
{
public:
    enum bpStates
    {
    };
    enum expressionTypes
    {
    };

    bool SameFileAs(const char* file) const;

    char m_file[512];
    char m_expression[512];
    Breakpoint* m_next;
    Breakpoint* m_nextInChain;
    lua_State* m_coroutine;
    int m_targetHitCount;
    int m_hitCount;
    int m_line;
    int m_refCount;
    bpStates m_bpState;
    expressionTypes m_hitCountExpression;
};

// src: PC_PDB_2019 0x141a10f10
bool Breakpoint::SameFileAs(const char* file) const
{
    if (*file == '@')
        ++file;
    const char* mine = m_file;
    while (FUN_141a13290(*mine, *file))
    {
        if (*mine == 0)
            return true;
        ++mine;
        ++file;
    }
    return false;
}
}
}
}   // namespace f4m_141a10f10
