// src/f4staging/f4blk_141cc0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141cc8190
namespace f4m_141cc8190 {
extern "C" void FUN_141cc7d70(void* self);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void FUN_141cc8190(void* self, void* dest)
{
    FUN_141cc7d70(self);
    memcpy_s(dest, 0x80, reinterpret_cast<uint8_t*>(self) + 0x150, 0x80);
}
}   // namespace f4m_141cc8190

// @f4 0x141cc8820
namespace f4m_141cc8820 {
// A block of 28 values the object keeps twice (at 0x70 and 0xe0).
struct ValueBlock_141cc8820
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
};

// The object the values are read from.
struct Source_141cc8820
{
    uint8_t unk00[0x70];
    ValueBlock_141cc8820 unk70;   // 0x70
    ValueBlock_141cc8820 unke0;   // 0xe0
};

bool FUN_141cc81d0(Source_141cc8820* self, void* argument);

// Updates the object, then hands out copies of both value blocks; returns what the update returned.
bool FUN_141cc8820(Source_141cc8820* self, void* argument, ValueBlock_141cc8820* first,
                   ValueBlock_141cc8820* second)
{
    bool result = FUN_141cc81d0(self, argument);
    *first = self->unk70;
    *second = self->unke0;
    return result;
}
}   // namespace f4m_141cc8820
