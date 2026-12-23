// src/f4staging/f4blk_1402a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1402a4050
namespace f4m_1402a4050 {
// BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*>: one slot of the hash table.
struct BSFixedStringBGSCharacterMorph_TransformMinMaxEntry {
    void* key;
    void* value;
    BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BGSCharacterMorph::TransformMinMax*: the counts of a hash table.
struct BSFixedStringBGSCharacterMorph_TransformMinMaxEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* FUN_1402a4050(BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* BSFixedStringBGSCharacterMorph_TransformMinMaxEntryKernel::FUN_1402a4050(BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* entries)
{
    BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402a4050

// @f4 0x1402a4180
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402a4180 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1402a42a0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1402a4180(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_1402a42a0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402a4180
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402a42a0
namespace f4m_1402a42a0 {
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

extern HashEntry* FUN_1402a4050(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1402a42a0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1402a4050(table, entries);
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
}   // namespace f4m_1402a42a0

// @f4 0x1402a43f0
namespace f4m_1402a43f0 {
struct HashMap_1402a43f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402a39a0(HashMap_1402a43f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402a4180(HashMap_1402a43f0* map);

void FUN_1402a43f0(HashMap_1402a43f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402a39a0(map, map->entries, keyHash, key, value, &result))
        FUN_1402a4180(map);
}
}   // namespace f4m_1402a43f0

// @f4 0x1402a44c0
namespace f4m_1402a44c0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402a44c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402a44c0

// @f4 0x1402a4510
namespace f4m_1402a4510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402a4510(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402a4510

// @f4 0x1402a4560
namespace f4m_1402a4560 {
int FUN_1402a4560(int x)
{
    if (x < 7) return 0;
    return 1 + (x >= 0x15);
}
}   // namespace f4m_1402a4560

// @f4 0x1402a4580
namespace f4m_1402a4580 {
// Compares two 32-bit keys for equality.
bool FUN_1402a4580(unsigned int left, unsigned int right)
{
    return left == right;
}
}   // namespace f4m_1402a4580

// @f4 0x1402a4590
namespace f4m_1402a4590 {
extern const char* const DAT_1436dfd20[26];

// src: the tint category table includes Forehead mask, Lip color and Eyeliner.
const char* GetFaceTintCategoryName(int category)
{
    return category < 26 ? DAT_1436dfd20[category] : 0;
}
}   // namespace f4m_1402a4590

// @f4 0x1402a45b0
namespace f4m_1402a45b0 {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

extern bool FUN_141b10e10(
    BSTArrayBase* apArray,
    const BSTArrayBase::IAllocatorFunctor& arAllocator,
    void* apItems,
    uint32_t auiCapacity,
    uint32_t auiIndex,
    uint32_t auiItemSize);

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* ptr;
        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }
    };

    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    void Insert(uint32_t auiIndex, const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        if (auiIndex >= size) {
            uint32_t uiAdded = AddUninitialized(functor, this->capacity, (uint32_t)sizeof(T));
            if (uiAdded != 0xffffffffu) {
                new (&static_cast<T*>(this->data)[uiAdded]) T(arItem);
            }
        } else {
            if (FUN_141b10e10(this, functor, this->data, this->capacity, auiIndex, (uint32_t)sizeof(T))) {
                new (&static_cast<T*>(this->data)[auiIndex]) T(arItem);
            }
        }
    }
};

namespace BGSCharacterTint {
    namespace Template {
        class Entry {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint32_t unk18;
            uint16_t usID;
        };

        class Group {
        public:
            uint64_t unk00;
            uint64_t unk08;
            BSTArray<Entry*> EntriesA;
        };

        class Groups {
        public:
            BSTArray<Group*> GroupsA;
        };
    }

    class Entry {
    public:
        virtual ~Entry();
        Template::Entry* pTemplate;
        const uint16_t usIDLink;
        uint8_t cTintingValue;
    };

    class Entries {
    public:
        BSTArray<Entry*> EntriesA;

        void Add(Entry* apEntry, Template::Groups const* apSortTemplate);
    };
}

// src: PC_PDB_2019 0x1402a45b0
void BGSCharacterTint::Entries::Add(
    BGSCharacterTint::Entry* apEntry,
    BGSCharacterTint::Template::Groups const* apSortTemplate)
{
    uint32_t uiCount = EntriesA.size;
    uint32_t uiEntryIdx = 0;
    uint32_t uiInsertIdx = uiCount;

    if (apSortTemplate != 0) {
        BSTArray<Template::Group*>::const_iterator itGroup = apSortTemplate->GroupsA.begin();
        BSTArray<Template::Group*>::const_iterator itGroupEnd = apSortTemplate->GroupsA.end();
        for (; itGroup != itGroupEnd; ++itGroup) {
            Template::Group* pGroup = *itGroup;
            ForEachResult eContinue = kContinue;
            BSTArray<Template::Entry*>::const_iterator itEntry = pGroup->EntriesA.begin();
            BSTArray<Template::Entry*>::const_iterator itEntryEnd = pGroup->EntriesA.end();
            for (; itEntry != itEntryEnd; ++itEntry) {
                uint16_t usTemplateID = (*itEntry)->usID;
                if (apEntry->usIDLink == usTemplateID) {
                    uiInsertIdx = uiEntryIdx;
                    eContinue = kAbort;
                } else if (uiEntryIdx < uiCount && EntriesA[uiEntryIdx]->usIDLink == usTemplateID) {
                    ++uiEntryIdx;
                }
            }
            if (eContinue != kContinue) {
                break;
            }
        }
    }

    EntriesA.Insert(uiInsertIdx, apEntry);
}
}   // namespace f4m_1402a45b0

// @f4 0x1402a4740
namespace f4m_1402a4740 {
template <class T> class BSTArray;

// A character's tint entries.  src: modding community (F4SE BGSCharacterTint)
namespace BGSCharacterTint {
struct Entry;
}

typedef BSTArray<BGSCharacterTint::Entry*> TintArray;

// Copies each tint entry into the destination list.  src: modding community (F4SE GameCustomization)
struct CopyTintFunctor {
    TintArray* destination;
};

void FUN_1402aa9c0(TintArray* tints);
void FUN_1402a8aa0(TintArray* tints, CopyTintFunctor& functor);

// Replaces the destination's tints with copies of the source's.  src: modding community (F4SE 0.6.23)
void CopyCharacterTints(TintArray* destination, TintArray* source)
{
    FUN_1402aa9c0(destination);
    CopyTintFunctor functor = { destination };
    FUN_1402a8aa0(source, functor);
}
}   // namespace f4m_1402a4740

// @f4 0x1402a4780
namespace f4m_1402a4780 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        if (!size)
            return nullptr;
        return static_cast<const T*>(data);
    }

    const T* end() const
    {
        if (!size)
            return nullptr;
        return static_cast<const T*>(data) + size;
    }
};

namespace BGSCharacterTint {
namespace Template {
class Entry;
}

// src: modding community (CommonLibF4)
class Entry {
public:
    virtual ~Entry();

