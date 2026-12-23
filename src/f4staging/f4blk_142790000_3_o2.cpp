// src/f4staging/f4blk_142790000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142793030
namespace f4m_142793030 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14278fa80(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142793030(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14278fa80(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142793030

// @f4 0x1427930b0
namespace f4m_1427930b0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14278fb40(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427930b0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14278fb40(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427930b0

// @f4 0x142793130
namespace f4m_142793130 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    Object4* m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int, void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_142793130(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            FUN_1400431d0(tmp, 0x400, "Argument %u on instruction %s must be %s", apArg1->m8->m0->m0, apArg1->m8->m8->m8, apArg1->m8->m10);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_142793130

// @f4 0x1427931f0
namespace f4m_1427931f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    int m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int, int, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_1427931f0(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            FUN_1400431d0(tmp, 0x400, "Failed to read argument %u on instruction %u (%s)", apArg1->m8->m0->m0, apArg1->m8->m8->m0, apArg1->m8->m10->m8);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_1427931f0

// @f4 0x1427932b0
namespace f4m_1427932b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_1427932b0(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            FUN_1400431d0(tmp, 0x400, "Opcode too new for file version: 0x%Xh", apArg1->m8->m0->m0);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_1427932b0

// @f4 0x142793360
namespace f4m_142793360 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14278f9b0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142793360(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14278f9b0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142793360

// @f4 0x1427933e0
namespace f4m_1427933e0 {
extern "C" void FUN_141b41d40(void* string, const char* text);
extern "C" void* FUN_141b41e70(void* string, const char* text);
extern "C" void* FUN_141b41ed0(void* destination, const void* source);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_142936bcc(void* function);

extern "C" char DAT_142c4bb83[];
extern "C" uint8_t DAT_142b57d10[];

// An interned fixed string.  src: reasoned name
struct BSFixedString
{
    const void* m_pData;  // 0x00
};

extern "C" BSFixedString DAT_1458d4170;
extern "C" uint32_t DAT_1458d4178;

// The opcode description.  src: reasoned name
struct OpcodeInfo
{
    uint8_t m_auGap00[8];
    uint8_t** m_pField08;   // 0x08
    BSFixedString m_kStr10; // 0x10
};

// src: reasoned name — returns the opcode name, formatting it on first use.
void FUN_1427933e0(OpcodeInfo* info, BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }

    if (info->m_kStr10.m_pData == DAT_1458d4170.m_pData)
    {
        char buffer[0x400];
        FUN_1400431d0(buffer, 0x400, "Unknown opcode: 0x%Xh", **info->m_pField08);
        FUN_141b41e70(&info->m_kStr10, buffer);
    }

    FUN_141b41ed0(out, &info->m_kStr10);
}
}   // namespace f4m_1427933e0

// @f4 0x142793490
namespace f4m_142793490 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14278fe20(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142793490(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14278fe20(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142793490

// @f4 0x142793510
namespace f4m_142793510 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int, int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_142793510(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            FUN_1400431d0(tmp, 0x400, "Function call has %u parameters, and we only support up to %d", apArg1->m8->m0->m0, 0x1ff);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_142793510

// @f4 0x1427935c0
namespace f4m_1427935c0 {
struct HashEntry_1427935c0
{
    uint64_t value;     // 00
    HashEntry_1427935c0* next;    // 08
};

struct HashTable_1427935c0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1427935c0* FUN_1427935c0(HashTable_1427935c0* table, HashEntry_1427935c0* entries)
{
    HashEntry_1427935c0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1427935c0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1427935c0

// @f4 0x142793610
namespace f4m_142793610 {
extern "C" uint64_t FUN_142793610(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142793610

// @f4 0x142793630
namespace f4m_142793630 {
extern "C" uint64_t FUN_142793630(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142793630

// @f4 0x142793650
namespace f4m_142793650 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_142793650(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_142793650

// @f4 0x142793660
namespace f4m_142793660 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_142793660(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_142793660

// @f4 0x142793680
namespace f4m_142793680 {
// Does nothing (an empty override or callback).
void FUN_142793680()
{
}
}   // namespace f4m_142793680

// @f4 0x142793690
namespace f4m_142793690 {
// Does nothing (an empty override or callback).
void FUN_142793690()
{
}
}   // namespace f4m_142793690

// @f4 0x1427936a0
namespace f4m_1427936a0 {
struct Reader_1427936a0 {
    const uint64_t* words;  // 00
    uint64_t shift;         // 08
};

// The next count bits at the reader's position (spanning into the following word when needed).
uint64_t FUN_1427936a0(const Reader_1427936a0* reader, uint64_t count)
{
    const uint64_t* words = reader->words;
    uint64_t shift = reader->shift;
    uint64_t value = words[0] >> shift;
    if (shift + count > 0x40) {
        value += words[1] << static_cast<uint8_t>(0x40 - shift);
    }
    return value & ((static_cast<uint64_t>(1) << count) - 1);
}
}   // namespace f4m_1427936a0

// @f4 0x1427936e0
namespace f4m_1427936e0 {
struct BitWriter_1427936e0
{
    uint64_t* words;  
    uint64_t bitPos;  
};

void FUN_1427936e0(BitWriter_1427936e0* writer, uint64_t value, uint64_t bitCount)
{
    uint64_t mask = (1ULL << bitCount) - 1;
    value &= mask;
    uint64_t* words = writer->words;
    uint64_t shift = writer->bitPos;
    words[0] = (words[0] & ~(mask << shift)) | (value << shift);
    if (writer->bitPos + bitCount > 64)
    {
        uint64_t remaining = 64 - writer->bitPos;
        writer->words[1] = (writer->words[1] & ~(mask >> remaining)) | (value >> remaining);
    }
}
}   // namespace f4m_1427936e0

// @f4 0x142793810
namespace f4m_142793810 {
// FUN_142793810: grows a scatter table with 32-bit keys and values: the capacity doubles (8 when it was 0), a new entry
// block comes from the table's scrap allocator (FUN_141b13f70, 16-byte aligned), every new entry's chain link is
// cleared, each used entry of the old block is hashed (FUN_141b107a0) and inserted again (FUN_142793990), and the old
// block goes back to the allocator (FUN_141b14580). The table (BSTScatterTable in CommonLibF4 BSTHashMap.h), its
// entries and the allocator are private stand-ins with field names in own words until include/ has them.

class ScrapAllocator
{
public:
    void* FUN_141b13f70(uint64_t size, uint32_t alignment);
    void FUN_141b14580(void* block);
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry
{
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

class ScatterTable
{
public:
    void FUN_142793810();
    void FUN_142793990(ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t unknown010[0x8];
    ScrapAllocator* allocator;
    ScatterEntry* entries;
};

void ScatterTable::FUN_142793810()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    ScatterEntry* newEntries =
        static_cast<ScatterEntry*>(allocator->FUN_141b13f70(newCapacity * sizeof(ScatterEntry), 0x10));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        ScatterEntry* entry = newEntries;
        for (uint32_t count = newCapacity; count; --count)
        {
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries)
    {
        ScatterEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->next)
            {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_142793990(entries, hash, entry);
            }
            ++entry;
        }
        allocator->FUN_141b14580(oldEntries);
    }
}
}   // namespace f4m_142793810

// @f4 0x1427938e0
namespace f4m_1427938e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1427938e0
{
    explicit ScopedMemoryContext_1427938e0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1427938e0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1424e98b0(void* array, uint32_t count) throw();

struct Holder_1427938e0
{
    char pad00[0x20];
    char first[0x20];       // 0x20
    char second[0x20];      // 0x40

    void FUN_1427938e0(uint32_t count);
};

void Holder_1427938e0::FUN_1427938e0(uint32_t count)
{
    ScopedMemoryContext_1427938e0 scope(0x15);
    FUN_1424e98b0(first, count);
    FUN_1424e98b0(second, count);
}
}   // namespace f4m_1427938e0

// @f4 0x142793990
namespace f4m_142793990 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_142793990(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_142793990

// @f4 0x142793b20
namespace f4m_142793b20 {
struct FormIdEntry
{
    uint32_t id;
    uint32_t value;
    FormIdEntry* next;
};

struct FormIdSet;

void FUN_141b107a0(uint32_t* hash, uint32_t id, uint32_t seed);
bool FUN_142790ec0(FormIdSet* set, FormIdEntry* buckets, uint32_t hash,
                   const uint32_t& id, const uint32_t& value, bool* inserted);
void FUN_142793810(FormIdSet* set);

struct FormIdSet
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormIdEntry* chainEnd;
    void* allocator;
    FormIdEntry* buckets;

    void FUN_142793b20(const uint32_t& id, const uint32_t& value);
};

void FormIdSet::FUN_142793b20(const uint32_t& id, const uint32_t& value)
{
    uint32_t hashOutput;
    FUN_141b107a0(&hashOutput, id, 0);
    uint32_t hash = hashOutput;
    bool inserted;
    while (!FUN_142790ec0(this, buckets, hash, id, value, &inserted))
        FUN_142793810(this);
}
}   // namespace f4m_142793b20

// @f4 0x142793bc0
namespace f4m_142793bc0 {
// FUN_142793bc0: applies a_value to both halves at +0x60 and +0x80 with the thread's context value
// set to 0x15.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ValueHalf
{
    void FUN_1424e98b0(uint32_t a_value);
};

struct ValuePair
{
    void FUN_142793bc0(uint32_t a_value);

    unsigned char pad00[0x60];
    ValueHalf first;
    unsigned char pad61[0x1f];
    ValueHalf second;
};

void ValuePair::FUN_142793bc0(uint32_t a_value)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x15;
    first.FUN_1424e98b0(a_value);
    second.FUN_1424e98b0(a_value);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_142793bc0

// @f4 0x142793f90
namespace f4m_142793f90 {
void** FUN_142793f90(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace f4m_142793f90
