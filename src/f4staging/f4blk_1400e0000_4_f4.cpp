// src/f4staging/f4blk_1400e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1400e4240
namespace f4m_1400e4240 {
extern __declspec(thread) bool DAT_146a8c6d0;
extern unsigned int DAT_1438cce04;

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class TESForm {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    uint8_t pad08[0x18];
};

class BSHandleRefObject {
public:
    virtual void Release(uint32_t flags);
    virtual void DeleteThis();
    volatile long refCount;
    uint32_t pad0c;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) DeleteThis(); }
};

class TESObjectCELL {
public:
};
uint32_t FUN_1403c2110(TESObjectCELL*);

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad30[0x88];
    TESObjectCELL* pParentCell;
};

class QueuedReference {
public:
    virtual ~QueuedReference();
    uint8_t pad08[0x28];
    volatile long refCount;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long n = _InterlockedDecrement(&refCount);
        if (n == 0)
            delete this;
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); m_pObject = o.m_pObject; }
    NiPointer& operator=(const NiPointer& o)
    {
        if (m_pObject != o.m_pObject) {
            T* pOld = m_pObject;
            m_pObject = o.m_pObject;
            if (m_pObject) m_pObject->IncRefCount();
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iBits = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& o) { this->iBits = o.iBits; }
    BSPointerHandle& operator=(const BSPointerHandle& o) { this->iBits = o.iBits; return *this; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class HandleManager {
public:
    struct Entry {
        volatile uint32_t uiFlags;
        uint32_t uiPad;
        BSHandleRefObject* pObject;
    };
    static Entry* GetEntries();
};
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arSmartPointer)
{
    uint32_t bits = arHandle.iBits;
    if (bits == DAT_1438cce04) {
        arSmartPointer = NiPointer<T>();
        return false;
    }
    uint32_t idx = bits & 0x1FFFFFu;
    uint32_t age = (bits >> 21) & 0x1Fu;
    typename Manager::Entry* entries = Manager::GetEntries();
    if (!entries || idx >= (1u << 21)) {
        arSmartPointer = NiPointer<T>();
        return false;
    }
    typename Manager::Entry& entry = entries[idx];
    uint32_t flags = entry.uiFlags;
    if ((flags & 0x1Fu) != age || !(flags & 0x20u)) {
        arHandle.iBits = DAT_1438cce04;
        arSmartPointer = NiPointer<T>();
        return false;
    }
    BSHandleRefObject* obj = entry.pObject;
    if (!obj) {
        arSmartPointer = NiPointer<T>();
        return false;
    }
    for (int i = 0; i < 4; ++i) {
        if ((entry.uiFlags & 0x1Fu) != age) {
            arSmartPointer = NiPointer<T>();
            return false;
        }
    }
    T* ptr = static_cast<T*>(obj);
    arSmartPointer = NiPointer<T>(ptr);
    return arSmartPointer.m_pObject != 0;
}

template <class K, class V, class KVS> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class KVS, class H, class A, int N> struct BSTScatterTableTraits {};
template <class T> class BSTScatterTableBase;

struct BSTScatterTableIteratorBase {
    ~BSTScatterTableIteratorBase() {}
};

template <class K, class V, class KVS, class H, class A, int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, KVS, H, A, N> > {
public:
    typedef BSTScatterTableEntry<K, V, KVS> Entry;
    struct Iterator : public BSTScatterTableIteratorBase {
        Entry* cur;
        Entry* end;
        Iterator() {}
        Iterator(const Iterator& o) : cur(o.cur), end(o.end) {}
        Iterator& operator=(const Iterator& o) { cur = o.cur; end = o.end; return *this; }
    };
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    Entry* pEntries;
    __forceinline Entry* EndPtr() const { return pEntries ? pEntries + uiCapacity : 0; }
    __forceinline static bool IsEmpty(Entry* apCur, Entry* apEnd)
    {
        return apCur < apEnd && !apCur->next;
    }
    __forceinline Iterator Begin() const
    {
        Entry* p = 0;
        Entry* e = 0;
        if (pEntries) {
            p = pEntries;
            e = pEntries + uiCapacity;
            while (IsEmpty(p, e))
                ++p;
        }
        Iterator it;
        it.cur = p;
        it.end = e;
        return it;
    }
    __forceinline Iterator End() const
    {
        Entry* e = EndPtr();
        Iterator it;
        it.cur = e;
        return it;
    }
    __forceinline Iterator Erase(Iterator& it) { return RemoveAtImpl(it); }
protected:
    Iterator RemoveAtImpl(const Iterator& aIt);
};

template <class K, class V, class KVS, class H, class A, int N>
typename BSTScatterTableBase<BSTScatterTableTraits<K, V, KVS, H, A, N> >::Iterator
BSTScatterTableBase<BSTScatterTableTraits<K, V, KVS, H, A, N> >::RemoveAtImpl(const Iterator& aIt)
{
    Iterator next(aIt);
    Entry* pCur = aIt.cur;
    Entry* pEnd = aIt.end;
    if (pCur && pCur < pEnd && pCur->next) {
        Entry* pSentinel = reinterpret_cast<Entry*>(pad18);
        Entry* pEntriesEnd = pEntries + uiCapacity;
        Entry* pNext = pCur->next;
        if (pNext != pSentinel) {
            pCur->key = pNext->key;
            pCur->value.m_pObject = pNext->value.m_pObject;
            pCur->next = pNext->next;
            pNext->value.m_pObject = 0;
            pNext->next = 0;
            pad08++;
        } else {
            Entry* pPrev = 0;
            for (Entry* p = pEntries; p < pEntriesEnd; ++p) {
                if (p->next == pCur) {
                    pPrev = p;
                    break;
                }
            }
            if (pPrev)
                pPrev->next = pSentinel;
            pCur->value.m_pObject = 0;
            pCur->next = 0;
            pad08++;
            for (Entry* p = pEntries; p < pEntriesEnd; ++p) {
                if (p->next && p->next != pSentinel && p->next == pPrev) {
                    pad10++;
                }
            }
        }
        if (!pCur->next) {
            while (next.cur < next.end && !next.cur->next)
                ++next.cur;
        }
    }
    return next;
}

typedef BSTScatterTableBase<BSTScatterTableTraits<RefHandle, NiPointer<QueuedReference>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<RefHandle>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefHandle, NiPointer<QueuedReference>, BSTScatterTableDefaultKVStorage> >, 8> > RefTable;

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
    void* pAlloc;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char cBuffer[sizeof(T) * N];
        Page* pNext;
    };
    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();
    struct Iterator {
        char* cur;
        Page* page;
        Iterator() {}
        Iterator(char* c, Page* p) : cur(c), page(p) {}
        void Next()
        {
            cur += sizeof(T);
            char* limit = reinterpret_cast<char*>(page) + sizeof(T) * N;
            if (cur >= limit) {
                char* nxt = *reinterpret_cast<char**>(limit);
                page = reinterpret_cast<Page*>(nxt);
                if (nxt)
                    cur = nxt;
            }
        }
    };
    char* EndPos() const
    {
        char* end = pCurrAddPos;
        if (pCurr) {
            char* limit = reinterpret_cast<char*>(pCurr) + sizeof(T) * N;
            if (end >= limit) {
                char* nxt = *reinterpret_cast<char**>(limit);
                if (nxt)
                    end = nxt;
            }
        }
        return end;
    }
    inline Iterator End() const
    {
        return Iterator(EndPos(), 0);
    }
    inline Iterator Begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? End() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
    void Add(const T& v)
    {
        T* p = Reserve();
        if (p)
            new (p) T(v);
    }
    T* Reserve()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr) + sizeof(T) * N) {
            Page* p = pAvail;
            if (p)
                pAvail = p->pNext;
            else
                p = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (p) {
                p->pNext = 0;
                *ppTail = p;
                ppTail = &p->pNext;
                pCurr = p;
            } else {
                p = 0;
                pCurr = 0;
            }
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(p);
            pCurrAddPos = reinterpret_cast<char*>(p);
        }
        ++Size;
        T* r = reinterpret_cast<T*>(pCurrAddPos);
        pCurrAddPos += sizeof(T);
        return r;
    }
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class ModelLoader {
public:
    void CancelReferencesForCell(TESObjectCELL* apCell);
private:
    void CancelReferenceHelper(TESObjectREFR* apRef, RefHandle ahRef, QueuedReference* apQueued);
public:
    uint64_t pad00;
    uint64_t pad08;
    RefTable QueuedReferences;
    uint8_t pad_a[0x68 - 0x10 - sizeof(RefTable)];
    BSReadWriteLock LockReferences;
};

