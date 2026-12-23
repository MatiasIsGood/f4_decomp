// src/f4staging/f4blk_140310000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14031a000
namespace f4m_14031a000 {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* items;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

class ByteArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool FUN_14031a000(ByteArray* array, uint32_t position, const uint8_t* value)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = FUN_141b10e10(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, 1);
    if (inserted)
    {
        uint8_t* slot = static_cast<uint8_t*>(array->items) + position;
        if (slot)
            *slot = *value;
    }
    return inserted;
}
}   // namespace f4m_14031a000

// @f4 0x14031a070
namespace f4m_14031a070 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t FUN_14031a070(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 1);
    return callResult1;
}
}   // namespace f4m_14031a070

// @f4 0x14031a0b0
namespace f4m_14031a0b0 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFurniture_EntryPointDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(TESFurniture::EntryPointData) */);
}
}   // namespace f4m_14031a0b0

// @f4 0x14031a0e0
namespace f4m_14031a0e0 {
void FUN_14031a0e0()
{
}
}   // namespace f4m_14031a0e0

// @f4 0x14031a0f0
namespace f4m_14031a0f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_14031a0f0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14031a0f0

// @f4 0x14031a100
namespace f4m_14031a100 {
void* FUN_14031a100(void* object)
{
    return static_cast<char*>(object) + 0x160;
}
}   // namespace f4m_14031a100

// @f4 0x14031a110
namespace f4m_14031a110 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    long long unka08;
    long long unka10;
    long long unka18;
    long long unka20;
    long long unka28;
    unsigned int unka30;
};

unsigned int FUN_14031a110(C* self)
{
    return self->unka30;
}
}   // namespace f4m_14031a110

// @f4 0x14031a120
namespace f4m_14031a120 {
// The part's value at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    void* value;
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    void* FUN_14031a120() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_14031a120() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_14031a120

// @f4 0x14031a130
namespace f4m_14031a130 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_14031a130(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_14031a130

// @f4 0x14031a140
namespace f4m_14031a140 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    float value;
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    float FUN_14031a140() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_14031a140() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_14031a140

// @f4 0x14031a160
namespace f4m_14031a160 {
struct Obj {
    char m_pad_0x0[0x17c];
    unsigned m_value;
};

unsigned FUN_14031a160(Obj* self) { return (self->m_value >> 28) & 1; }
}   // namespace f4m_14031a160

// @f4 0x14031a170
namespace f4m_14031a170 {
// Reasoned: the top bit of the flag byte at 0xdfc.
struct FUN_14031a170_Object
{
    uint8_t FUN_14031a170() const;

    uint8_t unk000[0xdfc];
    uint8_t unkLow : 7; // 0xdfc
    uint8_t top : 1;    // bit 7
};

uint8_t FUN_14031a170_Object::FUN_14031a170() const
{
    return top;
}
}   // namespace f4m_14031a170

// @f4 0x14031a180
namespace f4m_14031a180 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int FUN_14031a180(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14031a180

// @f4 0x14031a190
namespace f4m_14031a190 {
// Returns the pointer it is given, unchanged.
void* FUN_14031a190(void* object)
{
    return object;
}
}   // namespace f4m_14031a190

// @f4 0x14031a1a0
namespace f4m_14031a1a0 {
// Returns the object itself.
void* FUN_14031a1a0(void* self) { return self; }
}   // namespace f4m_14031a1a0

// @f4 0x14031a1b0
namespace f4m_14031a1b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_14031a1b0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14031a1b0

// @f4 0x14031a1c0
namespace f4m_14031a1c0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt17FBy1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[383]) & 0x1;
}
}   // namespace f4m_14031a1c0

// @f4 0x14031a1d0
namespace f4m_14031a1d0 {
// movzx eax, byte ptr [rcx + 0xc5]. // src: reasoned name

unsigned char FUN_14031a1d0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xc5);
}
}   // namespace f4m_14031a1d0

// @f4 0x14031a1e0
namespace f4m_14031a1e0 {
// movzx eax, byte ptr [rcx + 0xc2]. // src: reasoned name

unsigned char FUN_14031a1e0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xc2);
}
}   // namespace f4m_14031a1e0

// @f4 0x14031a1f0
namespace f4m_14031a1f0 {
// src: reasoned name

extern unsigned char DAT_1436e3418[];

void* FUN_14031a1f0()
{
    return DAT_1436e3418;
}
}   // namespace f4m_14031a1f0

