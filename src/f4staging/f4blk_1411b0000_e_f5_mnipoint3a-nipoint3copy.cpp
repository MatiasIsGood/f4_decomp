// src/f4staging/f4blk_1411b0000_e_f5_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include <math.h>
#include "Actor.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"

// @f4 0x1411be240
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1411be240 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// Both actor calls receive the target actor first.
extern bool FUN_140dab700(const Actor *, const NiPoint3 &, float);
extern float FUN_140db6ec0(const Actor *);
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) {
    handle.iBits = (ptr ? DAT_1438cce04 : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};

extern float DAT_145ac7a08;
inline bool HasElapsed(const AITimer &timer) { return DAT_145ac7a08 - timer.fStartTime >= timer.fTargetTime; }
template <class T> class CombatBlackboardKey;
extern CombatBlackboardKey<AITimer> DAT_145ada228;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const;
};

class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(const T &aFlags) : Flags(aFlags) {}
};
void *AllocateDefaultAlignedBytes(unsigned __int64 aSize);
class CombatObject : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  // Q14: A failed allocation skips construction.
  static void *operator new(size_t aSize) throw() { return AllocateDefaultAlignedBytes(aSize); }
};
class CombatState {
public:
  bool GetTargetLastKnownLocation(NiPoint3 &arLastKnownLocation) const;
};
class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange;
};
class CombatMember;
class CombatGroup {
public:
  char groupState[0x20];
  BSTArray<CombatMember *, BSTArrayHeapAllocator> MemberArray;
  char targets[0x40];
  CombatBlackboard *pCombatBlackboard;
};
class CombatController {
public:
  char eventSource[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char controllerState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  CombatState *GetCombatState() const { return pCombatState; }
};
// The call passes the same three coordinates written by GetTargetLastKnownLocation.
extern bool FUN_1408a10f0(const CombatController *self, const NiPoint3 &arLocation, float afRadius);
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() { return DAT_146a8c8f0->pController->pCombatController; }

class CombatAIFormulas {
public:
  static void CalcCoverRanges(Actor *apActor, const NiPoint3 &arTargetLocation, CombatRange &arCoverRange);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
};

class CombatCoverSearchData {
public:
  char searchData[0x78];
  CombatCoverSearchData(CombatController *apCombatController, CombatFlagsT<int> aFlags,
                        const CombatRange &arCoverRange, const CombatRange &arMaximumCoverRange);
  ~CombatCoverSearchData();
};
class CombatCoverSearch : public CombatObject {
public:
  char searchState[0x168];
  CombatCoverSearch(const CombatCoverSearchData &arSearchData);
};
class CombatCoverSearchResult : public CombatObject {
public:
  char resultState[0x10];
  CombatCoverSearchResult(CombatCoverSearch *apCoverSearch);
};
// Both assignments use the concrete search types constructed immediately before each call.
extern NiPointer<CombatCoverSearch> &FUN_1408b3cb0(NiPointer<CombatCoverSearch> *self,
                                                   CombatCoverSearch *apObject);
extern NiPointer<CombatCoverSearchResult> &FUN_1408b3d30(NiPointer<CombatCoverSearchResult> *self,
                                                         CombatCoverSearchResult *apObject);

namespace CombatMathUtilities {
struct ShapeHeader {
  unsigned short usID;
  unsigned char eType;
  bool bFlag;
};
struct PlaneShape {
  ShapeHeader header;
  NiPoint3 normal;
  float fDistance;
  NiPoint3 point;
};
class GenericShape {
public:
  char shapeData[0xa0];
  template <class T> GenericShape(const T &arShape) {
    memcpy_s(shapeData, sizeof(shapeData), &arShape, sizeof(T));
  }
};
} // namespace CombatMathUtilities
extern unsigned char DAT_145a5cfd0;

class CombatPathingRequest {
public:
  void AddSearchArea(const CombatMathUtilities::GenericShape &arShape, unsigned short ausSearchAreaID,
                     bool abAddUnique);
};
class CombatPath : public CombatObject {
public:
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
  virtual CombatPathingRequest *GetPathingRequest();
};
// The assignment takes the path returned by CreateGenericPath and its return value is unused.
extern NiPointer<CombatPath> &FUN_140863fb0(NiPointer<CombatPath> *self, CombatPath *apObject);
extern void FUN_1411dad30(CombatPath *self, float afDistance);
extern void FUN_1411dad60(CombatPath *self, float afDistance);

class CombatPathingGoalPolicyFindFlankCover {
public:
  CombatPathingGoalPolicyFindFlankCover(CombatCoverSearch *apCoverSearch, float afTargetHeading)
      : pRequest(0), spCoverSearch(apCoverSearch) {
    if (spCoverSearch)
      spCoverSearch->IncRefCount();
    fTargetHeading = afTargetHeading;
  }
  ~CombatPathingGoalPolicyFindFlankCover() {
    if (spCoverSearch) {
      long remaining = _InterlockedDecrement(reinterpret_cast<long *>(&spCoverSearch->m_uiRefCount));
      if (remaining == 0)
        spCoverSearch->DeleteThis();
    }
  }
  CombatPathingRequest *pRequest;
  // The last release reads the member again after decrementing its count.
  CombatCoverSearch *spCoverSearch;
  float fTargetHeading;
};
class CombatPathUtilities {
public:
  template <class Goal>
  static CombatPath *CreateGenericPath(Actor *apActor, const Goal &arGoalPolicy,
                                       CombatFlagsT<__int64> aParameters);
};

struct FindThreatenedMemberCountFunctor {
  FindThreatenedMemberCountFunctor(NiPointer<Actor> &arTarget, unsigned int &aruiCount)
      : rTarget(arTarget), ruiCount(aruiCount) {
    ruiCount = 0;
  }
  NiPointer<Actor> &rTarget;
  unsigned int &ruiCount;
};
extern void FUN_1411c7ee0(CombatGroup *self, FindThreatenedMemberCountFunctor &arFunctor, Actor *apExclude);

extern const float DAT_1437211e8, DAT_143721200, DAT_143721218, DAT_143721260, DAT_143721278;
extern const unsigned int DAT_143721230;
extern float DAT_145ada1f8, DAT_145ada270, DAT_145c08da8, DAT_1437ec4a8;

class CombatBehaviorFindCover {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatCoverSearch> spCoverSearch;
  NiPointer<CombatCoverSearchResult> spCoverSearchResult;
  char coverState[0x20];

protected:
  void QueuePath();
};
class CombatBehaviorCoverFlank : public CombatBehaviorFindCover {
public:
  void Enter();
};

// src: PC_PDB_2019 0x1411be240
void CombatBehaviorCoverFlank::Enter() {
  CombatController *pController = CurrentController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  pController = CurrentController();
  ActorRef sptarget(ActorSource(pController->spCachedTarget, ActorHandle(pController->hTarget)));
  NiPoint3 targetLocation;
  const NiPoint3A &attackerLocation = spattacker.actor->data.Location;
  if (FUN_140dab700(sptarget.actor, attackerLocation, DAT_145ada1f8 * DAT_1437211e8) &&
      CurrentController()->GetCombatState()->GetTargetLastKnownLocation(targetLocation)) {
    CombatGroup *pGroup = CurrentController()->pCombatGroup;
    if (pGroup->MemberArray.size > 1) {
      if (HasElapsed(pGroup->pCombatBlackboard->GetValue(DAT_145ada228))) {
        CombatRange coverRange, maximumCoverRange;
        CombatAIFormulas::CalcCoverRanges(spattacker.actor, targetLocation, coverRange);
        float fCoverMaxRange = coverRange.fMaxRange;
        float fDistance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.actor, targetLocation));
        float fMaxRange = CurrentController()->pCombatInventory->fMaxRange;
        fMaxRange = fMaxRange < fDistance ? fMaxRange : fDistance;
        fMaxRange = fMaxRange > fCoverMaxRange ? fMaxRange : fCoverMaxRange;
        maximumCoverRange.fMinRange = coverRange.fMinRange;
        maximumCoverRange.fMaxRange = fMaxRange;
        if (FUN_1408a10f0(CurrentController(), targetLocation, fMaxRange)) {
          unsigned int uithreatenedMemberCount;
          FindThreatenedMemberCountFunctor findThreatenedMemberCountFunctor(sptarget.held,
                                                                            uithreatenedMemberCount);
          FUN_1411c7ee0(pGroup, findThreatenedMemberCountFunctor, spattacker.actor);
          if (uithreatenedMemberCount + 1 >= DAT_143721230) {
            FUN_1408b3cb0(&spCoverSearch, new CombatCoverSearch(CombatCoverSearchData(
                                              CurrentController(), 0x201, coverRange, maximumCoverRange)));
            FUN_1408b3d30(&spCoverSearchResult, new CombatCoverSearchResult(spCoverSearch));
            CombatPathingGoalPolicyFindFlankCover coverGoal(spCoverSearch, FUN_140db6ec0(sptarget.actor));
            FUN_140863fb0(&spPath, CombatPathUtilities::CreateGenericPath(spattacker.actor, coverGoal, 5));
            FUN_1411dad30(spPath, DAT_143721260);
            FUN_1411dad60(spPath, DAT_143721278);
            float fTargetHeading = FUN_140db6ec0(sptarget.actor);
            // The vector subtraction reads and writes aligned points.
            __declspec(align(16)) NiPoint3A targetPoint(targetLocation);
            __declspec(align(16)) NiPoint3A targetVec = attackerLocation - targetPoint;
            float fDiff = targetVec.GetZAngleFromVector() - fTargetHeading;
            float fSign = 0.0f;
            if (fDiff != 0.0f) {
              fSign = 1.0f;
              if (fDiff < 0.0f) {
                if (fDiff > -3.14159274f) {
                  fDiff = -fDiff;
                  fSign = -1.0f;
                } else
                  fDiff += DAT_1437ec4a8;
              } else if (fDiff > 3.14159274f) {
                fDiff = DAT_1437ec4a8 - fDiff;
                fSign = -1.0f;
              }
            }
            fDiff = fabsf(fDiff);
            if (fDiff > DAT_143721218 * DAT_145ada1f8) {
              CombatMathUtilities::PlaneShape plane;
              plane.normal.z = DAT_145c08da8;
              float fAngle = (fDiff - DAT_145ada270 - DAT_143721200 * DAT_145ada1f8) * fSign + fTargetHeading;
              plane.header.usID = 0;
              plane.header.bFlag = false;
              plane.header.eType = DAT_145a5cfd0;
              plane.normal.x = sinf(fAngle);
              plane.normal.y = cosf(fAngle);
              plane.fDistance = targetLocation.Dot(plane.normal);
              plane.point = targetLocation;
              CombatMathUtilities::GenericShape searchArea(plane);
              spPath->GetPathingRequest()->AddSearchArea(searchArea, 0, false);
            }
            QueuePath();
          }
        }
      }
    }
  }
  if (!spPath) {
    CombatBehaviorThread *pThread = DAT_146a8c8f0;
    pThread->SetFailed(true);
    pThread->Ascend();
  }
}
}   // namespace f4m_1411be240
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
