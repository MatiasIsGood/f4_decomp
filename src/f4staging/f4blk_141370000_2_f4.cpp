// src/f4staging/f4blk_141370000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>
#include <typeinfo>

// @f4 0x1413726e0
namespace f4m_1413726e0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const char *);
  const char *QString() const;
};
namespace BSScript {
class ErrorLogger {
public:
  ErrorLogger(const char *);
  virtual ~ErrorLogger();
  char loggerState[152];
};
} // namespace BSScript
class BSLog;
namespace GameScript {
class Logger : public BSScript::ErrorLogger {
public:
  BSFixedString sLogFolder;
  BSLog *pLog;
  virtual ~Logger();
  Logger(const char *name)
      : ErrorLogger(name), sLogFolder("Logs/Script/User"), pLog(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size,
                         0, false);
  }
};
} // namespace GameScript
extern bool FUN_1413785d0(const BSFixedString &);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern bool FUN_14137c000(void *, void *, unsigned, const BSFixedString &,
                          BSScript::ErrorLogger *const &, void *);
extern void FUN_1413836c0(void *);
struct LoggerMap {
  struct Entry {
    BSFixedString key;
    BSScript::ErrorLogger *value;
    Entry *next;
  };
  unsigned tableFlags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *find(const BSFixedString &key) const {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<size_t>(key.entry), 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.entry == key.entry) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }

  __forceinline bool get(const BSFixedString &key,
                         BSScript::ErrorLogger *&out) const {
    Entry *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
  __forceinline void set(const BSFixedString &name,
                         BSScript::ErrorLogger *const &value) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<size_t>(name.entry), 0);
    unsigned hashValue = hash;
    struct NoOpPreviousValueFunctor {
    } previous;
    while (!FUN_14137c000(this, entries, hashValue, name, value, &previous))
      FUN_1413836c0(this);
  }
};
class GameVM {
public:
  char stateAndQueues[0x8750];
  BSSpinLock kUserLogLock;
  void *logMapPolicy;
  LoggerMap kUserLogs;
  bool OpenUserLog(const BSFixedString &asLogName);
};
// src: PC_PDB_2019 0x1413726e0
bool GameVM::OpenUserLog(const BSFixedString &asLogName) {
  bool valid = FUN_1413785d0(asLogName);
  BSAutoLock<BSSpinLock> lock(kUserLogLock);
  BSScript::ErrorLogger *logger = 0;
  bool result = (valid && (!kUserLogs.get(asLogName, logger) || !logger));
  if (result) {
    MemoryContext context(18);
    BSScript::ErrorLogger *pnewLogger =
        new GameScript::Logger(asLogName.QString());
    kUserLogs.set(asLogName, pnewLogger);
  }
  return result;
}
}   // namespace f4m_1413726e0

// @f4 0x141372940
namespace f4m_141372940 {
// GameVM::CloseUserLog (0x141372940): closes a script user log and forgets it.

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
    class ErrorLogger
    {
    public:
        virtual ~ErrorLogger();
    };
}

class GameVM
{
public:
    void CloseUserLog(const BSFixedString& asLogName);

    char cPad0000[0x8750];
    BSSpinLock kUserLogLock;                                        // 8750
    BSTHashMap<BSFixedString, BSScript::ErrorLogger*> kUserLogs;    // 8758 (table at 8760)
};

// src: PC_PDB_2019 0x141372940
void GameVM::CloseUserLog(const BSFixedString& asLogName)
{
    BSAutoLock<BSSpinLock> kLock(kUserLogLock);
    const BSFixedString* const& rpName = &asLogName;
    BSScript::ErrorLogger* pLog;
    if (kUserLogs.GetValue(*rpName, pLog))
    {
        MemoryContextScope kContext(0x12);
        delete pLog;
        kUserLogs.Remove(*rpName);
    }
}
}   // namespace f4m_141372940

// @f4 0x141372be0
namespace f4m_141372be0 {
// src: PC_PDB_2019, script object reference-counting methods.
namespace BSScript {
class Object {
public:
    ~Object() throw(); // Q14: Script object lifetime operations are nonthrowing.
    void IncRef() throw(); // Q14: Intrusive reference increment.
    unsigned int DecRef() throw(); // Q14: Intrusive reference decrement.

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}

