#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include <math.h>

// Smart pointer of the engine (not in the kit). The assignment reads the old pointer inside the inequality test:
// that order is what makes the resolver body below EQUAL at its own address.
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The game keeps the resolved pointer in a register across later calls, which cl does only with the resolver's
// body visible. The PDB name is BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// Not in the kit: the animation graph manager, its intrusive pointer (count at +8, scalar deleting destructor in
// slot 0) and the update record.
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long iRefCount;
};
template <> class BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> {
public:
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    BSAnimationGraphManager *pobject = pPtr;
    if (pobject && !_InterlockedDecrement(&pobject->iRefCount))
      delete pobject;
  }
  BSAnimationGraphManager *pPtr;
};
typedef BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> AnimGraphManagerPtr;

struct BSAnimationUpdateData {
  float fTimeStep;
  void *pPad08;
  void *pPad10;
  unsigned char ucFlags[6];
  BSAnimationUpdateData(float afTimeStep) : fTimeStep(afTimeStep), pPad08(0), pPad10(0) {
    ucFlags[0] = 0;
    ucFlags[1] = 0;
    ucFlags[2] = 1;
    ucFlags[3] = 1;
    ucFlags[4] = 1;
    ucFlags[5] = 0;
  }
};
// Q14 stand-in (map gap): the game destroys the load stream with a direct call to 0x140f8f910 (11 bytes, folded; the
// symbol map has no destructor name there, so ~IAnimationStreamRead stays unresolved). The constructor therefore
// stores the mapped vtable of AnimationStreamLoadGame (0x142c897f8) by hand and the destructor calls the address name.
extern void *DAT_142c897f8[];
class AnimationStreamLoadGame;
extern void FUN_140f8f910(AnimationStreamLoadGame *self);
class AnimationStreamLoadGame {
public:
  AnimationStreamLoadGame(void *apData) : pVftable(DAT_142c897f8), pData(apData) {}
  ~AnimationStreamLoadGame() { FUN_140f8f910(this); }
  void **pVftable;
  void *pData;
};

// The 3D root the reference returns from vtable slot 0x460 (flags at +0x108, scale at +0x118); not in the kit.
class NiAVObject {
public:
  char pad000[0x108];
  unsigned long long uiFlags;
  bool IsSelectiveUpdate() const { return ((uiFlags >> 0x25) & 1) != 0; }
  char pad110[0x8];
  float fScale;
};

// The kit's TESObjectREFR and IAnimationGraphManagerHolder carry no usable virtual list: the slots the game calls.
inline NiAVObject *Get3D(TESObjectREFR *apRef) {
  typedef NiAVObject *(*Fn)(TESObjectREFR *);
  return reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(apRef))[0x460 / 8])(apRef);
}
inline void Update3DPosition(TESObjectREFR *apRef, bool abWarp) {
  typedef void (*Fn)(TESObjectREFR *, bool);
  reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(apRef))[0x280 / 8])(apRef, abWarp);
}
inline bool GetAnimationGraphManager(IAnimationGraphManagerHolder *apHolder, AnimGraphManagerPtr &arOut) {
  typedef bool (*Fn)(IAnimationGraphManagerHolder *, AnimGraphManagerPtr &);
  return reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(apHolder))[0x20 / 8])(apHolder, arOut);
}

class BSExtraData;
class ExtraDataList;
class BSInputEventQueue;
class BSInputEventReceiver;
namespace BuildABot {
struct ModTreeNode;
struct ChangeRegistrationForTransformDelta {
  Actor *pRobot;
  bool bRegister;
};
} // namespace BuildABot
struct VisithkbGraphFunctor {
  BuildABot::ChangeRegistrationForTransformDelta *pFunctor;
};
struct ForwardableRequest {
  float fTime;
  long long iPad08;
  long long iCount;
  unsigned int uiPad18;
};
struct SelectedMod {
  char pad00[0x20];
  void **ppMods;
  char pad28[0x8];
  unsigned int uiModCount;
  char pad34[0x48 - 0x34];
  unsigned int uiModIndex;
  unsigned char ucModFlag;
};

