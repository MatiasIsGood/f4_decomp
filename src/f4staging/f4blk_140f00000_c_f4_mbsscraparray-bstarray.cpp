// src/f4staging/f4blk_140f00000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x140f0c580
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f0c580 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  float SqrLength() const {
    __m128 squares = _mm_load_ps(&x);
    squares = _mm_mul_ps(squares, squares);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    squares = _mm_add_ss(squares, yz);
    return _mm_cvtss_f32(squares);
  }
};

template <class T1, class T2> struct BSTTuple {
  BSTTuple(const T1 &a, const T2 &b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &arOther) : first(arOther.first), second(arOther.second) {}
  T1 first;
  T2 second;
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *pCurrent;
  explicit BSTArrayIterator(T *apCurrent) : pCurrent(apCurrent) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &arOther) const { return pCurrent != arOther.pCurrent; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  explicit BSTArray(uint32_t auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~BSTArray() {
    if (this->QBuffer()) {
      this->Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<T> iterator;
  iterator begin() const {
    T *pFirst;
    if (!size)
      pFirst = 0;
    else
      pFirst = static_cast<T *>(data);
    return iterator(pFirst);
  }
  iterator end() const {
    T *pLast;
    if (!size)
      pLast = 0;
    else
      pLast = static_cast<T *>(data) + size;
    return iterator(pLast);
  }
  uint32_t Add(const T &arItem) {
    uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
    new (static_cast<T *>(data) + uiIndex) T(arItem);
    return uiIndex;
  }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(uint32_t auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

struct BSHandleRefObject;
struct BSHandleRefObjectVirtuals {
  void *pDestructor;
  void (*DeleteThis)(BSHandleRefObject *);
};
struct BSHandleRefObject {
  BSHandleRefObjectVirtuals *pHandleVirtuals;
  void DeleteThis() { pHandleVirtuals->DeleteThis(this); }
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

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPointer(0) {}
  ~BSTSmartPointer() {
    T *pObject = pPointer;
    if (pObject) {
      if (_InterlockedDecrement(&pObject->uiRefCount) == 0)
        delete pObject;
    }
  }
  T *operator->() const { return pPointer; }
  T *pPointer;
};

class Actor;
class AIProcess;
class NiAVObject;
class TESObjectCELL;
class bhkNPCollisionObject;
class hclBSWorld;
class PlayerCamera;
namespace BSJobs {
class JobList;
}

class bhkRagdollPenetrationUtil {
public:
  virtual ~bhkRagdollPenetrationUtil();
  bool Initialize(NiAVObject *apRoot, int aiGroup);
  void Update();
  long uiRefCount;
  char utilData[0x48 - 0xc];
  bool bNeedsInit;
};

class CFilter {
public:
  CFilter() {}
  CFilter(const CFilter &arOther) : uiFilter(arOther.uiFilter) {}
  unsigned GetSystemGroup() const { return uiFilter >> 16; }
  unsigned uiFilter;
};

class BSClothExtraData {
public:
  void SetWorld(hclBSWorld *apWorld);
};

class bhkWorld {
public:
  char worldData[0x148];
  hclBSWorld *pClothWorld;
};


class AIProcess {
public:
  bhkNPCollisionObject *GetPoseBound() const;
  const BSTArray<BSClothExtraData *> *GetClothExtraDataCache(const Actor &arActor) const;
};

struct ActorVirtuals {
  void *slots0[139];
  NiAVObject *(*Get3D1)(const Actor *, bool);
  NiAVObject *(*Get3D)(const Actor *);
};
struct ActorStateVirtuals {
  void *slots0[36];
  unsigned (*GetKnockState)(const void *);
};
class ActorState {
public:
  ActorStateVirtuals *pVirtuals;
  unsigned GetKnockState() const { return pVirtuals->GetKnockState(this); }
};

class TESForm {
public:
  ActorVirtuals *pVirtuals;
  char formData[8];
  unsigned iFormFlags;
  char formData2[0xc];
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  char refData[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char angle[0x10];
  NiPoint3 location;
  char refData2[0x10a - 0xdc];
  unsigned char eModelState;
  char refData3[0x128 - 0x10b];
  ActorState actorState;
  char actorData[0x300 - 0x130];
  AIProcess *pCurrentProcess;

  bool TestFormFlag(unsigned auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }
  bool IsDeleted() const { return TestFormFlag(21); }
  AIProcess *GetCurrentProcess() const { return pCurrentProcess; }
  NiAVObject *Get3D(bool abFirstPerson) const { return pVirtuals->Get3D1(this, abFirstPerson); }
  NiAVObject *Get3D() const { return pVirtuals->Get3D(this); }
  CFilter GetCollisionFilter() const;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<Actor> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
      const unsigned iIndex = iBits & 0x1fffff;
      const unsigned iAge = iBits & 0x3e00000;
      HandleEntry &rEntry = DAT_1438cd030[iIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
          ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
        aHandle.iBits = 0;
        spSmartPointerOut = 0;
      }
    } else {
      spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
  }
};
extern bool FUN_140d73bd0(const Actor *self, BSTSmartPointer<bhkRagdollPenetrationUtil> &arRagdollPen);
extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *self);
extern bool FUN_141249d70(PlayerCamera *self, NiPoint3 &arPosition, bool abAddPlayerPos);
extern void FUN_140f12690(BSJobs::JobList &arJobList, NiAVObject *apObj);
extern unsigned int FUN_140cbc220();
extern void FUN_140f12c20(const BSScrapArray<BSTTuple<Actor *, bhkNPCollisionObject *> > &arActorAndPoseBoundA);

struct ActorScoreFunctor {};
extern unsigned FUN_140f14a00(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &arArray,
                              const ActorScoreFunctor &arFunctor, unsigned auiLow, unsigned auiHigh);
extern void FUN_140f14be0(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &arArray,
                          const ActorScoreFunctor &arFunctor, unsigned auiLow, unsigned auiHigh);

template <class T, class F, class A>
inline void ArrayQuickSortRecursive(BSTArray<T, A> &arArray, const F &arFunctor, unsigned auiLow, unsigned auiHigh) {
  if (auiLow < auiHigh) {
    unsigned uiPivot = FUN_140f14a00(arArray, arFunctor, auiLow, auiHigh);
    if (uiPivot > 0)
      FUN_140f14be0(arArray, arFunctor, auiLow, uiPivot - 1);
    if (uiPivot < arArray.size - 1)
      FUN_140f14be0(arArray, arFunctor, uiPivot + 1, auiHigh);
  }
}
template <class T, class F, class A> inline void ArrayQuickSort(BSTArray<T, A> &arArray, const F &arFunctor) {
  if (arArray.size > 1)
    ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.size - 1);
}

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned uiWriterThread;
  volatile unsigned uiLock;
};
struct BSAutoReadLock {
  explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

struct RefHandleTable;
struct ClothRefVisitor {
  const NiPoint3 *pCameraPos;
  BSScrapArray<BSTTuple<Actor *, float> > *pActorAndDistSqrA;
};
struct ClothRefVisitorCall {
  const ClothRefVisitor *pFunctor;
};
extern void FUN_140f16820(const RefHandleTable *self, const ClothRefVisitorCall &arFunctor);
struct RefHandleTable {
  void ForEach(const ClothRefVisitor &arFunctor) const {
    ClothRefVisitorCall call = {&arFunctor};
    FUN_140f16820(this, call);
  }
};
struct LockedRefHandleMap {
  BSReadWriteLock lock;
  void *pSentinel;
  RefHandleTable table;
  void ForEach(const ClothRefVisitor &arFunctor) {
    BSAutoReadLock locker(lock);
    table.ForEach(arFunctor);
  }
};
struct ClothRefOwner {
  char ownerData[0xe0];
  LockedRefHandleMap clothRefs;
};

class PlayerCharacter : public Actor {};

extern PlayerCamera *DAT_1458ceb28;
extern Actor *DAT_1459d6fd0;
struct PlayerCharacterPtr {
  PlayerCharacter *pPlayer;
  PlayerCharacter *operator->() const { return pPlayer; }
  PlayerCharacter &operator*() const { return *pPlayer; }
  operator PlayerCharacter *() const { return pPlayer; }
};
extern PlayerCharacterPtr DAT_145aa4388;


extern ClothRefOwner *DAT_1459d64c8;

class ProcessLists {
public:
  char listData[0x40];
  BSTArray<ActorHandle> HighActorHandleArray;
  void UpdateClothLOD(Actor &arActor, float aActorDistSqrFromPlayer, float aInvThreadCount,
                      unsigned int &arClothInstanceCount, float &arCurrentClothTiming);
  void RunActorPrePhysicsUpdates(BSJobs::JobList &arJobList);
};

// src: PC_PDB_2019 0x140f0c580
void ProcessLists::RunActorPrePhysicsUpdates(BSJobs::JobList &arJobList) {
  MemoryContextScope context(0x73);
  BSScrapArray<BSTTuple<Actor *, bhkNPCollisionObject *> > actorAndPoseBoundA(HighActorHandleArray.size);
  BSScrapArray<BSTTuple<Actor *, float> > actorAndDistSqrA(HighActorHandleArray.size);
  NiPoint3 cameraPos;
  FUN_141249d70(DAT_1458ceb28, cameraPos, true);
  for (ActorHandle &hactor : HighActorHandleArray) {
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ActorHandle(hactor), spactor);
    BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
    if (spactor && !spactor->IsDeleted() && spactor->eModelState == 2) {
      if (FUN_140d73bd0(spactor, spragdollPenUtil)) {
        if (spragdollPenUtil->bNeedsInit)
        {
          int igroup = spactor->GetCollisionFilter().GetSystemGroup();
          bhkRagdollPenetrationUtil *putil = spragdollPenUtil.pPointer;
          putil->Initialize(spactor->Get3D(), igroup);
        }

        spragdollPenUtil->Update();
      }
      AIProcess *pprocess = spactor->pCurrentProcess;
      if (pprocess) {
        if (pprocess->GetPoseBound())
          actorAndPoseBoundA.Add(BSTTuple<Actor *, bhkNPCollisionObject *>(spactor.m_pObject, pprocess->GetPoseBound()));
        if (spactor != DAT_1459d6fd0) {
          const BSTArray<BSClothExtraData *> *pclothCache = pprocess->GetClothExtraDataCache(*spactor);
          if (pclothCache && pclothCache->size > 0) {
            NiPoint3A offset;
            offset.x = cameraPos.x - spactor->location.x;
            offset.y = cameraPos.y - spactor->location.y;
            offset.z = cameraPos.z - spactor->location.z;
            actorAndDistSqrA.Add(BSTTuple<Actor *, float>(spactor.m_pObject, offset.SqrLength()));
          }
        }
      }
      if (spactor->actorState.GetKnockState())
        FUN_140f12690(arJobList, spactor->Get3D(false));
    }
  }
  if (DAT_145aa4388->actorState.GetKnockState())
    FUN_140f12690(arJobList, DAT_145aa4388->Get3D(false));
  ClothRefVisitor visitor = {&cameraPos, &actorAndDistSqrA};
  DAT_1459d64c8->clothRefs.ForEach(visitor);
  ArrayQuickSort(actorAndDistSqrA, ActorScoreFunctor());
  unsigned int uiclothActorCount = 0;
  float currentClothTiming = 0.0f;
  float invThreadCount = 1.0f / static_cast<float>(FUN_140cbc220());
  for (BSTTuple<Actor *, float> &actorAndDistSqr : actorAndDistSqrA)
    UpdateClothLOD(*actorAndDistSqr.first, actorAndDistSqr.second, invThreadCount, uiclothActorCount,
                   currentClothTiming);
  AIProcess *pplayerProcess = DAT_145aa4388->GetCurrentProcess();
  if (pplayerProcess) {
    hclBSWorld *pclothWorld = 0;
    TESObjectCELL *pcell = DAT_145aa4388->pParentCell;
    if (pcell) {
      bhkWorld *pworld = FUN_1403b49a0(pcell);
      if (pworld)
        pclothWorld = pworld->pClothWorld;
    }
    const BSTArray<BSClothExtraData *> *pclothCache = pplayerProcess->GetClothExtraDataCache(*DAT_145aa4388);
    if (pclothCache) {
      for (BSClothExtraData *pcloth : *pclothCache)
        pcloth->SetWorld(pclothWorld);
    }
  }
  if (!DAT_145aa4388->IsDeleted() && DAT_145aa4388->GetCurrentProcess() && DAT_145aa4388->GetCurrentProcess()->GetPoseBound())
    actorAndPoseBoundA.Add(
        BSTTuple<Actor *, bhkNPCollisionObject *>(DAT_145aa4388, DAT_145aa4388->GetCurrentProcess()->GetPoseBound()));
  FUN_140f12c20(actorAndPoseBoundA);
}
}   // namespace f4m_140f0c580
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
