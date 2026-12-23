// src/f4staging/f4blk_140a60000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x140a660f0
namespace f4m_140a660f0 {
// src: PC_PDB_2019 0x140a74720
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(unsigned int index, unsigned int count);

    T* Elements() const { return static_cast<T*>(this->data); }
};

// src: RTTI
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 0x141b426a0
class BSFixedStringCS
{
public:
    BSFixedStringCS() throw(); // Q14: These calls have no unwind cleanup in the game.
    ~BSFixedStringCS() throw(); // Q14: These calls have no unwind cleanup in the game.
    BSFixedStringCS& operator=(const BSFixedStringCS& other) throw(); // Q14: These calls have no unwind cleanup in the game.

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x140a4eef0
class HUDModes
{
    BSTArray<BSFixedString> ModesA;
    uint64_t : 64;
};

class HUDExperienceUpdateEvent;
struct HUDNotificationEvent;
struct HUDModeEvent;
class HUDTutorialTextEvent;
class HUDObjectiveDisplayEvent;
class HUDQuestVaultBoySwfName;
class HUDNotificationDisplayEvent;
class ShowingExperienceEvent;
class CanDisplayNextHUDObjective;
class HasHUDMessagesEvent;
class ShowingFeaturedItemVaultBoyEvent;

namespace nsHUDTypes
{
    // src: PC_PDB_2019 0x140a74720
    class ObjectiveData;
}

// src: PC_PDB_2019 0x140a66ec0
struct XPChangeData
{
    unsigned int amount;
    float progressBefore;
    float progressAfter;
    bool levelGained;
};

// src: reasoned names for the completed quest notification strings
struct HUDNotificationDisplayData
{
    BSFixedStringCS title;
    BSFixedStringCS description;
};

// src: RTTI and the event source SetValue signatures
template <class Event>
class BSTValueEventSource;

template <>
class BSTValueEventSource<HUDTutorialTextEvent> : public BSTEventSink<HUDTutorialTextEvent>
{
    BSFixedString text;
    bool hasValue;
    BSSpinLock lock;
};

template <>
class BSTValueEventSource<HUDObjectiveDisplayEvent> : public BSTEventSink<HUDObjectiveDisplayEvent>
{
public:

private:
    uint64_t : 64;
    uint64_t : 64;
    bool hasValue;
    BSSpinLock lock;
};

template <>
class BSTValueEventSource<HUDQuestVaultBoySwfName> : public BSTEventSink<HUDQuestVaultBoySwfName>
{
public:
    void SetValue(const BSFixedString& swfName) throw(); // Q14: These calls have no unwind cleanup in the game.

private:
    BSFixedString swfName;
    bool hasValue;
    BSSpinLock lock;
};

template <>
class BSTValueEventSource<HUDNotificationDisplayEvent> : public BSTEventSink<HUDNotificationDisplayEvent>
{
public:
    bool QHasValue() const;
    void SetValue(HUDNotificationDisplayData& notification) throw(); // Q14: These calls have no unwind cleanup in the game.

private:
    HUDNotificationDisplayData notification;
    bool hasValue;
    BSSpinLock lock;
};

template <>
class BSTValueEventSource<ShowingExperienceEvent> : public BSTEventSink<ShowingExperienceEvent>
{
    bool showing;
    bool hasValue;
    BSSpinLock lock;
};

// src: PC_PDB_2019 0x140a70b00
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    bool HasValueAndValueIs(const bool& expected)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        bool matches = false;
        if (hasValue)
            matches = value == expected;
        return matches;
    }

private:
    bool value;
    bool hasValue;
    BSSpinLock lock;
};

// src: reasoned names for the quest vignette timer operations
class ManualCountdownTimer
{
public:
    void Stop() { running = false; }
    void Start()
    {
        remaining = 0.0f;
        running = true;
    }
    void Start(unsigned int milliseconds);
    bool IsRunning() const { return running; }
    bool IsCountingDown() const { return running && remaining > 0.0f; }
    bool IsDone() const { return running && 0.0f == remaining; }
    void Update(float elapsed)
    {
        remaining -= elapsed;
        if (!(remaining >= 0.0f))
            remaining = 0.0f;
    }

private:
    float remaining;
    float duration;
    bool running;
};

