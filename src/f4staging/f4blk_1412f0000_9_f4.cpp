// src/f4staging/f4blk_1412f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1412f9060
namespace f4m_1412f9060 {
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

    // KillTable<> placeholder (only the MagicEffectApplyFilterSet instantiation is called here).
    void FUN_1412f9d00(void (*apfnDestroy)(), bool abFree);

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
class MagicEffectApplyFilterSet;
}
} // namespace GameScript

// Placeholders: KillTable<> of the MagicEffectApplyFilterSet table (anonymous-namespace value type) and its entry functor.
extern void FUN_1413033c0();

namespace GameScript {
namespace Internal {
class MagicEffectApplyRegistrationList {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>,
                     BSTDefaultScatterTable>
      FilterMap;
  ~MagicEffectApplyRegistrationList() {
    kFilters.FUN_1412f9d00(FUN_1413033c0, true);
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

// src: PC_PDB_2019 0x1412f9060
template <>
void GetFromMapCallAndClear(
    BSTHashMap<unsigned __int64,
               BSTSmartPointer<Internal::MagicEffectApplyRegistrationList,
                               BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const unsigned __int64 &arKeyToFind,
    const std::function<void(
        const BSTSmartPointer<Internal::MagicEffectApplyRegistrationList,
                              BSTSmartPointerIntrusiveRefCount> &)> &aFunctor) {
  BSTSmartPointer<Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>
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
}   // namespace f4m_1412f9060

// @f4 0x1412f9370
namespace f4m_1412f9370 {
// twin propagate: copied from matched 0x14133b490 (byte-identical normalised body), references renamed positionally

struct RegistrationSet {
    uint32_t setState;
    uint32_t setCapacity;
    uint32_t setFree;
    uint32_t setPad;
    uint64_t setSentinel;
    uint64_t setPad2;
    void* setEntries;

    bool IsEmpty() const { return setCapacity - setFree == 0; }
};

struct RegList {
    uint32_t refCount;
    uint32_t pad04;
    uint64_t pad08;
    RegistrationSet objects;
};

struct MapEntry {
    uint64_t key;
    RegList* value;
    MapEntry* next;
};

struct RegMap {
    uint32_t state;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0c;
    MapEntry* sentinel;
    uint64_t pad18;
    MapEntry* entries;
};


struct Owner {
    uint64_t pad;
    RegMap map;
};

struct AlwaysMatchFunctor {};

struct Lambda {
    const uint64_t* pKey;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& hash, uint64_t key, uint32_t seed);
}
bool FUN_1412f4d80(void* set, void* entries, uint32_t hash, const uint64_t* key, AlwaysMatchFunctor& match);
bool FUN_1412f5250(void* map, void* entries, uint32_t hash, const uint64_t* key, const AlwaysMatchFunctor& match);
void FUN_1412f9a60(void* set, void (*handler)(), bool flag);
void FUN_1413033a0();

struct ListRef {
    RegList* ptr;
    ListRef() : ptr(0) {}
    static void Release(RegList* ptr) {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            FUN_1412f9a60(&ptr->objects, FUN_1413033a0, true);
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    }
    ~ListRef() { Release(ptr); }
    void Assign(RegList* value) {
        if (ptr != value) {
            Release(ptr);
            ptr = value;
            if (value)
                _InterlockedIncrement(reinterpret_cast<long*>(&value->refCount));
        }
    }
};

static inline bool GetFromMap(RegMap* map, const uint64_t* arKey, ListRef& out, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, *arKey, 0);
    MapEntry* found = 0;
    if (map->entries) {
        MapEntry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *arKey) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool result = (found != 0);
    if (result) {
        out.Assign(found->value);
    }
    return result;
}

static inline void RemoveObject(RegistrationSet& objects, const uint64_t& key, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, key, 0);
    AlwaysMatchFunctor match;
    FUN_1412f4d80(&objects, objects.setEntries, hash, &key, match);
}

// GameScript::GetFromMapCallAndClear, specialized for the menu event handler lambda.
// src: PC_PDB_2019 0x14133b490
void FUN_1412f9370(Owner* owner, const uint64_t* arKeyToFind, const Lambda* aFunctor)
{
    RegMap* map = &owner->map;
    ListRef list;
    uint32_t h[3];
    if (GetFromMap(map, arKeyToFind, list, h[0])) {
        bool empty = (list.ptr == 0);
        if (!empty) {
            RemoveObject(list.ptr->objects, *aFunctor->pKey, h[1]);
            empty = list.ptr->objects.IsEmpty();
        }
        if (empty) {
            BSCRC32::GenerateCRC(h[2], *arKeyToFind, 0);
            AlwaysMatchFunctor match;
            FUN_1412f5250(map, map->entries, h[2], arKeyToFind, match);
        }
    }
}
}   // namespace f4m_1412f9370

// @f4 0x1412f94e0
namespace f4m_1412f94e0 {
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

