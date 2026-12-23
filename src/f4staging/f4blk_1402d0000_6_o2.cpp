// src/f4staging/f4blk_1402d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <float.h>
#include <string.h>

// @f4 0x1402d6030
namespace f4m_1402d6030 {
struct BGSInstanceNamingRules_RuleData;  // BGSInstanceNamingRules::RuleData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>
struct BGSInstanceNamingRules_RuleDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSInstanceNamingRules_RuleDataArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 56  /* sizeof(BGSInstanceNamingRules::RuleData) */);
}
}   // namespace f4m_1402d6030

// @f4 0x1402d6070
namespace f4m_1402d6070 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1402d6070 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1402d6070(PointerArray_1402d6070* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1402d6070

// @f4 0x1402d62f0
namespace f4m_1402d62f0 {
class BSFixedString;
class TESFileArray;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

struct TESFileContainer {
    const TESFileArray* files;
};

class TESForm : public BaseFormComponent {
public:
    TESForm();

protected:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>* endEntry)
        : BSTDefaultScatterTable<Key, Value>(endEntry) {}
};

class BGSMaterialSwap : public TESForm {
public:
    struct Entry;
    BGSMaterialSwap();

private:
    enum { FORM_TYPE = 0x91 };
    BSTHashMap<BSFixedString, Entry> materialSwaps;
};

extern "C" const BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    DAT_1436e0eb0;

// src: PC_PDB_2019 0x1402d62f0
BGSMaterialSwap::BGSMaterialSwap() : materialSwaps(&DAT_1436e0eb0)
{
    static_assert(sizeof(BGSMaterialSwap) == 0x50, "material swap form layout");
    static_assert(offsetof(BGSMaterialSwap, cFormType) == 0x1a, "form type layout");
    cFormType = FORM_TYPE;
}
}   // namespace f4m_1402d62f0

// @f4 0x1402d6340
namespace f4m_1402d6340 {
extern "C" void* DAT_142c6d3c8;
extern "C" void FUN_1402d88d0(void);
extern "C" void FUN_1402d7780(void* self, void* fn, uint8_t flag);
extern "C" void FUN_140152030(void* self);

extern "C" void FUN_1402d6340(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c6d3c8;
    FUN_1402d7780(p + 0x28, reinterpret_cast<void*>(&FUN_1402d88d0), 1);
    FUN_140152030(self);
}
}   // namespace f4m_1402d6340

// @f4 0x1402d6380
namespace f4m_1402d6380 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NameEntry {
    BSFixedString key;
    BSFixedString value;
    uint64_t unk10;
    NameEntry* next;
};

void FUN_1402d88d0(NameEntry* entry, BSFixedString* value);

struct NameMap {
    void FUN_1402d6380();

    uint8_t unk00[0x2c];
    uint32_t capacity;
    uint32_t free;
    uint32_t freeIndex;
    uint8_t unk38[0x10];
    NameEntry* entries;
};

// Destroys every used entry and resets the free counters.
void NameMap::FUN_1402d6380() {
    NameEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                FUN_1402d88d0(entry, &entry->value);
                entry->next = 0;
                entry->value.~BSFixedString();
                entry->key.~BSFixedString();
            }
            ++entry;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1402d6380

// @f4 0x1402d6420
namespace f4m_1402d6420 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_CNAM = 0x4D414E43,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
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
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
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
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)
    BSFixedString* FUN_141b41d40(const char* string);             // constructor
    BSFixedString& FUN_141b41fc0(BSFixedString& other);           // move assignment
    void FUN_141b41e60();                                         // destructor
    void FUN_141b41ca0();                                         // default constructor
    uint32_t QLength() const;

    const char* m_data;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

struct NoOpPreviousValueFunctor
{
};

// src: RTTI (BGSMaterialSwap)
class BGSMaterialSwap : public TESForm
{
public:
    // src: symbol map (BGSMaterialSwap::Entry)
    struct Entry
    {
        BSFixedString m_swapMaterial;   // 00
        float m_colorRemappingIndex;    // 08
    };

