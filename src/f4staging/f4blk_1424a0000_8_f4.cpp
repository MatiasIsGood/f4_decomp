// src/f4staging/f4blk_1424a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <new>

// @f4 0x1424a8050
namespace f4m_1424a8050 {
// PathManagerImpl::SetRequestPathBuilder (0x1424a8050): hands a path builder to the task data of a pathing request.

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

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class IPathBuilder
{
public:
    virtual ~IPathBuilder();
};

class BSPathingRequest;

class PathingTaskData
{
public:
    ~PathingTaskData();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void SetPathBuilder(IPathBuilder* apPathBuilder)
    {
        delete pPathBuilder;
        pPathBuilder = apPathBuilder;
    }

    volatile long iRefCount;        // 00
    char cPad04[0x14];
    IPathBuilder* pPathBuilder;     // 18
};

class PathManagerImpl
{
public:
    void SetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& aspRequest, IPathBuilder* apPathBuilder);

    char cPad0000[0x5b00];
    BSReadWriteLock RequestDataMapLock;                                                         // 5b00
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData> > RequestToTaskletDataMap;  // 5b08
};

// src: PC_PDB_2019 0x1424a8050
void PathManagerImpl::SetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& aspRequest, IPathBuilder* apPathBuilder)
{
    BSAutoReadLock kLock(&RequestDataMapLock);
    BSTSmartPointer<PathingTaskData> spData;
    BSPathingRequest* pRequest = aspRequest.pPtr;
    if (RequestToTaskletDataMap.GetValue(pRequest, spData))
        spData->SetPathBuilder(apPathBuilder);
}
}   // namespace f4m_1424a8050

// @f4 0x1424a8170
namespace f4m_1424a8170 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class IPathBuilder;
class BSPathingRequest;

class PathingTaskData {
public:
    ~PathingTaskData();

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;
    unsigned char taskState[0x14];
    IPathBuilder* pathBuilder;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    IPathBuilder* GetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& request);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a8170
IPathBuilder* PathManagerImpl::GetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& request)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
    IPathBuilder* builder = 0;
    BSTSmartPointer<PathingTaskData> task;
    if (activeTasks.GetAt(request.get(), task))
        builder = task->pathBuilder;
    return builder;
}
}   // namespace f4m_1424a8170

// @f4 0x1424a8280
namespace f4m_1424a8280 {
class BSPathingRequest;

// The reference-count policy of an intrusive smart pointer: the count lives in the object's first word.
// src: reasoned
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void AddRef(T* pObject) { _InterlockedIncrement(reinterpret_cast<long*>(pObject)); }
    static void Release(T* pObject) throw();   // 0x1424abb20
};

// src: reasoned
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (aRhs.pPtr) RefCountPolicy<T>::AddRef(aRhs.pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

// The reference count every intrusively counted object starts with.  src: reasoned
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;   // 0x00
};

// One background pathing job.  src: reasoned
class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x08
};

// A completion message left by the pathing threads.  src: reasoned
class PathManagerMessage
{
public:
    BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> spTaskData;   // 0x00
    unsigned int msgType;                                                           // 0x08
};

// src: reasoned
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase() throw();            // 0x141b13830
    void* pScrapHeap;                                  // 0x00
};

// src: reasoned
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiBytes) const throw();   // 0x141b138a0
};

