#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"

#include "Scaleform_GFx_Value.h"
#include "Workshop_WorkshopMenuNode.h"

using Scaleform::GFx::Value;
class MenuValue;
// The argument array contains 23 contiguous values with inline construction and cleanup.
extern bool FUN_1420b1d20(Value::ObjectInterface *self, void *data, Value *result, const char *name,
                          const MenuValue *args, size_t argCount, bool isDisplayObject);
extern void FUN_1420b9c80(Value::ObjectInterface *self, Value *value, void *data);

class MenuValue : public Value {
public:
  MenuValue() {
    pObjectInterface = nullptr;
    Type = VT_Undefined;
  }
  MenuValue(bool value) {
    pObjectInterface = nullptr;
    Type = VT_Boolean;
    mValue.BValue = value;
  }
  MenuValue(unsigned value) {
    pObjectInterface = nullptr;
    Type = VT_UInt;
    mValue.UIValue = value;
  }
  ~MenuValue() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const MenuValue *args, size_t argCount) {
    return FUN_1420b1d20(pObjectInterface, mValue.pData, result, name, args, argCount, IsDisplayObject());
  }
};
static_assert(sizeof(MenuValue) == sizeof(Value), "Menu arguments retain the movie value stride");

class BGSKeyword;
class BGSPerk;

// The primary table supplies IsDead and the keyword base supplies HasKeyword.
struct ReferenceMethods {
  void *inherited[192];
  bool (*IsDead)(TESObjectREFR *, bool);
};
struct KeywordMethods {
  void *destructor;
  bool (*HasKeyword)(IKeywordFormBase *, const BGSKeyword *, const void *);
};
static inline bool IsLivingActor(TESObjectREFR *picked) {
  TESObjectREFR *actor = picked->cFormType == 65 ? picked : 0;
  return actor && !(*reinterpret_cast<ReferenceMethods **>(picked))->IsDead(picked, false);
}
static inline bool HasKeyword(TESObjectREFR *picked, const BGSKeyword *keyword) {
  IKeywordFormBase *keywords = picked;
  return (*reinterpret_cast<KeywordMethods **>(keywords))->HasKeyword(keywords, keyword, 0);
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes the mutable handle and output by reference with no receiver.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(entry.spPointer));
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = static_cast<TESObjectREFR *>(nullptr);
    }
  } else {
    spSmartPointerOut = static_cast<TESObjectREFR *>(nullptr);
  }
  return spSmartPointerOut != nullptr;
}

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(entry.spPointer));
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = static_cast<TESObjectREFR *>(nullptr);
    }
  } else {
    spSmartPointerOut = static_cast<TESObjectREFR *>(nullptr);
  }
  return spSmartPointerOut != nullptr;
}

extern bool FUN_1403f4070(const TESObjectREFR *);
static inline NiPointer<TESObjectREFR> Lookup(const RefHandle &handle) {
  NiPointer<TESObjectREFR> result;
  FUN_14000ac90(handle, result);
  return result;
}
static inline NiPointer<TESObjectREFR> Lookup(RefHandle &handle) {
  NiPointer<TESObjectREFR> result;
  FUN_14000ab60(handle, result);
  return result;
}
class ViewCasterBase {
public:
  RefHandle FUN_1409dddf0() const;
};
extern ViewCasterBase *DAT_1458e2b30;
extern RefHandle DAT_1458dfdac, DAT_1458df96c;
extern BGSPerk *DAT_1459d73f8;
extern BGSKeyword *DAT_1459d72a8, *DAT_1459d72e0, *DAT_1459d7350, *DAT_1459d7318;
extern unsigned DAT_1458df5fc;
extern unsigned short DAT_1458df5dc;
class PlayerCharacter;
extern PlayerCharacter *DAT_145aa4388;
namespace Workshop {
bool HasRecipe(const TESObjectREFR &);
bool IsInventoryItem(const TESObjectREFR &);
bool QNewItemMode();
bool HasActiveEditItem();
bool IsPlacementItemWire();
bool CanPlaceItem();
bool GetAvailableCount(unsigned &, unsigned, unsigned);
unsigned GetBuildCount(const WorkshopMenuNode &, unsigned &);
WorkshopMenuNode *GetSelectedWorkshopMenuNode(unsigned, unsigned &);
bool IsDeadActor(const TESObjectREFR *);
float GetBudgetFraction();
bool HasPlacementItem();
bool CanStorePlacementItem();
bool CanScrapPlacementRef(bool);
bool ItemNeedsRepair(const TESObjectREFR *);
bool CanSelectPlacementRef();
bool IsScrappingBlocked(const TESObjectREFR &);
} // namespace Workshop
namespace PowerUtils {
bool ItemIsPowerConnection(const TESObjectREFR &);
}
namespace nsWorkshopMenu {
bool ItemCanBeRepaired(const TESObjectREFR *);
}
extern Actor *FUN_140eb5ce0(PlayerCharacter *);
class PlayerCharacter : public Actor {};
extern unsigned char FUN_140da6600(Actor *, const BGSPerk *);
extern Workshop::WorkshopMenuNode DAT_1458e08a0;
class WorkshopMenu {
  char eventInterfaces[0x20];
  MenuValue MenuObj;

protected:
  unsigned ShouldShowTagForSearch();

public:
  void UpdateButtonText();
};
static inline unsigned AvailableCount(unsigned row, unsigned column) {
  unsigned count;
  bool found = Workshop::GetAvailableCount(count, row, column);
  return !found ? 0 : count;
}

