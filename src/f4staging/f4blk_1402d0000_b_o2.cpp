// src/f4staging/f4blk_1402d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1402db150
namespace f4m_1402db150 {
extern float DAT_1436e1068;

float FUN_1402db150(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    const float value4 = DAT_1436e1068;
    *reinterpret_cast<float*>(arg1 + 0x98) = value4;
    return value4;
}
}   // namespace f4m_1402db150

// @f4 0x1402db180
namespace f4m_1402db180 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

class BGSKeyword;
class BGSSoundDescriptorForm;

struct SoundKeywordEntry {
    BGSKeyword* key;
    SoundKeywordEntry* next;
};

struct SoundReverbEntry {
    unsigned int key;
    BGSSoundDescriptorForm* value;
    SoundReverbEntry* next;
};

extern "C" void FUN_1402de0b0(BGSKeyword* const& key, BGSKeyword* const& value);
extern "C" void FUN_1402de0a0(const unsigned int& key, BGSSoundDescriptorForm* const& value);

struct SoundKeywordTable {
    uint32_t allocatorState;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;

    void ResetFreeEntries()
    {
        freeCount = 0;
        lastFree = 0;
    }
    const SoundKeywordEntry* terminator;
    uint64_t allocator;
    SoundKeywordEntry* entries;
};

struct SoundReverbTable {
    uint32_t allocatorState;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    const SoundReverbEntry* terminator;
    uint64_t allocator;
    SoundReverbEntry* entries;
};

class BGSSoundKeywordMapping {
    unsigned char formData[0x20];
    SoundKeywordTable soundKeywords;
    unsigned char keywordTablePadding[8];
    SoundReverbTable reverbs;

public:
    virtual void ClearData();
};

// src: PC_PDB_2019 0x1402db180
void BGSSoundKeywordMapping::ClearData()
{
    if (soundKeywords.entries) {
        SoundKeywordEntry* entry = soundKeywords.entries;
        for (uint32_t remaining = soundKeywords.size; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                FUN_1402de0b0(entry->key, entry->key);
                entry->next = nullptr;
            }
        }
        SoundKeywordEntry* storage = soundKeywords.entries;
        MemoryManager::GetSingleton()->Deallocate(storage, false);
        soundKeywords.size = 0;
        soundKeywords.entries = nullptr;
    } else {
        soundKeywords.size = 0;
    }
    soundKeywords.ResetFreeEntries();

    if (reverbs.entries) {
        SoundReverbEntry* entry = reverbs.entries;
        for (uint32_t remaining = reverbs.size; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                FUN_1402de0a0(entry->key, entry->value);
                entry->next = nullptr;
            }
        }
        SoundReverbEntry* storage = reverbs.entries;
        MemoryManager::GetSingleton()->Deallocate(storage, false);
        reverbs.entries = nullptr;
        reverbs.size = 0;
    } else {
        reverbs.size = 0;
    }
    reverbs.lastFree = reverbs.freeCount = reverbs.size;
}
}   // namespace f4m_1402db180

