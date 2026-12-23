// src/f4staging/f4blk_140c10000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c11300
namespace f4m_140c11300 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    uint32_t GetFormID() const { return formID; }
    uint8_t GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

class BSFixedString {
public:
    explicit BSFixedString(const char* text);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* GetData() const { return data; }

private:
    const char* data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void Deallocate(void* block, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};

struct TableId;
void TableId_Lookup(TableId*);

struct TableId {
    ~TableId() { TableId_Lookup(this); }

    uint32_t index;
    uint32_t generation;
};

namespace InventoryInterface {
class Handle {
    TableId id;
};
}

class BSBinarySerializer;
namespace Json {
class Value;
}

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual uint8_t GetType() const;

private:
    unsigned int uiId;
    bool isDirtyToGame;
    bool isDirtyToCompanion;
    PipboyValue* parentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T GetValue() const { return value; }

    void SetValue(const T& newValue)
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

class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;
    void RemoveElement(unsigned int index);

    PipboyValue* operator[](unsigned int index) const { return static_cast<PipboyValue**>(elements.data)[index]; }

private:
    BSTArrayHeapAllocator elements;
    BSTArrayBase elementCount;
};

template <class Key>
struct BSTScatterTableHash;

template <>
struct BSTScatterTableHash<int> {
    static void Generate(unsigned int& crc, int key) { BSCRC32::GenerateCRC(crc, static_cast<unsigned int>(key), 0); }
};

template <>
struct BSTScatterTableHash<BSFixedString> {
    static void Generate(unsigned int& crc, const BSFixedString& key)
    {
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.GetData()), 0);
    }
};

template <class Key, class Value>
class BSTScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Entry* buckets, unsigned int crc, const Key& key) const
    {
        const Entry* match = nullptr;
        if (buckets) {
            const Entry* entry = &buckets[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }

public:
    template <class T>
    bool GetAt(const Key& key, T*& value) const
    {
        unsigned int crc;
        BSTScatterTableHash<Key>::Generate(crc, key);
        return GetAt(key, crc, value);
    }

    template <class T>
    bool GetAt(const Key& key, unsigned int crc, T*& value) const
    {
        const Entry* entry = Find(entries, crc, key);
        const bool found = entry != nullptr;
        if (found)
            value = static_cast<T*>(entry->value);
        return found;
    }

    void RemoveAt(unsigned int crc, const Key& key)
    {
        if (!entries)
            return;

        Entry* entry = entries + ((capacity - 1) & static_cast<uint64_t>(crc));
        if (!entry->next)
            return;

        Entry* previous = nullptr;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = nullptr;
                } else {
                    entry->next = nullptr;
                    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                    next->next = nullptr;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
    }

private:
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    uint64_t allocatorState;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedString& name)
    {
        T* value = nullptr;
        members.GetAt(name, value);
        return value;
    }

private:
    unsigned char memberState[8];
    BSTScatterTable<BSFixedString, PipboyValue*> members;
};

class BSTListHeapAllocator {};

template <class T, class Allocator>
class BSTList {
    struct Node {
        Node* next;
        Node* prev;
        T value;
    };

public:
    class Iterator {
    public:
        explicit Iterator(Node* node) : node(node) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return node != other.node; }
        const T& operator*() const { return node->value; }
        Iterator& operator++()
        {
            node = node->next;
            return *this;
        }

    private:
        Node* node;
    };

    Iterator begin() const { return Iterator(sentinel ? sentinel->next : nullptr); }
    Iterator end() const { return Iterator(sentinel); }

    unsigned int GetSize() const
    {
        unsigned int size = 0;
        if (sentinel) {
            for (Node* node = sentinel->next; node != sentinel; node = node->next)
                ++size;
        }
        return size;
    }

    void Clear();

    ~BSTList()
    {
        Clear();
        if (Node* head = sentinel) {
            MemoryManager::GetSingleton()->Deallocate(head, false);
            sentinel = nullptr;
        }
    }

private:
    Node* sentinel;
};

extern const BSFixedString formIdKey_DAT_145a69340;
extern const BSFixedString hasStimpakKey_DAT_145a694b8;
extern const BSFixedString hasRadAwayKey_DAT_145a694c0;
extern TESBoundObject* stimpak_DAT_1459dcbb0;
extern TESBoundObject* radAway_DAT_1459dcc20;

class PipboyInventoryData {
    struct StackEntry {
        PipboyObject* object;
        InventoryInterface::Handle handle;

        static void operator delete(void* storage)
        {
            MemoryManager::GetSingleton()->Deallocate(storage, false);
        }
    };

    struct ItemEntry {
        BSTList<StackEntry*, BSTListHeapAllocator> stacks;

        static void operator delete(void* storage)
        {
            MemoryManager::GetSingleton()->Deallocate(storage, false);
        }
    };

    void RemoveItem(const BGSInventoryItem* item);
    void RemoveComponents(const BGSInventoryItem* item);
    void RemoveObjectFromSortData(PipboyObject* object);
    void IncrementVersion();

    unsigned char dataGroupState[0xe8];
    PipboyObject* inventory;
    uint64_t inventoryState;
    BSTScatterTable<int, ItemEntry*> itemEntries;
};

