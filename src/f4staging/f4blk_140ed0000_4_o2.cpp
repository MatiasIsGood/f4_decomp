// src/f4staging/f4blk_140ed0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x140ed4130
namespace f4m_140ed4130 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_140ee3370(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140ed4130(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140ed4130(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_140ee3370(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed4130

// @f4 0x140ed47c0
namespace f4m_140ed47c0 {
struct RefCounted_140ed47c0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_1401e7e60(RefCounted_140ed47c0* obj);
}

struct SmartPtr_140ed47c0 {
    RefCounted_140ed47c0* ptr;

    __forceinline SmartPtr_140ed47c0& operator=(const SmartPtr_140ed47c0& other) {
        RefCounted_140ed47c0* old = ptr;
        RefCounted_140ed47c0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_1401e7e60(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_140ed47c0(const SmartPtr_140ed47c0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_140ed47c0 value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_140ed47c0& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140ed47c0* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140ed47c0* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed47c0

// @f4 0x140ed49a0
namespace f4m_140ed49a0 {
struct RefCounted_140ed49a0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_1401e7e60(RefCounted_140ed49a0* obj);
}

struct SmartPtr_140ed49a0 {
    RefCounted_140ed49a0* ptr;

    __forceinline SmartPtr_140ed49a0& operator=(const SmartPtr_140ed49a0& other) {
        RefCounted_140ed49a0* old = ptr;
        RefCounted_140ed49a0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_1401e7e60(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_140ed49a0(const SmartPtr_140ed49a0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_140ed49a0 {
    uint32_t key;
    SmartPtr_140ed49a0 value;
    ScatterEntry_140ed49a0* next;

    ScatterEntry_140ed49a0(const uint32_t& newKey, const SmartPtr_140ed49a0& newValue, ScatterEntry_140ed49a0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140ed49a0;
extern ScatterEntry_140ed49a0* FUN_140ee3540(ScatterTable_140ed49a0* table, ScatterEntry_140ed49a0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140ed49a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ed49a0* sentinel;

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140ed49a0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140ed49a0* value);
};

bool ScatterTable_140ed49a0::InsertEntry(ScatterEntry_140ed49a0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140ed49a0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140ed49a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ed49a0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140ed49a0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140ed49a0* freeEntry = FUN_140ee3540(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140ed49a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140ed49a0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ed49a0), entry, sizeof(ScatterEntry_140ed49a0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140ed49a0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed49a0

// @f4 0x140ed4b80
namespace f4m_140ed4b80 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140ed3fc0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140ef2070(Object* object);

// Retries an operation until it succeeds.
void FUN_140ed4b80(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140ed3fc0(object, object->field_20, value, id, arg, extra))
        FUN_140ef2070(object);
}
}   // namespace f4m_140ed4b80

// @f4 0x140ed4c10
namespace f4m_140ed4c10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140ef2180(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140ed4130(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140ed4c10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ed4130(table, table->entries, keyHash, key, value, extra)) {
        FUN_140ef2180(table);
    }
}
}   // namespace f4m_140ed4c10

// @f4 0x140ed4ca0
namespace f4m_140ed4ca0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140ef2290(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140ed42a0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140ed4ca0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ed42a0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140ef2290(table);
    }
}
}   // namespace f4m_140ed4ca0

// @f4 0x140ed4d30
namespace f4m_140ed4d30 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140ef23a0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140ed4470(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140ed4d30(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ed4470(table, table->entries, keyHash, key, value, extra)) {
        FUN_140ef23a0(table);
    }
}
}   // namespace f4m_140ed4d30

// @f4 0x140ed4dc0
namespace f4m_140ed4dc0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140ef24b0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140ed4630(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140ed4dc0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ed4630(table, table->entries, keyHash, key, value, extra)) {
        FUN_140ef24b0(table);
    }
}
}   // namespace f4m_140ed4dc0

// @f4 0x140ed4e50
namespace f4m_140ed4e50 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140ed47c0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140ef25c0(Object* object);

// Retries an operation until it succeeds.
void FUN_140ed4e50(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140ed47c0(object, object->field_20, value, id, arg, extra))
        FUN_140ef25c0(object);
}
}   // namespace f4m_140ed4e50

// @f4 0x140ed4ee0
namespace f4m_140ed4ee0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140ed49a0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140ef26d0(Object* object);

// Retries an operation until it succeeds.
void FUN_140ed4ee0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140ed49a0(object, object->field_20, value, id, arg, extra))
        FUN_140ef26d0(object);
}
}   // namespace f4m_140ed4ee0

// @f4 0x140ed4f70
namespace f4m_140ed4f70 {
extern "C" int32_t FUN_140ecd990(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void FUN_140ee3bf0(void* self, uint32_t index, void* value);

extern "C" int32_t FUN_140ed4f70(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FUN_140ecd990(self, param_rdx, param_r8, &local);
    if (index != -1) {
        FUN_140ee3bf0(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace f4m_140ed4f70

// @f4 0x140ed4fc0
namespace f4m_140ed4fc0 {
struct Node_140ed4fc0;

class Object_140ed4fc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140ed4fc0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(bool flag);
};

struct Node_140ed4fc0 {
    uint8_t unk00[0x128];
    Object_140ed4fc0** children;
    uint16_t capacity;
    uint16_t count;
};

struct Visitor_140ed4fc0 {
    uint8_t* bytePtr;
};

int FUN_140ed4fc0(Object_140ed4fc0* object, Visitor_140ed4fc0* visitor)
{
    int result = 0;
    if (object) {
        bool flag = (visitor->bytePtr[0] == 0);
        object->unk168(flag);
        Node_140ed4fc0* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140ed4fc0* child = node->children[i];
                result = FUN_140ed4fc0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed4fc0
