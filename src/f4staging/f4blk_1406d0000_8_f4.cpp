// src/f4staging/f4blk_1406d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1406d8430
namespace f4m_1406d8430 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406d8430
{
    UnkArray_1406d8430()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406d8430
{
    UnkList_1406d8430() { unk18 = false; }

    UnkArray_1406d8430 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406d8430 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureFlee : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureFlee();
};

BGSProcedureBase* FUN_1406d8430()
{
    return new BGSProcedureFlee();
}
}   // namespace f4m_1406d8430

// @f4 0x1406d8ba0
namespace f4m_1406d8ba0 {
class Actor;
class TESPackage;
class BGSPackageDataList;

class TESForm {
public:
  virtual ~TESForm();
  virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
  virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
  virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
  virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
  virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
  virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
  virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
  virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
  virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
  virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
  virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
  virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
  virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
  virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
  virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
  virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
  virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
  virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
  virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
  virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
  virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
  virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
  virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179(); virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183();
  virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189(); virtual void v190();
  virtual bool IsDead(bool abNotEssential) const;
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  bool IsDisabled() const { return (formFlags >> 11) & 1; }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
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
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle) {
    const unsigned int iIndex = aHandle.iBits & 0x1fffff;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    bool bValid = false;
    if ((rEntry.iHandleEntryBits & 0x4000000) && (aHandle.iBits & 0x3e00000) == (rEntry.iHandleEntryBits & 0x3e00000))
      bValid = (rEntry.spPointer.m_pObject->uiRefCount >> 11) == iIndex;
    return bValid;
  }
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;

class Actor {
public:
  char actorData[0x130];
  unsigned int uiActorFlags;
  unsigned int QLifeState() const { return (uiActorFlags >> 14) & 7; }
};

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package) : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &);
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual bool HasNextTarget();
  virtual void NextTarget();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
};
class TargetData : public IAITarget, public IPackageData {};

class BGSProcedureFlightGrabExecState {
public:
  void *vtable;
  ObjectHandle hTarget;
};

struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureFlightGrabExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
  void SetNodeFailed();
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *FUN_1406c09e0(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
};

class BGSProcedureFlightGrab : public BGSProcedureBase {
protected:
  void UpdateExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d8ba0
void BGSProcedureFlightGrab::UpdateExecState(BGSProcessContext &arContext) const {
  BGSProcedureFlightGrabExecState *pState = arContext.state;
  if (!RefrHandles::IsValid(pState->hTarget)) {
    TargetData *pTarget = static_cast<TargetData *>(Parameters.FUN_1406c09e0(0, arContext.Data()));
    if (pTarget) {
      TargetContext targContext(*arContext.package->actor, arContext.package->package);
      pState->hTarget = pTarget->GetTarget(targContext);
      while (!RefrHandles::IsValid(pState->hTarget) && pTarget->HasNextTarget()) {
        pTarget->NextTarget();
        pState->hTarget = pTarget->GetTarget(targContext);
      }
    }
  }
  NiPointer<TESObjectREFR> sptarget;
  RefrHandles::GetSmartPointer(pState->hTarget, sptarget);
  if (!sptarget || sptarget->IsDisabled() ||
      (sptarget->IsDead(false) && arContext.package->actor->QLifeState() != 6))
    arContext.SetNodeFailed();
}
}   // namespace f4m_1406d8ba0

// @f4 0x1406d8d40
namespace f4m_1406d8d40 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class HandleManager;

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefCount::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (arPointer.pPtr)
            RefCount::Acquire(arPointer.pPtr);
    }
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefCount>& arPointer) : pPtr(arPointer.pPtr)
    {
        if (pPtr)
            RefCount::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p)
            RefCount::Release(p);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        T* p = arPointer.pPtr;
        if (p)
            RefCount::Acquire(p);
        T* previous = pPtr;
        pPtr = p;
        if (previous)
            RefCount::Release(previous);
        return *this;
    }
    template <class Y>
    BSTSmartPointer& operator=(const BSTSmartPointer<Y, RefCount>& arPointer)
    {
        T* previous = pPtr;
        T* p = arPointer.pPtr;
        if (p)
            RefCount::Acquire(p);
        pPtr = p;
        if (previous)
            RefCount::Release(previous);
        return *this;
    }
    void reset()
    {
        T* p = pPtr;
        if (p) {
            pPtr = 0;
            RefCount::Release(p);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle) { this->iHandle = arHandle.iHandle; return *this; }
};

class TESObjectREFR;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual uint32_t GetClassType() const;
};

uint32_t FUN_1407932a0();

