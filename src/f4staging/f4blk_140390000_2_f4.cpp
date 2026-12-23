// src/f4staging/f4blk_140390000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include "BSReadWriteLock.h"

// @f4 0x1403922a0
namespace f4m_1403922a0 {
// src: PC_PDB_2019 0x1403922a0 (function name, parameter and the local)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

class CellLoaderTask;
class ExteriorCellLoader;
class QueuedFile;
class TESObjectCELL;
class TESWorldSpace;

// src: PC_PDB_2019 0x141b109b0, 0x141b10c00; src: PDB 1.10.155 (its members). The kit's BSReadWriteLock.h declares no methods, so this
// private stand-in of that flag-only header carries the PDB's members and the two methods this function calls.
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (the write-lock policy: its two static members)
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// the thread-local iteration flag of ExteriorCellLoader.cpp (bExteriorCellIteration, src: PDB 1.10.155)
extern __declspec(thread) bool DAT_146a8c708;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (namespace, the generators and the CRC templates over them)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiInit);

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned int*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (the enumeration, the enumerators the code passes)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7
};

// src: PDB 1.10.155 (the members, the inlined reference counting)
class IOTask
{
public:
    virtual ~IOTask();
    virtual bool GetDescription(char* apBuffer, unsigned int auiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE aeState, void* apData);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(unsigned int aePriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        unsigned int iCount = _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount));
        if (iCount == 0) delete this;
    }

    unsigned __int64 iKey;             // 08
    IOTask* pLeft;                     // 10
    IOTask* pRight;                    // 18
    IOTask** ppRoot;                   // 20
    unsigned __int64 uiParentAndBlack; // 28
    int iRefCount;                   // 30
    BS_TASK_STATE eState;              // 34
    const bool bPausable;              // 38
};

// src: PDB 1.10.155 (members, the assignments, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject) pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = apObject;
            if (apObject) apObject->IncRefCount();
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// src: PDB 1.10.155 (struct, members)
struct CELL_LOAD_DATA
{
    TESWorldSpace* pWorld; // 00
    TESObjectCELL* pCell;  // 08
    int iX;                // 10
    int iY;                // 14
    unsigned int uiState;  // 18
    bool bFull3D;          // 1c
    bool bInterior;        // 1d
    bool bPreload;         // 1e
};

// src: PDB 1.10.155 (base, members, virtual slot 6)
class CellLoaderTask : public IOTask
{
public:
    virtual ~CellLoaderTask();
    virtual void PostProcess();

    CELL_LOAD_DATA CellData;             // 40
    ExteriorCellLoader* pLoader;         // 60
    NiPointer<QueuedFile> spAuxLoadTask; // 68
};

// src: PC_PDB_2019 0x141ca35a0; src: PDB 1.10.155 (class)
class IOManager
{
public:
    bool TryCancelTask(IOTask* apTask, void* apData);
};

// a .data global with no name in the shared map: the IO manager (pIOManager, src: PDB 1.10.155)
extern IOManager* DAT_145fff088;

// src: PDB 1.10.155 (struct BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;   // 00
    TStored Value; // 08
    BSTScatterTableEntry* pNext; // 10

    // src: PC_PDB_2019 0x140394c20
    ~BSTScatterTableEntry() { pNext = 0; }
    const BSTScatterTableEntry& operator=(const BSTScatterTableEntry& arOther);
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const { return BSCRC32::CRC(arKey, 0); }
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;     // 04
    unsigned int uiFree;     // 08
    unsigned int uiLastFree; // 0c
    EntryType* pTerminator;  // 10
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the iterators, begin, end, the member and the table member)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apTable, unsigned int auiSize)
        {
            EntryType* pFirst = 0;
            EntryType* pBound = 0;
            if (apTable)
            {
                pBound = apTable + auiSize;
                pFirst = apTable;
                while (IsEmpty(pFirst, pBound)) ++pFirst;
            }
            pCurr = pFirst;
            pEnd = pBound;
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd) {}
        bool IsEmptySlot() const { return IsEmpty(pCurr, pEnd); }
        static bool IsEmpty(const EntryType* cur, const EntryType* end) { return cur < end && cur->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do { ++pCurr; } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }
        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() {}
        Iterator(EntryType* apTable, unsigned int auiSize) : ConstIterator(apTable, auiSize) {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}
        EntryType* operator->() const { return this->pCurr; }
        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

    Iterator begin() { return Iterator(pTable, this->uiSize); }
    Iterator end() { return Iterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }

    EntryType* pTable; // 20
};

