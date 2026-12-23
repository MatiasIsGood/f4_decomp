// src/f4staging/f4blk_1403e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1403e1150
namespace f4m_1403e1150 {
extern unsigned __int64 DAT_1459d6e70;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern char DAT_1403e3a40[];
void FUN_1403e43c0(unsigned __int64, void*);

void FUN_1403e1150()
{
	unsigned __int64 v0 = DAT_1459d6e70;
	unsigned int v1 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x67;
	FUN_1403e43c0(v0, DAT_1403e3a40);
	DAT_146a8c9c0 = v1;
}
}   // namespace f4m_1403e1150

// @f4 0x1403e11b0
namespace f4m_1403e11b0 {
struct DispatchQueue;
struct DispatchRequest;
struct DispatchHandler;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern DispatchQueue* DAT_1459d6e70;
extern DispatchHandler DAT_1403e3a40;

void FUN_1403e41e0(DispatchQueue* queue, const DispatchHandler* handler, const DispatchRequest* request);

void FUN_1403e11b0(const DispatchRequest* request)
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x67;
    FUN_1403e41e0(DAT_1459d6e70, &DAT_1403e3a40, request);
    *context = previous;
}
}   // namespace f4m_1403e11b0

// @f4 0x1403e1210
namespace f4m_1403e1210 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() throw() : count(0) {}
  void wait() throw() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  volatile long value;
  void Lock() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) throw() : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() throw() { pLock->Unlock(); }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle {
public:
  Handle handle;
  BSPointerHandle(const BSPointerHandle &r) throw() : handle(r.handle) {}
  bool operator==(const BSPointerHandle &r) const throw() { return handle.handle == r.handle.handle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectCELL {
public:
  char formData[0x14];
  unsigned formID;
  static void QueueAnimatedRefOperation(TESObjectREFR *apRef, bool abAdd);
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  RefHandle FUN_140411410() throw();
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(const A &aFirst, B aSecond) throw() : first(aFirst), second(aSecond) {}
  bool operator==(const BSTTuple &r) const throw() { return first == r.first && second == r.second; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {
  typedef K key_type;
  typedef V mapped_type;
  typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue) throw();
extern void *FUN_1403e8cf0(void *self, void *apTable) throw();
extern void FUN_1403e9840(void *self) throw();

template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::key_type Key;
  typedef typename Traits::mapped_type Value;
  typedef typename Traits::entry_type Entry;
  struct NoOpPreviousValueFunctor {};

  static unsigned Hash(const Key &key) throw() {
    unsigned hash;
    FUN_141b10830(hash, *reinterpret_cast<const unsigned __int64 *>(&key), 0);
    return hash;
  }
  template <class F> bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev);

  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev) {
  if (!apTable)
    return false;
  Entry *entry = &apTable[auiHashValue & (capacity - 1)];
  if (!entry->next) {
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
    --freeCount;
    return true;
  }
  Entry *probe = entry;
  do {
    if (probe->key == aKey) {
      probe->value = aValue;
      return true;
    }
    probe = probe->next;
  } while (probe != sentinel);
  Entry *freeEntry = static_cast<Entry *>(FUN_1403e8cf0(this, apTable));
  if (!freeEntry)
    return false;
  Entry *home = &apTable[Hash(entry->key) & (capacity - 1)];
  if (home == entry) {
    freeEntry->key = aKey;
    freeEntry->value = aValue;
    freeEntry->next = entry->next;
    entry->next = freeEntry;
  } else {
    while (home->next != entry)
      home = home->next;
    memcpy(freeEntry, entry, sizeof(Entry));
    home->next = freeEntry;
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
  }
  return true;
}

template <class Traits> class BSTHashMap : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  typedef typename Kernel::Key Key;
  typedef typename Kernel::Value Value;
  typedef typename Kernel::Entry Entry;

  __forceinline Entry *Find(const Key &key) const throw() {
    unsigned hash = Kernel::Hash(key);
    Entry *found = 0;
    if (this->entries) {
      Entry *entry = this->entries + (hash & (this->capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const Key &key, Value &value) const throw() {
    Entry *entry = Find(key);
    bool valid = entry != 0;
    if (valid)
      value = entry->value;
    return valid;
  }
  __forceinline void SetAt(const Key &key, Value value) throw() {
    typename Kernel::NoOpPreviousValueFunctor prev;
    unsigned hash = Kernel::Hash(key);
    while (!Kernel::SetAt(this->entries, hash, key, value, prev))
      FUN_1403e9840(this);
  }
};

typedef BSTTuple<RefHandle, unsigned> MovingRefKey;
typedef BSTScatterTableTraits<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<MovingRefKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage> >, 8>
    MovingRefTraits;

extern BSNonReentrantSpinLock DAT_1459d6e48;
extern BSTHashMap<MovingRefTraits> DAT_1436ea028;

// src: PC_PDB_2019 0x1403e1210 (the animated-ref bits of the shared queue; sibling 0x1403e14d0 queues moving refs)
void TESObjectCELL::QueueAnimatedRefOperation(TESObjectREFR *apRef, bool abAdd) {
  if (!apRef || !apRef->parentCell)
    return;
  BSNonReentrantAutoLock lock(DAT_1459d6e48);
  MovingRefKey op(apRef->FUN_140411410(), apRef->parentCell->formID);
  unsigned refdata = 0;
  DAT_1436ea028.GetAt(op, refdata);
  if (abAdd)
    refdata = (refdata & ~2u) | 1;
  else
    refdata = (refdata & ~1u) | 2;
  DAT_1436ea028.SetAt(op, refdata);
}
}   // namespace f4m_1403e1210

// @f4 0x1403e1400
namespace f4m_1403e1400 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct AliasUpdateKey
{
    uint32_t referenceHandle;
    uint32_t questFormId;
};

struct Quest;

struct AliasUpdate
{
    AliasUpdateKey key;
    uint32_t flags;
    Quest* pendingQuest;
};

struct AliasManager {};

extern long DAT_1459d6e48; // lock for the pending alias updates
extern AliasUpdate* DAT_1436ea048;
extern uint32_t DAT_1436ea02c; // pending update count
extern uint32_t DAT_1436ea030;
extern uint32_t DAT_1436ea034;

void FUN_1403e4bb0(AliasManager* manager, const AliasUpdateKey* key, uint32_t flags);

void FUN_1403e1400()
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&DAT_1459d6e48, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    AliasUpdate* update = DAT_1436ea048;
    if (update)
    {
        uint32_t remaining = DAT_1436ea02c;
        while (remaining)
        {
            --remaining;
            if (update->pendingQuest)
            {
                AliasManager manager;
                AliasUpdateKey key = { update->key.referenceHandle, update->key.questFormId };
                FUN_1403e4bb0(&manager, &key, update->flags);
                update->pendingQuest = 0;
            }
            ++update;
        }
    }
    else
    {
        DAT_1436ea02c = 0;
    }
    DAT_1436ea030 = DAT_1436ea02c;
    DAT_1436ea034 = DAT_1436ea02c;

    _mm_mfence();
    _InterlockedExchange(&DAT_1459d6e48, 0);
}
}   // namespace f4m_1403e1400

// @f4 0x1403e14d0
namespace f4m_1403e14d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() throw() : count(0) {}
  void wait() throw() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  volatile long value;
  void Lock() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) throw() : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() throw() { pLock->Unlock(); }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle {
public:
  Handle handle;
  BSPointerHandle(const BSPointerHandle &r) throw() : handle(r.handle) {}
  bool operator==(const BSPointerHandle &r) const throw() { return handle.handle == r.handle.handle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectCELL {
public:
  char formData[0x14];
  unsigned formID;
  static void QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd);
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  RefHandle FUN_140411410() throw();
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(const A &aFirst, B aSecond) throw() : first(aFirst), second(aSecond) {}
  bool operator==(const BSTTuple &r) const throw() { return first == r.first && second == r.second; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {
  typedef K key_type;
  typedef V mapped_type;
  typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue) throw();
extern void *FUN_1403e8cf0(void *self, void *apTable) throw();
extern void FUN_1403e9840(void *self) throw();

template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::key_type Key;
  typedef typename Traits::mapped_type Value;
  typedef typename Traits::entry_type Entry;
  struct NoOpPreviousValueFunctor {};

  static unsigned Hash(const Key &key) throw() {
    unsigned hash;
    FUN_141b10830(hash, *reinterpret_cast<const unsigned __int64 *>(&key), 0);
    return hash;
  }
  template <class F> bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev);

  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev) {
  if (!apTable)
    return false;
  Entry *entry = &apTable[auiHashValue & (capacity - 1)];
  if (!entry->next) {
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
    --freeCount;
    return true;
  }
  Entry *probe = entry;
  do {
    if (probe->key == aKey) {
      probe->value = aValue;
      return true;
    }
    probe = probe->next;
  } while (probe != sentinel);
  Entry *freeEntry = static_cast<Entry *>(FUN_1403e8cf0(this, apTable));
  if (!freeEntry)
    return false;
  Entry *home = &apTable[Hash(entry->key) & (capacity - 1)];
  if (home == entry) {
    freeEntry->key = aKey;
    freeEntry->value = aValue;
    freeEntry->next = entry->next;
    entry->next = freeEntry;
  } else {
    while (home->next != entry)
      home = home->next;
    memcpy(freeEntry, entry, sizeof(Entry));
    home->next = freeEntry;
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
  }
  return true;
}

template <class Traits> class BSTHashMap : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  typedef typename Kernel::Key Key;
  typedef typename Kernel::Value Value;
  typedef typename Kernel::Entry Entry;

  __forceinline Entry *Find(const Key &key) const throw() {
    unsigned hash = Kernel::Hash(key);
    Entry *found = 0;
    if (this->entries) {
      Entry *entry = this->entries + (hash & (this->capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const Key &key, Value &value) const throw() {
    Entry *entry = Find(key);
    bool valid = entry != 0;
    if (valid)
      value = entry->value;
    return valid;
  }
  __forceinline void SetAt(const Key &key, Value value) throw() {
    typename Kernel::NoOpPreviousValueFunctor prev;
    unsigned hash = Kernel::Hash(key);
    while (!Kernel::SetAt(this->entries, hash, key, value, prev))
      FUN_1403e9840(this);
  }
};

typedef BSTTuple<RefHandle, unsigned> MovingRefKey;
typedef BSTScatterTableTraits<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<MovingRefKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage> >, 8>
    MovingRefTraits;

extern BSNonReentrantSpinLock DAT_1459d6e48;
extern BSTHashMap<MovingRefTraits> DAT_1436ea028;

// src: PC_PDB_2019 0x1403e14d0
void TESObjectCELL::QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd) {
  if (!apRef || !apRef->parentCell)
    return;
  BSNonReentrantAutoLock lock(DAT_1459d6e48);
  MovingRefKey op(apRef->FUN_140411410(), apRef->parentCell->formID);
  unsigned refdata = 0;
  DAT_1436ea028.GetAt(op, refdata);
  if (abAdd)
    refdata = (refdata & ~8u) | 4;
  else
    refdata = (refdata & ~4u) | 8;
  DAT_1436ea028.SetAt(op, refdata);
}
}   // namespace f4m_1403e14d0

// @f4 0x1403e16c0
namespace f4m_1403e16c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
};