class PathingRequestFlyAction : public BSPathingRequest
{
public:
    PathingRequestFlyAction();

    uint8_t pad10[0x130];
    BSPointerHandle<TESObjectREFR> hActor;                // +0x140
    uint8_t pad144[0x1c];
    uint32_t eFlyActionType;        // +0x160
    BSPointerHandle<TESObjectREFR> hTarget;               // +0x164
    uint8_t pad168[0x28];
    bool bFlag190;                  // +0x190
    uint8_t pad191[7];
};

class IMovementPathingQuery
{
public:
    virtual void v00();
    virtual void GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& arRequest);
    virtual void v02();
    virtual int IsRequestComplete(const BSTSmartPointer<BSPathingRequest>& arRequest);
    virtual int IsRequestValid(const BSTSmartPointer<BSPathingRequest>& arRequest);
};

extern uint8_t DAT_146594838;
extern const float DAT_142c4b1f0;

class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void v01();
    virtual void v02();
    virtual IMovementPathingQuery* QueryInterface(const void* apType);
};

class BGSAIOperationsMeter
{
public:
    void LogPathing();
};

extern BGSAIOperationsMeter* DAT_145a01710;

enum FLY_STATE
{
    FLY_STATE_NONE = 0,
};

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual void* GetCombatGroup();
    virtual void v08d();
    virtual void v08e();
    virtual void v08f();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v09a();
    virtual void v09b();
    virtual void v09c();
    virtual void v09d();
    virtual void v09e();
    virtual void v09f();
    virtual void v0a0();
    virtual void v0a1();
    virtual void v0a2();
    virtual void v0a3();
    virtual void v0a4();
    virtual void v0a5();
    virtual void v0a6();
    virtual void v0a7();
    virtual void v0a8();
    virtual void v0a9();
    virtual void v0aa();
    virtual void v0ab();
    virtual void v0ac();
    virtual void v0ad();
    virtual void v0ae();
    virtual void v0af();
    virtual void v0b0();
    virtual void v0b1();
    virtual void v0b2();
    virtual void v0b3();
    virtual void v0b4();
    virtual void v0b5();
    virtual void v0b6();
    virtual void v0b7();
    virtual void v0b8();
    virtual void v0b9();
    virtual void v0ba();
    virtual void v0bb();
    virtual void v0bc();
    virtual void v0bd();
    virtual void v0be();
    virtual void v0bf();
    virtual void v0c0();
    virtual void v0c1();
    virtual void v0c2();
    virtual void v0c3();
    virtual void v0c4();
    virtual void v0c5();
    virtual void v0c6();
    virtual void v0c7();
    virtual void v0c8();
    virtual void v0c9();
    virtual void v0ca();
    virtual void v0cb();
    virtual void v0cc();
    virtual void v0cd();
    virtual void v0ce();
    virtual void v0cf();
    virtual void v0d0();
    virtual void v0d1();
    virtual void v0d2();
    virtual void v0d3();
    virtual void v0d4();
    virtual void v0d5();
    virtual void v0d6();
    virtual void v0d7();
    virtual void v0d8();
    virtual void v0d9();
    virtual void v0da();
    virtual void v0db();
    virtual void v0dc();
    virtual void v0dd();
    virtual void v0de();
    virtual void v0df();
    virtual void v0e0();
    virtual void v0e1();
    virtual void v0e2();
    virtual void v0e3();
    virtual void v0e4();
    virtual void v0e5();
    virtual void v0e6();
    virtual void v0e7();
    virtual void v0e8();
    virtual void v0e9();
    virtual void v0ea();
    virtual void v0eb();
    virtual void v0ec();
    virtual void v0ed();
    virtual void v0ee();
    virtual void v0ef();
    virtual void v0f0();
    virtual void v0f1();
    virtual void v0f2();
    virtual void v0f3();
    virtual void v0f4();
    virtual void v0f5();
    virtual void v0f6();
    virtual void v0f7();
    virtual void v0f8();
    virtual void StopFlying();
    BSPointerHandle<TESObjectREFR> GetHandle();
    TESWorldSpace* GetWorldspace();
    TESObjectCELL* GetParentCell() const { return parentCell; }

    uint8_t pad08[0x18];
    BSHandleRefObject handleRefObject;      // +0x20
    uint8_t pad30[0x88];
    TESObjectCELL* parentCell;              // +0xb8
    uint8_t padc0[0x10];
    NiPoint3 location;                      // +0xd0
    uint8_t paddc[0x34];

    void DecRefCount() { handleRefObject.DecRefCount(); }
};

class AIProcess;

