// src/f4staging/f4blk_1412f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x1412f8b50
namespace f4m_1412f8b50 {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int uiHash, const key_type& kKey, F& rFunctor);

    // KillTable<> placeholder (only the HitFilterSet instantiation is called here).
    void FUN_1412f9b80(void (*apfnDestroy)(), bool abFree);

    bool RemoveAt(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        AlwaysMatchFunctor kMatch;
        return ConditionalRemoveAt(this->pEntries, uiHash, kKey, kMatch);
    }
};

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      Release(pObject);
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.pObject != pObject) {
      T *pOld = pObject;
      T *pNew = rhs.pObject;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pObject = pNew;
      if (pOld)
        Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  bool operator!() const { return pObject == 0; }
  T *pObject;

private:
  static T *Acquire(T *apObject) {
    if (apObject)
      _InterlockedIncrement(reinterpret_cast<long *>(&apObject->uiRefCount));
    return apObject;
  }
  static __forceinline void Release(T *apObject) {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&apObject->uiRefCount)) == 0) {
      apObject->~T();
      MemoryManager::GetSingleton().Deallocate(apObject, false);
    }
  }
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace {
class HitFilterSet;
}
} // namespace GameScript

// Placeholders: KillTable<> of the HitFilterSet table (anonymous-namespace value type) and its entry functor.
extern void FUN_1413033b0();

namespace GameScript {
namespace Internal {
class HitRegistrationList {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>,
                     BSTDefaultScatterTable>
      FilterMap;
  ~HitRegistrationList() {
    kFilters.FUN_1412f9b80(FUN_1413033b0, true);
  }
  bool QEmpty() const { return kFilters.QSize() == 0; }
  unsigned int uiRefCount;
  FilterMap kFilters;
};
} // namespace Internal

template <class K, class T, class F>
void GetFromMapCallAndClear(
    BSTHashMap<K, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const K &arKeyToFind, const F &aFunctor);

// src: PC_PDB_2019 0x1412f8b50
template <>
void GetFromMapCallAndClear(
    BSTHashMap<unsigned __int64,
               BSTSmartPointer<Internal::HitRegistrationList,
                               BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const unsigned __int64 &arKeyToFind,
    const std::function<void(
        const BSTSmartPointer<Internal::HitRegistrationList,
                              BSTSmartPointerIntrusiveRefCount> &)> &aFunctor) {
  BSTSmartPointer<Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>
      pvalue;
  if (arMap.GetValue(arKeyToFind, pvalue)) {
    bool bRemove = !pvalue;
    if (!bRemove) {
      aFunctor(pvalue);
      bRemove = pvalue->QEmpty();
    }
    if (bRemove)
      arMap.RemoveAt(arKeyToFind);
  }
}
} // namespace GameScript
}   // namespace f4m_1412f8b50
