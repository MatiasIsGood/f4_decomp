// src/f4staging/f4blk_140c10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x140c11040
namespace f4m_140c11040 {
// src: PC_PDB_2019 0x140c11040

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern "C" BSFixedString DAT_145a694a0;  // the "version" member name

class PipboyValue {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            SetDirty();
        }
    }
    char pad08[0x10];
    T Value;  // 0x18
};

class PipboyObject {
public:
    struct Entry {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x24];
    unsigned int uiCapacity;  // 0x24
    char pad28[0x8];
    Entry* pSentinel;  // 0x30
    char pad38[0x8];
    Entry* pEntries;  // 0x40
};

class PipboyInventoryData {
    void IncrementVersion();

    char pad00[0xE8];
    PipboyObject& rInventoryObject;  // 0xE8
};

void PipboyInventoryData::IncrementVersion()
{
    PipboyValue* pValue = 0;
    rInventoryObject.GetMember(DAT_145a694a0, pValue);
    PipboyPrimitiveValue<unsigned int>* pVersion = static_cast<PipboyPrimitiveValue<unsigned int>*>(pValue);
    pVersion->SetValue(pVersion->Value + 1);
}
}   // namespace f4m_140c11040

// @f4 0x140c110e0
namespace f4m_140c110e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);  // src: PC_PDB_2019 0x141b10830
}

class PipboyArray;

// src: STRING "SortedIDS"
extern BSFixedString DAT_145a69468;

namespace BSContainer {
enum ForEachResult { kContinue, kStop };  // src: reasoned names for traversal results
}

class PipboyObject;
class PipboyValue;
class BGSComponent;

// src: PC_PDB_2019 array specialization
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& visitor);
};

// src: reasoned names for the entry, bucket and allocator fields
template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned names for the entry, bucket and allocator fields
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    Entry* Find(const BSFixedString& key, unsigned int hash) const
    {
        Entry* found = nullptr;
        Entry* buckets = entries;
        if (buckets) {
            Entry* entry = &buckets[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

private:
    uint64_t storageState;
    unsigned int growthState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;
    uint64_t allocatorState;
    Entry* entries;
};

// src: RTTI class and base names
class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    PipboyValue* parent;
    uint32_t id;
    uint8_t dirtyFlags;
};

class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;  // src: PC_PDB_2019 0x140c04260
    void RemoveElement(unsigned int index);  // src: PC_PDB_2019 0x140c04270
};

class PipboyObject : public PipboyValue {
public:
    // src: modding community, typed lookup in the object's member table
    template <class T>
    T* GetMember(const BSFixedString& key)
    {
        T* member = nullptr;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        const auto* entry = members.Find(key, hash);
        if (entry)
            member = static_cast<T*>(entry->value);
        return member;
    }

private:
    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> members;
};

// src: PC_PDB_2019 0x140c15e70
class lambda_88d973a9abc28ee6f881faad85d12ae9 {
public:
    explicit lambda_88d973a9abc28ee6f881faad85d12ae9(PipboyArray*& sortedItems)
        : sortedItems(sortedItems)
    {}

private:
    PipboyArray*& sortedItems;
};

// src: PC_PDB_2019 base class names and offsets
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

private:
    std::aligned_storage<0x90, 8>::type groupState;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; struct PerkValueChangedEvent; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace HolotapeStateChanged { struct Event; }
namespace BGSInventoryItemEvent { struct Event; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }
namespace PlayerDifficultySettingChanged { struct Event; }

// src: PC_PDB_2019 0x140c110e0
class PipboyInventoryData :
    public PipboyDataGroup,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<ActorEquipManagerEvent::Event>,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
    public BSTEventSink<HolotapeStateChanged::Event>,
    public BSTEventSink<BGSInventoryItemEvent::Event>,
    public BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>,
    public BSTEventSink<PlayerDifficultySettingChanged::Event> {
    struct ItemEntry;

    PipboyObject& rInventoryObject;
    BSTHashMap<int, ItemEntry*, BSTDefaultScatterTable> ItemEntries;
    BSTHashMap<const BGSComponent*, PipboyObject*, BSTDefaultScatterTable> InvComponents;
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> SortedItems;

    void IncrementVersion();  // src: PC_PDB_2019 0x140c11040
    void RepopulateSortedIds();
};

// src: PC_PDB_2019 0x140c110e0
void PipboyInventoryData::RepopulateSortedIds()
{
    PipboyArray* psortedItemsData = rInventoryObject.GetMember<PipboyArray>(DAT_145a69468);
    while (psortedItemsData->GetSize())
        psortedItemsData->RemoveElement(0);

    SortedItems.ForEach(lambda_88d973a9abc28ee6f881faad85d12ae9(psortedItemsData));
    IncrementVersion();
}
}   // namespace f4m_140c110e0

