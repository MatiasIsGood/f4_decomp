// src/f4staging/f4blk_1406f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x1406f6280
namespace f4m_1406f6280 {
extern unsigned DAT_1438cce04;

class Actor;
class AIProcess;
class BGSKeyword;
class BGSPrimitive;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *p) : m_pObject(p) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      if (apObject)
        apObject->IncRefCount();
      T *pOld = m_pObject;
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
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(const ObjectRefHandle &aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
  BGSPrimitive *GetPrimitive() const throw();
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *pExtraList;
};
class AIProcess {
public:
  void SetSandboxLocation(const class IAIWorldLocation *apLocation) throw();
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x108];
  AIProcess *currentProcess;
};

class IAIWorldLocation {
public:
  virtual void Method0();
  virtual void Method1();
  virtual void Method2();
  virtual void Method3();
  virtual void Method4();
  virtual void Method5();
  virtual void Method6();
  virtual void Method7();
  virtual void Method8();
  virtual void Method9();
  virtual void Method10();
  virtual float GetRadius() const;
  virtual void Method12();
  virtual void Method13();
  virtual void Method14();
  virtual void Method15();
  virtual void Method16();
  virtual void Method17();
  virtual ObjectRefHandle GetRefHandle() const;
};
class BGSAIWorldLocationPrimitive : public IAIWorldLocation {
public:
  static BGSAIWorldLocationPrimitive *
  Allocate(const NiPointer<TESObjectREFR> &aspRef) throw();
};
class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *
  Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius) throw();
};
class BGSAIWorldLocationFactory {
public:
  static void DestroySafe(const IAIWorldLocation *apLoc) throw();
};
extern float DAT_145ac7a08;

class BGSProcedureSandboxExecState {
public:
  void *vftable;
  int eState;
  char PotentialTargets[0x18];
  char PotentialFurnitures[0x18];
  const IAIWorldLocation *pLocation;
  char data1[0xa0 - 0x48];
  struct AITimeStamp {
    float value;
  } NextTimeToChangeLocations;
  char data2[0xe8 - 0xa4];
  bool bMightHaveNextLocation;

protected:
  bool MoveToNextLocation(Actor &arActor);
};

// src: PC_PDB_2019 0x1406f6280
bool BGSProcedureSandboxExecState::MoveToNextLocation(Actor &arActor) {
  bool bMoved = false;
  if (bMightHaveNextLocation && pLocation) {
    BSPointerHandleSmartPointer<TESObjectREFR> sploc(pLocation->GetRefHandle());
    if (sploc) {
      if (!(NextTimeToChangeLocations.value - DAT_145ac7a08 > 0)) {
        TESObjectREFR *pNext = sploc->pExtraList->GetLinkedRef(0, true);
        if (pNext && pNext != sploc) {
          const IAIWorldLocation *pNewLoc;
          if (pNext->pExtraList->GetPrimitive())
            pNewLoc = BGSAIWorldLocationPrimitive::Allocate(
                pNext);
          else
            pNewLoc = BGSAIWorldLocationRefRadius::Allocate(
                pNext, pLocation->GetRadius());
          BGSAIWorldLocationFactory::DestroySafe(pLocation);
          pLocation = pNewLoc;
          if (arActor.currentProcess)
            arActor.currentProcess->SetSandboxLocation(pNewLoc);
          bMoved = true;
        } else {
          bMightHaveNextLocation = false;
        }
      }
    }
  }
  return bMoved;
}
}   // namespace f4m_1406f6280

// @f4 0x1406f67c0
namespace f4m_1406f67c0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}


    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

// src: RTTI (BSHandleRefObject: the reference count of a form; the low 10 bits hold the references)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;         // 08
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t ucFormType;         // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t pad30[0xc0 - 0x30];
    NiPoint3 kAngle;            // c0  (OBJ_REFR data)
    float fUnknownCC;           // cc
    NiPoint3 kLocation;         // d0
    float fUnknownDC;           // dc
    uint8_t padE0[0x110 - 0xe0];
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
};

