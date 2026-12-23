// src/f4staging/f4blk_140a90000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a92350
namespace f4m_140a92350 {
class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class TESBoundObject {};
class TESFurniture : public TESBoundObject {
public:
    enum WorkbenchType : unsigned char { kPowerArmor = 8 };
    bool IsWorkbench(const class TESObjectREFR* reference) const;

    unsigned char furnitureData[0x178];
    WorkbenchType workbenchType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    int GetInventoryCount(bool includeEquipped, bool includeQuestObjects) const;
    bool IsFurniture() const;
    bool IsActivationBlocked() const;
    void DisableInputForPlayer(const char* origin, unsigned int flags);

    TESBoundObject* GetObjectReference() const { return baseObject; }
    unsigned char referenceData[0xb0];
    TESBoundObject* baseObject;
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
    bool ActivatePickRef();
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
};

template <class T>
struct NiPointer {
    ~NiPointer() {
        if (ptr)
            ptr->DecRef();
    }

    operator bool() const { return ptr != nullptr; }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    T* get() const { return ptr; }

    T* ptr;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& reference);
extern PlayerCharacter* DAT_145aa4388;

class BGSSoundDescriptorForm;
struct Cached140c8e910;
Cached140c8e910* GetCached140c8e910();
namespace UIUtils {
void PlayMenuSound(const BGSSoundDescriptorForm* sound, bool playImmediately);
}

class TESObjectCELL;
class TESWorldSpace;

namespace Workshop {
struct ContextData {
    ContextData(const Actor& actor);

    float position[3];
    float rotation[3];
    unsigned int referenceHandle;
    TESObjectCELL* parentCell;
    TESWorldSpace* worldSpace;
};
void ToggleWorkshopMode(const ContextData& context, TESObjectREFR* reference);
}

namespace PowerArmor {
bool ReferenceHasBattery(TESObjectREFR& reference);
}

enum QuickContainerMode {
    kLoot,
    kInteraction,
    kPowerArmor,
    kFurniture,
    kWorkshop,
    kWorkbench,
    kSteal,
    kStealPowerArmor,
};

class HUDQuickContainerDataModel {
    void OnActivate();
    void TakeSelectedItem();
    void BeforeOpeningAnotherMenu();
    void TransferBestPowerArmorBattery(TESObjectREFR& reference);

    unsigned char modelData[0xd0];
    unsigned int containerHandle;
    unsigned char targetData[0x20];
    QuickContainerMode mode;
    unsigned char inputData[4];
    bool powerArmorQuickContainerEnabled;
};

// src: PC_PDB_2019 0x140a92350
void HUDQuickContainerDataModel::OnActivate() {
    SmartPtr_14000ac90 reference = {NULL};
    ResolveHandle_14000ac90(&containerHandle, reference);
    // The resolver returns a held reference; the smart pointer takes over that hold.
    const NiPointer<TESObjectREFR> container = {reference.ptr};
    switch (mode) {
    case kLoot:
    case kSteal:
        if (container && container->GetInventoryCount(true, false) > 0)
            TakeSelectedItem();
        else
            UIUtils::PlayMenuSound(reinterpret_cast<const BGSSoundDescriptorForm*>(GetCached140c8e910()), true);
        break;
    case kWorkshop: {
        BeforeOpeningAnotherMenu();
        const Workshop::ContextData context(*DAT_145aa4388);
        Workshop::ToggleWorkshopMode(context, container.get());
        break;
    }
    case kInteraction:
    case kFurniture:
    case kWorkbench: {
        BeforeOpeningAnotherMenu();
        if (!powerArmorQuickContainerEnabled) {
            DAT_145aa4388->ActivatePickRef();
            break;
        }
        const TESFurniture* furniture = container && container->IsFurniture()
            ? static_cast<const TESFurniture*>(container->GetObjectReference())
            : NULL;
        if (furniture && furniture->IsWorkbench(NULL) && furniture->workbenchType == TESFurniture::kPowerArmor)
            DAT_145aa4388->DisableInputForPlayer("PowerArmorQuickContainerMenu", 0x924);
        DAT_145aa4388->ActivatePickRef();
        break;
    }
    case kPowerArmor:
    case kStealPowerArmor:
        if (container && !container->IsActivationBlocked()) {
            if (!PowerArmor::ReferenceHasBattery(*container) && PowerArmor::ReferenceHasBattery(*DAT_145aa4388)) {
                TransferBestPowerArmorBattery(*container);
            } else {
                BeforeOpeningAnotherMenu();
                DAT_145aa4388->ActivatePickRef();
            }
        }
        break;
    }
}
}   // namespace f4m_140a92350

