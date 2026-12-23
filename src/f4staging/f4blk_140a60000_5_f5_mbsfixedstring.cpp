// src/f4staging/f4blk_140a60000_5_f5_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include <functional>
#include <new>
#include <utility>

// @f4 0x140a65430
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140a65430 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace nsHUDTypes { struct NotificationInfo; }

struct OptionalString {
  __declspec(align(8)) char storage[8];
  bool valid;
  OptionalString() : valid(false) {}
  BSFixedString &value() { return *reinterpret_cast<BSFixedString *>(storage); }
  void Set(BSFixedString &&s) {
    if (valid)
      value() = std::move(s);
    else {
      new (storage) BSFixedString(std::move(s));
      valid = true;
    }
  }
  ~OptionalString() {
    if (valid) {
      value().~BSFixedString();
      valid = false;
    }
  }
};
template <class T, class F> struct Deferred {
  T value;
  bool valid;
  F fn;
  Deferred(F f) : valid(false), fn(f) {}
  ~Deferred() { valid = false; }
};
class HUDNotificationsModel;
// Each of the simple predicates captures only the model.
struct ModelQuery {
  HUDNotificationsModel *model;
  ModelQuery(HUDNotificationsModel *owner) : model(owner) {}
};
typedef Deferred<bool, ModelQuery> Flag;
typedef Deferred<unsigned, ModelQuery> Count;
struct TutorialCheck {
  Flag *tutorialMode, *vaultBoy, *questMode, *vignette, *messageMode, *messages;
};
// The tutorial check runs once before the queue is read.
struct TutorialPredicate {
  bool value, valid;
  TutorialCheck fn;
  explicit TutorialPredicate(TutorialCheck f) : valid(false), fn(f) {}
};
struct CountCheck {
  Count *count;
};
struct CachedTutorial {
  OptionalString result;
  OptionalString *message;
};
struct Pending {
  Deferred<bool, CountCheck> *notifications;
  HUDNotificationsModel *model;
};
struct TutorialBlock {
  Flag *tutorial;
  Deferred<bool, Pending> *notifications;
};
struct NotificationCheck {
  Deferred<bool, CountCheck> *notifications;
  Flag *cooldown, *questMode;
  Deferred<bool, TutorialBlock> *blocked;
};
struct ReminderCheck {
  HUDNotificationsModel *model;
  Flag *tutorial, *messages, *messageMode;
};
// Each predicate receives its own capture block.
extern bool FUN_140a67460(TutorialCheck *), FUN_140a67940(NotificationCheck *),
    FUN_140a67a20(ReminderCheck *);
class BSInputEventReceiver {};
class BSInputEventQueue {
public:
  void StartInputProcessing(BSInputEventReceiver &);
};
class HelpMessageManager : public BSInputEventReceiver {};
extern HelpMessageManager *DAT_1459da118;
extern BSInputEventQueue *DAT_145a5fa60;
extern float DAT_145b5b6d4;
// The queue takes the manager at its base address. The manager fills an
// optional string by reference.
extern void FUN_141276bf0(HelpMessageManager *, OptionalString &);
// Both calls receive the tutorial event source as their first argument.
extern bool FUN_140a751d0(void *, const BSFixedString &);
extern void FUN_140a704f0(void *);

