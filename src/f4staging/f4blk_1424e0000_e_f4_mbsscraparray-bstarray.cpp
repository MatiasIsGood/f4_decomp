// src/f4staging/f4blk_1424e0000_e_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x1424ee990
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424ee990 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern unsigned DAT_1465946c0;

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(A a, B b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &p) : first(p.first), second(p.second) {}
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T *QBuffer() { return static_cast<T *>(BSScrapArrayAllocator::QBuffer()); }
  const T *QBuffer() const { return static_cast<const T *>(this->data); }
  T *begin() { return QBuffer(); }
  const T *begin() const { return QBuffer(); }
  T &GetAt(size_t index) { return begin()[index]; }
  const T &GetAt(size_t index) const { return begin()[index]; }
  T &operator[](size_t index) { return GetAt(index); }
  const T &operator[](size_t index) const { return GetAt(index); }
  void SetSize(unsigned count) { this->size = count; }
  unsigned QSize() const { return this->size; }
  bool reserve(unsigned count) {
    return this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count,
                                sizeof(T));
  }
  explicit __forceinline BSScrapArray(unsigned count) { reserve(count); }
  ~BSScrapArray() {
    if (QBuffer()) {
      this->Deallocate();
      SetSize(0);
    }
  }
  // The allocator functor lives only through AddUninitialized.
  __forceinline T *AppendSlot() {
    unsigned uiCapacity = this->QAllocSize();
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
      index = this->AddUninitialized(f, uiCapacity, sizeof(T));
    }
    return index == ~0u ? 0 : &(*this)[index];
  }
  __forceinline void Add(const T &value) {
    T *slot = AppendSlot();
    if (slot)
      new (slot) T(value);
  }
  template <class A, class B> __forceinline void Emplace(A a, B b) {
    T *slot = AppendSlot();
    if (slot)
      new (slot) T(a, b);
  }
  // Bound the search before scanning the name and index pairs.
  __forceinline unsigned FindName(const char *name) const {
    unsigned found = ~0u;
    unsigned count = QSize();
    for (unsigned k = 0; k < count && found == ~0u; ++k)
      if (name == (*this)[k].first)
        found = k;
    return found;
  }
  __forceinline void RemoveSwap(unsigned i) {
    unsigned remaining = QSize() - i - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    this->MoveItems(QBuffer(), i, QSize() - count, count, sizeof(T));
    SetSize(QSize() - 1);
  }
};

template <class T, int N> class BSTSmallArray {
public:
  unsigned flags;
  union {
    T *heap;
    char local[N * sizeof(T)];
  } storage;
  unsigned size;
  const T &operator[](unsigned i) const { return GetData()[i]; }
  const T *GetData() const {
    return (flags & 0x80000000 ? reinterpret_cast<const T *>(storage.local) : storage.heap);
  }
};

struct MovementControllerActiveSetDescription {
  struct Description {
    BSFixedString name, alternateName;
    char parameters[16];
  };

  BSTSmallArray<Description, 8> arbiters;
  BSTSmallArray<Description, 32> agents;
};

struct MovementArbiter {
  virtual void Destroy() = 0;
  virtual void Update() = 0;
  virtual const BSFixedString &GetName() = 0;
};

struct MovementAgent {
  virtual void Destroy() = 0;
  virtual const BSFixedString &GetName() = 0;
};

template <class T> struct MovementActivePtr {
  size_t packed;
  T *get() const { return reinterpret_cast<T *>(packed & ~size_t(1)); }
  bool active() const { return (packed & 1) != 0; }
};

typedef BSTTuple<unsigned, unsigned> IndexPair;
typedef BSTTuple<const char *, unsigned> NamedIndex;

class MovementControllerAI {
  char registerInterface[16];
  typedef MovementActivePtr<MovementArbiter> ActiveArbiterSmartPtr;
  typedef MovementActivePtr<MovementAgent> ActiveAgentSmartPtr;
  BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
  BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
  bool BuildDescriptionDeltas(const MovementControllerActiveSetDescription &arSetDescription,
                              BSScrapArray<unsigned> &arOutArbitersActiveNotInDescription,
                              BSScrapArray<unsigned> &arOutAgentsActiveNotInDescription,
                              BSScrapArray<IndexPair> &arOutArbitersActiveInDescription,
                              BSScrapArray<IndexPair> &arOutAgentsActiveInDescription,
                              BSScrapArray<unsigned> &arOutArbitersNotActiveNotInDescription,
                              BSScrapArray<unsigned> &arOutAgentsNotActiveNotInDescription,
                              BSScrapArray<IndexPair> &arOutArbitersNotActiveInDescription,
                              BSScrapArray<IndexPair> &arOutAgentsNotActiveInDescription);
};