// @f4 0x140c111d0
namespace f4m_140c111d0 {
namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& a_crc, uint64_t a_value, uint32_t a_seed);
}

// The engine's dynamic array: the heap block followed by the element count.  src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // An element pointer into the array.
    struct iterator
    {
        bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        T& operator*() const { return *ptr; }

        T* ptr;
    };

    iterator begin()
    {
        iterator it;
        it.ptr = size == 0 ? 0 : (T*)data;
        return it;
    }
    iterator end()
    {
        iterator it;
        it.ptr = size == 0 ? 0 : (T*)data + size;
        return it;
    }

    // Removes the element at the iterator.
    void erase(const iterator& a_where)
    {
        uint32_t index = (uint32_t)(a_where.ptr - (T*)data);
        if (size == 1) {
            if (data) {
                size = 0;
            }
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// A hash map keyed by pooled strings (hashed by their data pointer).  src: reasoned name
template <class Value>
class BSTFixedStringHashMap
{
public:
    struct Entry
    {
        BSFixedString key;
        Value value;
        Entry* next;
    };

    // The entry holding the key, or null.
    const Entry* GetAt(const Entry* a_entries, uint32_t a_hash, const BSFixedString& a_key) const
    {
        const Entry* result = 0;
        if (a_entries) {
            const Entry* entry = &a_entries[a_hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == a_key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    bool GetAt(const Entry* a_entries, uint32_t a_hash, const BSFixedString& a_key, Value& a_value) const
    {
        const Entry* entry = GetAt(a_entries, a_hash, a_key);
        if (entry) {
            a_value = entry->value;
            return true;
        }
        return false;
    }

    bool GetValue(const BSFixedString& a_key, Value& a_value) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)a_key.pData, 0);
        return GetAt(entries, hash, a_key, a_value);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint64_t unk08;
    uint64_t unk10;
};

class PipboyArray : public PipboyValue
{
public:
    // src: PC_PDB_2019 0x140c04270
    void RemoveElement(uint32_t aiIndex);
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& a_name)
    {
        PipboyValue* value = 0;
        Members.GetValue(a_name, value);
        return static_cast<T*>(value);
    }

    BSTFixedStringHashMap<PipboyValue*> Members;
};

// PipboyInventoryData::SortedIDSKeySC
extern const BSFixedString DAT_145a69468;

class PipboyInventoryData
{
public:
    virtual ~PipboyInventoryData();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    PipboyObject* rInventoryObject;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    BSTArray<PipboyObject*> SortedItems;



private:
    void RemoveObjectFromSortData(PipboyObject* apObjectToRemove);
};

// src: PC_PDB_2019 0x140c111d0
void PipboyInventoryData::RemoveObjectFromSortData(PipboyObject* apObjectToRemove)
{
    PipboyArray* pSortedIDs = rInventoryObject->GetMember<PipboyArray>(DAT_145a69468);
    uint32_t index = 0;
    for (BSTArray<PipboyObject*>::iterator it = SortedItems.begin(); it != SortedItems.end(); ++index, ++it) {
        if (*it == apObjectToRemove) {
            pSortedIDs->RemoveElement(index);
            SortedItems.erase(it);
            return;
        }
    }
}
}   // namespace f4m_140c111d0

// @f4 0x140c11880
namespace f4m_140c11880 {
class BGSComponent;
class PipboyObject;
struct TableId;

void TableId_Lookup(TableId*);

namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned __int64, unsigned int);
}

class MemoryManager {
public:
    void Deallocate(void*, bool);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char*, unsigned int*);
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

