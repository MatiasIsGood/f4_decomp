// src/f4staging/f4blk_1412c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1412ca160
namespace f4m_1412ca160 {
// src: PC_PDB_2019 0x1412ca160

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    void* FUN_1412d1420(void* apObj, unsigned int auiFlags);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t aulData, unsigned int auiSeed);
}

class BSAnimationGraphEvent;

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static __forceinline void Acquire(T* apObj) {
        _InterlockedIncrement(&apObj->uiRefCount);
    }
    static __forceinline void Release(T* apObj) {
        if (_InterlockedDecrement(&apObj->uiRefCount) == 0) {
            FUN_1412d1420(apObj, 1);
        }
    }
};

template<class T, template<class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    __forceinline BSTSmartPointer() : pPtr(0) {}

    __forceinline BSTSmartPointer(T* apObj) : pPtr(apObj) {
        if (pPtr) {
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }

    __forceinline ~BSTSmartPointer() {
        if (pPtr) {
            RefCountPolicy<T>::Release(pPtr);
        }
    }

    __forceinline void SetPtr(T* apNew) {
        if (pPtr != apNew) {
            if (pPtr) {
                RefCountPolicy<T>::Release(pPtr);
            }
            if (apNew) {
                RefCountPolicy<T>::Acquire(apNew);
            }
            pPtr = apNew;
        }
    }

    __forceinline BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (pPtr) {
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }
    __forceinline void Swap(BSTSmartPointer& arOther) {
        T* pTmp = pPtr;
        pPtr = arOther.pPtr;
        arOther.pPtr = pTmp;
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        if (pPtr != arOther.pPtr) {
            BSTSmartPointer tmp(arOther);
            Swap(tmp);
        }
        return *this;
    }

    __forceinline BSTSmartPointer& operator=(T* apNew) {
        SetPtr(apNew);
        return *this;
    }

    __forceinline operator bool() const {
        return pPtr != 0;
    }

    __forceinline T* operator->() const {
        return pPtr;
    }
};

struct MemoryContextTracker_1412ca160 {
    uint32_t uiPrevContext;
    __forceinline MemoryContextTracker_1412ca160(uint32_t auiContext) : uiPrevContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = auiContext;
    }
    __forceinline ~MemoryContextTracker_1412ca160() {
        DAT_146a8c9c0 = uiPrevContext;
    }
};

struct BSTScatterTableDefaultKVStorage {};

template<class Key>
struct BSTScatterTableDefaultHashPolicy {};

template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template<class Entry>
struct BSTScatterTableHeapAllocator {};

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {};

template<class Traits>
struct BSTScatterTableKernel;

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> > {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    Entry* pSentinel;

    struct NoOpPreviousValueFunctor {};

    template<class Functor>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue, Functor& aFunctor) {
        if (!apEntries || uiFreeCount == 0) {
            return false;
        }
        Entry* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0) {
            pBucket->key = aKey;
            pBucket->value = aValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }
        Entry* pCur = pBucket;
        do {
            if (pCur->key.pData == aKey.pData) {
                (void)aFunctor;
                pCur->value = aValue;
                return true;
            }
            pCur = pCur->pNext;
        } while (pCur && pCur != pSentinel);

        Entry* pFree = 0;
        for (uint32_t i = 0; i < uiSize; ++i) {
            uint32_t idx = (uiFreeOffset + i) & (uiSize - 1);
            if (apEntries[idx].pNext == 0) {
                pFree = &apEntries[idx];
                uiFreeOffset = (idx + 1) & (uiSize - 1);
                break;
            }
        }
        if (!pFree) {
            return false;
        }
        pFree->key = aKey;
        pFree->value = aValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
        --uiFreeCount;
        return true;
    }
};

