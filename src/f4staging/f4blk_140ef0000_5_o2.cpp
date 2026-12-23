// src/f4staging/f4blk_140ef0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ef5000
namespace f4m_140ef5000 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140ef5000
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140ed3fc0(HashMap_140ef5000* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140ef2070(HashMap_140ef5000* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140ef5000(HashMap_140ef5000* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140ed3fc0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140ef2070(map);
    }
}
}   // namespace f4m_140ef5000

// @f4 0x140ef5090
namespace f4m_140ef5090 {
struct HashMap_140ef5090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140ed4130(HashMap_140ef5090* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140ef2180(HashMap_140ef5090* map);

void FUN_140ef5090(HashMap_140ef5090* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ed4130(map, map->entries, keyHash, key, value, &result))
        FUN_140ef2180(map);
}
}   // namespace f4m_140ef5090

// @f4 0x140ef5120
namespace f4m_140ef5120 {
struct HashMap_140ef5120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140ed42a0(HashMap_140ef5120* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140ef2290(HashMap_140ef5120* map);

void FUN_140ef5120(HashMap_140ef5120* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ed42a0(map, map->entries, keyHash, key, value, &result))
        FUN_140ef2290(map);
}
}   // namespace f4m_140ef5120

// @f4 0x140ef51b0
namespace f4m_140ef51b0 {
struct HashMap_140ef51b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140ed4470(HashMap_140ef51b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140ef23a0(HashMap_140ef51b0* map);

void FUN_140ef51b0(HashMap_140ef51b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ed4470(map, map->entries, keyHash, key, value, &result))
        FUN_140ef23a0(map);
}
}   // namespace f4m_140ef51b0

// @f4 0x140ef5240
namespace f4m_140ef5240 {
struct TableKey;

struct TableValue
{
    uint32_t first;
    uint32_t second;
};

struct TableEntry
{
    TableKey* key;
    TableValue value;
    TableEntry* next;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);
bool FUN_140ed4630(PointerTable* table, TableEntry* entries, uint32_t hash,
                   TableKey* const* key, const TableValue* value, bool* inserted);
void FUN_140ef24b0(PointerTable* table);

void FUN_140ef5240(PointerTable* table, TableKey* const* key, const TableValue* value)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, *key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!FUN_140ed4630(table, table->entries, hash, key, value, &inserted))
        FUN_140ef24b0(table);
}
}   // namespace f4m_140ef5240

// @f4 0x140ef52d0
namespace f4m_140ef52d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140ef52d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140ed47c0(HashMap_140ef52d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140ef25c0(HashMap_140ef52d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140ef52d0(HashMap_140ef52d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140ed47c0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140ef25c0(map);
    }
}
}   // namespace f4m_140ef52d0

// @f4 0x140ef5360
namespace f4m_140ef5360 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140ef5360
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140ed49a0(HashMap_140ef5360* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140ef26d0(HashMap_140ef5360* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140ef5360(HashMap_140ef5360* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140ed49a0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140ef26d0(map);
    }
}
}   // namespace f4m_140ef5360

// @f4 0x140ef5480
namespace f4m_140ef5480 {
class PlayerCharacter;

// src: RTTI (slot 224 of PlayerCharacter's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140ef5480(PlayerCharacter* object)
{
}
}   // namespace f4m_140ef5480

// @f4 0x140ef5490
namespace f4m_140ef5490 {
// The object this function writes. Only the one field it touches is declared; everything
// before it is unnamed space. Modelling: nothing in the executable names this type, the pack
// carries no class, and nothing anywhere in the image refers to the function that writes it.
struct PackedTriple
{
    unsigned char space[0x150];
    unsigned int triple;
};

// Packs three bytes into one word and stores it: the first byte lands in bits 0-7, the second
// in bits 8-15 and the third in bits 16-23, each placed by its byte weight. Bits 24-31 are
// left zero, so only three of the four bytes of the word are ever set.
//
// src: FUN_140ef5490 - nothing in the executable names it: no symbol at this address, no string
// or fourcc loaded here, no cross-reference of any kind to the address (so neither a caller nor
// a vtable), no unwind record for it either, and no named symbol anywhere in its page block.
void FUN_140ef5490(PackedTriple* triple, unsigned char low, unsigned char middle, unsigned char high)
{
    triple->triple = (middle * 0x100) | (high * 0x10000) | low;
}
}   // namespace f4m_140ef5490