// src: PDB 1.10.155 (class template BSTScatterTable over the traits)
template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, begin, end and RemoveAt over an iterator)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::Iterator Iterator;
    typedef typename TTraits::TableType::EntryType EntryType;
    Iterator begin() { return TTraits::TableType::begin(); }
    Iterator end() { return TTraits::TableType::end(); }
    __forceinline void RemoveAt(Iterator& iter)
    {
    EntryType* pCurr = iter.pCurr;
    if (pCurr)
    {
    EntryType* pNext = pCurr->pNext;
    if (pNext)
    {
        EntryType* pFree;
        if (pNext == this->pTerminator)
        {
            unsigned int uiHash = this->Hash(pCurr->Key);
            EntryType* pEntry = this->pTable + (uiHash & (this->uiSize - 1));
            if (pEntry != pCurr)
            {
                while (pEntry->pNext != pCurr) pEntry = pEntry->pNext;
                pEntry->pNext = this->pTerminator;
            }
            pFree = pCurr;
            ++pCurr;
        }
        else
        {
            *pCurr = *pNext;
            if (pNext < pCurr) ++pCurr;
            pFree = pNext;
        }
        pFree->~EntryType();
        ++this->uiFree;
    }
    while (ConstIterator::IsEmpty(pCurr, iter.pEnd)) ++pCurr;
    }
    iter.pCurr = pCurr;
    }
};

// src: PDB 1.10.155 (class template BSTHashMap)
template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class; the size, 0x38)
class ExteriorCellLoader
{
public:
    unsigned int TryCancelTasks();

    BSReadWriteLock MapLock; // 00
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> QueuedCellMap; // 08
};

// src: PC_PDB_2019 0x1403922a0
unsigned int ExteriorCellLoader::TryCancelTasks()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(MapLock);
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable>::Iterator iter = QueuedCellMap.begin();
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable>::EntryType*& pIterCurr = iter.pCurr;
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable>::Iterator iterEnd = QueuedCellMap.end();
    unsigned int uiRemainingCount = 0;
    NiPointer<CellLoaderTask> spTask;
    DAT_146a8c708 = true;
    for (; pIterCurr != iterEnd.pCurr;)
    {
        if (pIterCurr)
            spTask = pIterCurr->Value;
        if (_InterlockedCompareExchange(reinterpret_cast<long*>(&spTask->CellData.uiState), BS_TASK_STATE_CANCELED, BS_TASK_STATE_PENDING) == BS_TASK_STATE_PENDING &&
            DAT_145fff088->TryCancelTask(spTask, 0))
        {
            QueuedCellMap.RemoveAt(iter);
        }
        else
        {
            ++iter;
            ++uiRemainingCount;
        }
    }
    DAT_146a8c708 = false;
    return uiRemainingCount;
}
}   // namespace f4m_1403922a0