inline void FreeInventoryStorage(void* storage)
{
    MemoryManager::GetSingleton().Deallocate(storage, false);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int>
struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableKernel {
    static void NoOpFunctor(const BGSComponent* const&, PipboyObject* const&);
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<
    const BGSComponent*, PipboyObject*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BGSComponent*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSComponent*, PipboyObject*,
        BSTScatterTableDefaultKVStorage> >, 8> > ComponentTableKernel;

template <class Key, class Value>
struct ScatterTableMapStorage {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;

    template <class Visitor>
    void Clear(Visitor visit)
    {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining--) {
                if (entry->next) {
                    visit(entry->key, entry->value);
                    entry->next = nullptr;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeOffset = capacity;
    }

    struct Iterator {
        Entry* entry;
        Entry* end;

        Iterator() : entry(nullptr), end(nullptr) {}

        void SeekFirst(Entry* first, unsigned int capacity)
        {
            if (first) {
                entry = first;
                end = first + capacity;
            }
            while (first && entry < end && !entry->next) {
                ++entry;
            }
        }

        void operator++()
        {
            do {
                ++entry;
            } while (entry < end && !entry->next);
        }

        void GetValue(Value& value) const
        {
            if (entry) {
                value = entry->value;
            }
        }
    };


    Entry* end() const
    {
        return entries ? entries + capacity : nullptr;
    }

    Entry* Find(const Key& key, unsigned int hash) const
    {
        if (!entries) {
            return nullptr;
        }
        Entry* entry = entries + (hash & (capacity - 1));
        Entry* result = nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
        return result;
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* chainEnd;
    void* allocatorData;
    Entry* entries;
};

enum ENUM_FORM_ID {
    kFormTypeScroll = 0x1a,
    kFormTypeArmor = 0x1d,
    kFormTypeBook = 0x1e,
    kFormTypeIngredient = 0x21,
    kFormTypeMisc = 0x23,
    kFormTypeWeapon = 0x2b,
    kFormTypeAmmo = 0x2c,
    kFormTypeKey = 0x2f,
    kFormTypeAlchemy = 0x30,
    kFormTypeNote = 0x32
};

class BGSInventoryItem {
public:
    class Stack;
};

template <class Key>
struct ScatterTableSetStorage {
    struct Entry {
        Key key;
        Entry* next;
    };

    template <class Visitor>
    void Clear(Visitor visit)
    {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining--) {
                if (entry->next) {
                    visit(entry->key, entry->key);
                    entry->next = nullptr;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeOffset = capacity;
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* chainEnd;
    void* allocatorData;
    Entry* entries;
};

class BSFixedString {
public:
    const void* entry;

    bool operator==(const BSFixedString& other) const
    {
        return entry == other.entry;
    }
};

class PipboyArray {
public:
    void Clear();
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Visit();
    virtual void Write();
    virtual void Read();
    virtual void Reset();

private:
    unsigned char valueState[0x10];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T newValue)
    {
        if (value != newValue) {
            value = newValue;
            OnValueChanged();
        }
    }

protected:
    virtual void OnValueChanged();

private:
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(const BSFixedString& name)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(name.entry), 0);
        const auto* entry = members.Find(name, hash);
        return entry ? reinterpret_cast<T*>(entry->value) : nullptr;
    }

private:
    unsigned char objectState[0x20];
    ScatterTableMapStorage<BSFixedString, PipboyValue*> members;
};

extern "C" {
    extern BSFixedString DAT_145a69450; // InvComponents
    extern BSFixedString DAT_145a69468; // sortedIDS
    extern BSFixedString DAT_145a694b8; // stimpakObjectIDIsValid
    extern BSFixedString DAT_145a694c0; // radawayObjectIDIsValid

    void FUN_140c0a020(const BGSInventoryItem::Stack* const&, const BGSInventoryItem::Stack* const&);
}

template <class Element>
struct BSTList {
    struct Node {
        Node* next;
        Node* previous;
        Element item;
    };

    struct Iterator {
        Node* node;

        explicit Iterator(Node* current) : node(current) {}
        bool operator!=(Iterator other) const { return node != other.node; }
        void operator++() { node = node->next; }
        const Element& operator*() const { return node->item; }
    };

    Iterator begin() const
    {
        return Iterator(sentinel ? sentinel->next : nullptr);
    }

    Iterator end() const { return Iterator(sentinel); }

    void Clear()
    {
        if (sentinel) {
            for (Node* node = sentinel->next; node != sentinel;) {
                Node* next = node->next;
                FreeInventoryStorage(node);
                node = next;
            }
            sentinel->previous = sentinel;
            sentinel->next = sentinel;
        }
    }

    ~BSTList()
    {
        Clear();
        if (sentinel) {
            FreeInventoryStorage(sentinel);
            sentinel = nullptr;
        }
    }

    Node* sentinel;
};

struct TableId {
    unsigned int index;
};

class PipboyObjectPtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class PipboyInventoryData {
public:
    struct StackEntry {
        PipboyObject* object;
        TableId stackId;

        ~StackEntry() { TableId_Lookup(&stackId); }
    };

    struct ItemEntry : BSTList<StackEntry*> {};

private:
    void ClearAllItems();
    void ClearAllItemsOnSection(ENUM_FORM_ID);

    unsigned char baseState[0xe8];
    PipboyObject* inventory;
    unsigned char inventoryState[8];
    ScatterTableMapStorage<int, ItemEntry*> items;
    unsigned char itemMapState[8];
    ScatterTableMapStorage<const BGSComponent*, PipboyObject*> components;
    PipboyObjectPtrArray sortedObjects;
    unsigned char sortState[8];
    ScatterTableSetStorage<const BGSInventoryItem::Stack*> pendingStacks;
};

// The item map's empty visitor shares the pointer-map no-op body.
extern "C" void FUN_140c09f70(const int&, PipboyInventoryData::ItemEntry* const&);

// src: PC_PDB_2019 0x140c11880
void PipboyInventoryData::ClearAllItems()
{
    components.Clear(ComponentTableKernel::NoOpFunctor);

    sortedObjects.Clear();

    pendingStacks.Clear(FUN_140c0a020);

    ScatterTableMapStorage<int, ItemEntry*>::Iterator it;
    it.SeekFirst(items.entries, items.capacity);
    for (; it.entry != items.end(); ++it) {
        ItemEntry* item;
        it.GetValue(item);
        for (auto node = item->begin(); node != item->end(); ++node) {
            if (StackEntry* stack = *node) {
                stack->~StackEntry();
                FreeInventoryStorage(stack);
            }
        }
        item->~ItemEntry();
        FreeInventoryStorage(item);
    }
    items.Clear(FUN_140c09f70);

    if (auto* componentsArray = inventory->GetMember<PipboyArray>(DAT_145a69450)) {
        componentsArray->Clear();
    }
    if (auto* sortedIds = inventory->GetMember<PipboyArray>(DAT_145a69468)) {
        sortedIds->Clear();
    }
    if (auto* stimValid = inventory->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a694b8)) {
        stimValid->SetValue(false);
    }
    if (auto* radAwayValid = inventory->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a694c0)) {
        radAwayValid->SetValue(false);
    }

    ClearAllItemsOnSection(kFormTypeWeapon);
    ClearAllItemsOnSection(kFormTypeAmmo);
    ClearAllItemsOnSection(kFormTypeArmor);
    ClearAllItemsOnSection(kFormTypeNote);
    ClearAllItemsOnSection(kFormTypeAlchemy);
    ClearAllItemsOnSection(kFormTypeIngredient);
    ClearAllItemsOnSection(kFormTypeBook);
    ClearAllItemsOnSection(kFormTypeScroll);
    ClearAllItemsOnSection(kFormTypeKey);
    ClearAllItemsOnSection(kFormTypeMisc);
}
}   // namespace f4m_140c11880

