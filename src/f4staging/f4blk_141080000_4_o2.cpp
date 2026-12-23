// src/f4staging/f4blk_141080000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141084030
namespace f4m_141084030 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141084030(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141084030

// @f4 0x141084040
namespace f4m_141084040 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141084040(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141084040

// @f4 0x141084090
namespace f4m_141084090 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_141084090(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_141084090

// @f4 0x141084190
namespace f4m_141084190 {
uint64_t FUN_1410843d0();
uint64_t FUN_1408ca350();
uint64_t FUN_141b3d920(uint64_t);

extern unsigned char DAT_142d63e10[];
extern uint64_t DAT_1459d9dc8;

uint64_t FUN_141084190(uint64_t arg1)
{
    FUN_1410843d0();
    FUN_1408ca350();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d63e10);
    const uint64_t callResult3 = FUN_141b3d920(value3);
    DAT_1459d9dc8 = 0;
    return callResult3;
}
}   // namespace f4m_141084190

// @f4 0x1410841d0
namespace f4m_1410841d0 {
class MemoryManager;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired) throw();
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryScope {
  unsigned previous;
  MemoryScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x71; }
  ~MemoryScope() { DAT_146a8c9c0 = previous; }
};
class BSReadWriteLock {
public:
  unsigned threadId;
  volatile unsigned lockValue;
  BSReadWriteLock() throw();
};
class CombatCoverMap {
public:
  CombatCoverMap() throw();
};
class CombatThreatMap {
public:
  CombatThreatMap() throw();
};
class CombatTargetMap {
public:
  CombatTargetMap() throw();
};
class CombatPositionMap {
public:
  CombatPositionMap() throw();
};
class CombatMagicEffectDataManager {
public:
  CombatMagicEffectDataManager() throw();
};
class CombatPathManager {
public:
  CombatPathManager() throw();
};
class CombatBlackboard {
public:
  CombatBlackboard() throw();
  static void *operator new(size_t size) throw() {
    return FUN_141b0efd0(GetMemoryManager(), size, 0, false);
  }
  char data[0x50];
};
extern CombatCoverMap *DAT_145ad73f0;
extern char DAT_145ad8440[];
extern CombatThreatMap *DAT_1458d3478;
extern char DAT_145ad83b0[];
extern CombatTargetMap *DAT_145ad8390;
extern char DAT_145ad8480[];
extern CombatPositionMap *DAT_145a5cd58;
extern char DAT_145ad84c0[];
struct CombatLockedData;
extern CombatLockedData *DAT_145a5c978;
extern char DAT_145ad83a0[];
struct CombatLockedDataSingleton {
  CombatLockedDataSingleton() throw() {
    DAT_145a5c978 = reinterpret_cast<CombatLockedData *>(this);
  }
};
struct CombatLockedData : CombatLockedDataSingleton {
  unsigned value;
  BSReadWriteLock Lock;
  CombatLockedData() throw() {}
};
extern CombatMagicEffectDataManager *DAT_145ad8330;
extern char DAT_145ad8500[];
extern CombatPathManager *DAT_145a5c770;
extern char DAT_145ad8400[];
extern bool DAT_1437c98c0;
extern void *DAT_1459da200;
extern char DAT_1459da260[];
struct ActorTargetEntry;
extern ActorTargetEntry DAT_1437c98e8;
struct LocalActorTargetingMap {
  unsigned __int64 pad00;
  unsigned pad08, capacity, freeCount, goodCount;
  ActorTargetEntry *sentinel;
  unsigned __int64 pad20;
  ActorTargetEntry *entries;
  LocalActorTargetingMap()
      : capacity(0), freeCount(0), goodCount(0), sentinel(&DAT_1437c98e8),
        entries(0) {}
  static void *operator new(size_t size) throw() {
    return FUN_141b0efd0(GetMemoryManager(), size, 0, false);
  }
};
class CombatManager {
public:
  char singletonData[0x20];
  LocalActorTargetingMap *pLocalActorTargetingMap;
  CombatBlackboard *pCombatBlackboard;
  void InitializeData();
};
// src: PC_PDB_2019 0x1410841d0
void CombatManager::InitializeData() {
  MemoryScope context;
  if (!DAT_145ad73f0)
    DAT_145ad73f0 = new (DAT_145ad8440) CombatCoverMap;
  if (!DAT_1458d3478)
    DAT_1458d3478 = new (DAT_145ad83b0) CombatThreatMap;
  if (!DAT_145ad8390)
    DAT_145ad8390 = new (DAT_145ad8480) CombatTargetMap;
  if (!DAT_145a5cd58)
    DAT_145a5cd58 = new (DAT_145ad84c0) CombatPositionMap;
  if (!DAT_145a5c978)
    DAT_145a5c978 = new (DAT_145ad83a0) CombatLockedData;
  if (!DAT_145ad8330)
    DAT_145ad8330 = new (DAT_145ad8500) CombatMagicEffectDataManager;
  if (!DAT_145a5c770)
    DAT_145a5c770 = new (DAT_145ad8400) CombatPathManager;
  if (DAT_1437c98c0)
  {
    void *pbuffer = DAT_1459da260;
    if (DAT_1459da200)
      pbuffer = DAT_1459da200;
    DAT_1459da200 = pbuffer;
  }
  pLocalActorTargetingMap = new LocalActorTargetingMap;
  pCombatBlackboard = new CombatBlackboard;
}
}   // namespace f4m_1410841d0

