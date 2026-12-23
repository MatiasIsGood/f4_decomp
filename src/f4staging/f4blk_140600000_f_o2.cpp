// src/f4staging/f4blk_140600000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x14060f080
namespace f4m_14060f080 {
class NiPoint3 {
public:
    float x, y, z;
};
template <class T> class AnimationStanceNodeLocationData {
public:
    T nodeLocationArray[3];
};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

extern void FUN_1416afed0(AnimationStanceNodeLocationData<NiPoint3>* locations);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x14060f080
void BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> > Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        FUN_1416afed0(&first[i].second);
}
}   // namespace f4m_14060f080

// @f4 0x14060f0d0
namespace f4m_14060f0d0 {
struct BSFixedString { ~BSFixedString(); void* data; };
struct KeyedString_14060f0d0 { void* key; BSFixedString value; };
struct KeyedStringArray_14060f0d0 { KeyedString_14060f0d0* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyedStringArray_14060f0d0::DestroyRange(uint32_t index, uint32_t count) { KeyedString_14060f0d0* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~KeyedString_14060f0d0(); }
}   // namespace f4m_14060f0d0

// @f4 0x14060f110
namespace f4m_14060f110 {
class BSFixedString { const void* entry; };
namespace InteractionUtils {
    struct InteractionCombatData {
        unsigned char interactionData[24];
        BSFixedString name;
        unsigned char combatData[8];
    };
}

class ScrapHeap;
extern void FUN_141b41e60(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x14060f110
void BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    InteractionUtils::InteractionCombatData* first = static_cast<InteractionUtils::InteractionCombatData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        FUN_141b41e60(&first[i].name);
    }
}
}   // namespace f4m_14060f110

