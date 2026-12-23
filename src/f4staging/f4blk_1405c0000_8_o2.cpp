// src/f4staging/f4blk_1405c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1405c80c0
namespace f4m_1405c80c0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1405c80c0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1405c80c0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1405c80c0

// @f4 0x1405c8130
namespace f4m_1405c8130 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1405c8130(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1405c8130(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1405c8130

// @f4 0x1405c81a0
namespace f4m_1405c81a0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1405c81a0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1405c81a0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1405c81a0

// @f4 0x1405c8210
namespace f4m_1405c8210 {
struct HashBucket_1405c8210
{
    uint32_t key;        
    uint32_t unk04;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    HashBucket_1405c8210* next;  
};

struct HashTable_1405c8210
{
    uint32_t unk00;      
    uint32_t mask;       
    uint64_t unk08;      
    HashBucket_1405c8210* end;   
    uint64_t unk18;      
    HashBucket_1405c8210* buckets;  
};

void FUN_1402a2c30(void* destination, void* source);

bool FUN_1405c8210(HashTable_1405c8210* table, HashBucket_1405c8210* buckets, uint32_t hash, const uint32_t* key, void* output)
{
    HashBucket_1405c8210* found = nullptr;
    if (buckets != nullptr)
    {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashBucket_1405c8210* bucket = &buckets[index];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        FUN_1402a2c30(output, &found->unk04);
    return any;
}
}   // namespace f4m_1405c8210

// @f4 0x1405c82f0
namespace f4m_1405c82f0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_1405c82f0(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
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
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_1405c82f0

// @f4 0x1405c8360
namespace f4m_1405c8360 {
class S8360Loader;

void FUN_141b0ecc0(void* buffer, size_t size, uint32_t alignment) throw();   // allocates a scrap buffer
void FUN_141b0ed40(void* buffer) throw();                                    // frees a scrap buffer

// A scrap buffer that lives for a scope.
struct S8360Scrap {
    uint32_t* data;

    S8360Scrap(size_t size)
    {
        FUN_141b0ecc0(this, size, 8);
    }

    ~S8360Scrap()
    {
        FUN_141b0ed40(this);
    }
};

// One entry of the id map (16 bytes): its key, value and chain link.
struct S8360Entry {
    uint32_t key;            // 00
    uint32_t value;          // 04
    S8360Entry* next;        // 08
};

// A map of ids to ids.
struct S8360Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t goodCount;      // 0C
    char unk10[0x10];        // 10
    S8360Entry* entries;     // 20
};

// The owner of the map (at +0x08).
struct S8360Owner {
    void* unk00;             // 00
    S8360Map map;            // 08
};

// The loader as this code reads it: the chunk size at +0x2B8.
struct S8360LoaderData {
    char unk000[0x2B8];      // 000
    uint32_t chunkSize;      // 2B8
};

void FUN_1405d0a20(S8360Entry* entry, uint32_t* value) throw();                     // destroys an entry
bool FUN_1401317f0(S8360Loader* loader, void* buffer, uint32_t size) throw();      // reads chunk data
void FUN_140131730(S8360Loader* loader) throw();                                   // moves to the next chunk
uint32_t FUN_1401316e0(S8360Loader* loader) throw();                               // the current chunk's type
void FUN_1405d3150(S8360Map* map, const uint32_t* key, const uint32_t* value) throw();  // files a pair

// Empties the map.
__forceinline void S8360Clear(S8360Map* map)
{
    S8360Entry* entry = map->entries;
    if (entry) {
        uint32_t remaining = map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                FUN_1405d0a20(entry, &entry->value);
                entry->next = NULL;
            }
            ++entry;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->goodCount = map->capacity;
}

// src: reasoned name (loads an id map; the real name is not known yet).
// Reads the chunk's keys, then (when the next chunk has the given type) its values, and rebuilds the map from the
// pairs. Returns whether both were read.
bool FUN_1405c8360(S8360Loader* loader, uint32_t valueChunk, S8360Owner* owner)
{
    const uint32_t count = reinterpret_cast<S8360LoaderData*>(loader)->chunkSize >> 2;
    S8360Scrap keys(count * sizeof(uint32_t));
    S8360Scrap values(count * sizeof(uint32_t));
    uint32_t* keyData = keys.data;
    uint32_t* valueData = values.data;
    S8360Clear(&owner->map);
    bool loaded = FUN_1401317f0(loader, keyData, count * sizeof(uint32_t));
    if (loaded) {
        FUN_140131730(loader);
        if (FUN_1401316e0(loader) == valueChunk && FUN_1401317f0(loader, valueData, count * sizeof(uint32_t))) {
            loaded = true;
            for (uint32_t i = 0; i < count; ++i) {
                FUN_1405d3150(&owner->map, &keyData[i], &valueData[i]);
            }
        } else {
            loaded = false;
        }
    }
    return loaded;
}
}   // namespace f4m_1405c8360

// @f4 0x1405c8520
namespace f4m_1405c8520 {
// Stage a chunk described by its source record and pass it on to the caller's sink.
// src: reasoned name

struct ChunkSource {
    char pad0[0x2b0];
    uint16_t type;
    char pad2[6];
    uint32_t size;
};

struct ChunkStage {
    void* buffer;
    uint32_t size;
    void* extra;
    uint16_t type;
};

void FUN_141b47f50(ChunkStage* stage);
void FUN_141b47fb0(ChunkStage* stage);
bool FUN_1401317f0(ChunkSource* source, void* buffer, uint32_t size);
void FUN_1405a44b0(void* sink, ChunkStage* stage);

bool readChunkStage(ChunkSource* source, void* sink)
{
    ChunkStage stage;
    stage.size = source->size;
    FUN_141b47f50(&stage);
    stage.extra = stage.buffer;
    stage.type = source->type;
    bool ok = FUN_1401317f0(source, stage.buffer, stage.size);
    if (ok) {
        FUN_1405a44b0(sink, &stage);
    }
    FUN_141b47fb0(&stage);
    return ok;
}
}   // namespace f4m_1405c8520

// @f4 0x1405c86a0
namespace f4m_1405c86a0 {
extern "C" bool FUN_1401317f0(void* self, uint32_t* out, uint32_t size);

extern "C" bool FUN_1405c86a0(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = FUN_1401317f0(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1405c86a0

// @f4 0x1405c8760
namespace f4m_1405c8760 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSHeadPart : public TESForm
{
public:
    virtual ~BGSHeadPart();
};

TESForm* FUN_140152c90(unsigned int aFormID);

bool FUN_1405c8760(BGSHeadPart** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = FUN_140152c90(aFormID);
        *apSlot = dynamic_cast<BGSHeadPart*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1405c8760

// @f4 0x1405c87e0
namespace f4m_1405c87e0 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESFurniture : public TESForm
{
public:
    virtual ~TESFurniture();
};

TESForm* FUN_140152c90(unsigned int aFormID);

bool FUN_1405c87e0(TESFurniture** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = FUN_140152c90(aFormID);
        *apSlot = dynamic_cast<TESFurniture*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1405c87e0

// @f4 0x1405c8860
namespace f4m_1405c8860 {
namespace BGSCharacterMorph {
struct Group;
}
namespace CharacterMorphGroupSet {
typedef const BGSCharacterMorph::Group *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void FUN_1405d3a10(unsigned, unsigned);
  void FUN_1405d0950(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void FUN_1405ce680(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *FUN_1405d09d0();
  bool FUN_1405c8860(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::FUN_1405c8860(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        FUN_1405c8860(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->FUN_1405d3a10(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = FUN_1405d09d0();
  if (hi < 3) {
    result.FUN_1405ce680(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.FUN_1405ce680(node, 3);
      unsigned prefix = shift - 1;
      right->FUN_1405d0950(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->FUN_1405d0950(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace CharacterMorphGroupSet
}   // namespace f4m_1405c8860

// @f4 0x1405c8b40
namespace f4m_1405c8b40 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1405c8b40 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1405c8b40* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1405c8b40 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1405c8b40* f18;   // +0x18
};

struct A1405c8b40 {
    void* f0;
    void* f8;
};

struct S1405c8b40 {
    uint64_t f0;
    int f8;
};

extern bool FUN_1405c8860(Cls1405c8b40*, Node1405c8b40*, int*, A1405c8b40*, void*, void*, S1405c8b40*, bool);
extern void* FUN_141b138a0(Cls1405c8b40*, int);

bool FUN_1405c8b40(Cls1405c8b40* self, Node1405c8b40** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1405c8b40* cur = *pp;
    A1405c8b40 a;
    a.f8 = 0;
    int status = 0;
    S1405c8b40 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_1405c8860(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1405c8b40* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1405c8b40*)FUN_141b138a0(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_1405c8b40

// @f4 0x1405c8c20
namespace f4m_1405c8c20 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* FUN_141b138a0(Pool* pool, uint32_t size);
bool FUN_1405c8b40(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_1405c8c20(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = FUN_141b138a0(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return FUN_1405c8b40(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1405c8c20

// @f4 0x1405c8cc0
namespace f4m_1405c8cc0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405c8cc0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405c8cc0

// @f4 0x1405c8d20
namespace f4m_1405c8d20 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405c8d20(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405c8d20

// @f4 0x1405c8d80
namespace f4m_1405c8d80 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void ClearEntries(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::ClearEntries(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_1405c8d80

// @f4 0x1405c8e40
namespace f4m_1405c8e40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1405c8e40(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 0x28) != nullptr) {
                fn(table, table + 4);
                *reinterpret_cast<void**>(table + 0x28) = nullptr;
            }
            table += 0x30;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_1405c8e40

// @f4 0x1405c8f00
namespace f4m_1405c8f00 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1405c8f00(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1405c8f00

// @f4 0x1405c8fc0
namespace f4m_1405c8fc0 {
extern "C" {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f2e0(void* allocator, void* block, uint32_t flags);
void FUN_141b0f450(void* allocator, void* state);
}

// An element holds a release callback slot at +8 and a live handle at +0x10.
struct ClearableElement {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Container whose array lives at +0x20, with a cached count at +4.
struct ClearableArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ClearableElement* elements;
};

void FUN_1405c8fc0(ClearableArray* self, void (*release)(ClearableElement*, void**), bool freeStorage)
{
    ClearableElement* element = self->elements;
    if (element) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (element->unk10) {
                release(element, &element->unk08);
                element->unk10 = nullptr;
            }
            ++element;
        }
        if (freeStorage) {
            void* storage = self->elements;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0C = self->count;
}
}   // namespace f4m_1405c8fc0
