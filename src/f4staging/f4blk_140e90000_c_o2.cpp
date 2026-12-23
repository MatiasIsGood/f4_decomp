// src/f4staging/f4blk_140e90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140e9c060
namespace f4m_140e9c060 {
extern void* DAT_145a5fc90;
void FUN_14040a370();
void FUN_14126f660(void*);

void FUN_140e9c060()
{
    FUN_14040a370();
    FUN_14126f660(DAT_145a5fc90);
}
}   // namespace f4m_140e9c060

// @f4 0x140e9c080
namespace f4m_140e9c080 {
extern void* DAT_145a5fc90;
void FUN_14040a430(void*);
void FUN_14126f690(void*);

void FUN_140e9c080(void* apArg1)
{
    if (DAT_145a5fc90 != 0)
    {
        FUN_14126f690(DAT_145a5fc90);
    }
    FUN_14040a430(apArg1);
}
}   // namespace f4m_140e9c080

// @f4 0x140e9c0b0
namespace f4m_140e9c0b0 {
// Does nothing (an empty override or callback).
void FUN_140e9c0b0()
{
}
}   // namespace f4m_140e9c0b0

// @f4 0x140e9c0c0
namespace f4m_140e9c0c0 {
extern "C" void FUN_140d98580(void* self);
extern "C" void* FUN_140ec35a0();
extern "C" void FUN_140eea3f0(void* self, uint32_t* value);

struct Cls_140e9c0c0 {
    uint8_t unk00[0x130];
    uint32_t flags130;
};

extern "C" void FUN_140e9c0c0(Cls_140e9c0c0* self)
{
    FUN_140d98580(self);
    uint32_t value = (self->flags130 >> 0x11) & 0xF;
    void* obj = FUN_140ec35a0();
    FUN_140eea3f0(obj, &value);
}
}   // namespace f4m_140e9c0c0

// @f4 0x140e9c100
namespace f4m_140e9c100 {
struct Settings_140e9c100 {
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint32_t unk18;
	uint32_t unk1c;
	uint32_t unk20;
	uint32_t unk24;
	uint32_t unk28;
	uint32_t unk2c;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint32_t unk48;
	uint32_t unk4c;
	uint32_t unk50;
	uint8_t unk54;
	uint8_t unk55;
	uint8_t unk56;
	uint8_t unk57;
	uint8_t unk58;
};

struct Holder_140e9c100 {
	uint8_t unk000[0x8e8];
	uint64_t unk8e8;
	uint64_t unk8f0;
	uint64_t unk8f8;
	uint32_t unk900;
	uint32_t unk904;
	uint32_t unk908;
	uint32_t unk90c;
	uint32_t unk910;
	uint32_t unk914;
	uint64_t unk918;
	uint64_t unk920;
	uint64_t unk928;
	uint32_t unk930;
	uint32_t unk934;
	uint32_t unk938;
	uint8_t unk93c;
	uint8_t unk93d;
	uint8_t unk93e;
	uint8_t unk93f;
	uint8_t unk940;
};

void FUN_140e9c100(Holder_140e9c100* holder, const Settings_140e9c100* settings)
{
	holder->unk8e8 = settings->unk00;
	holder->unk8f0 = settings->unk08;
	holder->unk8f8 = settings->unk10;
	holder->unk900 = settings->unk18;
	holder->unk904 = settings->unk1c;
	holder->unk908 = settings->unk20;
	holder->unk90c = settings->unk24;
	holder->unk910 = settings->unk28;
	holder->unk914 = settings->unk2c;
	holder->unk918 = settings->unk30;
	holder->unk920 = settings->unk38;
	holder->unk928 = settings->unk40;
	holder->unk930 = settings->unk48;
	holder->unk934 = settings->unk4c;
	holder->unk938 = settings->unk50;
	holder->unk93c = settings->unk54;
	holder->unk93d = settings->unk55;
	holder->unk93e = settings->unk56;
	holder->unk93f = settings->unk57;
	holder->unk940 = settings->unk58;
}
}   // namespace f4m_140e9c100

// @f4 0x140e9c1d0
namespace f4m_140e9c1d0 {
// src: reasoned - read byte at offset 0x940
unsigned char FUN_140e9c1d0(void* self)
{
    return *(unsigned char*)((char*)self + 0x940);
}
}   // namespace f4m_140e9c1d0