// @f4 0x140a92600
namespace f4m_140a92600 {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    void ClearValue();
    __forceinline void SetValue(const bool& a_value)
    {
        BSAutoLock<BSSpinLock> guard(DataLock);
        const bool changed = !(OptionalValue == a_value);
        if (changed & changed) {
            OptionalValue = a_value;
            BroadcastEvent();
        }
    }

    uint64_t unk00;
    BSTValueOptional<bool> OptionalValue;   // +0x08
    BSSpinLock DataLock;                    // +0x0c
};

class InputEvent {
public:
    uint8_t unk00[0x18];
    InputEvent* next;   // +0x18
};

class BSInputEventUser {
public:
    void HandleInputEvent(const InputEvent* a_event);

    uint8_t unk00[0x10];
};

struct HUDModes {
    uint8_t ValidHUDModesA[0x18];           // BSTArray<HUDModeType>
    uint32_t ePowerArmorHUDVisibilityRule;  // +0x18
    bool bCanBeVisible;                     // +0x1c
};

class QuickContainerStateEvent;
class RolloverSuppressedEvent;
class BlockPipboyOpeningEvent;

class HUDQuickContainerDataModel : public BSInputEventUser {
public:
    void ProcessInputEventQueue(const InputEvent* apQueueHead);

private:
    void UpdateRolloverSuppressed();
    void BeforeOpeningAnotherMenu();
    void ResetQuickContainerModelData();

public:

    uint8_t unk010[0x30];
    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;   // +0x40
    uint8_t unk058[0xb8];
    BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;     // +0x110
    BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;     // +0x128
    uint8_t unk140[0xf0];
    HUDModes ValidHUDModes;                                              // +0x230
    uint8_t unk250[0x2c];
    int ExcludingMenusOpenCounter;                                       // +0x27c
};

// src: PC_PDB_2019 0x140a92600
// Blocks the Pip-Boy from opening, resets the container data and clears the shown container state.
void HUDQuickContainerDataModel::BeforeOpeningAnotherMenu()
{
    BlockPipboyOpening.SetValue(true);
    ResetQuickContainerModelData();
    QuickContainerState.ClearValue();
}
}   // namespace f4m_140a92600

// @f4 0x140a926b0
namespace f4m_140a926b0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&handleAndRefCount, -1) - 1) & kRefCountMask) == 0) {
            DeleteThis();
        }
    }

private:
    enum { kRefCountMask = 0x3ff };
    volatile long handleAndRefCount;
};

class TESObjectREFR {
public:
    void RemoveTemporaryInventoryItems();
    void DecRefCount() { handleObject.DecRefCount(); }

private:
    void* formBases[4];
    BSHandleRefObject handleObject;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);

class ScopedContainerReference {
public:
    explicit ScopedContainerReference(const uint32_t& handle) {
        SmartPtr_14000ac90 result;
        result.object = nullptr;
        ResolveHandle_14000ac90(&handle, result);
        object = result.object;
    }
    ~ScopedContainerReference() { if (object) object->DecRefCount(); }
    TESObjectREFR* get() const { return object; }
    TESObjectREFR* operator->() const { return object; }

private:
    ScopedContainerReference(const ScopedContainerReference&);
    ScopedContainerReference& operator=(const ScopedContainerReference&);
    TESObjectREFR* object;
};

class BSFixedStringCS {
public:
    unsigned QLength() const;

private:
    const void* entry;
};

class HUDModeType;
namespace HUDMode {
const HUDModeType& QActivateTypeMode();
}
void FUN_140ae2030(const HUDModeType&);  // Remove the active HUD mode.

namespace UserEvents {
enum INPUT_CONTEXT_ID { kQuickContainer = 0x19, kQuickContainerAlternate = 0x1c };
}

class ControlMap {
public:
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID);
};

class UI {
public:
    void OnEnterExitItemMenu(bool);
};

class InventoryUserUIInterface {
public:
    void Reset();

private:
    void* interfaceStorage[0x80 / sizeof(void*)];
};

