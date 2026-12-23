// src/f4staging/f4blk_140b30000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x140b37bc0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b37bc0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& aOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aOther);

    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS& aOther);
    ~BSFixedStringCS();
    BSFixedStringCS& operator<<(const char* apText);

    BSStringPool::Entry* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    unsigned int Add(U aItem);
};

// The value is kept only while bHasValue is set (field names are guesses).
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& aOther) : bHasValue(false) {
        if (aOther.bHasValue) {
            new (&Value) T(aOther.Value);
            bHasValue = true;
        }
    }

    T Value;
    bool bHasValue;
};

// Experience change shown with a notification; the four values are copied as a whole.
struct XPChangeData {
    uint32_t uiUnknown00;   // meaning unknown
    uint32_t uiUnknown04;   // meaning unknown
    uint32_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown0C;   // meaning unknown
};

// The interface clock in milliseconds (name unknown; meaning reasoned from its use as a start time).
extern uint64_t DAT_145b5b6d8;

// Counts down from the moment it is built (field names are guesses).
class CountdownTimer {
public:
    CountdownTimer(unsigned int auiDuration) {
        uiStartTime = DAT_145b5b6d8;
        uiEndTime = DAT_145b5b6d8 + auiDuration;
        bRunning = true;
    }

    uint64_t uiStartTime;
    uint64_t uiEndTime;
    bool bRunning;
};

struct QUEST_DATA {
    float fQuestDelayTime;   // name is a guess
    uint16_t usFlags;        // name is a guess
    uint8_t ucPriority;      // name is a guess
    uint8_t ucQuestType;     // name reasoned: picks the faction's completion music
};

// Partial declaration: only the fields up to the quest data, at their real offsets.
class TESQuest {
public:
    uint64_t uiUnknown00;                      // TESForm, meaning unknown
    uint64_t uiUnknown08;                      // meaning unknown
    uint64_t uiUnknown10;                      // meaning unknown
    uint64_t uiUnknown18;                      // meaning unknown
    uint64_t uiUnknown20;                      // BGSStoryManagerTreeForm, meaning unknown
    uint64_t uiUnknown28;                      // TESFullName, meaning unknown
    uint64_t uiUnknown30;                      // TESFullName, meaning unknown
    BSTArray<void*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*> FileOffsetA;
    BSTArray<void*> pAliasesA;
    uint64_t uiAliasedLocMap88;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMap90;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMap98;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMapA0;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMapA8;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMapB0;                // pAliasedLocMap, meaning unknown
    BSTArray<void*> hAliasedHandlesA;
    uint64_t uiAliasAccessLock;                // BSReadWriteLock, meaning unknown
    void* pNonDormantLocation;                 // BGSLocation*
    void* pQuestCompleteXPGlobal;              // TESGlobal*
    BSFixedString cSWFFile;
    QUEST_DATA data;
};

class BGSQuestObjective;

enum MARKER_TYPE : int;

class MapMarkerData {
public:
    MARKER_TYPE GetMarkerType() const;
};

struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& aOther);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

// Both are named nsHUDNotifications::IsObjectiveNotification in the symbols; the first tests the three quest
// message types, the second three other types. Neither is bound in the symbol map.
bool FUN_140ae29a0(const BSFixedString& aMessageType);
bool FUN_140ae29d0(const BSFixedString& aMessageType);

extern SettingT<GameSettingCollection> iObjectivesWaitTime;
extern SettingT<GameSettingCollection> iQuestWaitTime;
extern SettingT<GameSettingCollection> sHUDStarted;
extern SettingT<GameSettingCollection> sHUDCompleted;
extern SettingT<GameSettingCollection> sHUDFailed;
extern SettingT<GameSettingCollection> sDiscoveredText;

// The quest message types (real names unknown; meaning from the prefix each one gets).
extern BSFixedString DAT_145a60bc8;   // quest started
extern BSFixedString DAT_145a60bd0;   // quest completed
extern BSFixedString DAT_145a60bd8;   // quest failed

