// src/f4staging/f4blk_1409d0000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1409d1200
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409d1200 {
#define BSTARRAY_SPECIAL_MEMBERS

// <lambda_6da538b705a8d3c27e2963d7bcbb7bc2>::operator() (Game/AI/PowerArmor.cpp):
// unequips one worn armor piece and moves it into the power armor furniture.

class TESBoundObject : public TESForm {};      // first base of TESObjectARMO
class TESObjectARMO : public TESBoundObject {};
class BGSEquipSlot;
class NiPoint3;
class TESObjectREFR;
class Actor;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long iRefCount;   // 0x08
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);   // 0x1402f7b50

    TESForm* pObject;                    // 0x00
    TBO_InstanceData* spInstanceData;    // 0x08
};

class ActorEquipManager {
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber,
        const BGSEquipSlot* apSlot, unsigned int auiStackID, bool abQueueEquip, bool abForceEquip,
        bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* DAT_1459d75c8;   // ActorEquipManager::pinstanceS

class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() { uiAllocSize = 0; uiUsingInternalBuffer = 1; }
    void Deallocate();   // 0x141b11be0

    unsigned int uiAllocSize : 31;            // 0x00
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalBuffer[8];
        void* pExternalBuffer;
    } Buffer;                                 // 0x08
    unsigned char Extra[8];                   // 0x10
};

// BSTSmallArray<unsigned int, 1>: the allocator at 0x00, the element count at 0x18
struct StackIDArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
    ~StackIDArray()
    {
        if (uiUsingInternalBuffer || Buffer.pExternalBuffer) {
            Deallocate();
            size = 0;
        }
    }
};

enum ITEM_REMOVE_REASON {
    IRR_NONE = 0,
    IRR_STORE_IN_CONTAINER = 4
};

struct RemoveItemData {
    StackIDArray StackDataA;            // 0x00
    TESBoundObject* pObject;            // 0x20
    int iNumber;                        // 0x28
    ITEM_REMOVE_REASON eReason;         // 0x2C
    TESObjectREFR* pOtherContainer;     // 0x30
    const NiPoint3* pDropLoc;           // 0x38
    const NiPoint3* pRotate;            // 0x40
};

struct ObjectRefHandle {
    unsigned int iBits;
};

class Actor {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);   // vtable +0x368
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

struct ArmorStackPair {
    TESObjectARMO* pArmor;        // 0x00
    unsigned int uiStackID;       // 0x08
};

struct PowerArmorUnequipLambda {
    Actor* pActor;                    // 0x00 (captured Actor)
    TESObjectREFR** ppFurniture;      // 0x08 (captured by reference)

    BSContainer::ForEachResult FUN_1409d1200(const ArmorStackPair& arArmorStackPair) const;
};

