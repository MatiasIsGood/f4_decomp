// src/f4staging/f4blk_142440000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424475c0
namespace f4m_1424475c0 {
// p points at one UTF-16LE code unit, read byte by byte.
static inline bool Is(const char* p, char value)
{
    return p[1] == 0 && p[0] == value;
}

struct EntityDecoder_1424475c0
{
    int FUN_1424475c0(const char* begin, const char* end);
};

// Named XML entity (between '&' and ';', UTF-16LE text) to its character.
int EntityDecoder_1424475c0::FUN_1424475c0(const char* begin, const char* end)
{
    switch ((end - begin) / 2)
    {
    case 2:
        if (Is(begin + 2, 't') && begin[1] == 0)
        {
            int c = begin[0];
            switch (c)
            {
            case 'l':
                return '<';
            case 'g':
                return '>';
            }
        }
        break;
    case 3:
        if (Is(begin, 'a') && Is(begin + 2, 'm') && Is(begin + 4, 'p'))
            return '&';
        break;
    case 4:
        if (begin[1] == 0)
        {
            int c = begin[0];
            switch (c)
            {
            case 'q':
                if (Is(begin + 2, 'u') && Is(begin + 4, 'o') && Is(begin + 6, 't'))
                    return '"';
                break;
            case 'a':
                if (Is(begin + 2, 'p') && Is(begin + 4, 'o') && Is(begin + 6, 's'))
                    return '\'';
                break;
            }
        }
        break;
    }
    return 0;
}
}   // namespace f4m_1424475c0

// @f4 0x142447840
namespace f4m_142447840 {
// Compares a narrow NUL-terminated string against a byte pair string.
int FUN_142447840(void* context, const char* current, const char* end, const char* narrow)
{
    char ch = *narrow;
    while (ch != 0)
    {
        if (current == end || current[1] != 0 || *current != ch)
            return 0;
        ch = *++narrow;
        current += 2;
    }
    return current == end;
}
}   // namespace f4m_142447840
