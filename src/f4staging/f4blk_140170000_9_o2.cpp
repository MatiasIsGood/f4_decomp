// src/f4staging/f4blk_140170000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1401791d0
namespace f4m_1401791d0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

extern char DAT_1436d858c[];   // the end-of-chain marker of every scatter table

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel() : size(0), freeCount(0), lastFree(0), sentinel(reinterpret_cast<Entry*>(DAT_1436d858c)) {}

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14017b8d0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() { this->entries = 0; }

    bool GetAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        typename Kernel::Entry* entry = this->Find(this->entries, Traits::Hasher::Hash(key), key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) { return table.GetAt(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESFile;

class TESForm;
class TESObjectCELL;
class TESWorldSpace;

class BGSConstructFormsMap;

class BGSConstructFormsInFileMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructFormsInFileMap() : unk30(0), unk38(0), iCount(0) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    uint64_t unk30;
    uint64_t unk38;
    unsigned int iCount;
};

class BGSConstructFormsInAllFilesMap : public BSTHashMap<TESFile*, BGSConstructFormsInFileMap*> {
public:
    void AddReference(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, unsigned int aiRefID, unsigned int aiFlags);

protected:
    TESFile* GetFileForFormID(unsigned int aiFormID) const;

public:

    uint64_t unk30[9];
    unsigned int iCount;
};

// src: PC_PDB_2019 0x1401791d0
void BGSConstructFormsInAllFilesMap::AddReference(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, unsigned int aiRefID, unsigned int aiFlags)
{
    if (apWorldSpace) {
        TESFile* pfile = GetFileForFormID(aiRefID);
        if (pfile) {
            BGSConstructFormsInFileMap* pformsInFileMap;
            if (!GetAt(pfile, pformsInFileMap)) {
                pformsInFileMap = new BGSConstructFormsInFileMap;
                SetAt(pfile, pformsInFileMap);
            }
            pformsInFileMap->AddCellForm(apWorldSpace, aiCellX, aiCellY, 0, aiRefID, aiFlags);
            ++iCount;
        }
    }
}
}   // namespace f4m_1401791d0

// @f4 0x1401793e0
namespace f4m_1401793e0 {
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad00[0x1a];
    uint8_t formType;   // 0x3f cell, 0x4a worldspace
};

class TESObjectCELL : public TESForm {};
class TESWorldSpace : public TESForm {};

struct UnloadedRefData {
    uint32_t iRefID;
    uint32_t iParentSpaceID;
    uint32_t uiCellKey;   // high 16 bits: cell x, low 16 bits: cell y
};

class BGSConstructFormsInAllFilesMap {
public:
    void AddReference(TESObjectCELL* apCell, uint32_t aiRefID, uint32_t aiFlags);
    void AddReference(TESWorldSpace* apWorld, int32_t aiCellX, int32_t aiCellY, uint32_t aiRefID, uint32_t aiFlags);
    void AddReference(const UnloadedRefData* apUnloadedRefData, uint32_t aiFlags);

    uint8_t hashMap[0x30];
    uint8_t ConstructedForms[0x48];
    uint32_t iCount;
};

// src: PC_PDB_2019 0x1401793e0
void BGSConstructFormsInAllFilesMap::AddReference(const UnloadedRefData* apUnloadedRefData, uint32_t aiFlags)
{
    TESForm* pParent = TESForm::GetFormByNumericID(apUnloadedRefData->iParentSpaceID);
    if (pParent) {
        if (pParent->formType == 0x3f) {
            AddReference(static_cast<TESObjectCELL*>(pParent), apUnloadedRefData->iRefID, aiFlags);
        } else if (pParent->formType == 0x4a) {
            uint32_t uiCellKey = apUnloadedRefData->uiCellKey;
            AddReference(static_cast<TESWorldSpace*>(pParent), static_cast<int16_t>(uiCellKey >> 16), static_cast<int16_t>(uiCellKey),
                         apUnloadedRefData->iRefID, aiFlags);
        }
    }
}
}   // namespace f4m_1401793e0

