// src/f4staging/f4blk_1424b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>

// @f4 0x1424b7f90
namespace f4m_1424b7f90 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue);
}

struct ScopedMemoryContext {
  unsigned int uiPrevious;
  explicit ScopedMemoryContext(unsigned int auiContext)
      : uiPrevious(DAT_146a8c9c0) {
    DAT_146a8c9c0 = auiContext;
  }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned int auiIndex) {
    return static_cast<T *>(data)[auiIndex];
  }
  unsigned int QSize() const { return size; }
  T *begin() { return !size ? 0 : static_cast<T *>(data); }
  T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
  unsigned int Add();
  struct iterator {
    T *pItem;
    iterator(T *apItem) : pItem(apItem) {}
    T &operator*() const { return *pItem; }
    bool operator!=(const iterator &aRhs) const { return pItem != aRhs.pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
  };
};

struct BSTScatterTableDefaultKVStorage {};
struct BSTSetKeyValuePolicy {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  void SetKeyValue(const K &aKey, const V &aValue) {
    key = aKey;
    value = aValue;
  }
};
template <class K, class V>
struct BSTScatterTableEntry<K, V, BSTSetKeyValuePolicy> {
  K key;
  BSTScatterTableEntry *next;
  void SetKeyValue(const K &aKey, const V &) { key = aKey; }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Key K;
  typedef typename Traits::Value V;
  typedef typename Traits::Entry Entry;
  struct NoOpPreviousValueFunctor {};
  unsigned int traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned int Hash(const K &key) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *apTable);
  template <class Previous>
  bool SetAt(Entry *apTable, unsigned int auiHashValue, const K &aKey,
             const V &aValue, Previous &arPreviousValueHandler) {
    if (apTable) {
      Entry *pHome =
          apTable + (static_cast<size_t>(auiHashValue) & (capacity - 1));
      if (!pHome->next) {
        pHome->SetKeyValue(aKey, aValue);
        pHome->next = sentinel;
        --freeCount;
        return true;
      }
      Entry *pEntry = pHome;
      do {
        if (pEntry->key == aKey) {
          pEntry->SetKeyValue(aKey, aValue);
          return true;
        }
        pEntry = pEntry->next;
      } while (pEntry != sentinel);
      Entry *pNew = GetNewEntry(apTable);
      if (pNew) {
        Entry *pPrevious = apTable + (static_cast<size_t>(Hash(pHome->key)) &
                                      (capacity - 1));
        if (pHome == pPrevious) {
          pNew->SetKeyValue(aKey, aValue);
          pNew->next = pHome->next;
          pHome->next = pNew;
        } else {
          while (pPrevious->next != pHome)
            pPrevious = pPrevious->next;
          memcpy_s(pNew, sizeof(Entry), pHome, sizeof(Entry));
          pPrevious->next = pNew;
          pHome->SetKeyValue(aKey, aValue);
          pHome->next = sentinel;
        }
        return true;
      }
    }
    return false;
  }
  __forceinline bool find(const K &key, Entry *&found) const {
    unsigned int hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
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
    return found != 0;
  }
  __forceinline bool GetAt(const K &key, V &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool RemoveAt(const K &key) {
    unsigned int hash = Hash(key);
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == sentinel) {
              if (prev)
                prev->next = sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++freeCount;
            return true;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != sentinel);
      }
    }
    return false;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  __forceinline void Insert(const typename Traits::Key &key,
                            const typename Traits::Value &value) {
    unsigned int hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!Kernel::SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }

private:
  void Rehash();
};

template <class K, class V> class BSTHashMap {
public:
  unsigned __int64 uiPad;
  BSTScatterTableBase<BSTScatterTableTraits<
      K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
      BSTScatterTableHeapAllocator<
          BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage>>,
      8>>
      Table;
};

