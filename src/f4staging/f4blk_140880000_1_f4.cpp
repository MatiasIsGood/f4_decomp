// src/f4staging/f4blk_140880000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x140881840
namespace f4m_140881840 {
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle();
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

extern const ActorHandle DAT_1438cce04;
class CombatController;
class Actor : public TESObjectREFR {
public:
  char actorState[0x328 - sizeof(TESObjectREFR)];
  CombatController *pCombatController;
};
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  CombatHandlePtr(ActorHandle ahObject) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
        ahObject, spObject);
    pObject = spObject.m_pObject;
  }
  void clear() {
    pObject = 0;
    spObject = 0;
  }
};
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class CombatPathController;
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  CombatHandlePtr<Actor> spActor, spPartner;
  bool Lock();
  AcquirePartnerLock(ActorHandle attacker, ActorHandle partner)
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  ~AcquirePartnerLock();
};

class CombatPath : public NiRefObject {
public:
  virtual ~CombatPath();
  virtual void pathSlot2();
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &length) const;
  float pathLength() {
    float length = 0;
    return GetPathDistance(length) ? length : -1.0f;
  }
  ActorHandle hActor;
  enum STATE { FAILED = 6 };
  STATE eState;
  char requestData[0x40 - 0x18];
  void SetState(STATE);
  void Repath();
  CombatPathController *GetPathController(unsigned) const;
  void RemovePathController(CombatPathController *);
};
// The covered-path variant: its own Update and Repath, plus 0x38 bytes of cover state.
class CombatCoveredPath : public CombatPath {
public:
  virtual void Update();
  char coverData[0x38];

protected:
  void Repath();
};
class CombatMovementRequest : public NiRefObject {
public:
  virtual ~CombatMovementRequest();
  virtual void requestSlot2();
  virtual void requestSlot3();
  virtual void requestSlot4();
  virtual void Update();
  int flags;
  int requestType() const { return (flags >> 29) & 7; }
  void cancel() {
    flags &= 0x1fffffff;
    flags |= 3u << 29;
  }
};

template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList : BSTArrayHeapAllocator, BSTArrayBase {
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.size
               ? static_cast<const ActorHandle *>(PartnerArray.data)[0]
               : DAT_1438cce04;
  }

protected:
  void UpdatePath();
};

extern SettingT<GameSettingCollection>
    fCombatSharedPathMeetPartnerStartPathDistance;
extern unsigned DAT_145a59530, DAT_145a5952c;
class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *);
};

// src: PC_PDB_2019 0x140881840
template <> void CombatSharedPathT<CombatCoveredPath>::UpdatePath() {
  if (spMeetPartnerPath) {
    spMeetPartnerPath->Update();

    if (unsigned(spMeetPartnerPath->eState) - 5u <= 1 ||
        !(spMeetPartnerPath->pathLength() >=
          fCombatSharedPathMeetPartnerStartPathDistance.uValue.f) ||
        !spMovementRequest) {
      CombatPath *previous = spMeetPartnerPath;
      if (previous) {
        spMeetPartnerPath = 0;
        previous->DecRefCount();
      }
      Repath();
      if (spMovementRequest) {
        AcquirePartnerLock partnerLock(hActor, partner());
        bool valid = partnerLock.spActor.pObject &&
                     partnerLock.spPartner.pObject &&
                     partnerLock.spActor.pObject->pCombatController &&
                     partnerLock.spPartner.pObject->pCombatController;
        if (valid) {
          partnerLock.Lock();
          if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject &&
              spMovementRequest->GetRefCount() >= 2 &&
              spMovementRequest->requestType() - 2u > 1) {
            spMovementRequest->Update();
          } else {
            spMovementRequest->cancel();
          }
        } else {
          partnerLock.spPartner.clear();
          partnerLock.spActor.clear();
          spMovementRequest->cancel();
        }
      }
    }
  } else
    CombatCoveredPath::Update();
  if (spMovementRequest && (spMovementRequest->requestType() == 3 ||
                            spMovementRequest->GetRefCount() < 2)) {
    CombatMovementRequest *old = spMovementRequest;
    spMovementRequest = 0;
    if (old)
      old->DecRefCount();
    if (testFlag(2) && !testFlag(3)) {
      SetState(FAILED);
      eInternalState = FAILED;
    } else {
      if (!(DAT_145a59530 & 1)) {
        DAT_145a59530 |= 1;
        DAT_145a5952c = CombatObjectBase::GenerateClassType(
            "CombatFollowTargetPathController");
      }
      RemovePathController(GetPathController(DAT_145a5952c));
    }
  }
}
}   // namespace f4m_140881840