extern BSFixedString DAT_145a672a0;   // strNewQuestSound
extern BSFixedString DAT_145a672a8;   // strCompleteQuestSound
extern BSFixedString DAT_145a672b0;   // strUpdateQuestSound
extern BSFixedString DAT_145a672c0;   // strMarkerSoundTown
extern BSFixedString DAT_145a672c8;   // strMarkerSoundCity
extern BSFixedString DAT_145a672d0;   // strMarkerSoundDungeon
extern BSFixedString DAT_145a672d8;   // strMarkerSoundSanctuary
extern BSFixedString DAT_145a672e0;   // strMarkerSoundBoS
extern BSFixedString DAT_145a672e8;   // strMarkerSoundInstitute
extern BSFixedString DAT_145a672f0;   // strMarkerSoundMinutemen
extern BSFixedString DAT_145a672f8;   // strMarkerSoundRailroad
extern BSFixedString DAT_145a67300;   // strMarkerSoundGeneric
extern BSFixedString DAT_145a67308;   // strMUSQuestComplete_BoS
extern BSFixedString DAT_145a67310;   // strMUSQuestComplete_Inst
extern BSFixedString DAT_145a67318;   // strMUSQuestComplete_MQ
extern BSFixedString DAT_145a67320;   // strMUSQuestComplete_MM
extern BSFixedString DAT_145a67328;   // strMUSQuestComplete_RR

namespace nsHUDTypes {

class ObjectiveData;

class NotificationInfo {
public:
    NotificationInfo(const HUDNotificationEvent& arEvent);

    BSFixedStringCS Title;
    BSFixedStringCS Prefix;
    BSFixedString strSoundName;
    BSTArray<ObjectiveData> ObjectivesA;
    BSFixedString MessageType;
    TESQuest* pQuest;
    CountdownTimer WaitTime;
    BSTOptional<XPChangeData> XPChange;
};

// src: PC_PDB_2019 0x140b37bc0
NotificationInfo::NotificationInfo(const HUDNotificationEvent& arEvent)
    : Title(arEvent.MessageTitle),
      MessageType(arEvent.MessageType),
      pQuest(arEvent.pQuest),
      WaitTime(FUN_140ae29a0(MessageType) ? iQuestWaitTime.uValue.u : iObjectivesWaitTime.uValue.u),
      XPChange(arEvent.XPChange)
{
    if (MessageType == DAT_145a60bc8) {
        Prefix << sHUDStarted.uValue.str;
        strSoundName = DAT_145a672a0;
    } else if (MessageType == DAT_145a60bd0) {
        Prefix << sHUDCompleted.uValue.str;
        switch (arEvent.pQuest->data.ucQuestType) {
        case 1:
            strSoundName = DAT_145a67318;
            break;
        case 2:
            strSoundName = DAT_145a67308;
            break;
        case 3:
            strSoundName = DAT_145a67310;
            break;
        case 4:
            strSoundName = DAT_145a67320;
            break;
        case 5:
            strSoundName = DAT_145a67328;
            break;
        default:
            strSoundName = DAT_145a672a8;
            break;
        }
    } else if (MessageType == DAT_145a60bd8) {
        Prefix << sHUDFailed.uValue.str;
        strSoundName = DAT_145a672b0;
    } else if (FUN_140ae29d0(MessageType)) {
        ObjectivesA.Add(arEvent);
    } else {
        Prefix << sDiscoveredText.uValue.str;
        switch (arEvent.pMarkerData->GetMarkerType()) {
        case 0:
        case 6:
        case 14:
            strSoundName = DAT_145a672d0;
            break;
        case 1:
        case 2:
            strSoundName = DAT_145a672c8;
            break;
        case 10:
        case 13:
        case 29:
        case 49:
        case 66: case 67: case 68: case 69: case 70: case 71: case 72: case 73:
        case 74: case 75: case 76: case 77: case 78: case 79: case 80:
            strSoundName = DAT_145a672c0;
            break;
        case 12:
            strSoundName = DAT_145a672d8;
            break;
        case 16:
        case 50:
        case 59:
            strSoundName = DAT_145a672e0;
            break;
        case 34:
        case 48:
            strSoundName = DAT_145a672e8;
            break;
        case 53:
        case 57:
            strSoundName = DAT_145a672f0;
            break;
        case 60:
            strSoundName = DAT_145a672f8;
            break;
        default:
            strSoundName = DAT_145a67300;
            break;
        }
    }
}

}
}   // namespace f4m_140b37bc0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
