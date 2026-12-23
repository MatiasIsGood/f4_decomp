// src/f4staging/f4blk_140c10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140c1c000
namespace f4m_140c1c000 {
struct HashMap_140c1c000
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140c150a0(HashMap_140c1c000* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_140c1c000(HashMap_140c1c000* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140c150a0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c1c000

// @f4 0x140c1c050
namespace f4m_140c1c050 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t FUN_141b42a90(void* data);
void* FUN_141b42900(void* data);
void FUN_141b0cae0(void* source, void* data, uint32_t count);

void FUN_140c1c050(ObjectData* object, void* source)
{
    uint32_t count = FUN_141b42a90(&object->unknown018);
    void* data = FUN_141b42900(&object->unknown018);
    FUN_141b0cae0(source, data, count);
}
}   // namespace f4m_140c1c050

// @f4 0x140c1c0a0
namespace f4m_140c1c0a0 {
struct FixedString
{
    const char* entry;
};

struct NamedResource
{
    uint8_t resourceState[0x18];
    FixedString name;
};

struct StaticString
{
    const char* text;
};

struct JsonValue
{
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

const char* FUN_141b42900(const FixedString* name);
JsonValue* FUN_141489c30(JsonValue* value, const StaticString& text);
void FUN_14148aae0(JsonValue* destination, JsonValue* replacement);

void FUN_140c1c0a0(const NamedResource* resource, JsonValue* destination)
{
    StaticString text = { FUN_141b42900(&resource->name) };
    JsonValue replacement;
    FUN_14148aae0(destination, FUN_141489c30(&replacement, text));
}
}   // namespace f4m_140c1c0a0

// @f4 0x140c1c100
namespace f4m_140c1c100 {
// The engine's generic Pipboy value object (0x28 bytes): 64-bit payload at 0,
// flag word at 8, and three operands at 0x10/0x18/0x20.
// src: RTTI (class keys and vtable).
class PipboyValue {
public:
    PipboyValue(const PipboyValue& other);
    ~PipboyValue();

    uint64_t payload;
    uint32_t flags;
    uint32_t flagsHigh;
    void* operand10;
    void* operand18;
    void* operand20;
};

// PipboyPrimitiveValue<int> stores its primitive payload at 0x18.
struct PipboyPrimitiveValueInt {
    unsigned char pad[0x18];
    int value;
};

// Builds a PipboyValue from an integer value (out-of-line engine routine).
PipboyValue FUN_141489c60(int value);

// Copy-assigns a PipboyValue by value (out-of-line engine routine).
PipboyValue& FUN_14148aae0(PipboyValue* self, PipboyValue other);

// src: RTTI, ?$PipboyPrimitiveValue@H virtual function slot 2.
PipboyValue* FUN_140c1c100(PipboyPrimitiveValueInt* self, PipboyValue* other)
{
    return &FUN_14148aae0(other, FUN_141489c60(self->value));
}
}   // namespace f4m_140c1c100

// @f4 0x140c1c150
namespace f4m_140c1c150 {
struct Object;
struct Localm38;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
};

struct Localm38
{
	char pad00[0x30];
};

unsigned __int64 FUN_141489c90(void*, unsigned int);
void FUN_14148aae0(unsigned __int64, unsigned __int64);

void FUN_140c1c150(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = FUN_141489c90(&kLocalm38, apThis->u18);
	FUN_14148aae0(auiArg1, r0);
}
}   // namespace f4m_140c1c150

// @f4 0x140c1c1a0
namespace f4m_140c1c1a0 {
// Initialises the value record.  src: reasoned name
extern "C" void* FUN_141489cc0(void* aOut, double aValue);

// Moves the record into the destination.  src: reasoned name
extern "C" void FUN_14148aae0(void* aDest, void* aValue);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x18];
    float m_f18;  // 0x18
};

// The value record.  src: reasoned name
struct Value
{
    char m_auData[0x28];
};

// Builds a value from the owner's float and moves it to the destination.
// src: reasoned name
void FUN_140c1c1a0(Self* self, void* a2)
{
    Value local;
    Value* value = (Value*)FUN_141489cc0(&local, self->m_f18);
    FUN_14148aae0(a2, value);
}
}   // namespace f4m_140c1c1a0

// @f4 0x140c1c1d0
namespace f4m_140c1c1d0 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t FUN_141b42a90(void* data);
void* FUN_141b42900(void* data);
void FUN_141b0cae0(void* source, void* data, uint32_t count);