// @f4 0x140ef54b0
namespace f4m_140ef54b0 {
// src: reasoned - set qword at 0xc78
void FUN_140ef54b0(void* self, long long value)
{
    *(long long*)((char*)self + 0xc78) = value;
}
}   // namespace f4m_140ef54b0

// @f4 0x140ef54c0
namespace f4m_140ef54c0 {
extern "C" void FUN_140ef54c0(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0xe01;

    uint8_t mask = static_cast<uint8_t>(edx & 1);
    uint8_t shifted = static_cast<uint8_t>(mask << 6);

    *target = (*target & 0xBF) | shifted;
}
}   // namespace f4m_140ef54c0

// @f4 0x140ef54e0
namespace f4m_140ef54e0 {
// mov byte ptr [rip -> DAT_1438c4e45], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_1438c4e45; }

void FUN_140ef54e0(char v)
{
    DAT_1438c4e45 = v;
}
}   // namespace f4m_140ef54e0

// @f4 0x140ef54f0
namespace f4m_140ef54f0 {
// FUN_140ef54f0: sets or clears flag 0x4000 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct Object_140ef54f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t unk28;  // 28
    uint16_t flags;  // 2A

    void FUN_140ef54f0(bool a_set);
};

void Object_140ef54f0::FUN_140ef54f0(bool a_set)
{
    if (a_set) {
        flags |= 0x4000;
    } else {
        flags &= ~0x4000;
    }
}
}   // namespace f4m_140ef54f0

// @f4 0x140ef5510
namespace f4m_140ef5510 {
struct Obj {
    char m_pad[0x1a6];
    unsigned char m_value;
};

void FUN_140ef5510(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140ef5510

// @f4 0x140ef5520
namespace f4m_140ef5520 {
void FUN_140ef5520(void *object, uint8_t value) {
  uint8_t *flag =
      reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0xe02);
  *flag &= 0xfe;
  *flag |= value & 1;
}
}   // namespace f4m_140ef5520

// @f4 0x140ef5540
namespace f4m_140ef5540 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
void FUN_140ef5540(UnknownRecord* record, int value)
{
    record->unk08 = value;
}
}   // namespace f4m_140ef5540