// @f4 0x140179470
namespace f4m_140179470 {
struct ConstructFormData {
    void* pForm;
    unsigned int iFlags;
};

namespace BSContainer {
enum ForEachResult { CONTINUE, STOP };
}

// The array type with its iteration helpers.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }
    T* end() const
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

class BGSConstructedForms {
public:
    void SetAllocSize(unsigned int size);
    template <class F>
    void ForEach(F& function) const;

    BSTArray<ConstructFormData> groups[3];
};

struct ConstructFormsFunctor {
    ConstructFormsFunctor(BGSConstructedForms& forms) : constructedForms(&forms) {}

    BGSConstructedForms* constructedForms;
};

void FUN_14017a190(void* table, ConstructFormsFunctor& functor);
BSContainer::ForEachResult FUN_140179910(const ConstructFormData& data);

struct ThreadFlags {
    unsigned int bSkip : 1;
    unsigned int unk01 : 31;
};
extern __declspec(thread) ThreadFlags DAT_146a8c8bc;
extern __declspec(thread) bool DAT_146a8c6f9;

class BGSConstructFormsInAllFilesMap {
public:
    void ConstructForms(bool abStillLoading);
    static void InitConstructedForm(const ConstructFormData& data, bool stillLoading);

    uint64_t unk00;
    uint64_t table[5];
    BGSConstructedForms ConstructedForms;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140179470
void BGSConstructFormsInAllFilesMap::ConstructForms(bool abStillLoading)
{
    bool wasClear = !DAT_146a8c8bc.bSkip;
    DAT_146a8c8bc.bSkip = true;
    ConstructedForms.SetAllocSize(iCount);
    bool saved = DAT_146a8c6f9;
    DAT_146a8c6f9 = true;
    ConstructFormsFunctor functor(ConstructedForms);
    FUN_14017a190(table, functor);
    DAT_146a8c6f9 = saved;
    ConstructedForms.ForEach(FUN_140179910);
    for (int i = 0; i < 3; ++i) {
        ConstructFormData* it = ConstructedForms.groups[i].begin();
        ConstructFormData* end = ConstructedForms.groups[i].end();
        for (; it != end; ++it)
            InitConstructedForm(*it, abStillLoading);
    }
    if (!wasClear)
        DAT_146a8c8bc.bSkip = true;
    else
        DAT_146a8c8bc.bSkip = false;
}
}   // namespace f4m_140179470

// @f4 0x140179780
namespace f4m_140179780 {
// src: PC_PDB_2019 0x140179780

class TESFile;

// Form lookup and the file that owns a form.  src: PC_PDB_2019 (callees)
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t aiFormID);
    TESFile* GetFile(int32_t aiFileIndex);
};

// A loaded plugin file.  src: PC_PDB_2019 (callees)
class TESFile {
public:
    static TESFile* GetFileForTempID(uint32_t aiFormID);
};

// One dynamic array of TESFile pointers as TESDataHandler stores it: the
// allocator's block first, the element count after it.
struct TESFileArray {
    TESFile** data;      // 0x00
    uint32_t capacity;   // 0x08
    uint32_t unk0C;      // 0x0C
    uint32_t size;       // 0x10
};

// Stand-in for TESDataHandler with only the two mod-file arrays this function
// reads.  src: PC_PDB_2019 (data_names)
class TESDataHandler {
public:
    uint8_t unk0000[0xFC0];
    TESFileArray loadedMods;       // 0xFC0
    TESFileArray loadedLightMods;  // 0xFD8
};

extern TESDataHandler* DAT_1458cf080;  // TESDataHandler::GetSingleton::singleton

class BGSConstructFormsInAllFilesMap {
protected:
    TESFile* GetFileForFormID(uint32_t aiFormID) const;
};