void FUN_140c1c1d0(ObjectData* object, void* source)
{
    uint32_t count = FUN_141b42a90(&object->unknown018);
    void* data = FUN_141b42900(&object->unknown018);
    FUN_141b0cae0(source, data, count);
}
}   // namespace f4m_140c1c1d0

// @f4 0x140c1c220
namespace f4m_140c1c220 {
// ?$PipboyPrimitiveValue@VBSFixedStringCS@@, virtual slot 2.  src: RTTI.

struct BSFixedStringCS {
    void* data;          // 0x00
    uint32_t flags;      // 0x08
    uint32_t gap0c;      // 0x0c
    void* gap10;         // 0x10
    void* gap18;         // 0x18
    void* gap20;         // 0x20
};

struct PipboyPrimitiveValueString {
    uint8_t gap00[0x18];
    BSFixedStringCS value;  // 0x18
};

extern "C" void* FUN_141b42900(void* obj);
extern "C" BSFixedStringCS* FUN_141489c30(BSFixedStringCS* dst, void** src);
extern "C" BSFixedStringCS* FUN_14148aae0(BSFixedStringCS* a, BSFixedStringCS* b);

void FUN_140c1c220(PipboyPrimitiveValueString* self, BSFixedStringCS* out)
{
    void* raw = FUN_141b42900(&self->value);
    BSFixedStringCS tmp;
    FUN_14148aae0(out, FUN_141489c30(&tmp, &raw));
}
}   // namespace f4m_140c1c220

// @f4 0x140c1c280
namespace f4m_140c1c280 {
struct Source
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct Local
{
    uint8_t unknown000[0x30];
};

void* FUN_141489ea0(void* destination, uint8_t value);
void FUN_14148aae0(void* object, void* value);

void FUN_140c1c280(Source* source, void* object)
{
    Local local;
    void* value = FUN_141489ea0(&local, source->unknown018);
    FUN_14148aae0(object, value);
}
}   // namespace f4m_140c1c280

// @f4 0x140c1c2b0
namespace f4m_140c1c2b0 {
extern "C" void FUN_140c47b20(void* self);
extern "C" void FUN_141b0a730(void* dst, void* src, uint32_t size);

extern "C" void FUN_140c1c2b0(void* self, void* src)
{
    FUN_140c47b20(self);
    void* p = *reinterpret_cast<void**>(src);
    FUN_141b0a730(p, reinterpret_cast<uint8_t*>(self) + 0x18, 4);
}
}   // namespace f4m_140c1c2b0

// @f4 0x140c1c2f0
namespace f4m_140c1c2f0 {
extern "C" void FUN_140c47b20(void* self);
extern "C" void FUN_141b0a730(void* dst, void* src, uint32_t size);

extern "C" void FUN_140c1c2f0(void* self, void* src)
{
    FUN_140c47b20(self);
    void* p = *reinterpret_cast<void**>(src);
    FUN_141b0a730(p, reinterpret_cast<uint8_t*>(self) + 0x18, 4);
}
}   // namespace f4m_140c1c2f0

// @f4 0x140c1c330
namespace f4m_140c1c330 {
class PipboyValue_FUN_140c47b20
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Serialize(void** stream);     // slot 3
    void FUN_140c47b20() throw();
};

void FUN_141b0a730(void* stream, void* data, uint32_t size) throw();

template <class T>
class PipboyPrimitiveValue : public PipboyValue_FUN_140c47b20
{
public:
    virtual void Serialize(void** stream);

    char pad[0x10];
    T value;        // 0x18
};

template <class T>
void PipboyPrimitiveValue<T>::Serialize(void** stream)
{
    FUN_140c47b20();
    FUN_141b0a730(*stream, &value, 4);
}

template class PipboyPrimitiveValue<float>;
}   // namespace f4m_140c1c330

// @f4 0x140c1c370
namespace f4m_140c1c370 {
extern "C" void FUN_140c47b20(void* self);
extern "C" uint32_t FUN_141b42a90(void* self);
extern "C" void* FUN_141b42900(void* self);
extern "C" void FUN_141b0cae0(void* dst, void* src, uint32_t size);

struct Obj_140c1c370 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_140c1c370(Obj_140c1c370* self, void* dst)
{
    FUN_140c47b20(self);
    uint32_t size = FUN_141b42a90(&self->unk18);
    void* src = FUN_141b42900(&self->unk18);
    FUN_141b0cae0(dst, src, size);
}
}   // namespace f4m_140c1c370

