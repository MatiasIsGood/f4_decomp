// src/f4staging/f4blk_1424f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x1424fc460
namespace f4m_1424fc460 {
class BSNavmeshInfoSearch;

// src: RTTI (slot 2 of BSNavmeshInfoSearch's vtable); the function's name is not known. Answers whether the entry's
// pointer at +0x8 is the navmesh info the search holds at +0x228.
bool FUN_1424fc460(BSNavmeshInfoSearch* object, void** entry)
{
    return entry[1] == *reinterpret_cast<void**>(reinterpret_cast<char*>(object) + 0x228);
}
}   // namespace f4m_1424fc460

// @f4 0x1424fc640
namespace f4m_1424fc640 {
// BSPrecomputedNavmeshInfoSearch::BSPrecomputedNavmeshInfoSearch  // src: PDB 1.10.155

extern void* DAT_14302fcf8[];   // BSPrecomputedNavmeshInfoSearch vftable  // src: PDB 1.10.155
void* FUN_1424fd450(void* self); // AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::AStarSearch  // src: PDB 1.10.155

struct BSNavmeshInfo;
struct BSPathingLockData;

namespace BSPathing
{
enum DOOR_LOCK_DISPOSITION // src: PDB 1.10.155
{
    DOOR_LOCK_DISPOSITION_NORMAL = 0,
    DOOR_LOCK_DISPOSITION_IGNORELOCKS = 1,
    DOOR_LOCK_DISPOSITION_LOCKS_ARE_MINIMAL_USE = 2,
    DOOR_LOCK_DISPOSITION_RADIO = 3,
};
}

// BSPrecomputedNavmeshInfoSearch : BSNavmeshInfoSearch (no added members)  // src: PDB 1.10.155
struct BSPrecomputedNavmeshInfoSearch
{
    void** vftable;                                        // +0x00
    char pad_08[0x1fc];                                     // +0x08 AStarSearchBase / AStarSearch members
    NiPoint3 StartLocation;                                // +0x204
    const BSNavmeshInfo* pStartMesh;                       // +0x210
    NiPoint3 GoalLocation;                                 // +0x218
    const BSNavmeshInfo* pGoalMesh;                        // +0x228
    BSPathingLockData* pActorLockData;                     // +0x230
    BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;  // +0x238
    bool bSameSpace;                                       // +0x23c
    bool bReverseDoorLockCheck;                            // +0x23d
    bool bRestrictToLoadedArea;                            // +0x23e
};

BSPrecomputedNavmeshInfoSearch* FUN_1424fc640(BSPrecomputedNavmeshInfoSearch* self) // BSPrecomputedNavmeshInfoSearch::BSPrecomputedNavmeshInfoSearch  // src: PDB 1.10.155
{
    FUN_1424fd450(self);
    self->pStartMesh = nullptr;
    self->pGoalMesh = nullptr;
    self->pActorLockData = nullptr;
    self->bSameSpace = false;
    self->bReverseDoorLockCheck = false;
    self->bRestrictToLoadedArea = false;
    self->vftable = DAT_14302fcf8;
    return self;
}
}   // namespace f4m_1424fc640

// @f4 0x1424fc690
namespace f4m_1424fc690 {
struct DispatchObject1424fc690 { const void* dispatch; };
extern const char DAT_14302fcd8[];
void FUN_1424fd7d0(DispatchObject1424fc690* self);

void FUN_1424fc690(DispatchObject1424fc690* self)
{
    self->dispatch = DAT_14302fcd8;
    FUN_1424fd7d0(self);
}
}   // namespace f4m_1424fc690

