// src/f4staging/f4blk_140cc0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140cc90e0
namespace f4m_140cc90e0 {
// src: PC_PDB_2019 0x140cc90e0

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage {
        K key;
        V value;
    };
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor {
        bool operator()(const entry_type&) {
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor);
};

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->key == arKey && arFunctor(*pEntry)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pTerminator) {
                        if (pPrev) {
                            pPrev->pNext = pTerminator;
                        }
                        pEntry->pNext = 0;
                    } else {
                        pEntry->pNext = 0;
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

typedef BSTScatterTableTraits<
    float,
    int,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<float>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> >,
    8
> RadioTraits;

template bool BSTScatterTableKernel<RadioTraits>::ConditionalRemoveAt<
    BSTScatterTableKernel<RadioTraits>::AlwaysMatchFunctor
>(
    BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    float const&,
    BSTScatterTableKernel<RadioTraits>::AlwaysMatchFunctor&
);
}   // namespace f4m_140cc90e0

// @f4 0x140cc9e10
namespace f4m_140cc9e10 {
// RadioManager (RadioManager.cpp): re-tune every enabled receiver that is tuned to a frequency to the best
// transmitter left. Map, entry and iterator layouts follow the matched siblings submitted/0x140cc10d0 and
// lost/0x140cc4c30; the caller (0x140cc10d0) passes the receiver map's storage and a visitor holding the old
// frequency.
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class K, class T> struct RadioMap {
  struct Entry {
    K key;
    T value;
    Entry *next;
  };
  struct Iterator {
    Entry *pCurrent;
    Entry *pEnd;
    bool Ready() const { return pCurrent >= pEnd || pCurrent->next != 0; }
    void Skip() {
      while (!Ready())
        ++pCurrent;
    }
    Iterator() {}
    Iterator &operator++() {
      do
        ++pCurrent;
      while (pCurrent < pEnd && !pCurrent->next);
      return *this;
    }
    bool operator!=(const Iterator &arOther) const { return pCurrent != arOther.pCurrent; }
  };
  struct Storage {
    unsigned int uiPad, uiCapacity, uiFree, uiGood;
    Entry *pSentinel;
    void *pAllocator;
    Entry *pEntries;
    Iterator begin() const {
      Entry *pFirst = pEntries;
      Iterator it;
      it.pCurrent = 0;
      it.pEnd = 0;
      if (pFirst) {
        it.pCurrent = pFirst;
        it.pEnd = pFirst + uiCapacity;
        it.Skip();
      }
      return it;
    }
    Iterator end() const {
      Iterator it;
      if (pEntries) {
        it.pCurrent = pEntries + uiCapacity;
        it.pEnd = it.pCurrent;
      } else {
        it.pCurrent = 0;
        it.pEnd = 0;
      }
      return it;
    }
  };
  void *pPolicy;
  Storage storage;
};

struct TransmitterData;
struct ReceiverData {
  char unk00[0x48];
  float fTunedFreq;
  float fRequestedFreq;
  char unk50[0xc];
  bool bEnabled;
};
struct FrequencyVisitor {
  const float &frequency;
};
// The transmitter lambda's captures, in capture order.
struct BestTransmitterClosure {
  ReceiverData *preceiver;
  float &fbestDiff;
  float &fbestFreq;
};

typedef RadioMap<ObjectRefHandle, ReceiverData *> ReceiverMap;
typedef RadioMap<ObjectRefHandle, TransmitterData *> TransmitterMap;
extern TransmitterMap DAT_1437895d0;
// <lambda_a8e809a9ecab1717c29c694da8329b76>::operator()
extern BSContainer::ForEachResult FUN_140cc6e50(const BestTransmitterClosure *self, const ObjectRefHandle &ahTransRef,
                                                TransmitterData *apTransData);
// `anonymous namespace'::ReceiverData::SetTunedFreq
extern void FUN_140cc38c0(ReceiverData *self, float afFreq);

// The transmitter map's ForEach with the lambda above, inlined at its one call.
static inline void ForEachTransmitter(const BestTransmitterClosure &arClosure) {
  TransmitterMap::Iterator it = DAT_1437895d0.storage.begin();
  TransmitterMap::Iterator itEnd = DAT_1437895d0.storage.end();
  BSContainer::ForEachResult eresult = BSContainer::kContinue;
  for (; it != itEnd && eresult == BSContainer::kContinue; ++it) {
    ObjectRefHandle htransRef = it.pCurrent->key;
    eresult = FUN_140cc6e50(&arClosure, htransRef, it.pCurrent->value);
  }
}

void FUN_140cc9e10(const ReceiverMap::Storage *apReceivers, const FrequencyVisitor &arVisitor) {
  ReceiverMap::Iterator it = apReceivers->begin();
  ReceiverMap::Iterator itEnd = apReceivers->end();
  for (; it != itEnd; ++it) {
    ReceiverData *preceiver = it.pCurrent->value;
    if (preceiver->bEnabled && preceiver->fTunedFreq == arVisitor.frequency) {
      float fbestFreq = 0.0f;
      float fbestDiff = 3.402823466e+38f;
      BestTransmitterClosure closure = {preceiver, fbestDiff, fbestFreq};
      ForEachTransmitter(closure);
      FUN_140cc38c0(preceiver, fbestFreq);
    }
  }
}
}   // namespace f4m_140cc9e10
