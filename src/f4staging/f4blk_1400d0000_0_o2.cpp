// src/f4staging/f4blk_1400d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1400d0030
namespace f4m_1400d0030 {
struct WriteBuffer
{
	void* unk00;
	uint8_t* data;
	uint32_t capacity;
	uint32_t position;
};

void FUN_140d0a110(WriteBuffer* buffer, uint32_t requiredSize);

// Appends an 8-byte value, growing the buffer first when it would not fit.
void FUN_1400d0030(WriteBuffer* buffer, uint64_t value)
{
	uint32_t end = buffer->position + sizeof(uint64_t);
	if (end > buffer->capacity)
		FUN_140d0a110(buffer, end);
	*reinterpret_cast<uint64_t*>(buffer->data + buffer->position) = value;
	buffer->position = end;
}
}   // namespace f4m_1400d0030

// @f4 0x1400d0080
namespace f4m_1400d0080 {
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

extern "C" ScatterTableEntry* FUN_1400d9ff0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1400d0080(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1400d0080(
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
                ScatterTableEntry* freeEntry = FUN_1400d9ff0(this, entries);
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
}   // namespace f4m_1400d0080

// @f4 0x1400d01f0
namespace f4m_1400d01f0 {
struct FixedStr_1400d01f0;
extern "C" void FUN_141b41d70(FixedStr_1400d01f0* dst, const FixedStr_1400d01f0* src);

struct FixedStr_1400d01f0 {
    void* pData;
    __forceinline FixedStr_1400d01f0(const FixedStr_1400d01f0& o) { FUN_141b41d70(this, &o); }
};

struct RefObj_1400d01f0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_141b41e60(uint64_t* m);
}

struct SmartPtr_1400d01f0 {
    RefObj_1400d01f0* ptr;

    __forceinline SmartPtr_1400d01f0& operator=(const SmartPtr_1400d01f0& other) {
        RefObj_1400d01f0* old = ptr;
        RefObj_1400d01f0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_141b41e60(&old->member08);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_1400d01f0(const SmartPtr_1400d01f0& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_1400d01f0;
extern "C" void FUN_1400d9390(ScatterEntry_1400d01f0* dst, ScatterEntry_1400d01f0* next, const FixedStr_1400d01f0* key, const SmartPtr_1400d01f0* value);

struct ScatterEntry_1400d01f0 {
    FixedStr_1400d01f0 key;
    SmartPtr_1400d01f0 value;
    ScatterEntry_1400d01f0* next;

    __forceinline ScatterEntry_1400d01f0(ScatterEntry_1400d01f0* nextEntry, const FixedStr_1400d01f0& newKey, const SmartPtr_1400d01f0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1400d01f0;
extern ScatterEntry_1400d01f0* FUN_1400da050(ScatterTable_1400d01f0* table, ScatterEntry_1400d01f0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1400d01f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400d01f0* sentinel;
    bool SetAt(ScatterEntry_1400d01f0* entries, uint32_t hash, const FixedStr_1400d01f0* key, const SmartPtr_1400d01f0* value);
};

// src: PC_PDB_2019 0x1400d01f0
bool ScatterTable_1400d01f0::SetAt(ScatterEntry_1400d01f0* entries, uint32_t hash, const FixedStr_1400d01f0* key, const SmartPtr_1400d01f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1400d01f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1400d01f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1400d01f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1400d01f0* freeEntry = FUN_1400da050(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1400d01f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1400d9390(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1400d01f0), entry, sizeof(ScatterEntry_1400d01f0));
                        home->next = freeEntry;
                        FUN_1400d9390(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d01f0

// @f4 0x1400d03c0
namespace f4m_1400d03c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1400db360(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1400d0080(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1400d03c0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1400d0080(table, table->entries, keyHash, key, value, extra)) {
        FUN_1400db360(table);
    }
}
}   // namespace f4m_1400d03c0

// @f4 0x1400d0450
namespace f4m_1400d0450 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1400db470(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1400d01f0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1400d0450(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1400d01f0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1400db470(table);
    }
}
}   // namespace f4m_1400d0450

// @f4 0x1400d04e0
namespace f4m_1400d04e0 {
struct Element_1400d04e0
{
    char bytes[0x10];
};
typedef int (*Compare_1400d04e0)(void* key, Element_1400d04e0* element);
struct SortedArray_1400d04e0
{
    Element_1400d04e0* data;    // 0x00
    char pad08[0x8];
    uint32_t size;              // 0x10
    uint32_t FUN_1400d04e0(void** key, Compare_1400d04e0 compare);
};

uint32_t SortedArray_1400d04e0::FUN_1400d04e0(void** key, Compare_1400d04e0 compare)
{
    uint32_t index = 0xffffffff;
    bool found = false;
    int lo = 0;
    if (size == 0)
    {
        index = lo;
    }
    else
    {
        int hi = size - 1;
        if (hi >= 0)
        {
            do
            {
                if (index != 0xffffffff)
                    break;
                uint32_t mid = lo + ((hi - lo) >> 1);
                int c = compare(*key, &data[mid]);
                if (c > 0)
                    lo = mid + 1;
                else if (c < 0)
                    hi = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            } while (lo <= hi);
        }
        if (index == 0xffffffff)
            index = lo;
    }
    return found ? index : 0xffffffff;
}
}   // namespace f4m_1400d04e0

// @f4 0x1400d0590
namespace f4m_1400d0590 {
struct SortedArray16;
struct SortEntry16;
typedef int (*CompareEntry16)(const SortEntry16* value, const SortEntry16* existing);

int FUN_1400cddf0(const SortedArray16* array, const SortEntry16* value, CompareEntry16 compare);
bool FUN_1400da6f0(SortedArray16* array, unsigned int position, const SortEntry16* value);

int FUN_1400d0590(SortedArray16* array, const SortEntry16* value, CompareEntry16 compare)
{
    const int position = FUN_1400cddf0(array, value, compare);
    if (position != -1) {
        FUN_1400da6f0(array, position, value);
    }
    return position;
}
}   // namespace f4m_1400d0590

// @f4 0x1400d05d0
namespace f4m_1400d05d0 {
struct SortedArray24;
struct SortEntry24;
typedef int (*CompareEntry24)(const SortEntry24* value, const SortEntry24* existing);

int FUN_1400cdfd0(const SortedArray24* array, const SortEntry24* value, CompareEntry24 compare);
bool FUN_1400da770(SortedArray24* array, unsigned int position, const SortEntry24* value);

int FUN_1400d05d0(SortedArray24* array, const SortEntry24* value, CompareEntry24 compare)
{
    const int position = FUN_1400cdfd0(array, value, compare);
    if (position != -1) {
        FUN_1400da770(array, position, value);
    }
    return position;
}
}   // namespace f4m_1400d05d0

// @f4 0x1400d0610
namespace f4m_1400d0610 {
struct Node_1400d0610;

class Object_1400d0610 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1400d0610* unk20();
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
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0(int flag);
};

struct Node_1400d0610 {
    uint8_t field00[0x128];
    Object_1400d0610** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

int FUN_1400d0610(Object_1400d0610* object, void* visitor)
{
    int result = 0;
    if (object) {
        object->unk1a0(0);
        Node_1400d0610* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1400d0610* child = node->children[i];
                result = FUN_1400d0610(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0610

// @f4 0x1400d06c0
namespace f4m_1400d06c0 {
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

int FUN_1400c9e80(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1400d06c0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1400c9e80(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1400d06c0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d06c0

// @f4 0x1400d07a0
namespace f4m_1400d07a0 {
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

int FUN_1400c9f20(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1400d07a0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1400c9f20(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1400d07a0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d07a0

// @f4 0x1400d0880
namespace f4m_1400d0880 {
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

int FUN_1400c9c30(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1400d0880(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1400c9c30(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1400d0880(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0880

// @f4 0x1400d0960
namespace f4m_1400d0960 {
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

int FUN_1400c9d40(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1400d0960(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1400c9d40(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1400d0960(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0960

// @f4 0x1400d0a40
namespace f4m_1400d0a40 {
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

int FUN_1400c9df0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1400d0a40(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1400c9df0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1400d0a40(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0a40

// @f4 0x1400d0b20
namespace f4m_1400d0b20 {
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

int FUN_1400cabc0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1400d0b20(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1400cabc0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1400d0b20(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0b20

// @f4 0x1400d0c00
namespace f4m_1400d0c00 {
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

int FUN_1400caaf0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1400d0c00(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1400caaf0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1400d0c00(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0c00

// @f4 0x1400d0ce0
namespace f4m_1400d0ce0 {
struct CollisionObject;
struct CollisionVisitor;
struct SceneObject;
struct SceneNode;

struct CollisionVisitContext
{
    CollisionVisitor* visitor;

    void Visit(CollisionObject* collision) const;
};

struct SceneChild
{
    SceneObject* object;

    SceneObject* Get() const { return object; }
};

struct CollisionDispatch
{
    void (*objectCallbacks[25])();
    const void* (*PhysicsObject)(CollisionObject*);
};

struct CollisionObject
{
    const CollisionDispatch* dispatch;
};

struct SceneDispatch
{
    void (*objectCallbacks[4])();
    SceneNode* (*AsNode)(SceneObject*);
};

struct SceneObject
{
    const SceneDispatch* dispatch;

    CollisionObject* Collision()
    {
        return *reinterpret_cast<CollisionObject**>(reinterpret_cast<uint8_t*>(this) + 0x100);
    }
};

struct SceneNode
{
    SceneChild* Children()
    {
        return *reinterpret_cast<SceneChild**>(reinterpret_cast<uint8_t*>(this) + 0x128);
    }

    uint16_t ChildCount()
    {
        return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x132);
    }
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

void FUN_1400c7a00(CollisionVisitor* visitor, CollisionObject* collision);

inline void CollisionVisitContext::Visit(CollisionObject* collision) const
{
    FUN_1400c7a00(visitor, collision);
}

VisitResult FUN_1400d0ce0(SceneObject* object, const CollisionVisitContext& context)
{
    VisitResult result = ContinueVisit;
    if (object)
    {
        CollisionObject* collision = object->Collision();
        if (collision && collision->dispatch->PhysicsObject(collision))
        {
            context.Visit(collision);
            result = StopVisit;
        }

        SceneNode* node = object->dispatch->AsNode(object);
        if (node)
        {
            const uint32_t count = node->ChildCount();
            for (uint32_t index = 0; index < count && result != StopVisit; ++index)
                result = FUN_1400d0ce0(node->Children()[index].Get(), context);
        }
    }
    return result;
}
}   // namespace f4m_1400d0ce0

// @f4 0x1400d0df0
namespace f4m_1400d0df0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackAllocator
{
    void* allocatorVtable;
    void* slabState;
    int32_t slabSize;
    char* cursor;
    char* end;
};

extern unsigned long DAT_145b02960;
void* FUN_141506f20(StackAllocator* allocator, int32_t bytes);

void* FUN_1400d0df0(int32_t elementCount)
{
    StackAllocator* allocator = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    const int32_t bytes = (elementCount * 4 + 127) & ~127;
    char* start = allocator->cursor;
    char* next = start + bytes;
    if (bytes > allocator->slabSize || next > allocator->end)
        return FUN_141506f20(allocator, bytes);
    allocator->cursor = next;
    return start;
}
}   // namespace f4m_1400d0df0

// @f4 0x1400d0e40
namespace f4m_1400d0e40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// class key unknown (no RTTI)
class hknpBodyId {
    uint8_t data[4];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpBodyId>(hknpBodyId* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpBodyId)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_1400d0e40

// @f4 0x1400d0f00
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400d0f00 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400d0f00(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1400d0f00
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d0f70
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400d0f70 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400d0f70(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1400d0f70
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d0fe0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400d0fe0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400d0fe0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1400d0fe0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