    // KillTable<> placeholder (only the RadiationDamageFilterSet instantiation is called here).
    void FUN_1412f9a60(void (*apfnDestroy)(), bool abFree);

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
class RadiationDamageFilterSet;
}
} // namespace GameScript

// Placeholders: KillTable<> of the RadiationDamageFilterSet table (anonymous-namespace value type) and its entry functor.
extern void FUN_1413033a0();

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<RadiationDamageFilterSet>,
                     BSTDefaultScatterTable>
      FilterMap;
  ~RadiationDamageRegistrationList() {
    kFilters.FUN_1412f9a60(FUN_1413033a0, true);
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

// src: PC_PDB_2019 0x1412f94e0
template <>
void GetFromMapCallAndClear(
    BSTHashMap<unsigned __int64,
               BSTSmartPointer<Internal::RadiationDamageRegistrationList,
                               BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const unsigned __int64 &arKeyToFind,
    const std::function<void(
        const BSTSmartPointer<Internal::RadiationDamageRegistrationList,
                              BSTSmartPointerIntrusiveRefCount> &)> &aFunctor) {
  BSTSmartPointer<Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount>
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
}   // namespace f4m_1412f94e0

// @f4 0x1412f96a0
namespace f4m_1412f96a0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize) throw();
}

void FUN_1412f9b80(void* apTable, void (*apFunctor)(), bool abFreeMemory) throw();
void FUN_1413033b0() throw();

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            _InterlockedIncrement(&apObject->uiRefCount);
        }
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
        {
            apObject->~T();
            MemoryManager::Instance().Deallocate(apObject, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    ~BSTSmartPointer()
    {
        RefCount<T>::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pObject != arOther.pObject)
        {
            T* pOld = pObject;
            T* pNew = arOther.pObject;
            RefCount<T>::Acquire(pNew);
            pObject = pNew;
            RefCount<T>::Release(pOld);
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace GameScript
{
namespace Internal
{

class HitRegistrationList
{
public:
    ~HitRegistrationList()
    {
        FUN_1412f9b80(kRegistrations, &FUN_1413033b0, true);
    }

    volatile long uiRefCount;
    uint32_t uiReserved;
    void* pOwnerOrLock;
    uint8_t kRegistrations[0x30];
};

}
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount) throw();
    void Deallocate(Entry* apEntries) throw();
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

struct HandleChangeVisitor
{
    uint64_t uiOldHandle;
    uint64_t uiNewHandle;
};

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> RegListPtr;

typedef BSTScatterTableTraits<
    unsigned __int64,
    RegListPtr,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> >,
    8>
    RegListTableTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries) throw();

    const entry_type* FindEntry(const entry_type* apEntries, unsigned int auiHash, key_type aKey) const
    {
        const entry_type* pFound = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                }
                while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    bool GetAt(key_type aKey, mapped_type& arOut) const
    {
        unsigned int uiHash = hash_policy()(aKey);
        const entry_type* pFound = BSTScatterTableKernel<Traits>::FindEntry(kAllocator.pEntries, uiHash, aKey);
        bool bFound = (pFound != 0);
        if (bFound)
        {
            arOut = pFound->value;
        }
        return bFound;
    }

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

typedef BSTScatterTableBase<RegListTableTraits> RegListTableBase;
typedef BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> RegListEntry;

void UpdateSingleEntry(RegListPtr& arList, uint64_t aOldHandle, uint64_t aNewHandle);
void NotifyHandleChanged(RegListTableBase* apTable, uint64_t aKey, uint64_t aOldHandle, uint64_t aNewHandle);

void FUN_1412f7960(RegListTableBase* apTable, HandleChangeVisitor* apVisitor)
{
    RegListEntry* pEntries = apTable->kAllocator.pEntries;
    if (!pEntries)
        return;

    uint32_t uiCount = apTable->uiSize;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        if (pEntries[i].pNext != 0)
        {
            UpdateSingleEntry(pEntries[i].value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiOldHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiNewHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiNewHandle, apVisitor->uiOldHandle);
            for (RegListEntry* pChain = pEntries[i].pNext; pChain && pChain != apTable->pSentinel; pChain = pChain->pNext)
            {
                UpdateSingleEntry(pChain->value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
                if (pChain->key == apVisitor->uiOldHandle)
                    NotifyHandleChanged(apTable, pChain->key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            }
        }
    }
}

bool FUN_1412f5070(RegListTableBase* apTable, RegListEntry* apEntries, unsigned int auiHash, const unsigned __int64* apKey, RegListTableBase::NoOpPreviousValueFunctor* apFunctor)
{
    if (!apEntries)
        return false;

    RegListEntry* pBucket = &apEntries[auiHash & (apTable->uiSize - 1)];
    if (!pBucket->pNext)
        return false;

    RegListEntry* pPrev = 0;
    for (RegListEntry* pCur = pBucket; pCur && pCur != apTable->pSentinel; pPrev = pCur, pCur = pCur->pNext)
    {
        if (pCur->key == *apKey)
        {
            (*apFunctor)(pCur->value);
            pCur->value = RegListPtr();
            if (pPrev)
            {
                pPrev->pNext = pCur->pNext;
                pCur->pNext = 0;
            }
            else if (pCur->pNext != apTable->pSentinel)
            {
                RegListEntry* pNext = pCur->pNext;
                memcpy_s(pCur, sizeof(RegListEntry), pNext, sizeof(RegListEntry));
                pNext->pNext = 0;
            }
            else
            {
                pCur->pNext = 0;
            }
            ++apTable->uiFreeCount;
            return true;
        }
    }
    return false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable;

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    virtual ~BSTHashMap();
    RegListTableBase kTable;
};

namespace GameScript
{

// src: PC_PDB_2019 0x1412f96a0
template <class T>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, T, BSTDefaultScatterTable>& aMapToAdjust);

template <>
void HandleChangedMap<RegListPtr>(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, RegListPtr, BSTDefaultScatterTable>& aMapToAdjust)
{
    RegListTableBase& rTable = aMapToAdjust.kTable;
    HandleChangeVisitor kVisitor = { aOldHandle, aNewHandle };
    FUN_1412f7960(&rTable, &kVisitor);

    RegListPtr splistToMove;
    if (rTable.GetAt(aOldHandle, splistToMove))
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<unsigned __int64>()(aOldHandle);
        RegListTableBase::NoOpPreviousValueFunctor kRemoveFunctor;
        FUN_1412f5070(&rTable, rTable.kAllocator.pEntries, uiHash, &aOldHandle, &kRemoveFunctor);
        if (splistToMove)
        {
            rTable.SetAt(aNewHandle, splistToMove);
        }
    }
}


}
}   // namespace f4m_1412f96a0

