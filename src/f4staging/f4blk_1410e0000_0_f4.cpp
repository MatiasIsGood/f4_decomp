// src/f4staging/f4blk_1410e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "AITimeStamp.h"

// @f4 0x1410e0190
namespace f4m_1410e0190 {
class Actor;
class TESObjectREFR;

extern unsigned DAT_1438cce04;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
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

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x128 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  void *actorStateVtable;  // 0x128
  unsigned moveMode : 14;  // 0x130
  unsigned flyState : 3;
};

extern bool FUN_140daf800(const Actor *self) throw();
extern bool FUN_140e00c30(const Actor *self) throw();

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&DAT_1438cce04) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *GetCombatController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *apClassName) throw();
};
class CombatThreat {
public:
  virtual ~CombatThreat();
  virtual void ThreatMethod1();
  virtual unsigned GetClassType() const;
  unsigned GetClassTypeNT() const throw() { return GetClassType(); }
  long references;
  void IncRefCount() throw() { _InterlockedIncrement(&references); }
  void DecRefCount() throw();
};
extern unsigned DAT_145ad87ac;
extern unsigned DAT_145ad87a8;
extern unsigned DAT_145ad87b4;
extern unsigned DAT_145ad87b0;
class CombatThreatProjectile : public CombatThreat {
public:
  static unsigned GetClassTypeStatic() throw() {
    if (!(DAT_145ad87ac & 1)) {
      DAT_145ad87ac |= 1;
      DAT_145ad87a8 = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
    }
    return DAT_145ad87a8;
  }
};
class CombatThreatLOF : public CombatThreat {
public:
  static unsigned GetClassTypeStatic() throw() {
    if (!(DAT_145ad87b4 & 1)) {
      DAT_145ad87b4 |= 1;
      DAT_145ad87b0 = CombatObjectBase::GenerateClassType("CombatThreatLOF");
    }
    return DAT_145ad87b0;
  }
};

class CombatAIFormulas {
public:
  static float CalcEvadeChance(Actor *apActor) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
class CombatUtilities {
public:
  static bool IsTargetIncapacitated(Actor *apTarget) throw();
};
namespace CombatCoverActorUtilities {
bool IsActorUsingCover(const Actor &arActor) throw();
}
struct TargetingState {
  char state[0x90];
  Actor *target;
};
extern TargetingState *DAT_1458e2a30;

template <class T> class CombatBehaviorContext {};
class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
  NiPointer<CombatThreat> spThreat;
  bool CheckShouldEvade() const;
};

// src: PC_PDB_2019 0x1410e0190
bool CombatBehaviorContextAvoidThreat::CheckShouldEvade() const {
  bool bShouldEvade = false;
  CombatController *pController = GetCombatController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  float fEvadeChance = CombatAIFormulas::CalcEvadeChance(spattacker);
  if (!(BSRandom::Float0To1() > fEvadeChance)) {
    unsigned uiType = spThreat->GetClassTypeNT();
    if ((uiType == CombatThreatProjectile::GetClassTypeStatic() || uiType == CombatThreatLOF::GetClassTypeStatic()) &&
        FUN_140daf800(spattacker) && (spattacker->flyState == 0 || spattacker->flyState == 5) &&
        !FUN_140e00c30(spattacker) && !CombatUtilities::IsTargetIncapacitated(spattacker) &&
        !CombatCoverActorUtilities::IsActorUsingCover(*spattacker)) {
      if (spattacker != DAT_1458e2a30->target) bShouldEvade = true;
    }
  }
  return bShouldEvade;
}
}   // namespace f4m_1410e0190

