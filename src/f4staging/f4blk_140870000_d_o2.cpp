// src/f4staging/f4blk_140870000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14087d190
namespace f4m_14087d190 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x28-byte items to 0x141b10f40 with a heap-allocator functor.
void FUN_14087d190(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10f40(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x28);
}
}   // namespace f4m_14087d190

// @f4 0x14087d210
namespace f4m_14087d210 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140872970(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

bool FUN_14087d210(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140872970(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14087d210

// @f4 0x14087d360
namespace f4m_14087d360 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1408729d0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

bool FUN_14087d360(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1408729d0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14087d360

// @f4 0x14087d4b0
namespace f4m_14087d4b0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_14087d4b0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14087d4b0

// @f4 0x14087d640
namespace f4m_14087d640 {
struct TreeKey_14087d640 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_14087d640 {
    TreeKey_14087d640 keys[84];
    TreeNode_14087d640* children[85];
    uint32_t keyCount;
};

struct TreeSplit_14087d640 {
    TreeKey_14087d640 key;
    TreeNode_14087d640* right;
    TreeSplit_14087d640() : right(0) {}
};

struct TreePosition_14087d640 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_14087d640(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_14087d640;
void* FUN_141b13790(Tree_14087d640* tree, uint32_t blockSize);
bool FUN_14085a260(Tree_14087d640* tree, TreeNode_14087d640* node, uint32_t& splitNeeded,
                   TreeSplit_14087d640& split, const TreeKey_14087d640& key, const uint64_t& value,
                   TreePosition_14087d640& position, bool replace);

struct Tree_14087d640 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_14087d640* root;
    TreeNode_14087d640* freeList;

    TreeNode_14087d640* AllocNode() {
        TreeNode_14087d640* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_14087d640*)FUN_141b13790(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool FUN_14087d640(Tree_14087d640* tree, const TreeKey_14087d640& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_14087d640* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_14087d640* oldRoot = tree->root;
    TreeSplit_14087d640 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_14087d640 position(&found);
    bool inserted = FUN_14085a260(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_14087d640* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_14087d640

// @f4 0x14087d780
namespace f4m_14087d780 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14087d780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14085af90(HashMap_14087d780* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14087a570(HashMap_14087d780* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14087d780(HashMap_14087d780* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14085af90(map, map->entries, hash, key, value, &existed))
    {
        FUN_14087a570(map);
    }
}
}   // namespace f4m_14087d780

// @f4 0x14087d810
namespace f4m_14087d810 {
struct Cache;
struct Engine;

void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t flags);
bool FUN_14085b100(Engine* self, Cache* cache, uint32_t key, const uint32_t* id, void* extra, void* result);
void FUN_14087a680(Engine* self);

static inline Cache* CacheOf(Engine* self)
{
    return *(Cache**)((uint8_t*)self + 0x3018);
}

void FUN_14087d810(Engine* self, const uint32_t* id, void* extra)
{
    uint8_t result;
    uint32_t scratch;
    FUN_141b107a0(&scratch, *id, 0);
    uint32_t key = scratch;
    if (!FUN_14085b100(self, CacheOf(self), key, id, extra, &result)) {
        do {
            FUN_14087a680(self);
        } while (!FUN_14085b100(self, CacheOf(self), key, id, extra, &result));
    }
}
}   // namespace f4m_14087d810

// @f4 0x14087d8a0
namespace f4m_14087d8a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14087d8a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14085b270(HashMap_14087d8a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14087a730(HashMap_14087d8a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14087d8a0(HashMap_14087d8a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14085b270(map, map->entries, hash, key, value, &existed))
    {
        FUN_14087a730(map);
    }
}
}   // namespace f4m_14087d8a0

// @f4 0x14087dac0
namespace f4m_14087dac0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

PooledStringHandle* FUN_141b41d40(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
void FUN_141b41fc0(PooledStringHandle* string, const PooledStringHandle* other);  // sets the string from another
void FUN_141b41e60(PooledStringHandle* string);                                  // BSFixedString's destructor

// src: reasoned name. An object with a name at +8.
struct NamedAt8 {
    void* unk00;               // 00
    PooledStringHandle name;   // 08
};

// src: reasoned name. Sets the name from text, through a temporary BSFixedString.
void FUN_14087dac0(NamedAt8* object, const char* text)
{
    PooledStringHandle temporary;
    FUN_141b41fc0(&object->name, FUN_141b41d40(&temporary, text));
    FUN_141b41e60(&temporary);
}
}   // namespace f4m_14087dac0

// @f4 0x14087dc00
namespace f4m_14087dc00 {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_14086ce20(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatProblematicTargets_TargetArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 8  /* sizeof(CombatProblematicTargets::Target) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 8  /* sizeof(CombatProblematicTargets::Target) */);
        }
        if (result) {
            FUN_14086ce20(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_14086ce20(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14087dc00

// @f4 0x14087dcb0
namespace f4m_14087dcb0 {
// src: reasoned name. An object set up by 0x1411dc520 that keeps a 32-bit value at +0xb8.
struct InitWithValueb8 {
    char unk00[0xb8];
    uint32_t value;  // b8
};

void FUN_1411dc520(InitWithValueb8* object, void* argument);  // sets up the object

// src: reasoned name (one instance of an initializer template). Sets the object up with the argument, then stores
// the value at +0xb8.
void FUN_14087dcb0(InitWithValueb8* object, void* argument, uint32_t value)
{
    FUN_1411dc520(object, argument);
    object->value = value;
}
}   // namespace f4m_14087dcb0

// @f4 0x14087dce0
namespace f4m_14087dce0 {
// src: reasoned name. An object set up by 0x1411dc520 that keeps a 32-bit value at +0x80.
struct InitWithValue80 {
    char unk00[0x80];
    uint32_t value;  // 80
};

void FUN_1411dc520(InitWithValue80* object, void* argument);  // sets up the object

// src: reasoned name (one instance of an initializer template). Sets the object up with the argument, then stores
// the value at +0x80.
void FUN_14087dce0(InitWithValue80* object, void* argument, uint32_t value)
{
    FUN_1411dc520(object, argument);
    object->value = value;
}
}   // namespace f4m_14087dce0

// @f4 0x14087ddb0
namespace f4m_14087ddb0 {
struct Record_14087ddb0 { unsigned char unknown[0x40]; float value; };
extern const float DAT_145ac7a08;

void FUN_14087ddb0(Record_14087ddb0* self, float value)
{
    self->value = DAT_145ac7a08 + value;
}
}   // namespace f4m_14087ddb0

// @f4 0x14087dec0
namespace f4m_14087dec0 {
void FUN_1408530f0();
float FUN_1409b9eb0(void* object);

struct Nested
{
    uint8_t unknown000[0x170];
    void* unknown170;
};

struct Object
{
    Nested* nested;
    uint8_t unknown008[0x50];
    float value058;
    uint8_t flag05c;
};

void FUN_14087dec0(Object* object)
{
    FUN_1408530f0();
    void* target = object->nested->unknown170;
    float result = FUN_1409b9eb0(target);
    object->flag05c = 0;
    object->value058 = result;
}
}   // namespace f4m_14087dec0

// @f4 0x14087def0
namespace f4m_14087def0 {
uint64_t FUN_1411ecd60();
float FUN_1409b9eb0(uint64_t);

float FUN_14087def0(uint64_t arg1)
{
    FUN_1411ecd60();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x170);
    const float callResult2 = FUN_1409b9eb0(value3);
    *reinterpret_cast<uint8_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<float*>(arg1 + 0x20) = callResult2;
    return callResult2;
}
}   // namespace f4m_14087def0

// @f4 0x14087df30
namespace f4m_14087df30 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_14087df30(char* rcx)
{
    return FUN_1411de2f0(rcx + 208, rcx);
}
}   // namespace f4m_14087df30

// @f4 0x14087df40
namespace f4m_14087df40 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_14087df40(char* rcx)
{
    return FUN_1411dd4b0(rcx + 288, rcx);
}
}   // namespace f4m_14087df40

// @f4 0x14087df50
namespace f4m_14087df50 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_14087df50(char* rcx)
{
    return FUN_1411de2f0(rcx + 152, rcx);
}
}   // namespace f4m_14087df50

// @f4 0x14087df60
namespace f4m_14087df60 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_14087df60(char* rcx)
{
    return FUN_1411dd4b0(rcx + 232, rcx);
}
}   // namespace f4m_14087df60

// @f4 0x14087df70
namespace f4m_14087df70 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_14087df70(char* rcx)
{
    return FUN_1411de2f0(rcx + 120, rcx);
}
}   // namespace f4m_14087df70

// @f4 0x14087df80
namespace f4m_14087df80 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_14087df80(char* rcx)
{
    return FUN_1411dd4b0(rcx + 200, rcx);
}
}   // namespace f4m_14087df80

// @f4 0x14087df90
namespace f4m_14087df90 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_14087df90(char* rcx)
{
    return FUN_1411de2f0(rcx + 64, rcx);
}
}   // namespace f4m_14087df90

// @f4 0x14087dfa0
namespace f4m_14087dfa0 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_14087dfa0(char* rcx)
{
    return FUN_1411dd4b0(rcx + 144, rcx);
}
}   // namespace f4m_14087dfa0

// @f4 0x14087dfb0
namespace f4m_14087dfb0 {
// Does nothing (an empty override or callback).
void FUN_14087dfb0()
{
}
}   // namespace f4m_14087dfb0

// @f4 0x14087dfc0
namespace f4m_14087dfc0 {
// Does nothing (an empty override or callback).
void FUN_14087dfc0()
{
}
}   // namespace f4m_14087dfc0

// @f4 0x14087dfd0
namespace f4m_14087dfd0 {
// Does nothing (an empty override or callback).
void FUN_14087dfd0()
{
}
}   // namespace f4m_14087dfd0

// @f4 0x14087dfe0
namespace f4m_14087dfe0 {
// Does nothing (an empty override or callback).
void FUN_14087dfe0()
{
}
}   // namespace f4m_14087dfe0

// @f4 0x14087dff0
namespace f4m_14087dff0 {
// Does nothing (an empty override or callback).
void FUN_14087dff0()
{
}
}   // namespace f4m_14087dff0
