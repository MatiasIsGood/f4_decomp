// src/f4staging/f4blk_140580000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>

// @f4 0x140585050
namespace f4m_140585050 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140585050(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140585050

// @f4 0x1405850b0
namespace f4m_1405850b0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1405850b0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405850b0

// @f4 0x1405854d0
namespace f4m_1405854d0 {
struct SpellItem;  // SpellItem

// BSTArray<SpellItem*, BSTArrayHeapAllocator>
struct SpellItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SpellItemPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(SpellItem*));
}
}   // namespace f4m_1405854d0

// @f4 0x140585500
namespace f4m_140585500 {
struct TESFaction;  // TESFaction

// BSTArray<TESFaction*, BSTArrayHeapAllocator>
struct TESFactionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFactionPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESFaction*));
}
}   // namespace f4m_140585500

// @f4 0x140585530
namespace f4m_140585530 {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESPackagePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESPackage*));
}
}   // namespace f4m_140585530

// @f4 0x140585560
namespace f4m_140585560 {
// Does nothing (an empty override or callback).
void FUN_140585560()
{
}
}   // namespace f4m_140585560

// @f4 0x140585570
namespace f4m_140585570 {
// Does nothing (an empty override or callback).
void FUN_140585570()
{
}
}   // namespace f4m_140585570

// @f4 0x140585580
namespace f4m_140585580 {
// Does nothing (an empty override or callback).
void FUN_140585580()
{
}
}   // namespace f4m_140585580

// @f4 0x140585590
namespace f4m_140585590 {
// Does nothing (an empty override or callback).
void FUN_140585590()
{
}
}   // namespace f4m_140585590

// @f4 0x1405855a0
namespace f4m_1405855a0 {
// Does nothing (an empty override or callback).
void FUN_1405855a0()
{
}
}   // namespace f4m_1405855a0

// @f4 0x1405855b0
namespace f4m_1405855b0 {
// Does nothing (an empty override or callback).
void FUN_1405855b0()
{
}
}   // namespace f4m_1405855b0

// @f4 0x1405855c0
namespace f4m_1405855c0 {
// Does nothing (an empty override or callback).
void FUN_1405855c0()
{
}
}   // namespace f4m_1405855c0

// @f4 0x1405855d0
namespace f4m_1405855d0 {
// Does nothing (an empty override or callback).
void FUN_1405855d0()
{
}
}   // namespace f4m_1405855d0

// @f4 0x1405855e0
namespace f4m_1405855e0 {
// Does nothing (an empty override or callback).
void FUN_1405855e0()
{
}
}   // namespace f4m_1405855e0

// @f4 0x1405855f0
namespace f4m_1405855f0 {
// Does nothing (an empty override or callback).
void FUN_1405855f0()
{
}
}   // namespace f4m_1405855f0

// @f4 0x140585600
namespace f4m_140585600 {
// Does nothing (an empty override or callback).
void FUN_140585600()
{
}
}   // namespace f4m_140585600

// @f4 0x140585610
namespace f4m_140585610 {
// Does nothing (an empty override or callback).
void FUN_140585610()
{
}
}   // namespace f4m_140585610

// @f4 0x140585620
namespace f4m_140585620 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals0(uint16_t* fields) {
    if (fields[16] == 0x0) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585620

// @f4 0x140585630
namespace f4m_140585630 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x30 for type 4, else -1.
struct FUN_140585630_Value
{
    int32_t FUN_140585630() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

int32_t FUN_140585630_Value::FUN_140585630() const
{
    return type == 4 ? value : -1;
}
}   // namespace f4m_140585630

// @f4 0x140585640
namespace f4m_140585640 {
// addr: 0x140585640
// src: reasoned name

struct Node140585640 {
    char pad[0x20];
    uint16_t field20;
    char pad2[0xe];
    int32_t field30;
};

bool FUN_140585640(Node140585640* node)
{
    if (node->field20 != 4) return false;
    switch (node->field30) { case -1: return false; default: break; }
    if (node->field30 >= 0) return false;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return true;
}
}   // namespace f4m_140585640

// @f4 0x140585660
namespace f4m_140585660 {
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short m_type;
    char m_pad_0x22[0x6];
    void* m_value;
};

void* FUN_140585660(Obj* self) { return self->m_type == 4 ? self->m_value : 0; }
}   // namespace f4m_140585660

// @f4 0x140585670
namespace f4m_140585670 {
struct Node_140585670
{
    char pad00[0x20];
    uint16_t type;          // 0x20
    char pad22[6];
    char payload[8];        // 0x28

