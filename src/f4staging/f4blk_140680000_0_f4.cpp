// src/f4staging/f4blk_140680000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1406800f0
namespace f4m_1406800f0 {
// BSFaceGenModelMap::GetAt (0x1406800f0): finds a cached face model by name and marks it used.

// A key string built for the lookup through the engine's BSFixedString constructor and destructor.
class KeyString : public BSFixedString
{
public:
    KeyString() {}
    ~KeyString() { FUN_141b41e60(); }

    KeyString* FUN_141b41d40(const char* apString);   // BSFixedString::BSFixedString(const char*), returns this
    void FUN_141b41e60();                       // BSFixedString::~BSFixedString()
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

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

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pOld = m_pObject;
        if (pOld != rhs.m_pObject)
        {
            T* pNew = rhs.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


class BSFaceGenModel : public NiRefObject
{
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

    __forceinline entry_type* FindImpl(const Key& kKey, unsigned int uiHash) const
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

    __forceinline bool GetValue(const Key& kKey, Value& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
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

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class BSFaceGenModelMap
{
public:
    // a map entry: the model, and when it was last handed out
    class Entry : public NiRefObject
    {
    public:
        NiPointer<BSFaceGenModel> spModel;          // 10
        volatile __int64 iLastAccessTime;           // 18

        void Touch() { _InterlockedCompareExchange64(&iLastAccessTime, GetTickCount64(), iLastAccessTime); }
    };

    virtual ~BSFaceGenModelMap();

    bool GetAt(const char* apcKey, NiPointer<BSFaceGenModel>& aspModel);
    __forceinline bool GetEntry(const BSFixedString& kName, NiPointer<Entry>& rspEntry) const
    {
        BSAutoReadLock kLocker(&Lock);
        return Map.GetValue(kName, rspEntry);
    }

    BSTScatterTable<BSFixedString, NiPointer<Entry> > Map;      // 08
    mutable BSReadWriteLock Lock;                               // 30
    bool bHasFaceGenData;                                       // 38
};

// src: PC_PDB_2019 0x1406800f0
bool BSFaceGenModelMap::GetAt(const char* apcKey, NiPointer<BSFaceGenModel>& aspModel)
{
    bool bResult = false;
    if (apcKey && *apcKey)
    {
        NiPointer<Entry> spEntry;
        bool bFound;
        {
            KeyString kKey;
            bFound = GetEntry(*kKey.FUN_141b41d40(apcKey), spEntry);
        }
        if (bFound)
        {
            spEntry->Touch();
            aspModel = spEntry->spModel;
            bHasFaceGenData = true;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1406800f0

// @f4 0x140680260
namespace f4m_140680260 {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& rhs) const { return pString == rhs.pString; }

    const char* pString;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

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

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pOld = m_pObject;
        if (pOld != rhs.m_pObject)
        {
            T* pNew = rhs.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& rhs);

    T* pObject;
};

class BSFaceGenModelMeshData;

class BSFaceGenModel : public NiRefObject
{
public:
    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

    __forceinline entry_type* FindImpl(const Key& kKey, unsigned int uiHash) const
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

    __forceinline bool GetValue(const Key& kKey, Value& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pString, 0);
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

class BSFaceGenModelMap
{
public:
    // a map entry: the model, kept alive while it is handed out
    class Entry : public NiRefObject
    {
    public:
        NiPointer<BSFaceGenModel> spModel;
    };

    virtual ~BSFaceGenModelMap();

    bool GetAt(const char* apName, NiPointer<BSFaceGenModel>& rspModel, BSTSmartPointer<BSFaceGenModelMeshData>& rspMeshData) const;
    __forceinline bool GetEntry(const BSFixedString& kName, NiPointer<Entry>& rspEntry) const
    {
        BSAutoReadLock kLocker(&kLock);
        return kMap.GetValue(kName, rspEntry);
    }

    BSTScatterTable<BSFixedString, NiPointer<Entry> > kMap;
    mutable BSReadWriteLock kLock;
};

// src: PC_PDB_2019 0x140680260
bool BSFaceGenModelMap::GetAt(const char* apName, NiPointer<BSFaceGenModel>& rspModel, BSTSmartPointer<BSFaceGenModelMeshData>& rspMeshData) const
{
    bool bResult = false;
    if (apName && *apName)
    {
        NiPointer<Entry> spEntry;
        bool bFound = GetEntry(BSFixedString(apName), spEntry);
        if (bFound)
        {
            rspModel = spEntry->spModel;
            rspMeshData = rspModel->spMeshData;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140680260

// @f4 0x1406803d0
namespace f4m_1406803d0 {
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

class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
extern BSFixedString &FUN_141b41ed0(BSFixedString *self,
                                    const BSFixedString &aRhs);
extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      DeleteThis();
  }
};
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
template <class K, class V, class Policy> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      auto *old = value.get();
      next = 0;
      if (old)
        value.~V();
      key.~K();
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

class BSFaceGenModelMap {
  class Entry : public NiRefObject {
  public:
    NiRefObject *model;
  };
  typedef BSTHashMap<BSFixedString, NiPointer<Entry>, BSTDefaultScatterTable>
      ModelTable;
  ModelTable Map;
  BSReadWriteLock Lock;
  bool bHasFaceGenData;

public:
  void RemoveAllUnusedModels();
};

// src: PC_PDB_2019 0x1406803d0
void BSFaceGenModelMap::RemoveAllUnusedModels() {
  NiPointer<Entry> model;
  BSWriteLockGuard guard(Lock);
  ModelTable::Iterator first = Map.begin();
  ModelTable::Iterator iter = {first.current, first.limit};
  while (iter != Map.end()) {
    if (iter.current)
      model.set(iter.current->value.get());
    if (model.get()->model->references == 1) {
      typedef ModelTable::Entry Bucket;
      Bucket *const &slot = iter.current;
      Bucket *next = slot;
      if (slot) {
        Bucket *vacated = slot->next;
        if (vacated) {
          if (vacated == Map.sentinel) {
            unsigned hash;
            FUN_141b10830(
                hash, reinterpret_cast<unsigned __int64>(slot->key.data), 0);
            Bucket *previous = Map.entries + (hash & (Map.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = Map.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            FUN_141b41ed0(&slot->key, vacated->key);
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++Map.freeCount;
        }
        while (ModelTable::isEmpty(next, iter.limit))
          ++next;
      }
      iter.current = next;
    } else {
      do {
        ++iter.current;
      } while (ModelTable::isEmpty(iter.current, iter.limit));
    }
  }
}
}   // namespace f4m_1406803d0

// @f4 0x1406806a0
namespace f4m_1406806a0 {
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

class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
extern BSFixedString &FUN_141b41ed0(BSFixedString *self,
                                    const BSFixedString &aRhs);
extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      DeleteThis();
  }
};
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
template <class K, class V, class Policy> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      auto *old = value.get();
      next = 0;
      if (old)
        value.~V();
      key.~K();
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

class BSFaceGenModel : public NiRefObject {
public:
};
extern void FUN_14067f080(BSFaceGenModel *self);

class BSFaceGenModelMap {
  class Entry : public NiRefObject {
  public:
    BSFaceGenModel *model;
  };
  typedef BSTHashMap<BSFixedString, NiPointer<Entry>, BSTDefaultScatterTable>
      ModelTable;
  ModelTable Map;
  BSReadWriteLock Lock;
  bool bHasFaceGenData;

public:
  void UnloadAllMeshData();
};

// src: PC_PDB_2019 0x1406806a0
void BSFaceGenModelMap::UnloadAllMeshData() {
  NiPointer<Entry> model;
  BSWriteLockGuard guard(Lock);
  ModelTable::Iterator first = Map.begin();
  ModelTable::Iterator iter = {first.current, first.limit};
  while (iter != Map.end()) {
    if (iter.current)
      model.set(iter.current->value.get());
    if (model.get() && model.get()->model && (unsigned)model.get()->model->references > 1) {
      FUN_14067f080(model.get()->model);
      do {
        ++iter.current;
      } while (ModelTable::isEmpty(iter.current, iter.limit));
    } else {
      typedef ModelTable::Entry Bucket;
      Bucket *const &slot = iter.current;
      Bucket *next = slot;
      if (slot) {
        Bucket *vacated = slot->next;
        if (vacated) {
          if (vacated == Map.sentinel) {
            unsigned hash;
            FUN_141b10830(
                hash, reinterpret_cast<unsigned __int64>(slot->key.data), 0);
            Bucket *previous = Map.entries + (hash & (Map.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = Map.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            FUN_141b41ed0(&slot->key, vacated->key);
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++Map.freeCount;
        }
        while (ModelTable::isEmpty(next, iter.limit))
          ++next;
      }
      iter.current = next;
    }
  }
}
}   // namespace f4m_1406806a0

// @f4 0x140680920
namespace f4m_140680920 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSReadWriteLock_140680920
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140680920
{
    explicit BSAutoWriteLock_140680920(BSReadWriteLock_140680920* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140680920() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140680920* lock;
};

struct HashEntry;
struct RefPtr_140680d40;

struct HashTable
{
    // size 0x28 (lock follows in Owner)
    bool Get(HashEntry* entries, uint32_t hash, const uint64_t* key, RefPtr_140680d40& out);

    char pad00[0x20];
    HashEntry* entries;             // 0x20
};

struct Owner_140680920
{
    bool FUN_140680920(const uint64_t* key, RefPtr_140680d40& out);

    char pad00[8];
    HashTable table;                // 0x08
    BSReadWriteLock_140680920 lock; // 0x30
};

bool Owner_140680920::FUN_140680920(const uint64_t* key, RefPtr_140680d40& out)
{
    BSAutoWriteLock_140680920 guard(&lock);
    HashTable* t = &table;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return t->Get(t->entries, hash, key, out);
}
}   // namespace f4m_140680920

// @f4 0x1406809b0
namespace f4m_1406809b0 {
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);
bool FUN_1406820d0(void* object, void* key, void* value);

struct ScopedWriteLock_1406809b0 {
    ScopedWriteLock_1406809b0(void* lock) : held(lock)
    {
        FUN_141b109b0(lock);
    }

    ~ScopedWriteLock_1406809b0()
    {
        if (held != 0)
            FUN_141b10c00(held);
    }

    void* held;
};

struct Owner_1406809b0 {
    uint8_t unk00[0x8];
    uint8_t table[0x28];
    uint8_t lock[0x8];
};

bool FUN_1406809b0(Owner_1406809b0* owner, void* key, void* value)
{
    ScopedWriteLock_1406809b0 scope(owner->lock);
    return FUN_1406820d0(owner->table, key, value);
}
}   // namespace f4m_1406809b0

// @f4 0x140680c10
namespace f4m_140680c10 {
extern void FUN_141b41e60(void* str);

struct FixedStr_140680c10 {
    uint64_t data;
    __forceinline ~FixedStr_140680c10() {
        FUN_141b41e60(this);
    }
};
struct RefObj_140680c10 {
    virtual ~RefObj_140680c10();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140680c10 {
    RefObj_140680c10* ptr;

    __forceinline ~NiPtr_140680c10() {
        RefObj_140680c10* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_140680c10 {
    FixedStr_140680c10 key;
    NiPtr_140680c10 value;
    ScatterEntry_140680c10* next;

    __forceinline ~ScatterEntry_140680c10() {
        next = 0;
    }
};

struct AlwaysMatch_140680c10 {};

struct ScatterTable_140680c10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140680c10* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140680c10* entries, uint32_t hash, const FixedStr_140680c10* key, AlwaysMatch_140680c10* pred);
};

// src: PC_PDB_2019 0x140680c10
bool ScatterTable_140680c10::ConditionalRemoveAt(ScatterEntry_140680c10* entries, uint32_t hash, const FixedStr_140680c10* key, AlwaysMatch_140680c10* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140680c10* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140680c10* prev = 0;
            do {
                if (cur->key.data == key->data) {
                    ScatterEntry_140680c10* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140680c10();
                    } else {
                        cur->~ScatterEntry_140680c10();
                        memcpy_s(cur, sizeof(ScatterEntry_140680c10), next, sizeof(ScatterEntry_140680c10));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140680c10

// @f4 0x140680de0
namespace f4m_140680de0 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            held->DecRefCount();
        }
    }

    T* object;
};

namespace BSFaceGenModelMap {
// src: PC_PDB_2019
class Entry : public NiRefObject {
};
}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x140680de0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<BSFixedString, NiPointer<BSFaceGenModelMap::Entry>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<BSFixedString, NiPointer<BSFaceGenModelMap::Entry>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    void (&functor)(BSFixedString const&, NiPointer<BSFaceGenModelMap::Entry> const&), bool freeEntries);
}   // namespace f4m_140680de0