// @f4 0x140392500
namespace f4m_140392500 {
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock *l) : lock(l) { lock->LockForWrite(); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class BSReadLockGuard {
  BSReadWriteLock *lock;

public:
  BSReadLockGuard(BSReadWriteLock *l) : lock(l) { lock->LockForRead(); }
  ~BSReadLockGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class IOManager;
class IOTask {
public:
  virtual ~IOTask();
  virtual bool GetDescription(char *, unsigned) const;
  virtual bool Process();
  virtual void OnProcessComplete();
  virtual void Cancel(int, void *);
  virtual void PostProcess();
  // This slot runs on each completed task before removal.
  virtual void Finalize();
  unsigned __int64 iKey;
  IOTask *pLeft, *pRight, **ppRoot;
  unsigned __int64 uiParentAndBlack;
  long iRefCount;
  int eState;
  bool bPausable;
  void AddRef() { _InterlockedIncrement(&iRefCount); }
  void Release() {
    long remaining = _InterlockedDecrement(&iRefCount);
    if (!remaining)
      delete this;
  }
};
class CellLoaderTask : public IOTask {
public:
  void *world;
  TESForm *cell;
  int cellX, cellY;
  long state;
  bool completed, interior;
  unsigned Key() const {
    unsigned key = 0;
    if (interior) {
      if (cell)
        key = cell->iFormID;
    } else {
      key = (static_cast<unsigned>(cellX) << 16) |
            static_cast<unsigned short>(cellY);
    }
    return key;
  }
};
class IOManager {
public:
  void WaitForTask(IOTask *apTask);
};
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}
extern IOManager *DAT_145fff088;
extern __declspec(thread) bool DAT_146a8c708;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    T *task = ptr;
    if (task)
      task->AddRef();
    ptr = task;
  }
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *next = other.ptr;
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        next->AddRef();
      if (old)
        old->Release();
    }
    return *this;
  }
};

struct Entry {
  unsigned key;
  NiPointer<CellLoaderTask> value;
  Entry *next;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct ScatterIteratorBase {
  ~ScatterIteratorBase() {}
};
struct Cursor : ScatterIteratorBase {
  Entry *p, *limit;
  Cursor(Entry *cur, Entry *end) : p(cur), limit(end) {}
  bool GetValue(NiPointer<CellLoaderTask> &task) const {
    if (!p)
      return false;
    task = p->value;
    return true;
  }
  Cursor &operator++() {
    do {
      ++p;
    } while (IsEmpty(p, limit));
    return *this;
  }
};

class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage)
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs)
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena();

  const_iterator end() const {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pEnd) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  __forceinline Page *AllocatePage() {
    Page *pPage = pFree;
    if (pPage)
      pFree = pPage->pNext;
    else
      pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (pPage) {
      pPage->pNext = 0;
      *ppNext = pPage;
      ppNext = &pPage->pNext;
      return pPage;
    } else {
      return 0;
    }
  }

public:
  __forceinline void push_back(const T &arItem) {
    if (!pTail || reinterpret_cast<char *>(pEnd) ==
                      pTail->buffer + sizeof(pTail->buffer)) {
      Page *pPage = AllocatePage();
      if (pPage)
        pTail = pPage;
      else
        pTail = 0;
      if (!pBegin)
        pBegin = reinterpret_cast<T *>(pTail);
      pEnd = reinterpret_cast<T *>(pTail);
    }
    ++uiSize;
    T *pItem = pEnd++;
    if (pItem)
      new (pItem) T(arItem);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};