// Callees by address name: most are members (BSInputEventQueue::StartInputProcessing, IAnimationGraphManagerHolder,
// Actor::UpdateMagic, AIProcess, ExtraDataList::GetByType) of classes the kit lays out without those members, so the
// object is passed as an explicit first argument (the same rcx the listing loads).
extern void FUN_141b2d300(BSInputEventQueue *self, BSInputEventReceiver &arReceiver);
extern bool FUN_14081cdb0(const IAnimationGraphManagerHolder *self);
extern void FUN_1409eace0(Actor &arRobot);
extern void FUN_1409e8e80();
extern void FUN_140e147e0(Actor *self, float afDelta);
extern bool FUN_140e386a0(AIProcess *self, const Actor &arActor, int aePriority);
extern void FUN_1409efb70(BSAnimationGraphManager *self, VisithkbGraphFunctor &arFunctor);
// PDB: LoadAnimationGraphManager(IAnimationStreamRead &); takes the stand-in above (same object, same register).
extern bool FUN_14081d120(IAnimationGraphManagerHolder *self, AnimationStreamLoadGame &arReadFrom);
extern bool FUN_14081cf50(IAnimationGraphManagerHolder *self, const BSAnimationUpdateData &arUpdateData);
extern bool FUN_1409eaaf0(Actor &arActor, bool abInstant);
extern void FUN_141ba3be0(NiAVObject *apObject, ForwardableRequest *apRequest);
extern unsigned short FUN_140e749a0(const AIProcess *self);
extern void FUN_1428340f0(float aRed, float aGreen, float aBlue);
extern bool FUN_1409e8be0(void *apSelectedMod, unsigned char ucModIndex);
extern void FUN_1409e8a80();
extern void FUN_140e3c9c0(AIProcess *self, Actor *apActor, bool abQueueUpdate);
extern bool FUN_1409e83d0(BuildABot::ModTreeNode &arRoot, NiAVObject *ap3d);
extern BSExtraData *FUN_1400436a0(ExtraDataList *self, unsigned char acType);
extern bool FUN_1409eb680(TESObjectREFR &arRobot, BSExtraData *apObjectInstanceExtra);
extern void FUN_1409e9110();
extern void FUN_1409ea780(Actor &arRobot);
extern void FUN_1409ea630(Actor &arRobot);
extern void FUN_1409ea050(void *apNewMod);

extern bool DAT_145a5f8da;
extern BSInputEventQueue *DAT_145a5fa60;
extern BSInputEventReceiver DAT_143759a08;
extern ObjectRefHandle DAT_145a5f970;
extern unsigned int DAT_1438cce04;
extern unsigned __int64 DAT_145b5b6d8;
extern float DAT_145b5b6d0;
extern float DAT_145a5f8a0;
extern bool DAT_145a5f8a7;
extern BuildABot::ModTreeNode *DAT_145a5f8a8;
extern BuildABot::ModTreeNode *DAT_145a5f8b0;
extern bool DAT_145a5f8db;
extern void *DAT_145a5f988;
extern char DAT_145a5f980;
extern bool DAT_1437599b1;
extern bool DAT_145a5f8d8;
extern bool DAT_145a5f8d9;
extern BSExtraData *DAT_145a5f8c0;
extern void *DAT_145a5f8d0;
extern bool DAT_145a5f8a6;

// Reference conversion: the game takes the holder base (+0x48) without a null test.
inline IAnimationGraphManagerHolder &AnimHolder(TESObjectREFR &arRef) { return arRef; }
inline Actor *AsActor(TESObjectREFR *apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0; }