// @f4 0x140881b10
namespace f4m_140881b10 {
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle();
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

extern const ActorHandle DAT_1438cce04;
class CombatController;
class Actor : public TESObjectREFR {
public:
  char actorState[0x328 - sizeof(TESObjectREFR)];
  CombatController *pCombatController;
};
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  CombatHandlePtr(ActorHandle ahObject) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
        ahObject, spObject);
    pObject = spObject.m_pObject;
  }
  void clear() {
    pObject = 0;
    spObject = 0;
  }
};
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class CombatPathController;
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  CombatHandlePtr<Actor> spActor, spPartner;
  bool Lock();
  AcquirePartnerLock(ActorHandle attacker, ActorHandle partner)
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  ~AcquirePartnerLock();
};

class CombatPath : public NiRefObject {
public:
  virtual ~CombatPath();
  virtual void pathSlot2();
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &length) const;
  float pathLength() {
    float length = 0;
    return GetPathDistance(length) ? length : -1.0f;
  }
  ActorHandle hActor;
  enum STATE { FAILED = 6 };
  STATE eState;
  char requestData[0x40 - 0x18];
  void SetState(STATE);
  void Repath();
  CombatPathController *GetPathController(unsigned) const;
  void RemovePathController(CombatPathController *);
};
class CombatMovementRequest : public NiRefObject {
public:
  virtual ~CombatMovementRequest();
  virtual void requestSlot2();
  virtual void requestSlot3();
  virtual void requestSlot4();
  virtual void Update();
  int flags;
  int requestType() const { return (flags >> 29) & 7; }
  void cancel() {
    flags &= 0x1fffffff;
    flags |= 3u << 29;
  }
};

template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList : BSTArrayHeapAllocator, BSTArrayBase {
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.size
               ? static_cast<const ActorHandle *>(PartnerArray.data)[0]
               : DAT_1438cce04;
  }

protected:
  void UpdatePath();
};

extern SettingT<GameSettingCollection>
    fCombatSharedPathMeetPartnerStartPathDistance;
extern unsigned DAT_145a59530, DAT_145a5952c;
class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *);
};

// src: PC_PDB_2019 0x140881b10
template <> void CombatSharedPathT<CombatPath>::UpdatePath() {
  if (spMeetPartnerPath) {
    spMeetPartnerPath->Update();

    if (unsigned(spMeetPartnerPath->eState) - 5u <= 1 ||
        !(spMeetPartnerPath->pathLength() >=
          fCombatSharedPathMeetPartnerStartPathDistance.uValue.f) ||
        !spMovementRequest) {
      CombatPath *previous = spMeetPartnerPath;
      if (previous) {
        spMeetPartnerPath = 0;
        previous->DecRefCount();
      }
      Repath();
      if (spMovementRequest) {
        AcquirePartnerLock partnerLock(hActor, partner());
        bool valid = partnerLock.spActor.pObject &&
                     partnerLock.spPartner.pObject &&
                     partnerLock.spActor.pObject->pCombatController &&
                     partnerLock.spPartner.pObject->pCombatController;
        if (valid) {
          partnerLock.Lock();
          if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject &&
              spMovementRequest->GetRefCount() >= 2 &&
              spMovementRequest->requestType() - 2u > 1) {
            spMovementRequest->Update();
          } else {
            spMovementRequest->cancel();
          }
        } else {
          partnerLock.spPartner.clear();
          partnerLock.spActor.clear();
          spMovementRequest->cancel();
        }
      }
    }
  } else
    CombatPath::Update();
  if (spMovementRequest && (spMovementRequest->requestType() == 3 ||
                            spMovementRequest->GetRefCount() < 2)) {
    CombatMovementRequest *old = spMovementRequest;
    spMovementRequest = 0;
    if (old)
      old->DecRefCount();
    if (testFlag(2) && !testFlag(3)) {
      SetState(FAILED);
      eInternalState = FAILED;
    } else {
      if (!(DAT_145a59530 & 1)) {
        DAT_145a59530 |= 1;
        DAT_145a5952c = CombatObjectBase::GenerateClassType(
            "CombatFollowTargetPathController");
      }
      RemovePathController(GetPathController(DAT_145a5952c));
    }
  }
}
}   // namespace f4m_140881b10
