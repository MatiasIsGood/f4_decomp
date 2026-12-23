// src/f4staging/f4blk_1405e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1405e0280
namespace f4m_1405e0280 {
template <uint32_t uiBits, uint32_t uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const
    {
        return uiHandle == arOther.uiHandle;
    }

    uint32_t uiHandle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : HandleT(arOther) {}
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    struct Iterator
    {
        T* pCur;
        Iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }
    };

    Iterator begin()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data));
    }

    Iterator end()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size);
    }

    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }

    uint32_t Find(const T& arVal) const
    {
        uint32_t uiResult = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < this->size && uiResult == 0xFFFFFFFFu; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == arVal)
            {
                uiResult = i;
            }
        }
        return uiResult;
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocatorT> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }

    template <class FunctorT>
    void ForEach(FunctorT& arFunctor)
    {
        Iterator it = begin();
        Iterator endIt = end();
        for (; it != endIt; ++it)
        {
            arFunctor(*it);
        }
    }

    uint32_t Add(const T& arVal)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pElem = static_cast<T*>(this->data) + uiIndex;
            if (pElem)
            {
                new (pElem) T(arVal);
            }
        }
        return uiIndex;
    }
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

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
        BSCRC32::GenerateCRC(hash, key, 0);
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

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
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

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry(Entry* table);

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1400345a0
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

        Entry* fresh = GetNewEntry(table);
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

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAtVal(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAtVal(const K& key, const V& value) { table.SetAtVal(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_143715a28;

class TESObjectREFR : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint32_t GetFormID() const
    {
        return iFormID;
    }
};

class BGSDynamicPersistenceManager
{
public:
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner);
};

extern BGSDynamicPersistenceManager* DAT_1458d0888;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    bool IsReserved() const
    {
        return (uiFlags & 1) != 0;
    }

    bool UsesStoredText() const
    {
        return ((uiFlags >> 8) & 1) != 0;
    }

    uint8_t aAliasHeader[0x10];
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    void ApplyToRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        bool abApply) const;
};

class TESQuest;

class BGSQuestInstanceText
{
public:
    void UpdateValueForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);

    uint32_t uiInstanceID;
};

class BGSScene
{
public:
    void RestartActiveActionForAlias(uint32_t auiAliasID);

    bool IsPlaying() const
    {
        return (uiSceneFlags & 1) != 0;
    }

    uint8_t aSceneHeader[0x28];
    uint32_t uiSceneFlags;
};

struct RestartSceneFunctor
{
    uint32_t uiAliasID;
    RestartSceneFunctor(uint32_t auiAliasID) : uiAliasID(auiAliasID) {}
    void operator()(BGSScene* apScene) const
    {
        if (apScene && apScene->IsPlaying())
        {
            apScene->RestartActiveActionForAlias(uiAliasID);
        }
    }
};

class TESQuest : public TESForm
{
public:
    void ClearCachedTextDataOnAliases();

protected:
    void AddAliasToRef(const BGSRefAlias& arAlias, TESObjectREFR& arRef);

public:
    uint8_t aQuestHeader[0x18];
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    uint8_t aQuestMidData[0x23c];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;
    uint8_t aQuestTailData[0x30];
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;
};

// src: PC_PDB_2019 0x1405e0280
void TESQuest::AddAliasToRef(const BGSRefAlias& arAlias, TESObjectREFR& arRef)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = arRef.GetHandle();
    if (PromotedRefsArray.Find(href) == 0xFFFFFFFFu)
    {
        PromotedRefsArray.Add(href);
        DAT_1458d0888->PromoteReference(&arRef, this);
    }

    arAlias.ApplyToRef(href, true);

    if (arAlias.IsReserved())
    {
        uint32_t uicount = 0;
        DAT_143715a28.GetAt(arRef.GetFormID(), uicount);
        ++uicount;
        DAT_143715a28.SetAtVal(arRef.GetFormID(), uicount);
    }

    if (arAlias.UsesStoredText())
    {
        BGSQuestInstanceText* pInstance = 0;
        for (uint32_t i = 0; i < InstanceDataA.size && !pInstance; ++i)
        {
            BGSQuestInstanceText* pCur = InstanceDataA[i];
            if (pCur && pCur->uiInstanceID == uiCurrentInstanceID)
            {
                pInstance = pCur;
            }
        }
        if (pInstance)
        {
            pInstance->UpdateValueForAlias(&arAlias, this);
            ClearCachedTextDataOnAliases();
        }
    }

    RestartSceneFunctor kFunctor(arAlias.uiAliasID);
    ScenesA.ForEach(kFunctor);
}
}   // namespace f4m_1405e0280