struct Ref {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void* v140();
};

struct Inner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();
};

struct Target {
    uint64_t pad[0x1a];
    uint8_t* data;
};

struct Key {
    uint32_t value;
    uint32_t extra;
};

Key* FUN_140411410(Ref* obj, void* out);
void FUN_1403e53d0(void* table, const Key* key);

void FUN_1403e16c0(Target* self, Ref* apRef)
{
    ContextSlot context(0x67);
    if (self->data && apRef) {
        Inner* first = (Inner*)apRef->v140();
        if (first) {
            Key key;
            uint32_t handle = FUN_140411410(apRef, &key)->value;
            key.extra = 0;
            key.value = handle;
            Inner* other = (Inner*)apRef->v140();
            void* obj = other->v4();
            if (obj) {
                FUN_1403e53d0(self->data + 0xf0, &key);
            }
        }
    }
    context.Restore();
}
}   // namespace f4m_1403e16c0

// @f4 0x1403e18e0
namespace f4m_1403e18e0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
    uint8_t pad8[0xe8];
    void* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
};

extern __declspec(thread) unsigned char DAT_146a8d539;
Object2* FUN_1403b49a0(void*);
void* FUN_1403e6cf0(void*, void*);
void* FUN_141d6d890(void*);
void* FUN_141d6d8b0(void*);
void* FUN_141d6d8f0(void*);