    Template::Entry* templateEntry;
    unsigned short idLink;
    unsigned char tintingValue;
};

class Entries {
public:
    Entry* GetEntryByID(unsigned short id) const;

    BSTArray<Entry*> entriesA;
};

// src: PC_PDB_2019 0x1402a4780
Entry* Entries::GetEntryByID(unsigned short id) const
{
    Entry* const* entry = entriesA.begin();
    Entry* const* end = entriesA.end();
    Entry* result = nullptr;
    for (; entry != end; ++entry) {
        Entry* tint = *entry;
        if (tint->idLink == id) {
            result = tint;
            break;
        }
    }
    return result;
}
}
}   // namespace f4m_1402a4780

// @f4 0x1402a47d0
namespace f4m_1402a47d0 {
// addr: 0x1402a47d0
// src: public symbol name, PC_PDB_2019 0x1402a47d0 (BGSCharacterTint::Entries::GetFirstEntryForSlot)
// Returns the first tint entry whose template entry is in the requested slot and whose value is above zero.

extern "C" {
void FUN_1402a8e00(void* apGroups, void* apFunctor);
}

enum EntrySlot_1402a47d0 {
    kEntrySlotFirst_1402a47d0 = 0
};

class TemplateEntry_1402a47d0 {
public:
    void* pVTable;                 // +0x00
    void* pUnk08;                  // +0x08
    uint32_t uiUnk10;              // +0x10
    uint32_t uiUnk14;              // +0x14
    EntrySlot_1402a47d0 eSlot;     // +0x18
};

class TemplateGroups_1402a47d0;

class Entry_1402a47d0 {
public:
    void* pVTable;                 // +0x00
    TemplateEntry_1402a47d0* pTemplate; // +0x08
    const unsigned short usIDLink; // +0x10
    unsigned char cTintingValue;   // +0x12
};

template <class T>
struct BSTArray_1402a47d0 : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? nullptr : (T*)data; }
    T* end() const { return empty() ? nullptr : (T*)data + size; }
};