template<class Traits>
struct BSTScatterTableBase;

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> >
    : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> > {
    typedef BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> Traits;
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;

    uint64_t uiPad18;
    Entry* pEntries;

private:
    void Rehash();

public:
    __forceinline Entry* FindEntry(const Key& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
        Entry* pResult = 0;
        Entry* pTable = pEntries;
        if (pTable) {
            Entry* pEntry = &pTable[uiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key.pData == aKey.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(const Key& aKey, Value& arOut) const {
        Entry* pEntry = FindEntry(aKey);
        bool bFound = (pEntry != 0);
        if (bFound) {
            arOut = pEntry->value;
        }
        return bFound;
    }

    __forceinline void Insert(const Key& aKey, const Value& aValue) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
        unsigned int h = uiHash;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(pEntries, h, aKey, aValue, functor)) {
            Rehash();
        }
    }
};

namespace GameScript {
namespace Internal {

class LatentAnimationCallback : public BSIntrusiveRefCounted {};

class CallbackList : public BSIntrusiveRefCounted {
public:
    uint8_t pad04[0x54];

    CallbackList(unsigned int auiFormID, const BSFixedString& asEventName);
    void AddLatent(const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>& apCallback);
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
    8
> CallbackTableTraits;

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    unsigned int uiFormID;
    uint64_t uiPad10;
    BSTScatterTableBase<CallbackTableTraits> kCallbackList;

    void AddLatent(const BSFixedString& asEventName, const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>& apCallback);
};

// src: PC_PDB_2019 0x1412ca160
void AnimationCallbacks::AddLatent(
    const BSFixedString& asEventName,
    const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>& apCallback)
{
    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount> klist;
    BSTScatterTableBase<CallbackTableTraits>* pMap = &kCallbackList;
    if (!pMap->GetAt(asEventName, klist) || !klist) {
        MemoryContextTracker_1412ca160 tracker(0x12);
        CallbackList* pMem = static_cast<CallbackList*>(MemoryManager::Instance().Allocate(sizeof(CallbackList), 0, false));
        CallbackList* pNew = pMem ? new (pMem) CallbackList(uiFormID, asEventName) : 0;
        klist = pNew;
        pMap->Insert(asEventName, klist);
    }
    klist->AddLatent(apCallback);
}

} // namespace Internal
} // namespace GameScript
}   // namespace f4m_1412ca160

// @f4 0x1412ca360
namespace f4m_1412ca360 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    void* FUN_1412d1420(void* apObj, unsigned int auiFlags);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t aulData, unsigned int auiSeed);
}

class BSAnimationGraphEvent;

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static __forceinline void Acquire(T* apObj) {
        _InterlockedIncrement(&apObj->uiRefCount);
    }
    static __forceinline void Release(T* apObj) {
        if (_InterlockedDecrement(&apObj->uiRefCount) == 0) {
            FUN_1412d1420(apObj, 1);
        }
    }
};

template<class T, template<class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    __forceinline BSTSmartPointer() : pPtr(0) {}

    __forceinline BSTSmartPointer(T* apObj) : pPtr(apObj) {
        if (pPtr) {
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }

    __forceinline ~BSTSmartPointer() {
        if (pPtr) {
            RefCountPolicy<T>::Release(pPtr);
        }
    }

    __forceinline void SetPtr(T* apNew) {
        if (pPtr != apNew) {
            if (pPtr) {
                RefCountPolicy<T>::Release(pPtr);
            }
            if (apNew) {
                RefCountPolicy<T>::Acquire(apNew);
            }
            pPtr = apNew;
        }
    }

    __forceinline BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (pPtr) {
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }
    __forceinline void Swap(BSTSmartPointer& arOther) {
        T* pTmp = pPtr;
        pPtr = arOther.pPtr;
        arOther.pPtr = pTmp;
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        if (pPtr != arOther.pPtr) {
            BSTSmartPointer tmp(arOther);
            Swap(tmp);
        }
        return *this;
    }

    __forceinline BSTSmartPointer& operator=(T* apNew) {
        SetPtr(apNew);
        return *this;
    }

    __forceinline operator bool() const {
        return pPtr != 0;
    }

    __forceinline T* operator->() const {
        return pPtr;
    }
};

struct MemoryContextTracker_1412ca360 {
    uint32_t uiPrevContext;
    __forceinline MemoryContextTracker_1412ca360(uint32_t auiContext) : uiPrevContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = auiContext;
    }
    __forceinline ~MemoryContextTracker_1412ca360() {
        DAT_146a8c9c0 = uiPrevContext;
    }
};

struct BSTScatterTableDefaultKVStorage {};

template<class Key>
struct BSTScatterTableDefaultHashPolicy {};

template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template<class Entry>
struct BSTScatterTableHeapAllocator {};

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {};

template<class Traits>
struct BSTScatterTableKernel;

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> > {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    Entry* pSentinel;

    struct NoOpPreviousValueFunctor {};

    template<class Functor>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue, Functor& aFunctor) {
        if (!apEntries || uiFreeCount == 0) {
            return false;
        }
        Entry* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0) {
            pBucket->key = aKey;
            pBucket->value = aValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }
        Entry* pCur = pBucket;
        do {
            if (pCur->key.pData == aKey.pData) {
                (void)aFunctor;
                pCur->value = aValue;
                return true;
            }
            pCur = pCur->pNext;
        } while (pCur && pCur != pSentinel);

        Entry* pFree = 0;
        for (uint32_t i = 0; i < uiSize; ++i) {
            uint32_t idx = (uiFreeOffset + i) & (uiSize - 1);
            if (apEntries[idx].pNext == 0) {
                pFree = &apEntries[idx];
                uiFreeOffset = (idx + 1) & (uiSize - 1);
                break;
            }
        }
        if (!pFree) {
            return false;
        }
        pFree->key = aKey;
        pFree->value = aValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
        --uiFreeCount;
        return true;
    }
};