// @f4 0x14031a200
namespace f4m_14031a200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14031a200(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14031a200

// @f4 0x14031a210
namespace f4m_14031a210 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14031a210(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14031a210

// @f4 0x14031a220
namespace f4m_14031a220 {
int32_t FUN_14031a220(const void* self)
{
    return *reinterpret_cast<const int8_t*>(static_cast<const unsigned char*>(self) + 0x178);
}
}   // namespace f4m_14031a220

// @f4 0x14031a230
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14031a230 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_14031a490(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14031a230(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_14031a490(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14031a230
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14031a340
namespace f4m_14031a340 {
void FUN_14031a340(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14031a340

// @f4 0x14031a3a0
namespace f4m_14031a3a0 {
struct UnkTable_14031a3a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14031a3a0
{
    uint64_t unk00;
    UnkTable_14031a3a0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1403178f0(UnkTable_14031a3a0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14031a3a0(UnkOwner_14031a3a0* owner, uint64_t* key)
{
    UnkTable_14031a3a0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1403178f0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14031a3a0

// @f4 0x14031a3f0
namespace f4m_14031a3f0 {
uintptr_t FUN_1403178f0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14031a3f0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1403178f0(self, a, b, c, scratch);
}
}   // namespace f4m_14031a3f0

// @f4 0x14031a410
namespace f4m_14031a410 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_1403178f0(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14031a410(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_1403178f0(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14031a410

// @f4 0x14031a490
namespace f4m_14031a490 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140319ba0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14031a490(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140319ba0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14031a490

// @f4 0x14031a5e0
namespace f4m_14031a5e0 {
struct HashMap_14031a5e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140318420(HashMap_14031a5e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14031a230(HashMap_14031a5e0* map);

void FUN_14031a5e0(HashMap_14031a5e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140318420(map, map->entries, keyHash, key, value, &result))
        FUN_14031a230(map);
}
}   // namespace f4m_14031a5e0

// @f4 0x14031a7b0
namespace f4m_14031a7b0 {
// addr: 0x14031a7b0
// src: RTTI (TESGrass constructor)

extern void FUN_140324310(void* object);
extern void FUN_14015fd20(void* model);
extern void* DAT_142c77488[];
extern void* DAT_142c77898[];

struct TESGrass_14031a7b0
{
    void* vtableTESBoundObject;         // 00
    uint8_t unk08[0x1a - 0x08];         // 08
    uint8_t formType;                   // 1a
    uint8_t unk1b[0x68 - 0x1b];         // 1b
    void* vtableTESModel;               // 68
    uint8_t unk70[0x98 - 0x70];         // 70
    uint8_t density;                    // 98
    uint8_t minSlopeDegrees;            // 99
    uint8_t maxSlopeDegrees;            // 9a
    uint8_t pad9b;                      // 9b
    uint16_t distanceFromWaterLevel;    // 9c
    uint16_t pad9e;                     // 9e
    uint32_t underwater;                // a0
    float positionRange;                // a4
    float heightRange;                  // a8
    float colorRange;                   // ac
    float wavePeriod;                   // b0
    uint8_t flags;                      // b4
};

TESGrass_14031a7b0* FUN_14031a7b0(TESGrass_14031a7b0* self)
{
    FUN_140324310(self);
    FUN_14015fd20(&self->vtableTESModel);
    self->vtableTESBoundObject = DAT_142c77488;
    self->vtableTESModel = DAT_142c77898;
    self->formType = 0x27;
    self->density = 30;
    self->minSlopeDegrees = 0;
    self->maxSlopeDegrees = 90;
    self->distanceFromWaterLevel = 0;
    self->underwater = 0;
    self->positionRange = 32.0f;
    self->heightRange = 0.2f;
    self->colorRange = 0.5f;
    self->wavePeriod = 10.0f;
    self->flags = 0;
    return self;
}
}   // namespace f4m_14031a7b0

// @f4 0x14031a850
namespace f4m_14031a850 {
extern "C" void* DAT_142c77488;
extern "C" void* DAT_142c77898;
extern "C" void FUN_14015fd60(void* self);
extern "C" void FUN_140324400(void* self);

extern "C" void FUN_14031a850(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c77488;
    *reinterpret_cast<void**>(p + 0x68) = &DAT_142c77898;
    FUN_14015fd60(p + 0x68);
    FUN_140324400(p);
}
}   // namespace f4m_14031a850

// @f4 0x14031a890
namespace f4m_14031a890 {
// Sets the density when it is at most 100; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetDensity (src: CommonLibF4 TESBoundObjects.h, slot 68).
class TESGrass
{
public:
    bool FUN_14031a890(uint8_t density);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::FUN_14031a890(uint8_t density)
{
    if (density <= 100)
    {
        data.density = density;
        return true;
    }
    return false;
}
}   // namespace f4m_14031a890

// @f4 0x14031a8b0
namespace f4m_14031a8b0 {
// Sets the minimum slope when it is at most 90 degrees and not above the maximum; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetMinSlopeDegrees (src: CommonLibF4 TESBoundObjects.h, slot 6A).
class TESGrass
{
public:
    bool FUN_14031a8b0(uint8_t degrees);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::FUN_14031a8b0(uint8_t degrees)
{
    if (degrees > 90 || degrees > data.maxSlopeDegrees)
        return false;
    data.minSlopeDegrees = degrees;
    return true;
}
}   // namespace f4m_14031a8b0

// @f4 0x14031a8d0
namespace f4m_14031a8d0 {
// Sets the maximum slope when it is at most 90 degrees and not below the minimum; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetMaxSlopeDegrees (src: CommonLibF4 TESBoundObjects.h, slot 6C).
class TESGrass
{
public:
    bool FUN_14031a8d0(uint8_t degrees);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::FUN_14031a8d0(uint8_t degrees)
{
    if (degrees > 90 || degrees < data.minSlopeDegrees)
        return false;
    data.maxSlopeDegrees = degrees;
    return true;
}
}   // namespace f4m_14031a8d0

// @f4 0x14031a8f0
namespace f4m_14031a8f0 {
// Sets the grass's position range when it lies in 0..512 (a NaN fails the test); returns whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-in until include/ has the type; the ranges are fields of the GRAS record's DATA as the modding
// community documents them (UESP, xEdit).
// src: RTTI (TESGrass)
class TESGrass
{
public:
    virtual ~TESGrass();
    bool FUN_14031a8f0(float range);

    unsigned char unknown008[0x9C];
    float positionRange;
    float heightRange;
    float colorRange;
};

bool TESGrass::FUN_14031a8f0(float range)
{
    if (!(range >= 0.0f) || range > 512.0f)
        return false;
    positionRange = range;
    return true;
}
}   // namespace f4m_14031a8f0

// @f4 0x14031a920
namespace f4m_14031a920 {
// Sets the grass's height range when it lies in 0..1 (a NaN fails the test); returns whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-in until include/ has the type; the ranges are fields of the GRAS record's DATA as the modding
// community documents them (UESP, xEdit).
// src: RTTI (TESGrass)
class TESGrass
{
public:
    virtual ~TESGrass();
    bool FUN_14031a920(float range);

    unsigned char unknown008[0x9C];
    float positionRange;
    float heightRange;
    float colorRange;
};

bool TESGrass::FUN_14031a920(float range)
{
    if (!(range >= 0.0f) || range > 1.0f)
        return false;
    heightRange = range;
    return true;
}
}   // namespace f4m_14031a920

// @f4 0x14031a950
namespace f4m_14031a950 {
// Sets the grass's color range when it lies in 0..1 (a NaN fails the test); returns whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-in until include/ has the type; the ranges are fields of the GRAS record's DATA as the modding
// community documents them (UESP, xEdit).
// src: RTTI (TESGrass)
class TESGrass
{
public:
    virtual ~TESGrass();
    bool FUN_14031a950(float range);

    unsigned char unknown008[0x9C];
    float positionRange;
    float heightRange;
    float colorRange;
};

bool TESGrass::FUN_14031a950(float range)
{
    if (!(range >= 0.0f) || range > 1.0f)
        return false;
    colorRange = range;
    return true;
}
}   // namespace f4m_14031a950

// @f4 0x14031a980
namespace f4m_14031a980 {
// Sets the wave period when it is positive; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetWavePeriod (src: CommonLibF4 TESBoundObjects.h, slot 7A).
class TESGrass
{
public:
    bool FUN_14031a980(float period);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::FUN_14031a980(float period)
{
    if (period > 0.0f)
    {
        data.wavePeriod = period;
        return true;
    }
    return false;
}
}   // namespace f4m_14031a980

// @f4 0x14031a9a0
namespace f4m_14031a9a0 {
// Sets a grass form's data to its defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h.
struct GRASS_DATA
{
    int8_t density;
    int8_t minSlopeDegrees;
    int8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass)
class TESGrass
{
public:
    void FUN_14031a9a0();

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

void TESGrass::FUN_14031a9a0()
{
    data.density = 30;
    data.minSlopeDegrees = 0;
    data.distanceFromWaterLevel = 0;
    data.underwater = 0;
    data.flags = 0;
    data.maxSlopeDegrees = 90;
    data.positionRange = 32.0f;
    data.heightRange = 0.2f;
    data.colorRange = 0.5f;
    data.wavePeriod = 10.0f;
}
}   // namespace f4m_14031a9a0

// @f4 0x14031aa00
namespace f4m_14031aa00 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x20 - 0x08];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

struct GrassData
{
    uint64_t m_values[4];
};

class TESGrass : public TESBoundObject, public TESModel
{
public:
    bool Load(TESFile* file);

    GrassData m_data;   // 98
};

// src: RTTI (TESGrass vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESGrass::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x27)
        return false;
    memset(&m_data, 0, sizeof(m_data));
    FUN_140154520(file);
    FUN_140153d70(false);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_DATA:
            FUN_1401523a0(file, &m_data, sizeof(m_data));
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->FUN_1401600f0(file);
            break;
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_14031aa00

// @f4 0x14031ad40
namespace f4m_14031ad40 {
class TESForm;
class TESGrass;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESGrass, 39>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(39, this);
}
}   // namespace f4m_14031ad40

// @f4 0x14031adb0
namespace f4m_14031adb0 {
class TESForm;
class TESGrass;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory()
{
    FUN_140151c30(39);
    FUN_140151af0(this);
}
}   // namespace f4m_14031adb0

// @f4 0x14031ae08
namespace f4m_14031ae08 {
struct TESGrassPrimaryBase_14031ae08 {
    virtual ~TESGrassPrimaryBase_14031ae08();
    char pad[0x60];
};

struct TESGrassSecondaryBase_14031ae08 {
    virtual ~TESGrassSecondaryBase_14031ae08();
};

class TESGrass : public TESGrassPrimaryBase_14031ae08, public TESGrassSecondaryBase_14031ae08 {
public:
    // src: RTTI 0x14031ae08
    virtual ~TESGrass();
};


template <class T>
void InstantiateVtable_14031ae08() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14031ae08<TESGrass>();
}   // namespace f4m_14031ae08

// @f4 0x14031ae20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031ae20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESGrass;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESGrass, 39>* FUN_14031ae20(ConcreteFormFactory<TESGrass, 39>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031ae20
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031ae90
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031ae90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESGrass;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESGrass, 39>* FUN_14031ae90(ConcreteFormFactory<TESGrass, 39>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031ae90
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031af00
namespace f4m_14031af00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// TESGrass (src: RTTI)
struct TESGrass {
    const void* const* vtable;
    char unknown08[0x60];
    const void* const* vtableTESModel;
};

// src: RTTI vtable ??_7TESGrass@@6B@
extern const void* const DAT_142c77488[];
// src: RTTI vtable ??_7TESGrass@@6BTESModel@@@
extern const void* const DAT_142c77898[];
void FUN_14015fd60(void* object);
void FUN_140324400(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESGrass vtable)
TESGrass* TESGrass_ScalarDeletingDestructor(TESGrass* object, uint32_t flags)
{
    object->vtable = DAT_142c77488;
    object->vtableTESModel = DAT_142c77898;
    FUN_14015fd60(&object->vtableTESModel);
    FUN_140324400(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14031af00

// @f4 0x14031af80
namespace f4m_14031af80 {
class MemoryManager;
class TESGrass;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESGrass* FUN_14031a7b0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESGrass, static_cast<ENUM_FORM_ID>(39)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESGrass* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESGrass* ConcreteFormFactory<TESGrass, static_cast<ENUM_FORM_ID>(39)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xb8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14031a7b0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14031af80

// @f4 0x14031afd0
namespace f4m_14031afd0 {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float FUN_14031afd0(Obj* self) { return self->m_value; }
}   // namespace f4m_14031afd0

// @f4 0x14031afe0
namespace f4m_14031afe0 {
// movzx eax, byte ptr [rcx + 0x98]. // src: reasoned name

unsigned char FUN_14031afe0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x98);
}
}   // namespace f4m_14031afe0

// @f4 0x14031aff0
namespace f4m_14031aff0 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt9C(const uint16_t* fields) {
    return fields[78];
}
}   // namespace f4m_14031aff0
