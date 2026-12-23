// src/f4staging/f4blk_142750000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x1427560b0
namespace f4m_1427560b0 {
struct TimedEntry {
    long refCount;
};

struct TimedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern float DAT_143845850;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

int64_t FUN_141b158f0();
void FUN_14271b7e0(TimedEntry* entry);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);
void RemoveEntry(TimedEntryArray* entries, uint32_t index)
{
    uint32_t count = 1;
    uint32_t tail = entries->base.size - index - 1;
    TimedEntry* entry = static_cast<TimedEntry**>(entries->allocator.data)[index];
    if (tail < count) {
        count = tail;
    }
    if (entry && _InterlockedDecrement(&entry->refCount) == 0) {
        FUN_14271b7e0(entry);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, entry, 0);
    }
    entries->base.MoveItems(entries->allocator.data, index, entries->base.size - count, count, sizeof(TimedEntry*));
    --entries->base.size;
}

bool FUN_1427560b0(float seconds, TimedEntryArray* entries, uint32_t* cursor)
{
    int64_t start = FUN_141b158f0();
    bool empty = entries->base.size == 0;
    bool removed = false;
    int64_t budget = static_cast<int64_t>(DAT_143845850 * seconds);
    if (*cursor >= entries->base.size) {
        *cursor = entries->base.size - 1;
    }
    uint32_t index = *cursor;
    if (!empty) {
        do {
            size_t slot = index;
            void** items = static_cast<void**>(entries->allocator.data);
            if (!items[slot] || static_cast<TimedEntry*>(items[slot])->refCount == 1) {
                removed = true;
                RemoveEntry(entries, index);
                empty = entries->base.size == 0;
                if (!empty && *cursor >= entries->base.size) {
                    *cursor = entries->base.size - 1;
                }
            } else {
                ++index;
            }
            if (index >= entries->base.size) {
                index = 0;
            }
            if (index == *cursor) {
                break;
            }
            if (seconds > 0.0f && FUN_141b158f0() - start > budget) {
                break;
            }
        } while (!empty);
    }
    *cursor = index;
    return removed;
}
}   // namespace f4m_1427560b0

