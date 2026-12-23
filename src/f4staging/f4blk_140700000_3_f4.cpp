// src/f4staging/f4blk_140700000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140703940
namespace f4m_140703940 {
class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage> class BSPointerHandle : public Storage {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ObjectHandle GetHandle();
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  explicit NiPointer(const ObjectHandle &handle);
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
template <> inline NiPointer<TESObjectREFR>::NiPointer(const ObjectHandle &handle) : pObject(0) {
  RefHandles::GetSmartPointer(handle, *this);
}
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual float GetAngle() const;
  virtual const NiPoint3 &GetPosition() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual bool HasAngle() const;
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual ObjectHandle GetRef() const;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
  char start[0x48 - 0xc];
  float targetAngle;
  char targetPoint[8];
  float fTargetAngleTolerance;
  char goalLocation[0x83 - 0x58];
  unsigned char goalFlags;
  char requestData[0x140 - 0x84];
};
class PathingRequest : public BSPathingRequest {};
class PathingRequestFlyLand : public PathingRequest {
public:
  PathingRequestFlyLand();
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
  unsigned hRef;
  char flightData[0x10];
  float fLandRadius, fLandHeight;
  bool bPerch;
  unsigned hLandTarget;
  NiPoint3 GroundLocation;
  int eLandType;
  float fMaxDistance, fFlightRadius;
  unsigned short usFlightFlags;
};
template <class T> struct RequestPtr {
  T *ptr;
  RequestPtr() : ptr(0) {}
  RequestPtr(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  template <class U> RequestPtr(const RequestPtr<U> &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~RequestPtr() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  template <class U> void Set(const RequestPtr<U> &other) {
    T *old = ptr;
    if (other.ptr)
      _InterlockedIncrement(&other.ptr->refCount);
    ptr = other.ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
struct BGSProcessData {
  Actor *pActor;
};
class BGSProcessContext {
public:
  BGSProcessData *pData;
};
class BGSProcedureTravelExecState {
protected:
  void *dispatch;
  const IAIWorldLocation *pDestination;
  const void *pPackLocData;
  RequestPtr<PathingRequest> spRequest;
  bool bNewPackage, bDoneClothesChange, bPreferPreferredPath, bAtDestination;
  bool bForceSoftRadius, bForceHardRadius, bIgnoreHeading, bSearchForLandingSite;
  bool bAllowWarpingInDialogue, bTriggeredLandingProcedure;
  void ProcessNonHighFlight(BGSProcessContext &arContext);
};
extern bool FUN_140dae8e0(const Actor *, RequestPtr<BSPathingRequest> &);
extern bool FUN_140daf7c0(const Actor *);
extern bool FUN_140486970(const TESObjectREFR *);
extern void FUN_140d85160(Actor *, const NiPoint3 &, float, float, TESObjectCELL *, TESWorldSpace *, bool,
                          bool, bool);
extern void FUN_140dac8e0(Actor *, bool);
extern void FUN_1407170e0(BGSProcessContext *);
extern void FUN_140dac770(Actor *, int);
extern void FUN_140daf050(Actor *, const RequestPtr<BSPathingRequest> &, const NiPoint3 &, TESObjectCELL *,
                          TESWorldSpace *, float, void *, bool);
extern bool FUN_1403f73d0(const TESObjectREFR *);
extern bool FUN_140dae310(Actor *, const RequestPtr<BSPathingRequest> &);

// src: PC_PDB_2019 0x140703940
void BGSProcedureTravelExecState::ProcessNonHighFlight(BGSProcessContext &arContext) {
  Actor *actor = arContext.pData->pActor;
  RequestPtr<BSPathingRequest> spcurRequest;
  FUN_140dae8e0(actor, spcurRequest);
  if (spRequest.ptr && spRequest.ptr == spcurRequest.ptr) {
    if (FUN_140daf7c0(actor)) {
      if (!bTriggeredLandingProcedure) {
        NiPointer<TESObjectREFR> spdestRef(pDestination->GetRef());
        if (!spdestRef.pObject || !FUN_140486970(spdestRef.pObject)) {
          bTriggeredLandingProcedure = true;
          FUN_140d85160(actor, pDestination->GetPosition(), pDestination->GetAngle(), 0.0f,
                        pDestination->GetCell(), pDestination->GetWorldSpace(), false, false, true);
          FUN_140dac8e0(actor, true);
        }
      }
      FUN_1407170e0(&arContext);
    }
  } else {
    FUN_140dac770(actor, 2);
    RequestPtr<PathingRequestFlyLand> landing(new PathingRequestFlyLand);
    landing.ptr->hRef = actor->GetHandle().iBits;
    ObjectHandle hrefDestination = pDestination->GetRef();
    NiPointer<TESObjectREFR> sprefDestination;
    RefHandles::GetSmartPointer(hrefDestination, sprefDestination);
    {
      RequestPtr<BSPathingRequest> request(landing);
      const IAIWorldLocation *dest = pDestination;
      FUN_140daf050(actor, request, dest->GetPosition(), dest->GetCell(), dest->GetWorldSpace(), -1.0f, 0,
                    false);
    }
    if (pDestination->HasAngle()) {
      float angle = pDestination->GetAngle();
      landing.ptr->goalFlags &= ~8;
      landing.ptr->goalFlags |= 4;
      landing.ptr->targetAngle = angle;
      landing.ptr->fTargetAngleTolerance = 0.0f;
    }
    if (sprefDestination.pObject) {
      landing.ptr->eLandType = FUN_1403f73d0(sprefDestination.pObject) ? 2 : 0;
      landing.ptr->hLandTarget = sprefDestination.pObject->GetHandle().iBits;
    }
    landing.ptr->bPerch = true;
    landing.ptr->fLandRadius = 200.0f;
    landing.ptr->fLandHeight = 400.0f;
    FUN_140dae310(actor, landing);
    spRequest.Set(landing);
  }
}
}   // namespace f4m_140703940

// @f4 0x140703d40
#pragma push_macro("VF1")
namespace f4m_140703d40 {
#define VF1(n) virtual void vf##n();

class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class TESPackage;
class TESObjectREFR;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount() {
        unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

template <unsigned A, unsigned B>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class Base>
class BSPointerHandle : protected Base {
public:
    BSPointerHandle() { this->handle = 0; }
    BSPointerHandle(const BSPointerHandle &other) { this->handle = other.handle; }
    const unsigned *Raw() const { return &this->handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x12];
    unsigned char formType;
    char pad1b[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned *, SmartPtr_14000ac90 &);
struct SmartPtr_14000ac90 {
    TESObjectREFR *p;
    __forceinline SmartPtr_14000ac90(const unsigned *ahHandle) : p(0) { ResolveHandle_14000ac90(ahHandle, *this); }
    ~SmartPtr_14000ac90() { if (p) p->DecRefCount(); }
};

struct BSTSmartPointerIntrusiveRefCount;

class BSPathingSolution {
public:
    virtual ~BSPathingSolution();
    long refCount;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
};

void *AllocateDefaultAlignedBytes(size_t size);

class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();
    static void *operator new(size_t bytes) { return AllocateDefaultAlignedBytes(bytes); }
    char pad10[0x83 - 0x10];
    unsigned char flags83;
    char pad84[0x140 - 0x84];
};

class PathingRequestFly : public PathingRequest {
public:
};


template <class T, class Policy>
class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy> &other) : ptr(other.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() {
        T *old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    void Reset() {
        T *old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
    }
    const BSTSmartPointer &operator=(T *apRhs);
};

extern TESPackage *FUN_140e2a710(class AIProcess *self);
extern unsigned FUN_14077b640();
extern unsigned FUN_1407926c0();
extern bool FUN_140dae8e0(const class Actor *self, void *aspRetPathingSolution);
extern bool FUN_140daf7c0(const class Actor *self);
extern bool FUN_140daf860(const class Actor *self);
extern bool FUN_140daf7a0(const class Actor *self);
unsigned *AIProcess_GetCurrentFurnitureHandle(void *, unsigned *);

class AIProcess {
public:
    const NiPoint3 *GetLastSeenLocation() const;
    void SetLastSeenLocation(const NiPoint3 &loc);
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    VF1(1) VF1(2) VF1(3)
    virtual float vf20(class Actor *) const;
    virtual bool vf28(class Actor *) const;
    virtual float vf30() const;
    virtual const NiPoint3 &vf38() const;
    virtual TESObjectCELL *vf40() const;
    virtual TESWorldSpace *vf48() const;
    VF1(10)
    virtual float vf58() const;
    VF1(12)
    virtual bool vf68() const;
    VF1(14) VF1(15) VF1(16) VF1(17)
    virtual ObjectHandle vf90() const;
    VF1(19)
    virtual bool vfa0() const;
};

class Actor : public TESObjectREFR {
public:
    VF1(1000) VF1(1001) VF1(1002) VF1(1003) VF1(1004) VF1(1005) VF1(1006) VF1(1007) VF1(1008) VF1(1009) VF1(1010) VF1(1011)
    VF1(1012) VF1(1013) VF1(1014) VF1(1015) VF1(1016) VF1(1017) VF1(1018) VF1(1019) VF1(1020) VF1(1021) VF1(1022) VF1(1023)
    VF1(1024) VF1(1025) VF1(1026) VF1(1027) VF1(1028) VF1(1029) VF1(1030) VF1(1031) VF1(1032) VF1(1033) VF1(1034) VF1(1035)
    VF1(1036) VF1(1037) VF1(1038) VF1(1039) VF1(1040) VF1(1041) VF1(1042) VF1(1043) VF1(1044) VF1(1045) VF1(1046) VF1(1047)
    VF1(1048) VF1(1049) VF1(1050) VF1(1051) VF1(1052) VF1(1053) VF1(1054) VF1(1055) VF1(1056) VF1(1057) VF1(1058) VF1(1059)
    VF1(1060) VF1(1061) VF1(1062) VF1(1063) VF1(1064) VF1(1065) VF1(1066) VF1(1067) VF1(1068) VF1(1069) VF1(1070) VF1(1071)
    VF1(1072) VF1(1073) VF1(1074) VF1(1075) VF1(1076) VF1(1077) VF1(1078) VF1(1079) VF1(1080) VF1(1081) VF1(1082) VF1(1083)
    VF1(1084) VF1(1085) VF1(1086) VF1(1087) VF1(1088)
    virtual bool vf2d0();
    VF1(2000) VF1(2001) VF1(2002) VF1(2003) VF1(2004) VF1(2005) VF1(2006) VF1(2007) VF1(2008) VF1(2009) VF1(2010) VF1(2011)
    VF1(2012) VF1(2013) VF1(2014) VF1(2015) VF1(2016) VF1(2017) VF1(2018) VF1(2019) VF1(2020) VF1(2021) VF1(2022) VF1(2023)
    VF1(2024) VF1(2025) VF1(2026) VF1(2027) VF1(2028) VF1(2029) VF1(2030) VF1(2031) VF1(2032) VF1(2033) VF1(2034) VF1(2035)
    VF1(2036) VF1(2037) VF1(2038) VF1(2039) VF1(2040) VF1(2041) VF1(2042) VF1(2043) VF1(2044) VF1(2045) VF1(2046) VF1(2047)
    VF1(2048) VF1(2049) VF1(2050) VF1(2051) VF1(2052) VF1(2053) VF1(2054) VF1(2055) VF1(2056) VF1(2057) VF1(2058) VF1(2059)
    VF1(2060) VF1(2061) VF1(2062) VF1(2063) VF1(2064) VF1(2065) VF1(2066) VF1(2067) VF1(2068) VF1(2069) VF1(2070) VF1(2071)
    VF1(2072) VF1(2073) VF1(2074) VF1(2075) VF1(2076) VF1(2077) VF1(2078) VF1(2079) VF1(2080) VF1(2081) VF1(2082) VF1(2083)
    VF1(2084) VF1(2085) VF1(2086) VF1(2087) VF1(2088) VF1(2089) VF1(2090) VF1(2091) VF1(2092) VF1(2093) VF1(2094) VF1(2095)
    VF1(2096) VF1(2097) VF1(2098) VF1(2099) VF1(2100) VF1(2101) VF1(2102) VF1(2103) VF1(2104) VF1(2105) VF1(2106) VF1(2107)
    VF1(2108) VF1(2109) VF1(2110) VF1(2111) VF1(2112) VF1(2113) VF1(2114) VF1(2115) VF1(2116) VF1(2117) VF1(2118) VF1(2119)
    VF1(2120) VF1(2121) VF1(2122) VF1(2123) VF1(2124) VF1(2125) VF1(2126) VF1(2127) VF1(2128) VF1(2129) VF1(2130) VF1(2131)
    VF1(2132) VF1(2133) VF1(2134) VF1(2135) VF1(2136) VF1(2137) VF1(2138) VF1(2139) VF1(2140) VF1(2141) VF1(2142) VF1(2143)
    VF1(2144) VF1(2145) VF1(2146) VF1(2147) VF1(2148) VF1(2149) VF1(2150) VF1(2151) VF1(2152) VF1(2153) VF1(2154) VF1(2155)
    VF1(2156) VF1(2157)
    virtual void vf7c8();
    char pad30[0x130 - 0x30];
    unsigned flags130;
    char pad134[0x300 - 0x134];
    AIProcess *process;
    bool IsPassengerOnMount() const;
    bool IsInSittingSleepingState(bool abIncludeMount);
    bool IsImmobile() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest, const NiPoint3 &aGoalLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes, bool bWalkingExitsOnly);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspPathingRequest);
    void SetHeading(float afAngle);
    void StopMoving(float afDecelerationMult);
    void InitiateMovementBlockedPackage();
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();
    struct ActorData {
        Actor *pActor;
    } *pData;
};

class BGSProcedureBase {
public:
    static bool MountOrDismountHorse(BGSProcessContext &arContext, bool abMount);
};

class BGSProcedureTravelExecState {
protected:
    virtual void vf0();
    void ProcessNonHighFlight(BGSProcessContext &arContext);
    void ProcessMiddleHigh(BGSProcessContext &arContext, bool abRideHorse);
    bool GetUseSoftRadius() const;
    const IAIWorldLocation *pDestination;
    const void *pPackLocData;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    bool bNewPackage;
    bool bDoneClothesChange;
    bool bPreferPreferredPath;
    bool bAtDestination;
    bool bForceSoftRadius;
    bool bForceHardRadius;
    bool bIgnoreHeading;
    bool bSearchForLandingSite;
    bool bAllowWarpingInDialogue;
    bool bTriggeredLandingProcedure;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryTag {
    unsigned saved;
    ScopedMemoryTag() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
    ~ScopedMemoryTag() { DAT_146a8c9c0 = saved; }
};
extern float DAT_14371af70;
extern float DAT_14371af88;
extern float DAT_142c48d60;

// src: PC_PDB_2019 0x140703d40
void BGSProcedureTravelExecState::ProcessMiddleHigh(BGSProcessContext &arContext, bool abRideHorse) {
    Actor *pActor = arContext.pData->pActor;
    bNewPackage = false;
    AIProcess *process = pActor->process;
    if (!process || !FUN_140e2a710(process))
        return;
    unsigned level = (pActor->flags130 >> 14) & 7;
    if (level == 0 || level == 5) {
        if (spRequest.ptr && FUN_14077b640() == FUN_1407926c0())
            spRequest.Reset();
        if (BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse))
            return;
        float fRadius = pDestination->vf58();
        bool bPathFailed = false;
        bool bPathComplete = true;
        if (abRideHorse && pActor->IsPassengerOnMount())
            return;
        if (bAtDestination && pDestination->vf28(pActor)) {
            spRequest.Reset();
        } else {
            bAtDestination = false;
            BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spactorCurrentRequest;
            FUN_140dae8e0(pActor, &spactorCurrentRequest);
            if (spRequest.ptr && static_cast<void *>(spRequest.ptr) == static_cast<void *>(spactorCurrentRequest.ptr)) {
                bPathComplete = FUN_140daf7c0(pActor);
                bPathFailed = FUN_140daf860(pActor);
                FUN_140daf7a0(pActor);
                bAtDestination = bPathComplete && !bPathFailed;
            }
        }
        if (!bAtDestination && (bNewPackage || (bPathComplete && !bPathFailed))) {
            if (pActor->IsInSittingSleepingState(false)) {
                pActor->vf7c8();
                return;
            }
            if (!pActor->IsImmobile()) {
                ScopedMemoryTag tag;
                spRequest = new PathingRequest;
                pActor->BuildRequest(spRequest, pDestination->vf38(), pDestination->vf40(), pDestination->vf48(), fRadius, 0, false);
                if (pActor->vf2d0() && pDestination->vfa0())
                    spRequest.ptr->flags83 |= 0x10;
                PathingRequest *r = spRequest.ptr; bool soft = GetUseSoftRadius(); r->flags83 &= 0xfc; r->flags83 |= soft ? 1 : 2;
                if (!pActor->SetPathfindingGoal(spRequest))
                    return;
            }
        }
        unsigned hFurn;
        SmartPtr_14000ac90 spcurrentFurniture(AIProcess_GetCurrentFurnitureHandle(process, &hFurn));
        if (!bAtDestination && !bPathFailed) {
            if (pActor->IsInSittingSleepingState(false)) {
                pActor->vf7c8();
                return;
            }
            SmartPtr_14000ac90 spdestRef(pDestination->vf90().Raw());
            Actor *pTargetActor = 0;
            if (spdestRef.p)
                pTargetActor = spdestRef.p->formType == 0x41 ? static_cast<Actor *>(spdestRef.p) : 0;
            bool bTargetIsActor;
            if (pTargetActor) bTargetIsActor = true; else bTargetIsActor = false;
            const NiPoint3 &loc = pDestination->vf38();
            const NiPoint3 *last = process->GetLastSeenLocation();
            float distSq;
            if (last) {
                float dx = last->x - loc.x;
                float dy = last->y - loc.y;
                float dz = last->z - loc.z;
                distSq = dx * dx + dy * dy + dz * dz;
            } else {
                distSq = 0.0f;
            }
            float thresh = bTargetIsActor ? DAT_14371af70 : DAT_14371af88;
            if (distSq > thresh * thresh ||
                (pDestination->vf20(pActor) > fRadius * fRadius && bPathComplete)) {
                if (!BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse)) {
                    ScopedMemoryTag tag;
                    spRequest = new PathingRequest;
                    pActor->BuildRequest(spRequest, pDestination->vf38(), pDestination->vf40(), pDestination->vf48(), fRadius, 0, false);
                    process->SetLastSeenLocation(loc);
                    if (pActor->vf2d0() && pDestination->vfa0())
                        spRequest.ptr->flags83 |= 0x10;
                    PathingRequest *r = spRequest.ptr; bool soft = GetUseSoftRadius(); r->flags83 &= 0xfc; r->flags83 |= soft ? 1 : 2;
                    pActor->SetPathfindingGoal(spRequest);
                }
            }
        } else {
            if (pDestination->vf68() && !bIgnoreHeading)
                pActor->SetHeading(pDestination->vf30());
            pActor->StopMoving(DAT_142c48d60);
            if (bAtDestination) {
                arContext.SetNodeSucceeded();
            } else if (bPathFailed) {
                spRequest.Reset();
                pActor->InitiateMovementBlockedPackage();
            }
        }

    } else {
        ProcessNonHighFlight(arContext);
    }
}
}   // namespace f4m_140703d40
#pragma pop_macro("VF1")
