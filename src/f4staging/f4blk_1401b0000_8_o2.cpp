// src/f4staging/f4blk_1401b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x1401b81a0
namespace f4m_1401b81a0 {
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

extern ScatterEntry* FUN_1401b7140(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1401b81a0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1401b7140(table, entries);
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
}   // namespace f4m_1401b81a0

// @f4 0x1401b82f0
namespace f4m_1401b82f0 {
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

extern HashEntry* FUN_1401b71a0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1401b82f0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1401b71a0(table, entries);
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
}   // namespace f4m_1401b82f0

// @f4 0x1401b8440
namespace f4m_1401b8440 {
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

extern HashEntry* FUN_1401b7200(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1401b8440(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1401b7200(table, entries);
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
}   // namespace f4m_1401b8440

// @f4 0x1401b8590
namespace f4m_1401b8590 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1401b8590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1401b4d80(HashMap_1401b8590* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1401b7540(HashMap_1401b8590* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1401b8590(HashMap_1401b8590* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1401b4d80(map, map->entries, hash, key, value, &existed))
    {
        FUN_1401b7540(map);
    }
}
}   // namespace f4m_1401b8590

// @f4 0x1401b8620
namespace f4m_1401b8620 {
struct HashMap_1401b8620
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1401b4ef0(HashMap_1401b8620* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1401b7650(HashMap_1401b8620* map);

void FUN_1401b8620(HashMap_1401b8620* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1401b4ef0(map, map->entries, keyHash, key, value, &result))
        FUN_1401b7650(map);
}
}   // namespace f4m_1401b8620

// @f4 0x1401b86b0
namespace f4m_1401b86b0 {
struct HashMap_1401b86b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1401b5060(HashMap_1401b86b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1401b7760(HashMap_1401b86b0* map);

void FUN_1401b86b0(HashMap_1401b86b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1401b5060(map, map->entries, keyHash, key, value, &result))
        FUN_1401b7760(map);
}
}   // namespace f4m_1401b86b0

// @f4 0x1401b8850
namespace f4m_1401b8850 {
struct VisibilityEntry;

struct VisibilityTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const VisibilityEntry* endMarker;
    void* allocator;
    VisibilityEntry* entries;
    void* storageContext;

    void Initialize(const VisibilityEntry* marker)
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
        entries = 0;
        endMarker = marker;
    }
};

struct BGSObjectVisibilityManager
{
    const void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t version;
    uint8_t formType;
    uint64_t singletonState;
    VisibilityTable hiddenObjects;
    VisibilityTable visibleObjects;
};

extern const void* const DAT_142c5d028[];
extern const VisibilityEntry DAT_1436d9614;
extern const VisibilityEntry DAT_1436d9618;

void FUN_140151e30(BGSObjectVisibilityManager* form);
void FUN_140154800(BGSObjectVisibilityManager* form, uint32_t formId, bool releaseOldId);

BGSObjectVisibilityManager* FUN_1401b8850(BGSObjectVisibilityManager* manager)
{
    FUN_140151e30(manager);
    manager->vtable = DAT_142c5d028;
    manager->hiddenObjects.Initialize(&DAT_1436d9614);
    manager->visibleObjects.Initialize(&DAT_1436d9618);
    manager->formType = 0x9e;
    FUN_140154800(manager, 0x27, true);
    return manager;
}
}   // namespace f4m_1401b8850

// @f4 0x1401b88c0
namespace f4m_1401b88c0 {
struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* DAT_142c5d028[];
void FUN_1401b8b50(Object* apThis);
void FUN_1401ba780(void* apThis);
void FUN_1401ba6c0(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_1401b88c0(Object* apThis)
{
	apThis->pVtable = DAT_142c5d028;
	FUN_1401b8b50(apThis);
	FUN_1401ba780(&apThis->k58);
	FUN_1401ba6c0(&apThis->k28);
	FUN_140152030(apThis);
}
}   // namespace f4m_1401b88c0

// @f4 0x1401b8900
namespace f4m_1401b8900 {
template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry;
template<class K, class V, template<class, class> class S, class Hash, class Alloc, int InitialSize>
struct BSTScatterTableTraits {
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
public:
    struct NoOpPreviousValueFunctor {};
    template<class F> bool SetAt(typename Traits::Entry*, unsigned, const typename Traits::Key&,
                                 const typename Traits::Value&, F&);
    unsigned uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};

template<class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
    friend class BGSObjectVisibilityManager;
    void Rehash();
public:
    typename Traits::Entry* pTable;
};

template<class K, class V> struct BSTDefaultScatterTable : BSTScatterTableBase<
    BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

template<class K, class V, class Table> struct BSTHashMapTraits {};
template<class K, class V, template<class, class> class Table> class BSTHashMap {
public:
    BSTHashMapTraits<K, V, Table<K, V> > traits;
    Table<K, V> table;
};

struct FORM {
    unsigned form, length, flags, iFormID, iVersionControl;
    unsigned short sFormVersion, sVCVersion;
};

class TESObjectCELL;
class TESFile {
public:
    unsigned m_lastError;
    TESFile* pThreadSafeParent;
    BSTHashMap<unsigned, TESFile*, BSTDefaultScatterTable> ThreadSafeFileMap;
    void *spPageCache, *m_pLockedFile, *m_pFile, *pFormUserDataBitArray, *pFormVersionBitArray, *pFormIDBitArray;
    char m_Filename[260], m_Path[260];
    char* m_pBuffer;
    unsigned m_uiBufferAllocSize, m_firstCellOffset, m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned m_actualChunkSize;

    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void*, unsigned);
    bool NextChunk();
};

namespace BSStreamer {
    class ScrapAllocator {
    public:
        unsigned char* BufferA;
        unsigned uiSize;
    protected:
        void Allocate();
        void Free();
    };
    template<class Allocator> class BaseT : public Allocator {
    public:
        unsigned char* pLoc;
        unsigned short usVersion;
    };
    class ScrapStreamer : public BaseT<ScrapAllocator> {
    public:
        using ScrapAllocator::Allocate;
        using ScrapAllocator::Free;
    };
}

namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
extern void FUN_140154520(TESForm*, TESFile*);
extern void FUN_140153d70(TESForm*, bool);
extern void FUN_1401549f0(unsigned&, TESFile*);

class BGSObjectVisibilityManager : public TESForm {
public:
    struct ObjectVisibilityData {
        NiPoint3 Min, Max;
    };
    BSTHashMap<unsigned, ObjectVisibilityData, BSTDefaultScatterTable> ObjectVisibilityMap;
    virtual bool Load(TESFile*);
};

// src: PC_PDB_2019 0x1401b8900
bool BGSObjectVisibilityManager::Load(TESFile* apFile)
{
    bool loaded = true;
    if (static_cast<unsigned char>(apFile->GetTESForm()) != 0x9e) {
        loaded = false;
    } else {
        FUN_140154520(this, apFile);
        FUN_140153d70(this, false);
        unsigned uicurrentObjectID = 0;
        CHUNK_ID chunk;
        while ((chunk = apFile->GetTESChunk()) != 0) {
            switch (chunk) {
            case 'XDNI':
                apFile->GetChunkData(&uicurrentObjectID, sizeof(uicurrentObjectID));
                FUN_1401549f0(uicurrentObjectID, apFile);
                break;
            case 'ATAD': {
                ObjectVisibilityData data = {
                    {DAT_145c08da0, DAT_145c08da4, DAT_145c08da8},
                    {DAT_145c08da0, DAT_145c08da4, DAT_145c08da8}
                };
                BSStreamer::ScrapStreamer reader;
                reader.uiSize = apFile->m_actualChunkSize;
                reader.Allocate();
                reader.pLoc = reader.BufferA;
                reader.usVersion = apFile->m_currentform.sFormVersion;
                if (apFile->GetChunkData(reader.BufferA, reader.uiSize)) {
                    unsigned char* dest = reinterpret_cast<unsigned char*>(&data.Min);
                    for (size_t n = sizeof(data.Min); n; --n)
                        *dest++ = *reader.pLoc++;
                    dest = reinterpret_cast<unsigned char*>(&data.Max);
                    for (size_t n = sizeof(data.Max); n; --n)
                        *dest++ = *reader.pLoc++;
                }
                reader.Free();
                unsigned crc;
                BSCRC32::GenerateCRC(crc, uicurrentObjectID, 0);
                const unsigned hash = crc;
                auto& table = ObjectVisibilityMap.table;
                BSTDefaultScatterTable<unsigned, ObjectVisibilityData>::NoOpPreviousValueFunctor functor;
                while (!table.SetAt(table.pTable, hash, uicurrentObjectID, data, functor))
                    table.Rehash();
                break;
            }
            }
            if (!apFile->NextChunk())
                break;
        }
    }
    return loaded;
}
}   // namespace f4m_1401b8900