template <class K, template <class> class Hash, template <class> class Alloc>
struct BSTSetTraits {
  typedef K key_type;
  typedef BSTScatterTableTraits<
      K, K, BSTSetKeyValuePolicy, Hash<K>,
      Alloc<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy>>, 8>
      TableTraits;
};
template <class Traits> class BSTSetBase {
public:
  typedef typename Traits::key_type key_type;
  typedef BSTScatterTableBase<typename Traits::TableTraits> TableType;
  bool GetIsElement(const key_type &arElem) const {
    typename TableType::Entry *pEntry;
    return Table.find(arElem, pEntry);
  }
  __forceinline void Insert(const key_type &arElem) {
    Table.Insert(arElem, arElem);
  }
  __forceinline void Remove(const key_type &arElem) { Table.RemoveAt(arElem); }

  unsigned __int64 uiPad;
  TableType Table;
};

static unsigned int DAT_1438a3a80 = 0x00f00000;

static const unsigned short BSNAVMESH_INVALID_TRIANGLE = 0xffff;

struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned int uiTriangleFlags;
  char cTraversalFlags[4];

  unsigned char GetPrecutCount() const {
    return static_cast<unsigned char>((uiTriangleFlags & DAT_1438a3a80) >> 20);
  }
  void SetPrecutCount(unsigned char aucCount) {
    uiTriangleFlags = (uiTriangleFlags & ~DAT_1438a3a80) |
                      ((static_cast<unsigned int>(aucCount) << 20) &
                       DAT_1438a3a80);
  }
  void SetDeleted(bool abDeleted) {
    if (abDeleted)
      uiTriangleFlags |= 0x20;
    else
      uiTriangleFlags &= ~0x20;
  }
  bool GetEdgeHasExtraInfo(unsigned int auiEdge) const {
    return (uiTriangleFlags & (1 << auiEdge)) != 0;
  }
  void ClearEdge(int aiEdge) {
    uiTriangleFlags &= ~(1 << aiEdge);
    Triangles[aiEdge] = BSNAVMESH_INVALID_TRIANGLE;
  }
  void SetEdgeTriangle(unsigned int auiEdge, unsigned short ausTriangle) {
    uiTriangleFlags &= ~(1 << auiEdge);
    Triangles[auiEdge] = ausTriangle;
  }
  void SetTriangle(unsigned int auiEdge, unsigned short ausTriangle) {
    Triangles[auiEdge] = ausTriangle;
  }
};

class BSNavmesh {
public:
  struct DisabledLink {
    unsigned short TriangleA;
    unsigned short TriangleB;
    int EdgeA;
    int EdgeB;
  };

  virtual ~BSNavmesh();
  void UpdatePrecutState(unsigned int aPrecutID, bool aEnablePrecut);
  void SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex,
                     unsigned short aNewTriIndex, int aNewEdgeIndex);
  void ReenablePortal(unsigned short aTriangleIndex, int aEdgeIndex);

  unsigned int uiRefCount;
  char Vertices[0x18];
  BSTArray<BSNavmeshTriangle> Triangles;
  char EdgeDoorCoverGridObstacleData[0x138 - 0x40];
  BSTHashMap<unsigned int, BSTArray<unsigned short> *> Precuts;
  BSTSetBase<BSTSetTraits<unsigned int, BSTScatterTableDefaultHashPolicy,
                          BSTScatterTableHeapAllocator>>
      ActivePrecutsA;
  BSTHashMap<unsigned int, unsigned int> PortalSwapsA;
  BSTArray<DisabledLink> DisabledLinksA;
};