    // src: symbol map (BSTScatterTable<BSFixedString, BGSMaterialSwap::Entry>)
    struct SwapTable
    {
        bool FUN_1402d7950(void* entries, uint32_t hash, const BSFixedString& key, const Entry& value,
                           NoOpPreviousValueFunctor& functor);    // SetAt
        void FUN_1402d8930();                                     // Rehash

        static uint32_t CalcHash(const BSFixedString& key)
        {
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
            return hash;
        }

        __forceinline void Insert(const BSFixedString& key, const Entry& value)
        {
            const uint32_t hash = CalcHash(key);
            NoOpPreviousValueFunctor functor;
            while (!FUN_1402d7950(m_entries, hash, key, value, functor))
                FUN_1402d8930();
        }

        uint8_t pad00[0x20];
        void* m_entries;    // 20
    };

    virtual bool Load(TESFile* file);
    void SetSwapMaterial(const BSFixedString& originalMaterial, const char* swapMaterial);
    void SetColorRemappingIndex(const BSFixedString& originalMaterial, float index);

    uint8_t pad20[0x28 - 0x20];
    SwapTable m_swapMap;    // 28
};

// src: symbol map (BGSMaterialSwap::Load)
bool BGSMaterialSwap::Load(TESFile* file)
{
    const uint8_t formType = file->FUN_1401312a0();
    char originalMaterial[0x104];
    memset(originalMaterial, 0, sizeof(originalMaterial));
    if (formType != 0x91)
        return false;
    FUN_140154520(file);
    FUN_140153d70(false);
    FormTypeScope outer(0x62);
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
        case CHUNK_BNAM: {
            file->FUN_1401317f0(originalMaterial, sizeof(originalMaterial));
            Entry entry;
            entry.m_swapMaterial.FUN_141b41ca0();
            entry.m_colorRemappingIndex = 3.402823466e+38F;
            BSFixedString key;
            m_swapMap.Insert(*key.FUN_141b41d40(originalMaterial), entry);
            key.FUN_141b41e60();
            entry.m_swapMaterial.FUN_141b41e60();
            break;
        }
        case CHUNK_SNAM: {
            char swapMaterial[0x104];
            file->FUN_1401317f0(swapMaterial, sizeof(swapMaterial));
            BSFixedString key;
            SetSwapMaterial(*key.FUN_141b41d40(originalMaterial), swapMaterial);
            key.FUN_141b41e60();
            break;
        }
        case CHUNK_CNAM: {
            float index = 3.402823466e+38F;
            file->FUN_1401317f0(&index, sizeof(index));
            BSFixedString key;
            SetColorRemappingIndex(*key.FUN_141b41d40(originalMaterial), index);
            key.FUN_141b41e60();
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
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
    outer.Restore();
    return true;
}
}   // namespace f4m_1402d6420

// @f4 0x1402d67e0
namespace f4m_1402d67e0 {
class BSFixedString {
public:
    const char *data;
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString &operator=(const BSFixedString &) throw();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
}

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

template <class Key, class Value, template<class, class> class Policy = BSTDefaultScatterTable>
class BSTHashMap {
public:
    struct Slot {
        Key key;
        Value value;
        Slot *next;
    };
    struct Iterator {
        Slot *cur;
        Slot *end;
        bool AtEmpty() const { return cur < end && !cur->next; }
    };
    unsigned char policyData[12];
    unsigned capacity, free, good;
    Slot *sentinel;
    void *policy;
    Slot *entries;

    static unsigned GetHash(const Key &key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
        return crc;
    }