// @f4 0x1401b8b10
namespace f4m_1401b8b10 {
// src: PC_PDB_2019 0x1401b8b10

void SetDwordBitAt10Mask8(uint32_t* apFlagsOwner, bool abSet);

// Result of walking the visibility table (returned through a hidden pointer, unused here).
struct VisibilityWalkResult
{
    VisibilityWalkResult();
    uint32_t uiVisited;
};

struct ObjectVisibilityTable
{
    VisibilityWalkResult FUN_1401b9810();
};

class BGSObjectVisibilityManager
{
public:
    virtual void InitItemImpl();

    bool IsInitialized() const { return ((uiFormFlags >> 3) & 1) != 0; }

    void* pTESFormPadding08;
    uint32_t uiFormFlags;                         // 0x10
    uint32_t uiFormID;                            // 0x14
    uint64_t uiFormData18;                        // 0x18
    uint64_t uiSingleton20;                       // 0x20
    ObjectVisibilityTable ObjectVisibilityMap;    // 0x28
};

void BGSObjectVisibilityManager::InitItemImpl()
{
    if (!IsInitialized())
    {
        ObjectVisibilityMap.FUN_1401b9810();
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(this), true);
    }
}
}   // namespace f4m_1401b8b10

// @f4 0x1401b8b50
namespace f4m_1401b8b50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct EntryValue;

// One slot of the table; an unused slot has no next pointer.
struct TableEntry
{
    uint32_t key;
    uint32_t value[7];
    TableEntry* next;
};

void FUN_1401bb220(TableEntry* entry, uint32_t* value);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct TableOwner
{
    uint8_t reserved00[0x28];
    uint32_t reserved28;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    TableEntry* sentinel;
    uint64_t allocator;
    TableEntry* entries;

    void FUN_1401b8b50();
};

// Destroys every used entry, releases the entry storage and leaves the table empty.
void TableOwner::FUN_1401b8b50()
{
    if (entries)
    {
        TableEntry* entry = entries;
        for (uint32_t remaining = capacity; remaining;)
        {
            --remaining;
            if (entry->next)
            {
                FUN_1401bb220(entry, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
    }
    growth = 0;
}
}   // namespace f4m_1401b8b50