    void* FUN_140585670();
};

void* Node_140585670::FUN_140585670()
{
    if (type == 4)
        return payload;
    return 0;
}
}   // namespace f4m_140585670

// @f4 0x140585680
namespace f4m_140585680 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals4(uint16_t* fields) {
    if (fields[16] == 0x4) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585680

// @f4 0x140585690
namespace f4m_140585690 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x30 for type 3, else -1.
struct FUN_140585690_Value
{
    int32_t FUN_140585690() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

int32_t FUN_140585690_Value::FUN_140585690() const
{
    return type == 3 ? value : -1;
}
}   // namespace f4m_140585690

// @f4 0x1405856a0
namespace f4m_1405856a0 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals1(uint16_t* fields) {
    if (fields[16] == 0x1) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405856a0

// @f4 0x1405856b0
namespace f4m_1405856b0 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x28 for type 3, else -1.
struct FUN_1405856b0_Value
{
    int32_t FUN_1405856b0() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[6];
    int32_t  value; // 0x28
};

int32_t FUN_1405856b0_Value::FUN_1405856b0() const
{
    return type == 3 ? value : -1;
}
}   // namespace f4m_1405856b0

// @f4 0x1405856c0
namespace f4m_1405856c0 {
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short m_type;
    char m_pad_0x22[0xe];
    void* m_value;
};

void* FUN_1405856c0(Obj* self) { return self->m_type == 2 ? self->m_value : 0; }
}   // namespace f4m_1405856c0

// @f4 0x1405856d0
namespace f4m_1405856d0 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals2(uint16_t* fields) {
    if (fields[16] == 0x2) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405856d0

// @f4 0x1405856e0
namespace f4m_1405856e0 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals2_1405856e0(uint16_t* fields) {
    if (fields[16] == 0x2) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405856e0

// @f4 0x1405856f0
namespace f4m_1405856f0 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals3(uint16_t* fields) {
    if (fields[16] == 0x3) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405856f0

// @f4 0x140585700
namespace f4m_140585700 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals3_140585700(uint16_t* fields) {
    if (fields[16] == 0x3) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585700

// @f4 0x140585710
namespace f4m_140585710 {
// Returns the object itself.
void* FUN_140585710(void* self) { return self; }
}   // namespace f4m_140585710

// @f4 0x140585720
namespace f4m_140585720 {
// Returns the object itself.
void* FUN_140585720(void* self) { return self; }
}   // namespace f4m_140585720

// @f4 0x140585730
namespace f4m_140585730 {
// Returns the object itself.
void* FUN_140585730(void* self) { return self; }
}   // namespace f4m_140585730

// @f4 0x140585740
namespace f4m_140585740 {
// Returns the object itself.
void* FUN_140585740(void* self) { return self; }
}   // namespace f4m_140585740

// @f4 0x140585750
namespace f4m_140585750 {
// Returns the object itself.
void* FUN_140585750(void* self) { return self; }
}   // namespace f4m_140585750

// @f4 0x140585760
namespace f4m_140585760 {
// Returns the object itself.
void* FUN_140585760(void* self) { return self; }
}   // namespace f4m_140585760

// @f4 0x140585770
namespace f4m_140585770 {
// Returns the object itself.
void* FUN_140585770(void* self) { return self; }
}   // namespace f4m_140585770

// @f4 0x140585780
namespace f4m_140585780 {
// Returns the object itself.
void* FUN_140585780(void* self) { return self; }
}   // namespace f4m_140585780

// @f4 0x140585790
namespace f4m_140585790 {
// Returns the object itself.
void* FUN_140585790(void* self) { return self; }
}   // namespace f4m_140585790

// @f4 0x1405857a0
namespace f4m_1405857a0 {
// Returns the object itself.
void* FUN_1405857a0(void* self) { return self; }
}   // namespace f4m_1405857a0

// @f4 0x1405857b0
namespace f4m_1405857b0 {
// Returns the object itself.
void* FUN_1405857b0(void* self) { return self; }
}   // namespace f4m_1405857b0

// @f4 0x1405857c0
namespace f4m_1405857c0 {
// Returns the object itself.
void* FUN_1405857c0(void* self) { return self; }
}   // namespace f4m_1405857c0

// @f4 0x1405857d0
namespace f4m_1405857d0 {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0

struct HashEntry_1405857d0
{
    unsigned long long key;
    unsigned long long value;
    HashEntry_1405857d0* next;
};

struct HashMap_1405857d0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry_1405857d0* eolPtr;
    unsigned long long unk20;
    HashEntry_1405857d0* entries;

