// src/f4staging/f4blk_140890000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14089f5c0
namespace f4m_14089f5c0 {
class Actor;
class CombatManager;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class CombatBehaviorTreeManager;
class CombatBehaviorTree;
class TESCombatStyle;
class BGSLoadFormBuffer;
class CombatController;
enum COMBAT_STANCE { COMBAT_STANCE_NONE };

class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};
class BSFixedStringCS : public BSFixedString {};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

struct ActorHandle {
  unsigned id;
  ActorHandle() : id(0) {}
};
class Actor {
public:
  ActorHandle FUN_140d89690();
};
class BGSLoadFormData {
public:
  Actor *FUN_140d064c0();
};

class BGSLoadGameBuffer {
public:
  char pad0[0x28];
  void LoadDataEndian(void *apData, unsigned auiSize, unsigned auiElementSize);
  unsigned LoadVariableSizedValue();
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
public:
  BGSLoadFormData formData;
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer() : object(0) {}
  NiPointer(T *p) : object(Acquire(p)) {}
  NiPointer(const NiPointer &o) : object(Acquire(o.object)) {}
  static T *Acquire(T *p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
    return p;
  }
  ~NiPointer() {
    if (object) {
      unsigned count = _InterlockedDecrement(&object->refCount);
      if (count == 0)
        object->DeleteThis();
    }
  }
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned count = _InterlockedDecrement(&old->refCount);
        if (count == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
  T *operator->() const { return object; }
  T *get() const { return object; }
  operator T *() const { return object; }
};

class CombatObject : public NiRefObject {};
class CombatAimController : public CombatObject {
public:
  CombatController *pController;
};
class CombatViewController : public CombatObject {
public:
  char pad[0x10];
  CombatController *pController;
};
class CombatArea : public CombatObject {
public:
  CombatController *pController;
};
class CombatTargetSelector : public CombatObject {
public:
  CombatController *pController;
};

extern bool FUN_14001de60(BGSLoadGameBuffer *self, ActorHandle &arhHandle);
extern void FUN_140d06e20(BGSLoadGameBuffer *self, void *apData, unsigned auiSize, unsigned auiElementSize);
extern CombatGroup *FUN_141086e90(CombatManager *self, unsigned auiGroupID);
extern bool FUN_1408aa200(void *self, unsigned aiNewSize);
extern CombatObject *FUN_14108b190(BGSLoadGameBuffer *apLoadGameBuffer);
extern bool FUN_141b10ff0(BSTArrayHeapAllocator *self, unsigned aiMinNewSize, unsigned aiElemSize);
extern bool FUN_141b11070(BSTArrayHeapAllocator *self, unsigned aiMinNewSizeInItems, unsigned aiFrontCopyCount, unsigned aiShiftCount, unsigned aiBackCopyCount, unsigned aiElemSize);
extern bool FUN_1408aa3b0(void *self, unsigned aiNewSize);
extern bool FUN_1408aa4e0(void *self, unsigned aiNewSize);
extern void FUN_140d06d40(BGSLoadGameBuffer *self, BSFixedStringCS &arFixedString);
extern CombatBehaviorTreeManager &FUN_1408a95c0();
extern const CombatBehaviorTree *FUN_1410ca080(const CombatBehaviorTreeManager *self, const BSFixedString &arTreeName);
extern void FUN_1408a9980(void *self);
extern void FUN_140e8f110(void *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void FUN_14108f140(CombatState *self, BGSLoadFormBuffer *apLoadGameBuffer);
extern void FUN_1410400f0(CombatInventory *self, BGSLoadFormBuffer *apLoadGameBuffer);
extern void FUN_1410017d0(CombatBlackboard *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void FUN_1410c0570(CombatBehaviorController *self, BGSLoadFormBuffer *apLoadGameBuffer);

extern CombatManager *DAT_1459d9dc8;

template <class T> struct PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  T *Items() { return static_cast<T *>(data); }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  void SetSize(unsigned newSize) {
    if (!newSize) {
      if (data)
        size = 0;
    } else if (newSize != size && newSize > capacity) {
      bool ok = !capacity ? FUN_141b10ff0(this, newSize, 8)
                          : FUN_141b11070(this, newSize, size, 0, 0, 8);
      if (!ok)
        return;
    }
    size = newSize;
  }
};

__forceinline unsigned HashKey(const BSFixedString &key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
  return crc;
}

struct TreeTable {
  struct Entry {
    BSFixedString key;
    const CombatBehaviorTree *value;
    Entry *next;
    Entry(const BSFixedString &k, const CombatBehaviorTree *v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  __forceinline bool Insert(Entry *cells, unsigned h, const BSFixedString &key, const CombatBehaviorTree *const &value) {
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
      if (p->key.data == key.data) {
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
  __forceinline void SetAt(const BSFixedString &key, const CombatBehaviorTree *const &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
    unsigned h = crc;
    while (!Insert(entries, h, key, value))
      FUN_1408a9980(this);
  }
};

class CombatEventSource {
public:
  char pad[0x40];
};

class AITimer {
public:
  char pad[8];
};

class CombatController : public CombatEventSource {
public:
  void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);

  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard *pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker;
  ActorHandle hTarget;
  ActorHandle hLastTarget;
  COMBAT_STANCE eCurrentStance;
  COMBAT_STANCE eDesiredStance;
  TESCombatStyle *pCurrentCombatStyle;
  AITimer UpdateTimer;
  float fLowMovementDelta;
  PtrArray<CombatAimController *> AimControllerArray;
  CombatAimController *pActiveAimController;
  CombatAimController *pCurrentAimController;
  PtrArray<CombatViewController *> ViewControllerArray;
  CombatViewController *pActiveViewController;
  PtrArray<NiPointer<CombatArea> > CombatAreaArray;
  CombatArea *pActiveCombatArea;
  PtrArray<CombatTargetSelector *> TargetSelectorArray;
  NiPointer<CombatTargetSelector> spDefaultTargetSelector;
  CombatTargetSelector *pActiveTargetSelector;
  PtrArray<NiPointer<CombatObject> > CombatObjectArray;
  char padMap[8];
  TreeTable BehaviorTreeMap;
  unsigned uiCacheCount;
  unsigned padCache;
  NiPointer<Actor> spCachedAttacker;
  NiPointer<Actor> spCachedTarget;
  bool bFirstUpdate;
  bool bStopCombat;
  bool bStoppingCombat;
  bool bPaused;
  bool bInactive;
};

// src: PC_PDB_2019 0x14089f5c0
void CombatController::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  int icombatGroupID;
  FUN_14001de60(apLoadGameBuffer, hAttacker);
  hAttacker = apLoadGameBuffer->formData.FUN_140d064c0()->FUN_140d89690();
  FUN_14001de60(apLoadGameBuffer, hTarget);
  hLastTarget = hTarget;
  icombatGroupID = 0;
  apLoadGameBuffer->LoadDataEndian(&icombatGroupID, 4, 4);
  pCombatGroup = FUN_141086e90(DAT_1459d9dc8, icombatGroupID);
  apLoadGameBuffer->LoadDataEndian(&eCurrentStance, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&eDesiredStance, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&bFirstUpdate, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&bStopCombat, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&bStoppingCombat, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&bPaused, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&bInactive, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&fLowMovementDelta, 4, 4);
  FUN_140e8f110(&UpdateTimer, apLoadGameBuffer);

  unsigned uiaimCount = apLoadGameBuffer->LoadVariableSizedValue();
  FUN_1408aa200(&AimControllerArray, uiaimCount);
  for (unsigned i = 0; i < uiaimCount; ++i) {
    CombatAimController *&slot = AimControllerArray[i];
    CombatAimController *p = static_cast<CombatAimController *>(FUN_14108b190(apLoadGameBuffer));
    slot = p;
    p->pController = (CombatController *)this;
  }

  unsigned uiactiveAimControllerIndex = 0xFFFFFFFF;
  apLoadGameBuffer->LoadDataEndian(&uiactiveAimControllerIndex, 4, 4);
  pActiveAimController = uiactiveAimControllerIndex != 0xFFFFFFFF ? AimControllerArray[uiactiveAimControllerIndex] : 0;
  unsigned uicurrentAimControllerIndex = 0xFFFFFFFF;
  apLoadGameBuffer->LoadDataEndian(&uicurrentAimControllerIndex, 4, 4);
  pCurrentAimController = uicurrentAimControllerIndex != 0xFFFFFFFF ? AimControllerArray[uicurrentAimControllerIndex] : 0;

  unsigned uiviewCount = apLoadGameBuffer->LoadVariableSizedValue();
  ViewControllerArray.SetSize(uiviewCount);
  for (unsigned i = 0; i < uiviewCount; ++i) {
    CombatViewController *&slot = ViewControllerArray[i];
    CombatViewController *p = static_cast<CombatViewController *>(FUN_14108b190(apLoadGameBuffer));
    slot = p;
    p->pController = (CombatController *)this;
  }
  unsigned uiactiveViewControllerIndex = 0xFFFFFFFF;
  apLoadGameBuffer->LoadDataEndian(&uiactiveViewControllerIndex, 4, 4);
  pActiveViewController = uiactiveViewControllerIndex != 0xFFFFFFFF ? ViewControllerArray[uiactiveViewControllerIndex] : 0;

  unsigned uiareaCount = apLoadGameBuffer->LoadVariableSizedValue();
  FUN_1408aa3b0(&CombatAreaArray, uiareaCount);
  for (unsigned i = 0; i < uiareaCount; ++i) {
    NiPointer<CombatArea> &slot = CombatAreaArray[i];
    slot = static_cast<CombatArea *>(FUN_14108b190(apLoadGameBuffer));
    slot->pController = (CombatController *)this;
  }
  unsigned uiactiveCombatAreaIndex = 0xFFFFFFFF;
  apLoadGameBuffer->LoadDataEndian(&uiactiveCombatAreaIndex, 4, 4);
  pActiveCombatArea = (uiactiveCombatAreaIndex != 0xFFFFFFFF ? NiPointer<CombatArea>(CombatAreaArray[uiactiveCombatAreaIndex]) : NiPointer<CombatArea>()).get();

  unsigned uiselCount = apLoadGameBuffer->LoadVariableSizedValue();
  TargetSelectorArray.SetSize(uiselCount);
  for (unsigned i = 0; i < uiselCount; ++i) {
    CombatTargetSelector *&slot = TargetSelectorArray[i];
    CombatTargetSelector *p = static_cast<CombatTargetSelector *>(FUN_14108b190(apLoadGameBuffer));
    slot = p;
    p->pController = (CombatController *)this;
  }
  spDefaultTargetSelector = static_cast<CombatTargetSelector *>(FUN_14108b190(apLoadGameBuffer));
  pActiveTargetSelector = static_cast<CombatTargetSelector *>(FUN_14108b190(apLoadGameBuffer));

  unsigned uiobjCount = apLoadGameBuffer->LoadVariableSizedValue();
  FUN_1408aa4e0(&CombatObjectArray, uiobjCount);
  for (unsigned i = 0; i < uiobjCount; ++i)
    CombatObjectArray[i] = FUN_14108b190(apLoadGameBuffer);

  unsigned uiTreeCount = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < uiTreeCount; ++i) {
    BSFixedStringCS treeName;
    FUN_140d06d40(apLoadGameBuffer, treeName);
    BSFixedStringCS overrideTreeName;
    FUN_140d06d40(apLoadGameBuffer, overrideTreeName);
    const CombatBehaviorTree *tree = FUN_1410ca080(&FUN_1408a95c0(), overrideTreeName);
    if (tree)
      BehaviorTreeMap.SetAt(treeName, tree);
  }

  FUN_14108f140(pCombatState, apLoadGameBuffer);
  FUN_1410400f0(pCombatInventory, apLoadGameBuffer);
  FUN_1410017d0(pCombatBlackboard, apLoadGameBuffer);
  FUN_1410c0570(pBehaviorController, apLoadGameBuffer);
}
}   // namespace f4m_14089f5c0

// @f4 0x14089fd00
namespace f4m_14089fd00 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatController;
class CombatGroup;
class CombatManager;
class BGSLoadFormBuffer;
extern bool FUN_141084e20(CombatManager *self, Actor &arActor, CombatGroup *apGroup);
extern CombatGroup *FUN_141086f10(CombatManager *self);
extern bool FUN_141026550(CombatGroup *self, Actor *apActor);
extern bool FUN_141025d50(CombatGroup *self, Actor *apActor);
extern void FUN_141026d20(CombatGroup *self, Actor *apTarget);
extern CombatManager *DAT_1459d9dc8;
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char controllerState2[0x20];
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  void InitLoadGame(BGSLoadFormBuffer *);
};

// src: PC_PDB_2019 0x14089fd00
void CombatController::InitLoadGame(BGSLoadFormBuffer *) {
  ActorRef spattacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
  ActorRef sptarget(ActorSource(spCachedTarget, ActorHandle(hTarget)));
  if (!FUN_141084e20(DAT_1459d9dc8, *spattacker.actor, pCombatGroup)) {
    pCombatGroup = FUN_141086f10(DAT_1459d9dc8);
    FUN_141026550(pCombatGroup, spattacker.actor);
    if (sptarget.actor) {
      FUN_141025d50(pCombatGroup, sptarget.actor);
      FUN_141026d20(pCombatGroup, sptarget.actor);
    }
  }
}
}   // namespace f4m_14089fd00
