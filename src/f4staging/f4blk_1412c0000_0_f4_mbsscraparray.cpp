// src/f4staging/f4blk_1412c0000_0_f4_mbsscraparray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"

// @f4 0x1412c0e20
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BuildBotList")
#pragma push_macro("CreateVariableButtons")
#pragma push_macro("PlayerHasWeapons")
#pragma push_macro("ReferenceHasArmor")
#pragma push_macro("SendUIPtrMessage")
#pragma push_macro("ShowHUDMessage")
namespace f4m_1412c0e20 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESFurniture;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
class Actor;
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
class TESObjectREFR {
public:
  char referenceData[0xe0];
  TESFurniture *pObjectReference;
  bool IsFurniture() const;
  BSPointerHandle<Actor> GetMarkerUser(unsigned index,
                                       bool ignoreReservations) const;
  BSPointerHandle<TESObjectREFR> GetHandle();
};
class TESFurniture {
public:
  char furnitureState[0x178];
  signed char benchType;
  bool IsWorkbench(TESObjectREFR const *) const;
};
class IMessageBoxCallback;
class MessageMenuManager;
class UI {
public:
  static UI *GetSingleton();
  bool GetMenuOpen(const BSFixedString &);
};
enum UI_MESSAGE_TYPE { kShow = 1, kHide = 3 };
class UIMessageQueue {
public:
  static UIMessageQueue *GetSingleton();
  void AddMessage(const BSFixedString &, UI_MESSAGE_TYPE);
};
extern unsigned DAT_1438cce04;
extern TESObjectREFR *DAT_145aa4388;
extern MessageMenuManager *DAT_1458d0ae8;
extern UI *DAT_1458d0898;
extern UIMessageQueue *DAT_1458d0ac8;
inline UI *UI::GetSingleton() { return DAT_1458d0898; }
inline UIMessageQueue *UIMessageQueue::GetSingleton() { return DAT_1458d0ac8; }
extern const char DAT_142c4bb83[];
extern const char *DAT_143732d28, *DAT_143732c68, *DAT_143732c50,
    *DAT_143732c38;
extern void *FUN_1400030d0(size_t);
extern void *FUN_1412c40e0(void *);
extern void FUN_140af75a0(void *);
extern void FUN_141b10d00(BSTArrayBase *);
class ButtonArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ButtonArray() { FUN_141b10d00(this); }
};
class WorkbenchMenuBase {
public:
  struct InitParams {
    BSPointerHandle<TESObjectREFR> hWorkbench;
    char initData[0x24];
    InitParams();
    static void *operator new(size_t n) { return FUN_1400030d0(n); }
  };
};
class IMessageBoxCallback {};
struct RobotSelectionCallback : IMessageBoxCallback {
  char selectionData[0x28];
  BSPointerHandle<TESObjectREFR> hWorkbench;
  unsigned selection;
};
namespace InterfaceStrings {
const BSFixedString &QPowerArmorModMenu();
const BSFixedString &QExamineMenu();
const BSFixedString &QCookingMenu();
const BSFixedString &QCraftingMenu();
const BSFixedString &QRobotModMenu();
} // namespace InterfaceStrings
#define ReferenceHasArmor FUN_1412c22d0
extern bool ReferenceHasArmor(TESObjectREFR *, bool, TESObjectREFR *);
#define PlayerHasWeapons FUN_1412c2160
extern bool PlayerHasWeapons(TESObjectREFR *);
#define BuildBotList FUN_1412c4ab0
extern void BuildBotList(void *, void *);
#define CreateVariableButtons FUN_1412ad4e0
extern void CreateVariableButtons(MessageMenuManager *, const char *,
                                  const char *, IMessageBoxCallback *, int,
                                  void *, bool, bool);
