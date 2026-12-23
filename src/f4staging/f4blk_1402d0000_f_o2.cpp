// src/f4staging/f4blk_1402d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include <stdint.h>

// @f4 0x1402df060
namespace f4m_1402df060 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class TESFile;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    TESFile* GetFile(int32_t aiIndex);
    void SetInitialized(bool abInitialized);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint8_t pad14[0x20 - 0x14];
};

class BGSSoundDescriptorForm;

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t auiFormID);
}

// Exchanges two values.  src: reasoned name
template <class T>
inline void BSTSwap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        return hash;
    }

    uint32_t size() const { return m_capacity - m_freeCount; }

    // Exchanges the contents (allocator excluded) with another table.  src: reasoned name
    void swap(BSTScatterTableBase& arOther)
    {
        BSTSwap(m_capacity, arOther.m_capacity);
        BSTSwap(m_freeCount, arOther.m_freeCount);
        BSTSwap(m_freeIndex, arOther.m_freeIndex);
        BSTSwap(m_sentinel, arOther.m_sentinel);
        BSTSwap(m_entries, arOther.m_entries);
    }

    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const BSTScatterTableBase& arTable) : m_entry(0), m_end(0)
        {
            if (arTable.m_entries) {
                m_entry = arTable.m_entries;
                m_end = arTable.m_entries + arTable.m_capacity;
            }
            while (arTable.m_entries && m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator(Entry* apEntry, Entry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        Entry* operator->() const { return m_entry; }

        Entry* m_entry;
        Entry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }
    iterator end() const
    {
        Entry* pend;
        if (m_entries)
            pend = m_entries + m_capacity;
        else
            pend = 0;
        return iterator(pend, pend);
    }

    // src: symbol map (the constructor and destructor as placeholders: the function has no handler)
    void FUN_1402dfa00(uint32_t auiCount);     // BSTScatterTableBase(uint32_t)
    void FUN_1402dfcd0();                      // ~BSTScatterTableBase()

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:

    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;


    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SoundTagTraits;

// src: PC_PDB_2019 (the 8 bytes in front of the scatter table)
struct BSTHashMapHeader
{
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BGSSoundDescriptorForm*, BSTDefaultScatterTable>)
class SoundTagMap : public BSTHashMapHeader, public BSTScatterTable<SoundTagTraits>
{
public:
    typedef BSTScatterTable<SoundTagTraits> Table;

    void swap(SoundTagMap& arOther)
    {
        Table* pthis = this;
        Table* pother = &arOther;
        pthis->Table::swap(*pother);
    }
};

// src: PC_PDB_2019
class BGSSoundTagSet : public TESForm
{
public:
    virtual void InitItemImpl();

    SoundTagMap SoundTags;          // 20
};

// src: PC_PDB_2019 0x1402df060
void BGSSoundTagSet::InitItemImpl()
{
    if (!IsInitialized()) {
        uint32_t uitempID = 0;
        SoundTagMap initMap;
        initMap.FUN_1402dfa00(SoundTags.size());
        for (SoundTagMap::iterator it = SoundTags.begin(), itEnd = SoundTags.end(); it != itEnd; ++it) {
            BGSSoundDescriptorForm* pdescriptor = it->value;
            uitempID = (uint32_t)(uintptr_t)pdescriptor;
            if (uitempID) {
                AddCompileIndex(uitempID, GetFile(-1));
                pdescriptor = BGSAudio::GetSoundDescriptor(uitempID);
                if (!pdescriptor)
                    continue;
            }
            initMap.SetAt(it->key, pdescriptor);
        }
        SoundTags.swap(initMap);
        SetInitialized(true);
        initMap.FUN_1402dfcd0();
    }
}
}   // namespace f4m_1402df060

// @f4 0x1402df260
namespace f4m_1402df260 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1402df260
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    MapEntry_1402df260* next;       // 0x10
};

// src: reasoned name
struct HashMap_1402df260
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1402df260* buckets;    // 0x20
};