// @f4 0x140ef5550
namespace f4m_140ef5550 {
struct Self140ef5550 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300; void* f308; void* f310; void* f318; void* f320; void* f328; void* f330; void* f338; void* f340; void* f348; void* f350; void* f358; void* f360; void* f368; void* f370; void* f378; void* f380; void* f388; void* f390; void* f398; void* f3a0; void* f3a8; void* f3b0; void* f3b8; void* f3c0; void* f3c8; void* f3d0; void* f3d8; void* f3e0; void* f3e8; void* f3f0; void* f3f8; void* f400; void* f408; void* f410; void* f418; void* f420; void* f428; void* f430; void* f438; void* f440; void* f448; void* f450; void* f458; void* f460; void* f468; void* f470; void* f478; void* f480; void* f488; void* f490; void* f498; void* f4a0; void* f4a8; void* f4b0; void* f4b8; void* f4c0; void* f4c8; void* f4d0; void* f4d8; void* f4e0; void* f4e8; void* f4f0; void* f4f8; void* f500; void* f508; void* f510; void* f518; void* f520; void* f528; void* f530; void* f538; void* f540; void* f548; void* f550; void* f558; void* f560; void* f568; void* f570; void* f578; void* f580; void* f588; void* f590; void* f598; void* f5a0; void* f5a8; void* f5b0; void* f5b8; void* f5c0; void* f5c8; void* f5d0; void* f5d8; void* f5e0; void* f5e8; void* f5f0; void* f5f8; void* f600; void* f608; void* f610; void* f618; void* f620; void* f628; void* f630; void* f638; void* f640; void* f648; void* f650; void* f658; void* f660; void* f668; void* f670; void* f678; void* f680; void* f688; void* f690; void* f698; void* f6a0; void* f6a8; void* f6b0; void* f6b8; void* f6c0; void* f6c8; void* f6d0; void* f6d8; void* f6e0; void* f6e8; void* f6f0; void* f6f8; void* f700; void* f708; void* f710; void* f718; void* f720; void* f728; void* f730; void* f738; void* f740; void* f748; void* f750; void* f758; void* f760; void* f768; void* f770; void* f778; void* f780; void* f788; void* f790; void* f798; void* f7a0; void* f7a8; void* f7b0; void* f7b8; void* f7c0; void* f7c8; void* f7d0; void* f7d8; void* f7e0; void* f7e8; void* f7f0; void* f7f8; void* f800; void* f808; void* f810; void* f818; void* f820; void* f828; void* f830; void* f838; void* f840; void* f848; void* f850; void* f858; void* f860; void* f868; void* f870; void* f878; void* f880; void* f888; void* f890; void* f898; void* f8a0; void* f8a8; void* f8b0; void* f8b8; void* f8c0; void* f8c8; void* f8d0; void* f8d8; void* f8e0; void* f8e8; void* f8f0; void* f8f8; void* f900; void* f908; void* f910; void* f918; void* f920; void* f928; void* f930; void* f938; void* f940; void* f948; void* f950; void* f958; void* f960; void* f968; void* f970; void* f978; void* f980; void* f988; void* f990; void* f998; void* f9a0; void* f9a8; void* f9b0; void* f9b8; void* f9c0; void* f9c8; void* f9d0; void* f9d8; void* f9e0; void* f9e8; void* f9f0; void* f9f8; void* fa00; void* fa08; void* fa10; void* fa18; void* fa20; void* fa28; void* fa30; void* fa38; void* fa40; void* fa48; void* fa50; void* fa58; void* fa60; void* fa68; void* fa70; void* fa78; void* fa80; void* fa88; void* fa90; void* fa98; void* faa0; void* faa8; void* fab0; void* fab8; void* fac0; void* fac8; void* fad0; void* fad8; void* fae0; void* fae8; void* faf0; void* faf8; void* fb00; void* fb08; void* fb10; void* fb18; void* fb20; void* fb28; void* fb30; void* fb38; void* fb40; void* fb48; void* fb50; void* fb58; void* fb60; void* fb68; void* fb70; void* fb78; void* fb80; void* fb88; void* fb90; void* fb98; void* fba0; void* fba8; int fbb0;
    int value;
};

// src: reasoned - field accessor at offset 0xbb4
void FUN_140ef5550(Self140ef5550* self, const int* src)
{
    self->value = *src;
}
}   // namespace f4m_140ef5550

// @f4 0x140ef5560
namespace f4m_140ef5560 {
// src: reasoned - set qword at 0xda0
void FUN_140ef5560(void* self, long long value)
{
    *(long long*)((char*)self + 0xda0) = value;
}
}   // namespace f4m_140ef5560

// @f4 0x140ef5570
namespace f4m_140ef5570 {
// src: reasoned - set qword at 0xb8
void FUN_140ef5570(void* self, long long value)
{
    *(long long*)((char*)self + 0xb8) = value;
}
}   // namespace f4m_140ef5570

// @f4 0x140ef5580
namespace f4m_140ef5580 {
struct Self140ef5580 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8;
    float value;
};

