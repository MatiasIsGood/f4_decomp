// src/f4staging/f4blk_140e60000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140e6f170
namespace f4m_140e6f170 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_HIGH = 0, IO_TASK_PRIORITY_DEFAULT = 3 };

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils

class TBO_InstanceData;

class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class TESObjectWEAP {
public:
  char formData[0x100];
  BGSPreloadable preloadable;
};

class Actor;
extern Actor *DAT_1459d6fd0;

template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  const TBO_InstanceData *spInstanceData;
};

class EquippedWeaponData {
public:
  char base[0x58];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spWeaponPreload;
  void PreloadWeapon(Actor *apActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
};

// src: PC_PDB_2019 0x140e6f170
void EquippedWeaponData::PreloadWeapon(Actor *apActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) {
  if (arWeapon.pObject) {
    IO_TASK_PRIORITY ePriority = apActor == DAT_1459d6fd0 ? IO_TASK_PRIORITY_HIGH : IO_TASK_PRIORITY_DEFAULT;
    spWeaponPreload = new QueuedFile(ePriority, 0, true);
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queued(ePriority, spWeaponPreload.ptr);
    arWeapon.pObject->preloadable.QueueModelsImpl(queued, ePriority, spWeaponPreload.ptr, arWeapon.spInstanceData);
  }
}
}   // namespace f4m_140e6f170

// @f4 0x140e6fbc0
namespace f4m_140e6fbc0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Makes the handle invalid.
    void reset() { kHandle.uiBits = 0; }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Actor;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    bool SetMarkerReserved(unsigned int auiMarker, Actor* apActor, bool abReserved, bool abForce);
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_COUNT = 9,
};

// src: PC_PDB_2019 (ActorState: SetSitSleepState in vtable slot 35)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void SetSitSleepState(SIT_SLEEP_STATE aNewState);   // slot 35 (+0x118)

    // Whether the actor sits or sleeps in furniture (flags 18-19 of the second flags).
    bool IsInFurniture() const { return (uiFlags2 & 0xc0000) != 0; }

    unsigned int uiFlags1;   // 0x08
    unsigned int uiFlags2;   // 0x0c
};

// src: PC_PDB_2019 (Actor: ActorState at 0x128, the interaction flags at 0x134)
class Actor
{
public:
    void StopInteractingQuick(bool abAllowMovement, bool abExitImmediately, bool abResetSitSleepState);

    char cData000[0x128];
    ActorState kActorState;   // 0x128
};

struct SubgraphHandle;
template <class T, int N>
class BSTSmallArray;

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(const Actor& arActor, BSTSmallArray<SubgraphHandle, 2>& arHandles, bool abImmediate);
}

// The subgraph handle lists of a process (the furniture's at 0xc0).
struct ProcessSubGraphs
{
    char cData00[0xc0];
    char cFurnitureHandles[0x60];   // 0xc0
};

// src: PC_PDB_2019 (MiddleHighProcessData)
struct MiddleHighProcessData
{
    char cData000[0xdc];
    NiPoint3 kFurnitureOffset;                          // 0xdc
    char cData0E8[0x1d0];
    ProcessSubGraphs* pSubGraphs;                       // 0x2b8
    char cData2C0[0xe4];
    BSPointerHandle<TESObjectREFR> hOccupiedFurniture;  // 0x3a4
    char cData3A8[0x18];
    void* pFurnitureData;                               // 0x3c0
    char cData3C8[0x50];
    int iFurnitureEntry;                                // 0x418
    float fFurnitureAngle;                              // 0x41c
    char cData420[0x50];
    void* pFurnitureMarkerData;                         // 0x470
    unsigned int uiOccupiedMarker;                      // 0x478
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// src: PC_PDB_2019 (AIProcess: middleHigh at 0x08)
class AIProcess
{
public:
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);
    void ClearOccupiedFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);

    char cData00[0x08];
    MiddleHighProcessData* middleHigh;   // 0x08
};

// Leaves the occupied furniture: frees its marker, stops the interaction and clears the furniture data.
// src: PC_PDB_2019 0x140e6fbc0
void AIProcess::ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState)
{
    if (!middleHigh)
        return;
    NiPointer<TESObjectREFR> spFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(middleHigh->hOccupiedFurniture, spFurniture);
    if (spFurniture)
        spFurniture->SetMarkerReserved(middleHigh->uiOccupiedMarker, &arActor, false, false);
    if (!arActor.kActorState.IsInFurniture())
        ClearOccupiedFurniture(arActor, aNewState);
    else if (aNewState == SIT_SLEEP_STATE_NORMAL)
        arActor.StopInteractingQuick(true, false, true);
    middleHigh->pFurnitureData = 0;
    NiPoint3& rOffset = middleHigh->kFurnitureOffset;
    rOffset.x = DAT_145c08da0.x;
    rOffset.y = DAT_145c08da0.y;
    rOffset.z = DAT_145c08da0.z;
    middleHigh->iFurnitureEntry = 0;
    middleHigh->fFurnitureAngle = -1.0f;
    middleHigh->pFurnitureMarkerData = 0;
    middleHigh->uiOccupiedMarker = 0xffffffff;
    middleHigh->hOccupiedFurniture.reset();
    if (aNewState != SIT_SLEEP_STATE_COUNT)
        arActor.kActorState.SetSitSleepState(aNewState);
    BGSAnimationSystemUtils::ReleaseSubGraph(arActor, *reinterpret_cast<BSTSmallArray<SubgraphHandle, 2>*>(middleHigh->pSubGraphs->cFurnitureHandles), true);
}
}   // namespace f4m_140e6fbc0

