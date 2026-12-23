// src/f4staging/f4blk_142370000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142372000
namespace f4m_142372000 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x20];
    Entry** blocks;
};

Entry* FUN_142372000(Object* object, uint64_t index)
{
    Entry* block = object->blocks[index >> 4];
    return &block[index & 0xf];
}
}   // namespace f4m_142372000

// @f4 0x142372020
namespace f4m_142372020 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142372020(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142372020(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372020

// @f4 0x142372040
namespace f4m_142372040 {
extern "C" uint64_t FUN_142372040(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) * 0x2C);
}
}   // namespace f4m_142372040

// @f4 0x142372060
namespace f4m_142372060 {
// src: PDB 1.10.155
struct MonoVertexType {};

// src: PDB 1.10.155
class ArrayPaged_MonoVertexType_4_16
{
public:
    char pad[0x20];
    uint64_t* Pages;
};

MonoVertexType* FUN_142372060(ArrayPaged_MonoVertexType_4_16* thisPtr, uint64_t idx)
{
    uint64_t* pages = thisPtr->Pages;
    uint64_t pageIdx = idx >> 4;
    uint64_t off = idx & 0xF;
    uint64_t pageBase = pages[pageIdx];
    return (MonoVertexType*)(pageBase + (off << 4));
}
}   // namespace f4m_142372060