class InventoryItemDisplayData;
extern ControlMap* DAT_1459da210;
extern UI* DAT_1458d0898;

struct QuickContainerOpenState {
    bool open;
    unsigned char remainingState[7];
    mutable BSSpinLock lock;

    bool IsOpen() const {
        BSAutoLock<BSSpinLock> guard(lock);
        return open;
    }
};

class HUDQuickContainerDataModel {
    void ResetQuickContainerModelData();

    void* modelStorage[0xd0 / sizeof(void*)];
    uint32_t containerHandle;
    uint32_t containerDetails[5];
    BSFixedStringCS alternateActivateButton;
    unsigned char modelFlags[0x0a];
    bool removeTemporaryItems;
    unsigned char remainingFlags[5];
    QuickContainerOpenState openState;
    unsigned char eventStorage[0xa0];
    InventoryUserUIInterface inventoryInterface;
    unsigned char inventoryModelStorage[0x40];
    InventoryItemDisplayData* selectedItem;
    uint32_t selectedIndex;
    uint32_t listState;
    uint16_t updateState;
    bool hasSelection;
};

// src: PC_PDB_2019 0x140a926b0
void HUDQuickContainerDataModel::ResetQuickContainerModelData()
{
    BSAutoLock<BSSpinLock> guard(openState.lock);
    if (openState.IsOpen()) {
        if (removeTemporaryItems) {
            const ScopedContainerReference reference(containerHandle);
            if (reference.get()) {
                reference->RemoveTemporaryInventoryItems();
            }
        }
        FUN_140ae2030(HUDMode::QActivateTypeMode());
        DAT_1459da210->PopInputContext(UserEvents::kQuickContainer);
        DAT_1458d0898->OnEnterExitItemMenu(false);
        if (alternateActivateButton.QLength()) {
            DAT_1459da210->PopInputContext(UserEvents::kQuickContainerAlternate);
        }
    }
    selectedItem = nullptr;
    selectedIndex = 0;
    hasSelection = false;
    inventoryInterface.Reset();
}
}   // namespace f4m_140a926b0