// src: PC_PDB_2019 0x1424b7f90
void BSNavmesh::UpdatePrecutState(unsigned int aPrecutID, bool aEnablePrecut) {
  ScopedMemoryContext context(0x48);
  BSTArray<unsigned short> *pPrecutTriangles;
  if (!Precuts.Table.GetAt(aPrecutID, pPrecutTriangles) || !pPrecutTriangles)
    return;
  if (ActivePrecutsA.GetIsElement(aPrecutID) == aEnablePrecut)
    return;
  if (aEnablePrecut)
    ActivePrecutsA.Insert(aPrecutID);
  else
    ActivePrecutsA.Remove(aPrecutID);
  for (BSTArray<unsigned short>::iterator it = pPrecutTriangles->begin(),
                                         itEnd = pPrecutTriangles->end();
       it != itEnd; ++it) {
    unsigned short usTriangle = *it;
    if (usTriangle >= Triangles.QSize())
      continue;
    BSNavmeshTriangle &rTriangle = Triangles[usTriangle];
    unsigned char ucPrecutCount = rTriangle.GetPrecutCount();
    bool bChanged;
    if (aEnablePrecut) {
      bChanged = ucPrecutCount == 0;
      if (ucPrecutCount < 15)
        rTriangle.SetPrecutCount(ucPrecutCount + 1);
    } else {
      bChanged = ucPrecutCount == 1;
      if (ucPrecutCount != 0)
        rTriangle.SetPrecutCount(ucPrecutCount - 1);
    }
    if (!bChanged)
      continue;
    rTriangle.SetDeleted(aEnablePrecut);
    for (unsigned int uiEdge = 0; uiEdge < 3; ++uiEdge) {
      if (!rTriangle.GetEdgeHasExtraInfo(uiEdge)) {
      unsigned short usAdjacent = rTriangle.Triangles[uiEdge];
      bool bFound = false;
      if (usAdjacent < Triangles.QSize()) {
        BSNavmeshTriangle &rAdjacent = Triangles[usAdjacent];
        for (unsigned int uiAdjacentEdge = 0; uiAdjacentEdge < 3 && !bFound;
             ++uiAdjacentEdge) {
          if (!rAdjacent.GetEdgeHasExtraInfo(uiAdjacentEdge) &&
              rAdjacent.Triangles[uiAdjacentEdge] == usTriangle) {
            if (aEnablePrecut) {
              bool bExists = false;
              for (DisabledLink *pLink = DisabledLinksA.begin(),
                                *pLinkEnd = DisabledLinksA.end();
                   pLink != pLinkEnd; ++pLink) {
                if (pLink->TriangleA == usTriangle && pLink->EdgeA == uiEdge)
                  bExists = true;
                else if (pLink->TriangleB == usTriangle &&
                         pLink->EdgeB == uiEdge)
                  bExists = true;
              }
              if (!bExists) {
                DisabledLink &rLink = DisabledLinksA[DisabledLinksA.Add()];
                rLink.TriangleB = usAdjacent;
                rLink.TriangleA = usTriangle;
                rLink.EdgeA = uiEdge;
                rLink.EdgeB = uiAdjacentEdge;
              }
              rAdjacent.ClearEdge(uiAdjacentEdge);
            } else {
              rAdjacent.SetEdgeTriangle(uiAdjacentEdge, usTriangle);
            }
            bFound = true;
          }
        }
      }
      if (!bFound) {
        int iOtherEdge = -1;
        bool bLinked = false;
        unsigned short usOther = BSNAVMESH_INVALID_TRIANGLE;
        for (DisabledLink *pLink = DisabledLinksA.begin(),
                          *pLinkEnd = DisabledLinksA.end();
             pLink != pLinkEnd; ++pLink) {
          if (pLink->TriangleA == usTriangle && pLink->EdgeA == uiEdge) {
            usOther = pLink->TriangleB;
            iOtherEdge = pLink->EdgeB;
            bLinked = true;
          } else if (pLink->TriangleB == usTriangle &&
                     pLink->EdgeB == uiEdge) {
            iOtherEdge = pLink->EdgeA;
            usOther = pLink->TriangleA;
            bLinked = true;
          }
        }
        if (bLinked) {
          BSNavmeshTriangle &rOther = Triangles[usOther];
          rOther.ClearEdge(iOtherEdge);
          rOther.SetTriangle(iOtherEdge, aEnablePrecut ? BSNAVMESH_INVALID_TRIANGLE
                                                       : usTriangle);
        }
      }
      } else if (aEnablePrecut) {
        SetPortalSwap(usTriangle, uiEdge, BSNAVMESH_INVALID_TRIANGLE, 0);
      } else {
        ReenablePortal(usTriangle, uiEdge);
      }
    }
  }
}
}   // namespace f4m_1424b7f90