struct FindContext_1402a47d0 {
    const unsigned short* pID;                      // +0x00
    TemplateEntry_1402a47d0** ppTemplateEntry;      // +0x08
};

struct FindWrapper_1402a47d0 {
    FindContext_1402a47d0* pContext; // +0x00
};

class Entries_1402a47d0 {
public:
    Entry_1402a47d0* FUN_1402a47d0(const TemplateGroups_1402a47d0* apTemplate, EntrySlot_1402a47d0 aeSlot) const;

    BSTArray_1402a47d0<Entry_1402a47d0*> EntriesA; // +0x00
};

Entry_1402a47d0* Entries_1402a47d0::FUN_1402a47d0(const TemplateGroups_1402a47d0* apTemplate, EntrySlot_1402a47d0 aeSlot) const
{
    Entry_1402a47d0* pResult = nullptr;
    Entry_1402a47d0** pCur = EntriesA.begin();
    Entry_1402a47d0** pEnd = EntriesA.end();
    if (pCur != pEnd)
    {
        FindContext_1402a47d0 context;
        FindWrapper_1402a47d0 wrapper;
        wrapper.pContext = &context;
        for (; pCur != pEnd; ++pCur)
        {
            Entry_1402a47d0* pEntry = *pCur;
            unsigned short usIDLink = pEntry->usIDLink;
            TemplateEntry_1402a47d0* pTemplateEntry = nullptr;
            context.pID = &usIDLink;
            context.ppTemplateEntry = &pTemplateEntry;
            FUN_1402a8e00(const_cast<TemplateGroups_1402a47d0*>(apTemplate), &wrapper);

            if (pTemplateEntry != nullptr && pTemplateEntry->eSlot == aeSlot)
            {
                if (static_cast<float>(pEntry->cTintingValue) * 0.01f > 0.0f)
                {
                    pResult = pEntry;
                    break;
                }
            }
        }
    }
    return pResult;
}
}   // namespace f4m_1402a47d0

// @f4 0x1402a48e0
namespace f4m_1402a48e0 {
// Creates the entry collection for the owner.  src: traced callee
extern "C" void* FUN_1402a47d0(void* self, void* container, uint32_t mode);

// Walks the collection and invokes the visitor.  src: traced callee
extern "C" void FUN_1402a8d30(void* container, void* visitor);

// Applies the collection back to the owner.  src: traced callee
extern "C" void FUN_1402a4bc0(void* self, void* container);

// The visitor closure: the owner and the success flag.  src: reasoned name
struct Visitor {
    void* self;   // 0x00
    bool* flag;   // 0x08
};

// Rebuilds the owner's collection from the given one.
// src: reasoned name
void FUN_1402a48e0(void* self, void* container)
{
    if (container == NULL)
        return;

    void* created = FUN_1402a47d0(self, container, 0x17);
    bool flag = created != NULL;

    Visitor visitor;
    visitor.self = self;
    visitor.flag = &flag;

    void* wrapper = &visitor;
    FUN_1402a8d30(container, &wrapper);
    FUN_1402a4bc0(self, container);
}
}   // namespace f4m_1402a48e0

