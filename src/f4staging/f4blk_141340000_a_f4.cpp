// src/f4staging/f4blk_141340000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x14134a290
namespace f4m_14134a290 {
// GameScript::QuestCallbackMgr::ProcessEvent(BGSEventProcessedEvent) (0x14134a290): resumes the scripts waiting on a
// story manager event and forgets the event.

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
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

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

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

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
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
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool FUN_141352f40(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr == arRhs.pPtr)
            return *this;
        T* pNew = arRhs.pPtr;
        if (pNew)
            pNew->IncRef();
        T* pOld = pPtr;
        pPtr = pNew;
        if (pOld && !pOld->DecRef())
            delete pOld;
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pPtr, 0);
        return uiHash;
    }
};

enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0,
    BSEventNotifyControl_kStop = 1
};

template <class Event>
class BSTEventSource;

struct BGSEventProcessedEvent
{
    unsigned int uiEventID;     // 00
    bool bStartedQuest;         // 04
};

namespace GameScript
{
    namespace QuestMgrInternal
    {
        // The scripts waiting for one story manager event to be processed.
        class WaitingOnProcessEventScripts
        {
        public:
            void IncRef() { _InterlockedIncrement(&uiRefCount); }
            long DecRef() { return _InterlockedDecrement(&uiRefCount); }
            void ResumeAllScripts(bool abStartedQuest);

            void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

            // BSTArray<ScriptWithStage>
            struct ScriptArray
            {
                ~ScriptArray() { FUN_14134f6d0(); }
                void FUN_14134f6d0();       // ~BSTArray

                void* pData;
                unsigned int uiCapacity;
                unsigned int uiSize;
            };

            volatile long uiRefCount;   // 00
            ScriptArray kScripts;       // 08
        };
    }

    class QuestCallbackMgr
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BGSEventProcessedEvent& arEvt, BSTEventSource<BGSEventProcessedEvent>*);

        char cPad08[0x78];
        BSSpinLock kWaitingOnProcessEventLock;  // 80
        BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts, BSTSmartPointerIntrusiveRefCount> > kWaitingOnProcessEvent;   // 88
    };
}

// src: PC_PDB_2019 0x14134a290
BSEventNotifyControl GameScript::QuestCallbackMgr::ProcessEvent(const BGSEventProcessedEvent& arEvt, BSTEventSource<BGSEventProcessedEvent>*)
{
    BSAutoLock<BSSpinLock> kLock(kWaitingOnProcessEventLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts> pWaiting;
    if (kWaitingOnProcessEvent.GetValue(arEvt.uiEventID, pWaiting) && pWaiting)
    {
        MemoryContextScope kContext(0x12);
        pWaiting->ResumeAllScripts(arEvt.bStartedQuest);
        kWaitingOnProcessEvent.Remove(arEvt.uiEventID);
    }
    return BSEventNotifyControl_kContinue;
}
}   // namespace f4m_14134a290

// @f4 0x14134a450
namespace f4m_14134a450 {
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t getSize() const = 0;
  virtual size_t getPosition() const = 0;
  virtual int seek(size_t, int) const = 0;
  virtual int read(size_t, unsigned char *) const = 0;
  virtual int write(size_t, const unsigned char *) = 0;
  struct Buffer {
    size_t size;
    char *start;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;
  int FUN_140466520(size_t);
  template <class T> int writeValue(T value) {
    int result = 0;
    if (buffered && buffer) {
      result = FUN_140466520(sizeof(T));
      if (!result) {
        Buffer *active = buffer;
        memcpy(active->cursor, &value, sizeof(value));
        active->cursor += sizeof(T);
      }
    } else
      result =
          write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    return result;
  }
};

struct WriteIntMapFunctor {
  bool success, writeKey;
  BSStorage &storage;
  WriteIntMapFunctor(BSStorage &s)
      : success(true), writeKey(true), storage(s) {}
};
struct ScatterTable {
  unsigned indexMask, capacity, freeCount;
  char entriesState[28];
  unsigned size() const { return capacity - freeCount; }
};
struct WaitingMap {
  void *allocator;
  ScatterTable table;
};
extern void FUN_14134dcd0(const ScatterTable &, WriteIntMapFunctor &);
extern void FUN_14134db70(const ScatterTable &, WriteIntMapFunctor &);
extern void FUN_14134d8b0(const ScatterTable &, WriteIntMapFunctor &);
struct LockGuard {
  BSSpinLock *lock;
  LockGuard(BSSpinLock &value) : lock(&value) { lock->Lock(); }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};
namespace GameScript {
class QuestCallbackMgr {
public:
  char eventSinks[28];
  mutable BSSpinLock kWaitingOnQuestStartLock;
  WaitingMap kWaitingOnQuestStart;
  mutable BSSpinLock kWaitingOnQuestStageLock;
  WaitingMap kWaitingOnQuestStage;
  mutable BSSpinLock kWaitingOnProcessEventLock;
  WaitingMap kWaitingOnProcessEvent;
  bool SaveGame(BSStorage &arkStorage) const;
};
} // namespace GameScript
// src: PC_PDB_2019 0x14134a450
bool GameScript::QuestCallbackMgr::SaveGame(BSStorage &arkStorage) const {
  bool success = true;
  {
    LockGuard guard(kWaitingOnQuestStartLock);
    int err = arkStorage.writeValue(kWaitingOnQuestStart.table.size());
    success = !err;
    if (success) {
      WriteIntMapFunctor kfunctor(arkStorage);
      FUN_14134dcd0(kWaitingOnQuestStart.table, kfunctor);
      success = kfunctor.success;
    }
  }
  {
    LockGuard guard(kWaitingOnQuestStageLock);
    if (success && !arkStorage.writeValue(kWaitingOnQuestStage.table.size())) {
      WriteIntMapFunctor kfunctor(arkStorage);
      FUN_14134db70(kWaitingOnQuestStage.table, kfunctor);
      success = kfunctor.success;
    } else
      success = false;
  }
  {
    LockGuard guard(kWaitingOnProcessEventLock);
    if (success &&
        !arkStorage.writeValue(kWaitingOnProcessEvent.table.size())) {
      WriteIntMapFunctor kfunctor(arkStorage);
      FUN_14134d8b0(kWaitingOnProcessEvent.table, kfunctor);
      success = kfunctor.success;
    } else
      success = false;
  }
  return success;
}
}   // namespace f4m_14134a450