class Actor : public TESObjectREFR
{
public:
    bool FUN_140d71a40() const;
    bool DoesFly() const { return FUN_140d71a40(); }
    void StartFlight(FLY_STATE aeState);
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& arRequest);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& arRequest, const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abFlag);

    uint32_t GetFlyState() const { return (uiFlags >> 14) & 7; }

    uint8_t pad110[0x20];
    uint32_t uiFlags;                       // +0x130
    uint8_t pad134[0x1cc];
    AIProcess* currentProcess;              // +0x300
};

class BGSProcessParams
{
public:
    Actor* pActor;
    void* unk08;
    void* pPackageData;                     // +0x10
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class FlightGrabExecState : public IProcedureTreeExecState
{
public:
    BSPointerHandle<TESObjectREFR> hTarget;                 // +0x08
    BSTSmartPointer<BSPathingRequest> spRequest;            // +0x10
    bool bStartFlight;                                      // +0x18
    bool bGrabbing;                                         // +0x19
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class ProcedureParam
{
public:
    bool GetFlag() const { return (uiFlags >> 1) & 1; }

    void* unk00;
    uint8_t uiFlags;
};

void* PackageDataArray_GetAt_1406c09e0(void* apArray, uint32_t auiIndex, void* apPackageData);

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();

    class ParameterArray
    {
    public:
        ProcedureParam* FUN_1406c09e0(uint32_t auiIndex, void* apPackageData) const;
        ProcedureParam* GetParam(uint32_t auiIndex, void* apPackageData) const { return FUN_1406c09e0(auiIndex, apPackageData); }

        void* data[6];
    };

    ParameterArray parameters;              // +0x08
};

class BGSProcedureFlightGrab : public BGSProcedureBase
{
protected:
    void UpdateExecState(BGSProcessContext& arContext) const;
    void ProcessHigh(BGSProcessContext& arContext) const;
};

static __forceinline bool NeedsNewRequest(Actor* apActor, FlightGrabExecState& arState)
{
    bool bneeded = true;
    if (arState.spRequest && arState.spRequest->GetClassType() == FUN_1407932a0()) {
        BSTSmartPointer<MovementControllerNPC> spcontroller(apActor->QMovementControllerNPC());
        if (spcontroller) {
            IMovementPathingQuery* pquery = spcontroller->QueryInterface(&DAT_146594838);
            if (pquery) {
                BSTSmartPointer<BSPathingRequest> spcurrent;
                pquery->GetCurrentRequest(spcurrent);
                if (spcurrent && arState.spRequest == spcurrent) {
                    if (pquery->IsRequestComplete(spcurrent) == 1 && apActor->GetFlyState() == 6) {
                        bneeded = false;
                        arState.bGrabbing = true;
                    } else {
                        bneeded = pquery->IsRequestValid(spcurrent) == 1;
                    }
                }
            }
        }
    }
    return bneeded;
}

// src: PC_PDB_2019 0x1406d8d40
void BGSProcedureFlightGrab::ProcessHigh(BGSProcessContext& arContext) const
{
    Actor* actor = arContext.rParams.pActor;
    FlightGrabExecState& state = static_cast<FlightGrabExecState&>(arContext.rExecState);
    if (!actor->currentProcess)
        return;
    UpdateExecState(arContext);
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(state.hTarget, sptarget);
    if (sptarget) {
        if (actor->DoesFly()) {

    if (state.bStartFlight && actor->GetCombatGroup()) {
        state.bStartFlight = false;
        actor->StartFlight((FLY_STATE)2);
        state.spRequest.reset();
    }
    if (state.bGrabbing) {
        if (actor->GetFlyState() != 6) {
            arContext.SetNodeSucceeded();
            state.bGrabbing = false;
            state.spRequest.reset();
        }
    } else {
        uint32_t flyState = actor->GetFlyState();
        if (flyState == 0 || flyState == 5) {
            actor->StopFlying();
        } else if (NeedsNewRequest(actor, state)) {
            MemoryContextScope context(0x4a);
            DAT_145a01710->LogPathing();
            BSTSmartPointer<PathingRequestFlyAction> sprequest(new PathingRequestFlyAction());
            actor->BuildRequest(sprequest, actor->location, actor->GetParentCell(), actor->GetWorldspace(), DAT_142c4b1f0, 0, false);
            sprequest->hActor = actor->GetHandle();
            sprequest->eFlyActionType = 0x3b;
            sprequest->hTarget = sptarget->GetHandle();

            ProcedureParam* param = parameters.GetParam(1, arContext.rParams.pPackageData);

            sprequest->bFlag190 = param ? param->GetFlag() : false;
            if (actor->SetPathfindingGoal(sprequest))
                state.spRequest = sprequest;
        }
    }
        }
    }

}
}   // namespace f4m_1406d8d40
