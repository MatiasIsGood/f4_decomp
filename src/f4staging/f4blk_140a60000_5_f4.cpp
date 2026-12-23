// src/f4staging/f4blk_140a60000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a65800
namespace f4m_140a65800 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class BSFixedStringCS {
public:
    const char* pData;
};

class TESQuest;
class BGSQuestObjective;
class MapMarkerData;

// A change of the player's experience.  src: PC_PDB_2019 (XPChangeData)
struct XPChangeData {
    uint32_t PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};

// An optional experience change.  src: PC_PDB_2019 (BSTOptional<XPChangeData> layout)
struct Unknown140a65800OptionalXP {
    XPChangeData Value;
    bool hasValue;
};

// Sent to show a notification on the HUD.  src: PC_PDB_2019 (HUDNotificationEvent)
struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& arEvent);
    ~HUDNotificationEvent();

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    Unknown140a65800OptionalXP XPChange;
    bool SuppressNotification;
};

class HUDNotificationsModel;

// What the lambda handed to ForEachReverse captures: the model, the event and whether an entry took the event.
struct Unknown140a65800Captures {
    HUDNotificationsModel* pModel;
    const HUDNotificationEvent* pEvent;
    bool* pHandled;
};

// The BSTArray<nsHUDTypes::NotificationInfo> of the model.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140a65800NotificationArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // ForEachReverse<lambda> and Add<HUDNotificationEvent>.  src: PC_PDB_2019 0x140a68d70, f4decomp_symbols.json 0x140a67da0
    void FUN_140a68d70(const Unknown140a65800Captures& arFunctor);
    uint32_t FUN_140a67da0(HUDNotificationEvent aItem);
};

// A BSTArray<HUDModeType> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140a65800ModeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// The HUD modes in which a part of the HUD shows.  src: PC_PDB_2019 (HUDModes)
struct HUDModes {
    Unknown140a65800ModeArray ValidHUDModesA;
    uint32_t ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

namespace nsHUDNotifications {
// IsObjectiveNotification.  src: PC_PDB_2019 0x140ae29d0
bool FUN_140ae29d0(const BSFixedString& arType);
}

class HUDExperienceUpdateEvent;
class HUDModeEvent;

namespace nsUIDebug {
// src: PC_PDB_2019 (nsUIDebug::UIDebugLogger_NoOp)
class UIDebugLogger_NoOp {
};
}

// The model behind the HUD's notifications; only the members up to the notification lock are modelled.
// src: PC_PDB_2019 (HUDNotificationsModel)
class HUDNotificationsModel : public BSTEventSink<HUDExperienceUpdateEvent>,
                              public BSTEventSink<HUDNotificationEvent>,
                              public BSTEventSink<HUDModeEvent>,
                              public nsUIDebug::UIDebugLogger_NoOp {
private:
    virtual BSEventNotifyControl ProcessEvent(const HUDNotificationEvent& arEvent, BSTEventSource<HUDNotificationEvent>*);

    HUDModes QuestUpdateModes;
    HUDModes ExperienceMeterModes;
    HUDModes TutorialTextModes;
    HUDModes MessagesModes;
    Unknown140a65800NotificationArray NotificationsA;
    BSSpinLock NotificationsArrayLock;
};

// Queues the notification, unless it is an objective update a queued notification took over.
// src: PC_PDB_2019 0x140a65800
BSEventNotifyControl HUDNotificationsModel::ProcessEvent(const HUDNotificationEvent& arEvent, BSTEventSource<HUDNotificationEvent>*)
{
    BSAutoLock<BSSpinLock> lock(NotificationsArrayLock);
    bool bHandled = false;
    if (nsHUDNotifications::FUN_140ae29d0(arEvent.MessageType)) {
        Unknown140a65800Captures captures = { this, &arEvent, &bHandled };
        NotificationsA.FUN_140a68d70(captures);
    }
    if (!bHandled) {
        NotificationsA.FUN_140a67da0(arEvent);
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140a65800