namespace BuildABot {
// src: PC_PDB_2019 0x1409e79a0
void Update() {
  if (DAT_145a5f8da)
    FUN_141b2d300(DAT_145a5fa60, DAT_143759a08);
  NiPointer<TESObjectREFR> sprobot;
  FUN_14000ac90(ObjectRefHandle(DAT_145a5f970), sprobot);
  if (DAT_145a5f970.iBits != DAT_1438cce04) {
    DAT_145a5f8a0 = fabsf(sinf((float)DAT_145b5b6d8 * 0.001f * 5.0f));
    TESObjectREFR *robot = sprobot.m_pObject;
    if (robot) {
      Actor *actor = AsActor(robot);
      if (!DAT_145a5f8a7) {
        if (FUN_14081cdb0(&AnimHolder(*robot)) && actor)
          FUN_1409eace0(*actor);
      }
      if (!DAT_145a5f8a8) {
        if (Get3D(robot)) {
          if (Get3D(robot)->IsSelectiveUpdate()) {
            FUN_1409e8e80();
            DAT_145a5f8b0 = DAT_145a5f8a8;
          }
        }
      }
      FUN_140e147e0(actor, 0.0f);
      if (DAT_145a5f8db) {
        if (FUN_140e386a0(actor->pCurrentProcess, *actor, 7)) {
          ChangeRegistrationForTransformDelta moveRegisterFunctor;
          moveRegisterFunctor.pRobot = actor;
          moveRegisterFunctor.bRegister = true;
          VisithkbGraphFunctor hkbgraphVisitor;
          hkbgraphVisitor.pFunctor = &moveRegisterFunctor;
          {
            AnimGraphManagerPtr spmanager;
            if (GetAnimationGraphManager(&AnimHolder(*actor), spmanager))
              FUN_1409efb70(spmanager.pPtr, hkbgraphVisitor);
          }
          robot = sprobot.m_pObject;
          if (DAT_145a5f988) {
            AnimationStreamLoadGame loadStream(&DAT_145a5f980);
            FUN_14081d120(&AnimHolder(*robot), loadStream);
          } else {
            BSAnimationUpdateData updateData(DAT_145b5b6d0);
            FUN_14081cf50(&AnimHolder(*robot), updateData);
            FUN_1409eaaf0(*actor, true);
            BSAnimationUpdateData updateDataTest(0.0f);
            FUN_14081cf50(&AnimHolder(*robot), updateDataTest);
          }
          Update3DPosition(robot, true);
          DAT_145a5f8db = false;
          DAT_1437599b1 = true;
        }
      }
      if (Get3D(sprobot.m_pObject)) {
        ForwardableRequest request;
        request.fTime = (float)DAT_145b5b6d8 * 0.001f;
        request.iPad08 = 0;
        request.iCount = 1;
        request.uiPad18 = 0;
        FUN_141ba3be0(Get3D(sprobot.m_pObject), &request);
      }
      BSAnimationUpdateData upd(DAT_145b5b6d0);
      FUN_14081cf50(&AnimHolder(*robot), upd);
      Update3DPosition(robot, true);
      if (actor->pCurrentProcess) {
        if (FUN_140e749a0(actor->pCurrentProcess) == 0 && DAT_145a5f8b0) {
          if (DAT_145a5f8d8)
            FUN_1428340f0(0.5f, 1.0f, 0.5f);
          else
            FUN_1428340f0(1.0f, 1.0f, 0.5f);
          SelectedMod *sel = reinterpret_cast<SelectedMod *>(DAT_145a5f8b0);
          if (sel) {
            unsigned char ucFlag = sel->ucModFlag;
            FUN_1409e8be0(sel->uiModIndex < sel->uiModCount ? sel->ppMods[sel->uiModIndex] : 0, ucFlag);
          }
        } else if (!DAT_145a5f8b0) {
          FUN_1409e8a80();
        }
        FUN_140e3c9c0(actor->pCurrentProcess, actor, false);
      }
      if (Get3D(actor)) {
        if (1.0f > Get3D(actor)->fScale)
          Get3D(actor)->fScale = 1.0f;
      }
    }
  }
  if (DAT_145a5f8d9 && DAT_145a5f8a8 && sprobot.m_pObject) {
    TESObjectREFR *robot = sprobot.m_pObject;
    bool ok = FUN_1409e83d0(*DAT_145a5f8a8, Get3D(robot));
    DAT_145a5f8d9 = false;
    if (ok) {
      Actor *actor = AsActor(robot);
      BSExtraData *extra = DAT_145a5f8c0;
      if (!extra)
        extra = FUN_1400436a0(robot->spExtraList.pPtr, 0x35);
      if (FUN_1409eb680(*robot, extra) && actor) {
        FUN_1409e9110();
        FUN_1409ea780(*actor);
        FUN_1409ea630(*actor);
      }
    }
  }
  if (DAT_145a5f8a6) {
    FUN_1409ea050(DAT_145a5f8d0);
    DAT_145a5f8d0 = 0;
    DAT_1437599b1 = true;
  }
}
} // namespace BuildABot
