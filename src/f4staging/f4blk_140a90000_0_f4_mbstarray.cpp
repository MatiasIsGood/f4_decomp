// src/f4staging/f4blk_140a90000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <type_traits>

// @f4 0x140a90060
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140a90060 {
#define BSTARRAY_SPECIAL_MEMBERS

class MenuOpenCloseEvent;
class MenuModeChangeEvent;
struct OpenContainerMenuEventData;
struct HUDModeEvent;
struct TESContainerChangedEvent;
struct ClearQuickContainerEvent;
class ViewCasterUpdateEvent;
class IsPipboyActiveEvent;
class RolloverSuppressedEvent;
class QuickContainerStateEvent;
class BlockPipboyOpeningEvent;
struct InvInterfaceStateChangeEvent;
class InventoryUserUIInterfaceEntry;

template <typename Event> class BSTEventSource;
template <typename Event> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual int ProcessEvent(const Event &, BSTEventSource<Event> *) = 0;
};
template <typename Event> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<Event> *);
  ~BSTEventSource();
  char registry[0x58];
};
template <class Event> struct GlobalEventSource {
  char singletonData[0x10];
  BSTEventSource<Event> source;
};
struct UI {
  char singletonData[24];
  BSTEventSource<MenuOpenCloseEvent> menuOpenClose;
  BSTEventSource<MenuModeChangeEvent> menuMode;
};
extern UI *DAT_1458d0898;
extern GlobalEventSource<HUDModeEvent> *DAT_145a60e70;
extern GlobalEventSource<OpenContainerMenuEventData> *DAT_145a65b08;
extern GlobalEventSource<ClearQuickContainerEvent> *DAT_1458e3c50;
extern GlobalEventSource<IsPipboyActiveEvent> *DAT_145a65b28;
extern GlobalEventSource<ViewCasterUpdateEvent> *DAT_145a5f758;
extern void FUN_1404354d0(BSTEventSink<TESContainerChangedEvent> *);

template <class T> struct BSTOptional {
  typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
  bool engaged;
  ~BSTOptional() {
    if (engaged) {
      reinterpret_cast<T *>(&storage)->~T();
      engaged = false;
    }
  }
};
template <class Event> class BSTValueEventSink;
template <>
class BSTValueEventSink<IsPipboyActiveEvent> : public BSTEventSink<IsPipboyActiveEvent> {
public:
  BSTOptional<bool> active;
  bool changed;
  BSSpinLock lock;
  virtual int ProcessEvent(const IsPipboyActiveEvent &, BSTEventSource<IsPipboyActiveEvent> *);
  virtual ~BSTValueEventSink() {
    if (DAT_145a65b28)
      DAT_145a65b28->source.UnregisterSink(this);
  }
};
struct ViewCasterData {
  char castData[0x30];
};
struct __declspec(align(8)) ViewCasterResult {
  BSTOptional<ViewCasterData> value;
};
template <>
class BSTValueEventSink<ViewCasterUpdateEvent> : public BSTEventSink<ViewCasterUpdateEvent> {
public:
  BSTOptional<ViewCasterResult> result;
  bool changed;
  BSSpinLock lock;
  virtual int ProcessEvent(const ViewCasterUpdateEvent &, BSTEventSource<ViewCasterUpdateEvent> *);
  virtual ~BSTValueEventSink() {
    if (DAT_145a5f758)
      DAT_145a5f758->source.UnregisterSink(this);
  }
};
class BSFixedStringCS {
public:
  unsigned QLength() const;
  void *pData;
};
template <class Event> class BSTValueEventSource {
public:
  virtual ~BSTValueEventSource();
  char valueState[16];
};
template <> class BSTValueEventSource<QuickContainerStateEvent> {
public:
  virtual ~BSTValueEventSource();
  bool QHasValue() const;
  char stateData[0xa0];
  BSFixedStringCS ButtonName;
  char eventData[0x20];
};
extern void FUN_141b41e60(BSFixedString *);
extern void FUN_140aa1470(void *, bool);
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  ~BSTArray();
};
template <> inline BSTArray<BSFixedString, BSTArrayHeapAllocator>::~BSTArray() {
  BSFixedString *strings = static_cast<BSFixedString *>(data);
  if (strings) {
    unsigned count = size;
    if (count) {
      size_t remaining = count;
      do {
        FUN_141b41e60(strings++);
      } while (--remaining);
    }
    Deallocate();
    size = 0;
  }
}
template <> inline BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::~BSTArray() {
  FUN_140aa1470(this, true);
}
class InventoryUserUIInterface {
public:
  BSTEventSource<InvInterfaceStateChangeEvent> eventSource;
  char inventoryState[8];
  BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> Entries;
  char inventoryOwner[8];
};
struct HUDModes {
  BSTArray<BSFixedString, BSTArrayHeapAllocator> Modes;
  unsigned modeFlags;
};
class BSInputEventUser {
public:
  virtual ~BSInputEventUser() {}
  bool inputEnabled;
};
class ControlMap;
extern ControlMap *DAT_1459da210;
extern bool FUN_141b28690(ControlMap *, int);
class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent> {
public:
  virtual ~HUDQuickContainerDataModel();
  virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
  virtual int ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
  virtual int ProcessEvent(const OpenContainerMenuEventData &,
                           BSTEventSource<OpenContainerMenuEventData> *);
  virtual int ProcessEvent(const TESContainerChangedEvent &,
                           BSTEventSource<TESContainerChangedEvent> *);
  virtual int ProcessEvent(const ClearQuickContainerEvent &,
                           BSTEventSource<ClearQuickContainerEvent> *);
  virtual int ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
  BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;
  BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;
  BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;
  BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;
  BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
  InventoryUserUIInterface InvInterface;
  HUDModes ValidHUDModes;
  BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;
  BSTOptional<float> LastRepeatTime;
  int TopItemIndex, SelectedItemIndex, TotalItemCount, ExcludingMenusOpenCounter;
  bool RefreshContainerSize, ReceivedActivatePress, NextContainerActivated;
};
// src: PC_PDB_2019 0x140a90060
HUDQuickContainerDataModel::~HUDQuickContainerDataModel() {
  if (DAT_1459da210 && QuickContainerState.QHasValue()) {
    FUN_141b28690(DAT_1459da210, 25);
    if (QuickContainerState.ButtonName.QLength())
      FUN_141b28690(DAT_1459da210, 28);
  }
  DAT_1458d0898->menuMode.UnregisterSink(this);
  if (DAT_1458e3c50)
    DAT_1458e3c50->source.UnregisterSink(this);
  FUN_1404354d0(this);
  if (DAT_145a65b08)
    DAT_145a65b08->source.UnregisterSink(this);
  if (DAT_145a60e70)
    DAT_145a60e70->source.UnregisterSink(this);
  DAT_1458d0898->menuOpenClose.UnregisterSink(this);
}
}   // namespace f4m_140a90060
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