// The broadcast takes the source object alone.
extern void FUN_140a6fd00(void *);
namespace nsLevelUpMenu {
void TickLevelUpReminder();
}
struct StringSource {
  void *source;
  struct {
    const char *text;
    bool valid;
  } optional;
  BSSpinLock lock;
};
struct OptionalBool {
  bool value, hasValue;
  bool operator==(bool other) const { return hasValue && value == other; }
  bool Update(bool v) {
    const bool changed = !(*this == v);
    if (changed)
      *this = v;
    return changed;
  }
  void operator=(bool other) {
    if (hasValue)
      value = other;
    else {
      new (&value) bool(other);
      hasValue = true;
    }
  }
};
struct BoolSource {
  void *source;
  OptionalBool optional;
  BSSpinLock lock;
  __forceinline bool SetValueIfDifferent(const bool &v) {
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = optional.Update(v);
    if (changed)
      FUN_140a6fd00(this);
    return changed;
  }
};
class HUDNotificationsModel {
  void UpdateNotificationVignette();
  void UpdateExperienceMeter();
  bool IsShowingXP() const;
  struct HUDModes {
    void *modeStorage;
    unsigned modeData[5];
    bool bCanBeVisible;
  };
  char eventSinks[24];
  HUDModes QuestUpdateModes, ExperienceMeterModes, TutorialTextModes,
      MessagesModes;
  BSTArray<nsHUDTypes::NotificationInfo, BSTArrayHeapAllocator> NotificationsA;
  BSSpinLock NotificationsArrayLock;
  StringSource TutorialText;
  char CurrentObjective[40];
  StringSource CurrentQuestVaultBoy;
  char CurrentNotification[40];
  BoolSource ShowingExperience;
  char CanShowNextObjective[24], HasHUDMessages[24],
      ShowingFeaturedItemVaultBoy[24];
  struct ManualCountdownTimer {
    float remaining, original;
    bool active;
    void Update() {
      remaining -= DAT_145b5b6d4;
      if (remaining < 0)
        remaining = 0;
    }
    bool Done() const { return active && remaining == 0; }
  } DisplayTimer, PostDisplayCooldownTimer;

public:
  void UpdateHUDModel();
};
// src: PC_PDB_2019 0x140a65430
void HUDNotificationsModel::UpdateHUDModel() {
  BSAutoLock<BSSpinLock> guard(NotificationsArrayLock);
  if (QuestUpdateModes.bCanBeVisible && PostDisplayCooldownTimer.active) {
    PostDisplayCooldownTimer.Update();
    if (PostDisplayCooldownTimer.Done())
      PostDisplayCooldownTimer.active = false;
  }
  ModelQuery currentlyShowingQuestVaultBoy(this);
  Flag postDisplayCooldown(this);
  Flag showingQuestVignette(currentlyShowingQuestVaultBoy);
  const ModelQuery modeQuery(this);
  const auto modes = std::cref(modeQuery);
  Flag isValidTutorialHUDMode(modes), isValidQuestUpdateMode(modes),
      isValidMessageMode(modes), hasHUDMessages(this),
      showingFeaturedItemVaultBoy(this);
  TutorialCheck canShowTutorialTextFn = {
      &isValidTutorialHUDMode, &showingFeaturedItemVaultBoy,
      &isValidQuestUpdateMode, &showingQuestVignette,
      &isValidMessageMode,     &hasHUDMessages};
  TutorialPredicate canShowTutorialText(canShowTutorialTextFn);

  OptionalString nextHelpMessage;
  if (FUN_140a67460(&canShowTutorialText.fn)) {
    DAT_145a5fa60->StartInputProcessing(*DAT_1459da118);
    FUN_141276bf0(DAT_1459da118, nextHelpMessage);
  }

  CachedTutorial text;
  text.message = &nextHelpMessage;
  OptionalString &nextTutorialText = text.result;
  if (text.message->valid) {
    {
      BSFixedString message(text.message->value());
      nextTutorialText.Set(std::move(message));
    }
    FUN_140a751d0(&TutorialText, nextTutorialText.value());
  } else {
    bool valid;
    {
      BSAutoLock<BSSpinLock> lock(TutorialText.lock);
      valid = TutorialText.optional.valid;
    }
    if (valid)
      FUN_140a704f0(&TutorialText);
  }
  Count numNotifications(this);
  Flag showingTutorial(this);
  CountCheck countCapture = {&numNotifications};
  Deferred<bool, CountCheck> hasNotifications(countCapture);

  Pending pending = {&hasNotifications, this};
  Deferred<bool, Pending> getHasPendingQuestNotifications(pending);
  TutorialBlock block = {&showingTutorial, &getHasPendingQuestNotifications};
  Deferred<bool, TutorialBlock> tutorialBlockingQuestNotification(block);
  {
    NotificationCheck canShowNotificationFn = {
        &hasNotifications, &postDisplayCooldown, &isValidQuestUpdateMode,
        &tutorialBlockingQuestNotification};
    Deferred<bool, NotificationCheck> canShowNotification(
        canShowNotificationFn);
    if (FUN_140a67940(&canShowNotification.fn))
      UpdateNotificationVignette();
  }
  UpdateExperienceMeter();
  ShowingExperience.SetValueIfDifferent(IsShowingXP());
  {
    ReminderCheck ticklevelUpReminderFn = {
        this, &showingTutorial, &hasHUDMessages, &isValidMessageMode};
    Deferred<bool, ReminderCheck> ticklevelUpReminder(ticklevelUpReminderFn);
    if (FUN_140a67a20(&ticklevelUpReminder.fn))
      nsLevelUpMenu::TickLevelUpReminder();
  }
}
}   // namespace f4m_140a65430
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
