// src/f4staging/f4blk_142830000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14283b040
namespace f4m_14283b040 {
extern void* DAT_146723140;
void FUN_1428dd060(void*);

void FUN_14283b040()
{
    FUN_1428dd060(DAT_146723140);
}
}   // namespace f4m_14283b040

// @f4 0x14283b060
namespace f4m_14283b060 {
extern void* DAT_146723140;
void FUN_1428dd060(void*);

void FUN_14283b060()
{
    FUN_1428dd060(DAT_146723140);
}
}   // namespace f4m_14283b060

// @f4 0x14283b080
namespace f4m_14283b080 {
// Does nothing (an empty override or callback).
void FUN_14283b080()
{
}
}   // namespace f4m_14283b080

// @f4 0x14283b5a0
namespace f4m_14283b5a0 {
struct Context_14283b5a0 {
    uint8_t unk00[0x170];
    uint32_t counts[3];             
};

void FUN_14283b090(void* a, Context_14283b5a0* ctx, uint8_t flag, uint16_t index, int slot, uint32_t count, void* arg, int* out);

void FUN_14283b5a0(void* a, Context_14283b5a0* ctx, uint8_t flag, void* arg)
{
    int out = -1;
    uint16_t total = 0;
    uint32_t i = 0;
    while (i < 3) {
        uint32_t count = ctx->counts[i];
        if (count != 0) {
            FUN_14283b090(a, ctx, flag, total, (int)count, i, arg, &out);
        }
        uint16_t c = (uint16_t)count;
        c = (uint16_t)(c + c * 2);
        total = (uint16_t)(total + c);
        ++i;
    }
}
}   // namespace f4m_14283b5a0

// @f4 0x14283b650
namespace f4m_14283b650 {
struct Localm28;
struct Local8;

struct Localm28
{
	unsigned __int64 u0;
	void* p8;
	void* p10;
};

struct Local8
{
	unsigned int u0;
};

void FUN_14283f8f0(unsigned __int64, void*);

unsigned int FUN_14283b650(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	Localm28 kLocalm28;
	Local8 kLocal8;
	kLocalm28.u0 = auiArg0;
	kLocalm28.p8 = &auiArg2;
	kLocalm28.p10 = &kLocal8;
	kLocal8.u0 = 0;
	FUN_14283f8f0(auiArg1, &kLocalm28);
	return kLocal8.u0;
}
}   // namespace f4m_14283b650

// @f4 0x14283b940
namespace f4m_14283b940 {
extern "C" uint64_t FUN_141bb1620(void* self);
extern "C" bool FUN_14283e650(void* self, void* other);

struct Cls_14283b940 {
    uint8_t unk00[0x138];
    uint8_t* unk138;
};

extern "C" bool FUN_14283b940(Cls_14283b940* self, Cls_14283b940* other)
{
    uint64_t a = FUN_141bb1620(self);
    uint64_t b = FUN_141bb1620(other);
    bool same = (a == b);
    bool r = FUN_14283e650(self, other);
    if (same && r) {
        uint8_t* p1 = self->unk138;
        uint8_t* p2 = other->unk138;
        uint64_t v1 = *reinterpret_cast<uint64_t*>(p1 + 0x30);
        uint64_t v2 = *reinterpret_cast<uint64_t*>(p2 + 0x30);
        uint64_t diff = v1 ^ v2;
        if ((diff & 0xfffffdffffffffffULL) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14283b940
