// src/f4staging/f4blk_141080000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x141085150
namespace f4m_141085150 {
class Actor;
class CombatGroup;
class HandleManager;
template <class T> class NiPointer;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
  Handle hHandle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
struct BSHandleEntry {
  unsigned uiEntryData;
  struct BSHandleRefObject *pPointer;
};
extern BSHandleEntry DAT_1438cd030[];
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void DecRefCount() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual void Form0(); virtual void Form1(); virtual void Form2(); virtual void Form3();
  virtual void Form4(); virtual void Form5(); virtual void Form6(); virtual void Form7();
  virtual void Form8(); virtual void Form9(); virtual void Form10(); virtual void Form11();
  virtual void Form12();
  virtual bool AddChange(unsigned auiChangeFlags);
  virtual void Form14(); virtual void Form15(); virtual void Form16(); virtual void Form17();
  virtual void Form18(); virtual void Form19(); virtual void Form20(); virtual void Form21();
  virtual void Form22(); virtual void Form23(); virtual void Form24(); virtual void Form25();
  virtual void Form26(); virtual void Form27(); virtual void Form28(); virtual void Form29();
  virtual void Form30(); virtual void Form31(); virtual void Form32(); virtual void Form33();
  virtual void Form34(); virtual void Form35(); virtual void Form36(); virtual void Form37();
  virtual void Form38(); virtual void Form39(); virtual void Form40(); virtual void Form41();
  virtual void Form42(); virtual void Form43(); virtual void Form44(); virtual void Form45();
  virtual void Form46(); virtual void Form47(); virtual void Form48(); virtual void Form49();
  virtual void Form50(); virtual void Form51(); virtual void Form52(); virtual void Form53();
  virtual void Form54(); virtual void Form55(); virtual void Form56(); virtual void Form57();
  virtual void Form58(); virtual void Form59(); virtual void Form60(); virtual void Form61();
  virtual void Form62(); virtual void Form63(); virtual void Form64(); virtual void Form65();
  virtual void Form66(); virtual void Form67(); virtual void Form68(); virtual void Form69();
  virtual void Form70(); virtual void Form71(); virtual void Form72(); virtual void Form73();
  virtual void Form74(); virtual void Form75(); virtual void Form76(); virtual void Form77();
  virtual void Form78(); virtual void Form79(); virtual void Form80(); virtual void Form81();
  virtual void Form82(); virtual void Form83(); virtual void Form84(); virtual void Form85();
  virtual void Form86(); virtual void Form87(); virtual void Form88(); virtual void Form89();
  virtual void Form90(); virtual void Form91(); virtual void Form92(); virtual void Form93();
  virtual void Form94(); virtual void Form95(); virtual void Form96();
  virtual void StopCurrentDialogue(bool abForce);
  virtual void Form98(); virtual void Form99(); virtual void Form100(); virtual void Form101();
  virtual void Form102(); virtual void Form103(); virtual void Form104(); virtual void Form105();
  virtual void Form106(); virtual void Form107(); virtual void Form108(); virtual void Form109();
  virtual void Form110(); virtual void Form111(); virtual void Form112(); virtual void Form113();
  virtual void Form114(); virtual void Form115(); virtual void Form116(); virtual void Form117();
  virtual void Form118(); virtual void Form119(); virtual void Form120(); virtual void Form121();
  virtual void Form122(); virtual void Form123(); virtual void Form124(); virtual void Form125();
  virtual void Form126(); virtual void Form127(); virtual void Form128(); virtual void Form129();
  virtual void Form130(); virtual void Form131(); virtual void Form132(); virtual void Form133();
  virtual void Form134(); virtual void Form135(); virtual void Form136(); virtual void Form137();
  virtual void Form138(); virtual void Form139(); virtual void Form140(); virtual void Form141();
  virtual void Form142(); virtual void Form143(); virtual void Form144(); virtual void Form145();
  virtual void Form146(); virtual void Form147(); virtual void Form148(); virtual void Form149();
  virtual void Form150(); virtual void Form151(); virtual void Form152(); virtual void Form153();
  virtual void Form154(); virtual void Form155(); virtual void Form156(); virtual void Form157();
  virtual void Form158(); virtual void Form159(); virtual void Form160(); virtual void Form161();
  virtual void Form162(); virtual void Form163(); virtual void Form164(); virtual void Form165();
  virtual void Form166(); virtual void Form167(); virtual void Form168(); virtual void Form169();
  virtual void Form170(); virtual void Form171(); virtual void Form172(); virtual void Form173();
  virtual void Form174(); virtual void Form175(); virtual void Form176(); virtual void Form177();
  virtual void Form178(); virtual void Form179(); virtual void Form180(); virtual void Form181();
  virtual void Form182(); virtual void Form183(); virtual void Form184(); virtual void Form185();
  virtual void Form186(); virtual void Form187(); virtual void Form188(); virtual void Form189();
  virtual void Form190(); virtual void Form191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void Form193(); virtual void Form194(); virtual void Form195(); virtual void Form196();
  virtual void Form197(); virtual void Form198(); virtual void Form199(); virtual void Form200();
  virtual void Form201(); virtual void Form202(); virtual void Form203(); virtual void Form204();
  virtual void Form205(); virtual void Form206(); virtual void Form207(); virtual void Form208();
  virtual void Form209(); virtual void Form210(); virtual void Form211(); virtual void Form212();
  virtual void Form213(); virtual void Form214(); virtual void Form215(); virtual void Form216();
  virtual void Form217(); virtual void Form218(); virtual void Form219(); virtual void Form220();
  virtual void Form221(); virtual void Form222(); virtual void Form223(); virtual void Form224();
  virtual void Form225(); virtual void Form226(); virtual void Form227(); virtual void Form228();
  virtual void Form229(); virtual void Form230(); virtual void Form231(); virtual void Form232();
  virtual void Form233(); virtual void Form234(); virtual void Form235(); virtual void Form236();
  virtual void Form237(); virtual void Form238(); virtual void Form239(); virtual void Form240();
  virtual void Form241();
  virtual CombatGroup *GetCombatGroup() const;
  char formData8[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  bool GetShouldHelp(Actor *apActor);
  bool GetShouldAttackActor(Actor *apActor, char acAttacked);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Set(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->m_uiRefCount);
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
  }
  operator T *() const { return m_pObject; }
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  if (aHandle.hHandle.uiHandle) {
    unsigned uiIndex = aHandle.hHandle.uiHandle & 0x1fffff;
    unsigned uiAge = aHandle.hHandle.uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = DAT_1438cd030[uiIndex];
    spSmartPointerOut.Set(static_cast<T *>(rEntry.pPointer));
    if (!(rEntry.uiEntryData & 0x4000000) || (rEntry.uiEntryData & 0x3e00000) != uiAge ||
        (static_cast<unsigned>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != uiIndex)
      spSmartPointerOut.Set(0);
  } else
    spSmartPointerOut.Set(0);
  return spSmartPointerOut.m_pObject != 0;
}
struct ActorPtr {
  NiPointer<Actor> spActor;
  Actor *pActor;
  explicit ActorPtr(ActorHandle ahActor) {
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
    pActor = spActor;
  }
  operator Actor *() const { return pActor; }
};
struct CombatTarget {
  ActorHandle hTarget;
  char data[0xd0 - 4];
};
struct CombatMember {
  ActorHandle hMember;
  char data[0x18 - 4];
};
template <class T> struct BSTArray {
  T *pData;
  unsigned uiCapacity;
  unsigned uiPad;
  unsigned uiSize;
  unsigned uiPad2;
};
class CombatGroup {
public:
  char pad0[8];
  BSTArray<CombatTarget> targets;
  BSTArray<CombatMember> members;
};
class CombatManager {
public:
  bool GetWanttoHelpGroup(Actor *apActor, Actor *apActorToHelp);
};

// src: PC_PDB_2019 0x141085150
bool CombatManager::GetWanttoHelpGroup(Actor *apActor, Actor *apActorToHelp)
{
  if (!apActor->GetShouldHelp(apActorToHelp))
    return false;
  if (apActor && apActorToHelp) {
    CombatGroup *pGroup = apActorToHelp->GetCombatGroup();
    if (pGroup) {
      unsigned uiCount = pGroup->targets.uiSize;
      for (unsigned i = 0; i < uiCount; ++i) {
        ActorPtr sptarget(pGroup->targets.pData[i].hTarget);
        if (sptarget && apActor->GetShouldHelp(sptarget))
          return false;
      }
      uiCount = pGroup->members.uiSize;
      for (unsigned i = 0; i < uiCount; ++i) {
        ActorPtr spmember(pGroup->members.pData[i].hMember);
        if (spmember && apActor->GetShouldAttackActor(spmember, -1))
          return false;
      }
    }
  }
  return true;
}
}   // namespace f4m_141085150