// src: reasoned - field accessor at offset 0x200
void FUN_140ef5580(Self140ef5580* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140ef5580

// @f4 0x140ef5590
namespace f4m_140ef5590 {
// FUN_140ef5590: stores self into a global pointer slot.
// src: reasoned â€” RIP-relative qword store to a DAT_-bound global.
extern "C" void* DAT_1459d6fd0;

void FUN_140ef5590(void* self) {
    DAT_1459d6fd0 = self;
}
}   // namespace f4m_140ef5590

// @f4 0x140ef55a0
namespace f4m_140ef55a0 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 4  /* sizeof(uint) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 4  /* sizeof(uint) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140ef55a0

// @f4 0x140ef5630
namespace f4m_140ef5630 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140ef5630 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140ef5630(PointerArray_140ef5630* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140ef5630

// @f4 0x140ef56c0
namespace f4m_140ef56c0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140ef56c0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140ef56c0(PointerArray_140ef56c0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140ef56c0

// @f4 0x140ef5750
namespace f4m_140ef5750 {
extern "C" {
bool __fastcall FUN_141b10ff0(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall FUN_141b11070(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_140ef5750 {
    uint32_t pad[3];
    uint32_t t;
    Elem_140ef5750() : t(0xFF7FFFFFu) {}
};

struct Arr_140ef5750 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_140ef5750* p = reinterpret_cast<Elem_140ef5750*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_140ef5750();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x140ef5750
bool Arr_140ef5750::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_140ef5750*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = FUN_141b10ff0(this, auiNewSize, sizeof(Elem_140ef5750));
            } else {
                bResult = FUN_141b11070(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_140ef5750));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_140ef5750

// @f4 0x140ef5860
namespace f4m_140ef5860 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* pAllocator, unsigned int auiCount, unsigned int auiItemSize);  // BSTArrayHeapAllocator::Allocate
bool FUN_141b11070(BSTArrayHeapAllocator* pAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);  // BSTArrayHeapAllocator::Reallocate


// src: PC_PDB_2019 (BGSInstancedQuestObjective, 16 bytes)
class BGSInstancedQuestObjective
{
public:
    BGSInstancedQuestObjective() : pObjective(0), uiInstanceID(0) {}

    void* pObjective;            // +0x00
    unsigned __int64 uiInstanceID; // +0x08
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = (T*)this->data + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            new (&pItems[i]) T();
    }

    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = (T*)this->data + auiStart;
        while (auiCount--)
        {
            pItems->~T();
            ++pItems;
        }
    }
};

// src: PC_PDB_2019 0x140ef5860
template <>
bool BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    typedef BGSInstancedQuestObjective T;
    bool bResult = true;
    if (!aiNewSize)
    {
        if (this->data)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else if (aiNewSize > this->capacity)
    {
        if (!this->capacity)
            bResult = FUN_141b10ff0(this, aiNewSize, sizeof(T));
        else
            bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
        if (bResult)
            ConstructItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140ef5860

// @f4 0x140ef5b40
namespace f4m_140ef5b40 {
// A node of a hash-map bucket chain: the link to the next item, the key, and
// the value stored under it.
struct MapItem
{
    MapItem* next;      // 0x00
    unsigned int key;   // 0x08
    unsigned char val;  // 0x0C
};

// Stores a key and its value into an item the map has already allocated.
void FUN_140ef5b40(MapItem* unusedThis, MapItem* item, unsigned int key, unsigned char val)
{
    item->key = key;
    item->val = val;
}
}   // namespace f4m_140ef5b40

// @f4 0x140ef5b50
namespace f4m_140ef5b50 {
class Actor;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
    bool operator==(const BSUntypedPointerHandle& rhs) const {
        return handle == rhs.handle;
    }
};

template <class T, class Base>
class BSPointerHandle : public Base {
};

template <class T>
class BSTOptional {
public:
    union {
        int align;
        char buffer[sizeof(T)];
    } AlignedBuffer;
    bool hasValue;

    bool operator==(const T& arValue) const {
        return hasValue && (*reinterpret_cast<const T*>(AlignedBuffer.buffer) == arValue);
    }

    bool SetValueIfDifferent(const T& arValue);
};

template <>
bool BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >::SetValueIfDifferent(
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arValue) {
    bool changed = !(*this == arValue);
    if (changed) {
        if (hasValue) {
            *reinterpret_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(AlignedBuffer.buffer) = arValue;
        } else {
            new (AlignedBuffer.buffer) BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(arValue);
            hasValue = true;
        }
    }
    return changed;
}
}   // namespace f4m_140ef5b50

// @f4 0x140ef5c50
namespace f4m_140ef5c50 {
class PlayerCharacter;

// src: RTTI (slot 226 of PlayerCharacter's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140ef5c50(PlayerCharacter* object)
{
}
}   // namespace f4m_140ef5c50

// @f4 0x140ef5c60
namespace f4m_140ef5c60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
};


void FUN_140ef5c60(Object* apArg1)
{
    apArg1->vf142();
}
}   // namespace f4m_140ef5c60

// @f4 0x140ef5c70
namespace f4m_140ef5c70 {
class PlayerCharacter;

bool FUN_140ef5c70(const PlayerCharacter*)
{
    return false;
}
}   // namespace f4m_140ef5c70

// @f4 0x140ef5c80
namespace f4m_140ef5c80 {
struct Object_140ef5c80
{
    void FUN_140ef5c80();

    uint8_t unk00[0x394];
    uint32_t flags; // 0x394
};

// Sets flag 0x1000000.
void Object_140ef5c80::FUN_140ef5c80()
{
    flags |= 0x1000000;
}
}   // namespace f4m_140ef5c80

// @f4 0x140ef5c90
namespace f4m_140ef5c90 {
// Current time in milliseconds.
extern uint64_t DAT_145b5b6d8;

struct NiPoint2
{
    float x;
    float y;
};

struct EaseOutInterpolator
{
};

struct GetCurrentPositionFunctor
{
};

struct PointInterpolator
{
    EaseOutInterpolator interpolate;    // 00
    GetCurrentPositionFunctor current;  // 01
    NiPoint2 start;                     // 04
    NiPoint2 finish;                    // 0C
    float duration;                     // 14
    float startTime;                    // 18
    bool finished;                      // 1C

    void FUN_140ef5c90(EaseOutInterpolator& interpolator, GetCurrentPositionFunctor& positionFunctor, NiPoint2 from, NiPoint2 to, float milliseconds, float startPercent);
};

void PointInterpolator::FUN_140ef5c90(EaseOutInterpolator&, GetCurrentPositionFunctor&, NiPoint2 from, NiPoint2 to, float milliseconds, float startPercent)
{
    start = from;
    finish = to;
    float now = static_cast<float>(DAT_145b5b6d8);
    finished = false;
    startTime = now - milliseconds * startPercent;
    duration = milliseconds;
}
}   // namespace f4m_140ef5c90

// @f4 0x140ef5ce0
namespace f4m_140ef5ce0 {
class NiPoint2 {
public:
    float x;
    float y;
};

class EaseOutInterpolator;
class GetCurrentPositionFunctor;
extern uint64_t DAT_145b5b6d8;

template <class T, class Interpolator, class PositionFunctor>
class BSTInterpolator {
public:
    void StartInterpolation(T startValue, T endValue, float duration, float startFraction);

private:
    char precedingFields[4];
    T start;
    T end;
    float interpolationDuration;
    float interpolationStartTime;
    bool finished;
};

// src: PC_PDB_2019 0x140ef5ce0
template <>
void BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor>::StartInterpolation(
    NiPoint2 startValue, NiPoint2 endValue, float duration, float startFraction) {
    start = startValue;
    end = endValue;
    const float currentTime = static_cast<float>(DAT_145b5b6d8);
    interpolationStartTime = currentTime - duration * startFraction;
    interpolationDuration = duration;
    finished = false;
}
}   // namespace f4m_140ef5ce0

// @f4 0x140ef5d20
namespace f4m_140ef5d20 {
void FUN_140efbe80();

void FUN_140ef5d20(void)
{
    FUN_140efbe80();
    return;
}
}   // namespace f4m_140ef5d20

// @f4 0x140ef5d30
namespace f4m_140ef5d30 {
struct Obj0ef5 {
    char unk0[0x108];
    const char* str;
};

int __fastcall fn_140ef5d30(Obj0ef5* a, Obj0ef5* b, bool caseInsensitive) {
    const char* sb = b->str ? b->str : "";
    const char* sa = a->str ? a->str : "";
    if (sb) {
        if (caseInsensitive) {
            return _stricmp(sa, sb);
        }
        return strcmp(sa, sb);
    }
    return a->str != 0;
}
}   // namespace f4m_140ef5d30

// @f4 0x140ef5da0
namespace f4m_140ef5da0 {
class NamedObject_140ef5da0
{
public:
    int FUN_140ef5da0(const char* other, bool ignoreCase);

    char pad00[0x108];
    const char* name;       // 0x108
};

int NamedObject_140ef5da0::FUN_140ef5da0(const char* other, bool ignoreCase)
{
    const char* mine = name ? name : "";
    if (other)
    {
        if (ignoreCase)
            return _stricmp(mine, other);
        return strcmp(mine, other);
    }
    return name != 0;
}
}   // namespace f4m_140ef5da0

// @f4 0x140ef5e00
namespace f4m_140ef5e00 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140ef2fb0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140ef5e00(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ef5e00(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140ef2fb0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ef5e00

// @f4 0x140ef5fa0
namespace f4m_140ef5fa0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140ef3010(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140ef5fa0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ef5fa0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140ef3010(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ef5fa0
