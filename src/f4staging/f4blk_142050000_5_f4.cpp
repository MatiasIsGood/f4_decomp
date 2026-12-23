// src/f4staging/f4blk_142050000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420554a0
namespace f4m_1420554a0 {
// Open-addressing hash set with cached hashes (Scaleform GFx HashSetBase layout). Each 64-byte entry holds the
// chain link, the cached hash and a 48-byte value: an integer key, a reference-counted string node and a script value.

struct StringNode
{
    const char* data;   // 00
    void* manager;      // 08
    StringNode* next;   // 10
    uint32_t refCount;  // 18
    uint32_t size;      // 1C

    void AddRef() { ++refCount; }
    void Release();
};

void FUN_1421aca00(StringNode* node);

inline void StringNode::Release()
{
    if (--refCount == 0)
        FUN_1421aca00(this);
}

struct ScriptValue
{
    uint32_t flags;     // 00
    uint32_t unk04;     // 04
    void* bonus;        // 08
    void* value;        // 10
    void* extra;        // 18

    void FUN_142080fd0(const ScriptValue& other);
};

struct HashValuePair
{
    int32_t key;        // 00
    StringNode* name;   // 08
    ScriptValue value;  // 10

    HashValuePair(const HashValuePair& other) { FUN_14205af00(other); }
    void FUN_14205af00(const HashValuePair& other);

    HashValuePair& operator=(const HashValuePair& other)
    {
        key = other.key;
        StringNode* newName = other.name;
        newName->AddRef();
        name->Release();
        name = newName;
        value.FUN_142080fd0(other.value);
        return *this;
    }
};

struct HashEntry
{
    int64_t nextInChain;  // -2 empty, -1 end of chain
    uint64_t hashValue;
    HashValuePair value;

    HashEntry(const HashValuePair& key, int64_t next) : nextInChain(next), value(key) {}
    HashEntry(const HashEntry& other) : nextInChain(other.nextInChain), hashValue(other.hashValue), value(other.value) {}

    bool IsEmpty() const { return nextInChain == -2; }
};

struct HashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    // entries follow

    HashEntry& E(uint64_t index) { return reinterpret_cast<HashEntry*>(this + 1)[index]; }
};

struct HashSet
{
    HashTable* table;

    void FUN_142083190(void* heapAddr);
    void FUN_1420554a0(void* heapAddr, const HashValuePair& key, uint64_t hashValue);
};

void HashSet::FUN_1420554a0(void* heapAddr, const HashValuePair& key, uint64_t hashValue)
{
    FUN_142083190(heapAddr);
    hashValue &= table->sizeMask;
    table->entryCount++;

    int64_t index = hashValue;
    HashEntry* naturalEntry = &table->E(index);

    if (naturalEntry->IsEmpty())
    {
        new (naturalEntry) HashEntry(key, -1);
    }
    else
    {
        int64_t blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & table->sizeMask;
        } while (!table->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &table->E(blankIndex);

        if (naturalEntry->hashValue == (uint64_t)index)
        {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->value = key;
            naturalEntry->nextInChain = blankIndex;
        }
        else
        {
            int64_t collidedIndex = naturalEntry->hashValue;
            for (;;)
            {
                HashEntry* entry = &table->E(collidedIndex);
                if (entry->nextInChain == index)
                {
                    new (blankEntry) HashEntry(*naturalEntry);
                    entry->nextInChain = blankIndex;
                    break;
                }
                collidedIndex = entry->nextInChain;
            }
            naturalEntry->value = key;
            naturalEntry->nextInChain = -1;
        }
    }

    naturalEntry->hashValue = hashValue;
}
}   // namespace f4m_1420554a0

// @f4 0x142055ee0
namespace f4m_142055ee0 {
struct RefCountedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
    uint32_t hashValue;

    void AddRef() { ++refCount; }
    void Release();
};

void FUN_1421aca00(RefCountedObject* object);

inline void RefCountedObject::Release()
{
    if (--refCount == 0)
        FUN_1421aca00(this);
}

struct NodeData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void FUN_142080fd0(const NodeData& other);
};

struct NodeValue
{
    RefCountedObject* object;
    NodeData data;

    NodeValue(const NodeValue& other) { FUN_14205b220(other); }
    void FUN_14205b220(const NodeValue& other);

    NodeValue& operator=(const NodeValue& other)
    {
        RefCountedObject* newObject = other.object;
        newObject->AddRef();
        object->Release();
        object = newObject;
        data.FUN_142080fd0(other.data);
        return *this;
    }
};

struct HashEntry
{
    int64_t nextInChain;
    NodeValue value;

    HashEntry(const NodeValue& key, int64_t next) : nextInChain(next), value(key) {}
    HashEntry(const HashEntry& other) : nextInChain(other.nextInChain), value(other.value) {}

    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t mask) const { return value.object->hashValue & mask; }
};

struct HashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    HashEntry entries[1];
};

struct HashSet
{
    HashTable* table;

    void FUN_142083370(void* heapAddr);
    HashEntry& E(uint64_t index) { return table->entries[index]; }
    void FUN_142055ee0(void* heapAddr, const NodeValue& key, uint64_t hashValue);
};



void HashSet::FUN_142055ee0(void* heapAddr, const NodeValue& key, uint64_t hashValue)
{
    FUN_142083370(heapAddr);
    hashValue &= table->sizeMask;
    table->entryCount++;

    int64_t index = hashValue;
    HashEntry* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty())
    {
        new (naturalEntry) HashEntry(key, -1);
    }
    else
    {
        int64_t blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & table->sizeMask;
        } while (!E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(table->sizeMask) == (uint64_t)index)
        {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->value = key;
            naturalEntry->nextInChain = blankIndex;
        }
        else
        {
            int64_t collidedIndex = naturalEntry->GetCachedHash(table->sizeMask);
            for (;;)
            {
                HashEntry* entry = &E(collidedIndex);
                if (entry->nextInChain == index)
                {
                    new (blankEntry) HashEntry(*naturalEntry);
                    entry->nextInChain = blankIndex;
                    break;
                }
                collidedIndex = entry->nextInChain;
            }
            naturalEntry->value = key;
            naturalEntry->nextInChain = -1;
        }
    }
}
}   // namespace f4m_142055ee0