// src: PC_PDB_2019 (FLY_STATE)
enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_PERCHING = 5
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; the fly state is bits 14 to 16 of the first flags)
class ActorState
{
public:
    virtual ~ActorState();

    // src: reasoned name (in the air: any fly state but none and perching)
    bool IsFlying() const
    {
        FLY_STATE eFlyState = static_cast<FLY_STATE>(uiFlyState);
        return eFlyState != FLY_STATE_NONE && eFlyState != FLY_STATE_PERCHING;
    }

    uint32_t uiMoveMode : 14;   // 08
    uint32_t uiFlyState : 3;    // 08
    uint32_t uiLifeState : 4;   // 08
    uint32_t uiFlags0C;         // 0c
};

class AIProcess;

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128; pCurrentProcess at 300)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsInSittingSleepingState(bool abIgnoreSleep);  // src: PC_PDB_2019 0x140d79b00
    float GetFloatHeight() const;                       // src: PC_PDB_2019 0x140d86820
    bool IsTryingToEnterFurniture() const;              // src: PC_PDB_2019 0x140da8850

    uint8_t pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;     // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};


// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e75370 (AIProcess::GetOccupiedFurniture; its decorated name is not in the symbol map)
    BSPointerHandle<TESObjectREFR> FUN_140e75370() const;
};

extern float DAT_145ac7a08;  // the current AI time

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    // src: reasoned name (the current AI time plus a delay)
    void SetTime(float afDelay) { fTime = DAT_145ac7a08 + afDelay; }

    float fTime;
};

// src: PC_PDB_2019 (IAIWorldLocation; the names of the virtual functions used here are reasoned)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Virtual01() const; virtual void Virtual02() const; virtual void Virtual03() const;
    virtual void Virtual04() const;
    virtual bool IsRefAtLocation(const TESObjectREFR* apRef) const;     // 05
    virtual void Virtual06() const;
    virtual const NiPoint3& GetLocation() const;                        // 07
    virtual void Virtual08() const; virtual void Virtual09() const; virtual void Virtual0A() const;
    virtual void Virtual0B() const; virtual void Virtual0C() const; virtual void Virtual0D() const;
    virtual void Virtual0E() const; virtual void Virtual0F() const; virtual void Virtual10() const;
    virtual bool UseHeightLimits() const;                               // 11
};

// src: PC_PDB_2019 (BGSProcedureSandboxExecState; 0xf0 bytes, only the members used here)
class BGSProcedureSandboxExecState
{
public:
    virtual ~BGSProcedureSandboxExecState();

protected:
    bool UpdateIsActorAtLocation(Actor& arActor);

public:
    uint8_t pad08[0x40 - 0x08];
    const IAIWorldLocation* pLocation;      // 40
    uint8_t pad48[0xa8 - 0x48];
    AITimeStamp AtLocationLongEnough;       // a8
    int32_t iIdleMarkers;                   // ac
    float HeightUp;                         // b0
    float HeightDown;                       // b4
};

extern const float DAT_142c48d60;  // 1.0f

