// src/f4staging/f4blk_141700000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14170f100
namespace f4m_14170f100 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14170e000(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14170f100(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14170e000(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14170f100

// @f4 0x14170f250
namespace f4m_14170f250 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14170e060(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14170f250(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14170e060(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14170f250

// @f4 0x14170f3b0
namespace f4m_14170f3b0 {
struct TreeNode_14170f3b0 {
    uint64_t keys[6];
    TreeNode_14170f3b0* children[7];
    uint32_t keyCount;
};

struct TreeSplit_14170f3b0 {
    uint64_t key;
    TreeNode_14170f3b0* right;
    TreeSplit_14170f3b0() : right(0) {}
};

struct TreePosition_14170f3b0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_14170f3b0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_14170f3b0;
void* FUN_141b138a0(Tree_14170f3b0* tree, uint32_t blockSize);
bool FUN_141709760(Tree_14170f3b0* tree, TreeNode_14170f3b0* node, uint32_t& splitNeeded,
                   TreeSplit_14170f3b0& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_14170f3b0& position, bool replace);

struct Tree_14170f3b0 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_14170f3b0* root;
    TreeNode_14170f3b0* freeList;

    TreeNode_14170f3b0* AllocNode() {
        TreeNode_14170f3b0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_14170f3b0*)FUN_141b138a0(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool FUN_14170f3b0(Tree_14170f3b0* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_14170f3b0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_14170f3b0* oldRoot = tree->root;
    TreeSplit_14170f3b0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_14170f3b0 position(&found);
    bool inserted = FUN_141709760(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_14170f3b0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_14170f3b0

// @f4 0x14170f4d0
namespace f4m_14170f4d0 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* FUN_141b138a0(BTree* tree, uint32_t size);
bool FUN_141709760(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool FUN_14170f4d0(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = FUN_141709760(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_14170f4d0

// @f4 0x14170f5f0
namespace f4m_14170f5f0 {
void FUN_141b107a0(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable_140748940_14170f5f0
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool FUN_14170a640(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void FUN_14170e580();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        FUN_141b107a0(&crc, a_key, 0);
        return crc;
    }

    void FUN_14170f5f0(const unsigned short* a_key, void* a_value);
};

void HashTable_140748940_14170f5f0::FUN_14170f5f0(const unsigned short* a_key, void* a_value)
{
    const unsigned int hash = HashKey(*a_key);
    bool existed;
    while (!FUN_14170a640(entries, hash, a_key, a_value, &existed)) {
        FUN_14170e580();
    }
}
}   // namespace f4m_14170f5f0

// @f4 0x14170f680
namespace f4m_14170f680 {
struct HashMap_14170f680
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14170a7b0(HashMap_14170f680* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14170e690(HashMap_14170f680* map);

void FUN_14170f680(HashMap_14170f680* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14170a7b0(map, map->entries, keyHash, key, value, &result))
        FUN_14170e690(map);
}
}   // namespace f4m_14170f680

// @f4 0x14170f710
namespace f4m_14170f710 {
struct HashMap_14170f710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14170a920(HashMap_14170f710* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14170e7a0(HashMap_14170f710* map);

void FUN_14170f710(HashMap_14170f710* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14170a920(map, map->entries, keyHash, key, value, &result))
        FUN_14170e7a0(map);
}
}   // namespace f4m_14170f710

// @f4 0x14170f7d0
namespace f4m_14170f7d0 {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class NiNode : public NiRefObject {
};

// src: PC_PDB_2019 (class name).  Reasoned fields: the bone node and its index (unset = -1).
class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : iBoneIndex(-1) {}

    NiPointer<NiNode> spBone;
    int iBoneIndex;
};

// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x14170f7d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = FUN_141b10ff0(this, aiNewSize, sizeof(T));
        } else {
            bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bResult) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult) {
        size = aiNewSize;
    }
    return bResult;
}

template bool BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_14170f7d0

// @f4 0x14170f980
namespace f4m_14170f980 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_14170f980(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_14170f980

// @f4 0x14170fa20
namespace f4m_14170fa20 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_14170fa20(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_14170fa20(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_14170fa20

// @f4 0x14170fa80
namespace f4m_14170fa80 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_14170fa80(Allocator& allocator, const Element& value);
};
void Array::FUN_14170fa80(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_14170fa80

// @f4 0x14170fad0
namespace f4m_14170fad0 {
struct hkMemoryAllocator;

// A 0x18-byte element whose copy constructor lives out of line.
struct hkArrayElement170 {
    hkArrayElement170(const hkArrayElement170& other) throw();
    char data[0x18];
};

struct hkArrayElement170Array {
    hkArrayElement170* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(hkMemoryAllocator& alloc, const hkArrayElement170& item);
};

void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int elementSize);
void FUN_14170baa0(hkArrayElement170* dest, const hkArrayElement170& source) throw();

inline hkArrayElement170::hkArrayElement170(const hkArrayElement170& other) throw()
{
    FUN_14170baa0(this, other);
}

// src: reasoned name (hkArray::pushBack: grow when full, copy-construct the new last element)
void hkArrayElement170Array::pushBack(hkMemoryAllocator& alloc, const hkArrayElement170& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(alloc, this, sizeof(hkArrayElement170));
    }
    new (m_data + m_size) hkArrayElement170(item);
    m_size++;
}
}   // namespace f4m_14170fad0

// @f4 0x14170fbd0
namespace f4m_14170fbd0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator14170fbd0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item14170fbd0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray14170fbd0 {
    Item14170fbd0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_14170fbd0();
};

// hkArray::clearAndDeallocate.
void HavokArray14170fbd0::FUN_14170fbd0()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator14170fbd0*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item14170fbd0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_14170fbd0

// @f4 0x14170fca0
namespace f4m_14170fca0 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x14170fca0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkArray<int, hkContainerHeapAllocator>* IntArrayPtr;

template hkResult hkPointerMap<int, IntArrayPtr, hkContainerHeapAllocator>::get(int key, IntArrayPtr* out) const;
}   // namespace f4m_14170fca0

// @f4 0x14170feb0
namespace f4m_14170feb0 {
int FUN_14189bb90(void* object);

struct Object_14170feb0 {
    char unk00[0xd0];
    void** items;  // d0
};

// src: reasoned; the item at the index FUN_14189bb90 gives. Name unknown.
void* FUN_14170feb0(Object_14170feb0* object)
{
    return object->items[FUN_14189bb90(object)];
}
}   // namespace f4m_14170feb0

// @f4 0x14170ff50
namespace f4m_14170ff50 {
extern unsigned long long FUN_1416dc990(void *self, unsigned long long key,
                                        unsigned long long def);

class hkbBehaviorGraph {
public:
  struct Data {
    char m_pad[0x50];
    char m_idToStateMachineTemplateMap[1];
  };
  char m_pad[0xe8];
  Data *m_data;
};

class hkbStateMachine {
public:
  struct TransitionInfo {
    char m_data[72];
  };
  struct TransitionInfoReference {
    short m_fromStateIndex;
    short m_transitionIndex;
    short m_stateMachineId;
  };
  struct TransitionInfoArray {
    void *m_vtable;
    int m_memSizeAndFlags;
    int m_refCount;
    TransitionInfo *m_transitions;
    int m_size;
    int m_capacityAndFlags;
  };
  class StateInfo {
  public:
    char m_pad[0x50];
    TransitionInfoArray *m_transitions;
    TransitionInfo &getTransitionInfo(int index) const {
      return m_transitions->m_transitions[index];
    }
  };

  char m_pad[208];
  StateInfo **m_states;
  int m_numStates;
  int m_statesCap;
  TransitionInfoArray *m_wildcardTransitions;

  TransitionInfo *getTransitionInfo(
      const hkbBehaviorGraph &rootBehavior,
      const TransitionInfoReference &transitionInfoReference) const;
};

// src: PC_PDB_2019 0x14170ff50
hkbStateMachine::TransitionInfo *hkbStateMachine::getTransitionInfo(
    const hkbBehaviorGraph &rootBehavior,
    const TransitionInfoReference &transitionInfoReference) const {
  if (transitionInfoReference.m_fromStateIndex == -1) {
    const hkbStateMachine *sm = this;
    if (transitionInfoReference.m_stateMachineId != -1) {
      void *map = rootBehavior.m_data->m_idToStateMachineTemplateMap;
      sm = reinterpret_cast<const hkbStateMachine *>(FUN_1416dc990(
          map, static_cast<unsigned short>(transitionInfoReference.m_stateMachineId),
          0));
    }
    return &sm->m_wildcardTransitions
                ->m_transitions[transitionInfoReference.m_transitionIndex];
  }
  return &m_states[transitionInfoReference.m_fromStateIndex]
              ->getTransitionInfo(transitionInfoReference.m_transitionIndex);
}
}   // namespace f4m_14170ff50
