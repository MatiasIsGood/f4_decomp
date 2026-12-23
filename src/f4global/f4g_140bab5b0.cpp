#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "Scaleform_GFx_Value.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    // The event copy stores its pointer on both sides of the reference increment.
    T *object = other.m_pObject;
    if (object)
      object->IncRefCount();
    m_pObject = object;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

using Scaleform::GFx::Value;
extern bool FUN_1420a8060(Value::ObjectInterface *, void *, const char *, Value *, bool);
extern bool FUN_1420a5b50(Value::ObjectInterface *, void *, unsigned, Value *);
extern void FUN_1420b9c80(Value::ObjectInterface *, Value *, void *);

class MenuValue : public Value {
public:
  MenuValue() {
    pObjectInterface = 0;
    Type = VT_Undefined;
  }
  ~MenuValue() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
  bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  int32_t GetInt() const { return mValue.IValue; }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return FUN_1420a8060(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
  }
  bool GetElement(uint32_t index, Value *value) const {
    return FUN_1420a5b50(pObjectInterface, mValue.pData, index, value);
  }
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class TESContainer;
class TESBoundObject : public TESForm {
public:
  bool isLooseMod() const { return (iFormFlags >> 7) & 1; }
};
class TESObjectMISC : public TESBoundObject {};
class TESFurniture : public TESBoundObject {};
class BGSConstructibleObject;
class Stack {
public:
  char header[16];
  Stack *spNextStack;
  ExtraDataList *spExtra;
};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  Stack *spStackData;
};
struct InventoryArray : BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> {
  bool empty() const { return size == 0; }
  BGSInventoryItem *begin() { return empty() ? 0 : static_cast<BGSInventoryItem *>(data); }
  BGSInventoryItem *end() { return empty() ? 0 : static_cast<BGSInventoryItem *>(data) + size; }
};
class BGSInventoryList {
public:
  char inventoryEvents[0x58];
  InventoryArray DataA;
  float fCachedWeight;
  Handle hOwner;
  BSReadWriteLock RWLock;
};
namespace BuildABot {
Handle QBuildRobot();
}
struct RobotSelection : RefPointer {
  RobotSelection(const Handle &handle) { FUN_14000ac90(handle, *this); }
};
class TutorialEvent {
public:
  BSFixedString id;
  void *context;
  TutorialEvent(const BSFixedString &name) : id(name), context(0) {}
};
struct TutorialEvents {
  char eventSources[0x120];
  BSTEventSource<TutorialEvent> tutorial;
};
extern TutorialEvents *DAT_1458d0898;
extern float DAT_1437324a0, DAT_143732488, DAT_1437324b8;
namespace BGSMod {
namespace Attachment {
class Mod;
}
} // namespace BGSMod
class BGSSoundDescriptorForm;
class WorkbenchMenuBase {
public:
  struct ModChoiceData {
    BGSMod::Attachment::Mod *pMod;
    const BGSConstructibleObject *pRecipe;
    BSTArray<void *, BSTArrayHeapAllocator> *pRequiredItems;
    char RequiredPerksA[24];
    unsigned char cRank;
    unsigned char Index;
    char state[6];
  };
  virtual ~WorkbenchMenuBase();
  char menuData[0xd8];
  RefPointer spSharedContainerRef;
  char inventoryPreview[0x1e8];
  BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;
  unsigned uiModChoiceIndex;
  char preview[12];
  RefPointer spWorkbenchRef;
  char craftingState[0x40];
  ModChoiceData &selected() {
    return static_cast<ModChoiceData *>(ModChoiceArray.data)[uiModChoiceIndex];
  }

protected:
  void RemoveItemFromWorkshopContainers(TESBoundObject *, unsigned);
  void BuildSharedContainer();
};
class ExamineMenu : public WorkbenchMenuBase {
public:
  char controlData[0x148];
  MenuValue ItemList;
  MenuValue ItemNameTextField;
  MenuValue ItemInfoList;
  MenuValue ModChoiceList;
  char examineState[0x308];
  void UpdateRequiredPartsList();
  void RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject *, float, float,
                                                      float);

