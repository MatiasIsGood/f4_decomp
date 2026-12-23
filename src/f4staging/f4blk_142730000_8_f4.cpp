// src/f4staging/f4blk_142730000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1427381f0
namespace f4m_1427381f0 {
// BSScript::Internal::VirtualMachine::RemoveAllBoundObjects (0x1427381f0): unbinds every script attached to a
// native object handle and clears their object references.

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
        entry_type* pEntry = FindImpl(kKey, uiHash);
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
        bool operator()(value_type& arValue)
        {
            *pValue = arValue;
            return true;
        }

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

    __forceinline bool RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        return ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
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


// Unlinks the key's entry if the functor accepts it.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pEntry->pNext)
        return false;
    entry_type* pPrev = 0;
    while (!(pEntry->kKey == akKey))
    {
        pPrev = pEntry;
        pEntry = pEntry->pNext;
        if (pEntry == this->pSentinel)
            return false;
    }
    if (!arFunctor(pEntry->kValue))
        return false;
    if (pEntry->pNext == this->pSentinel)
    {
        if (pPrev)
            pPrev->pNext = this->pSentinel;
        pEntry->pNext = 0;
    }
    else
    {
        // Pull the next entry of the chain into this bucket, then free its old slot.
        entry_type* pNext = pEntry->pNext;
        entry_type* pHome = &apEntries[typename Traits::hash_policy()(pNext->kKey) & (this->uiCapacity - 1)];
        if (pHome != pEntry)
        {
            entry_type* pWalk = pHome;
            while (pWalk->pNext != pNext)
                pWalk = pWalk->pNext;
            pWalk->pNext = pEntry;
        }
        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
        pNext->pNext = 0;
        if (this->uiGood == (unsigned int)(pNext - apEntries))
            this->uiGood = (unsigned int)(pEntry - apEntries);
    }
    ++this->uiFree;
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine;
    }

    class Object
    {
    private:
        friend class Internal::VirtualMachine;
        void ClearRefVariables();
    };

    namespace Internal
    {
        // A script bound to a native object: the script object, with a flag in the low bit.
        class AttachedScript
        {
        public:
            Object* GetObject() const { return (Object*)(uiData & ~(unsigned __int64)1); }
            void* FUN_142761180(unsigned int auiFlags);     // scalar deleting destructor

            unsigned __int64 uiData;
        };
    }
}

// A small array that keeps a single element inline and more on the heap.
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            kInline.FUN_142761180(0);
    }

    unsigned int size() const { return uiSize; }
    T& operator[](unsigned int auiIndex) { return (uiSize > 1 ? pHeap : &kInline)[auiIndex]; }
    void Clear();

    unsigned int uiSize;    // 00
    union
    {
        T* pHeap;
        T kInline;
    };                      // 08
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine
        {
        public:
            virtual void RemoveAllBoundObjects(unsigned __int64 auiCObjHandle);

            char cPad0008[0xbde0];
            BSSpinLock kAttachedScriptsLock;                                                // bde8
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript> > kAttachedScripts;   // bdf0 (table at bdf8)
        };
    }
}

// src: PC_PDB_2019 0x1427381f0
void BSScript::Internal::VirtualMachine::RemoveAllBoundObjects(unsigned __int64 auiCObjHandle)
{
    MemoryContextScope kContext(0x16);
    BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
    BSTSmallSharedArray<AttachedScript> attachedScripts;
    if (kAttachedScripts.RemoveAt(auiCObjHandle, attachedScripts))
    {
        for (unsigned int i = 0; i < attachedScripts.size(); ++i)
        {
            Object* pObject = attachedScripts[i].GetObject();
            if (pObject)
                pObject->ClearRefVariables();
        }
        attachedScripts.Clear();
    }
}
}   // namespace f4m_1427381f0