// src: INI setting symbols
extern SettingT<INISettingCollection> uDelayBetweenLastObjectiveAndQuestCompleteOrFailed;
extern SettingT<INISettingCollection> uNotificationSyncedXPStartDelayMS;
extern SettingT<INISettingCollection> uQuestVignetteDisplayTime_Max;
extern SettingT<INISettingCollection> uQuestVignetteDisplayTime_Min;
extern const float DAT_142c4b194;
extern float DAT_145b5b6d4;

inline void ManualCountdownTimer::Start(unsigned int milliseconds)
{
    running = true;
    remaining = static_cast<float>(milliseconds) * DAT_142c4b194;
    duration = remaining;
}

// src: reasoned name for the quest vignette asset. Only the accessed field is mapped.
class TESQuest : public TESForm
{
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;

public:
    BSFixedString vaultBoySwfName;
};

// src: PC_PDB_2019 0x140b37bc0, field names inferred from the uses in the vignette
namespace nsHUDTypes
{
    class NotificationInfo
    {
    public:
        BSFixedStringCS description;
        BSFixedStringCS title;
        BSFixedString sound;
        BSTArray<ObjectiveData> objectives;
        uint64_t : 64;
        TESQuest* quest;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        XPChangeData xpChange;
    };
}

void FUN_140a74f30(BSTValueEventSource<HUDObjectiveDisplayEvent>* source, nsHUDTypes::ObjectiveData& objective);
const char* FUN_141b41fe0(const BSFixedString* sound) throw(); // Q14: These calls have no unwind cleanup in the game.

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* sound) throw(); // Q14: These calls have no unwind cleanup in the game.
}

// src: PC_PDB_2019 0x140a660f0
class HUDNotificationsModel :
    public BSTEventSink<HUDExperienceUpdateEvent>,
    public BSTEventSink<HUDNotificationEvent>,
    public BSTEventSink<HUDModeEvent>
{
    HUDModes QuestUpdateModes;
    HUDModes ExperienceMeterModes;
    HUDModes TutorialTextModes;
    HUDModes MessagesModes;
    BSTArray<nsHUDTypes::NotificationInfo> NotificationsA;
    BSSpinLock NotificationsArrayLock;
    BSTValueEventSource<HUDTutorialTextEvent> TutorialText;
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;
    BSTValueEventSource<ShowingExperienceEvent> ShowingExperience;
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    ManualCountdownTimer DisplayTimer;
    ManualCountdownTimer PostDisplayCooldownTimer;
    ManualCountdownTimer SyncedEventTimer;

    void UpdateDisplayTimers(unsigned int displayTime, unsigned int cooldown);
    void SetSyncedXPUpdate(const XPChangeData& change, unsigned int delay) throw(); // Q14: These calls have no unwind cleanup in the game.
    bool IsExperienceMeterReadyToShowSyncedXP(const XPChangeData& change) const;
    void UpdateQuestVignette_QuestCompleted();
};

// src: PC_PDB_2019 0x140a660f0
void HUDNotificationsModel::UpdateQuestVignette_QuestCompleted()
{
    if (NotificationsA.Elements()->objectives.size != 0)
    {
        DisplayTimer.Stop();
        SyncedEventTimer.Stop();
        if (CanShowNextObjective.HasValueAndValueIs(true))
        {
            FUN_140a74f30(&CurrentObjective, *NotificationsA.Elements()->objectives.Elements());
            NotificationsA.Elements()->objectives.Remove(0, 1);
        }
        if (NotificationsA.Elements()->objectives.size == 0)
            SyncedEventTimer.Start(uDelayBetweenLastObjectiveAndQuestCompleteOrFailed.uValue.u);
        return;
    }

    if (!SyncedEventTimer.IsRunning())
    {
        SyncedEventTimer.Start();
        return;
    }

    if (SyncedEventTimer.IsCountingDown())
    {
        SyncedEventTimer.Update(DAT_145b5b6d4);
        return;
    }

    if (SyncedEventTimer.IsDone())
    {
        const auto& notifications = NotificationsA;
        if (!CurrentNotification.QHasValue())
        {
            const XPChangeData& xpChange = notifications.Elements()->xpChange;
            if (IsExperienceMeterReadyToShowSyncedXP(xpChange))
            {
                HUDNotificationDisplayData newData;
                newData.description = notifications.Elements()->description;
                newData.title = notifications.Elements()->title;
                CurrentNotification.SetValue(newData);
                CurrentQuestVaultBoy.SetValue(notifications.Elements()->quest->vaultBoySwfName);
                UIUtils::PlayMenuSound(FUN_141b41fe0(&notifications.Elements()->sound));
                SetSyncedXPUpdate(xpChange, uNotificationSyncedXPStartDelayMS.uValue.u);
            }
        }
        else
        {
            UpdateDisplayTimers(uQuestVignetteDisplayTime_Min.uValue.u, uQuestVignetteDisplayTime_Max.uValue.u);
        }
    }
}
}   // namespace f4m_140a660f0