// @f4 0x1402db2b0
namespace f4m_1402db2b0 {
// src: RTTI (BGSSoundKeywordMapping, vtable slot 9). Loads a sound keyword
// mapping record from the plugin file: reads every chunk, adding keywords to
// a set and reverb-class sounds to a map.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);
void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

static inline uint32_t HashFormKey(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

static inline uint32_t HashReverbKey(uint32_t key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

struct KeywordSetEntry
{
    uint64_t key;
    KeywordSetEntry* next;
};

struct KeywordSet
{
    void FUN_1402de2b0();

    KeywordSetEntry* GetFreeEntry()
    {
        KeywordSetEntry* result = 0;
        if (freeCount) {
            do {
                freeIndex = (freeIndex - 1) & (capacity - 1);
                KeywordSetEntry* entry = &entries[freeIndex];
                if (!entry->next)
                    result = entry;
            } while (!result);
            --freeCount;
        }
        return result;
    }

    void Insert(uint64_t key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        for (;;) {
            KeywordSetEntry* table = entries;
            if (table) {
                KeywordSetEntry* bucket = &table[size_t(hash) & (capacity - 1)];
                if (!bucket->next) {
                    bucket->key = key;
                    bucket->next = sentinel;
                    --freeCount;
                    return;
                }
                KeywordSetEntry* entry = bucket;
                do {
                    if (entry->key == key)
                        return;
                    entry = entry->next;
                } while (entry != sentinel);
                KeywordSetEntry* freeEntry = GetFreeEntry();
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    KeywordSetEntry* home = &table[size_t(residentHash) & (capacity - 1)];
                    if (bucket == home) {
                        freeEntry->key = key;
                        freeEntry->next = bucket->next;
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket)
                            home = home->next;
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        bucket->next = sentinel;
                        bucket->key = key;
                    }
                    return;
                }
            }
            FUN_1402de2b0();
        }
    }

    uint32_t unk00;
    uint32_t capacity;           // +0x04
    uint32_t freeCount;          // +0x08
    uint32_t freeIndex;          // +0x0c
    KeywordSetEntry* sentinel;   // +0x10
    uint64_t unk18;
    KeywordSetEntry* entries;    // +0x20
};

struct ReverbEntry
{
    uint32_t key;
    uint32_t value;
};

struct ReverbMap
{
    bool FUN_1402dc8c0(void* table, uint32_t hash, const uint32_t* key, const uint64_t* value, bool* inserted);
    void FUN_1402de1a0();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void*    sentinel;
    uint64_t unk18;
    void*    entries;            // +0x20
};

class SoundFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    void FUN_140154230(TESFile* file);
    void FUN_1401544d0(TESFile* file);
    void FUN_140154520(TESFile* file);
    void FUN_140153d70(uint32_t value);

    uint64_t unk08[4];
};

class BGSSoundKeywordMapping : public SoundFormPart
{
public:
    bool FUN_1402db2b0(TESFile* file);

    KeywordSet keywords;         // +0x28
    uint64_t unk50;
    ReverbMap reverbSounds;      // +0x58
    uint64_t sound;              // +0x80
    uint64_t exteriorSound;      // +0x88
    uint64_t indoorSound;        // +0x90
    uint32_t chance;             // +0x98
};

int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1402dc5e0(TESFile* file, ReverbEntry* entry);

bool BGSSoundKeywordMapping::FUN_1402db2b0(TESFile* file)
{
    uint32_t value = 0;
    FUN_140154520(file);
    FUN_140153d70(0);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 'MANK':
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                uint64_t key = value;
                KeywordSet* set = &keywords;
                uint32_t hash = HashFormKey(key);
                for (;;) {
                    KeywordSetEntry* table = set->entries;
                    if (table) {
                        KeywordSetEntry* bucket = &table[size_t(hash) & (set->capacity - 1)];
                        if (!bucket->next) {
                            KeywordSetEntry* end = set->sentinel;
                            bucket->key = key;
                            bucket->next = end;
                            --set->freeCount;
                            goto inserted;
                        }
                        KeywordSetEntry* entry = bucket;
                        do {
                            if (entry->key == key)
                                goto inserted;
                            entry = entry->next;
                        } while (entry != set->sentinel);
                        KeywordSetEntry* freeEntry = set->GetFreeEntry();
                        if (freeEntry) {
                            KeywordSetEntry* home = &table[size_t(HashFormKey(bucket->key)) & (set->capacity - 1)];
                            if (bucket == home) {
                                KeywordSetEntry* next = bucket->next;
                                freeEntry->key = key;
                                freeEntry->next = next;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                                home->next = freeEntry;
                                bucket->next = set->sentinel;
                                bucket->key = key;
                            }
                            goto inserted;
                        }
                    }
                    set->FUN_1402de2b0();
                }
            inserted:;
            }
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 'DAMV':
            FUN_140154230(file);
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                context.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'MAND':
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                sound = value;
            }
            break;
        case 'MANE':
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                exteriorSound = value;
            }
            break;
        case 'MANV':
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                indoorSound = value;
            }
            break;
        case 'MANT':
            FUN_1401317f0(file, &chance, 4);
            break;
        case 'MANR':
            {
                ReverbEntry entry = { 0, 0 };
                FUN_1402dc5e0(file, &entry);
                uint64_t reverb = entry.value;
                uint32_t hash = HashReverbKey(entry.key);
                bool inserted;
                while (!reverbSounds.FUN_1402dc8c0(reverbSounds.entries, hash, &entry.key, &reverb, &inserted))
                    reverbSounds.FUN_1402de1a0();
            }
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'PCTS':
            FUN_1401544d0(file);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_1402db2b0

