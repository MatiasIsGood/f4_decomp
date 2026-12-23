// src/f4staging/f4blk_1410c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"

// @f4 0x1410c00d0
namespace f4m_1410c00d0 {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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

protected:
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

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// src: PC_PDB_2019 0x1410c00d0
// Game/AI/Combat/CombatBehaviorController.cpp

class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&m_uiRefCount) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class CombatBehaviorThread;
class CombatController;
class CombatBehaviorController;

class CombatBehaviorResource : public NiRefObject
{
public:
    CombatBehaviorResource(CombatBehaviorController* apController, const BSFixedString& arResourceID);

    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> InterruptedThreadStack;
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;
};

class CombatBehaviorController
{
public:
    bool GetResource(const BSFixedString& arResourceID, NiPointer<CombatBehaviorResource>& arspResource);

    BSTHashMap<BSFixedString, CombatBehaviorResource*, BSTDefaultScatterTable> ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    unsigned int uiNextThreadID;
};

bool CombatBehaviorController::GetResource(const BSFixedString& arResourceID, NiPointer<CombatBehaviorResource>& arspResource)
{
    CombatBehaviorResource* pResource;
    if (ResourceMap.GetValue(arResourceID, pResource))
        arspResource = pResource;
    else
        arspResource = new CombatBehaviorResource(this, arResourceID);
    return true;
}
}   // namespace f4m_1410c00d0

// @f4 0x1410c0570
namespace f4m_1410c0570 {
class CombatBehaviorController;
class CombatBehaviorTreeNode;
class CombatController;
class ScrapHeap;
class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
  bool operator==(const BSFixedString &other) const {
    return data == other.data;
  }
};
class BSFixedStringCS : public BSFixedString {};
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned);
  unsigned LoadVariableSizedValue();
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
extern void FUN_140d06d40(BGSLoadGameBuffer *, BSFixedStringCS &);
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *);

public:
  ScrapHeap *GetThreadScrapHeap();
  void *Allocate(size_t, unsigned, bool);
  static MemoryManager *Get();
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern char DAT_1437cd2b0;
inline MemoryManager *MemoryManager::Get() {
  if (DAT_1438cce00 != 2)
    UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
class CombatBehaviorThread {
public:
  CombatBehaviorThread(CombatBehaviorController *, CombatBehaviorThread *);
  static void Load(BGSLoadFormBuffer *, CombatBehaviorThread *);
  char stackAndContext[0x138];
  const CombatBehaviorTreeNode *pCurrentNode;
  char stateAndChildren[0x58];
};
class CombatBehaviorResource {
public:
  CombatBehaviorResource(CombatBehaviorController *, const BSFixedString &);
  void LoadGame(BGSLoadFormBuffer *);
  char resourceState[0x58];
};
extern void FUN_1410c0de0(void *, CombatBehaviorThread *);
extern void FUN_1410c1f70(void *);
extern void FUN_1410c2e20(void *);
extern bool FUN_1410c3480(void *, unsigned);
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
} // namespace BSCRC32
inline unsigned HashKey(unsigned key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, key, 0);
  return crc;
}
inline unsigned HashKey(const BSFixedString &key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
  return crc;
}

