// src/f4staging/f4blk_1406d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x1406d1740
namespace f4m_1406d1740 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406d1740
{
    UnkArray_1406d1740()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406d1740
{
    UnkList_1406d1740() { unk18 = false; }

    UnkArray_1406d1740 unk00;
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

    UnkList_1406d1740 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureEscort : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureEscort();
};

BGSProcedureBase* FUN_1406d1740()
{
    return new BGSProcedureEscort();
}
}   // namespace f4m_1406d1740

// @f4 0x1406d1c60
namespace f4m_1406d1c60 {
class Actor;
class BGSPackageDataList;
class TESContainer;
class TESWorldSpace;
class TESBoundObject;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (((_InterlockedExchangeAdd(reinterpret_cast<long *>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
      DeleteThis();
  }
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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Manager> class BSPointerHandleManagerInterface;
class HandleManager;
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  NiPointer<T> get() const {
    NiPointer<T> spPointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spPointer);
    return spPointer;
  }
};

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
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned int uiWriterThread;
  volatile unsigned int uiLock;
};
template <class T> struct BSAutoLockReadLockPolicy {
  static void Lock(T &lock) { lock.LockForRead(); }
  static void Unlock(T &lock) { lock.UnlockRead(); }
};

class BGSInventoryItem {
public:
  static BGSInventoryItem &GetScratchItem();
  bool IsEquipped(unsigned int auiStackID) const;
  TESBoundObject *pObject;
  void *spStackData;
};

struct BGSInventoryItemIterator {
  BGSInventoryItemIterator(BGSInventoryItem *apItem) : pItem(apItem) {}
  BGSInventoryItem &operator*() const { return *pItem; }
  BGSInventoryItemIterator &operator++() {
    ++pItem;
    return *this;
  }
  bool operator!=(const BGSInventoryItemIterator &aRhs) const { return pItem != aRhs.pItem; }
  BGSInventoryItem *pItem;
};
class BGSInventoryList {
public:
  char eventSource[0x58];
  BGSInventoryItem *pData;
  size_t uiCapacity;
  unsigned int uiSize;
  unsigned int pad6c;
  float fCachedWeight;
  unsigned int hOwner;
  BSReadWriteLock RWLock;
  __forceinline BGSInventoryItem *begin() { return uiSize == 0 ? 0 : pData; }
  __forceinline BGSInventoryItem *end() { return uiSize == 0 ? 0 : pData + uiSize; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
  Handle GetHandle();
  char pad30[0xf8 - 0x30];
  BGSInventoryList *pInventoryList;
};
typedef TESObjectREFR::Handle ObjectHandle;
class Actor : public TESObjectREFR {};
extern TESContainer *FUN_1404011f0(const TESObjectREFR *self);

class TESObjectCELL : public TESForm {
public:
  bool EnumReferencesCloseToPoint(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                  bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
  char fullName[0x20];
  unsigned short sCellFlags;
};
class TESWorldSpace {
public:
  void EnumReferencesCloseToPoint(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                  bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
};

class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual const NiPoint3 &GetPosition() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  virtual float GetRadius() const;
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void unresolved_vfunc_16();
  virtual void unresolved_vfunc_17();
  virtual void unresolved_vfunc_18();
  virtual bool IsValid() const;
};

enum PACK_TARG_TYPE {
  PACK_TARG_REF = 0,
  PACK_TARG_OBJECT = 1,
  PACK_TARG_OBJ_TYPE = 2,
  PACK_TARG_LINKED_REF = 3,
  PACK_TARG_REF_ALIAS = 4,
  PACK_TARG_INTERRUPT_DATA = 5,
  PACK_TARG_SELF = 6,
  PACK_TARG_KEYWORD = 7,
  PACK_TARG_UNKNOWN = 8
};
enum PACKAGE_OBJECT_TYPE {};

class AITargetContext {
public:
  AITargetContext(Actor *apActor, void *apPackage) : pActor(apActor), pPackage(apPackage) {}
  Actor *pActor;
  void *pPackage;
};

class PackageTarget {
public:
  PACK_TARG_TYPE GetTargType() const;
  PACKAGE_OBJECT_TYPE GetTargObjectType() const;
  ObjectHandle GetRef(AITargetContext &arContext) const;
};

class IPackageData {
public:
  virtual ~IPackageData();
};
class BGSPackageDataTargetSelector : public IPackageData {
public:
  void *pType;
  PackageTarget *pTarget;
};
class BGSPackageDataBool : public IPackageData {
public:
  bool bInitialized : 1;
  bool bValue : 1;
  bool GetValue() const { return bValue; }
};
class BGSNamedPackageData {
public:
  virtual ~BGSNamedPackageData();
};

class ObjectListItem {
public:
  ObjectListItem();
  virtual ~ObjectListItem();
  void *pPackageData;
  ObjectHandle hRef;
  TESBoundObject *pObject;
  int iAmount;
  unsigned int uiAcquireType;
  float fDistance;
};

class BGSPackageDataObjectList : public BGSNamedPackageData, public IPackageData {
public:
  void Clear();
  void SortedInsert(ObjectListItem &arItem);
  bool IsEmpty() const;
  void Randomize();
};

class ValidateAndAddToObjectListFunctor {
public:
  bool ValidateAndAddToObjectList(TESBoundObject *apObj, bool abWorn);
  bool operator()(BGSInventoryItem &arItem) {
    TESBoundObject *pObject = arItem.pObject;
    if (ValidateAndAddToObjectList(pObject, arItem.IsEquipped(0)) && bStopAtFirst)
      return false;
    return true;
  }
  Actor *pActor;
  TESObjectREFR *pContainerRef;
  PackageTarget *pTarget;
  BGSPackageDataObjectList *pList;
  bool bStopAtFirst;
};

struct ContainerObjectFunctor {
  BGSInventoryItem *pScratchItem;
  ValidateAndAddToObjectListFunctor *pFunctor;
};
extern void FUN_1406d33f0(TESContainer *self, const ContainerObjectFunctor &arFunctor);

template <class Functor> static __forceinline void ForEachInventoryItem(TESObjectREFR *apRef, Functor &arFunctor) {
  BGSInventoryList *pInventoryList = apRef->pInventoryList;
  if (pInventoryList) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(pInventoryList->RWLock);
    for (BGSInventoryItemIterator it = pInventoryList->begin(), itEnd = pInventoryList->end(); it != itEnd; ++it) {
      if (!arFunctor(*it))
        break;
    }
  } else {
    TESContainer *pContainer = FUN_1404011f0(apRef);
    if (pContainer) {
      ContainerObjectFunctor functor = {&BGSInventoryItem::GetScratchItem(), &arFunctor};
      FUN_1406d33f0(pContainer, functor);
    }
  }
}

class BGSAIOperationsMeter {
public:
  bool CheckPermissionForEnumRefs();
};
extern void FUN_1406a2e40(BGSAIOperationsMeter *self);
extern BGSAIOperationsMeter *DAT_145a01710;
extern unsigned int DAT_145aa4258;
extern float DAT_145b5b6d0;

namespace BSRandom {
float Float(float aMin, float aMax);
}

class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};
class BGSProcedureFindExecState : public IProcedureTreeExecState {
public:
  IAIWorldLocation *pLocation;
  float fSearchTimer;
  bool bSearchNow;
};

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
    void *pPackage;
    BGSPackageDataList *pPackageDataList;
    char pad18[0x14];
    int iProcessLevel;
    char pad30[2];
    bool bFoundTarget;
  } *pData;
  IProcedureTreeExecState *pExecState;
  void SetNodeFailed();
  void SetNodeSucceeded();
  Actor *GetActor() const { return pData->pActor; }
};