// @f4 0x140a92810
namespace f4m_140a92810 {
class TESObjectREFR;
class TESForm;
class TESBoundObject;
class BGSInventoryItem;
class BGSInventoryInterface {
public:
  TESBoundObject *GetObjectA(const unsigned &) const throw();
  const BGSInventoryItem *RequestInventoryItem(const unsigned &) const throw();
  unsigned GetStealValue(const unsigned &, unsigned, TESObjectREFR *, int, bool) const throw();
};
class PlayerCharacter;
class Actor;
class BGSObjectInstance;
struct NiPoint3;
template <unsigned I, unsigned A>
class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class B>
class BSPointerHandle : public B {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &rhs) { this->bits = rhs.bits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;

struct RemoveItemData;
class TESForm {
public:
  struct Methods {
    void *formMethods[98];
    void (*HandleRemoveItemFromContainer)(TESBoundObject *, TESObjectREFR *);
    void *objectMethods[10];
    Handle *(*RemoveItem)(TESObjectREFR *, Handle *, RemoveItemData &);
    void *referenceMethods[88];
    void (*PlayPickUpSound)(PlayerCharacter *, TESBoundObject *, bool, bool);
    void *actorMethods[37];
    void (*PickUpObject)(PlayerCharacter *, TESObjectREFR *, int, bool);
  } *methods;
  char formData[0x1a - 8];
  unsigned char formType;
};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm {
public:
  BSHandleRefObject handleRefObject;
  char referenceData[0xe0 - 0x30];
  TESBoundObject *objectReference;
  TESBoundObject *GetObjectReference() const { return objectReference; }
  TESForm *GetOwner() const throw();
  Handle GetHandle() throw();
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
  struct ScopedInventoryChangeMessageContext {
    bool state[2];
    ScopedInventoryChangeMessageContext(bool, bool) throw();
    ~ScopedInventoryChangeMessageContext() throw();
  };
};
template <class T>
class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  __forceinline ~NiPointer() throw() {
    if (ptr)
      ptr->handleRefObject.DecRefCount();
  }
};
extern bool FUN_14000ac90(const Handle &, NiPointer<TESObjectREFR> &) throw();
extern PlayerCharacter *DAT_145aa4388;
extern BGSInventoryInterface *DAT_1458d4980;
extern bool FUN_140ead140(PlayerCharacter *, NiPointer<TESObjectREFR> &) throw();

template <class T, unsigned N>
class StackIndexStorage {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T *heap;
    T buffer[N];
  };
  const T *GetData() const { return local ? buffer : heap; }
};
class InventoryUserUIInterfaceEntry {
public:
  bool GetIsFeaturedItem() const throw();
  unsigned GetEntryCount() const throw();
  unsigned hInvHandle;
  StackIndexStorage<unsigned short, 4> usStackIndexA;
  BSTArrayBase indexCount;
  unsigned FirstStack() const { return usStackIndexA.GetData()[0]; }
};
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;
extern bool FUN_140af0350(TESObjectREFR &, const InventoryUserUIInterfaceEntry &, NiPointer<TESObjectREFR> &) throw();
extern void FUN_141b11be0(StackIndexStorage<unsigned, 4> *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
struct SmallStackArray : StackIndexStorage<unsigned, 4>, BSTArrayBase {
  SmallStackArray() throw() {
    capacity = 0;
    local = 1;
    FUN_141b10d00(this);
  }
  ~SmallStackArray() throw() {
    if (GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct RemoveItemData {
  SmallStackArray StackDataA;
  TESBoundObject *pObject;
  int iNumber;
  unsigned eReason;
  TESObjectREFR *pOtherContainer;
  const NiPoint3 *pDropLoc;
  const NiPoint3 *pRotate;
  RemoveItemData(TESBoundObject *obj, int n, unsigned reason, TESObjectREFR *dst) throw() : pObject(obj), iNumber(n), eReason(reason), pOtherContainer(dst), pDropLoc(0), pRotate(0) {}
};
struct DroppedStackVisitor {
  unsigned &count;
  RemoveItemData &data;
};
struct ContainerStackVisitor {
  RemoveItemData &data;
};
template <class Visitor>
struct SelectedStacks {
  const InventoryUserUIInterfaceEntry &entry;
  unsigned &itemStackID;
  unsigned &ourStackID;
  const Visitor &visitor;
};
extern void FUN_140a98ba0(const BGSInventoryItem *, const SelectedStacks<DroppedStackVisitor> &) throw();
extern void FUN_140a98af0(const BGSInventoryItem *, const SelectedStacks<ContainerStackVisitor> &) throw();
inline void VisitSelectedStacks(const BGSInventoryItem *item, const SelectedStacks<DroppedStackVisitor> &stacks) { FUN_140a98ba0(item, stacks); }
inline void VisitSelectedStacks(const BGSInventoryItem *item, const SelectedStacks<ContainerStackVisitor> &stacks) { FUN_140a98af0(item, stacks); }

template <class Visitor>
inline void ForEachEntryStack(const InventoryUserUIInterfaceEntry &entry, const Visitor &visitor) {
  const BGSInventoryItem *item = DAT_1458d4980->RequestInventoryItem(entry.hInvHandle);
  if (item) {
    unsigned itemStackID = 0, ourStackID = 0;
    SelectedStacks<Visitor> selected = {entry, itemStackID, ourStackID, visitor};
    VisitSelectedStacks(item, selected);
  }
}
extern void FUN_140e9f220(PlayerCharacter *, TESObject *, TESForm *, TESObjectREFR *, int) throw();
namespace ChestLooted {
void NotifyOfChestLooted(Handle) throw();
}
namespace ItemSteal {
void NotifyOfItemSteal(unsigned) throw();
}
extern void FUN_140d828f0(Actor *, TESObjectREFR *, BGSObjectInstance *, int, int, TESForm *, bool) throw();
extern void FUN_140a934b0(TESObjectREFR &) throw();

struct QuickContainerStateData {
  char itemData[136];
  Handle hContainerRef;
  char names[32];
  int eMode;
  bool PerkButtonEnabled, IsNewContainer, AddedDroppedItems, IsLocked, ButtonAEnabled, ButtonXEnabled, RefreshContainerSize, ContainerActivated;
};
class InventoryUserUIInterface {
public:
  char state[96];
  BSTArrayHeapAllocator StackedEntriesA;
  BSTArrayBase count;
  unsigned arrayTail;
  bool bEntriesInvalid;
  const InventoryUserUIInterfaceEntry &GetEntry(int index) const {
    if (!bEntriesInvalid && index >= 0 && static_cast<unsigned>(index) < count.size)
      return static_cast<const InventoryUserUIInterfaceEntry *>(StackedEntriesA.data)[static_cast<unsigned>(index)];
    return DAT_145a66bb0;
  }
};
class HUDQuickContainerDataModel {
  char eventState[0x48];
  QuickContainerStateData QuickContainerState;
  char eventSinks[0x1b0 - 0x100];
  InventoryUserUIInterface InvInterface;
  char modes[0x274 - 0x230];
  int SelectedItemIndex;
  int TotalItemCount;
  int ExcludingMenusOpenCounter;
  bool RefreshContainerSize, ReceivedActivatePress, NextContainerActivated;
  void TakeSelectedItem();
};
// src: PC_PDB_2019 0x140a92810
void HUDQuickContainerDataModel::TakeSelectedItem() {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
  NiPointer<TESObjectREFR> spcontainer;
  FUN_14000ac90(QuickContainerState.hContainerRef, spcontainer);
  if (spcontainer.ptr && InvInterface.count.size > 0 && SelectedItemIndex >= 0) {
    bool stealing = QuickContainerState.eMode == 6 || QuickContainerState.eMode == 7;
    Actor *actor = spcontainer.ptr->formType == 0x41 ? static_cast<Actor *>(spcontainer.ptr) : 0;
    TESForm *owner = actor ? spcontainer.ptr->GetObjectReference() : spcontainer.ptr->GetOwner();
    const InventoryUserUIInterfaceEntry &entry = InvInterface.GetEntry(SelectedItemIndex);
    TESBoundObject *object = DAT_1458d4980->GetObjectA(entry.hInvHandle);
    if (!QuickContainerState.ContainerActivated && !NextContainerActivated) {
      FUN_140ead140(DAT_145aa4388, spcontainer);
      NextContainerActivated = true;
    }
    if (object) {
      entry.GetIsFeaturedItem();
      unsigned stealValue = 0;
      NiPointer<TESObjectREFR> spdroppedRef;
      if (QuickContainerState.AddedDroppedItems && FUN_140af0350(*spcontainer.ptr, entry, spdroppedRef)) {
        RemoveItemData data(object, 1, 0, 0);
        unsigned uicount = 0;
        DroppedStackVisitor visitor = {uicount, data};
        ForEachEntryStack(entry, visitor);
        if (uicount) {
          DAT_145aa4388->methods->PickUpObject(DAT_145aa4388, spdroppedRef.ptr, uicount, true);
          data.iNumber = uicount;
          Handle removed;
          spcontainer.ptr->methods->RemoveItem(spcontainer.ptr, &removed, data);
        }
      } else {
        int reason = 5;
        if (stealing)
          reason = 1;
        else if (actor)
          reason = 6;
        FUN_140e9f220(DAT_145aa4388, object, owner, spcontainer.ptr, reason);
        ChestLooted::NotifyOfChestLooted(spcontainer.ptr->GetHandle());
        RemoveItemData data(object, entry.GetEntryCount(), 4, DAT_145aa4388);
        ContainerStackVisitor visitor = {data};
        ForEachEntryStack(entry, visitor);
        if (stealing) {
          unsigned value = DAT_1458d4980->GetStealValue(entry.hInvHandle, entry.FirstStack(), spcontainer.ptr, data.iNumber, actor != 0);
          stealValue = value > 1 ? value : 1;
          ItemSteal::NotifyOfItemSteal(data.iNumber);
        }
        Handle removed;
        spcontainer.ptr->methods->RemoveItem(spcontainer.ptr, &removed, data);
        object->methods->HandleRemoveItemFromContainer(object, spcontainer.ptr);
        DAT_145aa4388->methods->PlayPickUpSound(DAT_145aa4388, object, true, false);
      }
      if (stealing && stealValue) {
        TESObjectREFR *container = spcontainer.ptr;
        PlayerCharacter *player = DAT_145aa4388;
        FUN_140d828f0(player, container, 0, 0, stealValue, container->GetOwner(), true);
      }
    }
    if (InvInterface.count.size <= 1)
      FUN_140a934b0(*spcontainer.ptr);
  }
}
}   // namespace f4m_140a92810