// A container of N-slot pages, each page kept until the container dies.
// src: reasoned (member names Reserve, Add, begin and Iterator from the game's symbols)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : private Allocator
{
public:
    struct Page
    {
        // The slots stay raw until Add constructs them.
        Page() : pNext(nullptr) {}

        unsigned char Buffer[sizeof(T) * N];   // 0x000
        Page* pNext;     // 0x100
    };

    // Walks the slots of the live pages.  src: reasoned
    class Iterator
    {
    public:
        Iterator(Page* apProxy, T* apFirst) : pFirst(apProxy ? apFirst : nullptr), pProxy(apProxy) {}

        bool operator!=(const Iterator& aRhs) const { return pFirst != aRhs.pFirst; }
        T& operator*() const { return *pFirst; }

        void operator++()
        {
            ++pFirst;
            if (pFirst >= reinterpret_cast<T*>(pProxy->Buffer) + N)
            {
                pProxy = pProxy->pNext;
                if (pProxy)
                    pFirst = reinterpret_cast<T*>(pProxy->Buffer);
            }
        }

        explicit Iterator(T* apFirst) : pFirst(apFirst), pProxy(nullptr) {}

        T* pFirst;
        Page* pProxy;
    };

    BSTObjectArena()
        : pHead(nullptr), ppNext(&pHead), pTail(nullptr), pFree(nullptr), pEnd(nullptr), pBegin(nullptr), uiSize(0) {}

    ~BSTObjectArena() throw();   // 0x1424a9ac0

    Iterator begin()
    {
        return pBegin == pEnd ? end() : Iterator(pHead, pBegin);
    }

    // One slot past the last element; when the tail page is already full, the first slot of the next page.
    Iterator end()
    {
        T* pSlot = pEnd;
        if (pTail && pSlot >= reinterpret_cast<T*>(pTail->Buffer) + N)
        {
            Page* pNextPage = pTail->pNext;
            if (pNextPage)
                pSlot = reinterpret_cast<T*>(pNextPage->Buffer);
        }

        return Iterator(pSlot);
    }

    // Returns the next raw slot, opening a page when the tail page is full.
    void* Reserve()
    {
        if (!pTail || pEnd == reinterpret_cast<T*>(pTail->Buffer) + N)
        {
            void* pMemory = pFree;
            if (pFree)
                pFree = pFree->pNext;
            else
                pMemory = Allocate(sizeof(Page));

            Page* pPage = new (pMemory) Page;
            if (pPage)
            {
                *ppNext = pPage;
                ppNext = &pPage->pNext;
                pTail = pPage;
            }
            else
            {
                pTail = nullptr;
            }

            if (!pBegin)
                pBegin = reinterpret_cast<T*>(pTail->Buffer);
            pEnd = reinterpret_cast<T*>(pTail->Buffer);
        }

        ++uiSize;
        return pEnd++;
    }

    template <class A>
    unsigned int Add(const A& aArg)
    {
        new (Reserve()) T(aArg);
        return uiSize;
    }

    Page* pHead;      // 0x08
    Page** ppNext;    // 0x10
    Page* pTail;      // 0x18
    Page* pFree;      // 0x20
    T* pEnd;          // 0x28
    T* pBegin;        // 0x30
    unsigned int uiSize;   // 0x38

};

void FUN_141b109b0(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForWrite
void FUN_141b10c00(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockWrite

// src: reasoned
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& aLock) { FUN_141b109b0(&aLock); }
    static void Unlock(T& aLock) { FUN_141b10c00(&aLock); }
};

// src: PC_PDB_2019 callee name
namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiResult, unsigned __int64 aulData, unsigned int auiSeed);   // 0x141b10830
}

// One scatter-table node: the key, its task data and the next node of the bucket chain.  src: reasoned
class PathTaskDataEntry
{
public:
    BSPathingRequest* pKey;                                                     // 0x00
    BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> spTaskData;   // 0x08
    PathTaskDataEntry* pNext;                                                   // 0x10
};

// Request -> task data, keyed by the request's address.  src: reasoned
class PathTaskDataMap
{
public:
    unsigned char pad_0000[0x0C];   // 0x00  not modelled here
    unsigned int uiSize;            // 0x0C  bucket count
    unsigned int uiFree;            // 0x10  slots in use
    unsigned int uiLastFree;        // 0x14
    PathTaskDataEntry* pTerminator; // 0x18  chain end marker
    unsigned char pad_0020[8];      // 0x20
    PathTaskDataEntry* pTable;      // 0x28
};

// src: reasoned
class PathManagerServer
{
public:
    unsigned char pad_0000[0x78];
};

// src: PC_PDB_2019 layout
class __declspec(align(128)) PathManagerImpl
{
public:
    void ProcessTaskletMessages();