// @f4 0x1412f9850
namespace f4m_1412f9850 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize);
}

void FUN_1412f9d00(void* apTable, void (*apFunctor)(), bool abFreeMemory);
void FUN_1413033c0();

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            _InterlockedIncrement(&apObject->uiRefCount);
        }
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
        {
            apObject->~T();
            MemoryManager::Instance().Deallocate(apObject, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    ~BSTSmartPointer()
    {
        RefCount<T>::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pObject != arOther.pObject)
        {
            T* pOld = pObject;
            T* pNew = arOther.pObject;
            RefCount<T>::Acquire(pNew);
            pObject = pNew;
            RefCount<T>::Release(pOld);
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace GameScript
{
namespace Internal
{

class MagicEffectApplyRegistrationList
{
public:
    ~MagicEffectApplyRegistrationList()
    {
        FUN_1412f9d00(kRegistrations, &FUN_1413033c0, true);
    }

    volatile long uiRefCount;
    uint32_t uiReserved;
    void* pOwnerOrLock;
    uint8_t kRegistrations[0x30];
};

}
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount);
    void Deallocate(Entry* apEntries);
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

struct HandleChangeVisitor
{
    uint64_t uiOldHandle;
    uint64_t uiNewHandle;
};

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> RegListPtr;

typedef BSTScatterTableTraits<
    unsigned __int64,
    RegListPtr,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> >,
    8>
    RegListTableTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries);

    const entry_type* FindEntry(const entry_type* apEntries, unsigned int auiHash, key_type aKey) const
    {
        const entry_type* pFound = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                }
                while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    bool GetAt(key_type aKey, mapped_type& arOut) const
    {
        unsigned int uiHash = hash_policy()(aKey);
        const entry_type* pFound = BSTScatterTableKernel<Traits>::FindEntry(kAllocator.pEntries, uiHash, aKey);
        bool bFound = (pFound != 0);
        if (bFound)
        {
            arOut = pFound->value;
        }
        return bFound;
    }

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

typedef BSTScatterTableBase<RegListTableTraits> RegListTableBase;
typedef BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> RegListEntry;

void UpdateSingleEntry(RegListPtr& arList, uint64_t aOldHandle, uint64_t aNewHandle);
void NotifyHandleChanged(RegListTableBase* apTable, uint64_t aKey, uint64_t aOldHandle, uint64_t aNewHandle);

void FUN_1412f7760(RegListTableBase* apTable, HandleChangeVisitor* apVisitor)
{
    RegListEntry* pEntries = apTable->kAllocator.pEntries;
    if (!pEntries)
        return;

    uint32_t uiCount = apTable->uiSize;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        if (pEntries[i].pNext != 0)
        {
            UpdateSingleEntry(pEntries[i].value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiOldHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiNewHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiNewHandle, apVisitor->uiOldHandle);
            for (RegListEntry* pChain = pEntries[i].pNext; pChain && pChain != apTable->pSentinel; pChain = pChain->pNext)
            {
                UpdateSingleEntry(pChain->value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
                if (pChain->key == apVisitor->uiOldHandle)
                    NotifyHandleChanged(apTable, pChain->key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            }
        }
    }
}

bool FUN_1412f5160(RegListTableBase* apTable, RegListEntry* apEntries, unsigned int auiHash, const unsigned __int64* apKey, RegListTableBase::NoOpPreviousValueFunctor* apFunctor)
{
    if (!apEntries)
        return false;

    RegListEntry* pBucket = &apEntries[auiHash & (apTable->uiSize - 1)];
    if (!pBucket->pNext)
        return false;

    RegListEntry* pPrev = 0;
    for (RegListEntry* pCur = pBucket; pCur && pCur != apTable->pSentinel; pPrev = pCur, pCur = pCur->pNext)
    {
        if (pCur->key == *apKey)
        {
            (*apFunctor)(pCur->value);
            pCur->value = RegListPtr();
            if (pPrev)
            {
                pPrev->pNext = pCur->pNext;
                pCur->pNext = 0;
            }
            else if (pCur->pNext != apTable->pSentinel)
            {
                RegListEntry* pNext = pCur->pNext;
                memcpy_s(pCur, sizeof(RegListEntry), pNext, sizeof(RegListEntry));
                pNext->pNext = 0;
            }
            else
            {
                pCur->pNext = 0;
            }
            ++apTable->uiFreeCount;
            return true;
        }
    }
    return false;
}

template <class Key, class Value>
class BSTDefaultScatterTable;

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    virtual ~BSTHashMap();
    RegListTableBase kTable;
};

namespace GameScript
{

// src: PC_PDB_2019 0x1412f9850
template <class T>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, T, BSTDefaultScatterTable>& aMapToAdjust)
{
    RegListTableBase& rTable = aMapToAdjust.kTable;
    HandleChangeVisitor kVisitor = { aOldHandle, aNewHandle };
    FUN_1412f7760(&rTable, &kVisitor);

    T splistToMove;
    if (rTable.GetAt(aOldHandle, splistToMove))
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<unsigned __int64>()(aOldHandle);
        RegListTableBase::NoOpPreviousValueFunctor kRemoveFunctor;
        FUN_1412f5160(&rTable, rTable.kAllocator.pEntries, uiHash, &aOldHandle, &kRemoveFunctor);
        if (splistToMove)
        {
            rTable.SetAt(aNewHandle, splistToMove);
        }
    }
}

template void HandleChangedMap<RegListPtr>(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, RegListPtr, BSTDefaultScatterTable>& aMapToAdjust);

}
}   // namespace f4m_1412f9850
