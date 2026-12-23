// src/f4staging/f4blk_1400b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1400bf0a0
namespace f4m_1400bf0a0 {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct ExtraAliasInstanceArray {
    void* vftable;
    uint8_t pad8[0x10];
    PtrArr pAliasArrayA;
    uint8_t pad38[0x8];
};

extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53970[];
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        FUN_141b111f0((BSTArrayHeapAllocator*)a);
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    FUN_141b10fc0((BSTArrayBase*)a);
    FUN_141b11250((BSTArrayHeapAllocator*)a);
}

void FUN_1400bf0a0(ExtraAliasInstanceArray* apThis)
{
    apThis->vftable = DAT_142c53970;
    ClearArr(&apThis->pAliasArrayA);
    DestroyArr(&apThis->pAliasArrayA);
    apThis->vftable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bf0a0

// @f4 0x1400bf2a0
namespace f4m_1400bf2a0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct BSReadWriteLock {
    volatile int32_t writerThread;
    volatile int32_t lockCount;
};

void FUN_141b109b0(BSReadWriteLock* lock) throw();  // lock for write
void FUN_141b10c00(BSReadWriteLock* lock) throw();  // unlock for write

struct BSWriteLockerB0 {
    BSWriteLockerB0(BSReadWriteLock* lock) : lock(lock) { FUN_141b109b0(lock); }
    ~BSWriteLockerB0()
    {
        if (lock)
            FUN_141b10c00(lock);
    }
    BSReadWriteLock* lock;
};

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct LockedItemList {
    char header[0x18];
    char items[0x18];
    BSReadWriteLock lock;
};

void FUN_1400cc8a0(void* items, void** item, uint32_t flags) throw();

// src: reasoned name (adds an item to the list under its write lock, in memory context 0x5e)
void FUN_1400bf2a0(LockedItemList* list, void* item)
{
    ScopedMemoryContext context(0x5e);
    BSWriteLockerB0 locker(&list->lock);
    void* entry = item;
    FUN_1400cc8a0(list->items, &entry, 0);
}
}   // namespace f4m_1400bf2a0

// @f4 0x1400bf500
namespace f4m_1400bf500 {
class BGSBaseAlias;
class BGSListForm;
class TESPackage;
class Actor;

class TESNPC {
public:
    TESPackage* ComputePackage(Actor* apActor, BGSListForm* apPackageList);
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t writerThread;
    uint32_t lockValue;
};

struct AutoReadLock {
    BSReadWriteLock* lock;
    void Enter(BSReadWriteLock* apLock) {
        lock = apLock;
        lock->LockForRead();
    }
    void Leave() {
        if (lock) {
            lock->UnlockRead();
        }
    }
};

struct BGSRefAliasInstanceData {
    void* pQuest;
    BGSBaseAlias* pAlias;
    void* pExtra;
};

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

struct SpectatorOverrideData {
    void* unk00;
    BGSListForm* pPackageList;
};

struct SpectatorOverrideEntry {
    BGSBaseAlias* key;
    SpectatorOverrideData* value;
    SpectatorOverrideEntry* next;
};

struct SpectatorOverrideMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    SpectatorOverrideEntry* sentinel;
    uint64_t allocator;
    SpectatorOverrideEntry* entries;

    SpectatorOverrideEntry* FindEntry(BGSBaseAlias* key) const {
        if (!entries) {
            return 0;
        }
        uint32_t idx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3) & (capacity - 1);
        SpectatorOverrideEntry* entry = &entries[idx];
        if (!entry || !entry->next) {
            return 0;
        }
        SpectatorOverrideEntry* found = 0;
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    SpectatorOverrideData* GetValue(BGSBaseAlias* key) const {
        SpectatorOverrideData* value = 0;
        SpectatorOverrideEntry* entry = FindEntry(key);
        if (entry) {
            value = entry->value;
        }
        return value;
    }
};

extern SpectatorOverrideMap DAT_1437142b0;

class BSExtraData {
public:
    void* vtable;
    BSExtraData* next;
    uint8_t type;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;

    TESPackage* FindSpectatorOverrideInteruptPackage(Actor* apActor);
};

// src: PC_PDB_2019 0x1400bf500
TESPackage* ExtraAliasInstanceArray::FindSpectatorOverrideInteruptPackage(Actor* apActor) {
    TESNPC* pNPC = apActor->GetNPC();
    TESPackage* pResult = 0;

    AutoReadLock lock;
    lock.Enter(&AliasArrayLock);

    BGSRefAliasInstanceData* pEnd = pAliasArrayA.end();
    for (BGSRefAliasInstanceData* pIt = pAliasArrayA.begin(); pIt != pEnd && !pResult; ++pIt) {
        if (DAT_1437142b0.GetValue(pIt->pAlias)) {
            SpectatorOverrideData* pData = DAT_1437142b0.GetValue(pIt->pAlias);
            pResult = pNPC->ComputePackage(apActor, pData->pPackageList);
        }
    }

    lock.Leave();
    return pResult;
}
}   // namespace f4m_1400bf500