// @f4 0x1424fc6b0
namespace f4m_1424fc6b0 {
class BSPrecomputedNavmeshInfoSearch;

// src: RTTI (slot 2 of BSPrecomputedNavmeshInfoSearch's vtable); the function's name is not known. Accepts an entry
// whose navmesh info (+0x8) is the one the search holds at +0x228, or whose info has flag 0x40 set in its byte at +0x5A.
bool FUN_1424fc6b0(BSPrecomputedNavmeshInfoSearch* object, void** entry)
{
    char* info = static_cast<char*>(entry[1]);
    if (info == *reinterpret_cast<char**>(reinterpret_cast<char*>(object) + 0x228) || (info[0x5A] & 0x40)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1424fc6b0

// @f4 0x1424fc6d0
namespace f4m_1424fc6d0 {
struct BSTObjectArenaHeapAlloc {};

class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pObject(0) {}
    T* pObject;
};

template <class N, class E>
class AStarNode
{
public:
    explicit AStarNode(const N& n) throw()
        : fCost(0), fHeuristic(0), NodeData(n), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
    static void* operator new(size_t, void* p) throw() { return p; }

    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    template <class U>
    T* Allocate(const U& arU0) throw();

private:
    void* Reserve() throw();
};

typedef AStarNode<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > Node_1424fc6d0;

// src: PC_PDB_2019 0x1424fc6d0
template <>
template <>
Node_1424fc6d0* BSTObjectArena<Node_1424fc6d0, BSTObjectArenaHeapAlloc, 512>::Allocate<const BSNavmeshInfo*>(const BSNavmeshInfo* const& arU0) throw()
{
    void* memory = Reserve();
    return memory ? new (memory) Node_1424fc6d0(arU0) : 0;
}
}   // namespace f4m_1424fc6d0

// @f4 0x1424fc720
namespace f4m_1424fc720 {
struct Array_1424fc720 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 8-byte items in a scrap-heap array (FUN_141b10f40) when its capacity is too small.
void FUN_1424fc720(Array_1424fc720* array, uint32_t extra)
{
    uint32_t needed = array->size + extra;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        FUN_141b10f40(array, functor, capacity, needed, 8);
    }
}
}   // namespace f4m_1424fc720

// @f4 0x1424fc760
namespace f4m_1424fc760 {
struct Owner
{
    char pad0[8];
    void **items;    // +8
};

// src: reasoned (reverses the elements between two indices in place)
void FUN_1424fc760(Owner *self, uint32_t first, uint32_t last)
{
    uint32_t i = first;
    uint32_t j = last;

    while (i < j)
    {
        void **items = self->items;
        void **lo = &items[i];
        void **hi = &items[j];
        void *tmp = *lo;
        *lo = *hi;
        *hi = tmp;
        i++;
        j--;
    }
}
}   // namespace f4m_1424fc760

// @f4 0x1424fc7a0
namespace f4m_1424fc7a0 {
struct Owner
{
    char pad0[8];
    void **items;    // +8
};

// src: reasoned (reverses the elements between two indices in place)
void FUN_1424fc760(Owner *self, uint32_t first, uint32_t last)
{
    uint32_t i = first;
    uint32_t j = last;

    while (i < j)
    {
        void **items = self->items;
        void **lo = &items[i];
        void **hi = &items[j];
        void *tmp = *lo;
        *lo = *hi;
        *hi = tmp;
        i++;
        j--;
    }
}
}   // namespace f4m_1424fc7a0

// @f4 0x1424fc920
namespace f4m_1424fc920 {
class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;
struct BSTObjectArenaHeapAlloc;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

enum CREATE_ASTARNODE_RESULT
{
    ASTARNODE_CREATED,
    ASTARNODE_UPDATED,
    ASTARNODE_EXISTING_CHEAPER
};

template <class Data, class Edge>
class AStarNode
{
public:
    AStarNode() : fCost(0.0f), fEstimate(0.0f), pParent(0), iKey(0), ppPrevNext(0), pNext(0) {}

    // Takes the node out of the open list it is linked into.
    void Unlink()
    {
        if (ppPrevNext)
            *ppPrevNext = pNext;
        if (pNext)
            pNext->ppPrevNext = ppPrevNext;
        ppPrevNext = 0;
        pNext = 0;
    }

    float fCost;
    float fEstimate;
    Data pData;
    AStarNode* pParent;
    unsigned __int64 iKey;
    Edge spEdge;
    AStarNode** ppPrevNext;
    AStarNode* pNext;
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    T* New() { return new (Reserve()) T(); }

private:
    void* Reserve();
};

template <class Data, class Edge>
struct DefaultConstructNodeHelper
{
    AStarNode<Data, Edge>* CreateNode() const { return pArena->New(); }

