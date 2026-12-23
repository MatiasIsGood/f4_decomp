// src/f4staging/f4blk_140ff0000_c_f4_mbstarray-bsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include <float.h>
#include <new>

// @f4 0x140ffca60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140ffca60 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

struct BlackboardReadGuard {
  BSReadWriteLock *lock;
  explicit BlackboardReadGuard(BSReadWriteLock *p) : lock(p) { lock->LockForRead(); }
  ~BlackboardReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
};

class CombatBlackboard {
public:
  unsigned char Map[0x30];
  CombatBehaviorStack Stack;
  BSReadWriteLock Lock;
};

class CombatTarget;
class CombatMember;
class CombatCluster;
class CombatGroupDetectionListener;

class CombatGroup {
public:
  unsigned uiGroupID, uiGroupNum;
  BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
  BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
  NiPointer<CombatGroupDetectionListener> spDetectionListener;
  BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
  AITimer CombatStrengthTimer, UpdateTimer, CombatMusicUpdateTimer, StealthPointUpdateTimer;
  CombatBlackboard *pCombatBlackboard;
};

class CombatEventSource {
  unsigned char Map[0x30];
  BSSpinLock Lock;
  unsigned uiRegisteredEvents, uiModifiedCount;
};

class CombatController : public CombatEventSource {
public:
  CombatGroup *pCombatGroup;
};
namespace CombatMathUtilities {
class GenericShape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
  char shapeData[156];
  GenericShape() : ucType(255) {}
};
} // namespace CombatMathUtilities
class TESForm;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
extern unsigned DAT_1438cce04, DAT_145aa4390;
extern float DAT_145ac7a08;
class CombatObjectBase : public NiRefObject {
public:
  virtual ~CombatObjectBase();
};

class CombatObject : public CombatObjectBase {};

class CombatArea : public CombatObject {
public:
  virtual ~CombatArea();

  CombatController *pCombatController;
  TESForm *pOwner;
  AITimer UpdateTimer;
  unsigned ePriority;
  bool bEnabled, bActive;
};

class CombatAreaShape : public CombatArea {
public:
  virtual ~CombatAreaShape();
  CombatMathUtilities::GenericShape Shape;
  TESForm *pSpace;
  CombatAreaShape(CombatController *, TESForm *, const CombatMathUtilities::GenericShape &);
};

class CombatAreaReference : public CombatAreaShape {
public:
  RefHandle hRef;
  AITimer UpdateRefTimer;
  virtual ~CombatAreaReference();
  __forceinline CombatAreaReference(CombatController *controller)
      : CombatAreaShape(controller, 0, CombatMathUtilities::GenericShape()), hRef() {
    UpdateRefTimer.fStartTime = -FLT_MAX;
    UpdateRefTimer.fTargetTime = -FLT_MAX;
    hRef.iBits = DAT_1438cce04;
    const float now = DAT_145ac7a08;
    float &startTime = UpdateTimer.fStartTime;
    UpdateTimer.fTargetTime = 0.25f;
    startTime = now;
  }
};

class CombatAreaHoldPosition : public CombatAreaReference {
public:
  class Area {
  public:
    CombatMathUtilities::GenericShape Shape;
    TESForm *pSpace;
    RefHandle hRef;
    Area(const CombatMathUtilities::GenericShape &shape, TESForm *space, RefHandle ref)
        : Shape(shape), pSpace(space), hRef(ref) {}
    Area(const Area &);
  };
  enum HOLD_AREA { FirstArea, SecondArea, ThirdArea };
  struct HoldEntry {
    HOLD_AREA kind;
    Area area;
    HoldEntry(HOLD_AREA type, const CombatMathUtilities::GenericShape &shape, TESForm *space, RefHandle ref)
        : kind(type), area(shape, space, ref) {}
    HoldEntry(HOLD_AREA type, const Area &source) : kind(type), area(source) {}
  };
  typedef BSTArray<HoldEntry, BSTArrayHeapAllocator> AreaArray;
  static __forceinline HoldEntry &Back(AreaArray &array) {
    return static_cast<HoldEntry *>(array.data)[array.size - 1];
  }
  static __forceinline unsigned Append(AreaArray &array, const HoldEntry &copy) {
    const HOLD_AREA kind = copy.kind;
    unsigned index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array),
                                            array.capacity, sizeof(HoldEntry));
    HoldEntry *dest = static_cast<HoldEntry *>(array.data) + index;
    new (dest) HoldEntry(kind, copy.area);
    return index;
  }
  AreaArray HoldAreaArray;
  AITimer InvalidateAreaTimer;
  int iActiveAreaIndex;

