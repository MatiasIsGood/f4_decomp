// src/f4staging/f4blk_1412d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1412d6160
namespace f4m_1412d6160 {
class BSFixedString {
public:
  BSFixedString(const BSFixedString &);
  const char *text;
};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
extern void FUN_1412df790(void *);
extern void *FUN_1412dcd10(void *, void *);

inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refs);
  }
  ~BSTSmartPointer() {
    if (ptr && !_InterlockedDecrement(&ptr->refs)) {
      T *dead = ptr;
      dead->~T();
      FUN_141b0f2e0(GetMemoryManager(), dead, false);
    }
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *fresh = rhs.ptr;
      if (fresh)
        _InterlockedIncrement(&fresh->refs);
      T *old = ptr;
      if (old && !_InterlockedDecrement(&old->refs)) {
        old->~T();
        FUN_141b0f2e0(GetMemoryManager(), old, false);
      }
      ptr = fresh;
    }
    return *this;
  }
  void reset(T *fresh) {
    T *old = ptr;
    if (fresh != old) {
      if (fresh)
        _InterlockedIncrement(&fresh->refs);
      ptr = fresh;
      if (old && !_InterlockedDecrement(&old->refs)) {
        old->~T();
        FUN_141b0f2e0(GetMemoryManager(), old, false);
      }
    }
  }
};
struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  void create(const K &k, const V &v, BSTScatterTableEntry *link) {
    key = k;
    new (&value) V(v);
    next = link;
  }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef BSTScatterTableEntry<K, V, S> Entry;
  typedef K Key;
  typedef V Value;
};
extern void *FUN_1412ded80(void *, void *);
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Key Key;
  typedef typename Traits::Value Value;
  unsigned metadata, size, available, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned __int64 reserved;
  struct NoOpPreviousValueFunctor {};
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const Key &key, const Value &v,
             Previous &) {
    if (!table)
      return false;
    Entry *bucket = table + (hash & (size - 1));
    if (!bucket->next) {
      bucket->create(key, v, sentinel);
      --available;
      return true;
    }
    for (Entry *entry = bucket; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value.reset(v.ptr);
        return true;
      }
    }
    Entry *free = static_cast<Entry *>(FUN_1412ded80(this, table));
    if (!free)
      return false;
    unsigned homeHash;
    FUN_141b107a0(homeHash, bucket->key, 0);
    Entry *home = table + (homeHash & (size - 1));
    if (bucket == home) {
      free->create(key, v, bucket->next);
      bucket->next = free;
    } else {
      while (home->next != bucket)
        home = home->next;
      memcpy_s(free, sizeof(Entry), bucket, sizeof(Entry));
      home->next = free;
      bucket->create(key, v, sentinel);
    }
    return true;
  }
  const Entry *Find(const Entry *table, unsigned hash, const Key &key) const {
    const Entry *found = 0;
    if (table) {
      const Entry *e = table + (hash & (size - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  bool GetAt(const Key &key, Value &out) const {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    const Entry *found = Find(entries, hash, key);
    const bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};
namespace GameScript {
class FragmentSystem {
public:
  struct Fragment {
    long refs;
    BSFixedString objectName, functionName;
    Fragment(const BSFixedString &object, const BSFixedString &function)
        : refs(0), objectName(object), functionName(function) {}
    static void *operator new(size_t size) throw() {
      return FUN_141b0efd0(GetMemoryManager(), size, 0, false);
    }
  };
  class BeginEndFragments {
  public:
    long refs;
    Fragment *begin, *end;
    BeginEndFragments() : refs(0), begin(0), end(0) {}
    ~BeginEndFragments();
    static void *operator new(size_t size) throw() {
      return FUN_141b0efd0(GetMemoryManager(), size, 0, false);
    }
  };
  typedef BSTSmartPointer<BeginEndFragments> PhaseRef;
  typedef BSTScatterTableEntry<unsigned, PhaseRef,
                               BSTScatterTableDefaultKVStorage>
      PhaseEntry;
  typedef BSTScatterTableTraits<unsigned, PhaseRef,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<unsigned>,
                                BSTScatterTableHeapAllocator<PhaseEntry>, 8>
      PhaseTraits;
  typedef BSTScatterTableKernel<PhaseTraits> PhaseMap;
  struct SceneFragments {
    long refs;
    char sceneData[76];
    PhaseMap phases;
    ~SceneFragments();
  };
  void SetScenePhaseEndFragment(unsigned, unsigned, const BSFixedString &,
                                const BSFixedString &);
  char kQuestFragments[48];
  BSSpinLock kQuestFragmentSpinLock;
  char kTopicInfoFragments[48];
  BSSpinLock kTopicInfoFragmentSpinLock;
  char kSceneFragments[48];
  BSSpinLock kSceneFragmentSpinLock;
};

extern void FUN_1412d8b70(void *, unsigned, void *);
struct FragmentMemoryContext {
  unsigned previous;
  FragmentMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 22; }
  ~FragmentMemoryContext() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x1412d6160
void FragmentSystem::SetScenePhaseEndFragment(
    unsigned auiSceneFormID, unsigned auiPhaseIndex,
    const BSFixedString &asObjectName, const BSFixedString &asFunctionName) {
  FragmentMemoryContext context;
  {
    BSAutoLock<BSSpinLock> guard(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pfragments;
    FUN_1412d8b70(this, auiSceneFormID, &pfragments);
    PhaseRef pbeginEndFragments;
    PhaseMap &phases = pfragments.ptr->phases;
    const bool found = phases.GetAt(auiPhaseIndex, pbeginEndFragments);
    if (!found || !pbeginEndFragments.ptr) {
      pbeginEndFragments.reset(new BeginEndFragments);
      unsigned insertHash;
      FUN_141b107a0(insertHash, auiPhaseIndex, 0);
      const unsigned probe = insertHash;
      PhaseMap::NoOpPreviousValueFunctor previous;
      while (!phases.SetAt(phases.entries, probe, auiPhaseIndex,
                           pbeginEndFragments, previous))
        FUN_1412df790(&phases);
    }
    FUN_1412dcd10(&pbeginEndFragments.ptr->end,
                  new Fragment(asObjectName, asFunctionName));
  }
}
} // namespace GameScript
}   // namespace f4m_1412d6160

// @f4 0x1412d6480
namespace f4m_1412d6480 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void FUN_142b57d10();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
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
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class SceneFragments : public BSIntrusiveRefCounted
    {
    public:
        ~SceneFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d6480
bool GameScript::FragmentSystem::GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> fragments;
    bool found = kSceneFragments.GetAt(auiSceneFormID, fragments) && fragments && fragments->spFragment0;
    arsObjectName = found ? fragments->spFragment0->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment0->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d6480

// @f4 0x1412d6650
namespace f4m_1412d6650 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void FUN_142b57d10();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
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
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class SceneFragments : public BSIntrusiveRefCounted
    {
    public:
        ~SceneFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d6650
bool GameScript::FragmentSystem::GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> fragments;
    bool found = kSceneFragments.GetAt(auiSceneFormID, fragments) && fragments && fragments->spFragment1;
    arsObjectName = found ? fragments->spFragment1->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment1->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d6650

// @f4 0x1412d6fd0
namespace f4m_1412d6fd0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_1412d6fd0 {
    explicit MemoryContextScope_1412d6fd0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1412d6fd0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class PackageFragments {
    public:
        ~PackageFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> change;     // +0x18
    };

    void SetPackageBeginFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreatePackageFragments(uint32_t auiPackageFormID,
                                       BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xd8];
    BSSpinLock dataLock;                                                        // +0xd8
};

// src: PC_PDB_2019 0x1412d6fd0
// Sets the script fragment run when a package begins: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the package's fragment set is found or made and its begin fragment replaced.
void FragmentSystem::SetPackageBeginFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d6fd0 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreatePackageFragments(auiPackageFormID, fragments);
    fragments->begin = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d6fd0