// @f4 0x1400bf690
namespace f4m_1400bf690 {
class Actor;
class BGSListForm;
class BGSRefAlias;
class TESNPC;
class TESPackage;
class TESQuest;

class Actor {
public:
  TESNPC *GetNPC() const throw();
};

class TESNPC {
public:
  TESPackage *ComputePackage(Actor *apActor, BGSListForm *apFormList) throw();
};

class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
  unsigned int uiWriterThread;
  volatile unsigned int uiLock;
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() throw() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

struct BGSRefAliasInstanceData {
  TESQuest *pQuest;
  BGSRefAlias *pAlias;
  void *pInstancedPackages;
};

template <class T> class AliasArray {
public:
  T *begin() const { return uiSize == 0 ? 0 : pData; }
  T *end() const { return uiSize == 0 ? 0 : pData + uiSize; }
  T *pData;
  unsigned int uiCapacity;
  unsigned int uiPad;
  unsigned int uiSize;
};

struct AliasCorpseData {
  void *pUnk00;
  void *pUnk08;
  BGSListForm *pCorpseOverrideList;
};

template <class T> struct AliasMap {
  struct Entry {
    BGSRefAlias *key;
    T value;
    Entry *next;
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(BGSRefAlias *key) const {
    if (!entries)
      return 0;
    unsigned hash = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(key) >> 3);
    Entry *entry = entries + (static_cast<unsigned __int64>(hash) & (capacity - 1));
    if (!entry || !entry->next)
      return 0;
    while (entry) {
      if (entry->key == key)
        break;
      entry = entry->next;
      if (entry && entry == sentinel)
        return 0;
    }
    return entry;
  }
  T get(BGSRefAlias *key) const {
    T value = 0;
    Entry *entry = find(key);
    if (entry)
      value = entry->value;
    return value;
  }
};
extern AliasMap<AliasCorpseData *> DAT_1437142b8;

class ExtraAliasInstanceArray {
public:
  char extraData[0x18];
  AliasArray<BGSRefAliasInstanceData> pAliasArrayA;
  BSReadWriteLock AliasArrayLock;
  TESPackage *FindCorpseOverrideInteruptPackage(Actor *apActor);
};

// src: PC_PDB_2019 0x1400bf690
TESPackage *ExtraAliasInstanceArray::FindCorpseOverrideInteruptPackage(Actor *apActor) {
  TESNPC *pNPC = apActor->GetNPC();
  TESPackage *pPackage = 0;
  BSAutoReadLock lock(&AliasArrayLock);
  BGSRefAliasInstanceData *pEnd = pAliasArrayA.end();
  for (BGSRefAliasInstanceData *pInst = pAliasArrayA.begin(); pInst != pEnd && !pPackage; ++pInst) {
    BGSRefAliasInstanceData &rInst = *pInst;
    if (DAT_1437142b8.get(rInst.pAlias))
      pPackage = pNPC->ComputePackage(apActor, DAT_1437142b8.get(rInst.pAlias)->pCorpseOverrideList);
  }
  return pPackage;
}
}   // namespace f4m_1400bf690