protected:
  void ConsumeSelectedItems(bool, const BGSSoundDescriptorForm *);
};
struct ScanLooseMods;
class RobotModMenu : public ExamineMenu {
  friend struct ScanLooseMods;
  // Only the two menu callbacks used here are known in the primary dispatch table.
  struct Methods {
    void *base[47];
    void (*Refresh)(RobotModMenu *, bool);
    void *more[15];
    void (*RefreshList)(RobotModMenu *);
  };
  Methods *methods() { return *reinterpret_cast<Methods **>(this); }
  char robotState[0x5a];
  bool bBaseBotBuilt;

protected:
  void ShowBaseBotConfirm(bool);
  void CacheResistInfo();
  virtual void BuildConfirmed(bool);
};
extern unsigned FUN_140089600(const ExtraDataList *);
extern BGSMod::Attachment::Mod *FUN_140344dd0(const TESObjectMISC *);
extern TESContainer *FUN_1404011f0(const TESObjectREFR *);
extern BGSInventoryItem &FUN_1401a5f80();
struct ContainerScan;
// The fallback passes the scratch item and the visitor together as a closure.
extern void FUN_140bb2e40(TESContainer *, ContainerScan *);
extern void FUN_1412be320(const char *);
extern void FUN_140438940(const RefPointer &, BGSMod::Attachment::Mod *);
extern void FUN_1409ec7c0(bool);
extern void FUN_140b14510(BSTEventSource<TutorialEvent> *, const TutorialEvent &);
extern void FUN_140e96250(const TESFurniture *, const BGSConstructibleObject *);
extern unsigned FUN_1420a1e60(Value::ObjectInterface *, void *);
struct InventoryIterator {
  BGSInventoryItem *item;
  InventoryIterator(BGSInventoryItem *item) : item(item) {}
  InventoryIterator &operator++() {
    ++item;
    return *this;
  }
  BGSInventoryItem *operator->() const { return item; }
  bool operator!=(const InventoryIterator &rhs) const { return item != rhs.item; }
};
struct ScanLooseMods {
  RobotModMenu *menu;
  bool &found;
  bool operator()(TESBoundObject *obj, const unsigned &rank) const {
    if (obj->cFormType == 35 && obj->isLooseMod() &&
        menu->selected().pMod == FUN_140344dd0(static_cast<TESObjectMISC *>(obj)) &&
        menu->selected().cRank == rank) {
      menu->RemoveItemFromWorkshopContainers(obj, 1);
      found = true;
    }
    return !found;
  }
};
struct ModRankVisitor {
  unsigned &rank;
  bool operator()(Stack &stack) const {
    rank = FUN_140089600(stack.spExtra);
    return !rank;
  }
};
template <class F> __forceinline void ForEachStack(Stack *stack, F &visit) {
  for (bool keepGoing = true; keepGoing && stack;) {
    keepGoing = visit(*stack);
    stack = stack->spNextStack;
  }
}
struct ContainerScan {
  BGSInventoryItem &item;
  ScanLooseMods &visit;
};
// src: PC_PDB_2019 0x140bab5b0
void RobotModMenu::BuildConfirmed(bool __formal) {
  if (!bBaseBotBuilt) {
    ShowBaseBotConfirm(true);
    return;
  }
  {
    bool foundLooseMod = false;
    bool hasParts = selected().pRequiredItems && selected().pRequiredItems->size;
    RobotSelection sprobot(BuildABot::QBuildRobot());
    ScanLooseMods scan = {this, foundLooseMod};
    if (BGSInventoryList *inv = spSharedContainerRef.m_pObject->pInventoryList) {
      ReadGuard guard(inv->RWLock);
      InventoryIterator it = inv->DataA.begin();
      InventoryIterator end = inv->DataA.end();
      for (; it != end; ++it) {
        TESBoundObject *obj = it->pObject;
        unsigned rank = 0;
        ModRankVisitor rankVisitor = {rank};
        ForEachStack(it->spStackData, rankVisitor);
        if (!scan(obj, rank))
          break;
      }

    } else if (TESContainer *container = FUN_1404011f0(spSharedContainerRef.m_pObject)) {
      ContainerScan visit = {FUN_1401a5f80(), scan};
      FUN_140bb2e40(container, &visit);
    }
    if (!foundLooseMod) {
      MenuValue selectedIndex;
      ItemList.GetMember("selectedIndex", &selectedIndex);
      FUN_1412be320((selectedIndex.Type & Value::VTC_TypeMask) == Value::VT_Int && selectedIndex.GetInt() == 2
                        ? "DLC01UIWorkshopRobotBuilderBuildTorso"
                        : "DLC01UIWorkshopRobotBuilderBuildPart");
      ConsumeSelectedItems(true, 0);
      if (hasParts)
        RewardExperienceForBuildingConstructibleObject(selected().pRecipe, DAT_1437324a0,
                                                       DAT_143732488, DAT_1437324b8);
      RefPointer eventRobot(sprobot);
      FUN_140438940(eventRobot, selected().pMod);
    }
    FUN_1409ec7c0(true);
    if (sprobot.m_pObject)
      sprobot.m_pObject->AddChange(static_cast<int>(0x80000000u));
    methods()->Refresh(this, false);
    FUN_140b14510(&DAT_1458d0898->tutorial, TutorialEvent(BSFixedString("ModdingSuccess")));
    TESFurniture *bench;
    if (spWorkbenchRef.m_pObject &&
        spWorkbenchRef.m_pObject->data.pObjectReference->cFormType == 42)
      bench = static_cast<TESFurniture *>(spWorkbenchRef.m_pObject->data.pObjectReference);
    else
      bench = 0;
    MenuValue &choices = ModChoiceList;
    if (bench && !foundLooseMod && hasParts)
      FUN_140e96250(bench, selected().pRecipe);
    BuildSharedContainer();
    methods()->RefreshList(this);
    MenuValue entryList;
    choices.GetMember("entryList", &entryList);
    unsigned equipped = 0xffffffffu;
    if ((entryList.Type & Value::VTC_TypeMask) == Value::VT_Array) {
      for (unsigned i = 0; equipped == 0xffffffffu &&
                           i < FUN_1420a1e60(entryList.pObjectInterface, entryList.mValue.pData);
           ++i) {
        MenuValue element, equipState;
        entryList.GetElement(i, &element);
        element.GetMember("equipState", &equipState);
        if ((equipState.Type & Value::VTC_TypeMask) == Value::VT_Int && equipState.GetInt() > 0)
          equipped = i;
      }
    }
    uiModChoiceIndex = equipped;
    UpdateRequiredPartsList();
    CacheResistInfo();
  }
}
