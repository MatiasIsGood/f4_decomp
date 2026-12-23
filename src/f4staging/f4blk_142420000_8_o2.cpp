// src/f4staging/f4blk_142420000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142428b80
namespace f4m_142428b80 {
extern "C" void FUN_142429420(void* self, uint64_t index);

struct Cls_142428b80 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    void** unk20;
};

extern "C" void FUN_142428b80(Cls_142428b80** self, uint32_t value)
{
    Cls_142428b80* b = *self;
    uint64_t idx = b->unk08 >> 0xc;
    if (idx >= b->unk10) {
        FUN_142429420(b, idx);
    }
    uint32_t ecx = static_cast<uint32_t>(b->unk08) & 0xfff;
    uint8_t* rax = static_cast<uint8_t*>(b->unk20[idx]);
    rax[ecx] = static_cast<uint8_t>(value);
    ++b->unk08;

    Cls_142428b80* b2 = *self;
    uint64_t idx2 = b2->unk08 >> 0xc;
    int32_t shifted = static_cast<int32_t>(value) >> 8;
    if (idx2 >= b2->unk10) {
        FUN_142429420(b2, idx2);
    }
    uint32_t ecx2 = static_cast<uint32_t>(b2->unk08) & 0xfff;
    uint8_t* rax2 = static_cast<uint8_t*>(b2->unk20[idx2]);
    rax2[ecx2] = static_cast<uint8_t>(shifted);
    ++b2->unk08;
}
}   // namespace f4m_142428b80

// @f4 0x142428c20
namespace f4m_142428c20 {
struct ArrayPagedBytes  // src: PDB 1.10.155
{
    void* pAllocator;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    unsigned char** Pages;
};

struct PathDataEncoder  // src: PDB 1.10.155
{
    ArrayPagedBytes* Data;
};

void FUN_142429420(ArrayPagedBytes* pages, unsigned __int64 pageIndex);

unsigned __int64 FUN_142428c20(PathDataEncoder* encoder, unsigned int v)
{
    ArrayPagedBytes* data = encoder->Data;
    unsigned __int64 written;
    if (v <= 0x7F)
    {
        unsigned __int64 page = data->Size >> 12;
        unsigned char value = (unsigned char)(2 * v);
        if (page >= data->NumPages)
            FUN_142429420(data, page);
        data->Pages[page][data->Size & 0xFFF] = value;
        written = 1;
    }
    else
    {
        unsigned __int64 page = data->Size >> 12;
        unsigned char low = (unsigned char)((2 * v) | 1);
        if (page >= data->NumPages)
            FUN_142429420(data, page);
        unsigned int high = v >> 7;
        data->Pages[page][data->Size & 0xFFF] = low;
        ++data->Size;
        data = encoder->Data;
        unsigned __int64 page2 = encoder->Data->Size >> 12;
        if (page2 >= encoder->Data->NumPages)
            FUN_142429420(encoder->Data, encoder->Data->Size >> 12);
        data->Pages[page2][data->Size & 0xFFF] = (unsigned char)high;
        written = 2;
    }
    ++data->Size;
    return written;
}
}   // namespace f4m_142428c20

// @f4 0x142428d10
namespace f4m_142428d10 {
extern "C" void FUN_142429420(void* self, uint64_t index);

struct Cls_142428d10 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    uint8_t** unk20;
};

extern "C" void FUN_142428d10(Cls_142428d10** self, uint32_t value)
{
    Cls_142428d10* b = *self;
    uint64_t idx = b->unk08 >> 0xc;
    if (idx >= b->unk10) {
        FUN_142429420(b, idx);
    }
    uint32_t off = static_cast<uint32_t>(b->unk08) & 0xfff;
    b->unk20[idx][off] = static_cast<uint8_t>(value);
    ++b->unk08;

    Cls_142428d10* b2 = *self;
    uint64_t idx2 = b2->unk08 >> 0xc;
    uint32_t v = value >> 8;
    if (idx2 >= b2->unk10) {
        FUN_142429420(b2, idx2);
    }
    uint32_t off2 = static_cast<uint32_t>(b2->unk08) & 0xfff;
    b2->unk20[idx2][off2] = static_cast<uint8_t>(v);
    ++b2->unk08;
}
}   // namespace f4m_142428d10