typedef NiPointer<CellLoaderTask> TaskPtr;
typedef BSTObjectArena<TaskPtr, BSTObjectArenaScrapAlloc, 64> TaskArena;
// Both arena destructors call the same cleanup with the arena as the sole
// argument.
extern void FUN_140394940(TaskArena *);
template <> inline TaskArena::~BSTObjectArena() { FUN_140394940(this); }
struct QueuedCellTable {
  void *policyData;
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  Cursor begin() {
    Entry *current = 0, *last = 0;
    if (pTable) {
      last = pTable + capacity;
      current = Seek(pTable, last);
    }
    return Cursor(current, last);
  }
  Entry *end() { return pTable ? pTable + capacity : 0; }
  __forceinline void Remove(unsigned key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    if (!pTable)
      return;
    Entry *entry = pTable + (hash & (capacity - 1));
    if (!entry->next)
      return;
    Entry *prev = 0;
    do {
      // A matching key exits the chain scan directly into removal.
      if (entry->key == key)
        goto found;
      prev = entry;
      entry = entry->next;
    } while (entry != sentinel);
    return;
  found:
    Entry *successor = entry->next;
    if (successor == sentinel) {
      if (prev)
        prev->next = sentinel;
      CellLoaderTask *old = entry->value.ptr;
      entry->next = 0;
      if (old)
        old->Release();
    } else {
      CellLoaderTask *old = entry->value.ptr;
      entry->next = 0;
      if (old)
        old->Release();
      memcpy_s(entry, sizeof(Entry), successor, sizeof(Entry));
      successor->next = 0;
    }
    ++freeCount;
  }
};
struct ExteriorCellLoader {
  BSReadWriteLock MapLock;
  QueuedCellTable QueuedCellMap;
  void WaitForTasks();
};
// src: PC_PDB_2019 0x140392500
void ExteriorCellLoader::WaitForTasks() {
  TaskArena taskA;
  TaskArena delayedremoveA;
  {
    BSReadLockGuard guard(&MapLock);
    Cursor iter = QueuedCellMap.begin();
    Entry *last = QueuedCellMap.end();
    TaskPtr task;
    for (; iter.p != last; ++iter) {
      iter.GetValue(task);
      taskA.push_back(task);
    }
  }
  for (TaskArena::const_iterator it = taskA.begin(), last = taskA.end();
       it != last; ++it) {
    TaskPtr task(*it);
    DAT_145fff088->WaitForTask(task.ptr);
    long state = _InterlockedCompareExchange(&task.ptr->state, 3, 2);
    if (state == 2 || state == 3)
      delayedremoveA.push_back(task);
  }
  BSWriteLockGuard guard(&MapLock);
  DAT_146a8c708 = true;
  for (TaskArena::const_iterator it = delayedremoveA.begin(),
                                 last = delayedremoveA.end();
       it != last; ++it) {
    TaskPtr task(*it);
    task.ptr->Finalize();
    QueuedCellMap.Remove(task.ptr->Key());
  }
  DAT_146a8c708 = false;
}
}   // namespace f4m_140392500

// @f4 0x140392af0
namespace f4m_140392af0 {
extern __declspec(thread) bool DAT_146a8c708;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

class TESWorldSpace;
class TESObjectCELL;
class QueuedFile;
class ExteriorCellLoader;

// src: PC_PDB_2019 IOTask
class IOTask {
public:
    virtual ~IOTask() {}
    virtual void vf01() {}
    virtual void vf02() {}
    virtual void vf03() {}
    virtual void vf04() {}
    virtual void vf05() {}
    virtual void vf06() {}

    void IncRefCount() {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount() {
        unsigned int uiRef = (unsigned int)_InterlockedDecrement(&iRefCount);
        if (uiRef == 0) {
            delete this;
        }
    }

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
    unsigned int eState;
    bool bPausable;
};

// src: PC_PDB_2019 CELL_LOAD_DATA
struct CELL_LOAD_DATA {
    TESWorldSpace* pWorld;
    TESObjectCELL* pCell;
    int iX;
    int iY;
    unsigned int uiState;
    bool bFull3D;
    bool bInterior;
    bool bPreload;
};

// src: PC_PDB_2019 CellLoaderTask
class CellLoaderTask : public IOTask {
public:
    CELL_LOAD_DATA CellData;
    ExteriorCellLoader* pLoader;
    QueuedFile* spAuxLoadTask;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        T* pObject = m_pObject;
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject) {
                apObject->IncRefCount();
            }
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arRhs) {
        T* pOld = m_pObject;
        T* pNew = arRhs.m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;

    ~BSTScatterTableEntry() {
        pNext = 0;
    }
};

struct BSTScatterTableIteratorBase {
    ~BSTScatterTableIteratorBase() {}
};

template <class K, class V>
class BSTScatterTable {
public:
    typedef BSTScatterTableEntry<K, V> EntryType;

    struct Iterator : public BSTScatterTableIteratorBase {
        EntryType* pCurr;
        EntryType* pEnd;

        Iterator(EntryType* apCurr, EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const Iterator& arRhs) const {
            return pCurr != arRhs.pCurr;
        }

        __forceinline Iterator& operator++() {
            EntryType* pNext = pCurr;
            do {
                ++pNext;
            } while (pNext < pEnd && pNext->pNext == 0);
            pCurr = pNext;
            return *this;
        }
    };