template <class Key, class V> struct ScatterTable {
  struct Entry {
    Key key;
    V value;
    Entry *next;
    Entry(const Key &k, V v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool GetAt(const Key &key, V &out) const {
    unsigned hash = HashKey(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[size_t(hash) & (capacity - 1)];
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
    bool hit = found != 0;
    if (hit)
      out = found->value;
    return hit;
  }

  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  __forceinline bool Insert(Entry *cells, unsigned h, const Key &key,
                            const V &value) {
    if (!cells)
      return false;
    unsigned mask = capacity - 1;
    Entry *home = bucket(h);
    if (!home->next) {
      new (home) Entry(key, value, sentinel);
      --freeCount;
      return true;
    }
    Entry *p = home;
    do {
      if (p->key == key) {
        p->value = value;
        return true;
      }
      p = p->next;
    } while (p != sentinel);
    Entry *slot = 0;
    unsigned freeEntries = freeCount;
    if (!freeEntries)
      return false;
    do {
      freeIndex = (freeIndex - 1) & mask;
      Entry *entry = cells + freeIndex;
      if (!entry->next)
        slot = entry;
    } while (!slot);
    freeCount = freeEntries - 1;
    Entry *prev = cells + (size_t(HashKey(home->key)) & (capacity - 1));
    if (home == prev) {
      new (slot) Entry(key, value, home->next);
      home->next = slot;
    } else {
      while (prev->next != home)
        prev = prev->next;
      memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
      prev->next = slot;
      new (home) Entry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void SetAt(const Key &key, const V &value) {
    unsigned h = HashKey(key);
    while (!Insert(entries, h, key, value))
      FUN_1410c2e20(this);
  }
};

struct ThreadMap {
  void *mapState;
  typedef ScatterTable<unsigned, CombatBehaviorThread *> Table;
  Table kernel;
  ThreadMap() {
    kernel.capacity = 0;
    kernel.freeCount = 0;
    kernel.freeIndex = 0;
    kernel.sentinel = reinterpret_cast<Table::Entry *>(&DAT_1437cd2b0);
    kernel.allocator = MemoryManager::Get()->GetThreadScrapHeap();
    kernel.entries = 0;
  }
  ~ThreadMap() { FUN_1410c1f70(&kernel); }
};
struct ThreadList : public BSTArrayHeapAllocator, public BSTArrayBase {
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void SetSize(unsigned aiNewSize) { FUN_1410c3480(this, aiNewSize); }
  CombatBehaviorThread **Items() {
    return static_cast<CombatBehaviorThread **>(data);
  }

  void RemoveAt(unsigned index, unsigned itemSize) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, itemSize);
      --size;
    }
  }
};

struct ResourceTable {
  void *mapState;
  ScatterTable<BSFixedString, CombatBehaviorResource *> kernel;
};
class CombatBehaviorController {
public:
  void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
  ResourceTable ResourceMap;
  ThreadList ThreadArray;
  ThreadList CurrentThreadStack;
  CombatBehaviorThread *pDefaultThread;
  CombatController *pCombatController;
  unsigned uiNextThreadID;
};

// src: PC_PDB_2019 0x1410c0570
void CombatBehaviorController::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  apLoadGameBuffer->LoadDataEndian(&uiNextThreadID, 4, 4);
  bool bhasDefaultThread = true;
  apLoadGameBuffer->LoadDataEndian(&bhasDefaultThread, 1, 1);
  ThreadMap threadMap;
  if (bhasDefaultThread) {
    void *memory =
        MemoryManager::Get()->Allocate(sizeof(CombatBehaviorThread), 0, false);
    pDefaultThread = memory ? new (memory) CombatBehaviorThread(this, 0) : 0;
    CombatBehaviorThread::Load(apLoadGameBuffer, pDefaultThread);
    FUN_1410c0de0(&threadMap, pDefaultThread);
  }
  unsigned uiSize = apLoadGameBuffer->LoadVariableSizedValue();
  ThreadArray.SetSize(uiSize);
  for (unsigned i = 0; i < uiSize; ++i) {
    CombatBehaviorThread *&thread = ThreadArray.Items()[i];
    unsigned uithreadID = 0;
    apLoadGameBuffer->LoadDataEndian(&uithreadID, 4, 4);
    if (!threadMap.kernel.GetAt(uithreadID, thread) || !thread->pCurrentNode) {
      ThreadArray.RemoveAt(i, sizeof(thread));
      --uiSize;
      --i;
    }
  }
  unsigned uiCount = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < uiCount; ++i) {
    BSFixedStringCS resourceID;
    FUN_140d06d40(apLoadGameBuffer, resourceID);
    CombatBehaviorResource *resource;
    if (!ResourceMap.kernel.GetAt(resourceID, resource)) {
      void *memory = MemoryManager::Get()->Allocate(
          sizeof(CombatBehaviorResource), 0, false);
      resource =
          memory ? new (memory) CombatBehaviorResource(this, resourceID) : 0;
    }
    resource->LoadGame(apLoadGameBuffer);
    ResourceMap.kernel.SetAt(resourceID, resource);
  }
  CurrentThreadStack.Clear();
}
}   // namespace f4m_1410c0570

// @f4 0x1410c0ca0
namespace f4m_1410c0ca0 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> DAT_1438cce04;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(hAttacker, pAttacker);
    }
    uint8_t pad00[0x68];
    BSPointerHandle<Actor> hAttacker;   // 68
    uint8_t pad6c[0x10c];
    Actor* pAttacker;                   // 178
};

class CombatBehaviorController
{
public:
    static Actor* GetCurrentAttacker();
    uint8_t pad00[0x68];
    CombatController* pCombatController;    // 68
};

class CombatBehaviorThread
{
public:
    uint8_t pad00[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 0x1410c0ca0
Actor* CombatBehaviorController::GetCurrentAttacker()
{
    return DAT_146a8c8f0->pController->pCombatController->GetAttacker();
}
}   // namespace f4m_1410c0ca0
