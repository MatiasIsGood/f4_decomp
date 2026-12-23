// src/f4staging/f4blk_141340000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x14134e030
namespace f4m_14134e030 {
extern "C" void FUN_141350360(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_14134e030(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        FUN_141350360(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_14134e030

// @f4 0x14134e0a0
namespace f4m_14134e0a0 {
extern "C" void FUN_14134f6d0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_14134e0a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_14134e0a0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref_14134e0a0 {
    volatile long refCount;
};

extern "C" uint32_t FUN_14134e0a0(Cls_14134e0a0* self, void (*fn)(void*, void**), uint8_t flag)
{
    void* rdi = self->unk20;
    uint32_t r14 = 0;
    uint8_t r12 = flag;
    if (rdi != nullptr) {
        uint32_t ebp = self->unk04;
        if (ebp != 0) {
            do {
                --ebp;
                Entry_14134e0a0* entry = reinterpret_cast<Entry_14134e0a0*>(rdi);
                if (entry->unk10 != nullptr) {
                    fn(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref_14134e0a0*>(rbx)->refCount) == 0) {
                            FUN_14134f6d0(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (DAT_1438cce00 != 2) {
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
                        }
                    }
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
            } while (ebp != 0);
        }
        if (r12 != 0) {
            void* rbx = self->unk20;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
            self->unk04 = r14;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace f4m_14134e0a0

// @f4 0x14134e2d0
namespace f4m_14134e2d0 {
extern char FUN_141352550;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_14134e1b0(void* object, void* table, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void FUN_14134e2d0(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            FUN_14134e1b0(&shared->payload, &FUN_141352550, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14134e2d0

// @f4 0x14134e3f0
namespace f4m_14134e3f0 {
extern "C" void FUN_14134f6d0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_14134e0a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_14134e0a0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref_14134e0a0 {
    volatile long refCount;
};

extern "C" uint32_t FUN_14134e3f0(Cls_14134e0a0* self, void (*fn)(void*, void**), uint8_t flag)
{
    void* rdi = self->unk20;
    uint32_t r14 = 0;
    uint8_t r12 = flag;
    if (rdi != nullptr) {
        uint32_t ebp = self->unk04;
        if (ebp != 0) {
            do {
                --ebp;
                Entry_14134e0a0* entry = reinterpret_cast<Entry_14134e0a0*>(rdi);
                if (entry->unk10 != nullptr) {
                    fn(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref_14134e0a0*>(rbx)->refCount) == 0) {
                            FUN_14134f6d0(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (DAT_1438cce00 != 2) {
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
                        }
                    }
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
            } while (ebp != 0);
        }
        if (r12 != 0) {
            void* rbx = self->unk20;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
            self->unk04 = r14;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace f4m_14134e3f0

// @f4 0x14134e500
namespace f4m_14134e500 {
struct RefObj_14134e500 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_14134f6d0(uint64_t* m);
}

struct SmartPtr_14134e500 {
    RefObj_14134e500* ptr;

    __forceinline SmartPtr_14134e500& operator=(const SmartPtr_14134e500& other) {
        RefObj_14134e500* old = ptr;
        RefObj_14134e500* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_14134f6d0(&old->member08);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_14134e500(const SmartPtr_14134e500& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_14134e500 {
    uint32_t key;
    SmartPtr_14134e500 value;
    ScatterEntry_14134e500* next;

    ScatterEntry_14134e500(const uint32_t& newKey, const SmartPtr_14134e500& newValue, ScatterEntry_14134e500* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14134e500;
extern ScatterEntry_14134e500* FUN_141352120(ScatterTable_14134e500* table, ScatterEntry_14134e500* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14134e500 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14134e500* sentinel;

    bool SetAt(ScatterEntry_14134e500* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e500* value);
};

// src: PC_PDB_2019 0x14134e500
bool ScatterTable_14134e500::SetAt(ScatterEntry_14134e500* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e500* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14134e500* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14134e500(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14134e500* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14134e500* freeEntry = FUN_141352120(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14134e500* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14134e500(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14134e500), entry, sizeof(ScatterEntry_14134e500));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14134e500(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134e500

// @f4 0x14134e6e0
namespace f4m_14134e6e0 {
struct RefCounted_14134e6e0 {
    volatile long refCount;
};

struct SmartPtr_14134e6e0 {
    RefCounted_14134e6e0* ptr;

    SmartPtr_14134e6e0(const SmartPtr_14134e6e0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_14134e6e0 value;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_14134e6e0& newValue, UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_141350120(SmartPtr_14134e6e0* dst, const SmartPtr_14134e6e0* src);

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e6e0* value);
};

bool UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e6e0* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141350120(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134e6e0

// @f4 0x14134e870
namespace f4m_14134e870 {
struct RefCounted_14134e870 {
    volatile long refCount;
};

struct SmartPtr_14134e870 {
    RefCounted_14134e870* ptr;

    SmartPtr_14134e870(const SmartPtr_14134e870& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_14134e870 value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_14134e870& newValue, UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_141350240(SmartPtr_14134e870* dst, const SmartPtr_14134e870* src);

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e870* value);
};

bool UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e870* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141350240(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134e870

// @f4 0x14134ea00
namespace f4m_14134ea00 {
struct RefObj_14134ea00 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_14134f6d0(uint64_t* m);
}

struct SmartPtr_14134ea00 {
    RefObj_14134ea00* ptr;

    __forceinline SmartPtr_14134ea00& operator=(const SmartPtr_14134ea00& other) {
        RefObj_14134ea00* old = ptr;
        RefObj_14134ea00* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_14134f6d0(&old->member08);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_14134ea00(const SmartPtr_14134ea00& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_14134ea00 {
    uint32_t key;
    SmartPtr_14134ea00 value;
    ScatterEntry_14134ea00* next;

    ScatterEntry_14134ea00(const uint32_t& newKey, const SmartPtr_14134ea00& newValue, ScatterEntry_14134ea00* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14134ea00;
extern ScatterEntry_14134ea00* FUN_141352240(ScatterTable_14134ea00* table, ScatterEntry_14134ea00* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14134ea00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14134ea00* sentinel;

    bool SetAt(ScatterEntry_14134ea00* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134ea00* value);
};

// src: PC_PDB_2019 0x14134ea00
bool ScatterTable_14134ea00::SetAt(ScatterEntry_14134ea00* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134ea00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14134ea00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14134ea00(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14134ea00* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14134ea00* freeEntry = FUN_141352240(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14134ea00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14134ea00(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14134ea00), entry, sizeof(ScatterEntry_14134ea00));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14134ea00(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134ea00

// @f4 0x14134ebe0
namespace f4m_14134ebe0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14134e500(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141352810(Object* object);

// Retries an operation until it succeeds.
void FUN_14134ebe0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14134e500(object, object->field_20, value, id, arg, extra))
        FUN_141352810(object);
}
}   // namespace f4m_14134ebe0

// @f4 0x14134ec70
namespace f4m_14134ec70 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed); // CRC-32 of a 4-byte key

struct Entry_14134ec70;

// A hash table keyed by 4-byte values.
struct Table_14134ec70
{
    bool FUN_14134e6e0(Entry_14134ec70* entries, uint32_t hash, const uint32_t* key, uint64_t value, uint64_t extra); // tries to insert
    void FUN_141352920();                                                                                          // grows the table
    void FUN_14134ec70(const uint32_t* key, uint64_t value, uint64_t extra);

    uint8_t          unk00[0x20];
    Entry_14134ec70* entries; // 0x20
};

// Inserts the key, growing the table until it fits.
void Table_14134ec70::FUN_14134ec70(const uint32_t* key, uint64_t value, uint64_t extra)
{
    uint32_t crc;
    FUN_141b107a0(&crc, *key, 0);
    uint32_t hash = crc;
    while (!FUN_14134e6e0(entries, hash, key, value, extra))
    {
        FUN_141352920();
    }
}
}   // namespace f4m_14134ec70

// @f4 0x14134ed00
namespace f4m_14134ed00 {
struct TableValue;
struct InsertPolicy;

struct ScatterEntry
{
    uint32_t key;
    TableValue* value;
    ScatterEntry* next;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ScatterEntry* end;
    void* allocator;
    ScatterEntry* buckets;

    bool FUN_14134e870(ScatterEntry* storage, uint32_t hash, const uint32_t& key,
                       const InsertPolicy& policy, TableValue* const& value);
    void FUN_141352a30();
    bool FUN_14134ed00(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value);
};

bool ScatterTable::FUN_14134ed00(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value)
{
    uint32_t hashResult;
    FUN_141b107a0(&hashResult, key, 0);
    const uint32_t hash = hashResult;

    bool inserted = FUN_14134e870(buckets, hash, key, policy, value);
    while (!inserted)
    {
        FUN_141352a30();
        inserted = FUN_14134e870(buckets, hash, key, policy, value);
    }
    return inserted;
}
}   // namespace f4m_14134ed00

// @f4 0x14134ed90
namespace f4m_14134ed90 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14134ea00(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141352b40(Object* object);

// Retries an operation until it succeeds.
void FUN_14134ed90(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14134ea00(object, object->field_20, value, id, arg, extra))
        FUN_141352b40(object);
}
}   // namespace f4m_14134ed90

// @f4 0x14134ee40
namespace f4m_14134ee40 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_14134ee40(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_14134ee40

// @f4 0x14134ee60
namespace f4m_14134ee60 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14134ee60: construct the array allocator and base, then return it.
void* FUN_14134ee60(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14134ee60
