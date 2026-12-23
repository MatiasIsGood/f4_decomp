// src/f4staging/f4blk_1404a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <type_traits>
#include <atomic>
#include <stddef.h>

// @f4 0x1404ae010
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404ae010 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1404ae010(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1404ae010
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404ae0d0
namespace f4m_1404ae0d0 {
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

extern "C" ScatterTableEntry* FUN_1404af700(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1404ae0d0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1404ae0d0(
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
                ScatterTableEntry* freeEntry = FUN_1404af700(this, entries);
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
}   // namespace f4m_1404ae0d0

// @f4 0x1404ae240
namespace f4m_1404ae240 {
void FUN_1404aded0(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1404ae240(void* first, void* second, void* third, void* fourth)
{
    FUN_1404aded0(first, second, third, fourth, 1);
}
}   // namespace f4m_1404ae240

// @f4 0x1404ae260
namespace f4m_1404ae260 {
void FUN_1404adf70(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1404ae260(void* first, void* second, void* third, void* fourth)
{
    FUN_1404adf70(first, second, third, fourth, 1);
}
}   // namespace f4m_1404ae260

// @f4 0x1404ae280
namespace f4m_1404ae280 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1404afae0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1404ae0d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1404ae280(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1404ae0d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1404afae0(table);
    }
}
}   // namespace f4m_1404ae280

// @f4 0x1404ae310
namespace f4m_1404ae310 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1404ae310(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae310

// @f4 0x1404ae360
namespace f4m_1404ae360 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1404ae360(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae360

// @f4 0x1404ae3b0
namespace f4m_1404ae3b0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1404ae3b0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae3b0

// @f4 0x1404ae400
namespace f4m_1404ae400 {
struct ScratchHeap;

struct PoolBlock
{
    typedef std::aligned_storage<48, 8>::type LeadingSlots;
    typedef std::aligned_storage<48, 8>::type TrailingSlots;

    LeadingSlots leadingSlots;
    PoolBlock* next;
    TrailingSlots trailingSlots;
    uint32_t used;
};

struct ScratchPool
{
    ScratchHeap* heap;
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* firstBlock;
    PoolBlock* spareBlock;
};

void FUN_141b13830(ScratchPool* pool);
PoolBlock* FUN_141b138a0(ScratchPool* pool, uint32_t bytes);

ScratchPool* FUN_1404ae400(ScratchPool* pool)
{
    FUN_141b13830(pool);
    pool->blockCapacity = 6;
    pool->count = 0;
    pool->firstBlock = 0;
    pool->spareBlock = 0;

    PoolBlock* block = FUN_141b138a0(pool, 128);
    block->used = 0;
    block->next = 0;
    pool->firstBlock = block;
    return pool;
}
}   // namespace f4m_1404ae400

// @f4 0x1404ae490
namespace f4m_1404ae490 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1404ae490(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae490

// @f4 0x1404ae4e0
namespace f4m_1404ae4e0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1404ae4e0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae4e0

// @f4 0x1404ae600
namespace f4m_1404ae600 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1404ae600(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae600

// @f4 0x1404ae650
namespace f4m_1404ae650 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1404ae650(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae650

// @f4 0x1404ae6a0
namespace f4m_1404ae6a0 {
class TESForm;
class BGSImpactDataSet;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSImpactDataSet, 104>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(104, this);
}
}   // namespace f4m_1404ae6a0

// @f4 0x1404ae7e0
namespace f4m_1404ae7e0 {
struct Node_1404ae7e0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1404ae7e0* next;
    };
    uint32_t count;
};

struct Tree_1404ae7e0;
extern "C" void FUN_1404ad4b0(Tree_1404ae7e0* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_1404ae7e0* self, void* node);
extern "C" void FUN_141b13890(Tree_1404ae7e0* self);

struct Tree_1404ae7e0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1404ae7e0* root;
    Node_1404ae7e0* freeList;

    void FUN_1404ae7e0();
};

void Tree_1404ae7e0::FUN_1404ae7e0() {
    Node_1404ae7e0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_1404ad4b0(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_1404ad4b0(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1404ae7e0* cur = freeList; cur != nullptr; ) {
        Node_1404ae7e0* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_1404ae7e0

// @f4 0x1404ae8a0
namespace f4m_1404ae8a0 {
struct Node_1404ae8a0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1404ae8a0* next;
    };
    uint32_t count;
};

struct Tree_1404ae8a0;
extern "C" void FUN_1404ad590(Tree_1404ae8a0* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_1404ae8a0* self, void* node);
extern "C" void FUN_141b13890(Tree_1404ae8a0* self);

struct Tree_1404ae8a0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1404ae8a0* root;
    Node_1404ae8a0* freeList;

    void FUN_1404ae8a0();
};

void Tree_1404ae8a0::FUN_1404ae8a0() {
    Node_1404ae8a0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_1404ad590(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_1404ad590(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1404ae8a0* cur = freeList; cur != nullptr; ) {
        Node_1404ae8a0* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_1404ae8a0

// @f4 0x1404ae9c0
namespace f4m_1404ae9c0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1404afa00(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1404ae9c0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1404afa00(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1404ae9c0

// @f4 0x1404aead0
namespace f4m_1404aead0 {
class TESForm;
class BGSImpactDataSet;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSImpactDataSet, 104>::~ConcreteFormFactory()
{
    FUN_140151c30(104);
    FUN_140151af0(this);
}
}   // namespace f4m_1404aead0

// @f4 0x1404aec70
namespace f4m_1404aec70 {
struct BGSImpactData;

struct BGSMaterialType {
  char formAndModel[0x50];
  BGSMaterialType *parent;
};
struct ImpactEntry {
  const BGSMaterialType *key;
  BGSImpactData *value;
  ImpactEntry *next;
};
struct ImpactMap;
struct OverwriteExisting {};
extern void FUN_141b10830(unsigned *, const BGSMaterialType *, unsigned);
extern bool FUN_1404ae0d0(ImpactMap *, ImpactEntry *, unsigned,
                          const BGSMaterialType *const *,
                          BGSImpactData *const *, const OverwriteExisting &);
extern void FUN_1404afae0(ImpactMap *);

struct ImpactMap {
  unsigned flags, capacity, freeCount, nextFree;
  ImpactEntry *sentinel;
  void *allocator;
  ImpactEntry *entries;
  bool lookup(BGSMaterialType *key, BGSImpactData *&value) const {
    unsigned hash;
    FUN_141b10830(&hash, key, 0);
    ImpactEntry *found = 0;
    if (entries) {
      ImpactEntry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool present = found != 0;
    if (present)
      value = found->value;
    return present;
  }
  unsigned hashMaterial(const BGSMaterialType *material) const {
    unsigned hash;
    FUN_141b10830(&hash, material, 0);
    return hash;
  }
  void insert(unsigned hash, const BGSMaterialType *const &key,
              BGSImpactData *const &value) {
    OverwriteExisting policy;
    while (!FUN_1404ae0d0(this, entries, hash, &key, &value, policy))
      FUN_1404afae0(this);
  }
};
struct ImpactVisitor {
  void *methods;
  ImpactMap map;
};
static inline BGSMaterialType *findAndCache(ImpactVisitor **cache, BGSMaterialType *input, BGSImpactData *&value) {
  const BGSMaterialType *key = input;
  BGSMaterialType *ancestor = input->parent;
  if (ancestor && !(*cache)->map.lookup(input, value)) {
    while (ancestor && !(*cache)->map.lookup(ancestor, value))
      ancestor = ancestor->parent;
    if (ancestor && value) {
      {
        ImpactMap &map = (*cache)->map;
        unsigned hash = map.hashMaterial(input);
        map.insert(hash, key, value);
      }
      return ancestor;
    }
  }
  return 0;
}
int FUN_1404aec70(ImpactVisitor **cache, BGSMaterialType *input) {
  BGSImpactData *value;
  BGSMaterialType *ancestor = findAndCache(cache, input, value);
  if (ancestor) {
      BGSMaterialType *current = input->parent;
      const BGSMaterialType *nextKey = current;
      while (current && current != ancestor) {
        {
          ImpactMap &map = (*cache)->map;
          unsigned hash = map.hashMaterial(current);
          map.insert(hash, nextKey, value);
        }
        current = current->parent;
        nextKey = current;
      }
  }
  return 1;
}
}   // namespace f4m_1404aec70

// @f4 0x1404aef10
namespace f4m_1404aef10 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>: one slot of the hash table.
struct BGSMaterialTypeBGSImpactDataEntry {
    void* key;
    void* value;
    BGSMaterialTypeBGSImpactDataEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBGSImpactDataEntry* FUN_1404aef10(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSMaterialTypeBGSImpactDataEntry* BGSMaterialTypeBGSImpactDataEntry::FUN_1404aef10(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1404aef10

// @f4 0x1404aef60
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404aef60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSImpactDataSet;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSImpactDataSet, 104>* FUN_1404aef60(ConcreteFormFactory<BGSImpactDataSet, 104>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSImpactDataSet, 104>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404aef60
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404aefd0
namespace f4m_1404aefd0 {
struct MemoryManager;
struct ImpactDataSetFactory
{
    const void** vtable;
};

extern const void* DAT_142c8fab8[]; // impact data set factory vtable
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(ImpactDataSetFactory* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ImpactDataSetFactory* FUN_1404aefd0(ImpactDataSetFactory* factory, uint32_t deleteFlags)
{
    factory->vtable = DAT_142c8fab8;
    FUN_140151c30(0x68);
    FUN_140151af0(factory);

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1404aefd0