// src: PC_PDB_2019 0x140bf2240
void WorkshopMenu::UpdateButtonText() {
  using namespace Workshop;
  if (!MenuObj.IsDisplayObject())
    return;
  TESObjectREFR *picked = Lookup(DAT_1458e2b30->FUN_1409dddf0());
  NiPointer<TESObjectREFR> splast = Lookup(DAT_1458dfdac);
  NiPointer<TESObjectREFR> spplacementRef = Lookup(DAT_1458df96c);
  TESObjectREFR *placement = spplacementRef;
  bool hasRecipe, inventory;
  if (placement) {
    hasRecipe = FUN_1403f4070(placement) || HasRecipe(*placement);
    inventory = IsInventoryItem(*placement);
  } else {
    hasRecipe = false;
    inventory = false;
  }
  BGSPerk *perk = DAT_1459d73f8;
  bool powerConnection = !QNewItemMode() && placement && PowerUtils::ItemIsPowerConnection(*placement);
  unsigned storedCountOutVar = 0;
  bool buildable =
      GetBuildCount(DAT_1458e08a0, storedCountOutVar) || (HasActiveEditItem() && IsPlacementItemWire());
  unsigned column = 0;
  GetSelectedWorkshopMenuNode(DAT_1458df5dc, column);
  bool canPlace =
      CanPlaceItem() && (hasRecipe || inventory) && (AvailableCount(DAT_1458df5dc, column) || placement);
  bool deadActor = IsDeadActor(picked);
  MenuValue setButtonTextArgs[] = {QNewItemMode() && hasRecipe && GetBudgetFraction() < 1.0f,
                                   HasActiveEditItem(),
                                   HasPlacementItem() && (hasRecipe || inventory || deadActor),
                                   CanStorePlacementItem(),
                                   CanScrapPlacementRef(false),
                                   ItemNeedsRepair(placement),
                                   CanSelectPlacementRef(),
                                   canPlace,
                                   placement && FUN_1403f4070(placement) && !splast,
                                   IsPlacementItemWire(),
                                   powerConnection,
                                   buildable,
                                   picked && IsLivingActor(picked),
                                   FUN_140eb5ce0(DAT_145aa4388) && !deadActor,
                                   picked && !deadActor && HasKeyword(picked, DAT_1459d72a8),
                                   ItemNeedsRepair(placement) &&
                                       !nsWorkshopMenu::ItemCanBeRepaired(placement),
                                   placement && IsScrappingBlocked(*placement),
                                   picked && !deadActor && HasKeyword(picked, DAT_1459d72e0),
                                   picked && !deadActor && HasKeyword(picked, DAT_1459d7350),
                                   perk && FUN_140da6600(DAT_145aa4388, perk),
                                   picked && !deadActor && HasKeyword(picked, DAT_1459d7318),
                                   ShouldShowTagForSearch() != 0,
                                   DAT_1458df5fc};
  MenuObj.Invoke("SetButtonText", 0, setButtonTextArgs,
                 sizeof(setButtonTextArgs) / sizeof(*setButtonTextArgs));
}