    void Attach(const BSTSmartPointer& other)
    {
        pointer = other.pointer;
        if (pointer)
            pointer->IncRef();
    }

    void Release()
    {
        T* object = pointer;
        if (object && object->DecRef() == 0)
            delete object;
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019, scrap allocator used by the arena.
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase() throw(); // Q14: The constructor acquires the thread scrap allocator.
    ~BSTObjectArenaScrapAllocBase() throw(); // Q14: Scrap allocator teardown.

protected:
    ScrapHeap* scrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int size) const;
    void Deallocate(void* memory) const throw(); // Q14: Scrap page release.
};

// src: PC_PDB_2019, arena of fixed-capacity linked pages.
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena {
    union Storage {
        typename std::aligned_storage<sizeof(T), __alignof(T)>::type raw;
        T* Item() { return reinterpret_cast<T*>(&raw); }
    };

    struct Page {
        Storage slots[PageSize];
        Page* next;
    };

public:
    class Iterator {
    public:
        Iterator(Storage* item, Page* page)
        {
            currentPage = page;
            current = item;
        }
        explicit Iterator(Storage* end) : current(end), currentPage(nullptr) {}
        Iterator(const Iterator& other) : current(other.current), currentPage(other.currentPage) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return current != other.current; }
        const T& operator*() const { return *current->Item(); }

        void operator++()
        {
            ++current;
            if (current >= currentPage->slots + PageSize) {
                currentPage = currentPage->next;
                if (currentPage)
                    current = currentPage->slots;
            }
        }

    private:
        Storage* current;
        Page* currentPage;
    };

    void AcquireAllocator()
    {
        new (&allocatorStorage) Allocator;
    }

    void Initialize()
    {
        freePages = nullptr;
        nextSlot = nullptr;
        firstPage = nullptr;
        lastPage = nullptr;
        tailLink = &firstPage;
        firstSlot = nullptr;
        size = 0;
    }

    __forceinline void Release()
    {
        while (size)
            ClearFront();
        while (firstPage)
            RemoveHeadPage();
        Reset();
        while (freePages) {
            Page* next = freePages->next;
            GetAllocator().Deallocate(freePages);
            freePages = next;
        }
        GetAllocator().BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase();
    }

    const Iterator begin() const
    {
        return firstSlot == nextSlot
            ? end()
            : Iterator(firstPage ? firstSlot : nullptr, firstPage);
    }

    const Iterator end() const
    {
        Storage* endSlot = nextSlot;
        if (lastPage && endSlot >= lastPage->slots + PageSize && lastPage->next)
            endSlot = lastPage->next->slots;
        return Iterator(endSlot);
    }

private:
    Allocator& GetAllocator() { return *reinterpret_cast<Allocator*>(&allocatorStorage); }

    void ClearFront()
    {
        firstSlot->Item()->Release();
        ++firstSlot;
        if (firstSlot >= firstPage->slots + PageSize)
            RemoveHeadPage();
        --size;
    }

    void RemoveHeadPage()
    {
        Page* page = firstPage;
        Page* next = page->next;
        if (page == lastPage) {
            nextSlot = nullptr;
            firstSlot = nullptr;
            tailLink = &firstPage;
            lastPage = nullptr;
        } else {
            firstSlot = next->slots;
        }
        GetAllocator().Deallocate(page);
        firstPage = next;
    }

    void Reset()
    {
        lastPage = nullptr;
        nextSlot = nullptr;
        tailLink = &firstPage;
        firstSlot = nullptr;
    }

    typename std::aligned_storage<sizeof(Allocator), __alignof(Allocator)>::type allocatorStorage;
    Page* firstPage;
    Page** tailLink;
    Page* lastPage;
    Page* freePages;
    Storage* nextSlot;
    Storage* firstSlot;
    unsigned int size;
};

namespace BSContainer {
enum ForEachResult { kContinue, kStop };
}

typedef BSTObjectArena<BSTSmartPointer<BSScript::Object>, BSTObjectArenaScrapAlloc, 32>
    UnregisterObjectArena;

template <class Signature> class BSTThreadScrapFunction;

// src: PC_PDB_2019, in-place storage for the bound-object visitor.
template <>
class __declspec(align(16)) BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)> {
public:
    struct Callable;
    struct Operations {
        Callable* (*copy)(const Callable*, void*);
        Callable* (*move)(Callable*, void*);
        BSContainer::ForEachResult (*invoke)(Callable*, BSScript::Object*&);
        const std::type_info& (*targetType)(const Callable*);
        void (*destroy)(Callable*, bool);
    };

