// src/f4staging/f4blk_1410a0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410a92f0
namespace f4m_1410a92f0 {
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  volatile unsigned int uiWriterThread;
  volatile unsigned int uiLockValue;
};
// BSAutoReadLock: scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock, 8 bytes: pLock)
class BSAutoReadLock {
public:
  explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
};
class CombatThreat;

namespace BSPathingAvoidNode {
enum AVOID_NODE_TYPE { kThreat = 4 };
}
class BSPathingRequest {
public:
  void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE aeType);
};
class CombatPathingRequest : public BSPathingRequest {};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class Key, class Value> struct BSTScatterTableEntry {
  Key kKey;
  Value kValue;
  BSTScatterTableEntry *pNext;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<Key, Value> entry_type;
  class const_iterator {
  public:
    const_iterator(entry_type *apData, unsigned int auiCapacity) : pEntry(0), pEnd(0) {
      if (apData) {
        pEntry = apData;
        pEnd = apData + auiCapacity;
        while (!Done())
          ++pEntry;
      }
    }
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    const_iterator &operator++() {
      do {
        ++pEntry;
      } while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const const_iterator &rhs) const { return pEntry != rhs.pEntry; }
    // The end position.
    const_iterator(entry_type *apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    entry_type *pEntry;
    entry_type *pEnd;
  };
  template <class F> __forceinline void ForEach(F &arFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
      eResult = arFunctor(it.pEntry->kKey, it.pEntry->kValue);
  }
  const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
  const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
  unsigned int QSize() const { return uiCapacity - uiFree; }

  unsigned int uiPad00;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  entry_type *pSentinel;
  unsigned __int64 uiAllocatorPad;
  entry_type *pEntries;
};
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTable<Key, Value> {};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
struct BSTSingletonSDMBase {};
template <class T, template <class> class Policy>
struct BSTSingletonSDM : public Policy<T>, public BSTSingletonSDMBase {};

class AITimeStamp {
public:
  float fTime;
};

class CombatThreatMap : public BSTSingletonSDM<CombatThreatMap, BSTSingletonSDMOpStaticBuffer> {
public:
  // The SetupPathingRequest lambda (captures the request by reference); its call operator is out of line.
  struct AddAvoidNodeFunctor {
    BSContainer::ForEachResult FUN_1410a9df0(unsigned int auiThreatID, NiPointer<CombatThreat> &arspThreat) const;
    BSContainer::ForEachResult operator()(unsigned int auiThreatID, NiPointer<CombatThreat> &arspThreat) const {
      return FUN_1410a9df0(auiThreatID, arspThreat);
    }
    CombatPathingRequest **ppRequest;
  };

  void SetupPathingRequest(CombatPathingRequest *apRequest) const;

  BSTHashMap<unsigned int, NiPointer<CombatThreat> > ThreatMap;
  mutable BSReadWriteLock Lock;
  AITimeStamp fLastThreatAddedTimeStamp;
};

// src: PC_PDB_2019 0x1410a92f0
void CombatThreatMap::SetupPathingRequest(CombatPathingRequest *apRequest) const {
  apRequest->RemoveAvoidNodes(BSPathingAvoidNode::kThreat);
  if (ThreatMap.QSize()) {
    AddAvoidNodeFunctor kFunctor = {&apRequest};
    BSAutoReadLock kLock(Lock);
    ThreatMap.ForEach(kFunctor);
  }
}
}   // namespace f4m_1410a92f0