// @f4 0x142738330
namespace f4m_142738330 {
typedef unsigned __int64 u64;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern void FUN_141b10830(unsigned &, u64, unsigned);
namespace BSScript {
namespace Internal {
class VirtualMachine;
}
class Object {
public:
  void IncRef();

private:
  void ClearRefVariables();
  friend class Internal::VirtualMachine;
};
namespace Internal {
struct AttachedScript {
  u64 bits;
};
extern void *FUN_141334e10(void *, Object *);
extern void *FUN_142761180(void *, unsigned);
struct Scripts {
  unsigned count;
  u64 slot;
  AttachedScript *single() { return reinterpret_cast<AttachedScript *>(&slot); }
  AttachedScript *multiple() const {
    return reinterpret_cast<AttachedScript *>(slot);
  }
  Scripts() : count(0) {}
  ~Scripts() {
    if (count == 1)
      FUN_142761180(&slot, 0);
  }
  AttachedScript &operator[](unsigned i) {
    return (count > 1 ? multiple() : single())[i];
  }
  __forceinline void AssignOut(const Scripts &o) {
    if (o.count == 1) {
      if (count == 1) {
        u64 raw = o.slot;
        slot &= ~1ull;
        FUN_141334e10(&slot, reinterpret_cast<Object *>(raw & ~1ull));
        slot = raw;
        count = o.count;
        return;
      }
      Object *p = reinterpret_cast<Object *>(o.slot & ~1ull);
      slot = reinterpret_cast<u64>(p);
      if (p)
        p->IncRef();
    } else if (count == 1) {
      FUN_142761180(&slot, 0);
    }
    slot = o.slot;
    count = o.count;
  }
};
extern void FUN_14276a460(Scripts *, unsigned);
struct Entry {
  u64 key;
  Scripts value;
  Entry *next;
};
struct AlwaysMatchFunctor {};
struct NoOpPreviousValueFunctor {};
struct ScriptMap;
extern bool FUN_14274f210(ScriptMap *self, Entry *apTable, unsigned hash,
                          const u64 &key, AlwaysMatchFunctor &functor);
extern bool FUN_142756c00(ScriptMap *self, Entry *apTable, unsigned hash,
                          const u64 &key, const Scripts &value,
                          NoOpPreviousValueFunctor &functor);
extern void FUN_142769130(ScriptMap *self);

struct ScriptMap {
  static unsigned Hash(u64 key) {
    unsigned hash;
    FUN_141b10830(hash, key, 0);
    return hash;
  }
  unsigned tableFlags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline Entry *Find(u64 key) {
    unsigned hash;
    FUN_141b10830(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(u64 key, Scripts &out) {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out.AssignOut(e->value);
    return hit;
  }
  __forceinline void Erase(unsigned hash, const u64 &key) {
    AlwaysMatchFunctor f;
    FUN_14274f210(this, entries, hash, key, f);
  }
  __forceinline void SetAt(unsigned hash, const u64 &key,
                           const Scripts &value) {
    NoOpPreviousValueFunctor f;
    while (!FUN_142756c00(this, entries, hash, key, value, f))
      FUN_142769130(this);
  }
};

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 22; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class VirtualMachine {
public:
  char vmState[0xbde8 - sizeof(void *)];
  BSSpinLock kAttachedScriptsLock;
  void *mapPolicy;
  ScriptMap kAttachedScripts;
  virtual void RemoveAllDiskLoadedBoundObjects(u64 auiCObjHandle);
};
// src: PC_PDB_2019 0x142738330
void VirtualMachine::RemoveAllDiskLoadedBoundObjects(u64 auiCObjHandle) {
  u64 handle = auiCObjHandle;
  BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
  Scripts kscriptList;
  if (kAttachedScripts.Get(handle, kscriptList)) {
    MemoryContext context;
    for (unsigned i = 0; i < kscriptList.count;) {
      if (kscriptList[i].bits & 1) {
        reinterpret_cast<Object *>(kscriptList[i].bits & ~1ull)
            ->ClearRefVariables();
        FUN_14276a460(&kscriptList, i);
      } else
        ++i;
    }
    if (kscriptList.count == 0)
      kAttachedScripts.Erase(ScriptMap::Hash(handle), auiCObjHandle);
    else
      kAttachedScripts.SetAt(ScriptMap::Hash(handle), auiCObjHandle,
                             kscriptList);
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142738330

// @f4 0x1427385c0
namespace f4m_1427385c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};

namespace BSScript
{
    namespace Internal { class VirtualMachine; }

    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& arType) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
    };

    class Object
    {
    public:
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        ~Object();
        unsigned int DecRef();
        bool GetInUse(unsigned int auiRefCount) const;

    private:
        friend class Internal::VirtualMachine;
        void SetHandle(unsigned __int64 auiHandle);
    };

    namespace Internal
    {
        class EventRelay;

        // A bound script: a smart pointer to the script object; the low pointer bit is a flag.
        class AttachedScript : public BSTSmartPointer<Object>
        {
        public:
            ~AttachedScript() { pPtr = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pPtr) & ~1ull); }
            Object* Get() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pPtr) & ~1ull); }
        };
    }
}