// @f4 0x1410e0590
namespace f4m_1410e0590 {
class Actor;
class TESObjectREFR;

extern unsigned DAT_1438cce04;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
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

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x128 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  void *actorStateVtable;  // 0x128
  unsigned moveMode : 14;  // 0x130
  unsigned flyState : 3;
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&DAT_1438cce04) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *GetCombatController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *apClassName) throw();
};
class CombatThreat {
public:
  virtual ~CombatThreat();
  virtual void ThreatMethod1();
  virtual unsigned GetClassType() const;
  unsigned GetClassTypeNT() const throw() { return GetClassType(); }
  long references;
  void IncRefCount() throw() { _InterlockedIncrement(&references); }
  void DecRefCount() throw();
};
extern unsigned DAT_145ad87a4;
extern unsigned DAT_145ad87a0;
class CombatThreatExplosion : public CombatThreat {
public:
  static unsigned GetClassTypeStatic() throw() {
    if (!(DAT_145ad87a4 & 1)) {
      DAT_145ad87a4 |= 1;
      DAT_145ad87a0 = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
    }
    return DAT_145ad87a0;
  }
};

extern float FUN_14123f0e0(Actor *apActor) throw();
namespace BSRandom {
float Float0To1() throw();
}

template <class T> class CombatBehaviorContext {};
class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
  NiPointer<CombatThreat> spThreat;
  bool CheckShouldAvoid() const;
};

// src: PC_PDB_2019 0x1410e0590
bool CombatBehaviorContextAvoidThreat::CheckShouldAvoid() const {
  bool bShouldAvoid = false;
  CombatController *pController = GetCombatController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  CombatThreat *pThreat = spThreat;
  unsigned uiExplosion = CombatThreatExplosion::GetClassTypeStatic();
  if (pThreat->GetClassTypeNT() == uiExplosion) {
    float fDodgeChance = FUN_14123f0e0(spattacker);
    if (fDodgeChance >= BSRandom::Float0To1())
      bShouldAvoid = true;
  }
  return bShouldAvoid;
}
}   // namespace f4m_1410e0590

// @f4 0x1410e06d0
namespace f4m_1410e06d0 {
class HandleManager;

// src: PDB 1.10.155 (enumeration COVER_TYPE: the enumerator the function uses)
enum COVER_TYPE
{
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6,
    COVER_TYPE_COUNT = 7
};

template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

template <class TObject, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: models interprocedural knowledge that the out-param address does not escape
    static __declspec(noalias) bool GetSmartPointer(
        const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<TObject>& arSmartPointerOut);
};

// BSUntypedPointerHandle<21, 5>::hNull (the shared map binds the address only)
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

template <class TObject>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(TObject* apObject, BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? DAT_1438cce04 : ahObject).iBits;
    }

    TObject* pObject;                                                   // 00
    BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > hObject;   // 08
};

template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<TObject>& arProxy) : spObject()
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }
    TObject& operator*() const { return *pObject; }

    NiPointer<TObject> spObject;   // 00
    TObject* pObject;               // 08
};

// src: PDB 1.10.155 (base; virtual slot 2 at +0x10; the size, 0x10)
class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetClassType() const = 0;

    // src: PC_PDB_2019 0x14108a550
    static unsigned int GenerateClassType(const char* apClassName);
};

// src: PDB 1.10.155 (base, members at their offsets)
class CombatThreat : public CombatObjectBase
{
public:
    unsigned int iThreatID;                                                     // 010
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hThreatRef;  // 014
    NiPoint3 ThreatLocation;                                                    // 018
    NiPoint3 ThreatAngle;                                                       // 024
    float fRadius;                                                              // 030
    float fDamage;                                                              // 034
    float fLength;                                                              // 038
    float fHeight;                                                              // 03c
    float fAngle;                                                               // 040
    float fGravity;                                                             // 044
    AITimeStamp fStartTimeStamp;                                                // 048
    AITimeStamp fEndTimeStamp;                                                  // 04c
    unsigned int Flags;                                                          // 050 (CombatFlagsT<unsigned int>)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;      // 054
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;     // 058
    NiPoint3 CachedLinearVelocity;                                              // 05c
    AITimer CachedLinearVelocityTimer;                                          // 068
};