// @f4 0x141085af0
namespace f4m_141085af0 {
class HandleManager;
class CombatBlackboard;

class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x18];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &v) : value(v.value) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
};
extern unsigned DAT_1438cce04;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
__forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(DAT_1438cce04);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockWrite();
  unsigned int uiWriterThread;
  unsigned int uiLock;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *lock) : pLock(lock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
  BSReadWriteLock *pLock;
};

extern void FUN_141089ef0(void *);
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);

struct NoOpPreviousValueFunctor {};

struct ActorTargetTable {
  struct Entry {
    ActorHandle key;
    __int64 value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  struct Iterator {
    Entry *pEntry;
    __forceinline bool IsValid() const { return pEntry != 0; }
    __forceinline __int64 GetValue() const { return pEntry->value; }
  };
  __forceinline Iterator Find(ActorHandle key) const {
    Iterator it;
    it.pEntry = FindEntry(key);
    return it;
  }
  __forceinline Entry *FindEntry(ActorHandle key) const {
    unsigned h;
    FUN_141b107a0(h, key.value, 0);
    Entry *pResult = 0;
    if (entries) {
      Entry *p = entries + (static_cast<size_t>(h) & (capacity - 1));
      if (p && p->next) {
        do {
          if (p->key.value == key.value) {
            pResult = p;
            break;
          }
          p = p->next;
        } while (p && p != sentinel);
      }
    }
    return pResult;
  }
  __forceinline void SetAt(const ActorHandle &key, unsigned uiKey, const __int64 &value);
};
extern bool FUN_141088210(void *self, ActorTargetTable::Entry *apTable, unsigned auiHashValue,
                          const ActorHandle &aKey, const __int64 &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
__forceinline void ActorTargetTable::SetAt(const ActorHandle &key, unsigned uiKey, const __int64 &value) {
  unsigned uiCRC;
  FUN_141b107a0(uiCRC, uiKey, 0);
  unsigned uiHash = uiCRC;
  NoOpPreviousValueFunctor noop;
  while (!FUN_141088210(this, entries, uiHash, key, value, noop))
    FUN_141089ef0(this);
}

struct TargetMap {
  void *policy;
  ActorTargetTable table;
};

class CombatManager {
  void *singleton;
  char CombatGroups[0x18];
  TargetMap *pLocalActorTargetingMap;
  CombatBlackboard *pCombatBlackboard;
  BSReadWriteLock CombatGroupLock, LocalActorLock;

public:
  void AddLocalActor(Actor *apActor);
};

// src: PC_PDB_2019 0x141085af0
void CombatManager::AddLocalActor(Actor *apActor) {
  BSAutoWriteLock lock(&LocalActorLock);
  ActorHandle hactor = MakeHandle(apActor);
  unsigned uiKey = hactor.value;
  if (!pLocalActorTargetingMap->table.FindEntry(hactor)) {
    __int64 value = 0;
    pLocalActorTargetingMap->table.SetAt(hactor, uiKey, value);
  }
}
}   // namespace f4m_141085af0

// @f4 0x141085c30
namespace f4m_141085c30 {
class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetRefCount() const { return NiRefObject::GetRefCount() & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
};

extern uint32_t DAT_1438cce04;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

class HandleManager;
template <class T, class Handle>
class BSPointerHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object);
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle(T* object)
    {
        if (object && object->BSHandleRefObject::GetRefCount() == 0)
            this->handle = DAT_1438cce04;
        else {
            BSPointerHandle created = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
            this->handle = created.handle;
        }
    }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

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
        BSCRC32::GenerateCRC(hash, key.handle, 0);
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
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    __forceinline bool RemoveAt(Entry* table, unsigned int hash, const Key& key)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x141088210
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
public:
    __forceinline bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::RemoveAt(this->entries, hash, key);
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    __forceinline bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class CombatGroup;
class CombatBlackboard;

template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer;

template <class T, template <class> class Operation>
class BSTSingletonSDM {
    bool initialized;
};

class CombatManager : public BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void RemoveLocalActor(Actor* apActor);

