// src/f4staging/f4blk_140a40000_8_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a48970
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140a48970 {
#define BSTARRAY_SPECIAL_MEMBERS

struct HUDInventoryChangeMessageEvent;
struct ShowHUDMessageEvent;
struct ClearHUDMessagesEvent;
struct HUDModeEvent;
struct ThrottleMessageData;

template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual int ProcessEvent(const E &, BSTEventSource<E> *) = 0;
};
template <class E> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<E> *pSink);
};

namespace BSTGlobalEvent {
template <class E> class EventSource {
public:
  char singletonState[16];
  BSTEventSource<E> source;
};
} // namespace BSTGlobalEvent

extern void FUN_141b41e60(BSFixedString *);
class CanDisplayNextHUDMessage {
public:
  typedef bool value_type;
};
class HasHUDMessagesEvent {
public:
  typedef bool value_type;
};
class ShowingFeaturedItemVaultBoyEvent {
public:
  typedef bool value_type;
};
class HUDQuestVaultBoySwfName {
public:
  typedef BSFixedString value_type;
};
class HUDMessageDisplayDataEvent;

template <class E> class BSTValueEventSource {
public:
  virtual ~BSTValueEventSource();
  char sourceData[0x28];
};
template <class T> class BSTOptional {
public:
  T value;
  bool hasValue;
  ~BSTOptional() {
    if (hasValue)
      hasValue = false;
  }
};
template <> inline BSTOptional<BSFixedString>::~BSTOptional() {
  if (hasValue) {
    FUN_141b41e60(&value);
    hasValue = false;
  }
}
template <class E> BSTGlobalEvent::EventSource<E> *GetEventSource();
template <class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
  BSTOptional<typename E::value_type> value;
  bool changed;
  BSSpinLock lock;
  virtual int ProcessEvent(const E &, BSTEventSource<E> *);
  ~BSTValueEventSink() {
    if (BSTGlobalEvent::EventSource<E> *source = GetEventSource<E>())
      source->source.UnregisterSink(this);
  }
};
extern BSTGlobalEvent::EventSource<HUDModeEvent> *DAT_145a60e70;
template <> inline BSTGlobalEvent::EventSource<HUDModeEvent> *GetEventSource() {
  return DAT_145a60e70;
}
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *DAT_145a61b68;
template <>
inline BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *GetEventSource() {
  return DAT_145a61b68;
}
extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *DAT_145a620d8;
template <>
inline BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *GetEventSource() {
  return DAT_145a620d8;
}
extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>
    *DAT_145a620d0;
template <>
inline BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *
GetEventSource() {
  return DAT_145a620d0;
}
extern BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>
    *DAT_145a61ba0;
template <>
inline BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent> *
GetEventSource() {
  return DAT_145a61ba0;
}
extern BSTGlobalEvent::EventSource<HasHUDMessagesEvent> *DAT_145a61bb8;
template <>
inline BSTGlobalEvent::EventSource<HasHUDMessagesEvent> *GetEventSource() {
  return DAT_145a61bb8;
}
extern BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName> *DAT_145a61b80;
template <>
inline BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName> *GetEventSource() {
  return DAT_145a61b80;
}
extern BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage> *DAT_145a61bb0;
template <>
inline BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage> *GetEventSource() {
  return DAT_145a61bb0;
}

struct BSTObjectArenaHeapAlloc {};
template <class T, class A, unsigned N> class BSTObjectArena : public A {
  struct Block;

public:
  Block *head;
  Block **tailLink;
  Block *tail;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;
  ~BSTObjectArena();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() {
    if (T *first = static_cast<T *>(data)) {
      unsigned length = size;
      if (length) {
        size_t count = length;
        do {
          FUN_141b41e60(first++);
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
};
class HUDModes {
public:
  BSTArray<BSFixedString> modes;
  BSSpinLock lock;
};
class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>,
                         public BSTEventSink<ShowHUDMessageEvent>,
                         public BSTEventSink<ClearHUDMessagesEvent>,
                         public BSTEventSink<HUDModeEvent> {
public:
  virtual ~HUDMessagesModel();
  virtual int ProcessEvent(const HUDInventoryChangeMessageEvent &,
                           BSTEventSource<HUDInventoryChangeMessageEvent> *);
  virtual int ProcessEvent(const ShowHUDMessageEvent &,
                           BSTEventSource<ShowHUDMessageEvent> *);
  virtual int ProcessEvent(const ClearHUDMessagesEvent &,
                           BSTEventSource<ClearHUDMessagesEvent> *);
  virtual int ProcessEvent(const HUDModeEvent &,
                           BSTEventSource<HUDModeEvent> *);

  BSTValueEventSource<HUDMessageDisplayDataEvent> NextMessageData;
  BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;
  BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
  BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
  BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>
      ShowingFeaturedItemVaultBoy;
  BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
  BSSpinLock ThrottleArenaLock;
  BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>
      QueuedMessagesA;
  BSSpinLock QueuedMessagesLock;
  HUDModes MessagesHUDModes;
};

// src: PC_PDB_2019 0x140a48970
HUDMessagesModel::~HUDMessagesModel() {
  if (BSTGlobalEvent::EventSource<HUDModeEvent> *source =
          GetEventSource<HUDModeEvent>())
    source->source.UnregisterSink(this);
  if (BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *source =
          GetEventSource<ClearHUDMessagesEvent>())
    source->source.UnregisterSink(this);
  if (BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *source =
          GetEventSource<ShowHUDMessageEvent>())
    source->source.UnregisterSink(this);
  if (BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *source =
          GetEventSource<HUDInventoryChangeMessageEvent>())
    source->source.UnregisterSink(this);
}
}   // namespace f4m_140a48970
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
