// src/f4staging/f4blk_142420000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1424271f0
namespace f4m_1424271f0 {
// src: PC_PDB_2019 0x1424271f0
// Scaleform::GFx::FontCompactor::StartFont

// Callees (bound by address from the pack's symbol map).
extern "C" void FUN_142428b80(void* self, int v);              // WriteSInt16fixlen
extern "C" void FUN_142428d10(void* self, unsigned v);         // WriteUInt16fixlen
extern "C" void FUN_142429050(void* self, unsigned v);         // WriteUInt32fixlen
extern "C" void FUN_142429420(void* self, unsigned long long nb); // allocatePage

extern "C" void* DAT_146577eb0;  // global heap object

namespace Scaleform { namespace GFx {

// Paged byte container. Size/NumPages/MaxPages/Pages as the build lays them out.
struct Container {
    unsigned long long _prefix;    // 0x00
    unsigned long long Size;       // 0x08
    unsigned long long NumPages;   // 0x10
    unsigned long long MaxPages;   // 0x18
    void**             Pages;      // 0x20

    void PushBack(unsigned char v) {
        unsigned long long np = Size >> 12;
        if (np >= NumPages)
            FUN_142429420(this, np);
        ((unsigned char*)Pages[np])[Size & 0xFFF] = v;
        ++Size;
    }
};

struct PathDataEncoder {
    Container* Data;
};

class FontCompactor {
public:
    char            _base[16];          // 0x00 RefCountBaseNTS
    PathDataEncoder Encoder;            // 0x10
    PathDataEncoder Decoder;            // 0x18
    void*           ContourHash;        // 0x20
    void*           GlyphHash;          // 0x28
    char            TmpVertices[40];    // 0x30
    char            TmpContours[40];    // 0x58
    char            TmpContour[40];     // 0x80
    void*           GlyphCodes;         // 0xa8
    Container       GlyphInfoTable;     // 0xb0
    Container       KerningTable;       // 0xd8
    unsigned        FontMetricsPos;     // 0x100
    unsigned        FontNumGlyphs;      // 0x104
    unsigned        FontTotalGlyphBytes;// 0x108
    unsigned        FontStartGlyphs;    // 0x10c

    void StartFont(const char* name, unsigned flags, unsigned nominalSize,
                   int ascent, int descent, int leading);
};

void FontCompactor::StartFont(const char* name, unsigned flags, unsigned nominalSize,
                              int ascent, int descent, int leading)
{
    while (*name)
        Encoder.Data->PushBack((unsigned char)*name++);
    Encoder.Data->PushBack(0);
    FontMetricsPos = (unsigned)Encoder.Data->Size;
    FUN_142428d10(&Encoder, flags);
    FUN_142428d10(&Encoder, nominalSize);
    FUN_142428b80(&Encoder, ascent);
    FUN_142428b80(&Encoder, descent);
    FUN_142428b80(&Encoder, leading);
    FontNumGlyphs       = 0;
    FontTotalGlyphBytes = 0;
    FontStartGlyphs     = (unsigned)Encoder.Data->Size;
    FUN_142429050(&Encoder, 0);
    FUN_142429050(&Encoder, 0);

    // GlyphCodes.Clear()
    if (GlyphCodes) {
        for (unsigned long long i = 0, n = ((unsigned long long*)GlyphCodes)[1]; i <= n; ++i) {
            unsigned long long* e = (unsigned long long*)((char*)GlyphCodes + 16 + i * 24);
            if (*e != (unsigned long long)-2)
                *e = (unsigned long long)-2;
        }
        if (GlyphCodes) {
            void* heap = DAT_146577eb0;
            void** vptr = *(void***)heap;
            ((void (*)(void*, void*))vptr[12])(heap, GlyphCodes);
        }
        GlyphCodes = 0;
    }
    GlyphInfoTable.Size = 0;
    KerningTable.Size   = 0;
}

}} // Scaleform::GFx
}   // namespace f4m_1424271f0

// @f4 0x1424273b0
namespace f4m_1424273b0 {
struct Object_1424273b0
{
    void FUN_1424273b0();

    uint8_t unk00[0x38];
    void* first; // 0x38
    uint8_t unk40[0x20];
    void* second; // 0x60
};

// Clears both pointers.
void Object_1424273b0::FUN_1424273b0()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_1424273b0

// @f4 0x1424273c0
namespace f4m_1424273c0 {
// src: reasoned (a buffer of 4 KB pages)
struct PagedData_1424273c0
{
    uint8_t   unk00[0x20];
    uint8_t** pages; // 0x20
};

// src: reasoned
struct PagedBuffer_1424273c0
{
    uint8_t& At(uint32_t offset) { return data->pages[offset >> 12][offset & 0xFFF]; }
    void     FUN_1424273c0(int32_t value);