void FUN_1403e18e0(void* apThis, Object* arRef)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    void* value10;
    Object2* result;
    Object2* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    value10 = apThis;
    if (arRef->mf0 != 0)
    {
        result = (Object2*)FUN_1403b49a0(apThis);
        void* value4;
        if (result != 0)
        {
            result2 = (Object2*)FUN_1403b49a0(apThis);
            value4 = result2->m60;
        }
        else
        {
            value4 = 0;
        }
        tmp.m0 = value4;
        tmp.m8 = 1;
        if (DAT_146a8d539 == 0)
        {
            if (value4 == 0)
            {
                goto L_83;
            }
            result3 = FUN_141d6d890(value4);
        }
        else
        {
            tmp.m0 = 0;
            tmp.m8 = 2;
        }
        L_83: ;
        tmp2.m8 = value4;
        tmp2.m0 = &tmp;
        result4 = arRef->vf140();
        result5 = FUN_1403e6cf0(result4, &tmp2);
        if (tmp.m0 != 0)
        {
            if (tmp.m8 == 0)
            {
                result6 = FUN_141d6d8f0(tmp.m0);
                return;
            }
            result7 = FUN_141d6d8b0(tmp.m0);
        }
        value10 = value4;
    }
}
}   // namespace f4m_1403e18e0