namespace {
struct CancelRefData {
    RefHandle href;
    NiPointer<TESObjectREFR> spref;
    NiPointer<QueuedReference> spQueued;
    CancelRefData(const RefHandle& h, const NiPointer<TESObjectREFR>& r, const NiPointer<QueuedReference>& q)
        : href(h), spref(r), spQueued(q) {}
    CancelRefData(const CancelRefData& o)
        : href(o.href), spref(o.spref), spQueued(o.spQueued) {}
    ~CancelRefData() {}
};
}

// src: PC_PDB_2019 0x1400e4240
void ModelLoader::CancelReferencesForCell(TESObjectCELL* apCell)
{
    if (!apCell)
        return;
    if (!FUN_1403c2110(apCell))
        return;
    BSTObjectArena<CancelRefData, BSTObjectArenaScrapAlloc, 128> canceledRefs;
    {
        BSAutoWriteLock kLock(&LockReferences);
        RefTable::Iterator iterator = QueuedReferences.Begin();
        RefTable::Iterator end = QueuedReferences.End();
        while (iterator.cur != end.cur) {
            RefHandle href;
            NiPointer<QueuedReference> spref;
            if (iterator.cur) {
                href = iterator.cur->key;
                spref = iterator.cur->value;
            }
            NiPointer<TESObjectREFR> ref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, ref);
            if (ref.m_pObject && ref.m_pObject->pParentCell == apCell) {
                canceledRefs.Add(CancelRefData(href, ref, spref));
                iterator = QueuedReferences.Erase(iterator);
                end.cur = QueuedReferences.End().cur;
            } else {
                do {
                    ++iterator.cur;
                } while (iterator.cur < iterator.end && !iterator.cur->next);
            }
        }
    }
    DAT_146a8c6d0 = false;
    BSTObjectArena<CancelRefData, BSTObjectArenaScrapAlloc, 128>::Iterator it = canceledRefs.Begin();
    BSTObjectArena<CancelRefData, BSTObjectArenaScrapAlloc, 128>::Iterator last = canceledRefs.End();
    for (; it.cur != last.cur; it.Next()) {
        CancelRefData* pData = reinterpret_cast<CancelRefData*>(it.cur);
        CancelReferenceHelper(pData->spref.m_pObject, pData->href, pData->spQueued.m_pObject);
    }
    DAT_146a8c6d0 = true;
}
}   // namespace f4m_1400e4240