// @f4 0x1405e0540
namespace f4m_1405e0540 {
extern "C" void FUN_1405e5e70(void* self, bool flag);
extern "C" void FUN_141b16980(void* self, uint32_t count);
extern "C" void* DAT_143845978;

struct Cls_1405e0540 {
    uint8_t unk00[0x100];
    uint8_t unk100[0x38];
    void* ptr138;
    uint32_t count140;
    uint32_t unk144;
    uint32_t field148;
    uint32_t field14c;
};

extern "C" void FUN_1405e0540(Cls_1405e0540* self)
{
    FUN_1405e5e70(&self->unk100[0], true);
    if (self->ptr138 != &DAT_143845978) {
        FUN_141b16980(self->ptr138, self->count140);
        uint32_t n = self->count140;
        self->field148 = n;
        self->field14c = n - 1;
    }
}
}   // namespace f4m_1405e0540

// @f4 0x1405e05a0
namespace f4m_1405e05a0 {
struct HashSlotStorage {
  void *slots;
  uint32_t capacity;
  uint32_t size;
  uint32_t freeCount;
  uint32_t freeIndex;
};
extern uint8_t DAT_143845978;
extern void FUN_1405e5da0(void *collection, bool release);
extern void FUN_141b16980(void *slots, uint32_t capacity);
// src: reasoned — resets the object's collection and its allocated hash slots.
void ResetObjectHashSlots(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  FUN_1405e5da0(data + 0x118, true);
  HashSlotStorage *storage = reinterpret_cast<HashSlotStorage *>(data + 0x158);
  if (storage->slots != &DAT_143845978) {
    FUN_141b16980(storage->slots, storage->capacity);
    storage->freeCount = storage->capacity;
    storage->freeIndex = storage->capacity - 1;
  }
}
}   // namespace f4m_1405e05a0

// @f4 0x1405e0600
namespace f4m_1405e0600 {
void FUN_141b11be0(void* allocator);              // frees a small array's heap buffer
void FUN_141b10fc0(uint32_t* size);               // the array base's destructor
void FUN_141b16980(void* buffer, uint32_t size);  // resets a buffer

// An item of the pending list: slot 5 (vtable offset 0x28) shuts it down.
class E0600Item {
public:
    virtual ~E0600Item();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Shutdown();  // 5
};

// One element of the small-array list (24 bytes): its storage is inline when bit 31 of the capacity word is set.
struct E0600Element {
    uint32_t capacityFlags;   // 00
    char unk04[0x04];         // 04
    void* data;               // 08 (or the inline storage)
    uint32_t size;            // 10
    char unk14[0x04];         // 14

    ~E0600Element()
    {
        void* storage = (capacityFlags & 0x80000000) ? static_cast<void*>(&data) : data;
        if (storage) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(&size);
    }
};

extern char DAT_143845978;  // the empty buffer

// The pending item list.
struct E0600Pending {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    // Takes the first item off the list, moving the last one into its place.
    __forceinline void RemoveFirst()
    {
        const uint32_t size = base.size;
        uint32_t moved = 1;
        if (size - 1 < moved) {
            moved = size - 1;
        }
        base.MoveItems(allocator.data, 0, size - moved, moved, sizeof(void*));
        --base.size;
    }
};

// The object being cleared.
struct E0600Object {
    char unk000[0x10];                   // 000
    uint32_t flags;                      // 010 (bit 3: shutting down)
    char unk014[0x5C];                   // 014
    E0600Pending pending;                // 070
    char unk088[0x30];                   // 088
    E0600Element* elements;              // 0B8
    char unk0C0[0x08];                   // 0C0
    uint32_t elementCount;               // 0C8
    char unk0CC[0xAC];                   // 0CC
    char* buffer;                        // 178
    uint32_t bufferSize;                 // 180
    char unk184[0x04];                   // 184
    uint32_t bufferFree;                 // 188
    uint32_t bufferLast;                 // 18C
};

inline bool E0600Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (clears an object's pending work; the real name is not known yet).
// Takes every pending item off the front of the list (the last one takes its place), shuts it down unless the
// object is shutting down and deletes it; resets the buffer unless it is the empty one; destroys every element.
void FUN_1405e0600(E0600Object* object)
{
    while (object->pending.base.size) {
        E0600Item* item = static_cast<E0600Item**>(object->pending.allocator.data)[0];
        object->pending.RemoveFirst();
        if (item) {
            if (!E0600Bit(object->flags, 3)) {
                item->Shutdown();
            }
            delete item;
        }
    }
    if (object->buffer != &DAT_143845978) {
        FUN_141b16980(object->buffer, object->bufferSize);
        object->bufferFree = object->bufferSize;
        object->bufferLast = object->bufferSize - 1;
    }
    E0600Element* element = object->elements;
    if (element) {
        const uint32_t count = object->elementCount;
        if (count) {
            uint64_t i = count;
            do {
                element->~E0600Element();
                ++element;
            } while (--i);
        }
        object->elementCount = 0;
    }
}
}   // namespace f4m_1405e0600

// @f4 0x1405e0740
namespace f4m_1405e0740 {
class BGSQuestInstanceText
{
public:
    static BGSQuestInstanceText* CreateInstanceData(const class TESQuest* apQuest, uint32_t auiInstanceID);
};

struct InstanceTextArray
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10