// @f4 0x1402dbbf0
namespace f4m_1402dbbf0 {
struct TESForm;
struct TESFile;
struct NoOpPreviousValueFunctor_1402dbbf0 {};

extern "C" void* DAT_1436cb140;
extern "C" void* DAT_1436cdf48;
extern "C" TESFile* FUN_140153690(TESForm* form, int32_t fileIndex);
extern "C" void FUN_1401549f0(uint32_t* formID, TESFile* file);
extern "C" TESForm* FUN_140152c90(uint32_t formID);
extern "C" void* FUN_142936c62(void* object, int32_t baseOffset, void* sourceType, void* targetType, int32_t isReference);
extern "C" void FUN_141b10830(uint32_t* out, TESForm* form, int32_t flags);
extern "C" bool FUN_1402dca30(void* self, void* list, uint32_t formID, TESForm** first, TESForm** second, struct NoOpPreviousValueFunctor_1402dbbf0* scratch);
extern "C" void FUN_1402de2b0(void* self);

struct Iterable_1402dbbf0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Wrapper_1402dbbf0
{
    void* unk00;
    Iterable_1402dbbf0 item;
};

struct Owner_1402dbbf0
{
    TESForm* form;
    Wrapper_1402dbbf0* wrapper;
};

int FUN_1402dbbf0(Owner_1402dbbf0* owner, TESForm* keyword)
{
    TESForm* ownerForm = owner->form;
    uint32_t formID = (uint32_t)(uint64_t)keyword;

    if (formID != 0 && ownerForm != 0)
    {
        TESFile* file = FUN_140153690(ownerForm, -1);
        FUN_1401549f0(&formID, file);
        keyword = (TESForm*)FUN_142936c62(FUN_140152c90(formID), 0, &DAT_1436cb140, &DAT_1436cdf48, 0);
        if (keyword == 0)
            return 1;
    }

    Iterable_1402dbbf0* item = &owner->wrapper->item;
    uint32_t resolved;
    FUN_141b10830(&resolved, keyword, 0);
    uint32_t id = resolved;

    NoOpPreviousValueFunctor_1402dbbf0 scratch;
    while (!FUN_1402dca30(item, item->unk20, id, &keyword, &keyword, &scratch))
        FUN_1402de2b0(item);

    return 1;
}
}   // namespace f4m_1402dbbf0

// @f4 0x1402dbd20
namespace f4m_1402dbd20 {
class TESFile;
class BGSSoundDescriptorForm;
class TESForm
{
public:
    TESFile* GetFile(int);
    static void AddCompileIndex(unsigned int&, TESFile*);
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage;
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef K key_type;
    typedef V value_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    struct NoOpPreviousValueFunctor {};
    template <class F>
    bool SetAt(typename Traits::entry_type*, unsigned int, const typename Traits::key_type&,
               const typename Traits::value_type&, F&);

    unsigned int uiSize;                       // guess
    unsigned int uiFree;                       // guess
    unsigned int uiLastFree;                   // guess
    typename Traits::entry_type* pTerminator;  // guess
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    void Rehash();
    typename Traits::allocator_type allocator;
    typename Traits::entry_type* pTable;

public:
    // Name is a guess; the symbols have no out-of-line copy.
    void InsertHashedKey(unsigned int hashKey, const typename Traits::key_type& key, const typename Traits::value_type& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, hashKey, 0);
        const unsigned int hash = crc;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        while (!this->SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
};

typedef BSTScatterTableEntry<unsigned int, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage> SoundEntry;
typedef BSTScatterTableTraits<unsigned int, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SoundEntry>, 8> SoundTraits;

// The real map type is not in the symbols: the table argument is a stand-in.
template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

typedef BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSSoundDescriptorForm*,
    BSTScatterTableBase<SoundTraits> > > SoundMap;

// The capture member names are inferred.
struct SoundMapCapture
{
    unsigned int& formID;
    TESForm* form;
    SoundMap& map;
};

// src: PC_PDB_2019 0x1402dbd20
int FUN_1402dbd20(const SoundMapCapture& capture, unsigned int auiKey, BGSSoundDescriptorForm* apDescriptor)
{
    const unsigned int key = auiKey;
    const unsigned int rawID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apDescriptor));
    TESForm* form = capture.form;
    unsigned int& id = capture.formID;
    id = rawID;
    if (rawID && form)
    {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        apDescriptor = BGSAudio::GetSoundDescriptor(id);
        if (!apDescriptor)
            return 1;
    }
    capture.map.InsertHashedKey(key, auiKey, apDescriptor);
    return 1;
}
}   // namespace f4m_1402dbd20