template<class Traits>
struct BSTScatterTableBase;

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> >
    : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> > {
    typedef BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> Traits;
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;

    uint64_t uiPad18;
    Entry* pEntries;

private:
    void Rehash();

public:
    __forceinline Entry* FindEntry(const Key& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
        Entry* pResult = 0;
        Entry* pTable = pEntries;
        if (pTable) {
            Entry* pEntry = &pTable[uiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key.pData == aKey.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(const Key& aKey, Value& arOut) const {
        Entry* pEntry = FindEntry(aKey);
        bool bFound = (pEntry != 0);
        if (bFound) {
            arOut = pEntry->value;
        }
        return bFound;
    }

    __forceinline void Insert(const Key& aKey, const Value& aValue) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
        unsigned int h = uiHash;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(pEntries, h, aKey, aValue, functor)) {
            Rehash();
        }
    }
};

namespace BSScript {
class Object : public BSIntrusiveRefCounted {};
}

namespace GameScript {
namespace Internal {

// A ref-counted list of the script callbacks registered for one animation event.
class CallbackList : public BSIntrusiveRefCounted {
public:
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;

    CallbackList(unsigned int auiFormID, const BSFixedString& asEventName);
    void AddEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apCallback);
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
    8
> CallbackTableTraits;

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    unsigned int uiFormID;
    uint64_t uiPad10;
    BSTScatterTableBase<CallbackTableTraits> kCallbackList;

    void AddEvent(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);
};

// src: PC_PDB_2019 0x1412ca360
void AnimationCallbacks::AddEvent(
    const BSFixedString& asEventName,
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj)
{
    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount> klist;
    BSTScatterTableBase<CallbackTableTraits>* pMap = &kCallbackList;
    if (!pMap->GetAt(asEventName, klist) || !klist) {
        MemoryContextTracker_1412ca360 tracker(0x12);
        CallbackList* pMem = static_cast<CallbackList*>(MemoryManager::Instance().Allocate(sizeof(CallbackList), 0, false));
        CallbackList* pNew = pMem ? new (pMem) CallbackList(uiFormID, asEventName) : 0;
        klist = pNew;
        pMap->Insert(asEventName, klist);
    }
    klist->AddEvent(apTargetObj);
}

} // namespace Internal
} // namespace GameScript
}   // namespace f4m_1412ca360