TESFile* BGSConstructFormsInAllFilesMap::GetFileForFormID(uint32_t aiFormID) const
{
    TESForm* form = TESForm::GetFormByNumericID(aiFormID);
    if (form)
        return form->GetFile(-1);

    uint32_t modIndex = aiFormID >> 24;
    if (modIndex == 0) {
        TESFile* tempFile = TESFile::GetFileForTempID(aiFormID);
        if (tempFile)
            return tempFile;
    }

    TESDataHandler* dataHandler = DAT_1458cf080;

    if (modIndex == 0xFE) {
        uint32_t lightIndex = (aiFormID >> 12) & 0xFFF;
        if (lightIndex < dataHandler->loadedLightMods.size)
            return dataHandler->loadedLightMods.data[lightIndex];
    } else if (modIndex < dataHandler->loadedMods.size) {
        return dataHandler->loadedMods.data[modIndex];
    }

    return NULL;
}
}   // namespace f4m_140179780

// @f4 0x140179840
namespace f4m_140179840 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140179840(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140179840

// @f4 0x140179870
namespace f4m_140179870 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140179870(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140179870

// @f4 0x140179890
namespace f4m_140179890 {
// Stand-in for the reference object; only the flag byte at +0x18 is observed.
class TESObjectREFR {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    volatile unsigned char flags18;

    // True when bit 1 of the flag byte is set.
    bool isBlendBit() const { unsigned char c = (unsigned char)(flags18 >> 1); return (c & 1) != 0; }
};

extern bool FUN_1403f4df0(TESObjectREFR* apRef);

// src: PC_PDB_2019 0x140179890
bool IsReferencePersistent(TESObjectREFR* apRef)
{
    return FUN_1403f4df0(apRef) && !apRef->isBlendBit();
}
}   // namespace f4m_140179890

// @f4 0x1401798f0
namespace f4m_1401798f0 {
struct FUN_1401798f0_Data
{
    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

// Reasoned: whether the referenced data has the id.
struct FUN_1401798f0_Ref
{
    FUN_1401798f0_Data* data;
    bool FUN_1401798f0(uint32_t id) const;
};

bool FUN_1401798f0_Ref::FUN_1401798f0(uint32_t id) const
{
    return data->id == id;
}
}   // namespace f4m_1401798f0

// @f4 0x140179910
namespace f4m_140179910 {
uint64_t FUN_140152bc0(uint64_t);

uint32_t FUN_140179910(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if ((static_cast<uint8_t>((value2 >> 3)) & 1) != 0) {
        return 1;
    }
    FUN_140152bc0(value1);
    return 1;
}
}   // namespace f4m_140179910

// @f4 0x140179950
namespace f4m_140179950 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140179950(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140179950

// @f4 0x1401799d0
namespace f4m_1401799d0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401799d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401799d0

// @f4 0x140179a60
namespace f4m_140179a60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140179a60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140179a60

// @f4 0x140179a80
namespace f4m_140179a80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140179a80(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140179a80

// @f4 0x140179b10
namespace f4m_140179b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140179b10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140179b10

// @f4 0x140179b60
namespace f4m_140179b60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140179b60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140179b60

// @f4 0x140179c00
namespace f4m_140179c00 {
class TESForm;
class FormEntryArray;

struct FormEntry140179c00 {
    TESForm* form;
};

struct FormTypeCollector140179c00 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140179c00* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140179c00(FormTypeCollector140179c00* collector, const FormEntry140179c00& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140179c00

// @f4 0x140179c40
namespace f4m_140179c40 {
void FUN_1400115b0(void* apArg1);

int FUN_140179c40(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140179c40

// @f4 0x140179c80
namespace f4m_140179c80 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140179c80(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140179c80

// @f4 0x140179cb0
namespace f4m_140179cb0 {
struct FlaggedObject_140179cb0
{
    uint8_t  unk00;   
    uint8_t  unk01;   
    uint8_t  unk02;   
    uint8_t  unk03;   
    uint8_t  flag;    
};

void FUN_14017a2f0(void* arg, FlaggedObject_140179cb0* self);

bool FUN_140179cb0(FlaggedObject_140179cb0* self, void* unusedTag, void* source)
{
    char* data = (char*)source + 8;
    FUN_14017a2f0(data, self);

    uint8_t value = self->flag;
    return value == 0;
}
}   // namespace f4m_140179cb0

// @f4 0x140179ce0
namespace f4m_140179ce0 {
struct FlaggedObject_140179ce0
{
    uint8_t  unk00;   
    uint8_t  unk01;   
    uint8_t  unk02;   
    uint8_t  unk03;   
    uint8_t  flag;    
};

void FUN_14017a420(void* arg, FlaggedObject_140179ce0* self);

bool FUN_140179ce0(FlaggedObject_140179ce0* self, void* unusedTag, void* source)
{
    char* data = (char*)source + 8;
    FUN_14017a420(data, self);

    uint8_t value = self->flag;
    return value == 0;
}
}   // namespace f4m_140179ce0

// @f4 0x140179d10
namespace f4m_140179d10 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140179d10: hash a 64-bit value with the supplied seed.
uint32_t FUN_140179d10(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140179d10

// @f4 0x140179d30
namespace f4m_140179d30 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_140179d30(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140179d30

// @f4 0x140179ef0
namespace f4m_140179ef0 {
struct Container_140179ef0 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" int32_t FUN_140179ef0(Container_140179ef0* self, void* key, uint32_t start, bool (*pred)(void*, uint32_t))
{
    uint32_t count = self->count;
    int32_t result = -1;
    uint32_t i = start;
    if (i < count) {
        do {
            if (result != -1) break;
            uint32_t value = *reinterpret_cast<uint32_t*>(key);
            void* element = reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(i) << 4);
            if (pred(element, value)) {
                result = static_cast<int32_t>(i);
            }
            ++i;
        } while (i < count);
    }
    return result;
}
}   // namespace f4m_140179ef0

// @f4 0x140179f60
namespace f4m_140179f60 {
struct Item_140179f60
{
    uint64_t first;
    uint64_t second;
};

struct ItemArray_140179f60
{
    Item_140179f60* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_140179f60* begin() { return size == 0 ? 0 : data; }
    Item_140179f60* end() { return size == 0 ? 0 : data + size; }

    int FUN_140179f60(int (*visitor)(Item_140179f60*));
};

int ItemArray_140179f60::FUN_140179f60(int (*visitor)(Item_140179f60*))
{
    Item_140179f60* it = begin();
    Item_140179f60* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visitor(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140179f60

// @f4 0x140179fd0
namespace f4m_140179fd0 {
struct ConstructFormData {
    uint64_t a;
    uint64_t b;
};

template <class T>
struct BSTArray_ForEach : BSTArrayHeapAllocator {
    BSTArrayBase base;
    uint32_t pad14;
    T* begin() { return base.size == 0 ? 0 : (T*)data; }
    T* end() { return base.size == 0 ? 0 : (T*)data + base.size; }
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSConstructedForms {
public:
    BSTArray_ForEach<ConstructFormData> FormsArray[3];
    template <class F> void ForEach(F& arFunctor) const;
};

// src: PC_PDB_2019 0x140179fd0
template <>
void BGSConstructedForms::ForEach<BSContainer::ForEachResult (const ConstructFormData&)>(BSContainer::ForEachResult (&arFunctor)(const ConstructFormData&)) const
{
    for (int i = 0; i < 3; i++) {
        BSTArray_ForEach<ConstructFormData>& arr = const_cast<BSTArray_ForEach<ConstructFormData>&>(FormsArray[i]);
        ConstructFormData* it = arr.begin();
        ConstructFormData* last = arr.end();
        for (; it != last; ++it) {
            if (arFunctor(*it) != BSContainer::kContinue)
                break;
        }
    }
}
}   // namespace f4m_140179fd0