// @f4 0x1402a4950
namespace f4m_1402a4950 {
void FUN_1402a7fa0(void*, void*, int);

void FUN_1402a4950(void* apArg1, void* apArg2)
{
    void* first = apArg1;
    apArg1 = (void*)&apArg2;
    FUN_1402a7fa0(first, &apArg1, 0);
}
}   // namespace f4m_1402a4950

// @f4 0x1402a4d40
namespace f4m_1402a4d40 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402a4d40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern const float DAT_142c4b7a8;

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

namespace BGSCharacterTint {
namespace Template {
class Entry;
class Groups;
}

struct FindContext {
    const uint16_t* id;
    Template::Entry** result;
};
struct FindFunctor {
    FindContext* context;
};
struct SlotContext {
    void* entries;
    bool* found;
};
struct SlotFunctor {
    SlotContext* context;
};

extern bool FUN_1402a8e00(const Template::Groups* self, FindFunctor* functor);
extern void FUN_1402a8d30(const Template::Groups* self, SlotFunctor* functor);

class Entry {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int GetType();
    char pad08[8];
    uint16_t uniqueID;
    uint8_t value;
    char pad13[5];
    uint32_t color;
};

namespace Template {
class Groups {
public:
    Entry* GetEntryByID(uint16_t ausID) const
    {
        const Groups* self = this;
        Entry* pret = 0;
        FindContext context = { &ausID, &pret };
        FindFunctor functor = { &context };
        FUN_1402a8e00(self, &functor);
        return pret;
    }
};
}
}

extern void FUN_1402aa9c0(void* self);
extern void* FUN_1402a5330(void* arTemplate);
extern void* FUN_1402a47d0(void* self, const BGSCharacterTint::Template::Groups* apTemplate, int aeSlot);
extern void FUN_1402a4bc0(void* self, const BGSCharacterTint::Template::Groups* apTemplate);

namespace BGSCharacterTint {

__forceinline uint8_t LoadColorAndValue(BGSLoadFormBuffer* buf, uint32_t& color)
{
    float fvalue = 0.0f;
    buf->LoadDataEndian(&color, 4, 4);
    buf->LoadDataEndian(&fvalue, 4, 4);
    fvalue *= DAT_142c4b7a8;
    return (uint8_t)(int64_t)fvalue;
}

class EntryArray {
public:
    Entry** Data() const { return static_cast<Entry**>(allocator.data); }

    void Push(Entry* apEntry)
    {
        Unknown1402a4d40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Entry*(apEntry);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class Entries {
public:
    void LoadGame(const Template::Groups* apTemplate, BGSLoadFormBuffer* apLoadGameBuffer, unsigned int aNumEntriesToLoad);

    EntryArray EntriesA;
};

// src: PC_PDB_2019 0x1402a4d40
void Entries::LoadGame(const Template::Groups* apTemplate, BGSLoadFormBuffer* apLoadGameBuffer, unsigned int aNumEntriesToLoad)
{
    FUN_1402aa9c0(this);
    for (unsigned int i = 0; i < aNumEntriesToLoad; ++i) {
        uint16_t usidLink = 0;
        apLoadGameBuffer->LoadDataEndian(&usidLink, 2, 2);
        Template::Entry* pTemplateEntry = 0;
        if (apTemplate) {
            pTemplateEntry = reinterpret_cast<Template::Entry*>(apTemplate->GetEntryByID(usidLink));
        }
        if (pTemplateEntry) {
            Entry* pEntry = static_cast<Entry*>(FUN_1402a5330(pTemplateEntry));
            uint32_t uicolor = 0;
            pEntry->value = LoadColorAndValue(apLoadGameBuffer, uicolor);
            if (pEntry->GetType() == 1) {
                pEntry->color = uicolor;
            }
            EntriesA.Push(pEntry);
        } else {
            uint32_t uiignore;
            float fignore;
            apLoadGameBuffer->LoadDataEndian(&uiignore, 4, 4);
            apLoadGameBuffer->LoadDataEndian(&fignore, 4, 4);
        }
    }
    if (aNumEntriesToLoad && apTemplate) {
        bool bFound = FUN_1402a47d0(this, apTemplate, 0x17) != 0;
        SlotContext context = { this, &bFound };
        SlotFunctor functor = { &context };
        FUN_1402a8d30(apTemplate, &functor);
        FUN_1402a4bc0(this, apTemplate);
    }
}
}
}   // namespace f4m_1402a4d40

// @f4 0x1402a4f70
namespace f4m_1402a4f70 {
// src: PC_PDB_2019
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    // Q14: Preserve the word value across buffer growth.
    void SaveData(const uint32_t* first, const uint32_t* last)
    {
        const uint32_t count = static_cast<uint32_t>(last - first) * sizeof(*first);
        const uint32_t value = *first;
        const uint32_t end = position + count;
        if (end > capacity)
            ExpandBuffer(end);

        if (count == sizeof(value))
            *reinterpret_cast<uint32_t*>(buffer + position) = value;
        else
            memcpy(buffer + position, first, count);
        position = end;
    }

protected:
    void ExpandBuffer(uint32_t capacity);