    static bool IsEmpty(const EntryType* apCurr, const EntryType* apEnd) {
        return apCurr < apEnd && apCurr->pNext == 0;
    }

    __forceinline Iterator begin() {
        EntryType* pFirst = 0;
        EntryType* pBound = 0;
        if (pEntries) {
            pBound = pEntries + uiSize;
            pFirst = pEntries;
            while (IsEmpty(pFirst, pBound)) {
                ++pFirst;
            }
        }
        return Iterator(pFirst, pBound);
    }

    __forceinline Iterator end() {
        EntryType* pBound = pEntries ? pEntries + uiSize : 0;
        return Iterator(pBound, pBound);
    }

    __forceinline void RemoveAt(Iterator& arIter) {
        EntryType* pEntry = arIter.pCurr;
        EntryType* pNextCurr = pEntry;
        if (pEntry) {
            EntryType* pNext = pEntry->pNext;
            if (pNext) {
                if (pNext == pSentinel) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->key, 0);
                    EntryType* pBucket = pEntries + (uiHash & (uiSize - 1));
                    if (pBucket != pEntry) {
                        while (pBucket->pNext != pEntry) {
                            pBucket = pBucket->pNext;
                        }
                        pBucket->pNext = pSentinel;
                    }
                    pNext = pEntry;
                    pNextCurr = pEntry + 1;
                } else {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    if (pNext < pEntry) {
                        pNextCurr = pEntry + 1;
                    }
                }
                pNext->~EntryType();
                ++uiFreeCount;
            }
            while (IsEmpty(pNextCurr, arIter.pEnd)) {
                ++pNextCurr;
            }
        }
        arIter.pCurr = pNextCurr;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    EntryType* pSentinel;
    uint64_t pad20;
    EntryType* pEntries;
};

struct BSAutoWriteLock {
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) {
        pLock->LockForWrite();
    }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }
};

// src: PC_PDB_2019 ExteriorCellLoader
class ExteriorCellLoader {
public:
    // src: PC_PDB_2019 0x140392af0
    void PostProcessCompletedTasks();

    BSReadWriteLock MapLock;
    BSTScatterTable<unsigned int, NiPointer<CellLoaderTask> > QueuedCellMap;
};

void ExteriorCellLoader::PostProcessCompletedTasks() {
    BSAutoWriteLock kLock(&MapLock);
    BSTScatterTable<unsigned int, NiPointer<CellLoaderTask> >::Iterator iter = QueuedCellMap.begin();
    BSTScatterTable<unsigned int, NiPointer<CellLoaderTask> >::Iterator kEnd = QueuedCellMap.end();
    NiPointer<CellLoaderTask> spTask;
    DAT_146a8c708 = true;
    while (iter != kEnd) {
        if (iter.pCurr) {
            spTask = iter.pCurr->value.m_pObject;
        }
        unsigned int uiPrev = (unsigned int)_InterlockedCompareExchange((long*)&spTask->CellData.uiState, 3, 2);
        switch (uiPrev) {
        case 2:
        case 3:
            spTask->vf06();
            QueuedCellMap.RemoveAt(iter);
            break;
        default:
            ++iter;
            break;
        }
    }
    DAT_146a8c708 = false;
}
}   // namespace f4m_140392af0