// @f4 0x1412ca700
namespace f4m_1412ca700 {
class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
void FUN_141b41ed0(BSFixedString *, const BSFixedString &);
void FUN_141b10830(unsigned *, size_t, unsigned);
extern BSFixedString DAT_1458d5030;
extern __declspec(thread) unsigned DAT_146a8c9c0;

namespace GameScript {
namespace Internal {
struct CallbackList {
  long refCount;
  unsigned uiSenderFormID;
  BSFixedString sEventName;
  void *latentStorage;
  unsigned latentCapacity, latentAllocator;
  unsigned latentCount, latentState;
  void *eventPolicy;
  unsigned eventFlags, eventCapacity, eventFree;
  unsigned EventCount() const { return eventCapacity - eventFree; }
};
void FUN_1412d1420(CallbackList *, unsigned);
void FUN_1412c9510(CallbackList *);
void FUN_1412c93a0(CallbackList *);

struct CallbackPointer {
  CallbackList *value;
  CallbackPointer() : value(0) {}
  static void Release(CallbackList *list) {
    if (list && !_InterlockedDecrement(&list->refCount))
      FUN_1412d1420(list, 1);
  }
  ~CallbackPointer() { Release(value); }
  void Set(CallbackList *list) {
    if (list != value) {
      CallbackList *old = value;
      if (list)
        _InterlockedIncrement(&list->refCount);
      value = list;
      Release(old);
    }
  }
};
struct CallbackMap {
  struct Entry {
    BSFixedString key;
    CallbackPointer value;
    Entry *next;
    ~Entry() { next = 0; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(const BSFixedString &name) {
    unsigned hash;
    FUN_141b10830(&hash, reinterpret_cast<size_t>(name.data), 0);
    return hash;
  }
  Entry *End() const { return entries ? entries + capacity : 0; }
  static bool Empty(Entry *it, Entry *limit) { return it < limit && !it->next; }
  static Entry *Seek(Entry *it, Entry *end) {
    while (Empty(it, end))
      ++it;
    return it;
  }

  struct Iterator {
    Entry *current;
    Entry *limit;
    Iterator() : current(0), limit(0) {}
    Iterator(const CallbackMap &map) : current(0), limit(0) {
      if (map.entries) {
        limit = map.entries + map.capacity;
        current = Seek(map.entries, limit);
      }
    }
  };
};
void FUN_1412d33f0(CallbackMap *, const BSFixedString &);
struct AnimationCallbacks {
  void *sink;
  long refCount;
  unsigned uiFormID;
  CallbackMap kCallbackList;
  void ReceivedEvent(const BSFixedString &asName);
};
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x1412ca700
void AnimationCallbacks::ReceivedEvent(const BSFixedString &asName) {
  if (asName.data == DAT_1458d5030.data) {
    CallbackMap::Iterator first(kCallbackList);
    CallbackMap::Iterator iter;
    iter.current = first.current;
    iter.limit = first.limit;
    CallbackPointer kcurrItem;
    MemoryContext context;
    while (iter.current != kCallbackList.End()) {
      if (iter.current) {
        CallbackList *list = iter.current->value.value;
        if (list != kcurrItem.value) {
          CallbackList *old = kcurrItem.value;
          kcurrItem.value = list;
          if (kcurrItem.value)
            _InterlockedIncrement(&kcurrItem.value->refCount);
          CallbackPointer::Release(old);
        }
      }
      if (kcurrItem.value)
        FUN_1412c9510(kcurrItem.value);
      CallbackMap::Entry *&slot = iter.current;
      CallbackMap::Entry *following = slot;
      if (slot) {
        CallbackMap::Entry *next = slot->next;
        if (next) {
          CallbackMap::Entry *removed;
          if (next == kCallbackList.sentinel) {
            CallbackMap::Entry *chain =
                kCallbackList.entries +
                (CallbackMap::Hash(slot->key) & (kCallbackList.capacity - 1));
            if (chain != slot) {
              while (chain->next != slot)
                chain = chain->next;
              chain->next = kCallbackList.sentinel;
            }
            removed = slot;
          } else {
            FUN_141b41ed0(&slot->key, next->key);
            slot->value.Set(next->value.value);
            slot->next = next->next;
            removed = next;
            if (next >= slot)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->~Entry();
          ++kCallbackList.freeCount;
        }
        following = CallbackMap::Seek(following, iter.limit);
      }
      slot = following;
    }
  } else {
    CallbackPointer kcurrItem;
    unsigned hash = CallbackMap::Hash(asName);
    CallbackMap::Entry *found = 0;
    if (kCallbackList.entries) {
      CallbackMap::Entry *entry =
          kCallbackList.entries + (hash & (kCallbackList.capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.data == asName.data) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != kCallbackList.sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      kcurrItem.Set(found->value.value);
    if (valid && kcurrItem.value) {
      FUN_1412c93a0(kcurrItem.value);
      if (!kcurrItem.value->latentCount && !kcurrItem.value->EventCount()) {
        MemoryContext context;
        FUN_1412d33f0(&kCallbackList, asName);
      }
    }
  }
}
} // namespace Internal
} // namespace GameScript
}   // namespace f4m_1412ca700

// @f4 0x1412caf30
namespace f4m_1412caf30 {
// The allocation context of this thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for its scope.
struct Unknown1412caf30ContextScope {
    explicit Unknown1412caf30ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1412caf30ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412caf30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator.  src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray.  src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            T* item = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    void Add(const T& item)
    {
        Unknown1412caf30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

namespace BSStringPool {
struct Entry;
}

// A pooled string.  src: PC_PDB_2019 (layout), f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// Waits for animation events on behalf of scripts (fields not used here).  src: PC_PDB_2019
class AnimCallbackMgr {
public:
    // An animation event of a form.  src: PC_PDB_2019 (layout)
    struct AnimEvent {
        uint32_t uiFormID;
        BSFixedString sEventName;
    };

    bool AddLatent(const AnimEvent& akEvent, BSScript::IVirtualMachine* apVM, uint32_t auiStackID);
    bool AddLatent(const BSTArray<AnimEvent, BSTArrayHeapAllocator>& akEvents, BSScript::IVirtualMachine* apVM, uint32_t auiStackID);
};

// Waits for the one event.
// src: PC_PDB_2019 0x1412caf30
bool AnimCallbackMgr::AddLatent(const AnimEvent& akEvent, BSScript::IVirtualMachine* apVM, uint32_t auiStackID)
{
    Unknown1412caf30ContextScope scope(0x12);
    BSTArray<AnimEvent, BSTArrayHeapAllocator> kevents;
    kevents.Add(akEvent);
    return AddLatent(kevents, apVM, auiStackID);
}

}
}   // namespace f4m_1412caf30