// @f4 0x142372080
namespace f4m_142372080 {
extern "C" uint64_t FUN_142372080(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_142372080

// @f4 0x1423720a0
namespace f4m_1423720a0 {
extern "C" uint64_t FUN_1423720a0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
    
    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    
    uint64_t base_val = array[array_idx];
    
    return base_val + (static_cast<uint64_t>(offset_bits) << 5);
}
}   // namespace f4m_1423720a0

// @f4 0x1423720c0
namespace f4m_1423720c0 {
extern "C" uint64_t FUN_1423720c0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_1423720c0

// @f4 0x1423720e0
namespace f4m_1423720e0 {
extern "C" uint64_t FUN_1423720e0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_1423720e0

// @f4 0x142372100
namespace f4m_142372100 {
extern "C" uint64_t FUN_142372100(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_142372100

// @f4 0x142372120
namespace f4m_142372120 {
extern "C" uint64_t FUN_142372120(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_142372120

// @f4 0x142372140
namespace f4m_142372140 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142372140(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142372140(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372140

// @f4 0x142372160
namespace f4m_142372160 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142372160(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142372160(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372160

// @f4 0x142372180
namespace f4m_142372180 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142372180(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142372180(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372180

// @f4 0x1423721a0
namespace f4m_1423721a0 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_1423721a0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_1423721a0(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_1423721a0

// @f4 0x1423721c0
namespace f4m_1423721c0 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_1423721c0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_1423721c0(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_1423721c0

// @f4 0x1423721e0
namespace f4m_1423721e0 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_1423721e0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_1423721e0(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_1423721e0

// @f4 0x142372200
namespace f4m_142372200 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142372200(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142372200(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372200

// @f4 0x142372220
namespace f4m_142372220 {
extern "C" uint64_t FUN_142372220(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
    
    uint64_t array_idx = rdx >> 4;
    uint32_t element_offset = static_cast<uint32_t>(rdx & 0xF);
    
    uint64_t base_val = array[array_idx];
    
    return base_val + (static_cast<uint64_t>(element_offset) * 0x1C);
}
}   // namespace f4m_142372220

// @f4 0x142372240
namespace f4m_142372240 {
extern "C" uint64_t FUN_142372240(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
    
    uint64_t array_idx = rdx >> 4;
    uint32_t element_offset = static_cast<uint32_t>(rdx & 0xF);
    
    uint64_t base_val = array[array_idx];
    
    return base_val + (static_cast<uint64_t>(element_offset) * 0x1C);
}
}   // namespace f4m_142372240

// @f4 0x142372260
namespace f4m_142372260 {
// src: REASONED splits the index into a block number and the entry within that block.
const uint32_t* GetPagedDwordEntryAt20Shift4Stride14(const uint32_t* const* const* fields, size_t index) {
    return fields[4][index >> 4] + (index & 0xf) * 5;
}
}   // namespace f4m_142372260

// @f4 0x142372280
namespace f4m_142372280 {
// src: REASONED splits the index into a block number and the entry within that block.
const uint32_t* GetPagedDwordEntryAt20Shift4Stride14_142372280(const uint32_t* const* const* fields, size_t index) {
    return fields[4][index >> 4] + (index & 0xf) * 5;
}
}   // namespace f4m_142372280

// @f4 0x1423722a0
namespace f4m_1423722a0 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 8, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_1423722a0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_1423722a0(uint64_t index) const
{
    return &pages[index >> 3][index & 7];
}
}   // namespace f4m_1423722a0

// @f4 0x1423722c0
namespace f4m_1423722c0 {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun_1423722c0
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* FUN_1423722c0(unsigned __int64 a_index);
};

struct UIntRun_1423722d0
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* FUN_1423722d0(unsigned __int64 a_index);
};

struct FloatRun_1423722e0
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* FUN_1423722e0(unsigned __int64 a_index);
};

struct PointerRun_1423722f0
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** FUN_1423722f0(unsigned __int64 a_index);
};

// Address of element a_index.
int* IntRun_1423722c0::FUN_1423722c0(unsigned __int64 a_index)
{
	return &m_data[a_index];
}
}   // namespace f4m_1423722c0

// @f4 0x1423722d0
namespace f4m_1423722d0 {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun_1423722c0
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* FUN_1423722c0(unsigned __int64 a_index);
};

struct UIntRun_1423722d0
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* FUN_1423722d0(unsigned __int64 a_index);
};

struct FloatRun_1423722e0
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* FUN_1423722e0(unsigned __int64 a_index);
};

struct PointerRun_1423722f0
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** FUN_1423722f0(unsigned __int64 a_index);
};

// Address of element a_index.
unsigned int* UIntRun_1423722d0::FUN_1423722d0(unsigned __int64 a_index)
{
	return &m_data[a_index];
}
}   // namespace f4m_1423722d0

// @f4 0x1423722e0
namespace f4m_1423722e0 {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun_1423722c0
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* FUN_1423722c0(unsigned __int64 a_index);
};

struct UIntRun_1423722d0
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* FUN_1423722d0(unsigned __int64 a_index);
};

struct FloatRun_1423722e0
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* FUN_1423722e0(unsigned __int64 a_index);
};

struct PointerRun_1423722f0
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** FUN_1423722f0(unsigned __int64 a_index);
};

// Address of element a_index.
float* FloatRun_1423722e0::FUN_1423722e0(unsigned __int64 a_index)
{
	return &m_data[a_index];
}
}   // namespace f4m_1423722e0

// @f4 0x1423722f0
namespace f4m_1423722f0 {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun_1423722c0
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* FUN_1423722c0(unsigned __int64 a_index);
};

struct UIntRun_1423722d0
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* FUN_1423722d0(unsigned __int64 a_index);
};

struct FloatRun_1423722e0
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* FUN_1423722e0(unsigned __int64 a_index);
};

struct PointerRun_1423722f0
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** FUN_1423722f0(unsigned __int64 a_index);
};

// Address of element a_index.
void** PointerRun_1423722f0::FUN_1423722f0(unsigned __int64 a_index)
{
	return &m_data[a_index];
}
}   // namespace f4m_1423722f0

// @f4 0x142372300
namespace f4m_142372300 {
// A 24-byte element.
struct Element24_142372300
{
	void* unk00;
	void* unk08;
	void* unk10;
};

// An object whose array of 24-byte elements starts at the pointer held at +0x10.
struct ElementArrayOwner_142372300
{
	void* unk00;
	void* unk08;
	Element24_142372300* m_elements;  // 10

	Element24_142372300* FUN_142372300(unsigned __int64 a_index);
};

// Returns the address of element a_index.
Element24_142372300* ElementArrayOwner_142372300::FUN_142372300(unsigned __int64 a_index)
{
	return &m_elements[a_index];
}
}   // namespace f4m_142372300

// @f4 0x142372310
namespace f4m_142372310 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x8.  src: reasoned name
struct PagedArray {
    char unknown000[0x8];
    Entry** pages;