// src: PC_PDB_2019 0x1409d1200
BSContainer::ForEachResult PowerArmorUnequipLambda::FUN_1409d1200(const ArmorStackPair& arArmorStackPair) const
{
    BGSObjectInstance object(arArmorStackPair.pArmor, 0);

    DAT_1459d75c8->UnequipObject(pActor, object, 1, 0, 0xFFFFFFFF, false, true, false, false, 0);

    TBO_InstanceData* pInstanceData = object.spInstanceData;
    if (pInstanceData && _InterlockedDecrement(&pInstanceData->iRefCount) == 0) {
        delete pInstanceData;
    }

    ITEM_REMOVE_REASON eReason = *ppFurniture ? IRR_STORE_IN_CONTAINER : IRR_NONE;
    unsigned int uiStackID = arArmorStackPair.uiStackID;
    TESBoundObject* pArmor = arArmorStackPair.pArmor;

    RemoveItemData data;
    data.pObject = pArmor;
    data.pOtherContainer = 0;
    data.pDropLoc = 0;
    data.iNumber = 1;
    data.eReason = eReason;
    data.pRotate = 0;

    if (uiStackID != 0xFFFFFFFF) {
        const BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(reinterpret_cast<BSTSmallArrayHeapAllocator<16>*>(static_cast<BSTSmallArrayHeapAllocatorCore*>(&data.StackDataA)));
        unsigned int uiIndex = data.StackDataA.AddUninitialized(allocator, data.StackDataA.uiAllocSize, 4);
        if (uiIndex != 0xFFFFFFFF) {
            void* pBuffer = data.StackDataA.uiUsingInternalBuffer ? (void*)&data.StackDataA.Buffer
                                                                             : data.StackDataA.Buffer.pExternalBuffer;
            unsigned int* pSlot = (unsigned int*)pBuffer + uiIndex;
            if (pSlot) {
                *pSlot = uiStackID;
            }
        }
    }

    data.pOtherContainer = *ppFurniture;
    pActor->RemoveItem(data);

    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_1409d1200
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409d1bc0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409d1bc0 {
#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject : public TESForm {};
class TESObjectARMO : public TESBoundObject {};
class TESObjectREFR;
class Actor;
class TESContainer;
class AIProcess;
class PlayerCharacter {
public:
  struct ScopedInventoryChangeMessageContext {
    bool state[2];
    ScopedInventoryChangeMessageContext(bool, bool);
    ~ScopedInventoryChangeMessageContext();
  };
};
class BSReadWriteLock {
public:
  unsigned state[2];
  void LockForWrite();
  void UnlockWrite();
  void LockForRead();
  void UnlockRead();
};
template <class L> struct WritePolicy {
  static void Lock(L &lock) { lock.LockForWrite(); }
  static void Unlock(L &lock) { lock.UnlockWrite(); }
};
template <class L> struct ReadPolicy {
  static void Lock(L &lock) { lock.LockForRead(); }
  static void Unlock(L &lock) { lock.UnlockRead(); }
};
class BaseExtraList {
public:
  void *entries[3];
  bool RemoveExtra(unsigned char);
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void Remove(unsigned char type) {
    BSAutoLock<BSReadWriteLock, WritePolicy> guard(ExtraRWLock);
    ExtraData.RemoveExtra(type);
  }
};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  static BGSInventoryItem &GetScratchItem();
  ~BGSInventoryItem();
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    unsigned *heap;
    unsigned buffer[4];
  };
  BSTSmallArrayHeapAllocatorCore() {
    capacity = 0;
    local = 1;
  }
  void Deallocate();
};
struct StackIndices : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  ~StackIndices() {
    if (local || heap) {
      Deallocate();
      size = 0;
    }
  }
};
struct RemoveItemData {
  StackIndices stacks;
  TESBoundObject *object;
  int count, reason;
  TESObjectREFR *otherContainer;
  void *dropLocation, *rotation;
  RemoveItemData(TESBoundObject *obj)
      : object(obj), count(1), reason(0), otherContainer(0), dropLocation(0),
        rotation(0) {}
};
struct InventoryList {
  char eventSource[0x58];
  char data[0x20];
  BSReadWriteLock lock;
};
class TESObjectREFR : public TESForm {
public:
  struct Methods {
    void *prior[109];
    void (*RemoveItem)(TESObjectREFR *, unsigned *, RemoveItemData *);
    void *inventory[4];
    void (*SetEquipStateLocked)(TESObjectREFR *, TESBoundObject *, bool);
  };
  Methods *methods() { return *reinterpret_cast<Methods **>(this); }
  char referenceComponents[0xf8 - 0x20];
  InventoryList *inventoryList;
  ExtraDataList *extraList;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
enum PROCESS_TYPE { PROCESS_NONE = 4 };
struct Items : BSTArrayHeapAllocator, BSTArrayBase {
  Items() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, 6, sizeof(BGSInventoryItem));
  }
  ~Items() {
    if (BGSInventoryItem *entry = static_cast<BGSInventoryItem *>(data)) {
      if (size) {
        size_t count = size;
        do {
          entry->~BGSInventoryItem();
          ++entry;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    BGSInventoryItem *current;
    explicit Iterator(BGSInventoryItem *p) : current(p) {}
    Iterator &operator++() {
      ++current;
      return *this;
    }
    BGSInventoryItem &operator*() const { return *current; }
    bool operator!=(const Iterator &rhs) const {
      return current != rhs.current;
    }
  };
  Iterator begin() const {
    BGSInventoryItem *first = static_cast<BGSInventoryItem *>(data);
    if (!size)
      first = 0;
    return Iterator(first);
  }
  Iterator end() const {
    BGSInventoryItem *last;
    if (!size)
      last = 0;
    else
      last = static_cast<BGSInventoryItem *>(data) + size;
    return Iterator(last);
  }
};
struct CollectItems {
  Items &items;
};
struct CollectContainer {
  BGSInventoryItem &scratch;
  CollectItems &collect;
};
extern void FUN_1409d8a20(void *, CollectItems &);
extern void FUN_1409d9360(TESContainer *, CollectContainer &);
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instance;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instance;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class ActorEquipManager;
class BGSEquipSlot;
class TESRace;
class TaskQueueInterface;
extern int FUN_140db8920(Actor const *self);
extern class TESContainer *FUN_1404011f0(TESObjectREFR const *self);
extern class TESObjectARMO *FUN_1409cb3f0(class Actor &arForActor,
                                          bool abIgnoreInArmor);
extern void FUN_1409d0f70(class TESObjectREFR *apArmorFurniture,
                          class Actor &arWearer,
                          class TESObjectARMO &arPowerArmorObject);
extern void FUN_140d5e930(TaskQueueInterface *self,
                          class TESObjectREFR *apFurniture,
                          bool abForceFurnitureUpdate,
                          class BGSInventoryItem *apTempItemToAdd,
                          bool abHideCore, bool abRevealFurniture);
extern bool FUN_140e1c0b0(ActorEquipManager *self, class Actor *apActor,
                          class BGSObjectInstance const &arObject,
                          unsigned int auiNumber,
                          class BGSEquipSlot const *apSlot,
                          unsigned int auiStackID, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                          class BGSEquipSlot const *apSlotBeingReplaced);
extern void FUN_140099c30(ExtraDataList *self, class TESRace *pRace);
extern void FUN_140d8e400(Actor *self);
extern void FUN_140e74920(AIProcess *self, int aeFlag);
extern void FUN_1409d1aa0(class Actor &arWearer,
                          class TESObjectREFR &arFurniture);
extern void FUN_140099cc0(ExtraDataList *self, char acNewState);
extern TaskQueueInterface *DAT_145ac64f0;
extern ActorEquipManager *DAT_1459d75c8;
namespace PowerArmor {
// src: PC_PDB_2019 0x1409d1bc0
void DoActorToFurnitureSwap(Actor &arWearer, TESObjectREFR &arFurniture,
                            PROCESS_TYPE aProcessTypeOverride) {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(
      true, false);
  int process = aProcessTypeOverride == PROCESS_NONE ? FUN_140db8920(&arWearer)
                                                     : aProcessTypeOverride;
  arFurniture.extraList->Remove(0x35);
  arWearer.extraList->Remove(0xd4);
  Items aItemsToRemove;
  CollectItems collect = {aItemsToRemove};
  if (InventoryList *list = arFurniture.inventoryList) {
    BSAutoLock<BSReadWriteLock, ReadPolicy> guard(list->lock);
    FUN_1409d8a20(list->data, collect);

  } else if (TESContainer *container = FUN_1404011f0(&arFurniture)) {
    CollectContainer fromContainer = {BGSInventoryItem::GetScratchItem(),
                                      collect};
    FUN_1409d9360(container, fromContainer);
  }
  for (auto &item : aItemsToRemove) {
    RemoveItemData data(item.pObject);
    unsigned handle;
    arFurniture.methods()->RemoveItem(&arFurniture, &handle, &data);
  }
  if (TESObjectARMO *armor = FUN_1409cb3f0(arWearer, false)) {
    FUN_1409d0f70(&arFurniture, arWearer, *armor);
    if (process < 2)
      FUN_140d5e930(DAT_145ac64f0, &arFurniture, false, 0, false, true);
    arWearer.methods()->SetEquipStateLocked(&arWearer, armor, false);
    {
      BGSObjectInstance instance(armor, 0);
      FUN_140e1c0b0(DAT_1459d75c8, &arWearer, instance, 1, 0, ~0u, false, true,
                    false, false, 0);
    }
    RemoveItemData data(armor);
    unsigned handle;
    arWearer.methods()->RemoveItem(&arWearer, &handle, &data);
  }
  FUN_140099c30(arWearer.extraList, 0);
  FUN_140d8e400(&arWearer);
  if (process < 2) {
    FUN_140e74920(arWearer.pCurrentProcess, 0x520);
  }
  FUN_1409d1aa0(arWearer, arFurniture);
  FUN_140099cc0(arWearer.extraList, 5);
}
} // namespace PowerArmor
}   // namespace f4m_1409d1bc0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