// @f4 0x1402dbe10
namespace f4m_1402dbe10 {
struct Object;
struct Type1_0;
struct Elem2_8;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem2_8
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned int FUN_14082f400(unsigned __int64);

unsigned int FUN_1402dbe10(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int r0 = FUN_14082f400(auiArg1);
	Type1_0* v0 = (Type1_0*)apThis->p0;
	unsigned int v1 = v0->k0.capacity;
	unsigned int v2 = (unsigned int)r0;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->p0->k0);
	unsigned int r1 = v0->k18.AddUninitialized(kLocalm18, v1, 0x10);
	if ((unsigned int)r1 != 0xffffffff)
	{
	Elem2_8* v3 = (Elem2_8*)&((Elem2_8*)v0->k0.data)[(unsigned __int64)((unsigned int)r1)];
	if (v3)
	{
	v3->u0 = v2;
	v3->u8 = auiArg1;
	}
	}
	return 1;
}
}   // namespace f4m_1402dbe10

// @f4 0x1402dbed0
namespace f4m_1402dbed0 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_1402dbed0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Source_1402dbed0
{
    char pad00[8];
    void* value;                // 0x08
};

struct Holder_1402dbed0
{
    ScrapArray_1402dbed0* array;

    int FUN_1402dbed0(Source_1402dbed0* source);
};

int Holder_1402dbed0::FUN_1402dbed0(Source_1402dbed0* source)
{
    ScrapArray_1402dbed0* a = array;
    uint32_t capacity = a->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(a);
    uint32_t index = a->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
        new (a->data + index) void*(source->value);
    return 1;
}
}   // namespace f4m_1402dbed0

// @f4 0x1402dbf40
namespace f4m_1402dbf40 {
class BGSKeyword;

struct Element_1402dbf40
{
    Element_1402dbf40(uint32_t aKey, const BGSKeyword* aKeyword) : key(aKey), keyword(aKeyword) {}

    uint32_t key;                   // 0x00
    const BGSKeyword* keyword;      // 0x08
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                     // 0x00
    Element_1402dbf40* data;        // 0x08
    uint32_t capacity;              // 0x10
};

class ScrapArray_1402dbf40 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;              // 0x18
};

uint32_t FUN_1402dbf40(ScrapArray_1402dbf40* array, uint32_t aP0, const BGSKeyword* aP1)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_1402dbf40));
    if (index != 0xffffffff)
        new (array->data + index) Element_1402dbf40(aP0, aP1);
    return index;
}
}   // namespace f4m_1402dbf40

// @f4 0x1402dbfb0
namespace f4m_1402dbfb0 {
// addr: 0x140830ab0
// src: public PC_PDB_2019 0x140830ab0 symbol name
// ArrayPartitionRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda>,BSScrapArrayAllocator>
// The sort functor is inlined: it compares the tuple keys as a signed difference.

namespace BSTArrayInternal
{
    void SwapElements(void* apA, void* apB, void* apTemp, unsigned int auiSize);
}

class BGSKeyword;

struct KeywordTuple_140830ab0
{
    unsigned int first;
    const BGSKeyword* second;
};

struct KeywordTupleArray_140830ab0
{
    void* pAllocator;
    KeywordTuple_140830ab0* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

struct KeywordTupleCompare_140830ab0
{
};

unsigned int FUN_1402dbfb0(KeywordTupleArray_140830ab0& arArray, KeywordTupleCompare_140830ab0& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char temp[16];
    unsigned int low = aiLowIndex;
    const KeywordTuple_140830ab0& pivot = arArray.pData[aiLowIndex];
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && (int)(pivot.first - arArray.pData[high].first) > 0) {
            --high;
        }
        while (low < high && (int)(pivot.first - arArray.pData[low].first) <= 0) {
            ++low;
        }
        if (low < high) {
            BSTArrayInternal::SwapElements(&arArray.pData[low], &arArray.pData[high], temp, sizeof(KeywordTuple_140830ab0));
        }
    }
    BSTArrayInternal::SwapElements(&arArray.pData[aiLowIndex], &arArray.pData[high], temp, sizeof(KeywordTuple_140830ab0));
    return high;
}
}   // namespace f4m_1402dbfb0