    static __forceinline Slot *FindIn(Slot *table, unsigned mask, unsigned hash, const Key &key, const Slot *stop) {
        Slot *found = 0;
        if (table) {
            Slot *slot = &table[mask & hash];
            if (slot && slot->next) {
                do {
                    if (slot->key.data == key.data) {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != stop);
            }
        }
        return found;
    }
    __forceinline bool GetAtImpl(const Key &key, Value *apValue) const {
        // Q14: this guard leaves no code; it keeps the key's parameter home unshared (the CRC takes the fourth home)
        if (!apValue)
            return false;
        unsigned hash = GetHash(key);
        Slot *found = FindIn(entries, capacity - 1, hash, key, sentinel);
        bool result = found != 0;
        if (result)
            *apValue = found->value;
        return result;
    }
    __forceinline bool GetAt(const Key &key, Value &value) const {
        return GetAtImpl(key, &value);
    }

    template <class F>
    __forceinline void ForEach(F &f) const {
        Slot *it = 0, *last = 0;
        if (entries) {
            Iterator i;
            i.cur = entries;
            i.end = entries + capacity;
            while (i.AtEmpty())
                ++i.cur;
            it = i.cur;
            last = i.end;
        }
        Slot *end = entries ? entries + capacity : 0;
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end) {
            if (result != BSContainer::Continue)
                break;
            result = f(it->key, it->value.swap);
            do {
                ++it;
            } while (it < last && !it->next);
        }
    }
};

struct SwapLambda;
extern BSContainer::ForEachResult FUN_1402d6f00(SwapLambda *self, const BSFixedString &arcBasePattern,
                                                const BSFixedString &arkData) throw();

struct SwapLambda {
    const BSFixedString &arkPath;
    BSFixedString &arkResult;
    bool &abFound;
    __forceinline BSContainer::ForEachResult operator()(const BSFixedString &a, const BSFixedString &b) {
        return FUN_1402d6f00(this, a, b);
    }
};

class BGSMaterialSwap : public TESForm {
public:
    struct Entry {
        BSFixedString swap;
        float colorRemapIndex;
        Entry() : colorRemapIndex(3.402823466e+38f) {}
    };
    BSTHashMap<BSFixedString, Entry> SwapMap;
    bool GetSwapMaterial(const BSFixedString &arcBase, BSFixedString &arcSwap) const;
};

// src: PC_PDB_2019 0x1402d67e0
bool BGSMaterialSwap::GetSwapMaterial(const BSFixedString &arcBase, BSFixedString &arcSwap) const {
    bool bfound;
    Entry kdata;
    bfound = SwapMap.GetAt(arcBase, kdata);
    arcSwap = kdata.swap;
    if (!bfound) {
        SwapLambda lambda = {arcBase, arcSwap, bfound};
        SwapMap.ForEach(lambda);
    }
    return bfound;
}
}   // namespace f4m_1402d67e0

// @f4 0x1402d6990
namespace f4m_1402d6990 {
class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString&) throw();
    BSFixedString& operator<<(const char*) throw();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
}

extern bool FUN_1402d7950(void* self, void* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const void* aValue, void* arPreviousValueHandler) throw();
extern void FUN_1402d8930(void* self) throw();

template <class Key, class Value>
struct BSTScatterTableKernel {
    struct Slot {
        Key key;
        Value value;
        Slot* next;
    };
    struct NoOpPreviousValueFunctor {};
    struct const_iterator {
        const Slot* pEntry;
        const_iterator(const Slot* p = 0) : pEntry(p) {}
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
    };

    static unsigned GetHash(const Key& key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
        return crc;
    }

