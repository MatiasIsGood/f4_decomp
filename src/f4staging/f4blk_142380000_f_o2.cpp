// src/f4staging/f4blk_142380000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14238fa50
namespace f4m_14238fa50 {
// A 20-byte value.
struct Value_14238fa50
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
};

// Swaps the two values.
void FUN_14238fa50(Value_14238fa50& left, Value_14238fa50& right)
{
    Value_14238fa50 temp = left;
    left = right;
    right = temp;
}
}   // namespace f4m_14238fa50

// @f4 0x14238faa0
namespace f4m_14238faa0 {
// Scaleform::Render::Math2D::TurnRatio<OutVertexType,OutVertexType,OutVertexType> // src: PDB 1.10.155
struct OutVertexType
{
    float x;
    float y;
    unsigned int alpha;
};

float FUN_14238faa0(const OutVertexType* v1, const OutVertexType* v2, const OutVertexType* v3, float len1, float len2)
{
    float dx1 = v2->x - v1->x;
    float dy1 = v2->y - v1->y;
    float dx2 = v3->x - v2->x;
    float dy2 = v3->y - v2->y;
    float ratio = (dy2 * dy1 + dx2 * dx1) / (len1 * len2 * 2.0f);
    if (dx2 * dy1 > dy2 * dx1)
        ratio = 1.0f - ratio;
    return ratio - 0.5f;
}
}   // namespace f4m_14238faa0

// @f4 0x14238fc90
namespace f4m_14238fc90 {
extern const uint8_t DAT_142f00710[];

// A list that keeps the allocator it was created with.
struct List_14238fc90
{
    void* allocator;   // 0x00
    void* unk08;       // 0x08
    uint64_t unk10;    // 0x10
    uint64_t unk18;    // 0x18
    uint64_t unk20;    // 0x20
};

// Gives a list its allocator and empties it.
static inline void InitList(List_14238fc90& list, void* allocator)
{
    list.allocator = allocator;
    list.unk08 = 0;
    list.unk10 = 0;
    list.unk18 = 0;
    list.unk20 = 0;
}

// The object this function sets up: an allocator, two tuning values, fifteen lists that keep the allocator and a
// bounding range reset to empty.
struct Object_14238fc90
{
    const void* vtable;          // 0x000
    void* allocator;             // 0x008
    uint32_t unk010;             // 0x010
    float unk014;                // 0x014
    float unk018;                // 0x018
    List_14238fc90 unk020;       // 0x020
    List_14238fc90 unk048;       // 0x048
    List_14238fc90 unk070;       // 0x070
    List_14238fc90 unk098;       // 0x098
    uint32_t unk0c0;             // 0x0c0
    List_14238fc90 unk0c8;       // 0x0c8
    List_14238fc90 unk0f0;       // 0x0f0
    List_14238fc90 unk118;       // 0x118
    List_14238fc90 unk140;       // 0x140
    List_14238fc90 unk168;       // 0x168
    uint64_t unk190;             // 0x190
    float unk198[6];             // 0x198: a range, minimum and maximum
    List_14238fc90 unk1b0;       // 0x1b0
    List_14238fc90 unk1d8;       // 0x1d8
    List_14238fc90 unk200;       // 0x200
    List_14238fc90 unk228;       // 0x228
    List_14238fc90 unk250;       // 0x250
    List_14238fc90 unk278;       // 0x278
};

// Sets up the object with the given allocator.
Object_14238fc90* FUN_14238fc90(Object_14238fc90* self, void* allocator)
{
    self->allocator = allocator;
    self->unk014 = 0.01f;
    self->unk018 = 0.5f;
    self->vtable = DAT_142f00710;
    self->unk010 = 0;
    InitList(self->unk020, allocator);
    InitList(self->unk048, allocator);
    InitList(self->unk070, allocator);
    InitList(self->unk098, allocator);
    self->unk0c0 = 0;
    InitList(self->unk0c8, allocator);
    InitList(self->unk0f0, allocator);
    InitList(self->unk118, allocator);
    InitList(self->unk140, allocator);
    InitList(self->unk168, allocator);
    self->unk190 = 0;
    self->unk198[0] = -1.0e30f;
    self->unk198[1] = -1.0e30f;
    self->unk198[2] = 1.0e30f;
    self->unk198[3] = 1.0e30f;
    self->unk198[4] = -1.0e30f;
    self->unk198[5] = -1.0e30f;
    InitList(self->unk1b0, allocator);
    InitList(self->unk1d8, allocator);
    InitList(self->unk200, allocator);
    InitList(self->unk228, allocator);
    InitList(self->unk250, allocator);
    InitList(self->unk278, allocator);
    return self;
}
}   // namespace f4m_14238fc90

// @f4 0x14238fef0
namespace f4m_14238fef0 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_14238fef0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_14238fef0(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_14238fef0

// @f4 0x14238ff10
namespace f4m_14238ff10 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_14238ff10(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_14238ff10(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_14238ff10

// @f4 0x14238ff30
namespace f4m_14238ff30 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_14238ff30(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_14238ff30(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_14238ff30

// @f4 0x14238ff50
namespace f4m_14238ff50 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_14238ff50(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_14238ff50(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_14238ff50

// @f4 0x14238ff70
namespace f4m_14238ff70 {
// src: REASONED splits the index into a block number and the entry within that block.
const uint32_t* GetPagedDwordEntryAt20Shift2Stride14(const uint32_t* const* const* fields, size_t index) {
    return fields[4][index >> 2] + (index & 0x3) * 5;
}
}   // namespace f4m_14238ff70

// @f4 0x14238ff90
namespace f4m_14238ff90 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_14238ff90(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_14238ff90(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_14238ff90

// @f4 0x14238ffb0
namespace f4m_14238ffb0 {
extern "C" uint64_t FUN_14238ffb0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
    
    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    
    uint64_t base_val = array[array_idx];
    
    return base_val + (static_cast<uint64_t>(offset_bits) << 5);
}
}   // namespace f4m_14238ffb0

// @f4 0x14238ffd0
namespace f4m_14238ffd0 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_14238ffd0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_14238ffd0(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_14238ffd0

// @f4 0x14238fff0
namespace f4m_14238fff0 {
struct Entry12
{
	int iA;
	int iB;
	int iC;
};

Entry12* FUN_14238fff0(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<Entry12***>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}
}   // namespace f4m_14238fff0