template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(cLocalBuffer)->~T();
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arRhs);
    void Clear();

    unsigned int GetSize() const { return uiSize; }
    T& operator[](unsigned int auiIndex) { return (uiSize > 1 ? pHeapBuffer : reinterpret_cast<T*>(cLocalBuffer))[auiIndex]; }

    unsigned int uiSize;
    union
    {
        T* pHeapBuffer;
        char cLocalBuffer[sizeof(T)];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    unsigned int Add(U aValue);
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    ~BSTScatterTableEntry();

    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const K& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey, 0);
        return uiCRC;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
        bool operator()(value_type&) const { return true; }
    };
    struct AlwaysMatchExtractValueFunctor
    {
        bool operator()(value_type& arValue) const
        {
            *pValueStore = arValue;
            return true;
        }

        value_type* pValueStore;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& afMatch)
    {
        bool bRemoved = false;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry->pNext) {
                entry_type* pPrev = 0;
                do {
                    if (pEntry->key == akKey) {
                        if (afMatch(pEntry->value)) {
                            bRemoved = true;
                            entry_type* pNext = pEntry->pNext;
                            if (pNext == pTerminator) {
                                if (pPrev)
                                    pPrev->pNext = pTerminator;
                                pEntry->~entry_type();
                            } else {
                                pEntry->~entry_type();
                                memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                                pNext->pNext = 0;
                            }
                            ++uiFree;
                        }
                        break;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != pTerminator);
            }
        }
        return bRemoved;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

    bool RemoveImpl(const key_type& akKey)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        typename BSTScatterTableKernel<Traits>::AlwaysMatchFunctor kMatch;
        return this->ConditionalRemoveAt(pTable, uiHash, akKey, kMatch);
    }

    bool RemoveAtImpl(const key_type& akKey, value_type& arValue)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        typename BSTScatterTableKernel<Traits>::AlwaysMatchExtractValueFunctor kMatch = { &arValue };
        return this->ConditionalRemoveAt(pTable, uiHash, akKey, kMatch);
    }

    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    bool Remove(const K& akKey) { return kTable.RemoveImpl(akKey); }
    bool RemoveAt(const K& akKey, V& arValue) { return kTable.RemoveAtImpl(akKey, arValue); }

    unsigned __int64 uiUnknown00;
    typename Table<K, V>::type kTable;
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();

        unsigned int uiRefCount;
    };

    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
        virtual void Unknown08();
        virtual void Unknown10();
        virtual void Unknown18();
        virtual void Unknown20();
        virtual void RemoveAllBoundObjects(unsigned __int64 auiCObjHandle) = 0;
        virtual void HandleCObjectDeletion(unsigned __int64 auiCObjHandle) = 0;
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface
        {
        public:
            virtual void HandleCObjectDeletion(unsigned __int64 auiCObjHandle);

            char cUnmodelled18[0x90 - 0x18];   // the other interface bases, the event source, rkErrorLogger, rkMemoryPagePolicy
            IObjectHandlePolicy& rkHandlePolicy;
            char cUnmodelled98[0xbdf8 - 0x98];   // rkObjectBindPolicy to eFreezeState
            BSSpinLock kAttachedScriptsLock;
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>, BSTDefaultScatterTable> kAttachedScripts;
            unsigned int uiNextObjectToClean;
            unsigned __int64 NextAttachedObjToClean;
            BSTArray<BSTSmartPointer<Object>, BSTArrayHeapAllocator> kDetachedScripts;
            char cUnmodelledBE58[0xbfb0 - 0xbe58];   // StructsLock to kQueuedUnbinds
            BSSpinLock kEventRelayLock;
            BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay>, BSTDefaultScatterTable> kEventRelays;
        };
    }
}

// src: PC_PDB_2019 0x1427385c0
void BSScript::Internal::VirtualMachine::HandleCObjectDeletion(unsigned __int64 auiCObjHandle)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(20), false, 0, 0);
    {
        BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
        BSTSmallSharedArray<AttachedScript> kscriptList;
        if (kAttachedScripts.RemoveAt(auiCObjHandle, kscriptList)) {
            const unsigned __int64 uiEmptyHandle = rkHandlePolicy.EmptyHandle();
            for (unsigned int i = 0; i < kscriptList.GetSize(); ++i) {
                Object* pObject = kscriptList[i].Get();
                if (pObject && pObject->GetInUse(0)) {
                    pObject->SetHandle(uiEmptyHandle);
                    kDetachedScripts.Add(pObject);
                }
            }
            kscriptList.Clear();
        }
    }

    const unsigned long uiThread = GetCurrentThreadId();
    if (kEventRelayLock.owningThread == uiThread) {
        _InterlockedIncrement((long*)&kEventRelayLock.lockCount);
    } else {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange((long*)&kEventRelayLock.lockCount, 1, 0) != 0) {
            if (uiSpins < 10000) {
                ++uiSpins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        kEventRelayLock.owningThread = uiThread;
        _mm_mfence();
    }
    kEventRelays.Remove(auiCObjHandle);
    kEventRelayLock.Unlock();
}
}   // namespace f4m_1427385c0