// @f4 0x1400e4810
namespace f4m_1400e4810 {
class BSReadWriteLock {
  unsigned writerThread;
  volatile unsigned lockCount;

public:
  void UnlockWrite();
};
extern void FUN_141b109b0(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { FUN_141b109b0(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class QueuedReference {
public:
  virtual ~QueuedReference();
  char queueState[0x28];
  volatile long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      delete this;
  }
};
extern void FUN_141b107a0(unsigned *, unsigned, unsigned);
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  void set(T *next) {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        next->AddRef();
      if (old)
        old->Release();
    }
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        next->AddRef();
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap;
typedef BSTHashMap<unsigned, NiPointer<QueuedReference>, BSTDefaultScatterTable>
    QueueTable;

template <>
class BSTHashMap<unsigned, NiPointer<QueuedReference>, BSTDefaultScatterTable> {
public:
  struct Entry {
    unsigned key;
    NiPointer<QueuedReference> value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      QueuedReference *old = value.get();
      next = 0;
      if (old)
        value.~NiPointer<QueuedReference>();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    bool operator==(const Iterator &other) const {
      return current == other.current;
    }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};

struct LoaderState {
  char backgroundState[0x1424];
  unsigned mode;
};
extern LoaderState *DAT_145fff088;
extern float DAT_143845850;

extern __int64 FUN_141b158f0();
extern void FUN_141ca7d50(QueuedReference *);
class ModelLoader {
  char singletonState[8];
  QueueTable QueuedReferences, DelayedQueue;
  BSReadWriteLock LockReferences;

public:
  bool UpdateReferencesToQueue();
};
// src: PC_PDB_2019 0x1400e4810
bool ModelLoader::UpdateReferencesToQueue() {
  __int64 start, budget;
  if (DAT_145fff088->mode != 6) {
    start = FUN_141b158f0();
    budget = static_cast<__int64>(DAT_143845850 * 100000.0f);
  } else {
    start = FUN_141b158f0();
    budget = static_cast<__int64>(DAT_143845850 * 5.0f);
  }
  BSWriteLockGuard guard(LockReferences);
  NiPointer<QueuedReference> ref;
  QueueTable::Iterator first = DelayedQueue.begin();
  QueueTable::Iterator iter = {first.current, first.limit};
  while (iter != DelayedQueue.end() && FUN_141b158f0() - start <= budget) {
    if (iter.current)
      ref.set(iter.current->value.get());
    typedef QueueTable::Entry Entry;
    Entry *const &slot = iter.current;
    Entry *next = slot;
    if (slot) {
      Entry *vacated = slot->next;
      if (vacated) {
        if (vacated == DelayedQueue.sentinel) {
          unsigned hash;
          FUN_141b107a0(&hash, slot->key, 0);
          Entry *previous =
              DelayedQueue.entries + (hash & (DelayedQueue.capacity - 1));
          if (previous != slot) {
            while (previous->next != slot)
              previous = previous->next;
            previous->next = DelayedQueue.sentinel;
          }
          vacated = slot;
          ++next;
        } else {
          slot->key = vacated->key;
          slot->value = vacated->value;
          slot->next = vacated->next;
          if (vacated < slot)
            ++next;
        }
        vacated->clear();
        ++DelayedQueue.freeCount;
      }
      while (QueueTable::isEmpty(next, iter.limit))
        ++next;
    }
    iter.current = next;
    FUN_141ca7d50(ref.get());
  }
  return iter == DelayedQueue.end();
}
}   // namespace f4m_1400e4810