// The function-local static of CombatThreatProjectile::GetClassType (guard 0x145ad87ac, value 0x145ad87a8) and of
// CombatThreatExplosion::GetClassType (guard 0x145ad87a4, value 0x145ad87a0), inline in the function: the shared map
// binds their addresses only.
extern unsigned int DAT_145ad87ac;
extern unsigned int DAT_145ad87a8;
extern unsigned int DAT_145ad87a4;
extern unsigned int DAT_145ad87a0;

class CombatThreatProjectile : public CombatThreat
{
public:
    // Q14: GetClassType(), its function-local static written as the compiler emits it
    static unsigned int GetClassType()
    {
        unsigned int uiGuard = DAT_145ad87ac;
        if ((uiGuard & 1) == 0)
        {
            DAT_145ad87ac = uiGuard | 1;
            DAT_145ad87a8 = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
        }
        return DAT_145ad87a8;
    }
};

class CombatThreatExplosion : public CombatThreat
{
public:
    // Q14: GetClassType(), its function-local static written as the compiler emits it
    static unsigned int GetClassType()
    {
        unsigned int uiGuard = DAT_145ad87a4;
        if ((uiGuard & 1) == 0)
        {
            DAT_145ad87a4 = uiGuard | 1;
            DAT_145ad87a0 = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
        }
        return DAT_145ad87a0;
    }
};

// src: PDB 1.10.155 (members; the size, 0x190)
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.getPtr(), hAttacker);
    }

    unsigned char unk000[0x68];                                         // 000
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 068
    unsigned char unk06c[0x10c];                                        // 06c
    NiPointer<Actor> spCachedAttacker;                                  // 178
    unsigned char unk180[0x10];                                         // 180
};

// src: PDB 1.10.155 (members; the size, 0x78)
class CombatBehaviorController
{
public:
    const CombatController* QCombatController() const { return pCombatController; }

    unsigned char unk000[0x68];            // 000
    CombatController* pCombatController;   // 068
    unsigned char unk070[0x8];             // 070
};

// src: PDB 1.10.155 (members; the size, 0x198)
class CombatBehaviorThread
{
public:
    unsigned char unk000[0x158];             // 000
    CombatBehaviorController* pController;   // 158
    unsigned char unk160[0x38];              // 160
};

// the thread this behavior runs on: a thread-local pointer with no name in the shared map
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PDB 1.10.155 (the class and its static accessors)
class CombatBehaviorAccessors
{
public:
    static CombatBehaviorThread* GetThread() { return DAT_146a8c8f0; }
    static CombatHandlePtrProxy<Actor> GetAttacker()
    {
        return GetThread()->pController->QCombatController()->GetAttacker();
    }
};

// src: PC_PDB_2019 0x141011130
namespace CombatCoverActorUtilities
{
    COVER_TYPE GetCoverType(const Actor& arActor);
}

// src: PDB 1.10.155 (base: CombatBehaviorContext<CombatBehaviorContextAvoidThreat>, a chain of empty blackboard classes
// over CombatBehaviorAccessors; member; the size, 0x8)
class CombatBehaviorContextAvoidThreat : public CombatBehaviorAccessors
{
public:
    bool CheckShouldUseCover() const;

    NiPointer<CombatThreat> spThreat;   // 000
};

// src: PC_PDB_2019 0x1410e06d0
bool CombatBehaviorContextAvoidThreat::CheckShouldUseCover() const
{
    bool bResult = false;
    if (spThreat->GetClassType() == CombatThreatProjectile::GetClassType() ||
        (spThreat->GetClassType() == CombatThreatExplosion::GetClassType() &&
         ((unsigned char)(spThreat->Flags >> 2) & 1)))   // Q14: the flag read as a byte, bit 2
    {
        CombatHandlePtr<Actor> spattacker = CombatBehaviorAccessors::GetAttacker();
        bResult = CombatCoverActorUtilities::GetCoverType(*spattacker) == COVER_LOW;
    }
    return bResult;
}
}   // namespace f4m_1410e06d0