// @f4 0x14134ae70
namespace f4m_14134ae70 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_14134f6d0(void *);
extern void FUN_141352570(unsigned const &, void *);
extern void FUN_141352560(unsigned const &, void *);
extern void FUN_141352540(unsigned const &, void *);
typedef void Visit(unsigned const &, void *);
extern void FUN_14134e2d0(void *, Visit &, bool);

struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned current) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = current;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
namespace GameScript {
struct WaitingScripts {
  long refs;
  unsigned alignment;
  char callbacks[1];
};
struct WaitingEntry {
  unsigned quest;
  WaitingScripts *scripts;
  WaitingEntry *next;
};
struct WaitingTable {
  unsigned traits;
  unsigned capacity, freeCount, lastFree;
  void *sentinel;
  void *allocator;
  WaitingEntry *entries;
};
struct WaitingMap {
  void *policy;
  WaitingTable table;
};
class QuestCallbackMgr {
  void *eventSinks[3];
  unsigned singleton;
  BSSpinLock kWaitingOnQuestStartLock;
  WaitingMap kWaitingOnQuestStart;
  BSSpinLock kWaitingOnQuestStageLock;
  WaitingMap kWaitingOnQuestStage;
  BSSpinLock kWaitingOnProcessEventLock;
  WaitingMap kWaitingOnProcessEvent;

public:
  void DropAllRunningData();
};
// src: PC_PDB_2019 0x14134ae70
void QuestCallbackMgr::DropAllRunningData() {
  MemoryContextScope context(18);
  {
    BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStartLock);
    WaitingEntry *entry = kWaitingOnQuestStart.table.entries;
    if (entry) {
      for (unsigned left = kWaitingOnQuestStart.table.capacity; left != 0;
           ++entry) {
        --left;
        if (!entry->next)
          continue;
        FUN_141352570(entry->quest, &entry->scripts);
        WaitingScripts *scripts = entry->scripts;
        entry->next = 0;
        if (scripts && !_InterlockedDecrement(&scripts->refs)) {
          FUN_14134f6d0(scripts->callbacks);
          if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
          FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                        scripts, false);
        }
      }
    } else {
      kWaitingOnQuestStart.table.capacity = 0;
    }
    kWaitingOnQuestStart.table.lastFree = kWaitingOnQuestStart.table.freeCount =
        kWaitingOnQuestStart.table.capacity;
  }
  {
    BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStageLock);
    FUN_14134e2d0(&kWaitingOnQuestStage.table, FUN_141352560, false);
  }
  {
    BSAutoLock<BSSpinLock> lock(kWaitingOnProcessEventLock);
    WaitingEntry *entry = kWaitingOnProcessEvent.table.entries;
    if (entry) {
      for (unsigned left = kWaitingOnProcessEvent.table.capacity; left != 0;
           ++entry) {
        --left;
        if (!entry->next)
          continue;
        FUN_141352540(entry->quest, &entry->scripts);
        WaitingScripts *scripts = entry->scripts;
        entry->next = 0;
        if (scripts && !_InterlockedDecrement(&scripts->refs)) {
          FUN_14134f6d0(scripts->callbacks);
          if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
          FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                        scripts, false);
        }
      }
    } else {
      kWaitingOnProcessEvent.table.capacity = 0;
    }
    kWaitingOnProcessEvent.table.lastFree =
        kWaitingOnProcessEvent.table.freeCount =
            kWaitingOnProcessEvent.table.capacity;
  }
}
}
}   // namespace f4m_14134ae70
