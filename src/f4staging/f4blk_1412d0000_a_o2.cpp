// src/f4staging/f4blk_1412d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1412da000
namespace f4m_1412da000 {
struct RefCounted_1412da000 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_1412dc7f0(RefCounted_1412da000* obj);
}

struct SmartPtr_1412da000 {
    RefCounted_1412da000* ptr;

    __forceinline SmartPtr_1412da000& operator=(const SmartPtr_1412da000& other) {
        RefCounted_1412da000* old = ptr;
        RefCounted_1412da000* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_1412dc7f0(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1412da000(const SmartPtr_1412da000& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da000 value;
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da000& newValue, UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da000* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da000* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da000

// @f4 0x1412da1e0
namespace f4m_1412da1e0 {
struct RefCounted_1412da1e0 {
    volatile long refCount;
};

struct SmartPtr_1412da1e0 {
    RefCounted_1412da1e0* ptr;

    SmartPtr_1412da1e0(const SmartPtr_1412da1e0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da1e0 value;
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da1e0& newValue, UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1412dcc10(SmartPtr_1412da1e0* dst, const SmartPtr_1412da1e0* src);

struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da1e0* value);
};

bool UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da1e0* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1412dcc10(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da1e0

// @f4 0x1412da370
namespace f4m_1412da370 {
struct RefCounted_1412da370 {
    volatile long refCount;
};

struct SmartPtr_1412da370 {
    RefCounted_1412da370* ptr;

    SmartPtr_1412da370(const SmartPtr_1412da370& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da370 value;
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da370& newValue, UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1412dcc90(SmartPtr_1412da370* dst, const SmartPtr_1412da370* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da370* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da370* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1412dcc90(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da370

// @f4 0x1412da500
namespace f4m_1412da500 {
struct RefCounted_1412da500 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_1412dc8d0(RefCounted_1412da500* obj);
}

struct SmartPtr_1412da500 {
    RefCounted_1412da500* ptr;

    __forceinline SmartPtr_1412da500& operator=(const SmartPtr_1412da500& other) {
        RefCounted_1412da500* old = ptr;
        RefCounted_1412da500* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_1412dc8d0(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1412da500(const SmartPtr_1412da500& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da500 value;
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da500& newValue, UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da500* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da500* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da500

// @f4 0x1412da6e0
namespace f4m_1412da6e0 {
struct RefCounted_1412da6e0 {
    volatile long refCount;
};

struct SmartPtr_1412da6e0 {
    RefCounted_1412da6e0* ptr;

    SmartPtr_1412da6e0(const SmartPtr_1412da6e0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da6e0 value;
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da6e0& newValue, UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1412dce50(SmartPtr_1412da6e0* dst, const SmartPtr_1412da6e0* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da6e0* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da6e0* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1412dce50(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da6e0

// @f4 0x1412da870
namespace f4m_1412da870 {
struct RefCounted_1412da870 {
    volatile long refCount;
};

struct SmartPtr_1412da870 {
    RefCounted_1412da870* ptr;

    SmartPtr_1412da870(const SmartPtr_1412da870& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da870 value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da870& newValue, UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1412dcef0(SmartPtr_1412da870* dst, const SmartPtr_1412da870* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da870* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da870* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1412dcef0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da870

// @f4 0x1412daa00
namespace f4m_1412daa00 {
struct RefCounted_1412daa00 {
    volatile long refCount;
};

struct SmartPtr_1412daa00 {
    RefCounted_1412daa00* ptr;

    SmartPtr_1412daa00(const SmartPtr_1412daa00& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412daa00 value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412daa00& newValue, UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1412dcf90(SmartPtr_1412daa00* dst, const SmartPtr_1412daa00* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412daa00* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412daa00* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1412dcf90(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412daa00

// @f4 0x1412dab90
namespace f4m_1412dab90 {
struct RefCounted_1412dab90 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_1412dca40(RefCounted_1412dab90* obj);
}

struct SmartPtr_1412dab90 {
    RefCounted_1412dab90* ptr;

    __forceinline SmartPtr_1412dab90& operator=(const SmartPtr_1412dab90& other) {
        RefCounted_1412dab90* old = ptr;
        RefCounted_1412dab90* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_1412dca40(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1412dab90(const SmartPtr_1412dab90& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412dab90 value;
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412dab90& newValue, UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412dab90* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412dab90* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412dab90

// @f4 0x1412dad70
namespace f4m_1412dad70 {
struct RefCounted_1412dad70 {
    volatile long refCount;
};

struct SmartPtr_1412dad70 {
    RefCounted_1412dad70* ptr;

    SmartPtr_1412dad70(const SmartPtr_1412dad70& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412dad70 value;
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412dad70& newValue, UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1412dd0d0(SmartPtr_1412dad70* dst, const SmartPtr_1412dad70* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412dad70* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412dad70* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1412dd0d0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412dad70

// @f4 0x1412daf00
namespace f4m_1412daf00 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1412da000(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1412df790(Object* object);

// Retries an operation until it succeeds.
void FUN_1412daf00(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1412da000(object, object->field_20, value, id, arg, extra))
        FUN_1412df790(object);
}
}   // namespace f4m_1412daf00

// @f4 0x1412daf90
namespace f4m_1412daf90 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1412da1e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1412df8a0(Object* object);

// Retries an operation until it succeeds.
void FUN_1412daf90(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1412da1e0(object, object->field_20, value, id, arg, extra))
        FUN_1412df8a0(object);
}
}   // namespace f4m_1412daf90