// @f4 0x140392da0
namespace f4m_140392da0 {
extern __declspec(thread) bool DAT_146a8c708;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Destroy()
    {
        next = 0;
        second.~V();
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class CellLoaderTask {
public:
    virtual ~CellLoaderTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&iRefCount);
        if (!count)
            delete this;
        return count;
    }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long iRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other)
    {
        T* object = m_pObject;
        T* target = other.m_pObject;
        if (object != target) {
            if (target)
                target->IncRefCount();
            m_pObject = target;
            if (object)
                object->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pOther)
    {
        T* object = m_pObject;
        if (object != pOther) {
            if (pOther)
                pOther->IncRefCount();
            m_pObject = pOther;
            if (object)
                object->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class ExteriorCellLoader {
public:
    void RemoveCell(short aiCellX, short aiCellY);

    mutable BSReadWriteLock MapLock;
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> QueuedCellMap;
};

// src: PC_PDB_2019 0x140392da0
void ExteriorCellLoader::RemoveCell(short aiCellX, short aiCellY)
{
    if (!DAT_146a8c708) {
        BSAutoWriteLock lock(MapLock);
        unsigned int ikey = (aiCellX << 16) | static_cast<unsigned short>(aiCellY);
        QueuedCellMap.RemoveAt(ikey);
    }
}
}   // namespace f4m_140392da0

// @f4 0x140392e40
namespace f4m_140392e40 {
extern __declspec(thread) bool DAT_146a8c708;

namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

class BSReadWriteLock {
    unsigned int owningThread;
    unsigned int lockCount;
public:
    void LockForWrite();
    void UnlockWrite();
};

template<class LockType> struct BSAutoLockWriteLockPolicy {
    static void Lock(LockType& lock) { lock.LockForWrite(); }
    static void Unlock(LockType& lock) { lock.UnlockWrite(); }
};

class CellLoaderTask {
    void *unk08, *unk10, *unk18, *unk20, *unk28;
    long refCount;
public:
    virtual ~CellLoaderTask();
    void DecRefCount() { if (_InterlockedDecrement(&refCount) == 0) delete this; }
};
template<class T> class NiPointer {
    T* m_pObject;
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};
struct BSTScatterTableDefaultKVStorage;
template<class K> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int GetHash(const K& key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};
template<class E> struct BSTScatterTableHeapAllocator;
template<class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef H HashPolicy;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template<class T> class BSTScatterTableKernel {
    unsigned int unk00, capacity, freeCount, freeOffset;
    typename T::Entry* sentinel;
    void* unk18;
    typename T::Entry* entries;
public:
    struct AlwaysMatchFunctor { template<class V> bool operator()(V&) const { return true; } };
    template<class F> bool ConditionalRemoveAt(typename T::Entry* table, unsigned int hash, const typename T::Key& key, F& match) {
        if (!table) return false;
        typename T::Entry* entry = &table[hash & (capacity - 1)];
        if (!entry->next) return false;
        typename T::Entry* prev = 0;
        while (entry->key != key) {
            prev = entry;
            entry = entry->next;
            if (entry == sentinel) return false;
        }
        if (!match(entry->value)) return false;
        typename T::Entry* next = entry->next;
        typedef typename T::Entry Entry;
        if (next == sentinel) {
            if (prev) prev->next = sentinel;
            entry->next = 0;
            entry->~Entry();
        } else {
            entry->next = 0;
            entry->~Entry();
            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
            next->next = 0;
        }
        ++freeCount;
        return true;
    }
    bool RemoveAt(typename T::Entry* table, unsigned int hash, const typename T::Key& key) {
        AlwaysMatchFunctor match;
        return ConditionalRemoveAt(table, hash, key, match);
    }
    bool RemoveImpl(const typename T::Key& key) {
        return RemoveAt(entries, T::HashPolicy::GetHash(key), key);
    }
};

typedef BSTScatterTableDefaultKVStorage Storage;
typedef NiPointer<CellLoaderTask> TaskPtr;
typedef BSTScatterTableEntry<unsigned int, TaskPtr, Storage> CellEntry;
typedef BSTScatterTableTraits<unsigned int, TaskPtr, Storage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<CellEntry>, 8> CellTraits;
class ExteriorCellLoader {
    BSReadWriteLock MapLock;
    struct {
        void* unk00;
        BSTScatterTableKernel<CellTraits> kernel;
    } QueuedCellMap;
public:
    void RemoveCell(unsigned int auiInteriorID);
};

// src: PC_PDB_2019 0x140392e40
void ExteriorCellLoader::RemoveCell(const unsigned int auiInteriorID) {
    if (DAT_146a8c708) return;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(MapLock);
    QueuedCellMap.kernel.RemoveImpl(auiInteriorID);
}
}   // namespace f4m_140392e40