// src: PC_PDB_2019 0x1424ee990
bool MovementControllerAI::BuildDescriptionDeltas(
    const MovementControllerActiveSetDescription &arSetDescription,
    BSScrapArray<unsigned> &arOutArbitersActiveNotInDescription,
    BSScrapArray<unsigned> &arOutAgentsActiveNotInDescription,
    BSScrapArray<IndexPair> &arOutArbitersActiveInDescription,
    BSScrapArray<IndexPair> &arOutAgentsActiveInDescription,
    BSScrapArray<unsigned> &arOutArbitersNotActiveNotInDescription,
    BSScrapArray<unsigned> &arOutAgentsNotActiveNotInDescription,
    BSScrapArray<IndexPair> &arOutArbitersNotActiveInDescription,
    BSScrapArray<IndexPair> &arOutAgentsNotActiveInDescription) {
  bool success = true;
  if (!(DAT_1465946c0 & 1))
    DAT_1465946c0 |= 1;

  BSScrapArray<NamedIndex> arbitersCopy(spArbitersA.size);
  for (unsigned i = 0; i < spArbitersA.size; ++i) {
    // Keep the fixed string reference until the tuple takes its pooled name.
    const BSFixedString &name = spArbitersA[i].get()->GetName();
    arbitersCopy.Add(NamedIndex(name.QString(), i));
  }

  for (unsigned i = 0; success && i < arSetDescription.arbiters.size; ++i) {
    const char *name = arSetDescription.arbiters[i].name.QString();
    unsigned found = arbitersCopy.FindName(name);
    success = found != ~0u;
    if (success) {
      const ActiveArbiterSmartPtr *items = spArbitersA.GetData();
      unsigned index = arbitersCopy[found].second;
      if (items[index].active())
        arOutArbitersActiveInDescription.Emplace(index, i);
      else
        arOutArbitersNotActiveInDescription.Emplace(index, i);
      arbitersCopy.RemoveSwap(found);
    }
  }

  if (success) {
    for (unsigned i = 0; i < arbitersCopy.QSize(); ++i) {
      if (spArbitersA[arbitersCopy[i].second].active())
        arOutArbitersActiveNotInDescription.Add(arbitersCopy[i].second);
      else
        arOutArbitersNotActiveNotInDescription.Add(arbitersCopy[i].second);
    }
  }

  BSScrapArray<NamedIndex> agentsCopy(spAgentsA.size);
  for (unsigned i = 0; i < spAgentsA.size; ++i) {
    const BSFixedString &name = spAgentsA[i].get()->GetName();
    agentsCopy.Add(NamedIndex(name.QString(), i));
  }

  for (unsigned i = 0; success && i < arSetDescription.agents.size; ++i) {
    const char *name = arSetDescription.agents[i].name.QString();
    unsigned found = agentsCopy.FindName(name);
    success = found != ~0u;
    if (success) {
      const ActiveAgentSmartPtr *items = spAgentsA.GetData();
      unsigned index = agentsCopy[found].second;
      if (items[index].active())
        arOutAgentsActiveInDescription.Emplace(index, i);
      else
        arOutAgentsNotActiveInDescription.Emplace(index, i);
      agentsCopy.RemoveSwap(found);
    }
  }

  if (success) {
    for (unsigned i = 0; i < agentsCopy.QSize(); ++i) {
      if (spAgentsA[agentsCopy[i].second].active())
        arOutAgentsActiveNotInDescription.Add(agentsCopy[i].second);
      else
        arOutAgentsNotActiveNotInDescription.Add(agentsCopy[i].second);
    }
  }

  if (success)
    success =
        arOutAgentsActiveInDescription.QSize() + arOutAgentsNotActiveInDescription.QSize() ==
            arSetDescription.agents.size &&
        arOutArbitersActiveInDescription.QSize() + arOutArbitersNotActiveInDescription.QSize() ==
            arSetDescription.arbiters.size;
  return success;
}
}   // namespace f4m_1424ee990
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