    HashEntry_1405857d0* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry_1405857d0* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry_1405857d0* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry_1405857d0* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap_1405857d0 DAT_1437142e0;

unsigned long long FUN_1405857d0(unsigned long long key)
{
    unsigned long long value = 0;
    DAT_1437142e0.GetAt(key, value);
    return value;
}
}   // namespace f4m_1405857d0

// @f4 0x140585830
namespace f4m_140585830 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals7(uint16_t* fields) {
    if (fields[16] == 0x7) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585830

// @f4 0x140585840
namespace f4m_140585840 {
// Reasoned: whether the value (0x30, only for kind 3 at 0x20) is the unset marker 0x7fffffff.
struct FUN_140585840_Object
{
    bool FUN_140585840() const;
    int32_t GetValue() const { return kind == 3 ? value : -1; }

    uint8_t  unk00[0x20];
    uint16_t kind;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

bool FUN_140585840_Object::FUN_140585840() const
{
    return GetValue() == 0x7fffffff;
}
}   // namespace f4m_140585840

// @f4 0x140585870
namespace f4m_140585870 {
extern void* DAT_1437143a8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143a8.
void* FUN_140585870()
{
    return &DAT_1437143a8;
}
}   // namespace f4m_140585870

// @f4 0x140585880
namespace f4m_140585880 {
extern void* DAT_1437143ac;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143ac.
void* FUN_140585880()
{
    return &DAT_1437143ac;
}
}   // namespace f4m_140585880

// @f4 0x140585890
namespace f4m_140585890 {
extern void* DAT_1437143b4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b4.
void* FUN_140585890()
{
    return &DAT_1437143b4;
}
}   // namespace f4m_140585890

// @f4 0x1405858a0
namespace f4m_1405858a0 {
extern void* DAT_1437143b8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b8.
void* FUN_1405858a0()
{
    return &DAT_1437143b8;
}
}   // namespace f4m_1405858a0

// @f4 0x1405858b0
namespace f4m_1405858b0 {
extern void* DAT_1437143bc;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143bc.
void* FUN_1405858b0()
{
    return &DAT_1437143bc;
}
}   // namespace f4m_1405858b0

// @f4 0x1405858c0
namespace f4m_1405858c0 {
extern void* DAT_1437143cc;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143cc.
void* FUN_1405858c0()
{
    return &DAT_1437143cc;
}
}   // namespace f4m_1405858c0

// @f4 0x1405858d0
namespace f4m_1405858d0 {
extern void* DAT_1437143c0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c0.
void* FUN_1405858d0()
{
    return &DAT_1437143c0;
}
}   // namespace f4m_1405858d0

// @f4 0x1405858e0
namespace f4m_1405858e0 {
extern void* DAT_1437143c4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c4.
void* FUN_1405858e0()
{
    return &DAT_1437143c4;
}
}   // namespace f4m_1405858e0

// @f4 0x1405858f0
namespace f4m_1405858f0 {
extern void* DAT_1437143c8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c8.
void* FUN_1405858f0()
{
    return &DAT_1437143c8;
}
}   // namespace f4m_1405858f0

// @f4 0x140585900
namespace f4m_140585900 {
extern void* DAT_1437143d4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143d4.
void* FUN_140585900()
{
    return &DAT_1437143d4;
}
}   // namespace f4m_140585900

// @f4 0x140585910
namespace f4m_140585910 {
extern void* DAT_1437143b0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b0.
void* FUN_140585910()
{
    return &DAT_1437143b0;
}
}   // namespace f4m_140585910

// @f4 0x140585920
namespace f4m_140585920 {
extern void* DAT_1437143d0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143d0.
void* FUN_140585920()
{
    return &DAT_1437143d0;
}
}   // namespace f4m_140585920

// @f4 0x140585930
namespace f4m_140585930 {
class BSFixedString;
class BGSRefAlias;
extern const BSFixedString DAT_1459da838;

// src: RTTI identifies BGSRefAlias at FUN_140585930. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSRefAlias_QType(const BGSRefAlias*)
{
    return DAT_1459da838;
}
}   // namespace f4m_140585930

// @f4 0x140585940
namespace f4m_140585940 {
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short m_type;
    char m_pad_0x22[0x6];
    void* m_value;
};

void* FUN_140585940(Obj* self) { return self->m_type == 6 ? self->m_value : 0; }
}   // namespace f4m_140585940

// @f4 0x140585950
namespace f4m_140585950 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals6(uint16_t* fields) {
    if (fields[16] == 0x6) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585950

// @f4 0x140585960
namespace f4m_140585960 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals6_140585960(uint16_t* fields) {
    if (fields[16] == 0x6) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585960

// @f4 0x140585970
namespace f4m_140585970 {
struct Object_140585970
{
    uint32_t FUN_140585970() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 14; // 0x1C
    uint32_t flag : 1;    // bit 14
};

// Returns flag bit 14.
uint32_t Object_140585970::FUN_140585970() const
{
    return flag;
}
}   // namespace f4m_140585970

// @f4 0x140585980
namespace f4m_140585980 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140585980(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585980

// @f4 0x140585990
namespace f4m_140585990 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140585990(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585990

// @f4 0x1405859a0
namespace f4m_1405859a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405859a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859a0

// @f4 0x1405859b0
namespace f4m_1405859b0 {
struct EmbeddedState;
struct StateOwner {
    const void* methods;
    unsigned char state;

    EmbeddedState* FUN_1405859b0();
};

EmbeddedState* StateOwner::FUN_1405859b0()
{
    return reinterpret_cast<EmbeddedState*>(&state);
}
}   // namespace f4m_1405859b0

// @f4 0x1405859c0
namespace f4m_1405859c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405859c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859c0

// @f4 0x1405859d0
namespace f4m_1405859d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405859d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859d0

// @f4 0x1405859e0
namespace f4m_1405859e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405859e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859e0

// @f4 0x1405859f0
namespace f4m_1405859f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405859f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859f0

// @f4 0x140585a00
namespace f4m_140585a00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140585a00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585a00

// @f4 0x140585a10
namespace f4m_140585a10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140585a10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585a10

// @f4 0x140585a20
namespace f4m_140585a20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140585a20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585a20

// @f4 0x140585a30
namespace f4m_140585a30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140585a30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585a30

// @f4 0x140585a40
namespace f4m_140585a40 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585a40
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585a40* next;
};

struct Table_FUN_140585a40
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585a40* entries;

	void FUN_140586c10(Entry_FUN_140585a40* a_entries, uintptr_t a_index, Entry_FUN_140585a40* a_entry);
	void FUN_140585a40();
};

void Table_FUN_140585a40::FUN_140585a40()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585a40* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585a40* block = (Entry_FUN_140585a40*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585a40), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585a40* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_140586c10(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585a40

// @f4 0x140585b50
namespace f4m_140585b50 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585b50
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585b50* next;
};

struct Table_FUN_140585b50
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585b50* entries;