    BSTObjectArena<AStarNode<Data, Edge>, BSTObjectArenaHeapAlloc, 512>* pArena;
};

template <class Key, class Value, class Entry, class Alloc, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
    bool GetAtImpl(const Key& arKey, Value& arValue) const;
    bool SetAtImpl(const Key& arKey, const Value& arValue);
};

template <class Data, class Edge, unsigned int N>
class AStarSearch
{
public:
    typedef AStarNode<Data, Edge> Node;

    struct MapEntry
    {
        unsigned __int64 key;
        Node* pNode;
    };

private:
    template <class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const Helper& arHelper, Node*& arpRetNode);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BSTBTreePolicy<unsigned __int64, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> kNodeMap;
};

typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> BSPathingDoorPtr;

// src: PC_PDB_2019 0x1424fc920
template <>
template <>
CREATE_ASTARNODE_RESULT AStarSearch<const BSNavmeshInfo*, BSPathingDoorPtr, 22>::GetOrCreateAStarNode<DefaultConstructNodeHelper<const BSNavmeshInfo*, BSPathingDoorPtr> >(unsigned __int64 aiKey, float afCost, const DefaultConstructNodeHelper<const BSNavmeshInfo*, BSPathingDoorPtr>& arHelper, Node*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT eResult;
    if (kNodeMap.GetAtImpl(aiKey, arpRetNode))
    {
        if (afCost >= arpRetNode->fCost)
        {
            eResult = ASTARNODE_EXISTING_CHEAPER;
        }
        else
        {
            arpRetNode->Unlink();
            arpRetNode->fCost = afCost;
            eResult = ASTARNODE_UPDATED;
        }
    }
    else
    {
        arpRetNode = arHelper.CreateNode();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        kNodeMap.SetAtImpl(aiKey, arpRetNode);
        eResult = ASTARNODE_CREATED;
    }
    return eResult;
}
}   // namespace f4m_1424fc920

// @f4 0x1424fca10
namespace f4m_1424fca10 {
class BSNavmeshInfo;
struct BSIntrusiveRefCounted {
  long uiRefCount;
};
class BSPathingDoor : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingDoor();
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *p;
  BSTSmartPointer(const BSTSmartPointer &other) : p(other.p) {
    if (other.p)
      other.p->IncRef();
  }
  ~BSTSmartPointer() {
    T *object = p;
    if (object && !_InterlockedDecrement(&object->uiRefCount))
      delete object;
  }
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
};
extern const void *DAT_142c49db8[];
extern const void *DAT_142c496c8[];
extern bool FUN_141b10f40(BSTArrayBase *,
                          const BSTArrayBase::IAllocatorFunctor &, unsigned,
                          unsigned, unsigned);
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  struct Functor {
    const void **table;
    Allocator *allocator;
  };

public:
  T *data() { return static_cast<T *>(this->pBuffer); }
  static __forceinline void destroy(T *items, unsigned n) {
    if (n) {
      size_t left = n;
      do {
        items->~T();
        ++items;
      } while (--left);
    }
  }
  __forceinline void clear() {
    if (data()) {
      destroy(data(), size);
      size = 0;
    }
  }
  void reserveExtra(unsigned n) {
    unsigned capacity = this->uiAllocSize, requested = this->size + n;
    if (requested > capacity) {
      Functor f = {DAT_142c49db8, this};
      FUN_141b10f40(this, reinterpret_cast<IAllocatorFunctor &>(f), capacity,
                    requested, sizeof(T));
    }
  }
  void append(const T &item) {
    unsigned capacity = this->uiAllocSize;
    Functor f = {DAT_142c49db8, this};
    unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                  capacity, sizeof(T));
    f.table = DAT_142c496c8;
    if (i != ~0u) {
      T *slot = data() + i;
      if (slot)
        new (slot) T(item);
    }
  }
  void reverse() {
    if (size > 1) {
      for (unsigned i = 0, j = size - 1; i < j; ++i, --j) {
        T &a = data()[i];
        T &b = data()[j];
        swap(a, b);
      }
    }
  }

