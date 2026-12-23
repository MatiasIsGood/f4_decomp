// src/f4staging/f4blk_1403e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x1403eb950
namespace f4m_1403eb950 {
class TESObjectCELL;
class TESActorBase;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};
class ExtraDataList;
class TESObjectREFR;
class ProcessLists {
public:
  void ReferDestructorNullOut(TESObjectREFR*);
  void NullOutTargetRef(TESObjectREFR*, bool);
  void NullOutActorInCrimeList(TESObjectREFR*);
  void RemoveReferenceMuzzleFlash(TESObjectREFR*);
};
class NavMeshObstacleManager {
public:
  void RemoveObstacleForReference(TESObjectREFR*);
  void OnDoorRemove(TESObjectREFR*);
};
class PlayerCharacter { public: void RemoveAllActionsForObject(TESObjectREFR*); };
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
struct REF_ACTIVATE_DATA { Handle hRef; float fDelay; };
typedef BSSimpleList<REF_ACTIVATE_DATA*> ActivateList;
class ExtraDataList {
public:
  ActivateList* GetActivateParentList() const;
  ActivateList* GetActivateRefChildren();
  void CleanUpLinkedRefs(TESObjectREFR*, bool);
  void RemoveActivateRefChild(TESObjectREFR*);
  void RemoveActivateParent(TESObjectREFR*);
  TESActorBase* GetLevCreaOriginalBase() const;
  TESObjectCELL* GetPersistentCell() const;
  void SetPersistentCell(TESObjectCELL*);
};
class BSDoorHavokController { public: static void ReleaseDoor(TESObjectREFR*); };
class Script { public: static void RemoveDelayedScriptActionReference(TESObjectREFR*); };
class BGSDestructibleObjectForm { public: static void RemoveDestructibleObject(TESObjectREFR*); };
class RefrInteraction { public: static void ClearAllInteractions(TESObjectREFR&); };
extern NavMeshObstacleManager* DAT_1458d0af8;
extern ProcessLists* DAT_1458cee98;
extern PlayerCharacter* DAT_145aa4388;
class TESDataHandler {
public:
  char handlerState[0x100d];
  bool bClearingData;
  bool IsFormIDCreated(unsigned);
};
class TESObjectCELL {
public:
  void ClearPortalGraph();
};
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *, bool);
};
extern TESDataHandler *DAT_1458cf080;
extern TES *DAT_145aa4288;
extern __declspec(thread) unsigned DAT_146a8c8bc;
extern __declspec(thread) bool DAT_146a8c6f8;
class NiAVObject;
struct OBJ_REFR {
  float Angle[4], Location[4];
  TESBoundObject *pObjectReference;
  unsigned char alignment[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceBases[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  void *pLoadedData, *pInventoryList;
  ExtraDataList *spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;
  bool Flag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  struct Methods {
    void *formAndReferenceMethods[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
    void *modelMethods[3];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *inventoryMethods[27];
    void (*DestroyInventoryList)(TESObjectREFR *);
  };
  Methods *methods() const { return *reinterpret_cast<Methods *const *>(this); }
  bool IsLeveledCreature() const;
  void RemoveLight(bool);
protected:
  void UpdateDynamicNavmesh(bool);
  void FreeLoadedData();
public:
  virtual void SetDelete(bool);
  virtual void Predestroy();
};
static inline bool IsReverting() { return ((DAT_146a8c8bc >> 2) & 1) != 0; }
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }

};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;


// src: PC_PDB_2019 0x1403eb950
void TESObjectREFR::Predestroy() {
  if (bPredestroyed) return;
  if (!Flag(14)) {
    BSDoorHavokController::ReleaseDoor(this);
    if (DAT_1458cf080 && !DAT_1458cf080->bClearingData) {
      Script::RemoveDelayedScriptActionReference(this);
      if ((iFormFlags & 0x40000) && cFormType != 0x41) {
        DAT_1458cee98->ReferDestructorNullOut(this);
        DAT_145aa4388->RemoveAllActionsForObject(this);
        DAT_1458cee98->NullOutTargetRef(this, true);
        DAT_1458cee98->NullOutActorInCrimeList(this);
        DAT_1458cee98->RemoveReferenceMuzzleFlash(this);
      }
    }
    if (Flag(24)) BGSDestructibleObjectForm::RemoveDestructibleObject(this);
  }
  if (Flag(3)) {
    spExtraList->CleanUpLinkedRefs(this, true);
    ActivateList* parent = spExtraList->GetActivateParentList();
    while (parent && (parent->m_pkNext || parent->m_item)) {
      RefPointer spref;
      RefManager::GetSmartPointer(parent->m_item->hRef, spref);
      if (spref.ptr) spref.ptr->spExtraList->RemoveActivateRefChild(this);
      parent = parent->m_pkNext;
    }
    ActivateList* child = spExtraList->GetActivateRefChildren();
    while (child && (child->m_pkNext || child->m_item)) {
      RefPointer spref;
      RefManager::GetSmartPointer(child->m_item->hRef, spref);
      if (spref.ptr) spref.ptr->spExtraList->RemoveActivateParent(this);
      child = child->m_pkNext;
    }
  }
  RefrInteraction::ClearAllInteractions(*this);
  TESObjectREFR::SetDelete(true);
  if (data.pObjectReference && DAT_1458cf080 &&
      DAT_1458cf080->IsFormIDCreated(data.pObjectReference->iFormID) && IsLeveledCreature()) {
    delete data.pObjectReference;
    data.pObjectReference = spExtraList->GetLevCreaOriginalBase();
  }
  if (DAT_1458cf080 && DAT_146a8c6f8 && methods()->Get3D(this)) {
    unsigned id = data.pObjectReference->iFormID;
    if ((id == 0x15 || id == 0x1f || id == 0x20) && DAT_145aa4288->IsCellLoaded(pParentCell, false))
      pParentCell->ClearPortalGraph();
  }
  if (!IsReverting()) RemoveLight(false);
  TESObjectCELL* persistentCell = spExtraList->GetPersistentCell();
  if (persistentCell) spExtraList->SetPersistentCell(persistentCell);
  methods()->Set3D(this, 0, true);
  methods()->DestroyInventoryList(this);
  if (DAT_1458d0af8 && data.pObjectReference) {
    if (GetObstacle()) DAT_1458d0af8->RemoveObstacleForReference(this);
    if (data.pObjectReference->cFormType == 0x20) DAT_1458d0af8->OnDoorRemove(this);
  }
  UpdateDynamicNavmesh(false);
  data.pObjectReference = 0;
  pParentCell = 0;
  FreeLoadedData();
  bPredestroyed = true;
}
}   // namespace f4m_1403eb950