	void FUN_140586d60(Entry_FUN_140585b50* a_entries, uintptr_t a_index, Entry_FUN_140585b50* a_entry);
	void FUN_140585b50();
};

void Table_FUN_140585b50::FUN_140585b50()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585b50* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585b50* block = (Entry_FUN_140585b50*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585b50), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585b50* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_140586d60(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585b50

// @f4 0x140585c60
namespace f4m_140585c60 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585c60
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585c60* next;
};

struct Table_FUN_140585c60
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585c60* entries;

	void FUN_140586eb0(Entry_FUN_140585c60* a_entries, uintptr_t a_index, Entry_FUN_140585c60* a_entry);
	void FUN_140585c60();
};

void Table_FUN_140585c60::FUN_140585c60()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585c60* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585c60* block = (Entry_FUN_140585c60*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585c60), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585c60* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_140586eb0(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585c60

// @f4 0x140585d70
namespace f4m_140585d70 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585d70
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585d70* next;
};

struct Table_FUN_140585d70
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585d70* entries;

	void FUN_140587000(Entry_FUN_140585d70* a_entries, uintptr_t a_index, Entry_FUN_140585d70* a_entry);
	void FUN_140585d70();
};

void Table_FUN_140585d70::FUN_140585d70()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585d70* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585d70* block = (Entry_FUN_140585d70*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585d70), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585d70* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_140587000(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585d70

// @f4 0x140585e80
namespace f4m_140585e80 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585e80
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585e80* next;
};

struct Table_FUN_140585e80
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585e80* entries;

	void FUN_140587150(Entry_FUN_140585e80* a_entries, uintptr_t a_index, Entry_FUN_140585e80* a_entry);
	void FUN_140585e80();
};

void Table_FUN_140585e80::FUN_140585e80()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585e80* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585e80* block = (Entry_FUN_140585e80*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585e80), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585e80* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_140587150(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585e80

// @f4 0x140585f90
namespace f4m_140585f90 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585f90
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585f90* next;
};

struct Table_FUN_140585f90
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585f90* entries;

	void FUN_1405872a0(Entry_FUN_140585f90* a_entries, uintptr_t a_index, Entry_FUN_140585f90* a_entry);
	void FUN_140585f90();
};

void Table_FUN_140585f90::FUN_140585f90()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585f90* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585f90* block = (Entry_FUN_140585f90*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585f90), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585f90* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_1405872a0(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585f90