    uint8_t              unk00[0x10];
    PagedData_1424273c0* data;     // 0x10
    uint8_t              unk18[0xE8];
    uint32_t             position; // 0x100
};

// Writes a 16-bit value (little endian) at the current position, without moving it.
void PagedBuffer_1424273c0::FUN_1424273c0(int32_t value)
{
    uint32_t p = position;
    At(p) = (uint8_t)value;
    At(p + 1) = (uint8_t)(value >> 8);
}
}   // namespace f4m_1424273c0

// @f4 0x142427420
namespace f4m_142427420 {
struct PagedBuffer_142427420 {
    char unk00[0x20];
    unsigned char** m_pages;
};

struct FontCompactor_142427420 {
    char unk00[0x10];
    PagedBuffer_142427420* m_buf;
    char unk18[0xe8];
    unsigned int m_pos;

    void WriteByte(unsigned int idx, unsigned char v) {
        m_buf->m_pages[idx >> 12][idx & 0xfff] = v;
    }

    void UpdateMetrics(int a1, int a2, int a3);
};

// src: PC_PDB_2019 0x142427420
void FontCompactor_142427420::UpdateMetrics(int a1, int a2, int a3) {
    unsigned int p = m_pos + 4;
    WriteByte(p, (unsigned char)a1);
    WriteByte(p + 1, (unsigned char)(a1 >> 8));
    unsigned int p2 = m_pos + 6;
    WriteByte(p2, (unsigned char)a2);
    WriteByte(p2 + 1, (unsigned char)(a2 >> 8));
    unsigned int p3 = m_pos + 8;
    WriteByte(p3, (unsigned char)a3);
    WriteByte(p3 + 1, (unsigned char)(a3 >> 8));
}
}   // namespace f4m_142427420

// @f4 0x142427590
namespace f4m_142427590 {
void FUN_142427590(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + ((static_cast<uint64_t>(arg2) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((arg2 & 0xfff)) + value3) = static_cast<uint8_t>(arg3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x20);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + ((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x1)) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x1) & 0xfff)) + value7) = static_cast<uint8_t>((arg3 >> 8));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value9 + 0x20);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + ((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x2)) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x2) & 0xfff)) + value11) = static_cast<uint8_t>((arg3 >> 16));
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(value13 + 0x20);
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value14 + ((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x3)) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x3) & 0xfff)) + value15) = static_cast<uint8_t>((arg3 >> 0x18));
    return;
}
}   // namespace f4m_142427590

// @f4 0x142427650
namespace f4m_142427650 {
extern "C" void FUN_142429420(void* self, uint64_t index);

struct Cls_142427650 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_142427650(Cls_142427650* self, uint8_t value)
{
    Cls_142427650* obj = static_cast<Cls_142427650*>(self->unk00);
    uint64_t index = obj->unk08 >> 12;
    if (index >= obj->unk10) {
        FUN_142429420(obj, index);
    }
    uint32_t offset = static_cast<uint32_t>(obj->unk08) & 0xFFF;
    uint8_t* block = static_cast<uint8_t*>(obj->unk20);
    uint8_t* slot = *reinterpret_cast<uint8_t**>(block + index * 8);
    slot[offset] = value;
    ++obj->unk08;
}
}   // namespace f4m_142427650

// @f4 0x142427820
namespace f4m_142427820 {
struct PagedBytes;
void FUN_142429420(PagedBytes* bytes, size_t page);

struct PagedBytes {
    void* allocator;
    size_t size, pageCount, pageCapacity;
    uint8_t** pages;

    void Put(const uint8_t& byte) {
        size_t page = size >> 12;
        if (page >= pageCount)
            FUN_142429420(this, page);
        pages[page][size & 0xfff] = byte;
        ++size;
    }
};
struct EdgeEncoder { PagedBytes* output; };
// Write a straight edge using the smallest signed coordinate width that fits both deltas.
uint32_t FUN_142427820(EdgeEncoder* encoder, int32_t dx, int32_t dy) {
    if (dx >= -32 && dx <= 31 && dy >= -32 && dy <= 31) {
        encoder->output->Put(uint8_t(4 | (uint8_t(dx) << 4)));
        encoder->output->Put(uint8_t(((dx >> 4) & 3) | (uint8_t(dy) << 2)));
        return 2;
    }
    if (dx >= -512 && dx <= 511 && dy >= -512 && dy <= 511) {
        encoder->output->Put(uint8_t(5 | (uint8_t(dx) << 4)));
        encoder->output->Put(uint8_t(((dx >> 4) & 63) | (uint8_t(dy) << 6)));
        encoder->output->Put(uint8_t(dy >> 2));
        return 3;
    }
    if (dx >= -8192 && dx <= 8191 && dy >= -8192 && dy <= 8191) {
        encoder->output->Put(uint8_t(6 | (uint8_t(dx) << 4)));
        encoder->output->Put(uint8_t(dx >> 4));
        encoder->output->Put(uint8_t(((dx >> 12) & 3) | (uint8_t(dy) << 2)));
        encoder->output->Put(uint8_t(dy >> 6));
        return 4;
    }
    encoder->output->Put(uint8_t(7 | (uint8_t(dx) << 4)));
    encoder->output->Put(uint8_t(dx >> 4));
    encoder->output->Put(uint8_t(((dx >> 12) & 63) | (uint8_t(dy) << 6)));
    encoder->output->Put(uint8_t(dy >> 2));
    encoder->output->Put(uint8_t(dy >> 10));
    return 5;
}
}   // namespace f4m_142427820
