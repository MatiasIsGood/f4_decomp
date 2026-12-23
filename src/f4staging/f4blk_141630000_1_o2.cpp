// src/f4staging/f4blk_141630000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141631090
namespace f4m_141631090 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b658;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141631090 {
    uint64_t payload[5];
    ScrapEntry_141631090* next;
};

struct ScrapStorage_141631090 {
    ScrapHeap* heap;
    ScrapEntry_141631090* entries;

    ScrapStorage_141631090() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141631090 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141631090 storage;

    void ClearEntries() {
        ScrapEntry_141631090* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x30)
    ScrapTable_141631090(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141631090(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141631090::ScrapTable_141631090(uint32_t initialSize)
    : capacity(CalcPow2Cap_141631090(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b658),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141631090*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141631090), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141631090

// @f4 0x141631180
namespace f4m_141631180 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b674;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141631180 {
    uint64_t payload[20];
    ScrapEntry_141631180* next;
};

struct ScrapStorage_141631180 {
    ScrapHeap* heap;
    ScrapEntry_141631180* entries;

    ScrapStorage_141631180() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141631180 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141631180 storage;

    void ClearEntries() {
        ScrapEntry_141631180* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0xa8)
    ScrapTable_141631180(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141631180(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141631180::ScrapTable_141631180(uint32_t initialSize)
    : capacity(CalcPow2Cap_141631180(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b674),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141631180*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141631180), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141631180

// @f4 0x141631280
namespace f4m_141631280 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b66c;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141631280 {
    uint64_t payload[14];
    ScrapEntry_141631280* next;
};

struct ScrapStorage_141631280 {
    ScrapHeap* heap;
    ScrapEntry_141631280* entries;

    ScrapStorage_141631280() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141631280 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141631280 storage;

    void ClearEntries() {
        ScrapEntry_141631280* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x78)
    ScrapTable_141631280(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141631280(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141631280::ScrapTable_141631280(uint32_t initialSize)
    : capacity(CalcPow2Cap_141631280(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b66c),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141631280*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141631280), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141631280

// @f4 0x141631370
namespace f4m_141631370 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern char DAT_14382b664;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct Entry_141631370
{
    char pad00[0x10];
    void* next;
};

struct Table_141631370
{
    uint32_t pad0;
    uint32_t count;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    void* heap;
    Entry_141631370* entries;
};

Table_141631370* FUN_141631370(Table_141631370* self, uint32_t n)
{
    uint32_t size;
    if (n != 0)
    {
        size = 1;
        int i = 31;
        while (size < n)
        {
            if (i-- == 0)
                break;
            size += size;
        }
    }
    else
        size = 0;
    self->count = size;
    self->freeCount = size;
    self->sentinel = &DAT_14382b664;
    self->freeIndex = size;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    self->heap = heap;
    Entry_141631370* e = n != 0 ? (Entry_141631370*)FUN_141b13f70(heap, (size_t)self->count * 24, 0x10) : 0;
    self->entries = e;
    if (n != 0 && e && self->count != 0)
    {
        for (uint32_t k = self->count; k != 0; --k, ++e)
            e->next = 0;
    }
    return self;
}
}   // namespace f4m_141631370

// @f4 0x141631460
namespace f4m_141631460 {
extern const char DAT_14382b664[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_141631460(Entry* entry)
{
    entry->field_10 = DAT_14382b664;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141631460

// @f4 0x1416314f0
namespace f4m_1416314f0 {
uint64_t FUN_141b41d70();

uint64_t FUN_1416314f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141b41d70();
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg3);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(static_cast<uint32_t>(value2));
    return arg1;
}
}   // namespace f4m_1416314f0

// @f4 0x141631520
namespace f4m_141631520 {
extern void* FUN_141b41d70(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8_141631520(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    FUN_141b41d70(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace f4m_141631520

// @f4 0x141631550
namespace f4m_141631550 {
// Constructor of a name/value pair: builds the name from the given string and copies the value.

struct PairName141631550
{
	void FUN_141b41d70(const char* a_string);

	const char* data;  // 00
};

struct NamedValue141631550
{
	NamedValue141631550(const char* a_name, const uint64_t& a_value);

	PairName141631550 name;  // 00
	uint64_t value;          // 08
};

// src: reasoned name (constructor of the name/value pair)
NamedValue141631550::NamedValue141631550(const char* a_name, const uint64_t& a_value)
{
	name.FUN_141b41d70(a_name);
	value = a_value;
}
}   // namespace f4m_141631550

// @f4 0x141631580
namespace f4m_141631580 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    void* pData;
};

namespace BShkbUtils {

struct ClipGeneratorSaveData
{
    BSFixedString sAnimationFileName;
    float fClipLocalTime;
};
}

template <typename TKey, typename TValue>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TKey& aKey, const TValue& aValue);
    TKey Key;
    TValue Value;
};

// src: PC_PDB_2019 0x141631580
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::ClipGeneratorSaveData>::BSTScatterTableDefaultKVStorage(const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace f4m_141631580

// @f4 0x1416315c0
namespace f4m_1416315c0 {
struct BSFixedString_1416315c0
{
    const char* data;
};

struct Data_1416315c0
{
    char bytes[0x88];
};

struct Entry_1416315c0
{
    BSFixedString_1416315c0 name;
    Data_1416315c0 data;
};

// BSFixedString copy constructor
void FUN_141b41d70(BSFixedString_1416315c0* self, const BSFixedString_1416315c0* other) throw();

Entry_1416315c0* FUN_1416315c0(Entry_1416315c0* self, const BSFixedString_1416315c0* n, const Data_1416315c0* d) throw()
{
    FUN_141b41d70(&self->name, n);
    memcpy(&self->data, d, sizeof(self->data));
    return self;
}
}   // namespace f4m_1416315c0

// @f4 0x141631680
namespace f4m_141631680 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141631680(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141631680

// @f4 0x1416316b0
namespace f4m_1416316b0 {
// FUN_1416316b0: initialises an entry from a name and a settings block: sets the name, copies
// the flag bytes and value, then copies the two sub-blocks.

struct EntryName
{
    void* data;
};

void FUN_141b41d70(EntryName* a_name, const char* a_text);

struct SettingsSubBlock
{
    void FUN_14162fbb0(const SettingsSubBlock* a_source);

    unsigned char data[0x20];
};

struct EntrySettings
{
    unsigned char flagA;
    unsigned char flagB;
    unsigned char flagC;
    unsigned char pad03;
    unsigned int value;
    unsigned char flagD;
    unsigned char pad09[0x7];
    SettingsSubBlock first;
    SettingsSubBlock second;
};

struct NamedSettingsEntry
{
    NamedSettingsEntry* FUN_1416316b0(const char* a_name, const EntrySettings* a_settings);

    EntryName name;
    unsigned char flagA;
    unsigned char flagB;
    unsigned char flagC;
    unsigned char pad0b;
    unsigned int value;
    unsigned char flagD;
    unsigned char pad11[0x7];
    SettingsSubBlock first;
    SettingsSubBlock second;
};

NamedSettingsEntry* NamedSettingsEntry::FUN_1416316b0(const char* a_name, const EntrySettings* a_settings)
{
    FUN_141b41d70(&name, a_name);
    flagA = a_settings->flagA;
    flagB = a_settings->flagB;
    flagC = a_settings->flagC;
    value = a_settings->value;
    flagD = a_settings->flagD;
    first.FUN_14162fbb0(&a_settings->first);
    second.FUN_14162fbb0(&a_settings->second);
    return this;
}
}   // namespace f4m_1416316b0

// @f4 0x141631710
namespace f4m_141631710 {
class BSStringPool
{
public:
    class Entry;
};

class BSFixedString
{
public:
    BSFixedString(BSFixedString const& rOther);

    BSStringPool::Entry* pData;                             // +0x00
};

namespace BShkbUtils
{
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;                     // +0x00
    short CurrentGeneratorIndex;                            // +0x08
    unsigned short ActiveTransitionInfoArrayIndex;          // +0x0A
    unsigned short NumActiveTransitions;                    // +0x0C
};
}

template <class TKey, class TValue>
class BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableDefaultKVStorage(TKey const& rKey, TValue const& rValue);

    TKey Key;                                               // +0x00
    TValue Value;                                           // +0x08
};

// src: PC_PDB_2019 0x141631710
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>::
BSTScatterTableDefaultKVStorage(BSFixedString const& rKey, BShkbUtils::SavedManualSelectorGeneratorData const& rValue)
    : Key(rKey)
    , Value(rValue)
{
}
}   // namespace f4m_141631710

// @f4 0x141631770
namespace f4m_141631770 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_141631770 {
    void* data;
};

struct Struct_141631770 {
    BSFixedString_141631770 name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Struct_141631770* FUN_141631770(Struct_141631770* self, const BSFixedString_141631770* name, const uint32_t* src)
{
    FUN_141b41d70(&self->name, name);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    self->unk14 = src[3];
    self->unk18 = src[4];
    return self;
}
}   // namespace f4m_141631770

// @f4 0x1416317b0
namespace f4m_1416317b0 {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTScatterTableDefaultKVStorage {
    A Key;
    B Value;
    BSTScatterTableDefaultKVStorage(const A& arKey, const B& arValue);
};

// src: PC_PDB_2019 0x1416317b0
template <class A, class B>
BSTScatterTableDefaultKVStorage<A, B>::BSTScatterTableDefaultKVStorage(const A& arKey, const B& arValue) : Key(arKey), Value(arValue) {}

template BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTScatterTableDefaultKVStorage(const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace f4m_1416317b0

// @f4 0x141631820
namespace f4m_141631820 {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);

private:
    BSStringPool::Entry* pData;
};

namespace BShkbUtils
{
    struct SavedHavokQsTransformData
    {
        // Inferred component names for the saved translation, quaternion and scale.
        float translation[4];
        float rotation[4];
        float scale[4];
    };

    struct SavedSyncClipGenData
    {
        SavedHavokQsTransformData StartWS;
        SavedHavokQsTransformData StartMS;
        SavedHavokQsTransformData EndWS;
        float fCurrentLerp;
        bool bLeadChar;
        bool bAtMark;
    };
}

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const K& aKey, const V& aValue);

    K Key;
    V Value;
};

// src: PC_PDB_2019 0x141631820
template <>
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedSyncClipGenData>::
BSTScatterTableDefaultKVStorage(const BSFixedString& aKey,
    const BShkbUtils::SavedSyncClipGenData& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace f4m_141631820

// @f4 0x1416318e0
namespace f4m_1416318e0 {
struct Source_1416318e0 {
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
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
};
struct Object_1416318e0 {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void FUN_141b41d70(void*);
    Object_1416318e0* FUN_1416318e0(void*, Source_1416318e0*);
};
Object_1416318e0* Object_1416318e0::FUN_1416318e0(void* base, Source_1416318e0* source) {
    FUN_141b41d70(base);
    unk08 = source->unk00;
    unk0c = source->unk04;
    unk10 = source->unk08;
    unk14 = source->unk0c;
    unk18 = source->unk10;
    unk1c = source->unk14;
    unk20 = source->unk18;
    unk24 = source->unk1c;
    unk28 = source->unk20;
    unk2c = source->unk24;
    unk30 = source->unk28;
    unk34 = source->unk2c;
    unk38 = source->unk30;
    unk3c = source->unk34;
    unk40 = source->unk38;
    unk44 = source->unk3c;
    unk48 = source->unk40;
    unk4c = source->unk44;
    unk50 = source->unk48;
    unk54 = source->unk4c;
    unk58 = source->unk50;
    unk5c = source->unk54;
    unk60 = source->unk58;
    unk64 = source->unk5c;
    unk68 = source->unk60;
    unk6c = source->unk64;
    return this;
}
}   // namespace f4m_1416318e0

// @f4 0x1416319a0
namespace f4m_1416319a0 {
extern "C" {
    void FUN_141b41d70(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* FUN_1416319a0(BSFixedString* self, void* arg_rdx, const BSFixedString* source) {
    FUN_141b41d70(self);
    uint8_t val = static_cast<uint8_t>(source->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace f4m_1416319a0

// @f4 0x1416319f0
namespace f4m_1416319f0 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_1416319f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_141b41d70(arg1, arg3);
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg4);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(static_cast<uint32_t>(value2));
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return arg1;
}
}   // namespace f4m_1416319f0

// @f4 0x141631a30
namespace f4m_141631a30 {
extern void* FUN_141b41d70(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner_141631a30(uint8_t* fields, const void* owner, const uintptr_t* name, const uint32_t* metadata) {
    FUN_141b41d70(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    *reinterpret_cast<const void**>(fields + 16) = owner;
    return fields;
}
}   // namespace f4m_141631a30

// @f4 0x141631a70
namespace f4m_141631a70 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_141631a70(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_141631a70(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141631a70

// @f4 0x141631ab0
namespace f4m_141631ab0 {
// src: PC_PDB_2019 0x141631ab0
// BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct ClipGeneratorSaveData
	{
		BSFixedString sAnimationFileName;
		float         fClipLocalTime;
	};
}

// The non-template storage the scatter-table entry takes as its storage policy.
struct BSTScatterTableDefaultKVStorage
{
	BSFixedString                key;
	BShkbUtils::ClipGeneratorSaveData value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage> ClipGeneratorEntry;

template BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::ClipGeneratorSaveData&);
}   // namespace f4m_141631ab0

// @f4 0x141631b10
namespace f4m_141631b10 {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};

void FUN_1416315c0(Object*, unsigned __int64, unsigned __int64);

Object* FUN_141631b10(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1416315c0(apThis, auiArg2, auiArg3);
	apThis->u90 = auiArg1;
	return apThis;
}
}   // namespace f4m_141631b10

// @f4 0x141631b50
namespace f4m_141631b50 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_141631b50(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_141631b50(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141631b50

// @f4 0x141631b90
namespace f4m_141631b90 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);
uint64_t FUN_14162fbb0(uint64_t, uint64_t);

uint64_t FUN_141631b90(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_141b41d70(arg1, arg3);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg4);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg4 + 0x1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg4 + 0x2);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value8;
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg4 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
    FUN_14162fbb0(arg1 + 0x18, arg4 + 0x10);
    FUN_14162fbb0(arg1 + 0x38, arg4 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = arg2;
    return arg1;
}
}   // namespace f4m_141631b90

// @f4 0x141631c10
namespace f4m_141631c10 {
// src: PC_PDB_2019 0x141631c10
// BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp
// The instantiation is a COMDAT, so it is emitted through an explicit instantiation of the
// template with the shared arguments; the members are built by the mem-initializer list, which
// is what makes the two BSFixedString copy-constructor calls appear.

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct SavedManualSelectorGeneratorData
	{
		BSFixedString CurrentGeneratorName;

		short          CurrentGeneratorIndex;
		unsigned short ActiveTransitionInfoArrayIndex;
		unsigned short NumActiveTransitions;
	};
}

struct BSTScatterTableDefaultKVStorage
{
	BSFixedString key;
	BShkbUtils::SavedManualSelectorGeneratorData value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::SavedManualSelectorGeneratorData&);
}   // namespace f4m_141631c10

// @f4 0x141631c80
namespace f4m_141631c80 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_141631c80(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_141b41d70(arg1, arg3);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg4 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg4 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg4 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value10;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    return arg1;
}
}   // namespace f4m_141631c80

// @f4 0x141631ce0
namespace f4m_141631ce0 {
// src: PC_PDB_2019 0x141631ce0
// BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct SubgraphIdentifier
	{
		unsigned int uiStateGraphID;
		unsigned int uiStateID;
	};

	struct SavedStateMachineData
	{
		BSFixedString      ActiveStateName;
		SubgraphIdentifier ActiveSubgraphIdentifier;

		int iActiveStateID;

		unsigned short usActiveTransitionInfoArrayIndex;
		unsigned short usNumActiveTransitions;
		unsigned short usIntervalTransitionInfoArrayIndex;
		unsigned short usNumIntervalTransitions;
	};
}

struct BSTScatterTableDefaultKVStorage
{
	BSFixedString key;
	BShkbUtils::SavedStateMachineData value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace f4m_141631ce0

// @f4 0x141631d60
namespace f4m_141631d60 {
struct Object;

struct Object
{
	char pad00[0xa0];
	unsigned __int64 ua0;
};

void FUN_141631820(Object*, unsigned __int64, unsigned __int64);

Object* FUN_141631d60(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_141631820(apThis, auiArg2, auiArg3);
	apThis->ua0 = auiArg1;
	return apThis;
}
}   // namespace f4m_141631d60

// @f4 0x141631da0
namespace f4m_141631da0 {
struct Object;

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

void FUN_1416318e0(Object*, unsigned __int64, unsigned __int64);

Object* FUN_141631da0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1416318e0(apThis, auiArg2, auiArg3);
	apThis->u70 = auiArg1;
	return apThis;
}
}   // namespace f4m_141631da0

// @f4 0x141631dd0
namespace f4m_141631dd0 {
struct BSFixedString
{
    uint8_t unknown000[0x8];
};

struct Object
{
    BSFixedString first;
    uint8_t flag;
    uint8_t unknown009[0x7];
    uint64_t value;
};

void FUN_141b41d70(BSFixedString* self, BSFixedString* source);

Object* FUN_141631dd0(Object* object, uint64_t value, BSFixedString* source, const bool& flag)
{
    FUN_141b41d70(&object->first, source);
    object->flag = flag;
    object->value = value;
    return object;
}
}   // namespace f4m_141631dd0