// src: PC_PDB_2019 0x1406f67c0
bool BGSProcedureSandboxExecState::UpdateIsActorAtLocation(Actor& arActor)
{
    AIProcess* pProcess = arActor.pCurrentProcess;
    NiPointer<TESObjectREFR> spfurn;
    if ((arActor.IsTryingToEnterFurniture() || arActor.IsInSittingSleepingState(false)) && pProcess)
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pProcess->FUN_140e75370(), spfurn);

    bool bActorAtLocation = pLocation->IsRefAtLocation(&arActor);
    bool bFurnitureAtLocation = spfurn && pLocation->IsRefAtLocation(spfurn);
    bool bAtLocation = bActorAtLocation || bFurnitureAtLocation;
    if (bAtLocation && pLocation->UseHeightLimits() && !arActor.IsFlying() && !(arActor.GetFloatHeight() > 0.0f))
    {
        const NiPoint3& rLocation = pLocation->GetLocation();
        float fDelta = arActor.kLocation.z - rLocation.z;
        if (fDelta > HeightUp || !(fDelta >= HeightDown))
        {
            bAtLocation = false;
            if (spfurn && bFurnitureAtLocation)
            {
                fDelta = spfurn->kLocation.z - rLocation.z;
                if (!(fDelta > HeightUp) && fDelta >= HeightDown)
                    bAtLocation = true;
            }
        }
    }
    if (!bAtLocation)
        AtLocationLongEnough.SetTime(DAT_142c48d60);
    return bAtLocation;
}
}   // namespace f4m_1406f67c0

// @f4 0x1406f6970
namespace f4m_1406f6970 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESFile;
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class Actor;
class BGSProcessContext;
class PackageTarget;
class IAIWorldLocation;
class BSPathingRequest;
class BSActorPathingMessageQueue;
class SandboxFurnitureInfo;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BGSSandbox {
    enum PROCEDURE : int;
    enum STATE : int;
}
class SandBoxTarget {
public:
    ObjectRefHandle hTarget; // name inferred
    BGSSandbox::PROCEDURE eProcedure; // name inferred
    int uiUnknown08; // meaning unknown
    unsigned int uiUnknown0C; // meaning unknown
    unsigned int uiUnknown10; // meaning unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};
class IPackageData {
public:
    virtual ~IPackageData();
};
class BGSPackageDataRef : public IAIWorldLocationHandle, public IPackageData {
public:
    const char* pName; // inferred from string initialization
    PackageTarget* pTarget; // inferred from constructor
};

template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class AITimeStamp {
public:
    float fTime; // name inferred
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
template <class T, class Base>
class BGSTypedItem : public Base {
};
class BGSProcedureSandboxExecState : public BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState> {
protected:
    BGSSandbox::STATE eState;
    BSTArray<SandBoxTarget> PotentialTargets;
    BSTArray<SandboxFurnitureInfo> PotentialFurnitures;
    const IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    BSTSmartPointer<BSPathingRequest> spPathRequest;
    BSTSmartPointer<BSActorPathingMessageQueue> spPathToFurnitureQueue;
    int iNumPendingPathRequests;
    unsigned int uiBitFlag;
    BGSSandbox::PROCEDURE eProcedure;
    IProcedureTreeExecState* pProcedureExecState;
    BGSPackageDataRef TargetWrapper;
    float fProcedureDuration;
    float fLastTimeChanged;
    AITimeStamp NextTimeToChangeLocations;
    AITimeStamp NextTimeToScanWorld;
    AITimeStamp AtLocationLongEnough;
    int iIdleMarkers;
    float HeightUp;
    float HeightDown;
    ObjectRefHandle hCurrentTargetObject;

    unsigned int PickProcedure(BGSProcessContext&, Actor&, bool, unsigned int, bool);
    bool ForgetTargetAndPickProcedure(BGSProcessContext&, Actor&);
};

// src: PC_PDB_2019 0x1406f6970
bool BGSProcedureSandboxExecState::ForgetTargetAndPickProcedure(BGSProcessContext& arContext, Actor& arActor)
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCurrentTargetObject, sptarget);
    if (sptarget) {
        const int64_t count = PotentialTargets.size;
        for (int64_t i = 0; i < count; ++i) {
            SandBoxTarget& target = static_cast<SandBoxTarget*>(PotentialTargets.data)[i];
            if (target.hTarget.uiHandle == hCurrentTargetObject.uiHandle)
                target.uiUnknown08 = 0;
        }
    }
    return PickProcedure(arContext, arActor, false, ~0u, false) != ~0u;
}
}   // namespace f4m_1406f6970