    NiTPrimitiveArray<CombatGroup*> CombatGroups;
    BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>* pLocalActorTargetingMap;
    CombatBlackboard* pCombatBlackboard;
    BSReadWriteLock CombatGroupLock;
    BSReadWriteLock LocalActorLock;
};

// src: PC_PDB_2019 0x141085c30
void CombatManager::RemoveLocalActor(Actor* apActor)
{
    BSAutoWriteLock lock(LocalActorLock);
    BSPointerHandle<Actor> hactor(apActor);
    pLocalActorTargetingMap->RemoveAt(hactor);
}
}   // namespace f4m_141085c30

// @f4 0x141085d30
namespace f4m_141085d30 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PC_PDB_2019 (class Actor: the handle reference count of its BSHandleRefObject part at 0x28)
class Actor
{
public:
    unsigned int GetHandleRefCount() const { return uiRefCount; }

    char cData00[0x28];
    unsigned int uiRefCount;   // 0x28: the low 10 bits count handle references
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static BSPointerHandle<T> CreateHandle(T* apObject) throw();
};

extern BSPointerHandle<Actor> DAT_1438cce04;   // the invalid handle

// The handle of an actor; the invalid handle when the actor is being destroyed.
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && !(apActor->GetHandleRefCount() & 0x3ff))
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Storage>)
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