// @f4 0x14060f170
namespace f4m_14060f170 {
class BSFixedString;
class BGSLocalizedString;
extern void FUN_141b41e60(BSFixedString* morph) throw();
extern void FUN_141b427e0(BGSLocalizedString* name) throw();

class BGSLocalizedString {
    const void* entry;
public:
    ~BGSLocalizedString() { FUN_141b427e0(this); }
};
class BSFixedString {
    const void* entry;
public:
    ~BSFixedString() { FUN_141b41e60(this); }
};
class BGSTextureSet;
class BGSCharacterMorph {
public:
    struct Preset {
        BGSLocalizedString name;
        BSFixedString morph;
        BGSTextureSet* textureSet;
        signed char flags;
        unsigned int id;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x14060f170
void BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSCharacterMorph::Preset Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_14060f170

// @f4 0x14060f250
namespace f4m_14060f250 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14060f250(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14060f250(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_14060f250

// @f4 0x14060f2b0
namespace f4m_14060f2b0 {
struct InternedName;

struct NameEntry
{
    const InternedName* key;
    void* value;
    NameEntry* next;
};

struct NameMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    NameEntry* chainEnd;

    NameEntry* FUN_14060f2b0(NameEntry* entries, uint32_t hash, const InternedName* const& key) const;
};

NameEntry* NameMap::FUN_14060f2b0(NameEntry* entries, uint32_t hash, const InternedName* const& key) const
{
    NameEntry* found = 0;
    if (entries)
    {
        NameEntry* entry = entries + (size_t(capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace f4m_14060f2b0

// @f4 0x14060f310
namespace f4m_14060f310 {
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

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_14060f310(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14060f310

// @f4 0x14060f370
namespace f4m_14060f370 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14060f370
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14060f370* next;
};

struct HashMap_14060f370
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14060f370* sentinel;
    uint64_t unk18;
    HashMapEntry_14060f370* entries;
};

bool FUN_14060f370(const HashMap_14060f370* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_14060f370* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14060f370* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14060f370

// @f4 0x14060f400
namespace f4m_14060f400 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14060f400
{
    uint64_t key;
    uint64_t value;
    HashEntry_14060f400* next;
};

struct HashMap_14060f400
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14060f400* sentinel;
    uint64_t unk18;
    HashEntry_14060f400* entries;
};

bool FUN_14060f400(HashMap_14060f400* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_14060f400* found = nullptr;
    if (map->entries) {
        HashEntry_14060f400* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14060f400

// @f4 0x14060f4a0
namespace f4m_14060f4a0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14060f4a0
{
    uint64_t key;
    uint64_t value;
    HashEntry_14060f4a0* next;
};

struct HashMap_14060f4a0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14060f4a0* sentinel;
    uint64_t unk18;
    HashEntry_14060f4a0* entries;
};

bool FUN_14060f4a0(HashMap_14060f4a0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_14060f4a0* found = nullptr;
    if (map->entries) {
        HashEntry_14060f4a0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14060f4a0

// @f4 0x14060f5a0
namespace f4m_14060f5a0 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" uint8_t DAT_142c4bb83;

extern "C" void* FUN_14060f5a0(void* self)
{
    void* sub = reinterpret_cast<uint8_t*>(self) + 0x3A0;
    void* result = FUN_141b41fe0(sub);
    if (result != nullptr) {
        return FUN_141b41fe0(sub);
    }
    return &DAT_142c4bb83;
}
}   // namespace f4m_14060f5a0

// @f4 0x14060f5e0
namespace f4m_14060f5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x3a0];
    unsigned char m8; // +0x8
};

void FUN_141b42170(void*);

void FUN_14060f5e0(Object* apArg1)
{
    FUN_141b42170(&apArg1->m8);
}
}   // namespace f4m_14060f5e0

// @f4 0x14060f5f0
namespace f4m_14060f5f0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESRace;

const ENUM_FORM_ID kRACE = static_cast<ENUM_FORM_ID>(0x11);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESRace, kRACE>*)
{
    return kRACE;
}
}   // namespace f4m_14060f5f0

// @f4 0x14060f600
namespace f4m_14060f600 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14060f600(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14060f600

// @f4 0x14060f610
namespace f4m_14060f610 {
int64_t FUN_14060f610(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_14060f610

// @f4 0x14060f620
namespace f4m_14060f620 {
struct FUN_14060f620_Entry
{
    uint8_t data[0x10];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct FUN_14060f620_Array
{
    FUN_14060f620_Entry* FUN_14060f620();

    FUN_14060f620_Entry* data;     // 0x00
    uint64_t      capacity; // 0x08
    uint32_t      size;     // 0x10
};

FUN_14060f620_Entry* FUN_14060f620_Array::FUN_14060f620()
{
    return &data[size - 1];
}
}   // namespace f4m_14060f620

// @f4 0x14060f630
namespace f4m_14060f630 {
struct ScatterEntry
{
    uintptr_t key;
    uintptr_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* FUN_14060f630(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::FUN_14060f630(ScatterEntry* entries)
{
    ScatterEntry* available = 0;
    const uint32_t freeSlots = freeCount;
    if (freeSlots)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (!candidate->next)
                available = candidate;
        } while (!available);
        freeCount = freeSlots - 1;
    }
    return available;
}
}   // namespace f4m_14060f630

// @f4 0x14060f690
namespace f4m_14060f690 {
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
ScatterEntry24* FUN_14060f690(ScatterTable24* table, ScatterEntry24* entries)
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
}   // namespace f4m_14060f690

// @f4 0x14060f6f0
namespace f4m_14060f6f0 {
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
ScatterEntry24* FUN_14060f6f0(ScatterTable24* table, ScatterEntry24* entries)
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
}   // namespace f4m_14060f6f0

// @f4 0x14060f750
namespace f4m_14060f750 {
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
ScatterEntry24* FUN_14060f750(ScatterTable24* table, ScatterEntry24* entries)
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
}   // namespace f4m_14060f750

// @f4 0x14060f7b0
namespace f4m_14060f7b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESRace;

const OBJECT_CATEGORY_TYPE kTESRaceObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESRace, static_cast<ENUM_FORM_ID>(0x11),
    static_cast<OBJECT_TYPE>(50), kTESRaceObjectCategory> TESRaceObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESRaceObjectFactory*)
{
    return kTESRaceObjectCategory;
}
}   // namespace f4m_14060f7b0

// @f4 0x14060f7c0
namespace f4m_14060f7c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14060f7c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14060f7c0

// @f4 0x14060f7d0
namespace f4m_14060f7d0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESRace;

const OBJECT_TYPE kTESRaceObjectType = static_cast<OBJECT_TYPE>(50);
typedef ConcreteObjectFormFactory<
    TESRace, static_cast<ENUM_FORM_ID>(0x11),
    kTESRaceObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESRaceObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESRaceObjectFactory*)
{
    return kTESRaceObjectType;
}
}   // namespace f4m_14060f7d0

// @f4 0x14060f7e0
namespace f4m_14060f7e0 {
// An object with a byte flag at offset 0x11E.
struct Object14060f7e0 {
    uint8_t unk000[0x11E];
    bool unk11E;

    bool FUN_14060f7e0();
};

// Returns the byte flag at 0x11E.
bool Object14060f7e0::FUN_14060f7e0()
{
    return unk11E;
}
}   // namespace f4m_14060f7e0

// @f4 0x14060f7f0
namespace f4m_14060f7f0 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x11B.
uint8_t FUN_14060f7f0(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x11B);
}
}   // namespace f4m_14060f7f0

// @f4 0x14060f800
namespace f4m_14060f800 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xC8.
float FUN_14060f800(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xC8);
}
}   // namespace f4m_14060f800

// @f4 0x14060f810
namespace f4m_14060f810 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt1A0By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[104]) & 0x1;
}
}   // namespace f4m_14060f810

