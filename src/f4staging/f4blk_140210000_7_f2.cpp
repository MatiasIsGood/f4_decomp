// src/f4staging/f4blk_140210000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140217150
namespace f4m_140217150 {
class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk8;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;  // +0x1a
};

class ActorValueInfo : public TESForm {
};

enum { kFormType_AVIF = 0x62 };

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo) const;
};

class TESObjectREFR {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ActorValueOwner actorValueOwner;  // +0x58 (ActorValueOwner base)
    bool IsSpline() const;
};

extern TESForm* DAT_1458e0100;
extern TESForm* DAT_1458e0090;
extern TESForm* DAT_1458e00c8;

static inline ActorValueInfo* AsActorValueInfo(TESForm* apForm)
{
    if (apForm && apForm->formType == kFormType_AVIF)
        return static_cast<ActorValueInfo*>(apForm);
    return 0;
}

namespace Workshop {

enum PlacementRestrictions {
    PR_NONE = 0,
    PR_ONE = 1,
    PR_TWO = 2,
    PR_THREE = 3
};

// src: PC_PDB_2019 0x140217150
PlacementRestrictions GetPlacementRestrictions(TESObjectREFR const& arRef)
{
    PlacementRestrictions eResult = PR_NONE;
    if (!arRef.IsSpline()) {
        ActorValueInfo* pFirst = AsActorValueInfo(DAT_1458e0100);
        if (pFirst && arRef.actorValueOwner.GetActorValue(*pFirst) != 0.0f) {
            eResult = PR_THREE;
        } else {
            ActorValueInfo* pSecond = AsActorValueInfo(DAT_1458e0090);
            ActorValueInfo* pThird = AsActorValueInfo(DAT_1458e00c8);
            if (pSecond && arRef.actorValueOwner.GetActorValue(*pSecond) != 0.0f)
                eResult = PR_ONE;
            else if (pThird && arRef.actorValueOwner.GetActorValue(*pThird) != 0.0f)
                eResult = PR_TWO;
        }
    }
    return eResult;
}

}
}   // namespace f4m_140217150

// @f4 0x140217400
namespace f4m_140217400 {
class TESObjectREFR;

namespace Workshop {
struct BuildableAreaEvent {
    bool outsideBuildableArea;
};
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);
};

extern "C" TESObjectREFR* DAT_145aa4388; // Player character.
extern "C" float DAT_1458df5d0;         // Remaining time before an automatic Workshop exit.
extern "C" SettingT<GameSettingCollection> DAT_1436dc2c0; // fPlayerOutsideBuildAreaTimerDuration
extern "C" float DAT_145b5b6d0; // Frame time.
extern "C" bool DAT_1458df5eb;   // Exit requested.
extern "C" bool DAT_1458df5ec;   // Automatic exit.
extern SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage;
extern SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage;
extern SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage;

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace SendHUDMessage {
void ShowHUDMessage(const char* message, const char* sound, bool cancel, bool queue);
}

namespace Workshop {
bool IsReferenceWithinBuildableArea(const TESObjectREFR& workshop, const TESObjectREFR& reference);

template <class Event>
BSTEventSource<Event>& QSource();

// src: PC_PDB_2019 0x140217400
void CheckPlayerPosition(TESObjectREFR* workshop)
{
    bool outside = false;
    if (workshop)
        outside = !IsReferenceWithinBuildableArea(*workshop, *DAT_145aa4388);

    if (outside) {
        if (DAT_1458df5d0 == 0.0f) {
            DAT_1458df5d0 = DAT_1436dc2c0.uValue.f;
            BuildableAreaEvent event = { true };
            QSource<BuildableAreaEvent>().Notify(event);
            char message[260];
            FormatTextBuffer(message, sizeof(message), sWorkshopOutsideBuildableAreaMessage.uValue.str,
                             static_cast<double>(DAT_1436dc2c0.uValue.f));
            SendHUDMessage::ShowHUDMessage(message, nullptr, true, true);
        } else {
            DAT_1458df5d0 -= DAT_145b5b6d0;
            if (!(DAT_1458df5d0 > 0.0f)) {
                SendHUDMessage::ShowHUDMessage(sWorkshopLeaveWorkshopModeMessage.uValue.str, nullptr, true, true);
                DAT_1458df5eb = true;
                DAT_1458df5ec = true;
                DAT_1458df5d0 = 0.0f;
            }
        }
    } else if (DAT_1458df5d0 > 0.0f) {
        SendHUDMessage::ShowHUDMessage(sWorkshopAutExitCanceledMessage.uValue.str, nullptr, true, true);
        BuildableAreaEvent event = { false };
        QSource<BuildableAreaEvent>().Notify(event);
        DAT_1458df5d0 = 0.0f;
    }
}
}
}   // namespace f4m_140217400