// @f4 0x1400bf820
namespace f4m_1400bf820 {
class Actor;
class BGSListForm;
class BGSRefAlias;
class TESQuest;
class TESNPC;
class TESPackage;

class BSReadWriteLock {
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};
class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw() {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock *pLock;
};
class TESNPC {
public:
    TESPackage *ComputePackage(Actor *apActor, BGSListForm *apFormList) throw();
};
class Actor {
public:
    TESNPC *GetNPC() const throw();
};

struct BGSRefAliasInstanceData {
    TESQuest *pQuest;
    BGSRefAlias *pAlias;
    void *pInstancedPackages;
};
struct AliasPackageOverrides {
    void *unk00[3];
    BGSListForm *pGuardWarnOverrideList;
};

template <class T> struct AliasMap {
    struct Entry {
        BGSRefAlias *key;
        T value;
        Entry *next;
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *find(BGSRefAlias *key) const {
        if (!entries)
            return 0;
        unsigned hash = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(key) >> 3);
        Entry *entry = entries + (static_cast<unsigned __int64>(hash) & (capacity - 1));
        if (!entry || !entry->next)
            return 0;
        while (entry) {
            if (entry->key == key)
                break;
            entry = entry->next;
            if (entry && entry == sentinel)
                return 0;
        }
        return entry;
    }
    T get(BGSRefAlias *key) const {
        T value = 0;
        Entry *entry = find(key);
        if (entry)
            value = entry->value;
        return value;
    }
};
extern AliasMap<AliasPackageOverrides *> DAT_1437142b8;

class ExtraAliasInstanceArray {
public:
    TESPackage *FindGuardWarnOverrideInteruptPackage(Actor *apActor);
    char extraData[0x18];
    BGSRefAliasInstanceData *pAliasesA;
    unsigned int uiCapacity;
    unsigned int uiPad24;
    unsigned int uiSize;
    unsigned int uiPad2c;
    BSReadWriteLock AliasArrayLock;
    BGSRefAliasInstanceData *begin() const { return uiSize == 0 ? 0 : pAliasesA; }
    BGSRefAliasInstanceData *end() const { return uiSize == 0 ? 0 : pAliasesA + uiSize; }
};

// src: PC_PDB_2019 0x1400bf820
TESPackage *ExtraAliasInstanceArray::FindGuardWarnOverrideInteruptPackage(Actor *apActor) {
    TESNPC *npc = apActor->GetNPC();
    TESPackage *package = 0;
    BSAutoReadLock lock(&AliasArrayLock);
    BGSRefAliasInstanceData *e = end();
    for (BGSRefAliasInstanceData *it = begin(); it != e; ++it) {
        if (package)
            break;
        if (DAT_1437142b8.get(it->pAlias))
            package = npc->ComputePackage(apActor, DAT_1437142b8.get(it->pAlias)->pGuardWarnOverrideList);
    }
    return package;
}
}   // namespace f4m_1400bf820

// @f4 0x1400bf9b0
namespace f4m_1400bf9b0 {
class BSReadWriteLock
{
public:
    void FUN_141b10930();
    void FUN_141b10bf0();

    uint64_t unk00;
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct HandlerInfo
{
    uint8_t unk00[0x20];
    void* handler;  // 20
};

struct HandlerEntry
{
    const void* key;       // 00
    HandlerInfo* value;    // 08
    HandlerEntry* next;    // 10
};

struct HandlerIterator
{
    HandlerEntry* entry;
    HandlerIterator(HandlerEntry* e) : entry(e) {}
};

struct HandlerTable
{
    uint64_t unk00;          // 00
    uint32_t unk08;          // 08
    uint32_t capacity;       // 0C
    uint32_t free;           // 10
    uint32_t good;           // 14
    HandlerEntry* sentinel;  // 18
    uint64_t unk20;          // 20
    HandlerEntry* entries;   // 28

    HandlerIterator Find(const void* key)
    {
        HandlerEntry* found = 0;
        if (entries)
        {
            uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3);
            HandlerEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return HandlerIterator(found);
    }

    HandlerInfo* GetValue(const void* key)
    {
        HandlerInfo* value = 0;
        HandlerIterator it = Find(key);
        if (it.entry)
            value = it.entry->value;
        return value;
    }
};

extern HandlerTable DAT_1437142b0;

struct EventSource;
struct EventTarget;

void* FUN_140da4320(EventSource* source);
EventTarget* FUN_1405bdac0(void* context, EventSource* source, void* handler);

struct EventRegistration
{
    uint64_t unk00;     // 00
    const void* key;    // 08
    uint64_t unk10;     // 10
};

struct EventRegistrationArray : BSTArrayHeapAllocator, BSTArrayBase
{
    EventRegistration* begin() { return size == 0 ? 0 : static_cast<EventRegistration*>(data); }
    EventRegistration* end() { return size == 0 ? 0 : static_cast<EventRegistration*>(data) + size; }
};

struct EventDispatcher
{
    uint8_t unk00[0x18];
    EventRegistrationArray registrations;  // 18
    BSReadWriteLock lock;                  // 30

    EventTarget* FUN_1400bf9b0(EventSource* source);
};

EventTarget* EventDispatcher::FUN_1400bf9b0(EventSource* source)
{
    void* context = FUN_140da4320(source);
    ReadLockScope scope = { &lock };
    EventTarget* result = 0;
    scope.lock->FUN_141b10930();
    EventRegistration* last = registrations.end();
    for (EventRegistration* current = registrations.begin(); current != last; ++current)
    {
        EventRegistration& registration = *current;
        if (result)
            break;
        HandlerIterator it = DAT_1437142b0.Find(registration.key);
        if (it.entry && it.entry->value)
        {
            result = FUN_1405bdac0(context, source, DAT_1437142b0.GetValue(registration.key)->handler);
        }
    }
    if (scope.lock)
        scope.lock->FUN_141b10bf0();
    return result;
}
}   // namespace f4m_1400bf9b0