// @f4 0x14060f820
namespace f4m_14060f820 {
// src: reasoned name. Selects an indexed entry or a fallback entry.
int FUN_141b42170(void* field);

struct Item
{
    uint8_t pad[8];
    uint32_t field8;
};

void* FUN_14060f820(uint8_t* self, int32_t index, bool flag)
{
    int64_t n = index;
    if (flag)
        n += 6;
    else
        n += 4;
    Item* item = (Item*)(self + n * 48);
    if (!FUN_141b42170(&item->field8))
        return self + 0xc0;
    return item;
}
}   // namespace f4m_14060f820

// @f4 0x14060f870
namespace f4m_14060f870 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_14060f870(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14060f870

// @f4 0x14060f9a0
namespace f4m_14060f9a0 {
struct DispatchView14060f9a0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14060f9a0* view, uint32_t index, uint32_t width);

void FUN_14060f9a0(void* self, uint32_t index)
{
    DispatchView14060f9a0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14060f9a0

// @f4 0x14060fa60
namespace f4m_14060fa60 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_14060fa60(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14060fa60

// @f4 0x14060fa90
namespace f4m_14060fa90 {
struct BGSColorForm;  // BGSColorForm

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSColorFormPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSColorForm*));
}
}   // namespace f4m_14060fa90

// @f4 0x14060fac0
namespace f4m_14060fac0 {
struct BGSTextureSet;  // BGSTextureSet

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSTextureSetPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSTextureSet*));
}
}   // namespace f4m_14060fac0

// @f4 0x14060faf0
namespace f4m_14060faf0 {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterMorph_FacialBoneRegionPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSCharacterMorph_FacialBoneRegion*));
}
}   // namespace f4m_14060faf0

// @f4 0x14060fb20
namespace f4m_14060fb20 {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESNPCPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESNPC*));
}
}   // namespace f4m_14060fb20

// @f4 0x14060fb50
namespace f4m_14060fb50 {
struct EquipSlotData;  // EquipSlotData

// BSTArray<EquipSlotData, BSTArrayHeapAllocator>
struct EquipSlotDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EquipSlotDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(EquipSlotData) */);
}
}   // namespace f4m_14060fb50

// @f4 0x14060fb80
namespace f4m_14060fb80 {
struct TESRace_MOVEMENT_SPEED_OVERRIDE;  // TESRace::MOVEMENT_SPEED_OVERRIDE

// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
struct TESRace_MOVEMENT_SPEED_OVERRIDEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESRace_MOVEMENT_SPEED_OVERRIDEArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 120  /* sizeof(TESRace::MOVEMENT_SPEED_OVERRIDE) */);
}
}   // namespace f4m_14060fb80

// @f4 0x14060fbb0
namespace f4m_14060fbb0 {
// Does nothing (an empty override or callback).
void FUN_14060fbb0()
{
}
}   // namespace f4m_14060fbb0

// @f4 0x14060fbc0
namespace f4m_14060fbc0 {
// Does nothing (an empty override or callback).
void FUN_14060fbc0()
{
}
}   // namespace f4m_14060fbc0

// @f4 0x14060fbd0
namespace f4m_14060fbd0 {
// Does nothing (an empty override or callback).
void FUN_14060fbd0()
{
}
}   // namespace f4m_14060fbd0

// @f4 0x14060fbe0
namespace f4m_14060fbe0 {
// Does nothing (an empty override or callback).
void FUN_14060fbe0()
{
}
}   // namespace f4m_14060fbe0

// @f4 0x14060fbf0
namespace f4m_14060fbf0 {
// Does nothing (an empty override or callback).
void FUN_14060fbf0()
{
}
}   // namespace f4m_14060fbf0

// @f4 0x14060fc00
namespace f4m_14060fc00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14060fc00(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14060fc00

// @f4 0x14060fc10
namespace f4m_14060fc10 {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource_14060fc10
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint32_t unk18;    // 18
    float unk1C;       // 1C
};

float FUN_14060fc10(UnkFloatSource_14060fc10* self)
{
    return self->unk1C;
}
}   // namespace f4m_14060fc10

