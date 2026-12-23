// src/f4staging/f4blk_140250000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <memory>
#include "MemoryManager.h"
#include <vector>
#include <new>

// @f4 0x140258150
namespace f4m_140258150 {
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

extern "C" ScatterTableEntry* FUN_14025ba00(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140258150(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140258150(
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
                ScatterTableEntry* freeEntry = FUN_14025ba00(this, entries);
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
}   // namespace f4m_140258150

// @f4 0x1402582c0
namespace f4m_1402582c0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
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

extern HashEntry* FUN_14025ba60(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1402582c0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14025ba60(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1402582c0

// @f4 0x140258430
namespace f4m_140258430 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14025bda0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140257fb0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140258430(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140257fb0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14025bda0(table);
    }
}
}   // namespace f4m_140258430

// @f4 0x1402584c0
namespace f4m_1402584c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14025beb0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140258150(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402584c0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140258150(table, table->entries, keyHash, key, value, extra)) {
        FUN_14025beb0(table);
    }
}
}   // namespace f4m_1402584c0

// @f4 0x140258550
namespace f4m_140258550 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1402582c0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14025bfc0(Object* object);

// Retries an operation until it succeeds.
void FUN_140258550(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1402582c0(object, object->field_20, value, id, arg, extra))
        FUN_14025bfc0(object);
}
}   // namespace f4m_140258550

// @f4 0x1402585e0
namespace f4m_1402585e0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// A 32-byte container element.
struct Element32
{
    uint64_t data[4];
};

// Allocator storage for count elements on the game heap (std::_Allocate shape); throws bad_alloc on overflow or failure.
Element32* FUN_1402585e0(size_t count)
{
    void* memory = 0;
    if (count == 0)
        ;
    else if (((size_t)-1 / sizeof(Element32) < count) || (memory = GameHeapAllocate(count * sizeof(Element32))) == 0)
        std::_Xbad_alloc();
    return static_cast<Element32*>(memory);
}
}   // namespace f4m_1402585e0

// @f4 0x140258650
namespace f4m_140258650 {
// FUN_140258650: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140258650 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140258650(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140258650* FUN_140258650(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140258650) < a_count ||
               (block = HeapAllocate_140258650(a_count * sizeof(Item_140258650))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140258650*>(block);
}
}   // namespace f4m_140258650