struct FindFilterData {
  Actor *pActor;
  PackageTarget *pTarget;
  BGSPackageDataObjectList *pList;
  bool bSearchContainers;
  bool bOwnedOnly;
  IAIWorldLocation *pLocation;
};

extern IPackageData *FUN_1406c09e0(const void *self, unsigned int aiIndex, BGSPackageDataList &aPackageDataList);

class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    IPackageData *GetParam(unsigned int aiIndex, BGSPackageDataList &aPackageDataList) const {
      return FUN_1406c09e0(this, aiIndex, aPackageDataList);
    }
  };
  virtual ~BGSProcedureBase();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void Setup(BGSProcessContext &arContext) const;
  ParameterArray Params;
};

class BGSProcedureFind : public BGSProcedureBase {
public:
  static bool EvaluateReferenceforFind(TESObjectREFR *apCandidateRef, __int64 aiFilterData);
  virtual void Process(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d1c60
void BGSProcedureFind::Process(BGSProcessContext &arContext) const {
  BGSProcedureFindExecState *pExecState = static_cast<BGSProcedureFindExecState *>(arContext.pExecState);
  if (DAT_145aa4258 && !pExecState->bSearchNow)
    return;
  Actor *pActor = arContext.GetActor();
  if (!pExecState->pLocation || !pExecState->pLocation->IsValid())
    Setup(arContext);
  if (pExecState->pLocation && pExecState->pLocation->IsValid()) {
    BGSPackageDataTargetSelector *pTargetData =
        static_cast<BGSPackageDataTargetSelector *>(Params.GetParam(1, *arContext.pData->pPackageDataList));
    BGSPackageDataObjectList *pList =
        static_cast<BGSPackageDataObjectList *>(Params.GetParam(2, *arContext.pData->pPackageDataList));
    BGSPackageDataBool *pInventoryData =
        static_cast<BGSPackageDataBool *>(Params.GetParam(3, *arContext.pData->pPackageDataList));
    bool bSearchInventory = pInventoryData ? pInventoryData->GetValue() : true;
    BGSPackageDataBool *pRandomizeData =
        static_cast<BGSPackageDataBool *>(Params.GetParam(4, *arContext.pData->pPackageDataList));
    bool bRandomize = pRandomizeData ? pRandomizeData->GetValue() : false;
    bool bStartTimer = false;
    BGSPackageDataBool *pOwnedData =
        static_cast<BGSPackageDataBool *>(Params.GetParam(5, *arContext.pData->pPackageDataList));
    bool bOwnedOnly = pOwnedData ? pOwnedData->GetValue() : false;
    if (pExecState->fSearchTimer > 0.0f)
      pExecState->fSearchTimer -= DAT_145b5b6d0;
    if (pTargetData && pList) {
      pList->Clear();
      PackageTarget *pTarget = pTargetData->pTarget;
      PACK_TARG_TYPE eTargType = pTarget->GetTargType();
      switch (eTargType) {
      case PACK_TARG_REF:
      case PACK_TARG_LINKED_REF:
      case PACK_TARG_REF_ALIAS:
      case PACK_TARG_UNKNOWN: {
        AITargetContext targetContext(arContext.pData->pActor, arContext.pData->pPackage);
        NiPointer<TESObjectREFR> spref = pTarget->GetRef(targetContext).get();
        if (spref) {
          FindFilterData evalContext = {pActor, pTarget, pList, false, bOwnedOnly, pExecState->pLocation};
          EvaluateReferenceforFind(spref, reinterpret_cast<__int64>(&evalContext));
        }
        bSearchInventory = false;
        break;
      }
      case PACK_TARG_SELF: {
        ObjectListItem tempItem;
        tempItem.hRef = pActor->GetHandle();
        tempItem.pObject = 0;
        tempItem.uiAcquireType = 0;
        tempItem.fDistance = 0.0f;
        pList->SortedInsert(tempItem);
        break;
      }
      case PACK_TARG_OBJECT:
      case PACK_TARG_OBJ_TYPE:
      case PACK_TARG_KEYWORD: {
        bool bSearchContainers = true;
        if (eTargType == PACK_TARG_OBJ_TYPE && pTarget) {
          switch (pTarget->GetTargObjectType()) {
          case 0:
          case 2:
          case 3:
          case 6:
          case 7:
          case 8:
          case 9:
          case 11:
          case 12:
          case 13:
          case 14:
          case 15:
          case 16:
          case 17:
          case 19:
          case 20:
          case 29:
            break;
          default:
            bSearchContainers = false;
            break;
          }
        }
        FindFilterData evalContext = {pActor, pTarget, pList, bSearchContainers, bOwnedOnly, pExecState->pLocation};
        bStartTimer = arContext.pData->iProcessLevel <= 1;
        if (!pExecState->bSearchNow) {
          if (!bStartTimer || !(pExecState->fSearchTimer <= 0.0f) || !DAT_145a01710->CheckPermissionForEnumRefs()) {
            bStartTimer = false;
            break;
          }
        }
        FUN_1406a2e40(DAT_145a01710);
        IAIWorldLocation *pLocation = pExecState->pLocation;
        if (pLocation) {
          TESObjectCELL *pCell = pLocation->GetCell();
          const NiPoint3 &rCenter = pLocation->GetPosition();
          float fRadius = pLocation->GetRadius();
          if (pCell && pCell->IsInterior()) {
            pCell->EnumReferencesCloseToPoint(rCenter, fRadius, rCenter, fRadius, &EvaluateReferenceforFind,
                                              reinterpret_cast<__int64>(&evalContext));
          } else {
            TESWorldSpace *pWorldSpace = pLocation->GetWorldSpace();
            if (pWorldSpace)
              pWorldSpace->EnumReferencesCloseToPoint(rCenter, fRadius, rCenter, fRadius, &EvaluateReferenceforFind,
                                                      reinterpret_cast<__int64>(&evalContext));
          }
        } else {
          arContext.SetNodeFailed();
        }
        break;
      }
      }
      if (bSearchInventory) {
        ValidateAndAddToObjectListFunctor addFirstValidObjectToList = {pActor, pActor, pTarget, pList, true};
        ForEachInventoryItem(pActor, addFirstValidObjectToList);
      }
      if (!pList->IsEmpty()) {
        if (bRandomize)
          pList->Randomize();
        arContext.SetNodeSucceeded();
        if (pExecState->bSearchNow)
          arContext.pData->bFoundTarget = true;
      } else if (bStartTimer && pExecState->fSearchTimer <= 0.0f) {
        pExecState->fSearchTimer = BSRandom::Float(3.0f, 5.0f);
      }
    } else {
      arContext.SetNodeFailed();
    }
  }
  pExecState->bSearchNow = false;
}
}   // namespace f4m_1406d1c60