    unsigned char* buffer; // src: reasoned name for the writable bytes
    uint32_t capacity;
    uint32_t position;
};

class BGSSaveFormBuffer;

// src: PC_PDB_2019
namespace BGSCharacterTint {
    class Entry;

    namespace Template {
        class Groups;
    }

    // src: reasoned name for the visitor result
    enum EntryTraversalResult {
        ContinueEntryTraversal = 1
    };

    struct SaveEntry;
    extern "C" EntryTraversalResult FUN_1402a7120(const SaveEntry* saveEntry, Entry* entry);

    // src: reasoned layout for the two captures used when saving an entry
    struct SaveEntry {
        SaveEntry(const Template::Groups& tintTemplate, BGSSaveFormBuffer*& saveBuffer)
            : tintTemplate(tintTemplate), saveBuffer(saveBuffer)
        {
        }

        EntryTraversalResult operator()(Entry* entry) const
        {
            return FUN_1402a7120(this, entry);
        }

        const Template::Groups& tintTemplate;
        BGSSaveFormBuffer*& saveBuffer;
    };

    class Entries {
    public:
        void SaveGame(const Template::Groups& arTemplate, BGSSaveFormBuffer* apSaveGameBuffer) const;

    private:
        struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
            class ConstIterator {
            public:
                ConstIterator() : current(nullptr) {}
                explicit ConstIterator(Entry* const* element) : current(element) {}

                Entry* operator*() const { return *current; }
                void operator++() { ++current; }
                bool operator!=(const ConstIterator& other) const { return current != other.current; }

            private:
                Entry* const* current;
            };

            struct ConstRange {
                ConstIterator last;
                ConstIterator first;
            };

            ConstIterator begin() const { return GetRange().first; }
            ConstIterator end() const { return GetRange().last; }

            void ForEach(const SaveEntry& saveEntry) const
            {
                auto entry = begin();
                const ConstIterator last = end();
                for (; entry != last; ++entry) {
                    if (saveEntry(*entry) != ContinueEntryTraversal)
                        return;
                }
            }

            ConstRange GetRange() const
            {
                ConstRange range;
                if (size) {
                    Entry* const* first = static_cast<Entry* const*>(data);
                    range.last = ConstIterator(first + size);
                    range.first = ConstIterator(first);
                }
                return range;
            }
        };

        EntryArray EntriesA;
    };
}

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: PC_PDB_2019 0x1402a4f70
void BGSCharacterTint::Entries::SaveGame(const Template::Groups& arTemplate, BGSSaveFormBuffer* apSaveGameBuffer) const
{
    const uint32_t size = EntriesA.size;
    apSaveGameBuffer->SaveData(&size, &size + 1);

    EntriesA.ForEach(SaveEntry(arTemplate, apSaveGameBuffer));
}
}   // namespace f4m_1402a4f70
