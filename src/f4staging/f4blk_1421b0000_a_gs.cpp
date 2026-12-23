// src/f4staging/f4blk_1421b0000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>

// @f4 0x1421ba250
namespace f4m_1421ba250 {
extern const unsigned char DAT_142ec42b0[];

extern "C" {
void FUN_1421b7980(void* self, void* str, void* args);   // Scaleform::MsgFormat::FormatF  // src: PDB 1.10.155
void FUN_1421b6130(void* self);                          // Scaleform::MsgFormat::~MsgFormat  // src: PDB 1.10.155
}

namespace Scaleform {
namespace MsgFormat {
struct Sink
{
    unsigned int Type;
    unsigned char pad0[4];
    union
    {
        void* pStr;
        struct
        {
            const char* pStr;
            unsigned __int64 Size;
        } DataPtr;
    } SinkData;
};
}
}

struct MsgFormatState
{
    const unsigned char* __vftable;
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned short NonPosParamNum;
    unsigned short UnboundFmtrInd;
    unsigned char pad0E[2];
    unsigned __int64 StrSize;
    __int64 DataInd;
    const void* pLocaleProvider;
    Scaleform::MsgFormat::Sink Result;
    struct
    {
        unsigned __int64 Size;
        struct
        {
            void* Data;
            unsigned __int64 Size;
            unsigned __int64 Policy;
        } DynamicArray;
        char StaticArray[384];
    } Data;
    struct
    {
        void* pHeap;
        char Buff[512];
        char* BuffPtr;
        unsigned __int64 BuffSize;
    } MemPool;
};

namespace Scaleform {
unsigned __int64 SPrintF(const MsgFormat::Sink& result, const char* fmt, ...)  // src: PC_PDB_2019 0x1421ba250
{
    MsgFormatState parsed_format;
    parsed_format.EscapeChar = 0x25;
    parsed_format.FirstArgNum = 0;
    parsed_format.NonPosParamNum = 0;
    parsed_format.__vftable = DAT_142ec42b0;
    parsed_format.StrSize = 0;
    parsed_format.UnboundFmtrInd = 0xFFFF;
    parsed_format.pLocaleProvider = nullptr;
    parsed_format.Result = result;
    parsed_format.Data.Size = 0;
    parsed_format.Data.DynamicArray.Data = nullptr;
    parsed_format.Data.DynamicArray.Size = 0;
    parsed_format.Data.DynamicArray.Policy = 0;
    parsed_format.MemPool.BuffPtr = (char*)((((unsigned __int64)parsed_format.MemPool.Buff - 1) & ~7ull) + 8);
    parsed_format.MemPool.pHeap = nullptr;
    parsed_format.MemPool.BuffSize = (char*)&parsed_format.MemPool.BuffPtr - parsed_format.MemPool.BuffPtr;

    struct StringDataPtr
    {
        const char* pStr;
        unsigned __int64 Size;
    } v7;
    va_list argList;
    va_start(argList, fmt);
    v7.pStr = fmt;
    v7.Size = (fmt != nullptr) ? strlen(fmt) : 0;

    FUN_1421b7980(&parsed_format, &v7, argList);
    unsigned __int64 StrSize = parsed_format.StrSize;
    FUN_1421b6130(&parsed_format);
    return StrSize;
}
}
}   // namespace f4m_1421ba250