protected:
  void SetActiveArea(int);
  long EligibleIndex(int kind, unsigned index);

public:
  virtual ~CombatAreaHoldPosition();
  CombatAreaHoldPosition(CombatController *, Area *const);
};

extern char DAT_145ad7328;
extern unsigned DAT_145ad7398, DAT_145ad739c, DAT_145ad73a0;
// The lookup passes the key by address and forwards the returned set directly to the membership test.
extern void *FUN_140ffe990(const CombatBlackboard *board, void *key);
extern bool FUN_140c2e650(void *set, const RefHandle &handle);
class CombatPtr {
public:
  const void *pPointer;
  unsigned uiOffset;
};

class CombatDelegateBase {
public:
  CombatPtr pObjectPtr;
  void (*pFunction)();
};

extern void FUN_1409b3be0(CombatDelegateBase *, CombatAreaHoldPosition *);
// Only the event callback addresses are stored here.
extern void FUN_140ffe590(), FUN_140ffe4a0(), FUN_140ffe510();
extern void FUN_14087a350(CombatEventSource *, unsigned, const CombatDelegateBase &);

__forceinline long CombatAreaHoldPosition::EligibleIndex(int kind, unsigned index) {
  if (kind == ThirdArea) {
    HoldEntry &last = Back(HoldAreaArray);
    CombatBlackboard *board = pCombatController->pCombatGroup->pCombatBlackboard;
    bool excluded;
    {
      BlackboardReadGuard guard(&board->Lock);
      void *set = FUN_140ffe990(board, &DAT_145ad7328);
      excluded = set && FUN_140c2e650(set, last.area.hRef);
    }
    if (excluded)
      return -1;
  }
  return index;
}

// src: PC_PDB_2019 0x140ffca60
CombatAreaHoldPosition::CombatAreaHoldPosition(CombatController *apCombatController,
                                               Area *const arHoldAreaArray)
    : CombatAreaReference(apCombatController) {
  InvalidateAreaTimer.fStartTime = -FLT_MAX;
  InvalidateAreaTimer.fTargetTime = -FLT_MAX;
  iActiveAreaIndex = -1;
  long active = -1;
  for (int kind = 0; kind < 3; ++kind) {
    const Area &area = arHoldAreaArray[kind];
    if (!area.pSpace)
      continue;
    const unsigned index =
        Append(HoldAreaArray, HoldEntry(static_cast<HOLD_AREA>(kind), area.Shape, area.pSpace, area.hRef));
    const long eligible = EligibleIndex(kind, index);
    active = active > eligible ? active : eligible;
  }
  ePriority = arHoldAreaArray[0].hRef.iBits == DAT_145aa4390 ? 5 : 3;
  SetActiveArea(static_cast<int>(active));
  {
    CombatDelegateBase delegate;
    FUN_1409b3be0(&delegate, this);
    delegate.pFunction = FUN_140ffe590;
    FUN_14087a350(pCombatController, DAT_145ad7398, delegate);
    FUN_1409b3be0(&delegate, this);
    delegate.pFunction = FUN_140ffe4a0;
    FUN_14087a350(pCombatController, DAT_145ad739c, delegate);
    FUN_1409b3be0(&delegate, this);
    delegate.pFunction = FUN_140ffe510;
    FUN_14087a350(pCombatController, DAT_145ad73a0, delegate);
  }
}
}   // namespace f4m_140ffca60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
