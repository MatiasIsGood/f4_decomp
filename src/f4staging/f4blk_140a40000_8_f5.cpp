// src/f4staging/f4blk_140a40000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140a48bf0
namespace f4m_140a48bf0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
struct Guard {
  BSSpinLock *lock;
  Guard(BSSpinLock &l) : lock(&l) { lock->Lock(); }
  ~Guard() {
    if (lock)
      lock->Unlock();
  }
};
struct StringOptional {
  __declspec(align(8)) char storage[sizeof(BSFixedString)];
  bool present;
  StringOptional(const StringOptional &rhs) : present(false) {
    if (rhs.present) {
      new (storage)
          BSFixedString(*reinterpret_cast<const BSFixedString *>(rhs.storage));
      present = true;
    }
  }
  ~StringOptional() {
    if (present)
      reinterpret_cast<BSFixedString *>(storage)->~BSFixedString();
  }
};
struct StringEvent {
  StringOptional value;
  bool received;
};
struct StringSink {
  void *events;
  StringEvent data;
  BSSpinLock lock;
  StringEvent Read() {
    Guard guard(lock);
    StringEvent result = data;
    data.received = false;
    return result;
  }
};
template <class Event> struct BoolSink {
  void *events;
  unsigned char value;
  bool present;
  bool received;
  BSSpinLock lock;
  bool IsTrue() const {
    bool result = false;
    if (present)
      result = value == 1;
    return result;
  }
};
struct ThrottleMessageData {
  BSFixedString name;
  float remaining;
  unsigned category;
  bool displayed;
};
struct ShowHUDMessageEvent {
  BSFixedString text, sound;
  unsigned __int64 details;
};
template <class T> struct Arena {
  struct Page {
    T items[8];
    Page *next;
  };
  Page *head;
  Page **tailLink;
  Page *tail, *spare;
  T *write, *read;
  unsigned count;
  struct Cursor {
    Page *page;
    T *message;
    uintptr_t end;
    unsigned count;
    explicit Cursor(Arena &arena)
        : page(arena.head), message(arena.read),
          end(reinterpret_cast<uintptr_t>(page) + sizeof(page->items)),
          count(arena.count) {}
  };
};
struct HUDModes {
  char modeSettings[28];
  bool bCanBeVisible;
};
struct DisplaySource {
  void *state[6];
};
class HUDMessagesModel {
public:
  void *eventSinks[4];
  DisplaySource NextMessageData;
  BoolSink<struct CanDisplayNextHUDMessage> CanShowNextMessage;
  StringSink QuestVaultBoySwfName;
  BoolSink<struct HasHUDMessagesEvent> HasHUDMessages;
  BoolSink<struct ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
  Arena<ThrottleMessageData> ThrottleA;
  BSSpinLock ThrottleArenaLock;
  Arena<ShowHUDMessageEvent> QueuedMessagesA;
  BSSpinLock QueuedMessagesLock;
  HUDModes MessagesHUDModes;
  void UpdateHUDModel();
};
struct UI;
extern UI *DAT_1458d0898;
extern const BSFixedString &FUN_14204aad0();
extern bool FUN_142042160(UI *, const BSFixedString &);
extern float DAT_145b5b6d4;
extern void FUN_140a4d8b0(DisplaySource *, const ShowHUDMessageEvent &);
extern void FUN_140a4bcc0(DisplaySource *);

// src: PC_PDB_2019 0x140a48bf0
void HUDMessagesModel::UpdateHUDModel() {
  bool hasQuest = QuestVaultBoySwfName.Read().value.present;
  bool featured;
  {
    Guard guard(ShowingFeaturedItemVaultBoy.lock);
    featured = ShowingFeaturedItemVaultBoy.IsTrue();
  }
  if (hasQuest || featured || !MessagesHUDModes.bCanBeVisible)
    return;
  UI *ui = DAT_1458d0898;
  if (FUN_142042160(ui, FUN_14204aad0()))
    return;
  {
    Guard guard(ThrottleArenaLock);
    Arena<ThrottleMessageData>::Cursor c(ThrottleA);
    while (c.count--) {
      c.message->remaining -= DAT_145b5b6d4;
      if (c.message->remaining < 0.0f)
        c.message->remaining = 0.0f;
      if (reinterpret_cast<uintptr_t>(++c.message) >= c.end) {
        c.page = c.page->next;
        if (c.page) {
          c.message = c.page->items;
          c.end = reinterpret_cast<uintptr_t>(c.page) + sizeof(c.page->items);
        }
      }
    }
    while (ThrottleA.count && ThrottleA.read->displayed &&
           ThrottleA.read->remaining == 0.0f) {
      Arena<ThrottleMessageData> &arena = ThrottleA;
      arena.read->~ThrottleMessageData();
      ++arena.read;
      if (arena.read >= arena.head->items + 8) {
        Arena<ThrottleMessageData>::Page *next = arena.head->next;
        if (arena.head == arena.tail) {
          arena.write = 0;
          arena.read = 0;
          arena.tailLink = &arena.head;
          arena.tail = 0;
        } else {
          arena.read = arena.head->next->items;
        }
        arena.head->next = arena.spare;
        arena.spare = arena.head;
        arena.head = next;
      }
      --arena.count;
    }
  }
  bool canShow;
  {
    Guard guard(CanShowNextMessage.lock);
    canShow = CanShowNextMessage.IsTrue();
  }
  if (canShow) {
    Guard guard(QueuedMessagesLock);
    if (QueuedMessagesA.count) {
      FUN_140a4d8b0(&NextMessageData, *QueuedMessagesA.read);
      {
        Arena<ShowHUDMessageEvent> &arena = QueuedMessagesA;
        arena.read->~ShowHUDMessageEvent();
        ++arena.read;
        if (arena.read >= arena.head->items + 8) {
          Arena<ShowHUDMessageEvent>::Page *next = arena.head->next;
          if (arena.head == arena.tail) {
            arena.write = 0;
            arena.read = 0;
            arena.tailLink = &arena.head;
            arena.tail = 0;
          } else {
            arena.read = next->items;
          }
          arena.head->next = arena.spare;
          arena.spare = arena.head;
          arena.head = next;
        }
        --arena.count;
      }
    } else {
      bool hasMessages;
      {
        Guard guard(HasHUDMessages.lock);
        hasMessages = HasHUDMessages.IsTrue();
      }
      if (!hasMessages)
        FUN_140a4bcc0(&NextMessageData);
    }
  }
}
}   // namespace f4m_140a48bf0