// @f4 0x14060fc20
namespace f4m_14060fc20 {
extern uint8_t DAT_1458d51b8[];

// Returns the address of a static object.
void* FUN_14060fc20()
{
    return DAT_1458d51b8;
}
}   // namespace f4m_14060fc20

// @f4 0x14060fc30
namespace f4m_14060fc30 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* FUN_14060fc30(Obj* self) { return self->m_value; }
}   // namespace f4m_14060fc30

// @f4 0x14060fc40
namespace f4m_14060fc40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* FUN_14060fc40(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_14060fc40

// @f4 0x14060fc50
namespace f4m_14060fc50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_14060fc50(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_14060fc50

// @f4 0x14060fc60
namespace f4m_14060fc60 {
struct Obj {
    char m_pad_0x0[0x128];
    void* m_value;
};

void* FUN_14060fc60(Obj* self) { return self->m_value; }
}   // namespace f4m_14060fc60

// @f4 0x14060fc70
namespace f4m_14060fc70 {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource_14060fc70
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint64_t unk20;    // 20
    uint64_t unk28;    // 28
    float unk30;       // 30
};

float FUN_14060fc70(UnkFloatSource_14060fc70* self)
{
    return self->unk30;
}
}   // namespace f4m_14060fc70

// @f4 0x14060fc80
namespace f4m_14060fc80 {
struct Record_14060fc80
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
};
bool FUN_14060fc80(const Record_14060fc80* record, unsigned int mask)
{
    return (record->unk28 & mask) != 0;
}
}   // namespace f4m_14060fc80

// @f4 0x14060fc90
namespace f4m_14060fc90 {
float FUN_14060fc90(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace f4m_14060fc90

// @f4 0x14060fca0
namespace f4m_14060fca0 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x98.
float FUN_14060fca0(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x98);
}
}   // namespace f4m_14060fca0

// @f4 0x14060fcb0
namespace f4m_14060fcb0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14060fcb0 {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int FUN_14060fcb0(Owner_14060fcb0* p) { return p->value; }
}   // namespace f4m_14060fcb0

// @f4 0x14060fcc0
namespace f4m_14060fcc0 {
// Returns the object itself.
void* FUN_14060fcc0(void* self) { return self; }
}   // namespace f4m_14060fcc0

// @f4 0x14060fcd0
namespace f4m_14060fcd0 {
// Returns the object itself.
void* FUN_14060fcd0(void* self) { return self; }
}   // namespace f4m_14060fcd0

// @f4 0x14060fce0
namespace f4m_14060fce0 {
// Returns the object itself.
void* FUN_14060fce0(void* self) { return self; }
}   // namespace f4m_14060fce0

// @f4 0x14060fcf0
namespace f4m_14060fcf0 {
// Returns the object itself.
void* FUN_14060fcf0(void* self) { return self; }
}   // namespace f4m_14060fcf0

// @f4 0x14060fd00
namespace f4m_14060fd00 {
// Returns the object itself.
void* FUN_14060fd00(void* self) { return self; }
}   // namespace f4m_14060fd00

// @f4 0x14060fd10
namespace f4m_14060fd10 {
// Returns the object itself.
void* FUN_14060fd10(void* self) { return self; }
}   // namespace f4m_14060fd10

// @f4 0x14060fd20
namespace f4m_14060fd20 {
// FUN_14060fd20: the pointer at +0x148 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14060fd20 {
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
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    void*    value;  // 148
};

Inner_14060fd20* FUN_14006b1f0();

void* FUN_14060fd20()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14060fd20

// @f4 0x14060fda0
namespace f4m_14060fda0 {
// FUN_14060fda0: the pointer at +0x2A8 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14060fda0 {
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
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    void*    value;  // 2A8
};

Inner_14060fda0* FUN_14006b1f0();

void* FUN_14060fda0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14060fda0

// @f4 0x14060fdc0
namespace f4m_14060fdc0 {
// FUN_14060fdc0: the pointer at +0x1F0 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14060fdc0 {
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
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    void*    value;  // 1F0
};

Inner_14060fdc0* FUN_14006b1f0();

void* FUN_14060fdc0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14060fdc0

// @f4 0x14060fde0
namespace f4m_14060fde0 {
// FUN_14060fde0: the pointer at +0x2A0 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14060fde0 {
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
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    void*    value;  // 2A0
};

Inner_14060fde0* FUN_14006b1f0();

void* FUN_14060fde0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14060fde0

// @f4 0x14060ff40
namespace f4m_14060ff40 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_140610b60(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_14060ff40();
};

void BSTScatterTable::FUN_14060ff40() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140610b60(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14060ff40
