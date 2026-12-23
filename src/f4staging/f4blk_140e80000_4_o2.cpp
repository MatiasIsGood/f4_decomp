// src/f4staging/f4blk_140e80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e84950
namespace f4m_140e84950 {
struct MiddleHighProcessData;
namespace PendingHeadTrackQueue {
void RemovePending(MiddleHighProcessData *) throw();
}
namespace MiddleHighUtil {
void ClearAnimationInfo(MiddleHighProcessData &) throw();
void ClearPerks(MiddleHighProcessData &) throw();
} // namespace MiddleHighUtil
class TESObjectREFR;
class IOManager;
class IOTask;
static inline void FreeStorage(void *) throw();
class HitData {
public:
  static void operator delete(void *ptr) throw() { FreeStorage(ptr); }

public:
  ~HitData() throw();
};
extern void FUN_140df5190(void *, void *) throw();
extern void FUN_140df5330(void *, void *) throw();
extern void FUN_1400b4b70(void *, void *, void *) throw();
extern void FUN_1400aa8e0(void *) throw();
extern void FUN_141b0f450(char *, unsigned *) throw();
extern void FUN_141b0f2e0(void *, void *, bool) throw();
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern IOManager *DAT_145fff088;
extern void FUN_141ca3420(IOManager *, IOTask *, void *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *) throw();
extern void FUN_141b11be0(void *) throw();
extern void FUN_1400d2ec0(void *) throw();
extern void FUN_140e8bbf0(void *) throw();
extern void FUN_140e8bb80(void *) throw();
extern void FUN_140c6afb0(void *, void *) throw();
extern void FUN_140c72320(void *) throw();
extern void FUN_140e8bd00(void *) throw();
static inline void FreeStorage(void *p) throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(DAT_1438cc980, p, false);
}
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  long count;
  void Release() throw() {
    unsigned newRefCount = _InterlockedDecrement(&count);
    if (newRefCount == 0)
      DeleteThis();
  }
};
struct IntrusiveObject {
  virtual ~IntrusiveObject();
  long count;
  long DecRef() { return _InterlockedDecrement(&count); }
};
class IOTask {
public:
  virtual ~IOTask();
  char taskState[0x28];
  long count;
  long DecRef() { return _InterlockedDecrement(&count); }
};
template <class T> struct OwnedPtr {
  T *ptr;
  void clear() throw() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      old->Release();
    }
  }
  ~OwnedPtr() throw() {
    if (ptr)
      ptr->Release();
  }
};
template <class T> struct CountedPtr {
  T *ptr;
  ~CountedPtr() throw() {
    T *p = ptr;
    if (p && p->DecRef() == 0)
      delete p;
  }
};
struct EventSinkOwner {
  char body[0x150];
  char moveFinished[0x10];
  char stateChanged[8];
};
class bhkCharacterController : public NiObject {
public:
  char characterState[0x30 - 0x10];
  char moveFinishSource[0xb0];
  char stateChangeSource[0x300];
  EventSinkOwner *owner;
  void ReleaseCachedCollisionObjects() throw();
};
class ActorPackage {
public:
  void *lock;
  void *package;
  char state[0x20];
  void NullOut() throw();
  ~ActorPackage() throw();
};
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Clear() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  ~HeapArray() throw() {
    Clear();
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
struct SmallAllocator {
  unsigned capacity;
  union {
    char local[16];
    void *heap;
  };
  void *GetData() {
    return capacity & 0x80000000u ? static_cast<void *>(local) : heap;
  }
};
struct GraphIDs : SmallAllocator, BSTArrayBase {
  ~GraphIDs() throw() {
    if (GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct ChairList : BSSimpleList<TESObjectREFR *> {
  __forceinline void Clear() throw() {
    while (m_pkNext) {
      BSSimpleList<TESObjectREFR *> *next = m_pkNext->m_pkNext;
      m_pkNext->m_pkNext = 0;
      BSSimpleList<TESObjectREFR *> *node = m_pkNext;
      if (node) {
        FUN_1400b4b70(node, 0, 0);
        FreeStorage(node);
      }
      m_pkNext = next;
    }
    m_item = 0;
  }
  __forceinline ~ChairList() throw() {
    while (m_pkNext) {
      BSSimpleList<TESObjectREFR *> *next = m_pkNext->m_pkNext;
      m_pkNext->m_pkNext = 0;
      BSSimpleList<TESObjectREFR *> *node = m_pkNext;
      if (node) {
        FUN_1400aa8e0(node);
        FreeStorage(node);
      }
      m_pkNext = next;
    }
    m_item = 0;
  }
};
struct DeferredHideLimb {
  static void operator delete(void *ptr) throw() { FreeStorage(ptr); }
  void *limb;
  OwnedPtr<NiObject> node, object;
  DeferredHideLimb *next;
};
struct QueuedItem {
  static void operator delete(void *ptr) throw() { FreeStorage(ptr); }
  QueuedItem *next;
  char state[0x28];
  CountedPtr<IOTask> task;
};
struct ActiveEffectList {
  char data[0x20];
  ~ActiveEffectList() throw() {
    FUN_140c6afb0(this, 0);
    FUN_140c72320(this);
  }
};
struct EquippedArray {
  char data[24];
  ~EquippedArray() throw() { FUN_140e8bbf0(this); }
};
struct IdleRootArray {
  char data[24];
  ~IdleRootArray() throw() { FUN_140e8bb80(this); }
};
struct GraphHandleArray {
  char data[24];
  ~GraphHandleArray() throw() { FUN_1400d2ec0(this); }
};
struct ItemArray {
  char data[24];
  ~ItemArray() throw();
};
struct InventoryEvents {
  char data[0x58];
  ~InventoryEvents() throw() { FUN_140e8bd00(this); }
};
struct MiddleHighProcessData {
  InventoryEvents InventoryEventSource;
  OwnedPtr<NiObject> spPoseBound;
  ActorPackage RunOncePackage;
  HeapArray DeadDetectList;
  ChairList RefListChairBed;
  char motion[0x100 - 0xb8];
  CountedPtr<IntrusiveObject> spAnimResponse;
  HeapArray CommandedActorsA;
  char nodes[0x210 - 0x120];
  void *pFaceNodeSkinned;
  OwnedPtr<NiObject> pLightingProperty;
  QueuedItem *pListItemstoEquipUnequip;
  HitData *pLastHitData;
  DeferredHideLimb *pHeadDeferredHideLimb;
  ActiveEffectList ActiveEffects;
  CountedPtr<IntrusiveObject> spAnimationGraphManager;
  void *pAnimationVariableCache;
  IdleRootArray SubGraphIdleManagerRootA;
  BSSpinLock EquippedItemsLock;
  EquippedArray EquippedItems;
  HeapArray ClothExtraDataCacheA;
  GraphHandleArray SubGraphHandleA;
  GraphIDs CurrentDefaultSubGraphID, RequestedDefaultSubGraphID,
      CurrentWeaponSubGraphID, RequestedWeaponSubGraphID;
  CountedPtr<IntrusiveObject> spStanceData;
  ItemArray NodeLocationArray;
  char animation[0x3c8 - 0x370];
  void *pFaceAnimationData;
  char equipment[16];
  OwnedPtr<bhkCharacterController> spCharController;
  CountedPtr<IntrusiveObject> spPenetrationDetectUtil;
  CountedPtr<IOTask> spBodyPartPreload;
  ~MiddleHighProcessData() throw();
};
// src: PC_PDB_2019 0x140e84950
MiddleHighProcessData::~MiddleHighProcessData() throw() {
  CommandedActorsA.Clear();
  PendingHeadTrackQueue::RemovePending(this);
  if (spCharController.ptr) {
    spCharController.ptr->ReleaseCachedCollisionObjects();
    EventSinkOwner *owner = spCharController.ptr->owner;
    if (owner) {
      FUN_140df5190(spCharController.ptr->moveFinishSource,
                    owner->moveFinished);
      FUN_140df5330(spCharController.ptr->stateChangeSource,
                    owner->stateChanged);
    }
  }
  spCharController.clear();
  if (RunOncePackage.package)
    RunOncePackage.NullOut();
  DeadDetectList.Clear();
  pLightingProperty.clear();
  RefListChairBed.Clear();
  for (DeferredHideLimb *limb = pHeadDeferredHideLimb; limb;) {
    DeferredHideLimb *old = limb;
    limb = limb->next;
    delete old;
  }
  delete pLastHitData;
  pFaceNodeSkinned = 0;
  pFaceAnimationData = 0;
  MiddleHighUtil::ClearAnimationInfo(*this);
  MiddleHighUtil::ClearPerks(*this);
  while (QueuedItem *item = pListItemstoEquipUnequip) {
    if (item->task.ptr)
      FUN_141ca3420(DAT_145fff088, item->task.ptr, 0);
    pListItemstoEquipUnequip = item->next;
    delete item;
  }
}
}   // namespace f4m_140e84950

// @f4 0x140e84f30
namespace f4m_140e84f30 {
void FUN_141b11be0(void* array);

struct ArrayField_140e84f30 {
    uint32_t flags;      
    uint32_t unk04;      
    void* data;          
    uint32_t unk10;      
    uint32_t unk14;      
    uint32_t size;       
    uint32_t unk1c;      
};

struct Container_140e84f30 {
    uint8_t unk000[0x2d0];          
    ArrayField_140e84f30 field0;    
    ArrayField_140e84f30 field1;    
    ArrayField_140e84f30 field2;    
    ArrayField_140e84f30 field3;    
};

static inline void ClearArray_140e84f30(ArrayField_140e84f30* field)
{
    void* data;
    if (field->flags & 0x80000000)
        data = (void*)((uint8_t*)field + 8);
    else
        data = field->data;

    if (data != 0) {
        FUN_141b11be0(field);
        field->size = 0;
    }
}

void FUN_140e84f30(Container_140e84f30* container)
{
    ClearArray_140e84f30(&container->field0);
    ClearArray_140e84f30(&container->field1);
    ClearArray_140e84f30(&container->field2);
    ClearArray_140e84f30(&container->field3);
}
}   // namespace f4m_140e84f30