#define ShowHUDMessage FUN_140ae1e90
extern void ShowHUDMessage(const char *, const char *, bool, bool);
#define SendUIPtrMessage FUN_14204fc80
extern void SendUIPtrMessage(const BSFixedString &, int, void *);
namespace UIUtils {
// src: PC_PDB_2019 0x1412c0e20
void ShowCraftingMenu(TESObjectREFR *apFurniture) {
  if (apFurniture) {
    if (apFurniture->IsFurniture() &&
        apFurniture->pObjectReference->IsWorkbench(apFurniture)) {
      BSPointerHandle<Actor> hactor = apFurniture->GetMarkerUser(0, true);
      bool occupied = hactor.value != DAT_1438cce04 &&
                      hactor.value != DAT_145aa4388->GetHandle().value;
      int type = apFurniture->pObjectReference->benchType;
      switch (type) {
      case 2:
      case 7:
        if (!occupied) {
          if ((apFurniture->pObjectReference->benchType == 7 &&
               ReferenceHasArmor(DAT_145aa4388, false, apFurniture)) ||
              (apFurniture->pObjectReference->benchType == 2 &&
               PlayerHasWeapons(apFurniture))) {
            WorkbenchMenuBase::InitParams *params =
                new WorkbenchMenuBase::InitParams;
            params->hWorkbench = apFurniture->GetHandle();
            SendUIPtrMessage(InterfaceStrings::QExamineMenu(), kShow, params);
          } else {
            ShowHUDMessage(type == 7 ? DAT_143732c38 : DAT_143732c50, 0, true,
                           true);
          }
        }
        break;
      case 5:
        if (!occupied) {
          WorkbenchMenuBase::InitParams *params =
              new WorkbenchMenuBase::InitParams;
          params->hWorkbench = apFurniture->GetHandle();
          SendUIPtrMessage(InterfaceStrings::QCookingMenu(), kShow, params);
        }
        break;
      case 8:
        if (!occupied) {
          if (ReferenceHasArmor(DAT_145aa4388, true, apFurniture) ||
              ReferenceHasArmor(apFurniture, true, apFurniture)) {
            WorkbenchMenuBase::InitParams *params =
                new WorkbenchMenuBase::InitParams;
            params->hWorkbench = apFurniture->GetHandle();
            SendUIPtrMessage(InterfaceStrings::QPowerArmorModMenu(), kShow,
                             params);
          } else
            ShowHUDMessage(DAT_143732c68, 0, true, true);
        }
        break;
      case 9:
        if (!occupied) {
          void *storage = FUN_1400030d0(sizeof(RobotSelectionCallback));
          RobotSelectionCallback *callback =
              storage ? static_cast<RobotSelectionCallback *>(
                            FUN_1412c40e0(storage))
                      : 0;
          callback->hWorkbench = apFurniture->GetHandle();
          ButtonArray buttonA;
          BuildBotList(callback, &buttonA);
          if (buttonA.size > 0)
            CreateVariableButtons(DAT_1458d0ae8, DAT_142c4bb83, DAT_143732d28,
                                  callback, 26, &buttonA, false, false);
          FUN_140af75a0(&buttonA);
        }
        break;
      }
    }
  } else {
    if (UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QCraftingMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QCraftingMenu(), kHide);
    } else if (UI::GetSingleton()->GetMenuOpen(
                   InterfaceStrings::QExamineMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QExamineMenu(), kHide);
    } else if (UI::GetSingleton()->GetMenuOpen(
                   InterfaceStrings::QCookingMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QCookingMenu(), kHide);
    } else if (UI::GetSingleton()->GetMenuOpen(
                   InterfaceStrings::QPowerArmorModMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QPowerArmorModMenu(), kHide);
    } else if (UI::GetSingleton()->GetMenuOpen(
                   InterfaceStrings::QRobotModMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QRobotModMenu(), kHide);
    }
  }
}
} // namespace UIUtils
}   // namespace f4m_1412c0e20
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BuildBotList")
#pragma pop_macro("CreateVariableButtons")
#pragma pop_macro("PlayerHasWeapons")
#pragma pop_macro("ReferenceHasArmor")
#pragma pop_macro("SendUIPtrMessage")
#pragma pop_macro("ShowHUDMessage")