    // Forced inline: listing +0x0041..+0x00a4 inlines BSTScatterTable::find, GetAtImpl, and SetAt with no call.
    __forceinline const_iterator find(const Key& key) const {
        unsigned hash = GetHash(key);
        const Slot* found = 0;
        if (entries) {
            const Slot* slot = &entries[(capacity - 1) & hash];
            if (slot && slot->next) {
                do {
                    if (slot->key.data == key.data) {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != sentinel);
            }
        }
        return const_iterator(found);
    }

    __forceinline const_iterator end() const {
        return const_iterator(0);
    }

    __forceinline bool GetAtImpl(const Key& key, Value* apValue) const {
        // Null out-pointer guard folds away on &value and keeps key's parameter home unshared so rbx saves at [rsp+0x10] and the second CRC takes [rsp+0x78].
        if (!apValue)
            return false;
        const_iterator it = find(key);
        if (it != end()) {
            *apValue = it.pEntry->value;
            return true;
        }
        return false;
    }

    __forceinline bool GetAt(const Key& key, Value& value) const {
        return GetAtImpl(key, &value);
    }

    __forceinline void SetAtImpl(const Key& key, const Value* apValue) {
        if (!apValue)
            return;
        unsigned hash = GetHash(key);
        NoOpPreviousValueFunctor kPrevious;
        while (!FUN_1402d7950(this, entries, hash, key, apValue, &kPrevious))
            FUN_1402d8930(this);
    }

    __forceinline void SetAt(const Key& key, const Value& value) {
        SetAtImpl(key, &value);
    }

    unsigned char policyTail[4];
    unsigned capacity, free, good;
    Slot* sentinel;
    void* policy;
    Slot* entries;
};

struct BSTHashMapPolicy {
    unsigned char policyHead[8];
};

template <class Key, class Value, template <class, class> class Policy = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapPolicy, public BSTScatterTableKernel<Key, Value> {};

class BGSMaterialSwap : public TESForm {
public:
    struct Entry {
        BSFixedString swap;
        float colorRemapIndex;
        Entry() : colorRemapIndex(3.402823466e+38f) {}
    };
    BSTHashMap<BSFixedString, Entry> SwapMap;
    void SetSwapMaterial(const BSFixedString& arcBaseMaterial, const char* apSwapMaterial);
};

// src: PC_PDB_2019 0x1402d6990
void BGSMaterialSwap::SetSwapMaterial(const BSFixedString& arcBaseMaterial, const char* apSwapMaterial) {
    Entry kentry;
    SwapMap.GetAt(arcBaseMaterial, kentry);
    kentry.swap << apSwapMaterial;
    SwapMap.SetAt(arcBaseMaterial, kentry);
}
}   // namespace f4m_1402d6990

// @f4 0x1402d6bb0
namespace f4m_1402d6bb0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    BSFixedString& operator=(const char* apString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }
    void FUN_141b41ca0();                                         // default constructor
    void FUN_141b41e60();                                         // destructor

    void* pData;                // 00 (BSStringPool::Entry*)
};

// The value a string key is hashed by (its pool entry).  src: reasoned name
inline uint64_t GetHashValue(const BSFixedString& arKey)
{
    return (uint64_t)arKey.pData;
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
        BSCRC32::GenerateCRC(hash, GetHashValue(arKey), 0);
        return hash;
    }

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

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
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
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class BGSMaterialSwap : public TESForm
{
public:
    // src: PC_PDB_2019 (BGSMaterialSwap::Entry)
    struct Entry
    {
        // Default entry: no swap, no color remapping.  src: reasoned name
        void Construct()
        {
            SwapMaterial.FUN_141b41ca0();
            fColorRemappingIndex = FLT_MAX;
        }

        BSFixedString SwapMaterial;     // 00
        float fColorRemappingIndex;     // 08
    };

    typedef BSTScatterTableTraits<BSFixedString, Entry, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, Entry,
                                                                                    BSTScatterTableDefaultKVStorage> >,
                                  8>
        SwapTraits;

    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, Entry, BSTDefaultScatterTable>; layout from the code)
    struct SwapHashMap
    {
        uint8_t pad00[0x08];
        BSTScatterTable<SwapTraits> m_table;    // 08
    };

    void SetColorRemappingIndex(const BSFixedString& arcBaseMaterial, float afIndex);

    SwapHashMap SwapMap;            // 20
};

// src: PC_PDB_2019 0x1402d6bb0
void BGSMaterialSwap::SetColorRemappingIndex(const BSFixedString& arcBaseMaterial, float afIndex)
{
    Entry kentry;
    kentry.Construct();
    SwapMap.m_table.GetAt(arcBaseMaterial, kentry);
    kentry.fColorRemappingIndex = afIndex;
    SwapMap.m_table.SetAt(arcBaseMaterial, kentry);
    kentry.SwapMaterial.FUN_141b41e60();
}
}   // namespace f4m_1402d6bb0