    PathManagerServer Server;                                                            // 0x0000
    BSSpinLock TaskletsCompleteQueueLock;                                                // 0x0078
    BSTArray<PathManagerMessage, BSTArrayHeapAllocator> TaskletsCompleteQueue;            // 0x0080
    unsigned int eState;                                                                 // 0x0098
    unsigned int iPauseRetryCount;                                                       // 0x009C
    BSSpinLock TaskCountLock;                                                            // 0x00A0
    unsigned int iCurrentTaskCount;                                                      // 0x00A8
    bool bCancelPaths;                                                                   // 0x00AC
    unsigned char pad_00ad[3];                                                           // 0x00AD
    BSSpinLock UpdateSpinLock;                                                           // 0x00B0
    unsigned int uiRequestPauseCount;                                                    // 0x00B8
    unsigned char pad_00bc[0x44];                                                        // 0x00BC
    unsigned char PathsToDraw[0x2D00];                                                   // 0x0100
    unsigned char PathsToRemove[0x2D00];                                                 // 0x2E00
    BSReadWriteLock RequestDataMapLock;                                                   // 0x5B00
    PathTaskDataMap RequestToTaskletDataMap;                                              // 0x5B08
};

// Drains the queue the pathing threads fill and drops the map entries of the finished jobs.
// src: PC_PDB_2019 0x1424a8280
void PathManagerImpl::ProcessTaskletMessages()
{
    BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> removesA;

    {
        BSAutoLock<BSSpinLock> queueLock(this->TaskletsCompleteQueueLock);

        for (unsigned int i = 0; i < this->TaskletsCompleteQueue.size; ++i)
        {
            PathManagerMessage* pMessage = &((PathManagerMessage*)this->TaskletsCompleteQueue.data)[i];
            if (pMessage->msgType <= 1 && pMessage->spTaskData.pPtr)
                removesA.Add(pMessage->spTaskData);
        }

        if (this->TaskletsCompleteQueue.data)
        {
            PathManagerMessage* pMessages = (PathManagerMessage*)this->TaskletsCompleteQueue.data;
            unsigned int uiCount = this->TaskletsCompleteQueue.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release(pMessages[i].spTaskData.pPtr);

            this->TaskletsCompleteQueue.size = 0;
        }
    }

    if (removesA.uiSize)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> mapLock(this->RequestDataMapLock);

        typedef BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> RemoveArena;
        RemoveArena::Iterator itEnd = removesA.end();
        for (RemoveArena::Iterator it = removesA.begin(); it != itEnd; ++it)
        {
            PathingTaskData* pTaskData = (*it).pPtr;
            BSPathingRequest* pRequest = pTaskData->spRequest.pPtr;
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, (unsigned __int64)pRequest, 0);

            // Drop the finished request's task data: walk its bucket chain and unlink the node, or pull the
            // next node of the chain into the hole.
            PathTaskDataEntry* pTable = this->RequestToTaskletDataMap.pTable;
            if (pTable)
            {
                PathTaskDataEntry* pEntry = &pTable[uiHash & (this->RequestToTaskletDataMap.uiSize - 1)];
                if (pEntry->pNext)
                {
                    PathTaskDataEntry* pPrev = nullptr;
                    do
                    {
                        if (pEntry->pKey == pRequest)
                        {
                            PathTaskDataEntry* pNext = pEntry->pNext;
                            if (pNext == this->RequestToTaskletDataMap.pTerminator)
                            {
                                if (pPrev)
                                    pPrev->pNext = this->RequestToTaskletDataMap.pTerminator;
                                PathingTaskData* pOldData = pEntry->spTaskData.pPtr;
                                pEntry->pNext = nullptr;
                                BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release(pOldData);
                            }
                            else
                            {
                                PathingTaskData* pOldData = pEntry->spTaskData.pPtr;
                                pEntry->pNext = nullptr;
                                BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release(pOldData);
                                memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pEntry));
                                pNext->pNext = nullptr;
                            }

                            ++this->RequestToTaskletDataMap.uiFree;
                            break;
                        }

                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    } while (pEntry != this->RequestToTaskletDataMap.pTerminator);
                }
            }
        }
    }
}
}   // namespace f4m_1424a8280