// @f4 0x140a664d0
namespace f4m_140a664d0 {
extern float DAT_145b5b6d4;
extern uint32_t DAT_14376be80;

struct XPChangeData {
    uint64_t unk00;
    uint64_t unk08;
};

template <class T>
struct BSTOptional {
    T kValue;
    bool bHasValue;
};

namespace nsHUDTypes {
class NotificationInfo {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSTOptional<XPChangeData> kSyncedXP;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t size() const { return BSTArrayBase::size; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

class HUDObjectiveDisplayEvent;
class HUDQuestVaultBoySwfName;
class HUDNotificationDisplayEvent;

template <class T>
class BSTValueEventSource {
public:
    void ClearValueIfHasValue();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

template <>
class BSTValueEventSource<HUDQuestVaultBoySwfName> {
public:
    void ClearValueIfHasValue();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ManualCountdownTimer {
    float fTimeLeft;
    float fDuration;
    bool bRunning;

    bool IsRunning() const { return bRunning; }
    bool IsCountingDown() const { return bRunning && fTimeLeft > 0.0f; }
    bool IsFinished() const { return bRunning && fTimeLeft == 0.0f; }

    void Start(uint32_t aMilliseconds) {
        bRunning = true;
        float fSeconds = static_cast<float>(aMilliseconds) * 0.001f;
        fTimeLeft = fSeconds;
        fDuration = fSeconds;
    }

    void Stop() {
        bRunning = false;
    }

    void ForceExpire() {
        fTimeLeft = 0.0f;
        bRunning = true;
    }

    uint32_t GetElapsedMS() const {
        return static_cast<uint32_t>((fDuration - fTimeLeft) * 1000.0f);
    }

    void Update(float afDelta) {
        fTimeLeft -= afDelta;
        if (fTimeLeft < 0.0f) {
            fTimeLeft = 0.0f;
        }
    }
};

class HUDNotificationsModel {
private:
    void UpdateDisplayTimers(unsigned int aMinTime, unsigned int aMaxTime);
    bool IsExperienceMeterDoneShowingSyncedXP(const XPChangeData& arData) const;
    void ClearSyncedXPUpdate();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    BSTArray<nsHUDTypes::NotificationInfo, BSTArrayHeapAllocator> NotificationsA;
    BSSpinLock NotificationsArrayLock;
    uint64_t tutorial00;
    uint64_t tutorial08;
    uint64_t tutorial10;
    uint64_t tutorial18;
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    ManualCountdownTimer DisplayTimer;
    ManualCountdownTimer PostDisplayCooldownTimer;
};

// src: PC_PDB_2019 0x140a664d0
void HUDNotificationsModel::UpdateDisplayTimers(unsigned int aMinTime, unsigned int aMaxTime) {
    bool bHasMore = NotificationsA.size() > 1;
    const nsHUDTypes::NotificationInfo& rFront = NotificationsA[0];
    bool bHasSyncedXP = rFront.kSyncedXP.bHasValue;

    if (!DisplayTimer.IsRunning()) {
        DisplayTimer.Start(bHasMore ? aMaxTime : aMinTime);
    } else if (DisplayTimer.IsCountingDown()) {
        if (!bHasMore && DisplayTimer.GetElapsedMS() > aMinTime) {
            DisplayTimer.ForceExpire();
        } else {
            DisplayTimer.Update(DAT_145b5b6d4);
        }
    } else if (DisplayTimer.IsFinished()) {
        if (!bHasSyncedXP || IsExperienceMeterDoneShowingSyncedXP(rFront.kSyncedXP.kValue)) {
            DisplayTimer.Stop();
            CurrentObjective.ClearValueIfHasValue();
            CurrentNotification.ClearValueIfHasValue();
            CurrentQuestVaultBoy.ClearValueIfHasValue();
            PostDisplayCooldownTimer.Start(DAT_14376be80);
            if (bHasSyncedXP) {
                ClearSyncedXPUpdate();
            }
            NotificationsA.Remove(0, 1);
        }
    }
}
}   // namespace f4m_140a664d0

// @f4 0x140a66690
namespace f4m_140a66690 {
extern float DAT_145b5b6d4;
extern unsigned __int64 DAT_145b5b6d8;
extern SettingT<INISettingCollection> uXPCooldownTimer,
    uDelayBeforePlayingXPSoundMS, uXPSoundCooldownTimer, fXPAnimSpeed;
void FUN_1412be320(const char *) throw();

struct ManualCountdownTimer {
  float remaining, duration;
  bool active;
  void Start(unsigned ms) {
    active = true;
    duration = remaining = ms * .001f;
  }
  void Update() {
    remaining -= DAT_145b5b6d4;
    if (remaining < 0)
      remaining = 0;
  }
  bool Done() const { return active && remaining == 0; }
  bool Running() const { return active && remaining > 0; }
};
struct CountdownTimer {
  unsigned __int64 start, end;
  bool active;
  void Start(unsigned ms) {
    start = DAT_145b5b6d8;
    end = DAT_145b5b6d8 + ms;
    active = true;
  }
};
template <class Lock> class BSAutoLock {
  Lock *pLock;

public:
  explicit BSAutoLock(Lock &guard) : pLock(&guard) { pLock->Lock(); }
  ~BSAutoLock() {
    if (pLock)
      pLock->Unlock();
  }
};

struct XPChangeData {
  unsigned change[3];
  bool showAnimation;
};
struct ExperienceModelData {
  XPChangeData ChangeData;
  float FinalExperiencePoints, CurrentLevelThreshhold, NextLevelThresshold;
  float PointsInThisLevel, InitialLevelProgress, FinalLevelProgress;
};
struct ExperienceMeterDisplayData;
void FUN_140a64330(ExperienceMeterDisplayData *, unsigned, float, bool,
                   bool) throw();
struct ExperienceMeterDisplayData {
  unsigned points;
  float progress;
  bool levelUp, showAnimation;
  ExperienceMeterDisplayData(unsigned p, float f, bool level, bool show) {
    FUN_140a64330(this, p, f, level, show);
  }
};
template <class T> struct BSTOptional {
  T value;
  bool hasValue;
};
struct ExperienceMeterDisplayEvent;
template <class E> struct BSTValueEventSource;
template <> struct BSTValueEventSource<ExperienceMeterDisplayEvent> {
  void *eventInterface;
  BSTOptional<ExperienceMeterDisplayData> OptionalValue;
  BSSpinLock DataLock;
  bool HasValue() throw() {
    BSAutoLock<BSSpinLock> guard(DataLock);
    return OptionalValue.hasValue;
  }
};
typedef BSTValueEventSource<ExperienceMeterDisplayEvent> ExperienceSource;
void FUN_140a705d0(ExperienceSource *) throw();
bool FUN_140a73200(ExperienceSource *) throw();
void FUN_140a75140(ExperienceSource *,
                   const ExperienceMeterDisplayData &) throw();
float FUN_140a644a0(ExperienceModelData *, float) throw();
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct HUDModes {
  BSTArray<unsigned> ValidHUDModesA;
  unsigned powerArmorRule;
  bool bCanBeVisible;
};

struct ExperienceArena {
  void *storage[5];
  ExperienceModelData *first;
  unsigned count;
};
class HUDNotificationsModel {
  void *sinks[3];
  HUDModes QuestUpdateModes, ExperienceMeterModes, TutorialTextModes,
      MessagesModes;
  unsigned char notificationSourcesAndTimers[312];
  ExperienceArena ExperienceUpdatesA;
  BSSpinLock ExperienceArenaLock;
  ExperienceSource ExperienceDisplayData;
  BSTOptional<XPChangeData> CurrentSyncedXP;
  ManualCountdownTimer ExperienceDisplayTimer, ExperienceSoundDelayTimer,
      ExperienceDisplayCooldownTimer;
  CountdownTimer ExperienceSoundCooldownTimer;
  void UpdateExperienceMeter();
};
bool FUN_140a66a70(HUDNotificationsModel *, ExperienceModelData *) throw();
void FUN_140a66ab0(HUDNotificationsModel *) throw();

static inline float Clamp(float value, float lo, float hi) {
  return value > hi ? hi : value < lo ? lo : value;
}
static inline float RoundPoints(float points) {
  int whole = static_cast<int>(points);
  return static_cast<float>(whole + (points - whole >= .5f));
}

// src: PC_PDB_2019 0x140a66690
void HUDNotificationsModel::UpdateExperienceMeter() {
  BSAutoLock<BSSpinLock> guard(ExperienceArenaLock);
  if (!ExperienceMeterModes.bCanBeVisible)
    return;
  if (ExperienceDisplayTimer.active) {
    ExperienceDisplayTimer.Update();
    if (ExperienceDisplayTimer.Done() && !CurrentSyncedXP.hasValue) {
      ExperienceDisplayTimer.active = false;
      FUN_140a705d0(&ExperienceDisplayData);
      ExperienceDisplayCooldownTimer.Start(uXPCooldownTimer.uValue.u);
    }
  } else if (ExperienceDisplayCooldownTimer.active) {
    ExperienceDisplayCooldownTimer.Update();
    if (ExperienceDisplayCooldownTimer.Done())
      ExperienceDisplayCooldownTimer.active = false;
  } else if (ExperienceUpdatesA.count) {
    ExperienceModelData *update = ExperienceUpdatesA.first;
    if (FUN_140a66a70(this, update)) {
      if (FUN_140a73200(&ExperienceDisplayData)) {
        float previous = ExperienceDisplayData.OptionalValue.value.progress;
        float next =
            Clamp(ExperienceDisplayData.OptionalValue.value.progress +
                      fXPAnimSpeed.uValue.f,
                  update->InitialLevelProgress, update->FinalLevelProgress);
        unsigned points =
            static_cast<unsigned>(RoundPoints(FUN_140a644a0(update, next)));
        ExperienceMeterDisplayData newData(points, next,
                                           previous < 1 && next >= 1,
                                           update->ChangeData.showAnimation);
        FUN_140a75140(&ExperienceDisplayData, newData);
        if (next == update->FinalLevelProgress)
          FUN_140a66ab0(this);
      } else {
        if (!ExperienceSoundDelayTimer.Running())
          ExperienceSoundDelayTimer.Start(
              uDelayBeforePlayingXPSoundMS.uValue.u);
        ExperienceMeterDisplayData newData(0, update->InitialLevelProgress,
                                           false,
                                           update->ChangeData.showAnimation);
        FUN_140a75140(&ExperienceDisplayData, newData);
      }
    }
  }
  if (ExperienceDisplayData.HasValue() && ExperienceSoundDelayTimer.Running()) {
    ExperienceSoundDelayTimer.Update();
    if (ExperienceSoundDelayTimer.Done()) {
      ExperienceSoundDelayTimer.active = false;
      FUN_1412be320("UIExperienceUp");
      ExperienceSoundCooldownTimer.Start(uXPSoundCooldownTimer.uValue.u);
    }
  }
}
}   // namespace f4m_140a66690

// @f4 0x140a66e30
namespace f4m_140a66e30 {
class HUDNotificationsModel {
    bool IsShowingXP() const;

public:
    uint8_t unk000[0x224];
    bool active;            // +0x224
    uint8_t unk225[3];
    mutable BSSpinLock lock;   // +0x228
    uint8_t unk230[0x25c - 0x230];
    float timer;            // +0x25c
    uint8_t unk260[4];
    bool timed;             // +0x264
};

// src: PC_PDB_2019 0x140a66e30
// True while the XP notice is showing (read under the lock), or while it is timed with time left.
bool HUDNotificationsModel::IsShowingXP() const
{
    bool active;
    {
        BSAutoLock<BSSpinLock> guard(lock);
        active = this->active;
    }
    return active || (timed && timer > 0.0f);
}
}   // namespace f4m_140a66e30

// @f4 0x140a66fa0
namespace f4m_140a66fa0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140a66fa0 {
    uint8_t unk00[0x1f8];
    void* ptr1f8;
    uint32_t count200;
    uint32_t unk204;
    BSSpinLock lock;
    uint8_t unk210[0x34];
    float val244;
    uint8_t unk248[4];
    uint8_t flag24c;
};

extern "C" bool FUN_140ae5790(void* p, void* arg);

bool FUN_140a66fa0(Obj_140a66fa0* self, void* arg) {
    LockGuard guard(&self->lock);
    if (self->flag24c && self->val244 == 0.0f && (!self->count200 || !FUN_140ae5790(self->ptr1f8, arg))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a66fa0