// @f4 0x140e6fd50
namespace f4m_140e6fd50 {
// src: PC_PDB_2019 0x140e6fd50

class Actor;
class TESObjectREFR;
class HandleManager;

enum SIT_SLEEP_STATE {
    SIT_SLEEP_STATE_NONE = 0,
    SIT_SLEEP_STATE_SIT = 1,
    SIT_SLEEP_STATE_SLEEP = 9
};

template <int Bits, int Base>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t handle;
};

class NiRefObject {
public:
    virtual void unkVirtual0();
    virtual void releaseAtZero();

    void DecRef() {
        const long previous = _InterlockedExchangeAdd(&refCount, -1L);
        if (((previous - 1) & 0x3ff) == 0)
            releaseAtZero();
    }

    volatile long refCount;   // +0x08
};

class TESObjectREFR {
public:
    unsigned __int64 unk00, unk08, unk10, unk18;
    NiRefObject handleRef;    // +0x20

    __declspec(noalias) bool SetMarkerUsed(unsigned int marker, Actor& actor, bool flag1, bool flag2);
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->handleRef.DecRef(); }
    operator T*() const { return ptr; }

    T* ptr;
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct SubgraphHandle {};
template <class T, unsigned int N>
class BSTSmallArray {};

namespace BGSAnimationSystemUtils {
    __declspec(noalias) void ReleaseSubGraph(const Actor& actor, BSTSmallArray<SubgraphHandle, 2>& subgraphs, bool release);
}

struct AnimSubGraphHolder {
    char pad0[0xa0];
    BSTSmallArray<SubgraphHandle, 2> subgraphs;   // +0xa0
};

struct MiddleHighProcessData {
    char pad0[0x2b8];
    AnimSubGraphHolder* pAnim;                    // +0x2b8
    char pad1[0x3a8 - 0x2c0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > occupiedFurniture; // +0x3a8
    char pad2[0x47c - 0x3ac];
    unsigned int markerValue;                     // +0x47c
    char pad3[0x4b7 - 0x480];
    bool bFurnitureOccupied;                      // +0x4b7
};

struct ActorState {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0a();
    virtual void unk0b();
    virtual void unk0c();
    virtual void unk0d();
    virtual void unk0e();
    virtual void unk0f();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1a();
    virtual void unk1b();
    virtual void unk1c();
    virtual void unk1d();
    virtual void unk1e();
    virtual void unk1f();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void SetSleepState(SIT_SLEEP_STATE state);
};

class Actor {
public:
    char pad0[0x128];
    ActorState actorState;                        // +0x128
    char pad1[0xbc0 - 0x148];
};

class PlayerCharacter {
public:
    char pad0[0xbc0];
    int playerField;                              // +0xbc0
};

extern PlayerCharacter* DAT_145aa4388;

class AIProcess {
public:
    void ClearOccupiedFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);
    // src: PC_PDB_2019 0x140e6fd50

    char pad0[8];
    MiddleHighProcessData* pMiddleHigh;           // +0x08
};

void AIProcess::ClearOccupiedFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState)
{
    if (!pMiddleHigh)
        return;

    NiPointer<TESObjectREFR> spoccupiedFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->occupiedFurniture, spoccupiedFurniture);
    if (TESObjectREFR* pFurniture = spoccupiedFurniture)
        pFurniture->SetMarkerUsed(pMiddleHigh->markerValue, arActor, false, true);

    if (reinterpret_cast<PlayerCharacter*>(&arActor) == DAT_145aa4388)
        DAT_145aa4388->playerField = 0;

    pMiddleHigh->bFurnitureOccupied = false;
    pMiddleHigh->occupiedFurniture.handle = 0;
    pMiddleHigh->markerValue = static_cast<unsigned int>(-1);

    if (aNewState != SIT_SLEEP_STATE_SLEEP)
        arActor.actorState.SetSleepState(aNewState);

    BGSAnimationSystemUtils::ReleaseSubGraph(arActor, pMiddleHigh->pAnim->subgraphs, true);
}
}   // namespace f4m_140e6fd50