// @f4 0x140c1c3c0
namespace f4m_140c1c3c0 {
void FUN_140c47b20(char*);
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c1c3c0(char* arg0, char* arg1)
{
    FUN_140c47b20(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    FUN_141b0a730(value2, (arg0 + 0x18), 1);
}
}   // namespace f4m_140c1c3c0

// @f4 0x140c1c420
namespace f4m_140c1c420 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140c1a430(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140c1c420(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140c1a430(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140c1c420

// @f4 0x140c1c570
namespace f4m_140c1c570 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140c1c570(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140c1a490(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140c1c570(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140c1a490(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c1c570

// @f4 0x140c1c6c0
namespace f4m_140c1c6c0 {
struct SetEntry
{
    uint64_t key;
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

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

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
bool FUN_140c1c6c0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140c1c6c0

// @f4 0x140c1c860
namespace f4m_140c1c860 {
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
bool FUN_140c1c860(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140c1c860

// @f4 0x140c1c9f0
namespace f4m_140c1c9f0 {
// src: PC_PDB_2019 0x140c1c9f0

extern "C" void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int FUN_140c17a70(void* self, void* table, uint32_t crc, const uint32_t& key, const uint32_t& value, void* functor);
extern "C" void FUN_140c1bba0(void* self);

struct NoOpFunctor { };
struct Table { uint8_t pad[0x20]; void* entries; };

bool FUN_140c1c9f0(Table* self, const uint32_t& key, const uint32_t& value)
{
    uint32_t crcRaw;
    FUN_141b107a0(crcRaw, key, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = FUN_140c17a70(self, self->entries, crc, key, value, &functor);
    while (result == 0) {
        FUN_140c1bba0(self);
        result = FUN_140c17a70(self, self->entries, crc, key, value, &functor);
    }
    return result == 1;
}
}   // namespace f4m_140c1c9f0

// @f4 0x140c1ca90
namespace f4m_140c1ca90 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c1ca90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140c17660(HashMap_140c1ca90* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140c1b870(HashMap_140c1ca90* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140c1ca90(HashMap_140c1ca90* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140c17660(map, map->entries, hash, key, value, &existed))
    {
        FUN_140c1b870(map);
    }
}
}   // namespace f4m_140c1ca90

// @f4 0x140c1cb20
namespace f4m_140c1cb20 {
struct HashMap_140c1cb20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140c177d0(HashMap_140c1cb20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140c1b980(HashMap_140c1cb20* map);

void FUN_140c1cb20(HashMap_140c1cb20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c177d0(map, map->entries, keyHash, key, value, &result))
        FUN_140c1b980(map);
}
}   // namespace f4m_140c1cb20

// @f4 0x140c1cbb0
namespace f4m_140c1cbb0 {
struct HashMap_140c1cbb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140c17940(HashMap_140c1cbb0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140c1ba90(HashMap_140c1cbb0* map);

void FUN_140c1cbb0(HashMap_140c1cbb0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c17940(map, map->entries, keyHash, key, value, &result))
        FUN_140c1ba90(map);
}
}   // namespace f4m_140c1cbb0

// @f4 0x140c1cce0
namespace f4m_140c1cce0 {
// src: PC_PDB_2019 0x140c1cce0

class BGSInventoryItem {
public:
    class Stack {
    public:
        char _pad00[0x20];
        unsigned int count;
    };

    Stack const* GetStackAt(unsigned int auiStackID) const;
};

namespace {
    struct ItemEntrySorter {
        int StackCountSorter(BGSInventoryItem const* apItem1, unsigned int auiStackID1, BGSInventoryItem const* apItem2, unsigned int auiStackID2) const;
    };
}

int ItemEntrySorter::StackCountSorter(BGSInventoryItem const* apItem1, unsigned int auiStackID1, BGSInventoryItem const* apItem2, unsigned int auiStackID2) const
{
    int result = 0;
    BGSInventoryItem::Stack const* stack1 = apItem1->GetStackAt(auiStackID1);
    BGSInventoryItem::Stack const* stack2 = apItem2->GetStackAt(auiStackID2);

    if (stack1 && stack2) {
        if (stack2->count > stack1->count)
            result = 1;
        else if (stack1->count > stack2->count)
            result = -1;
    }

    return result;
}
}   // namespace f4m_140c1cce0

// @f4 0x140c1cd80
namespace f4m_140c1cd80 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_14042e150(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140c1cd80(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_14042e150(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140c1cd80

// @f4 0x140c1cf20
namespace f4m_140c1cf20 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140c1be90(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140c1cf20(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140c1be90(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140c1cf20