// @f4 0x141084740
namespace f4m_141084740 {
class MemoryManager;
class Actor;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();  // MemoryManager::Deallocate

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
  unsigned int uiWriterThread;
  volatile unsigned int uiLockCount;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }
  BSReadWriteLock *pLock;
};

class CombatGroup {
public:
  ~CombatGroup() throw();
  bool IsEmpty() const throw();
  static void operator delete(void *apMem) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), apMem, false);
  }
};

template <class T> class NiTMallocInterface {};

template <class T, class TAlloc> class NiTArray {
public:
  virtual ~NiTArray() throw();
  unsigned short GetSize() const throw() { return m_usSize; }
  unsigned short GetEffectiveSize() const throw() { return m_usESize; }
  T GetAt(unsigned int uiIndex) const throw() { return m_pBase[uiIndex]; }
  void SetAt(unsigned int uiIndex, const T &element) throw() {
    if (uiIndex >= m_usSize) {
      m_usSize = (unsigned short)(uiIndex + 1);
      if (element != T(0))
        m_usESize++;
    } else {
      if (element != T(0)) {
        if (m_pBase[uiIndex] == T(0))
          m_usESize++;
      } else {
        if (m_pBase[uiIndex] != T(0))
          m_usESize--;
      }
    }
    m_pBase[uiIndex] = element;
  }
  void Compact() throw();

  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

template <unsigned int B, unsigned int A> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern void FUN_141089dc0(const ActorHandle &arKey, const __int64 &arValue) throw();  // BSTScatterTableKernel<...>::NoOpFunctor

struct LocalActorTargetingMap {
  struct Entry {
    ActorHandle key;
    __int64 value;
    Entry *next;
  };
  unsigned __int64 pad00;
  unsigned int pad08, capacity, free, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline void Clear() throw() {
    if (entries) {
      Entry *e = entries;
      unsigned int n = capacity;
      while (n) {
        --n;
        if (e->next) {
          FUN_141089dc0(ActorHandle(e->key), e->value);
          e->next = 0;
        }
        ++e;
      }
    } else {
      capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
  }
};

class CombatBlackboard;
struct AITimeStamp { float fTime; };
struct AITimer { float fStart, fEnd; };

class CombatManager {
public:
  void UpdateMainThread(bool abTimeStopped);
  void UpdateLowMovement() throw();
  void UpdateCombatMusic() throw();

  void *pSingletonPad;                                // +0x00
  NiTPrimitiveArray<CombatGroup *> CombatGroups;      // +0x08
  LocalActorTargetingMap *pLocalActorTargetingMap;    // +0x20
  CombatBlackboard *pCombatBlackboard;                // +0x28
  BSReadWriteLock CombatGroupLock;                    // +0x30
  BSReadWriteLock LocalActorLock;                     // +0x38
  AITimeStamp fCombatMusicStartedTimeStamp;           // +0x40
  AITimer CombatMusicStopTimer;                       // +0x44
  AITimer CombatMusicUpdateTimer;                     // +0x4c
  unsigned int uiCombatantCount;                      // +0x54
  unsigned int uiNextGroupID;                         // +0x58
};

// src: PC_PDB_2019 0x141084740
void CombatManager::UpdateMainThread(bool abTimeStopped) {
  unsigned int uiSize = CombatGroups.GetSize();
  if (uiSize) {
    BSAutoWriteLock lock(&CombatGroupLock);
    for (unsigned int i = 0; i < uiSize; ++i) {
      CombatGroup *pGroup = CombatGroups.GetAt(i);
      if (pGroup && pGroup->IsEmpty()) {
        delete pGroup;
        CombatGroups.SetAt(i, 0);
      }
    }
    if (!CombatGroups.GetEffectiveSize()) {
      CombatGroups.Compact();
      pLocalActorTargetingMap->Clear();
    }
  }
  if (!abTimeStopped)
    UpdateLowMovement();
  UpdateCombatMusic();
}
}   // namespace f4m_141084740

// @f4 0x1410848e0
namespace f4m_1410848e0 {
// src: RTTI
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void AddReference() { _InterlockedIncrement(&referenceCount); }

    void ReleaseReference()
    {
        if (((_InterlockedExchangeAdd(&referenceCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long referenceCount;
};

// src: reasoned name for the combat state reached from each actor
struct CombatController {
    std::aligned_storage<0x90, 8>::type combatState;
    float updateDelay;
};

// src: RTTI
struct Actor : TESForm, BSHandleRefObject {
    std::aligned_storage<0x2f8, 8>::type actorState;
    CombatController* combatController;
};

// src: reasoned name for a combat group record keyed by an actor handle
struct CombatGroupMember {
    uint32_t actorHandle;

    uint32_t GetActorHandle() const { return actorHandle; }
    std::aligned_storage<0x10, 8>::type memberState;
};

// src: RTTI
struct CombatGroup {
    std::aligned_storage<0x20, 8>::type groupState;
    BSTArrayHeapAllocator members;
    BSTArrayBase memberCount;
};

// src: RTTI
struct NiCombatGroupArray {
    virtual ~NiCombatGroupArray();

    CombatGroup** groups;
    uint16_t capacity;
    uint16_t firstFreeEntry;
    uint16_t size;
    uint16_t growBy;
};

// src: reasoned name for the combat group owner
struct CombatGroupManager {
    void* managerState;
    NiCombatGroupArray combatGroups;

    void UpdateDelayedActors();
};

// src: reasoned names for the pending actor collection and its insertion value
struct PendingActors {
    // src: reasoned name for the packed capacity and storage mode
    struct StorageHeader {
        unsigned capacity : 31;
        unsigned inlineStorage : 1;

        StorageHeader() : capacity(0) {}
    };

    StorageHeader header;
    union {
        Actor** heapActors;
        Actor* localActors[128];
    };
    BSTArrayBase count;

    PendingActors() { header.inlineStorage = 1; }

    Actor** Data() { return header.inlineStorage ? localActors : heapActors; }

    Actor*& operator[](uint32_t index) { return Data()[index]; }
};

// src: reasoned name for the actor and reference passed to the insertion routine
struct PendingActor {
    Actor* actor;
    Actor* reference;
};

// src: reasoned name for the handle resolution and its retained actor
struct ActorLookup {
    Actor* resolved;
    Actor* retained;

    Actor*& ResetOutput()
    {
        resolved = nullptr;
        return resolved;
    }
};

void FUN_140023740(const uint32_t& handle, Actor*& actor);
void FUN_141087a10(PendingActors* actors, const PendingActor& actor);
bool FUN_140daf800(Actor* actor);
void FUN_140d7c920(Actor* actor, float delay);
void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11be0(PendingActors* array);

// src: reasoned name from clearing and reapplying positive combat update delays
void CombatGroupManager::UpdateDelayedActors()
{
    PendingActors actors;
    FUN_141b10d00(&actors.count);

    const auto collectActor = [&actors](const CombatGroupMember& member) {
        ActorLookup lookup;
        FUN_140023740(member.GetActorHandle(), lookup.ResetOutput());
        lookup.retained = lookup.resolved;
        Actor* reference = lookup.retained;
        if (reference) {
            CombatController* controller = reference->combatController;
            if (controller && !(controller->updateDelay <= 0.0f)) {
                reference->AddReference();
                reference = lookup.resolved;
                PendingActor pending = {reference, reference};
                FUN_141087a10(&actors, pending);
            }
            reference->ReleaseReference();
        }
    };

    for (uint32_t groupIndex = 0; groupIndex < combatGroups.firstFreeEntry; ++groupIndex) {
        CombatGroup* group = combatGroups.groups[groupIndex];
        if (!group)
            continue;

        const uint32_t memberCount = group->memberCount.size;
        for (uint32_t memberIndex = 0; memberIndex < memberCount; ++memberIndex) {
            const CombatGroupMember* members = static_cast<const CombatGroupMember*>(group->members.data);
            collectActor(members[memberIndex]);
        }
    }

    uint32_t index = 0;
    uint32_t pendingCount = actors.count.size;
    if (pendingCount) {
        do {
            CombatController* controller = actors[index]->combatController;
            if (controller) {
                const float delay = controller->updateDelay;
                controller->updateDelay = 0.0f;
                if (FUN_140daf800(actors[index]))
                    FUN_140d7c920(actors[index], delay);
                pendingCount = actors.count.size;
            }
        } while (++index < pendingCount);
    }

    if (actors.header.inlineStorage || actors.heapActors) {
        Actor** actor = actors.Data();
        if (pendingCount != 0) {
            size_t remaining = pendingCount;
            do {
                if (*actor)
                    (*actor)->ReleaseReference();
                ++actor;
            } while (--remaining);
        }
        FUN_141b11be0(&actors);
        actors.count.size = 0;
    }
    FUN_141b10fc0(&actors.count);
}
}   // namespace f4m_1410848e0

// @f4 0x141084b70
namespace f4m_141084b70 {
uint64_t FUN_141087c50(uint64_t, uint64_t);

extern uint64_t DAT_1459d9dc8;

uint64_t FUN_141084b70(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = DAT_1459d9dc8;
    outputValue1 = arg2;
    const uint64_t callResult1 = FUN_141087c50(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_141084b70

// @f4 0x141084db0
namespace f4m_141084db0 {
// Does nothing (an empty override or callback).
void FUN_141084db0()
{
}
}   // namespace f4m_141084db0

// @f4 0x141084dc0
namespace f4m_141084dc0 {
void FUN_141025f10(void* item, void* arg);

struct ItemTable_141084dc0 {
    uint8_t unk00[0x10];
    void** items;
    uint8_t unk18[0x2];
    uint16_t count;
};

void FUN_141084dc0(ItemTable_141084dc0* table, void* arg)
{
    uint32_t i = 0;
    while (i < table->count) {
        void* item = table->items[i];
        if (item != 0)
            FUN_141025f10(item, arg);
        i++;
    }
}
}   // namespace f4m_141084dc0

// @f4 0x141084ef0
namespace f4m_141084ef0 {
struct Reference;
struct RegisteredGroup
{
    const void* vtable;
    void* registrations;
    uint32_t registrationCapacity;
    uint32_t registrationAllocatorFlags;
    uint32_t registrationCount;
    uint32_t groupFlags;
    void* groupOwner;
    void* groupData;
    uint32_t memberCount;
};

struct GroupArray
{
    const void* vtable;
    RegisteredGroup** entries;
    uint16_t capacity;
    uint16_t extent;
    uint16_t count;
    uint16_t growBy;
};

struct RegisteredGroups
{
    const void* vtable;
    GroupArray groups;
};

bool FUN_141025f90(RegisteredGroup* group, const Reference* reference);

uint32_t FUN_141084ef0(const RegisteredGroups* registry, const Reference* reference)
{
    uint32_t total = 0;
    if (reference)
    {
        for (uint32_t index = 0; index < registry->groups.extent; ++index)
        {
            RegisteredGroup* group = registry->groups.entries[index];
            if (group && FUN_141025f90(group, reference))
                total += group->memberCount;
        }
    }
    return total;
}
}   // namespace f4m_141084ef0

// @f4 0x141084f90
namespace f4m_141084f90 {
class Actor;

class CombatGroup
{
public:
    bool GetTargetLost(Actor* apTarget) const;
    float GetTargetLastKnownTime(Actor* apTarget) const;
};

extern float DAT_142c48d68;
extern float DAT_142c48d60;
extern float DAT_1437237c8;

class CombatManager
{
public:
    float GetTargetLostPercentage(Actor* apTarget) const;

    char pad00[0x10];
    CombatGroup** pCombatGroups;    // 0x10
    uint16_t usMaxSize;             // 0x18
    uint16_t usSize;                // 0x1a
};

// src: PC_PDB_2019 0x141084f90
float CombatManager::GetTargetLostPercentage(Actor* apTarget) const
{
    float fLowest = DAT_142c48d68;
    for (uint32_t i = 0; i < usSize; i++)
    {
        CombatGroup* pGroup = pCombatGroups[i];
        if (pGroup && !pGroup->GetTargetLost(apTarget))
        {
            float fTime = pGroup->GetTargetLastKnownTime(apTarget);
            if (fLowest >= fTime)
                fLowest = fTime;
        }
    }
    float fResult = fLowest / DAT_1437237c8;
    return fResult >= DAT_142c48d60 ? DAT_142c48d60 : fResult;
}
}   // namespace f4m_141084f90