// @f4 0x1402586c0
namespace f4m_1402586c0 {
// FUN_1402586c0: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1402586c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1402586c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1402586c0* FUN_1402586c0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1402586c0) < a_count ||
               (block = HeapAllocate_1402586c0(a_count * sizeof(Item_1402586c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1402586c0*>(block);
}
}   // namespace f4m_1402586c0

// @f4 0x140258730
namespace f4m_140258730 {
struct PairedPointers {
  void *first;
  void *second;
};
extern uint8_t *FUN_14025cd00(void *owner, const void *key, uint64_t flags);

// src: reasoned append of a record containing a captured pointer pair.
void *AppendCapturedPointerPair(void *owner, const void *key, uint64_t flags,
                                const PairedPointers &value) {
  uint8_t *record = FUN_14025cd00(owner, key, flags);
  new (record + 0x10) PairedPointers(value);
  return record;
}
}   // namespace f4m_140258730

// @f4 0x140258760
namespace f4m_140258760 {
struct PairedPointers {
  void *first;
  void *second;
};
extern uint8_t *FUN_14025cd80(void *owner);

// src: reasoned append of a reset record containing a pointer pair.
void *AppendResetPointerPair(void *owner, const PairedPointers &value) {
  uint8_t *record = FUN_14025cd80(owner);
  PairedPointers *pair = reinterpret_cast<PairedPointers *>(record + 0x20);
  *reinterpret_cast<bool *>(record + 0x18) = false;
  *reinterpret_cast<bool *>(record + 0x19) = false;
  new (pair) PairedPointers(value);
  return record;
}
}   // namespace f4m_140258760

// @f4 0x1402587a0
namespace f4m_1402587a0 {
struct PointerIndexEntry {
  PointerIndexEntry(const PointerIndexEntry &source)
      : object(source.object), index(source.index), context(source.context) {}
  void *object;
  uint32_t index;
  void *context;
};
struct AllocatedPointerIndexEntry {
  uint8_t unknown00[0x18];
  bool firstFlag;
  bool secondFlag;
  uint8_t unknown1a[6];
  PointerIndexEntry value;
};
extern AllocatedPointerIndexEntry *FUN_14025ce00(void *owner);
// src: reasoned append of a copied pointer-index entry with reset flags.
AllocatedPointerIndexEntry *
AppendPointerIndexEntry(void *owner, const PointerIndexEntry &value) {
  AllocatedPointerIndexEntry *entry = FUN_14025ce00(owner);
  entry->firstFlag = false;
  entry->secondFlag = false;
  new (&entry->value) PointerIndexEntry(value);
  return entry;
}
}   // namespace f4m_1402587a0

// @f4 0x140258b50
namespace f4m_140258b50 {
// std::_Tree::_Insert_at (with custom MemoryManager allocator) // src: STRING "map/set<T> too long"
// Inserts a pre-allocated red-black tree node at the given position and rebalances the tree.

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" __declspec(dllimport) __declspec(noreturn) void DAT_142c17850(const char* message);

struct RBTreeNode {
    RBTreeNode* left;
    RBTreeNode* parent;
    RBTreeNode* right;
    char color;
    char isNil;
    uint64_t payload[3];
};

struct RBTreeIterator {
    RBTreeNode* node;

    RBTreeIterator(RBTreeNode* ptr) : node(ptr) {}
};

class RBTree {
public:
    enum {
        RED = 0,
        BLACK = 1
    };

    RBTreeNode* head;
    size_t count;

    static size_t MaxSize() {
        return static_cast<size_t>(-1) / sizeof(RBTreeNode);
    }

    void RotateLeft(RBTreeNode* whereNode) {
        RBTreeNode* promoted = whereNode->right;
        whereNode->right = promoted->left;
        if (!promoted->left->isNil) {
            promoted->left->parent = whereNode;
        }
        promoted->parent = whereNode->parent;
        if (whereNode == head->parent) {
            head->parent = promoted;
        } else if (whereNode == whereNode->parent->left) {
            whereNode->parent->left = promoted;
        } else {
            whereNode->parent->right = promoted;
        }
        promoted->left = whereNode;
        whereNode->parent = promoted;
    }

    void RotateRight(RBTreeNode* whereNode) {
        RBTreeNode* promoted = whereNode->left;
        whereNode->left = promoted->right;
        if (!promoted->right->isNil) {
            promoted->right->parent = whereNode;
        }
        promoted->parent = whereNode->parent;
        if (whereNode == head->parent) {
            head->parent = promoted;
        } else if (whereNode == whereNode->parent->right) {
            whereNode->parent->right = promoted;
        } else {
            whereNode->parent->left = promoted;
        }
        promoted->right = whereNode;
        whereNode->parent = promoted;
    }

    RBTreeIterator FUN_140258b50(bool addLeft, RBTreeNode* whereNode, const void* valueRef, RBTreeNode* newNode);
};

RBTreeIterator RBTree::FUN_140258b50(bool addLeft, RBTreeNode* whereNode, const void* valueRef, RBTreeNode* newNode) {
    if (MaxSize() - 1 <= count) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, newNode, false);
        DAT_142c17850("map/set<T> too long");
    }

    ++count;
    newNode->parent = whereNode;

    if (whereNode == head) {
        head->parent = newNode;
        head->left = newNode;
        head->right = newNode;
    } else if (addLeft) {
        whereNode->left = newNode;
        if (whereNode == head->left) {
            head->left = newNode;
        }
    } else {
        whereNode->right = newNode;
        if (whereNode == head->right) {
            head->right = newNode;
        }
    }

    for (RBTreeNode* cur = newNode; cur->parent->color == RED;) {
        if (cur->parent == cur->parent->parent->left) {
            whereNode = cur->parent->parent->right;
            if (whereNode->color == RED) {
                cur->parent->color = BLACK;
                whereNode->color = BLACK;
                cur->parent->parent->color = RED;
                cur = cur->parent->parent;
            } else {
                if (cur == cur->parent->right) {
                    cur = cur->parent;
                    RotateLeft(cur);
                }
                cur->parent->color = BLACK;
                cur->parent->parent->color = RED;
                RotateRight(cur->parent->parent);
            }
        } else {
            whereNode = cur->parent->parent->left;
            if (whereNode->color == RED) {
                cur->parent->color = BLACK;
                whereNode->color = BLACK;
                cur->parent->parent->color = RED;
                cur = cur->parent->parent;
            } else {
                if (cur == cur->parent->left) {
                    cur = cur->parent;
                    RotateRight(cur);
                }
                cur->parent->color = BLACK;
                cur->parent->parent->color = RED;
                RotateLeft(cur->parent->parent);
            }
        }
    }

    head->parent->color = BLACK;
    return RBTreeIterator(newNode);
}
}   // namespace f4m_140258b50