// src: PC_PDB_2019 0x140c11300
void PipboyInventoryData::RemoveItem(const BGSInventoryItem* item)
{
    const int formId = item->object->GetFormID();
    ItemEntry* entry = nullptr;
    if (!itemEntries.GetAt(formId, entry))
        return;

    for (auto stack = entry->stacks.begin(); stack != entry->stacks.end() && entry->stacks.GetSize(); ++stack) {
        if (*stack) {
            RemoveObjectFromSortData((*stack)->object);
            delete *stack;
        }
        RemoveComponents(item);
    }
    {
        unsigned int crc;
        BSTScatterTableHash<int>::Generate(crc, formId);
        itemEntries.RemoveAt(crc, formId);
    }
    delete entry;

    char formTypeText[10];
    FormatTextBuffer(formTypeText, sizeof(formTypeText), "%d", item->object->GetFormType());
    const BSFixedString name(formTypeText);
    PipboyArray* array = inventory->GetMember<PipboyArray>(name);
    if (array) {
        for (unsigned int index = 0; index < array->GetSize(); ++index) {
            PipboyObject* object = static_cast<PipboyObject*>((*array)[index]);
            if (object->GetMember<PipboyPrimitiveValue<unsigned int>>(formIdKey_DAT_145a69340)->GetValue() ==
                static_cast<unsigned int>(formId))
                array->RemoveElement(index);
        }
    }

    if (item->object->GetFormID() == stimpak_DAT_1459dcbb0->GetFormID())
        inventory->GetMember<PipboyPrimitiveValue<bool>>(hasStimpakKey_DAT_145a694b8)->SetValue(false);
    if (item->object->GetFormID() == radAway_DAT_1459dcc20->GetFormID())
        inventory->GetMember<PipboyPrimitiveValue<bool>>(hasRadAwayKey_DAT_145a694c0)->SetValue(false);
    IncrementVersion();
}
}   // namespace f4m_140c11300

// @f4 0x140c11df0
namespace f4m_140c11df0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

extern "C" const char DAT_142c4c18c[];

class PipboyValue
{
public:
};

class PipboyArray : public PipboyValue
{
public:
    void Clear();
};

struct PipboyMemberMap
{
    struct Entry
    {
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

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    char pad00[0x18];
    PipboyMemberMap Members;   // +0x18
};

enum ENUM_FORM_ID
{
};

class PipboyInventoryData
{
private:
    void ClearAllItemsOnSection(ENUM_FORM_ID aiItemtypeID);

    char pad00[0xe8];
    PipboyObject* pSections;   // +E8
};

// src: PC_PDB_2019 0x140c11df0
void PipboyInventoryData::ClearAllItemsOnSection(ENUM_FORM_ID aiItemtypeID)
{
    char acBuffer[10];
    FormatTextBuffer(acBuffer, 10, DAT_142c4c18c, aiItemtypeID);
    BSFixedString kName(acBuffer);
    PipboyValue* pValue = 0;
    pSections->GetMember(kName, pValue);
    if (pValue)
        static_cast<PipboyArray*>(pValue)->Clear();
}
}   // namespace f4m_140c11df0

// @f4 0x140c11fb0
namespace f4m_140c11fb0 {
// A reference-counted object released through a virtual call.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);

    long refCount;
};

// A 16-byte local built from the actor; it holds a counted reference.
struct ActorRef {
    ~ActorRef()
    {
        RefCounted* object = ref;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis(1);
        }
    }

    uint64_t unk00;
    RefCounted* ref;
};

struct Manager {
    uint64_t unk00;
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
    void* unkA8;
};

struct Actor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

// One entry of the value table: a key and the amount accumulated for it.
struct KeyedValue {
    uint32_t key;
    float value;
};

struct KeyedValueTable {
    uint64_t unk00;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;
};

// The values the callback captures.
struct AccumulateCaptures {
    uint64_t* source;
    float* scale;
    float* bonus;
    KeyedValueTable* table;
};

extern void* DAT_145aa4388;
extern float DAT_142c48d60;

void FUN_1402f7b50(ActorRef* out, Actor* actor, int flags);
bool FUN_140560d00(int id, void* form, uint64_t* source, ActorRef* target, void* extra, float* value);
Manager* FUN_14006b1f0();
uint32_t FUN_140af1610(Actor* actor);

int FUN_140c11fb0(AccumulateCaptures* captures, Actor* actor, int amount)
{
    ActorRef target;
    FUN_1402f7b50(&target, actor, 0);

    float modifier = DAT_142c48d60;
    FUN_140560d00(0x5d, DAT_145aa4388, captures->source, &target, 0, &modifier);

    float value = (float)amount * *captures->scale * modifier;
    void* location = actor->unk20;
    if (location == FUN_14006b1f0()->unkA8) {
        value += *captures->bonus;
    }

    uint32_t key = FUN_140af1610(actor);
    KeyedValueTable* table = captures->table;
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < table->count.size && index == 0xFFFFFFFF; ++i) {
        if (key == static_cast<KeyedValue*>(table->items.data)[i].key) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        static_cast<KeyedValue*>(table->items.data)[index].value += value;
    }
    return 1;
}
}   // namespace f4m_140c11fb0