// @f4 0x142756250
namespace f4m_142756250 {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor_140063c60
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode_140063c60
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode_140063c60 * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool FUN_142756250(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
{
    BTreeSearchNode_140063c60 const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_142756250

// @f4 0x1427562d0
namespace f4m_1427562d0 {
struct RefCounted_1427562d0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_142703a20(RefCounted_1427562d0* obj);
}

struct SmartPtr_1427562d0 {
    RefCounted_1427562d0* ptr;

    __forceinline SmartPtr_1427562d0& operator=(const SmartPtr_1427562d0& other) {
        RefCounted_1427562d0* old = ptr;
        RefCounted_1427562d0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_142703a20(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1427562d0(const SmartPtr_1427562d0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1427562d0 value;
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1427562d0& newValue, UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427562d0* value);
};

bool UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427562d0* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427562d0

// @f4 0x1427564b0
namespace f4m_1427564b0 {
struct RefCounted_1427564b0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_142703a20(RefCounted_1427564b0* obj);
}

struct SmartPtr_1427564b0 {
    RefCounted_1427564b0* ptr;

    __forceinline SmartPtr_1427564b0& operator=(const SmartPtr_1427564b0& other) {
        RefCounted_1427564b0* old = ptr;
        RefCounted_1427564b0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_142703a20(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1427564b0(const SmartPtr_1427564b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1427564b0 {
    uint32_t key;
    SmartPtr_1427564b0 value;
    ScatterEntry_1427564b0* next;

    ScatterEntry_1427564b0(const uint32_t& newKey, const SmartPtr_1427564b0& newValue, ScatterEntry_1427564b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1427564b0;
extern ScatterEntry_1427564b0* FUN_142766ed0(ScatterTable_1427564b0* table, ScatterEntry_1427564b0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1427564b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427564b0* sentinel;

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1427564b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427564b0* value);
};

bool ScatterTable_1427564b0::InsertEntry(ScatterEntry_1427564b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427564b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427564b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427564b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427564b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1427564b0* freeEntry = FUN_142766ed0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1427564b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1427564b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427564b0), entry, sizeof(ScatterEntry_1427564b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1427564b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427564b0

// @f4 0x142756690
namespace f4m_142756690 {
struct FixedStr_142756690 {
    const void* pData;
};

extern "C" void FUN_141b41d70(FixedStr_142756690* dst, const FixedStr_142756690* src);

struct RefObj_142756690 {
    virtual ~RefObj_142756690();
    volatile long refCount;
};

struct SmartPtr_142756690 {
    RefObj_142756690* ptr;

    __forceinline void InitFrom(const SmartPtr_142756690& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_142756690& o) {
        RefObj_142756690* old = ptr;
        RefObj_142756690* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_142756690;
struct ScatterTable_142756690;

extern "C" void FUN_1427637c0(ScatterEntry_142756690* dst, ScatterEntry_142756690* next, const FixedStr_142756690* key, const SmartPtr_142756690* value);
extern ScatterEntry_142756690* FUN_142766f30(ScatterTable_142756690* table, ScatterEntry_142756690* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_142756690 {
    FixedStr_142756690 key;
    SmartPtr_142756690 value;
    ScatterEntry_142756690* next;

    __forceinline ScatterEntry_142756690(ScatterEntry_142756690* nextEntry, const FixedStr_142756690& newKey, const SmartPtr_142756690& newValue) {
        FUN_141b41d70(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_142756690 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756690* sentinel;

    bool SetAt(ScatterEntry_142756690* entries, uint32_t hash, const FixedStr_142756690* key, const SmartPtr_142756690* value);
};

// src: PC_PDB_2019 0x142756690
bool ScatterTable_142756690::SetAt(ScatterEntry_142756690* entries, uint32_t hash, const FixedStr_142756690* key, const SmartPtr_142756690* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756690* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756690(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756690* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756690* freeEntry = FUN_142766f30(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142756690* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1427637c0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756690), entry, sizeof(ScatterEntry_142756690));
                        home->next = freeEntry;
                        FUN_1427637c0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756690

// @f4 0x142756840
namespace f4m_142756840 {
struct FixedStr_142756840;
extern "C" void FUN_141b41d70(FixedStr_142756840* dst, const FixedStr_142756840* src);

struct FixedStr_142756840 {
    void* pData;
    __forceinline FixedStr_142756840(const FixedStr_142756840& o) { FUN_141b41d70(this, &o); }
};

struct RefObj_142756840 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_14275cb80(RefObj_142756840* obj);
}

struct SmartPtr_142756840 {
    RefObj_142756840* ptr;

    __forceinline SmartPtr_142756840& operator=(const SmartPtr_142756840& other) {
        RefObj_142756840* old = ptr;
        RefObj_142756840* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_14275cb80(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_142756840(const SmartPtr_142756840& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_142756840;
extern "C" void FUN_142763810(ScatterEntry_142756840* dst, ScatterEntry_142756840* next, const FixedStr_142756840* key, const SmartPtr_142756840* value);

struct ScatterEntry_142756840 {
    FixedStr_142756840 key;
    SmartPtr_142756840 value;
    ScatterEntry_142756840* next;

    __forceinline ScatterEntry_142756840(ScatterEntry_142756840* nextEntry, const FixedStr_142756840& newKey, const SmartPtr_142756840& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142756840;
extern ScatterEntry_142756840* FUN_142766f90(ScatterTable_142756840* table, ScatterEntry_142756840* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142756840 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756840* sentinel;
    bool SetAt(ScatterEntry_142756840* entries, uint32_t hash, const FixedStr_142756840* key, const SmartPtr_142756840* value);
};

// src: PC_PDB_2019 0x142756840
bool ScatterTable_142756840::SetAt(ScatterEntry_142756840* entries, uint32_t hash, const FixedStr_142756840* key, const SmartPtr_142756840* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756840* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756840(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756840* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756840* freeEntry = FUN_142766f90(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142756840* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_142763810(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756840), entry, sizeof(ScatterEntry_142756840));
                        home->next = freeEntry;
                        FUN_142763810(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756840

// @f4 0x142756a10
namespace f4m_142756a10 {
struct RefObj_142756a10 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_142718050(RefObj_142756a10* obj);
}

struct SmartPtr_142756a10 {
    RefObj_142756a10* ptr;

    __forceinline SmartPtr_142756a10& operator=(const SmartPtr_142756a10& other) {
        RefObj_142756a10* old = ptr;
        RefObj_142756a10* p = other.ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_142718050(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_142756a10(const SmartPtr_142756a10& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct LoadedArrayEntry_142756a10 {
    SmartPtr_142756a10 arr;
    uint32_t flag;
    LoadedArrayEntry_142756a10(const LoadedArrayEntry_142756a10& o) : arr(o.arr), flag(o.flag) {}
    __forceinline LoadedArrayEntry_142756a10& operator=(const LoadedArrayEntry_142756a10& o) {
        arr = o.arr;
        flag = o.flag;
        return *this;
    }
};

struct ScatterEntry_142756a10 {
    uint64_t key;
    LoadedArrayEntry_142756a10 value;
    ScatterEntry_142756a10* next;
    ScatterEntry_142756a10(const uint64_t& newKey, const LoadedArrayEntry_142756a10& newValue, ScatterEntry_142756a10* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142756a10;
extern ScatterEntry_142756a10* FUN_142766ff0(ScatterTable_142756a10* table, ScatterEntry_142756a10* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_142756a10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756a10* sentinel;
    bool SetAt(ScatterEntry_142756a10* entries, uint32_t hash, const uint64_t* key, const LoadedArrayEntry_142756a10* value);
};

// src: PC_PDB_2019 0x142756a10
bool ScatterTable_142756a10::SetAt(ScatterEntry_142756a10* entries, uint32_t hash, const uint64_t* key, const LoadedArrayEntry_142756a10* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756a10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756a10(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756a10* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756a10* freeEntry = FUN_142766ff0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_142756a10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142756a10(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756a10), entry, sizeof(ScatterEntry_142756a10));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142756a10(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756a10

// @f4 0x142756c00
namespace f4m_142756c00 {
struct SharedArr_142756c00 { uint64_t unk00[2]; };
extern "C" void FUN_14275cef0(SharedArr_142756c00* dst, const SharedArr_142756c00* src);
struct ScatterEntry_142756c00;
struct ScatterTable_142756c00;

extern "C" {
void FUN_142758bd0(ScatterEntry_142756c00* dst, const uint64_t* key, const SharedArr_142756c00* value);
}
extern ScatterEntry_142756c00* FUN_142767040(ScatterTable_142756c00* table, ScatterEntry_142756c00* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterEntry_142756c00 {
    uint64_t key;
    SharedArr_142756c00 value;
    ScatterEntry_142756c00* next;

    __forceinline ScatterEntry_142756c00(ScatterEntry_142756c00* nextEntry, const uint64_t& newKey, const SharedArr_142756c00& newValue) {
        FUN_142758bd0(this, &newKey, &newValue); next = nextEntry;
    }
};

struct ScatterTable_142756c00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756c00* sentinel;

    bool SetAt(ScatterEntry_142756c00* entries, uint32_t hash, const uint64_t* key, const SharedArr_142756c00* value);
};

// src: PC_PDB_2019 0x142756c00
bool ScatterTable_142756c00::SetAt(ScatterEntry_142756c00* entries, uint32_t hash, const uint64_t* key, const SharedArr_142756c00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756c00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756c00(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756c00* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_14275cef0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756c00* freeEntry = FUN_142767040(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_142756c00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142756c00(entry->next, *key, *value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756c00), entry, sizeof(ScatterEntry_142756c00));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142756c00(sentinel, *key, *value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756c00

// @f4 0x142756d60
namespace f4m_142756d60 {
struct RefObj_142756d60 {
    volatile long refCount;
};

struct SmartPtr_142756d60 {
    RefObj_142756d60* ptr;
    SmartPtr_142756d60(const SmartPtr_142756d60& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_142756d60 {
    uint64_t key;
    SmartPtr_142756d60 value;
    ScatterEntry_142756d60* next;
    ScatterEntry_142756d60(const uint64_t& newKey, const SmartPtr_142756d60& newValue, ScatterEntry_142756d60* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142756d60;
extern ScatterEntry_142756d60* FUN_142767090(ScatterTable_142756d60* table, ScatterEntry_142756d60* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_14275d0e0(SmartPtr_142756d60* dst, const SmartPtr_142756d60* src);

struct ScatterTable_142756d60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756d60* sentinel;
    bool SetAt(ScatterEntry_142756d60* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142756d60* value);
};

// src: PC_PDB_2019 0x142756d60
bool ScatterTable_142756d60::SetAt(ScatterEntry_142756d60* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142756d60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756d60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756d60(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756d60* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_14275d0e0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756d60* freeEntry = FUN_142767090(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_142756d60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142756d60(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756d60), entry, sizeof(ScatterEntry_142756d60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142756d60(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756d60

// @f4 0x142756f00
namespace f4m_142756f00 {
struct ValObj_142756f00 { uint64_t unk00; };
extern "C" void FUN_1426ed160(ValObj_142756f00* obj);

struct SmartPtr_142756f00 {
    ValObj_142756f00* ptr;
    __forceinline SmartPtr_142756f00(const SmartPtr_142756f00& other) : ptr(other.ptr) {
        if (other.ptr) {
            FUN_1426ed160(other.ptr);
        }
    }
};

extern "C" void FUN_1412d07d0(SmartPtr_142756f00* dst, const SmartPtr_142756f00* src);

struct ScatterEntry_142756f00;
extern "C" void FUN_142763900(ScatterEntry_142756f00* dst, ScatterEntry_142756f00* next, const uint64_t* key, const SmartPtr_142756f00* value);

struct ScatterEntry_142756f00 {
    uint64_t key;
    SmartPtr_142756f00 value;
    ScatterEntry_142756f00* next;

    __forceinline ScatterEntry_142756f00(ScatterEntry_142756f00* nextEntry, const uint64_t& newKey, const SmartPtr_142756f00& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142756f00;
extern ScatterEntry_142756f00* FUN_1427670f0(ScatterTable_142756f00* table, ScatterEntry_142756f00* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_142756f00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756f00* sentinel;
    bool SetAt(ScatterEntry_142756f00* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142756f00* value);
};

// src: PC_PDB_2019 0x142756f00
bool ScatterTable_142756f00::SetAt(ScatterEntry_142756f00* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142756f00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756f00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756f00(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756f00* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1412d07d0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756f00* freeEntry = FUN_1427670f0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_142756f00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_142763900(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756f00), entry, sizeof(ScatterEntry_142756f00));
                        home->next = freeEntry;
                        FUN_142763900(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756f00