// The object that embeds the table.  src: reasoned name
struct TableOwner_1402df260
{
    uint64_t unk00;                 // 0x00
    uint64_t unk08;                 // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    HashMap_1402df260 table;        // 0x28
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1402e04b0(MapEntry_1402df260* entry, uint64_t* value);
void FUN_141b41e60(MapEntry_1402df260* entry);
void FUN_141b0f450(void* global, int* flag);
void FUN_141b0f2e0(void* global, void* block, bool mode);

void FUN_1402df260(TableOwner_1402df260* owner)
{
    MapEntry_1402df260* entry = owner->table.buckets;
    if (entry != 0) {
        uint32_t remaining = owner->table.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1402e04b0(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = owner->table.buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.buckets = 0;
        owner->table.unk0c = 0;
    } else {
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.unk0c = 0;
    }
}
}   // namespace f4m_1402df260

// @f4 0x1402df330
namespace f4m_1402df330 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1402df330 {
    void* data;
    uint32_t unk08;
};

struct Source_1402df330 {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" BSFixedString_1402df330* FUN_1402df330(BSFixedString_1402df330* self, const BSFixedString_1402df330* other, Source_1402df330* source)
{
    FUN_141b41d70(self, other);
    if (source != nullptr) {
        self->unk08 = source->unk14;
    } else {
        self->unk08 = 0;
    }
    return self;
}
}   // namespace f4m_1402df330

// @f4 0x1402df380
namespace f4m_1402df380 {
// src: reasoned name unknown; kept as the placeholder.

struct ScrapBuffer1402df380
{
    uint8_t* data;
};

struct Source1402df380
{
    uint8_t unk00[0x2b8];
    uint32_t size;
};

struct Target1402df380
{
    void* unk00;
    uint32_t unk08;
};

void FUN_141b0ecc0(ScrapBuffer1402df380* buffer, uint32_t size, uint32_t alignment);
void FUN_141b0ed40(ScrapBuffer1402df380* buffer);
void FUN_1401317f0(Source1402df380* source, uint8_t* out, uint32_t size);
void FUN_141b41e70(Target1402df380* target, const uint8_t* data);

// Serializes the source into a temporary buffer, copies its leading 32-bit
// header into the target and hands the remaining bytes to the target loader.
void FUN_1402df380(Target1402df380* target, Source1402df380* source)
{
    uint32_t size = source->size;
    ScrapBuffer1402df380 buffer;
    FUN_141b0ecc0(&buffer, size, 8);
    uint8_t* data = buffer.data;
    FUN_1401317f0(source, data, size);
    memcpy_s(&target->unk08, 4, data, 4);
    FUN_141b41e70(target, data + 4);
    FUN_141b0ed40(&buffer);
}
}   // namespace f4m_1402df380

// @f4 0x1402df430
namespace f4m_1402df430 {
class TESFile;
class BGSSoundDescriptorForm;

class TESForm {
public:
    TESFile* GetFile(int32_t idx);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

namespace BGSAudio {
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t formID);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outHash, uint64_t value, uint32_t seed);
}

struct BSFixedString {
    uint64_t data;
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct SoundTagTable {
    uint8_t pad00[0x20];
    void* entries;
};

struct BGSSoundTagSet {
    uint8_t pad00[0x08];
    SoundTagTable table;
};

extern bool FUN_1402df6f0(SoundTagTable* table, void* entries, uint32_t hash, const BSFixedString& asTag,
                          BGSSoundDescriptorForm* const& apDescriptor, NoOpPreviousValueFunctor& prev);
extern void FUN_1402e0540(SoundTagTable* table);

static inline uint32_t CalcTagHash(const BSFixedString& asTag) {
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, asTag.data, 0);
    return hash;
}

struct SoundTagResolveFunctor {
    uint32_t* pFormID;
    TESForm* pForm;
    BGSSoundTagSet* pTagSet;

    // src: PC_PDB_2019 0x1402df430
    uint32_t operator()(const BSFixedString& asTag, BGSSoundDescriptorForm* apDescriptor) const;
};

// src: PC_PDB_2019 0x1402df430
uint32_t SoundTagResolveFunctor::operator()(const BSFixedString& asTag, BGSSoundDescriptorForm* apDescriptor) const {
    TESForm* form = pForm;
    uint32_t* formIDPtr = pFormID;
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apDescriptor));
    *formIDPtr = formID;
    if (formID != 0 && form != nullptr) {
        TESFile* file = form->GetFile(-1);
        TESForm::AddCompileIndex(*formIDPtr, file);
        apDescriptor = BGSAudio::GetSoundDescriptor(*formIDPtr);
        if (apDescriptor == nullptr) {
            return 1;
        }
    }

    SoundTagTable* table = &pTagSet->table;
    uint32_t hash = CalcTagHash(asTag);
    NoOpPreviousValueFunctor noop;
    if (!FUN_1402df6f0(table, table->entries, hash, asTag, apDescriptor, noop)) {
        do {
            FUN_1402e0540(table);
        } while (!FUN_1402df6f0(table, table->entries, hash, asTag, apDescriptor, noop));
    }
    return 1;
}
}   // namespace f4m_1402df430