// src: PC_PDB_2019 (BSTScatterTableTraits)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Size>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class F>
    __declspec(noalias) bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const mapped_type& arValue, F& arFunctor) throw();

    unsigned int uiPad00;
    unsigned int uiCapacity;      // 0x04
    unsigned int uiFree;          // 0x08
    unsigned int uiGood;          // 0x0c
    entry_type* pSentinel;        // 0x10
    char cAllocator18[0x08];
    entry_type* pEntries;         // 0x20
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // The entry of the key, or null.
    __forceinline entry_type* Find(const key_type akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey.uiBits, 0);
        entry_type* pFound = 0;
        if (this->pEntries)
        {
            entry_type* pEntry = &this->pEntries[uiCRC & (this->uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey.uiBits == akKey.uiBits)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pSentinel);
            }
        }
        return pFound;
    }

    // Copies the key's value to arValue; whether the key is in the table.
    __forceinline bool GetAt(const key_type& akKey, mapped_type& arValue) const
    {
        entry_type* pEntry = Find(akKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // Sets the key's value; grows the table until it fits.
    void SetAt(const key_type& akKey, const mapped_type& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey.uiBits, 0);
        const unsigned int uiHash = uiCRC;
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->pEntries, uiHash, akKey, arValue, kFunctor))
            Rehash();
    }

private:
    __declspec(noalias) void Rehash() throw();
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor>, __int64, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor>, __int64, BSTScatterTableDefaultKVStorage> >, 8> >
    LocalActorTable;

// src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>: the scatter table at 0x08)
struct LocalActorTargetingMap
{
    char cData00[0x08];
    LocalActorTable kTable;   // 0x08
};

// src: PC_PDB_2019 (class CombatGroup)
class CombatGroup
{
public:
    unsigned int uiGroupID;    // 0x00
    unsigned int uiGroupNum;   // 0x04
};

// src: PC_PDB_2019 (class CombatManager)
class CombatManager
{
public:
    void TargetLocalActor(Actor* apActor, CombatGroup* apGroup);

    char cData00[0x20];
    LocalActorTargetingMap* pLocalActorTargetingMap;   // 0x20
    char cData28[0x38 - 0x28];
    BSReadWriteLock LocalActorLock;                    // 0x38
};