// @f4 0x1403e1e80
namespace f4m_1403e1e80 {
struct ObjectReference;

struct ObjectHandle
{
    uint32_t value;
};

struct HandleArray
{
    ObjectHandle* entries;
    uint32_t capacity;
    uint32_t reserved0c;
    uint32_t count;
};

struct ReferenceSet
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t reservedf0;
    uint64_t reservedf8;
    uint64_t reserved100;
    uint64_t reserved108;
    uint64_t reserved110;
    uint64_t reserved118;
    uint64_t reserved120;
    uint64_t reserved128;
    uint64_t reserved130;
    uint64_t reserved138;
    uint64_t reserved140;
    uint64_t reserved148;
    HandleArray handles;
};

struct ReferenceTracker
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint32_t lockOwner;
    uint32_t lockDepth;
    uint64_t reservedc8;
    ReferenceSet* set;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_1403c4720(ReferenceTracker* tracker);
void FUN_1403c47c0(ReferenceTracker* tracker);
ObjectHandle* FUN_140411410(ObjectReference* reference, ObjectHandle* handle);

uint32_t FUN_14021f080(HandleArray* handles, const ObjectHandle* handle);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_1403e1e80(ReferenceTracker* tracker, ObjectReference* reference)
{
    AllocationContext scope;
    scope.Enter(0x67);
    if (tracker->set && reference)
    {
        FUN_1403c4720(tracker);
        ObjectHandle handle;
        ObjectHandle* newHandle = FUN_140411410(reference, &handle);
        FUN_14021f080(&tracker->set->handles, newHandle);
        FUN_1403c47c0(tracker);
    }
    scope.Leave();
}
}   // namespace f4m_1403e1e80

// @f4 0x1403e1f20
namespace f4m_1403e1f20 {
struct ObjectReference;
struct ReferenceSet;

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct ProcessData
{
    uint8_t reserved000[0x150];
    ReferenceSet* trackedReferences;
};

const uint32_t* FUN_140411410(ObjectReference* reference, uint32_t* handle);
void FUN_1403e6010(ReferenceSet** set, const uint32_t* handle);

struct ReferenceOwner
{
    uint8_t reserved000[0xd0];
    ProcessData* process;

    void FUN_1403c4720();
    void FUN_1403c47c0();
    void FUN_1403e1f20(ObjectReference* reference);
};

// Adds the reference's handle to the tracked set of the process data, under the owner's lock.
void ReferenceOwner::FUN_1403e1f20(ObjectReference* reference)
{
    AllocationContextScope scope;
    scope.Enter(0x67);
    if (process && reference)
    {
        FUN_1403c4720();
        uint32_t handle;
        FUN_1403e6010(&process->trackedReferences, FUN_140411410(reference, &handle));
        FUN_1403c47c0();
    }
    scope.Leave();
}
}   // namespace f4m_1403e1f20