    void Add(BGSQuestInstanceText* item)
    {
        uint32_t cap = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, cap, sizeof(void*));
        if (index != 0xffffffff)
            new ((BGSQuestInstanceText**)allocator.data + index) BGSQuestInstanceText*(item);
    }
};

class TESQuest
{
public:
    virtual ~TESQuest();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void SetFormFlags(uint32_t flags);      // slot 13

    void CollectInstanceData();

    char pad08[0x30];
    InstanceTextArray InstanceDataA;                // 0x38
    uint32_t uiCurrentInstanceID;                   // 0x50
};

// src: PC_PDB_2019 0x1405e0740
void TESQuest::CollectInstanceData()
{
    BGSQuestInstanceText* pInstance = BGSQuestInstanceText::CreateInstanceData(this, uiCurrentInstanceID + 1);
    if (pInstance)
    {
        uiCurrentInstanceID++;
        InstanceDataA.Add(pInstance);
        SetFormFlags(0x8000000);
    }
}
}   // namespace f4m_1405e0740

// @f4 0x1405e07d0
namespace f4m_1405e07d0 {
void FUN_1405f4640(void* dest, void* source, uint16_t count);
void FUN_1405f4480(void* dest, void* source, uint16_t count);
void FUN_1405f42c0(void* dest, void* source, uint16_t count);
void FUN_1405f7ec0(void* dest, uint32_t count);

// src: reasoned
struct Data_1405e07d0
{
    void FUN_1405e07d0();

    uint8_t  unk000[0x70];
    uint8_t  list070[0x10]; // 0x70
    uint32_t count080;      // 0x80
    uint8_t  unk084[0x34];
    uint8_t  buffer0B8[0x48]; // 0xB8
    uint8_t  list100[0x10]; // 0x100
    uint32_t count110;      // 0x110
    uint32_t unk114;
    uint8_t  list118[0x10]; // 0x118
    uint32_t count128;      // 0x128
    uint32_t unk12C;
    uint8_t  out130[0x20];  // 0x130
    uint8_t  out150[0x20];  // 0x150
    uint8_t  out170[0x10];  // 0x170
};

// Rebuilds the derived tables from the three source lists.
void Data_1405e07d0::FUN_1405e07d0()
{
    FUN_1405f4640(out130, list100, (uint16_t)count110);
    FUN_1405f4480(out150, list118, (uint16_t)count128);
    FUN_1405f42c0(out170, list070, (uint16_t)count080);
    FUN_1405f7ec0(buffer0B8, count080);
}
}   // namespace f4m_1405e07d0

// @f4 0x1405e0850
namespace f4m_1405e0850 {
struct SortedOwner;

struct SortedEntry {
    uint8_t field_00[8];
    SortedOwner* owner;
    uint8_t field_10[0x0c];
    uint16_t sortKey;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct SortedOwner {
    uint8_t field_00[0x118];
    EntryArray entries;
};

// Orders two entries by sort key; a missing entry compares equal.
inline int CompareEntries(const SortedEntry* left, const SortedEntry* right)
{
    if (left == 0 || right == 0) {
        return 0;
    }
    if (left->sortKey < right->sortKey) {
        return -1;
    }
    if (left->sortKey > right->sortKey) {
        return 1;
    }
    return 0;
}

bool FUN_141b10e10(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts an entry into the owner's entries array, kept ordered by sort key, and points the entry back at the owner.
void FUN_1405e0850(SortedOwner* owner, SortedEntry* entry)
{
    EntryArray& entries = owner->entries;
    uint32_t index = -1;
    if (entries.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = entries.size - 1;
        while (low <= high && index == -1) {
            int middle = low + ((high - low) >> 1);
            uint32_t position = middle;
            SortedEntry* other = static_cast<SortedEntry**>(entries.data)[position];
            int order = CompareEntries(entry, other);
            if (order == 0) {
                index = position;
            } else if (order < 0) {
                high = middle - 1;
            } else {
                low = middle + 1;
            }
        }
        if (index == -1) {
            index = low;
        }
    }
    if (index != -1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&entries);
        if (FUN_141b10e10(&entries, functor, entries.data, entries.capacity, index, 8)) {
            SortedEntry** slot = &static_cast<SortedEntry**>(entries.data)[index];
            if (slot) {
                *slot = entry;
            }
        }
    }
    entry->owner = owner;
}
}   // namespace f4m_1405e0850
