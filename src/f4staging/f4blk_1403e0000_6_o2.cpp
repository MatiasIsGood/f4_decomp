// src/f4staging/f4blk_1403e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x1403e6010
namespace f4m_1403e6010 {
// FUN_1403e6010: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool FUN_1403e6010(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::FUN_1403e6010(const uint32_t& value)
{
    uint32_t index = Find(value);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1403e6010

// @f4 0x1403e60b0
namespace f4m_1403e60b0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct BSMultiBoundNode;

struct PtrHandle { unsigned int uiBits; PtrHandle& operator=(const PtrHandle& arOther) { uiBits = arOther.uiBits; return *this; } };
struct HandleEntry {
    BSMultiBoundNode* key;
    PtrHandle value;
    HandleEntry* next;
};

struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* FUN_1403e8c40(HandleEntry* apEntries);
    bool FUN_1403e60b0(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e60b0
bool HandleKernel::FUN_1403e60b0(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = FUN_1403e8c40(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403e60b0

// @f4 0x1403e6220
namespace f4m_1403e6220 {
struct ScatterEntry_1403e6220 {
    uint64_t key;
    ScatterEntry_1403e6220* next;

    ScatterEntry_1403e6220(const uint64_t& newKey, ScatterEntry_1403e6220* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1403e6220;
extern ScatterEntry_1403e6220* FUN_1403e8ca0(ScatterTable_1403e6220* table, ScatterEntry_1403e6220* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1403e6220 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e6220* sentinel;

    bool SetAt(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1403e6220
bool ScatterTable_1403e6220::SetAt(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e6220* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e6220(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e6220* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1403e6220* freeEntry = FUN_1403e8ca0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1403e6220* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e6220(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e6220), entry, sizeof(ScatterEntry_1403e6220));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e6220(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e6220

// @f4 0x1403e6350
namespace f4m_1403e6350 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct HandleKey {
    unsigned int uiHandle;
    unsigned int uiIndex;
    bool operator==(const HandleKey& arOther) const { return uiHandle == arOther.uiHandle && uiIndex == arOther.uiIndex; }
    HandleKey& operator=(const HandleKey& arOther) { uiHandle = arOther.uiHandle; uiIndex = arOther.uiIndex; return *this; }
};
struct HandleEntry {
    HandleKey key;
    unsigned int value;
    HandleEntry* next;
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* FUN_1403e8cf0(HandleEntry* apEntries);
    bool FUN_1403e6350(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e6350
bool HandleKernel::FUN_1403e6350(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = FUN_1403e8cf0(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403e6350

// @f4 0x1403e64e0
namespace f4m_1403e64e0 {
struct ScatterEntry_1403e64e0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1403e64e0* next;

    ScatterEntry_1403e64e0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1403e64e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e64e0;
extern ScatterEntry_1403e64e0* FUN_1403e8d50(ScatterTable_1403e64e0* table, ScatterEntry_1403e64e0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e64e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e64e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1403e64e0::InsertEntry(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e64e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e64e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e64e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e64e0* freeEntry = FUN_1403e8d50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1403e64e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e64e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e64e0), entry, sizeof(ScatterEntry_1403e64e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e64e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e64e0

// @f4 0x1403e6650
namespace f4m_1403e6650 {
struct ScatterEntry_1403e6650 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1403e6650* next;

    ScatterEntry_1403e6650(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1403e6650* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e6650;
extern ScatterEntry_1403e6650* FUN_1403e8db0(ScatterTable_1403e6650* table, ScatterEntry_1403e6650* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e6650 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e6650* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool FUN_1403e6650(ScatterEntry_1403e6650* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1403e6650::FUN_1403e6650(ScatterEntry_1403e6650* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e6650* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e6650(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e6650* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e6650* freeEntry = FUN_1403e8db0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1403e6650* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e6650(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e6650), entry, sizeof(ScatterEntry_1403e6650));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e6650(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e6650

// @f4 0x1403e67c0
namespace f4m_1403e67c0 {
struct NiRefObj_1403e67c0 {
    virtual ~NiRefObj_1403e67c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1403e67c0 {
    NiRefObj_1403e67c0* ptr;

    __forceinline NiPtr_1403e67c0& operator=(const NiPtr_1403e67c0& other) {
        NiRefObj_1403e67c0* old = ptr;
        NiRefObj_1403e67c0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1403e67c0(const NiPtr_1403e67c0& other) : ptr(other.ptr) {
        NiRefObj_1403e67c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1403e67c0 {
    uint32_t key;
    NiPtr_1403e67c0 value;
    ScatterEntry_1403e67c0* next;

    ScatterEntry_1403e67c0(const uint32_t& newKey, const NiPtr_1403e67c0& newValue, ScatterEntry_1403e67c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e67c0;
extern ScatterEntry_1403e67c0* FUN_1403e8e10(ScatterTable_1403e67c0* table, ScatterEntry_1403e67c0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e67c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e67c0* sentinel;

    bool SetAt(ScatterEntry_1403e67c0* entries, uint32_t hash, const uint32_t* key, const NiPtr_1403e67c0* value);
};

// src: PC_PDB_2019 0x1403e67c0
bool ScatterTable_1403e67c0::SetAt(ScatterEntry_1403e67c0* entries, uint32_t hash, const uint32_t* key, const NiPtr_1403e67c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e67c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e67c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e67c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e67c0* freeEntry = FUN_1403e8e10(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1403e67c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e67c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e67c0), entry, sizeof(ScatterEntry_1403e67c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e67c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e67c0

// @f4 0x1403e6990
namespace f4m_1403e6990 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1403e9620(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1403e60b0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1403e6990(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1403e60b0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1403e9620(table);
    }
}
}   // namespace f4m_1403e6990

// @f4 0x1403e6a20
namespace f4m_1403e6a20 {
struct Entry
{
    const void* key;
    Entry* next;
};

struct PointerTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct KeyPolicy;
struct InsertPolicy;

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);
bool FUN_1403e6220(PointerTable* table, Entry* entries, uint32_t hash,
                   const void* const* key, const KeyPolicy* keyPolicy,
                   const InsertPolicy* insertPolicy);
void FUN_1403e9730(PointerTable* table);

void FUN_1403e6a20(PointerTable* table, const void* const* key,
                   const KeyPolicy* keyPolicy, const InsertPolicy* insertPolicy)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, *key, 0);
    const uint32_t hash = computedHash;
    while (!FUN_1403e6220(table, table->entries, hash, key, keyPolicy, insertPolicy))
        FUN_1403e9730(table);
}
}   // namespace f4m_1403e6a20

// @f4 0x1403e6ab0
namespace f4m_1403e6ab0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1403e9840(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1403e6350(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1403e6ab0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1403e6350(table, table->entries, keyHash, key, value, extra)) {
        FUN_1403e9840(table);
    }
}
}   // namespace f4m_1403e6ab0

// @f4 0x1403e6b40
namespace f4m_1403e6b40 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1403e64e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1403e9950(Object* object);

// Retries an operation until it succeeds.
void FUN_1403e6b40(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1403e64e0(object, object->field_20, value, id, arg, extra))
        FUN_1403e9950(object);
}
}   // namespace f4m_1403e6b40

// @f4 0x1403e6bd0
namespace f4m_1403e6bd0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1403e6650(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1403e9a60(Object* object);

// Retries an operation until it succeeds.
void FUN_1403e6bd0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1403e6650(object, object->field_20, value, id, arg, extra))
        FUN_1403e9a60(object);
}
}   // namespace f4m_1403e6bd0

// @f4 0x1403e6c60
namespace f4m_1403e6c60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1403e67c0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1403e9b70(Object* object);

// Retries an operation until it succeeds.
void FUN_1403e6c60(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1403e67c0(object, object->field_20, value, id, arg, extra))
        FUN_1403e9b70(object);
}
}   // namespace f4m_1403e6c60

// @f4 0x1403e6cf0
namespace f4m_1403e6cf0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1403e4d60(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1403e6cf0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1403e4d60(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1403e6cf0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403e6cf0

// @f4 0x1403e6e50
namespace f4m_1403e6e50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1403e6e50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1403e6e50