// Marks a local actor as a target of a combat group (one bit per group number).
// src: PC_PDB_2019 0x141085d30
void CombatManager::TargetLocalActor(Actor* apActor, CombatGroup* apGroup)
{
    BSAutoWriteLock kLock(&LocalActorLock);
    const BSPointerHandle<Actor> hactor = GetActorHandle(apActor);
    __int64 itargetingBitfield;
    if (!pLocalActorTargetingMap->kTable.GetAt(hactor, itargetingBitfield))
        itargetingBitfield = 0;
    const __int64 iGroupBit = 1i64 << apGroup->uiGroupNum;
    if (!(itargetingBitfield & iGroupBit))
    {
        itargetingBitfield |= iGroupBit;
        pLocalActorTargetingMap->kTable.SetAt(hactor, itargetingBitfield);
    }
}
}   // namespace f4m_141085d30

// @f4 0x141085eb0
namespace f4m_141085eb0 {
class HandleManager;
class CombatBlackboard;

class CombatGroup
{
public:
  unsigned int pad00;
  unsigned int uiGroupNum;   // 0x04
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x18];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &v) : value(v.value) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
};
extern unsigned DAT_1438cce04;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
__forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(DAT_1438cce04);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockWrite();
  unsigned int uiWriterThread;
  unsigned int uiLock;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *lock) : pLock(lock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
  BSReadWriteLock *pLock;
};

extern void FUN_141089ef0(void *);
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);

struct NoOpPreviousValueFunctor {};

struct ActorTargetTable {
  struct Entry {
    ActorHandle key;
    __int64 value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  struct Iterator {
    Entry *pEntry;
    __forceinline bool IsValid() const { return pEntry != 0; }
    __forceinline __int64 GetValue() const { return pEntry->value; }
  };
  __forceinline Iterator Find(ActorHandle key) const {
    Iterator it;
    it.pEntry = FindEntry(key);
    return it;
  }
  __forceinline Entry *FindEntry(ActorHandle key) const {
    unsigned h;
    FUN_141b107a0(h, key.value, 0);
    Entry *pResult = 0;
    if (entries) {
      Entry *p = entries + (static_cast<size_t>(h) & (capacity - 1));
      if (p && p->next) {
        do {
          if (p->key.value == key.value) {
            pResult = p;
            break;
          }
          p = p->next;
        } while (p && p != sentinel);
      }
    }
    return pResult;
  }
  __forceinline bool Lookup(ActorHandle key, Entry *&rpFound) const {
    Entry *p = FindEntry(key);
    const bool result = p != 0;
    if (result)
      rpFound = p;
    return result;
  }
  __forceinline void SetAt(const ActorHandle &key, unsigned uiKey, const __int64 &value);
};
extern bool FUN_141088210(void *self, ActorTargetTable::Entry *apTable, unsigned auiHashValue,
                          const ActorHandle &aKey, const __int64 &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
__forceinline void ActorTargetTable::SetAt(const ActorHandle &key, unsigned uiKey, const __int64 &value) {
  unsigned uiCRC;
  FUN_141b107a0(uiCRC, uiKey, 0);
  unsigned uiHash = uiCRC;
  NoOpPreviousValueFunctor noop;
  while (!FUN_141088210(this, entries, uiHash, key, value, noop))
    FUN_141089ef0(this);
}

struct TargetMap {
  void *policy;
  ActorTargetTable table;
};

class CombatManager {
  void *singleton;
  char CombatGroups[0x18];
  TargetMap *pLocalActorTargetingMap;
  CombatBlackboard *pCombatBlackboard;
  BSReadWriteLock CombatGroupLock, LocalActorLock;

public:
  void UntargetLocalActor(Actor *apActor, CombatGroup *apGroup);
};

// src: PC_PDB_2019 0x141085eb0
void CombatManager::UntargetLocalActor(Actor *apActor, CombatGroup *apGroup) {
  BSAutoWriteLock lock(&LocalActorLock);
  ActorHandle hactor = MakeHandle(apActor);
  unsigned uiKey = hactor.value;
  ActorTargetTable::Entry *pFound;
  if (pLocalActorTargetingMap->table.Lookup(hactor, pFound)) {
    __int64 itargetingBitfield = pFound->value;
    __int64 iGroupBit = (__int64)1 << apGroup->uiGroupNum;
    if ((itargetingBitfield & iGroupBit) != 0) {
      itargetingBitfield &= ~iGroupBit;
      pLocalActorTargetingMap->table.SetAt(hactor, uiKey, itargetingBitfield);
    }
  }
}
}   // namespace f4m_141085eb0