// @f4 0x1402df520
namespace f4m_1402df520 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_1402df430(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_1402df520(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_1402df430(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1402df520

// @f4 0x1402df5c0
namespace f4m_1402df5c0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1402df5c0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1402df5c0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_1402df5c0

// @f4 0x1402df630
namespace f4m_1402df630 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1402df630(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1402df630

// @f4 0x1402df6f0
namespace f4m_1402df6f0 {
typedef void* PtrT_1402df6f0;
struct FixedStr_1402df6f0 { const void* pData; };
extern "C" void FUN_141b41d70(FixedStr_1402df6f0* dst, const FixedStr_1402df6f0* src);
struct ScatterEntry_1402df6f0;
struct ScatterTable_1402df6f0;

extern "C" {
void FUN_1402e0110(ScatterEntry_1402df6f0* dst, ScatterEntry_1402df6f0* next, const FixedStr_1402df6f0* key, const PtrT_1402df6f0* value);
}
extern ScatterEntry_1402df6f0* FUN_1402e0390(ScatterTable_1402df6f0* table, ScatterEntry_1402df6f0* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1402df6f0 {
    FixedStr_1402df6f0 key;
    PtrT_1402df6f0 value;
    ScatterEntry_1402df6f0* next;

    __forceinline ScatterEntry_1402df6f0(ScatterEntry_1402df6f0* nextEntry, const FixedStr_1402df6f0& newKey, const PtrT_1402df6f0& newValue) {
        FUN_141b41d70(&key, &newKey); value = newValue; next = nextEntry;
    }
};

struct ScatterTable_1402df6f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402df6f0* sentinel;

    bool SetAt(ScatterEntry_1402df6f0* entries, uint32_t hash, const FixedStr_1402df6f0* key, const PtrT_1402df6f0* value);
};

// src: PC_PDB_2019 0x1402df6f0
bool ScatterTable_1402df6f0::SetAt(ScatterEntry_1402df6f0* entries, uint32_t hash, const FixedStr_1402df6f0* key, const PtrT_1402df6f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402df6f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402df6f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402df6f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1402df6f0* freeEntry = FUN_1402e0390(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1402df6f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1402e0110(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402df6f0), entry, sizeof(ScatterEntry_1402df6f0));
                        home->next = freeEntry;
                        FUN_1402e0110(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402df6f0

// @f4 0x1402df860
namespace f4m_1402df860 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402e0540(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402df6f0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402df860(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402df6f0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402e0540(table);
    }
}
}   // namespace f4m_1402df860

// @f4 0x1402df900
namespace f4m_1402df900 {
void FUN_1402dfa00(void* apThis);

void* FUN_1402df900(void* apThis)
{
	FUN_1402dfa00(apThis);
	return apThis;
}
}   // namespace f4m_1402df900

// @f4 0x1402df940
namespace f4m_1402df940 {
void FUN_1402dfa00(void*);

void* FUN_1402df940(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1402dfa00(ptr);
    return apArg1;
}
}   // namespace f4m_1402df940

// @f4 0x1402df980
namespace f4m_1402df980 {
void FUN_1402dfa00(void*);

void* FUN_1402df980(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1402dfa00(ptr);
    return apArg1;
}
}   // namespace f4m_1402df980

// @f4 0x1402df9c0
namespace f4m_1402df9c0 {
void FUN_1402dfa00(void* apThis);

void* FUN_1402df9c0(void* apThis)
{
	FUN_1402dfa00(apThis);
	return apThis;
}
}   // namespace f4m_1402df9c0

// @f4 0x1402dfa00
namespace f4m_1402dfa00 {
extern char DAT_1436e1180;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_1402dfa00(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436e1180;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_1402dfa00

// @f4 0x1402dfb00
namespace f4m_1402dfb00 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1402dfb00(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1402dfb00

// @f4 0x1402dfb30
namespace f4m_1402dfb30 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1402dfb30(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1402dfb30(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1402dfb30

// @f4 0x1402dfbf0
namespace f4m_1402dfbf0 {
class TESForm;
class BGSSoundTagSet;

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
ConcreteFormFactory<BGSSoundTagSet, 153>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(153, this);
}
}   // namespace f4m_1402dfbf0

// @f4 0x1402dfc70
namespace f4m_1402dfc70 {
extern "C" {
    void FUN_141b41ca0(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint64_t unk_field_4;
};

void* FUN_1402dfc70(void* self) {
    FUN_141b41ca0(self);
    ((TargetObject*)self)->unk_field_2 = 0;
    return self;
}
}   // namespace f4m_1402dfc70

// @f4 0x1402dfcd0
namespace f4m_1402dfcd0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1402e04b0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1402dfcd0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1402e04b0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1402dfcd0

// @f4 0x1402dfde0
namespace f4m_1402dfde0 {
class TESForm;
class BGSSoundTagSet;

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
ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory()
{
    FUN_140151c30(153);
    FUN_140151af0(this);
}
}   // namespace f4m_1402dfde0

// @f4 0x1402dfea0
namespace f4m_1402dfea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1402dfea0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1402dfea0

// @f4 0x1402dff00
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402dff00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSSoundTagSet;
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

ConcreteFormFactory<BGSSoundTagSet, 153>* FUN_1402dff00(ConcreteFormFactory<BGSSoundTagSet, 153>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dff00
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dff70
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402dff70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSSoundTagSet;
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

ConcreteFormFactory<BGSSoundTagSet, 153>* FUN_1402dff70(ConcreteFormFactory<BGSSoundTagSet, 153>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dff70
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dffe0
namespace f4m_1402dffe0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c6dd18[];
void FUN_1402dfcd0(void* ptr);
void FUN_140152030(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1402dffe0(void** self, uint32_t flags) {
    self[0] = DAT_142c6dd18;
    FUN_1402dfcd0(reinterpret_cast<uint8_t*>(self) + 40);
    FUN_140152030(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402dffe0