    Entry* FUN_142372310(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142372310(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372310

// @f4 0x142372330
namespace f4m_142372330 {
namespace Scaleform {
namespace Render {
namespace Tessellator {

struct SrcVertexType // src: PC_PDB_2019 0x142372330
{
    float unk0;
    float y;
};

struct ArrayPagedVer // src: PC_PDB_2019 0x142372330
{
    char pad[0x20];
    SrcVertexType** Pages;
};

struct CmpScanbeams // src: PC_PDB_2019 0x142372330
{
    const ArrayPagedVer& Ver;

    bool FUN_142372330(unsigned int a, unsigned int b) const;
};

// Scaleform::Render::Tessellator::CmpScanbeams::operator()  // src: PC_PDB_2019 0x142372330
bool CmpScanbeams::FUN_142372330(unsigned int a, unsigned int b) const
{
    unsigned __int64 bFull = b;
    return Ver.Pages[(unsigned __int64)a >> 4][a & 0xF].y <
           Ver.Pages[bFull >> 4][bFull & 0xF].y;
}

} // namespace Tessellator
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142372330

// @f4 0x142372370
namespace f4m_142372370 {
struct Entry
{
    float unknown000;
    float unknown004;
    uint8_t unknown008[0xc];
};

struct TableHolder
{
    uint8_t unknown000[0x20];
    Entry** entries;
};

struct Object
{
    TableHolder* holder;
};

bool FUN_142372370(Object* object, const uint32_t& first, const uint32_t& second)
{
    uint64_t firstIndex = first;
    TableHolder* holder = object->holder;
    Entry** entries = holder->entries;
    uint64_t firstSlot = firstIndex & 0xf;
    uint64_t firstBucket = firstIndex >> 4;
    Entry* firstEntry = entries[firstBucket] + firstSlot;
    uint64_t secondIndex = second;
    uint64_t secondSlot = secondIndex & 0xf;
    uint64_t secondBucket = secondIndex >> 4;
    Entry* secondEntry = entries[secondBucket] + secondSlot;
    if (firstEntry->unknown004 == secondEntry->unknown004)
        return secondEntry->unknown000 > firstEntry->unknown000;
    return secondEntry->unknown004 > firstEntry->unknown004;
}
}   // namespace f4m_142372370

// @f4 0x1423723d0
namespace f4m_1423723d0 {
void FUN_140003110(void *object);

extern void *DAT_142eeade0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1423723d0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eeade0;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1423723d0

// @f4 0x142372400
namespace f4m_142372400 {
// FUN_142372400: appends a zeroed 32-byte element to an arena-backed vector, doubling its
// capacity (starting at 16) when full, and returns the new element.

struct ArenaElement
{
    void* a;
    void* b;
    void* c;
    void* d;
};

struct Arena;

void* FUN_14207ffe0(Arena* a_arena, unsigned long long a_bytes);

struct ArenaVector
{
    ArenaElement* FUN_142372400();

    Arena* arena;
    ArenaElement* data;
    unsigned long long size;
    unsigned long long capacity;
};

ArenaElement* ArenaVector::FUN_142372400()
{
    if (size >= capacity) {
        if (size) {
            ArenaElement* grown = static_cast<ArenaElement*>(FUN_14207ffe0(arena, capacity * 64));
            memcpy(grown, data, size * 32);
            data = grown;
            capacity = capacity * 2;
        } else {
            capacity = 16;
            data = static_cast<ArenaElement*>(FUN_14207ffe0(arena, 0x200));
        }
    }
    ArenaElement* e = data + size;
    e->a = 0;
    e->b = 0;
    e->c = 0;
    e->d = 0;
    ++size;
    return e;
}
}   // namespace f4m_142372400

// @f4 0x1423724a0
namespace f4m_1423724a0 {
extern "C" void FUN_142376a90(void* self, uint64_t index);

struct Cls_1423724a0 {
    uint8_t unk00[0x70];
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    void* unk90;
};

extern "C" void FUN_1423724a0(Cls_1423724a0* self, float xmm1, float xmm2)
{
    uint64_t idx = self->unk78 >> 4;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x70;
    float pair[2];
    pair[0] = xmm1;
    pair[1] = xmm2;
    if (idx >= *reinterpret_cast<uint64_t*>(base + 0x10)) {
        FUN_142376a90(base, idx);
    }
    uint32_t edx = *reinterpret_cast<uint32_t*>(base + 8);
    void** table = *reinterpret_cast<void***>(base + 0x20);
    uint64_t value = *reinterpret_cast<uint64_t*>(pair);
    uint64_t* slot = reinterpret_cast<uint64_t*>(table[idx]);
    slot[edx & 0xF] = value;
    ++*reinterpret_cast<uint64_t*>(base + 8);
}
}   // namespace f4m_1423724a0

// @f4 0x142372770
namespace f4m_142372770 {
extern "C" void FUN_14213f3f0(void* buffer);

struct BindingSlot_142372770 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;

    void Clear() {
        f10 = 0;
        f08 = 0;
        f00 = 0;
        f18 = 0;
    }
};

struct BindingSlotPadded_142372770 : BindingSlot_142372770 {
    uint64_t pad20;
};

struct RenderContext_142372770 {
    uint64_t pad00;
    void* resourceA;
    void* resourceB;
    uint8_t pad18[0x23 - 0x18];
    uint8_t dirtyFlag;
    uint8_t pad24[0x30 - 0x24];
    uint64_t q30;
    uint64_t q38;
    uint32_t d40;
    uint8_t pad44[0x50 - 0x44];
    BindingSlotPadded_142372770 slot50;
    BindingSlot_142372770 slot78;
    uint32_t d98;
    uint8_t pad9c[0xa8 - 0x9c];
    BindingSlotPadded_142372770 slota8;
    BindingSlotPadded_142372770 slotd0;
    uint64_t qf8;
    uint64_t q100;
    uint64_t pad108;
    BindingSlotPadded_142372770 slots110[6];
    uint64_t q200;
    uint64_t q208;
    float minX;
    float maxX;
    float maxY;
    float minY;
    float minZ;
    uint8_t pad224[0x230 - 0x224];
    BindingSlotPadded_142372770 slots230[7];
    uint64_t q348;
    uint64_t q350;
    uint64_t pad358;
    BindingSlotPadded_142372770 slot360;
    uint64_t q388;
    uint64_t q390;
    uint64_t q398;
    uint8_t pad3a0[0x3c0 - 0x3a0];
    BindingSlotPadded_142372770 slots3c0[3];
    uint64_t q438;
    uint64_t q440;
    uint64_t pad448;
    BindingSlotPadded_142372770 slots450[7];

    void Reset();
};

// Resets cached resource bindings, bounds, and state slots, then frees backing arrays.
// src: reasoned name
void RenderContext_142372770::Reset() {
    minX = -1e30f;
    maxX = 1e30f;
    maxY = 1e30f;
    minY = -1e30f;
    minZ = -1e30f;
    d98 = 0;
    dirtyFlag = 0;
    d40 = 0;
    q30 = 0;
    q38 = 0;
    slot50.Clear();
    slot78.Clear();
    slota8.Clear();
    slotd0.Clear();
    qf8 = 0;
    q100 = 0;
    slots110[0].Clear();
    slots110[1].Clear();
    slots110[2].Clear();
    slots110[3].Clear();
    slots110[4].Clear();
    slots110[5].Clear();
    q200 = 0;
    q208 = 0;
    slots230[0].Clear();
    slots230[1].Clear();
    slots230[2].Clear();
    slots230[3].Clear();
    slots230[4].Clear();
    slots230[5].Clear();
    slots230[6].Clear();
    q348 = 0;
    q350 = 0;
    slot360.Clear();
    q388 = 0;
    q398 = 0;
    q390 = 0;
    slots3c0[0].Clear();
    slots3c0[1].Clear();
    slots3c0[2].Clear();
    q438 = 0;
    q440 = 0;
    slots450[0].Clear();
    slots450[1].Clear();
    slots450[2].Clear();
    slots450[3].Clear();
    slots450[4].Clear();
    slots450[5].Clear();
    slots450[6].Clear();
    FUN_14213f3f0(resourceA);
    FUN_14213f3f0(resourceB);
}
}   // namespace f4m_142372770

// @f4 0x142372e50
namespace f4m_142372e50 {
namespace Scaleform {
namespace Render {

template<class T, int N1, int N2>
class ArrayPaged {
public:
    void* pHeap;                   // +0x00
    unsigned __int64 Size;         // +0x08
    unsigned __int64 NumPages;     // +0x10
    unsigned __int64 MaxPages;     // +0x18
    T** Pages;                     // +0x20

private:
    void allocPage(unsigned __int64 nb) throw();

public:

    const T& operator[](unsigned __int64 i) const {
        return Pages[i >> N1][i & ((1 << N1) - 1)];
    }

    const T& Back() const {
        return (*this)[Size - 1];
    }

    void PushBack(const T& val) {
        unsigned __int64 nb = Size >> N1;
        if (nb >= NumPages) {
            allocPage(nb);
        }
        Pages[nb][Size & ((1 << N1) - 1)] = val;
        ++Size;
    }
};

class Tessellator {
public:
    struct SrcVertexType {
        float x, y;
    };

    char pad00[0x70];
    ArrayPaged<SrcVertexType, 4, 16> Vertices; // +0x70
    unsigned int LastVertex;                   // +0x98

    void ClosePath_142372e50();
};

void Tessellator::ClosePath_142372e50() {
    if (Vertices.Size > static_cast<unsigned __int64>(LastVertex + 2)) {
        if (Vertices[LastVertex].x != Vertices.Back().x ||
            Vertices[LastVertex].y != Vertices.Back().y) {
            Vertices.PushBack(Vertices[LastVertex]);
        }
    }
}

}
}
}   // namespace f4m_142372e50

// @f4 0x142372fa0
namespace f4m_142372fa0 {
// src: PC_PDB_2019 0x142372fa0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, PushBack, CutAt, GetSize, allocPage)
        template <class T, int Bits, int Grow>
        class ArrayPaged
        {
        public:
            void PushBack(const T& value)
            {
                unsigned __int64 page = Size >> Bits;
                if (page >= NumPages)
                {
                    allocPage(page);
                }
                Pages[page][Size & ((1 << Bits) - 1)] = value;
                Size++;
            }

            void CutAt(unsigned __int64 newSize)
            {
                if (newSize < Size)
                {
                    Size = newSize;
                }
            }

            unsigned __int64 GetSize() const { return Size; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;

        private:
            void allocPage(unsigned __int64 page);
        };

        // src: PDB 1.10.155 (slots)
        class TessBase
        {
        public:
            virtual ~TessBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void FinalizePath(unsigned int leftStyle, unsigned int rightStyle, bool leftComplex,
                                      bool rightComplex) = 0;
        };

        // src: PDB 1.10.155 (base, members, PathType, SrcVertexType, FinalizePath, addStyle)
        class Tessellator : public TessBase
        {
        public:
            struct PathType
            {
                unsigned int start;
                unsigned int end;
                unsigned int leftStyle;
                unsigned int rightStyle;
            };

            struct SrcVertexType;

            virtual void FinalizePath(unsigned int leftStyle, unsigned int rightStyle, bool leftComplex,
                                      bool rightComplex);

            uint8_t unknown008[0x19];
            bool StrokerMode;
            uint8_t unknown022[0x26];
            ArrayPaged<PathType, 4, 4> Paths;
            ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
            unsigned int LastVertex;

        private:
            void addStyle(unsigned int style, bool complex);
        };

        void Tessellator::FinalizePath(unsigned int leftStyle, unsigned int rightStyle, bool leftComplex,
                                       bool rightComplex)
        {
            if (SrcVertices.GetSize() < LastVertex + 2 || leftStyle == rightStyle)
            {
                SrcVertices.CutAt(LastVertex);
                return;
            }

            if (StrokerMode)
            {
                // a stroker keeps only the paths with exactly one filled side
                if ((leftStyle == 0) == (rightStyle == 0))
                {
                    SrcVertices.CutAt(LastVertex);
                    return;
                }
                if (leftStyle)
                {
                    leftStyle = 1;
                }
                if (rightStyle)
                {
                    rightStyle = 1;
                }
                leftComplex = rightComplex = false;
            }

            addStyle(leftStyle, leftComplex);
            addStyle(rightStyle, rightComplex);
            PathType path;
            path.start = LastVertex;
            path.end = (unsigned int)SrcVertices.GetSize() - 1;
            path.leftStyle = leftStyle;
            path.rightStyle = rightStyle;
            Paths.PushBack(path);
            LastVertex = (unsigned int)SrcVertices.GetSize();
        }
    }
}
}   // namespace f4m_142372fa0