    struct Callable {
        const Operations* operations;
        UnregisterObjectArena* objects;
        struct VisitorScrapAllocator {} allocator;
    };

    explicit BSTThreadScrapFunction(UnregisterObjectArena& objects);

    void Reset() throw()
    {
        if (target)
            target->operations->destroy(target, target != &storage);
    }

private:
    Callable storage;
    Callable* target;
};

typedef BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)> BoundObjectVisitor;
extern const BoundObjectVisitor::Operations DAT_142d934f8;

inline BoundObjectVisitor::BSTThreadScrapFunction(UnregisterObjectArena& objects)
{
    storage.operations = &DAT_142d934f8;
    storage.objects = &objects;
    target = &storage;
}

namespace BSScript {
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLinkedCallback() = 0;
    virtual void TraceStack() = 0;
    virtual void Update(float) = 0;
    virtual void UpdateTasklets(float) = 0;
    virtual void TasksToJobs() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void GetScriptObjectTypeByID() = 0;
    virtual void GetScriptObjectTypeByName() = 0;
    virtual void GetScriptObjectTypeNoLoadByID() = 0;
    virtual void GetScriptObjectTypeNoLoadByName() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void CreateObject() = 0;
    virtual void CreateObjectWithProperties() = 0;
    virtual void InitObjectProperties() = 0;
    virtual void CreateStruct() = 0;
    virtual void CreateArray() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void SetCallableFromTasklets() = 0;
    virtual void SetPropertyCallableFromTasklets() = 0;
    virtual void FindBoundObject() = 0;
    virtual void GetBoundHandle() = 0;
    virtual void ForEachBoundObject(
        uint64_t handle, const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& callback) throw() = 0; // Q14: Bound object enumeration.
};

class IClientVM { public: virtual ~IClientVM(); };
class IStackCallbackSaveInterface { public: virtual ~IStackCallbackSaveInterface(); };
struct StatsEvent;
}

namespace GameScript { struct StatsEvent; }
struct InputEnableLayerDestroyedEvent;
struct PositionPlayerEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESInitScriptEvent;
struct TESResolveNPCTemplatesEvent;
struct TESUniqueIDChangeEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingUnregistrations;
    bool notifying;
};

class BSTSingletonSDMOpStaticBuffer;
template <class T, class Storage>
class BSTSingletonSDM {
    bool singletonInitialized;
};

// src: PC_PDB_2019 0x141372be0, GameVM bases and VM implementation member.
class GameVM :
    public BSScript::IClientVM,
    public BSScript::IStackCallbackSaveInterface,
    public BSTEventSink<BSScript::StatsEvent>,
    public BSTEventSink<InputEnableLayerDestroyedEvent>,
    public BSTEventSink<PositionPlayerEvent>,
    public BSTEventSink<TESFormDeleteEvent>,
    public BSTEventSink<TESFormIDRemapEvent>,
    public BSTEventSink<TESInitScriptEvent>,
    public BSTEventSink<TESResolveNPCTemplatesEvent>,
    public BSTEventSink<TESUniqueIDChangeEvent>,
    public BSTSingletonSDM<GameVM, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<GameScript::StatsEvent> {
public:
    void UnregisterForAllEvents(uint64_t ahObject);
    void UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object>& object) throw(); // Q14: Event registration teardown.

private:
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
};

// src: PC_PDB_2019 0x141372be0
void GameVM::UnregisterForAllEvents(uint64_t ahObject)
{
    UnregisterObjectArena unregisterobjects;
    unregisterobjects.AcquireAllocator();
    BSScript::IVirtualMachine* vm = pImpl.operator->();
    unregisterobjects.Initialize();
    {
        BoundObjectVisitor visitor(unregisterobjects);
        vm->ForEachBoundObject(ahObject, visitor);
        visitor.Reset();
    }

    for (const auto& attachedObject : unregisterobjects) {
        BSTSmartPointer<BSScript::Object> spobj;
        spobj.Attach(attachedObject);
        UnregisterForAllEvents(spobj);
        spobj.Release();
    }

    unregisterobjects.Release();
}
}   // namespace f4m_141372be0