// @f4 0x140c11f00
namespace f4m_140c11f00 {
// src: PDB 1.10.155
struct TESForm;

// src: PDB 1.10.155 (TESForm_vtbl, slot 71)
struct TESFormVtbl
{
    void* fn[71];
    unsigned int (*GetFilledSlots)(TESForm* form);
};

// src: PDB 1.10.155 (from the PDB class layout)
struct TESForm
{
    TESFormVtbl* pVtbl;                 // 0x00
    unsigned __int64 unk08;             // 0x08
    unsigned int iFormFlags;            // 0x10
    unsigned int iFormID;               // 0x14
    unsigned __int16 sInGameFormFlags;  // 0x18
    unsigned __int8 cFormType;          // 0x1a

    unsigned int GetFilledSlots()
    {
        return pVtbl->GetFilledSlots(this);
    }
};

// src: PDB 1.10.155
struct BGSInventoryItem
{
    TESForm* pObject;   // 0x00
    void* spStackData;  // 0x08
};

struct IKeywordFormBase;

// src: PDB 1.10.155 (IKeywordFormBase_vtbl)
struct IKeywordFormBaseVtbl
{
    void* dtr;
    bool (*HasKeyword)(const IKeywordFormBase* self, const TESForm* keyword, const void* instanceData);
};

// src: PDB 1.10.155
struct IKeywordFormBase
{
    IKeywordFormBaseVtbl* pVtbl;  // 0x00

    bool HasKeyword(const TESForm* keyword, const void* instanceData) const
    {
        return pVtbl->HasKeyword(this, keyword, instanceData);
    }
};

// src: PDB 1.10.155
struct BGSKeywordForm
{
    void** pComponentVtbl;          // 0x00 (BaseFormComponent)
    IKeywordFormBase keywordBase;   // 0x08
};

// Callback of the equipped-item scan; holds the captured result variable.
struct InventoryTypeCapture
{
    unsigned int* pType;
};

extern TESForm* DAT_1459dd8d0;

const BGSKeywordForm* FUN_1401414e0(const TESForm* form);

// True while no equipped item has matched yet.
unsigned int FUN_140c11f00(InventoryTypeCapture* capture, const BGSInventoryItem* item)
{
    TESForm* form = item->pObject;
    bool empty = false;
    if (item->pObject->cFormType == 0x1D && form != nullptr &&
        form->cFormType == 0x1D && (form->GetFilledSlots() & 0x7C0) != 0)
    {
        const BGSKeywordForm* keywords = FUN_1401414e0(item->pObject);
        bool hasKeyword = false;
        if (keywords != nullptr)
            hasKeyword = keywords->keywordBase.HasKeyword(DAT_1459dd8d0, nullptr);
        *capture->pType = (hasKeyword != 0) + 1;
    }
    empty = *capture->pType == 0;
    return empty;
}
}   // namespace f4m_140c11f00