private:
  static void swap(const BSNavmeshInfo *&a, const BSNavmeshInfo *&b) {
    const BSNavmeshInfo *tmp = a;
    a = b;
    b = tmp;
  }
  template <class U, class Policy>
  static void swap(BSTSmartPointer<U, Policy> &a,
                   BSTSmartPointer<U, Policy> &b) {
    U *tmp = a.p;
    a.p = b.p;
    b.p = tmp;
  }
};
template <class T, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  T NodeData;
  Link ParentLink;
  unsigned __int64 iKey;
  const AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
template <class T, class Link, int bits> class AStarSearch {
public:
  template <class Allocator>
  void GetPathToNode(const AStarNode<T, Link> *apFinalNode,
                     BSTArray<T, Allocator> &arReturnArray,
                     BSTArray<Link, Allocator> &arReturnLinkArray);
};
typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>
    DoorLink;
typedef const BSNavmeshInfo *NavLocation;
// src: PC_PDB_2019 0x1424fca10
template <>
template <>
void AStarSearch<NavLocation, DoorLink, 22>::GetPathToNode<
    BSScrapArrayAllocator>(
    const AStarNode<NavLocation, DoorLink> *apFinalNode,
    BSTArray<NavLocation, BSScrapArrayAllocator> &arReturnArray,
    BSTArray<DoorLink, BSScrapArrayAllocator> &arReturnLinkArray) {
  if (!apFinalNode)
    return;
  arReturnArray.clear();
  arReturnLinkArray.clear();
  arReturnArray.reserveExtra(32);
  arReturnLinkArray.reserveExtra(32);
  while (apFinalNode->pParentAStarNode) {
    arReturnArray.append(apFinalNode->NodeData);
    arReturnLinkArray.append(apFinalNode->ParentLink);
    apFinalNode = apFinalNode->pParentAStarNode;
  }
  arReturnArray.append(apFinalNode->NodeData);
  arReturnArray.reverse();
  arReturnLinkArray.reverse();
}
}   // namespace f4m_1424fca10

// @f4 0x1424fcca0
namespace f4m_1424fcca0 {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void FUN_1424fdf50(Promotion *, TreePage *, unsigned);
extern void FUN_1424fe7d0(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *FUN_1424fe870(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void FUN_1424fed40(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_1424fcca0(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = FUN_1424fcca0(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 84) {
    FUN_1424fed40(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = FUN_1424fe870(tree);
    if (last < 42) {
      FUN_1424fdf50(&promoted, page, 41);
      FUN_1424fed40(page, last, 41);
      putEntry(page, last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        FUN_1424fdf50(&promoted, page, 42);
        FUN_1424fe7d0(right, 0, page, 43, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 42)
        FUN_1424fe7d0(right, index, page, 42 + index, 42 - index);
    }
    page->count = 42;
    right->count = 42;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_1424fcca0

// @f4 0x1424fcfd0
namespace f4m_1424fcfd0 {
struct Block {
    void* word0;
    void* word8;
    char pad10[0x530];
    Block* next;
    void* word548;
    char pad550[0x298];
    int state;
};

struct Pool {
    int total;
    int used;
    void* field_8;
    Block* freeList;
};

struct Result {
    void* first;
    void* second;
    void* third;
};

struct Item {
    void* value;
    int count;
};

bool FUN_1424fcca0(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* FUN_141b13790(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool FUN_1424fcfd0(Pool* pool, Block** slot, void* first, void* second, void* value, bool flag)
{
    Block* base = *slot;
    Result result;
    result.third = 0;
    int count = 0;
    Item item;
    item.value = value;
    item.count = 1;
    bool found = FUN_1424fcca0(pool, base, &count, &result, first, second, &item, flag);
    if (count != 0) {
        Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = FUN_141b13790(pool, 0x800);
            pool->used += 0x54;
        }
        block->state = 1;
        block->next = base;
        block->word0 = result.first;
        block->word8 = result.second;
        block->word548 = result.third;
        *slot = block;
    }
    pool->total += item.count;
    return found;
}
}   // namespace f4m_1424fcfd0
