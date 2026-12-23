// src/f4staging/f4blk_141cd0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141cd2540
namespace f4m_141cd2540 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141cd2540(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141cd2540(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141cd2540

// @f4 0x141cd25a0
namespace f4m_141cd25a0 {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool FUN_141cd25a0(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::FUN_141cd25a0(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141cd25a0

// @f4 0x141cd2660
namespace f4m_141cd2660 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* FUN_141cd2660(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::FUN_141cd2660(ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (candidate->next == 0)
                entry = candidate;
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141cd2660

// @f4 0x141cd26c0
namespace f4m_141cd26c0 {
extern char DAT_146098e18;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cd26c0() const;
};

const void* BGSProcedureRangeExecState::FUN_141cd26c0() const
{
    return &DAT_146098e18;
}
}   // namespace f4m_141cd26c0

// @f4 0x141cd26d0
namespace f4m_141cd26d0 {
extern "C" uint64_t FUN_141cd26d0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141cd26d0

// @f4 0x141cd26f0
namespace f4m_141cd26f0 {
extern "C" uint64_t FUN_141cd26f0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141cd26f0

// @f4 0x141cd2710
namespace f4m_141cd2710 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141cd2710(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141cd2710

// @f4 0x141cd2720
namespace f4m_141cd2720 {
extern unsigned char DAT_146098ee0[];
extern void* DAT_146098e30;
void* FUN_141ccfbe0(void*);

void FUN_141cd2720()
{
    if (DAT_146098e30 == 0)
    {
        DAT_146098e30 = FUN_141ccfbe0(DAT_146098ee0);
    }
}
}   // namespace f4m_141cd2720

// @f4 0x141cd2750
namespace f4m_141cd2750 {
extern void* DAT_146098e28;
extern unsigned char DAT_146098e40[];
extern unsigned char DAT_146098e48[];
extern uint32_t DAT_146098ed8;

uint32_t FUN_140d0c4f0();
void FUN_141b13df0(void*, uint32_t, uint32_t);

void FUN_141cd2750()
{
    if (DAT_146098e28 == 0) {
        DAT_146098e28 = DAT_146098e40;
        FUN_141b13df0(DAT_146098e48, FUN_140d0c4f0(), 0x40000);
        DAT_146098e28 = DAT_146098e40;
        DAT_146098ed8 = 0;
    }
}
}   // namespace f4m_141cd2750

// @f4 0x141cd27b0
namespace f4m_141cd27b0 {
extern void* DAT_146098e38;
extern unsigned char DAT_146098f30[];
extern unsigned char DAT_146098f38[];
extern uint32_t DAT_146098fc8;

uint32_t FUN_140d0c4f0();
void FUN_141b13df0(void*, uint32_t, uint32_t);

void FUN_141cd27b0()
{
    if (DAT_146098e38 == 0) {
        DAT_146098e38 = DAT_146098f30;
        FUN_141b13df0(DAT_146098f38, FUN_140d0c4f0(), 0x10000);
        DAT_146098e38 = DAT_146098f30;
        DAT_146098fc8 = 0;
    }
}
}   // namespace f4m_141cd27b0

// @f4 0x141cd2810
namespace f4m_141cd2810 {
extern unsigned char DAT_146098ee0[];
extern void* DAT_146098e30;
void* FUN_141ccfbe0(void*);

void FUN_141cd2810()
{
    if (DAT_146098e30 == 0)
    {
        DAT_146098e30 = FUN_141ccfbe0(DAT_146098ee0);
    }
}
}   // namespace f4m_141cd2810

// @f4 0x141cd2840
namespace f4m_141cd2840 {
extern void* DAT_146098e28;
extern unsigned char DAT_146098e40[];
extern unsigned char DAT_146098e48[];
extern uint32_t DAT_146098ed8;

uint32_t FUN_140d0c4f0();
void FUN_141b13df0(void*, uint32_t, uint32_t);

void FUN_141cd2840()
{
    if (DAT_146098e28 == 0) {
        DAT_146098e28 = DAT_146098e40;
        FUN_141b13df0(DAT_146098e48, FUN_140d0c4f0(), 0x40000);
        DAT_146098e28 = DAT_146098e40;
        DAT_146098ed8 = 0;
    }
}
}   // namespace f4m_141cd2840

// @f4 0x141cd28a0
namespace f4m_141cd28a0 {
extern void* DAT_146098e38;
extern unsigned char DAT_146098f30[];
extern unsigned char DAT_146098f38[];
extern uint32_t DAT_146098fc8;

uint32_t FUN_140d0c4f0();
void FUN_141b13df0(void*, uint32_t, uint32_t);

void FUN_141cd28a0()
{
    if (DAT_146098e38 == 0) {
        DAT_146098e38 = DAT_146098f30;
        FUN_141b13df0(DAT_146098f38, FUN_140d0c4f0(), 0x10000);
        DAT_146098e38 = DAT_146098f30;
        DAT_146098fc8 = 0;
    }
}
}   // namespace f4m_141cd28a0

// @f4 0x141cd2900
namespace f4m_141cd2900 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141cd2900(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141cd2900(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 104);
}
}   // namespace f4m_141cd2900

// @f4 0x141cd2940
namespace f4m_141cd2940 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141cd2940(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141cd2940(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 40);
}
}   // namespace f4m_141cd2940

// @f4 0x141cd29d0
namespace f4m_141cd29d0 {
extern void* DAT_146098e30;
void FUN_141cd0180(void*);

void FUN_141cd29d0()
{
    if (DAT_146098e30 != 0)
    {
        FUN_141cd0180(DAT_146098e30);
        DAT_146098e30 = 0;
    }
}
}   // namespace f4m_141cd29d0

// @f4 0x141cd2a00
namespace f4m_141cd2a00 {
extern "C" {
    void FUN_141b13f30(void* arg1);
}

extern "C" {
    extern uint64_t DAT_146098e28;
}

void FUN_141cd2a00()
{
    uint64_t val = DAT_146098e28;

    if (val != 0)
    {
        FUN_141b13f30((void*)((uint8_t*)val + 8));
        DAT_146098e28 = 0;
    }
}
}   // namespace f4m_141cd2a00

// @f4 0x141cd2a30
namespace f4m_141cd2a30 {
extern "C" {
    void FUN_141b13f30(void* arg1);
}

extern "C" {
    extern uint64_t DAT_146098e38;
}

void FUN_141cd2a30()
{
    uint64_t val = DAT_146098e38;

    if (val != 0)
    {
        FUN_141b13f30((void*)((uint8_t*)val + 8));
        DAT_146098e38 = 0;
    }
}
}   // namespace f4m_141cd2a30

// @f4 0x141cd2a60
namespace f4m_141cd2a60 {
extern void* DAT_146098e30;
void FUN_141cd0180(void*);

void FUN_141cd2a60()
{
    if (DAT_146098e30 != 0)
    {
        FUN_141cd0180(DAT_146098e30);
        DAT_146098e30 = 0;
    }
}
}   // namespace f4m_141cd2a60

// @f4 0x141cd2a90
namespace f4m_141cd2a90 {
extern "C" {
    void FUN_141b13f30(void* arg1);
}

extern "C" {
    extern uint64_t DAT_146098e28;
}

void FUN_141cd2a90()
{
    uint64_t val = DAT_146098e28;

    if (val != 0)
    {
        FUN_141b13f30((void*)((uint8_t*)val + 8));
        DAT_146098e28 = 0;
    }
}
}   // namespace f4m_141cd2a90

// @f4 0x141cd2ac0
namespace f4m_141cd2ac0 {
extern "C" {
    void FUN_141b13f30(void* arg1);
}

extern "C" {
    extern uint64_t DAT_146098e38;
}

void FUN_141cd2ac0()
{
    uint64_t val = DAT_146098e38;

    if (val != 0)
    {
        FUN_141b13f30((void*)((uint8_t*)val + 8));
        DAT_146098e38 = 0;
    }
}
}   // namespace f4m_141cd2ac0

// @f4 0x141cd2af0
namespace f4m_141cd2af0 {
// Does nothing (an empty override or callback).
void FUN_141cd2af0()
{
}
}   // namespace f4m_141cd2af0

// @f4 0x141cd2b00
namespace f4m_141cd2b00 {
void* FUN_141cd2b00(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141cd2b00

// @f4 0x141cd2b10
namespace f4m_141cd2b10 {
struct Obj { char m_pad[1]; };
Obj* FUN_141cd2b10(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace f4m_141cd2b10

// @f4 0x141cd2b20
namespace f4m_141cd2b20 {
void* FUN_141cd2b20(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141cd2b20

// @f4 0x141cd2b30
namespace f4m_141cd2b30 {
struct Obj { char m_pad[1]; };
Obj* FUN_141cd2b30(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace f4m_141cd2b30

// @f4 0x141cd2b40
namespace f4m_141cd2b40 {
struct Obj { char m_pad[1]; };
Obj* FUN_141cd2b40(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace f4m_141cd2b40

// @f4 0x141cd2b50
namespace f4m_141cd2b50 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141cd2b50(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141cd2b50

// @f4 0x141cd2b60
namespace f4m_141cd2b60 {
// src: reasoned; a 5-byte entry
struct Entry_141cd2b60 {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

struct Table_141cd2b60 {
    char unk0000[0x3062];
    Entry_141cd2b60 entries[1];  // 3062
};

// src: reasoned; the first byte of entry i. Name unknown.
unsigned char FUN_141cd2b60(const Table_141cd2b60* table, unsigned int i)
{
    return table->entries[i].a;
}
}   // namespace f4m_141cd2b60

// @f4 0x141cd2b70
namespace f4m_141cd2b70 {
// Returns the pointer it was given unchanged.
void* FUN_141cd2b70(void* p)
{
    return p;
}
}   // namespace f4m_141cd2b70

// @f4 0x141cd2b80
namespace f4m_141cd2b80 {
extern char DAT_146098ee0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cd2b80() const;
};

const void* BGSProcedureRangeExecState::FUN_141cd2b80() const
{
    return &DAT_146098ee0;
}
}   // namespace f4m_141cd2b80

// @f4 0x141cd2b90
namespace f4m_141cd2b90 {
extern char DAT_146098e40;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cd2b90() const;
};

const void* BGSProcedureRangeExecState::FUN_141cd2b90() const
{
    return &DAT_146098e40;
}
}   // namespace f4m_141cd2b90

// @f4 0x141cd2ba0
namespace f4m_141cd2ba0 {
extern char DAT_146098f30;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cd2ba0() const;
};

const void* BGSProcedureRangeExecState::FUN_141cd2ba0() const
{
    return &DAT_146098f30;
}
}   // namespace f4m_141cd2ba0

// @f4 0x141cd2bb0
namespace f4m_141cd2bb0 {
// movzx eax, byte ptr [rcx + 0x169]. // src: reasoned name

unsigned char FUN_141cd2bb0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x169);
}
}   // namespace f4m_141cd2bb0

// @f4 0x141cd2bc0
namespace f4m_141cd2bc0 {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void* FUN_141cd2bc0(Obj* self) { return self->m_value; }
}   // namespace f4m_141cd2bc0

// @f4 0x141cd2bd0
namespace f4m_141cd2bd0 {
struct Obj { char m_pad[1]; };
Obj* FUN_141cd2bd0(Obj* self) { return (Obj*)((char*)self + 0xac); }
}   // namespace f4m_141cd2bd0

// @f4 0x141cd2be0
namespace f4m_141cd2be0 {
struct Object_141cd2be0
{
    bool FUN_141cd2be0() const;

    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Compares the field with zero.
bool Object_141cd2be0::FUN_141cd2be0() const
{
    return value == 0;
}
}   // namespace f4m_141cd2be0

// @f4 0x141cd2bf0
namespace f4m_141cd2bf0 {
// FUN_141cd2bf0: whether the 32-bit value at +0xC4 is zero.
// src: reasoned (name unknown)
struct Object_141cd2bf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t unkC0;  // C0
    uint32_t value;  // C4

    bool FUN_141cd2bf0();
};

bool Object_141cd2bf0::FUN_141cd2bf0()
{
    return value == 0;
}
}   // namespace f4m_141cd2bf0

// @f4 0x141cd2c00
namespace f4m_141cd2c00 {
// The table indexed here has five bytes per element.  src: reasoned name
struct FiveByteEntry {
    uint8_t bytes[5];
};

// The object holding the table at +0x3063.  src: reasoned name
struct TableOwner {
    char pad00[0x3063];
    FiveByteEntry entries[1];  // +0x3063
};

// Returns the first byte of the indexed table entry.  src: reasoned name
uint8_t FUN_141cd2c00(TableOwner* self, uint32_t index)
{
    return (&self->entries[0])[index].bytes[0];
}
}   // namespace f4m_141cd2c00

// @f4 0x141cd2c10
namespace f4m_141cd2c10 {
// src: reasoned name; reads the object's byte-valued state flag.
unsigned int GetObjectByteStateFlag(void* object)
{
    return *(static_cast<unsigned char*>(object) + 0x3a6f);
}
}   // namespace f4m_141cd2c10

// @f4 0x141cd2c20
namespace f4m_141cd2c20 {
extern void* DAT_146098e30;

void* FUN_141cd2c20()
{
    return DAT_146098e30;
}
}   // namespace f4m_141cd2c20

// @f4 0x141cd2c30
namespace f4m_141cd2c30 {
extern void* DAT_146098e28;

void* FUN_141cd2c30()
{
    return DAT_146098e28;
}
}   // namespace f4m_141cd2c30

// @f4 0x141cd2c40
namespace f4m_141cd2c40 {
extern void* DAT_146098e38;

void* FUN_141cd2c40()
{
    return DAT_146098e38;
}
}   // namespace f4m_141cd2c40

// @f4 0x141cd2c50
namespace f4m_141cd2c50 {
extern void* DAT_146098e30;

void* FUN_141cd2c50()
{
    return DAT_146098e30;
}
}   // namespace f4m_141cd2c50

// @f4 0x141cd2c60
namespace f4m_141cd2c60 {
extern void* DAT_146098e28;

void* FUN_141cd2c60()
{
    return DAT_146098e28;
}
}   // namespace f4m_141cd2c60

// @f4 0x141cd2c70
namespace f4m_141cd2c70 {
extern void* DAT_146098e38;

void* FUN_141cd2c70()
{
    return DAT_146098e38;
}
}   // namespace f4m_141cd2c70

// @f4 0x141cd2c80
namespace f4m_141cd2c80 {
extern char DAT_146098e30;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cd2c80() const;
};

const void* BGSProcedureRangeExecState::FUN_141cd2c80() const
{
    return &DAT_146098e30;
}
}   // namespace f4m_141cd2c80

// @f4 0x141cd2c90
namespace f4m_141cd2c90 {
extern char DAT_146098e28;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cd2c90() const;
};

const void* BGSProcedureRangeExecState::FUN_141cd2c90() const
{
    return &DAT_146098e28;
}
}   // namespace f4m_141cd2c90

// @f4 0x141cd2ca0
namespace f4m_141cd2ca0 {
extern char DAT_146098e38;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cd2ca0() const;
};

const void* BGSProcedureRangeExecState::FUN_141cd2ca0() const
{
    return &DAT_146098e38;
}
}   // namespace f4m_141cd2ca0

// @f4 0x141cd2cb0
namespace f4m_141cd2cb0 {
void* FUN_141cd2cb0(void* value)
{
    return value;
}
}   // namespace f4m_141cd2cb0

// @f4 0x141cd2cc0
namespace f4m_141cd2cc0 {
void* FUN_141cd2cc0(void* value)
{
    return value;
}
}   // namespace f4m_141cd2cc0

// @f4 0x141cd2cd0
namespace f4m_141cd2cd0 {
struct Object_141cd2cd0
{
    void* FUN_141cd2cd0(uint32_t index) const;

    uint8_t unk00[0x2060];
    void* items[1]; // 0x2060
};

// Returns the item at the index.
void* Object_141cd2cd0::FUN_141cd2cd0(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_141cd2cd0

// @f4 0x141cd2ce0
namespace f4m_141cd2ce0 {
// Returns its argument unchanged.
void* FUN_141cd2ce0(void* object)
{
    return object;
}
}   // namespace f4m_141cd2ce0

// @f4 0x141cd2cf0
namespace f4m_141cd2cf0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_141cd2cf0(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141cd2cf0

// @f4 0x141cd2d00
namespace f4m_141cd2d00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_141cd2d00(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141cd2d00

// @f4 0x141cd2d10
namespace f4m_141cd2d10 {
struct Obj {
    char m_pad[0x3a68];
    int m_value;
};

int FUN_141cd2d10(Obj* self) { return self->m_value; }
}   // namespace f4m_141cd2d10

// @f4 0x141cd2d20
namespace f4m_141cd2d20 {
extern char DAT_14384e788;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cd2d20() const;
};

const void* BGSProcedureRangeExecState::FUN_141cd2d20() const
{
    return &DAT_14384e788;
}
}   // namespace f4m_141cd2d20

// @f4 0x141cd2d30
namespace f4m_141cd2d30 {
// movzx eax, byte ptr [rcx + 0x11f]. // src: reasoned name

unsigned char FUN_141cd2d30(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x11f);
}
}   // namespace f4m_141cd2d30

// @f4 0x141cd2d40
namespace f4m_141cd2d40 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_141cd2d40(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cd2d40

// @f4 0x141cd2d50
namespace f4m_141cd2d50 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_141cd2d50(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cd2d50

// @f4 0x141cd2d60
namespace f4m_141cd2d60 {
struct FlagBits
{
    uint8_t low;
    uint8_t high;
    uint8_t unknown002[3];
};

struct FlagTable
{
    uint8_t unknown000[0x3060];
    FlagBits entries[1];
};

uint8_t FUN_141cd2d60(FlagTable* object, uint32_t index)
{
    return object->entries[index].high | object->entries[index].low;
}
}   // namespace f4m_141cd2d60

// @f4 0x141cd2d80
namespace f4m_141cd2d80 {
struct Obj { char m_pad[1]; };
Obj* FUN_141cd2d80(Obj* self) { return (Obj*)((char*)self + 0x1c0); }
}   // namespace f4m_141cd2d80

// @f4 0x141cd2d90
namespace f4m_141cd2d90 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_141cd3080(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141cd2d90(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_141cd3080(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141cd2d90

// @f4 0x141cd2ec0
namespace f4m_141cd2ec0 {
uint64_t FUN_141cd1b70(uint64_t, uint64_t);

extern uint64_t DAT_146098e38;

uint64_t FUN_141cd2ec0(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x3a70);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint64_t value601 = DAT_146098e38;
        const uint64_t callResult671 = FUN_141cd1b70(value601, value131);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        result = callResult671;
    } else {
        const uint64_t value861 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x3a70) = value861;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value971;
        result = value971;
    }
    return result;
}
}   // namespace f4m_141cd2ec0

// @f4 0x141cd2f40
namespace f4m_141cd2f40 {
extern "C" unsigned __int64 DAT_146098e28;
extern "C" void* FUN_141cd0b80(unsigned __int64 a1, int a2);

// Page of a subgroup arena; its allocation holds 0x400 bytes of objects.
struct SubGroupPage // src: PDB 1.10.155
{
    char objects[0x400];
    SubGroupPage* pNext;
};

// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>
struct SubGroupArena // src: PDB 1.10.155
{
    char pad0[8];
    SubGroupPage** ppTail;
    SubGroupPage* pCurr;
    SubGroupPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    int Size;
};

// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::Reserve // src: PDB 1.10.155
char* FUN_141cd2f40(SubGroupArena* arena)
{
    SubGroupPage* pCurr = arena->pCurr;
    if (pCurr == nullptr || (SubGroupPage**)arena->pCurrAddPos == &pCurr->pNext)
    {
        SubGroupPage* pAvail = arena->pAvail;
        if (pAvail != nullptr)
        {
            arena->pAvail = pAvail->pNext;
        }
        else
        {
            pAvail = (SubGroupPage*)FUN_141cd0b80(DAT_146098e28, 0x408);
        }
        if (pAvail != nullptr)
        {
            pAvail->pNext = nullptr;
            *arena->ppTail = pAvail;
            arena->ppTail = &pAvail->pNext;
        }
        bool wasEmpty = arena->pCurrHeadPos == nullptr;
        arena->pCurr = pAvail;
        arena->pCurrAddPos = (char*)pAvail;
        if (wasEmpty)
        {
            arena->pCurrHeadPos = (char*)pAvail;
        }
    }
    char* result = arena->pCurrAddPos;
    ++arena->Size;
    arena->pCurrAddPos = result + 0x40;
    return result;
}
}   // namespace f4m_141cd2f40

// @f4 0x141cd2fd0
namespace f4m_141cd2fd0 {
// src: PC_PDB_2019 0x141cd2fd0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::Reserve

extern "C" void* FUN_141cd0c10(void* container, unsigned int size);
extern "C" void* DAT_146098e38;

struct Page
{
    char  data[0x3a70];
    void* next;   // +0x3a70
};

struct Arena
{
    void*          pHead;     // +0x00
    void**         ppTail;    // +0x08
    Page*          pCurr;     // +0x10
    Page*          pAvail;    // +0x18
    Page*          field20;   // +0x20
    Page*          field28;   // +0x28
    unsigned int   Size;      // +0x30
    char           pad[20];   // +0x34
};

void* FUN_141cd2fd0(Arena* self)
{
    Page* curr = self->pCurr;

    if (!curr || (char*)self->field20 == (char*)curr + 0x3a70)
    {
        Page* avail = self->pAvail;

        if (avail)
            self->pAvail = (Page*)avail->next;
        else
            avail = (Page*)FUN_141cd0c10((void*)DAT_146098e38, 0x3a78);

        if (avail)
        {
            avail->next = 0;
            *self->ppTail = avail;
            self->ppTail = &avail->next;
        }

        self->pCurr = avail;
        self->field20 = avail;
        if (!self->field28)
            self->field28 = avail;
    }

    Page* result = self->field20;
    ++self->Size;
    self->field20 = (Page*)((char*)result + 0x3a70);
    return result;
}
}   // namespace f4m_141cd2fd0
