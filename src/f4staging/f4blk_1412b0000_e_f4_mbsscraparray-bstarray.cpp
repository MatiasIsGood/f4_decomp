// src/f4staging/f4blk_1412b0000_e_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "Setting.h"

// @f4 0x1412be630
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412be630 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
class DoorTeleportData;
class TESRace;

enum COMMAND_TYPE {
    COMMAND_CALL = 1,
    COMMAND_FOLLOW = 2,
    COMMAND_MOVE = 3,
    COMMAND_ATTACK = 4,
    COMMAND_INSPECT = 5,
    COMMAND_RETRIEVE = 6,
    COMMAND_STAY = 7,
    COMMAND_HEAL = 9,
    COMMAND_ASSIGN = 10,
    COMMAND_RIDE = 11,
    COMMAND_ENTER = 12
};

enum SEX {
    SEX_NONE = -1
};

enum {
    FORM_DOOR = 0x20,
    FORM_TERMINAL = 0x37,
    FORM_ACTOR = 0x41
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace InteractionUtils {
struct MarkerData {
    uint64_t marker;
    BSScrapArray<uint32_t> entryPoints;
};
}

class TESForm {
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
    uint32_t unk1C;
};

class TESBoundObject : public TESForm {
};

class TESFurniture : public TESBoundObject {
public:
    bool CanSitOn();
    bool CanSleepOn();
};

struct REFR_LOCK {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t flags;
};

struct OBJ_REFR {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESBoundObject* pObjectReference;
    uint64_t unk28;
};

class TESObjectREFR : public TESForm {
public:
    bool IsFurniture() const;
    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    bool IsAnOwner(const Actor* actor, bool checkFaction, bool checkCell) const;
    bool IsCrimeToActivate();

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
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    void* pParentCell;
    OBJ_REFR data;
};

class ActorVirtuals : public TESObjectREFR {
public:
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0A0();
    virtual void unk0A8();
    virtual void unk0B0();
    virtual void unk0B8();
    virtual void unk0C0();
    virtual void unk0C8();
    virtual void unk0D0();
    virtual void unk0D8();
    virtual void unk0E0();
    virtual void unk0E8();
    virtual void unk0F0();
    virtual void unk0F8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual void unk1D8();
    virtual void unk1E0();
    virtual void unk1E8();
    virtual void unk1F0();
    virtual void unk1F8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2A0();
    virtual void unk2A8();
    virtual void unk2B0();
    virtual void unk2B8();
    virtual void unk2C0();
    virtual void unk2C8();
    virtual void unk2D0();
    virtual void unk2D8();
    virtual void unk2E0();
    virtual void unk2E8();
    virtual void unk2F0();
    virtual void unk2F8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3A0();
    virtual void unk3A8();
    virtual void unk3B0();
    virtual void unk3B8();
    virtual void unk3C0();
    virtual void unk3C8();
    virtual void unk3D0();
    virtual void unk3D8();
    virtual void unk3E0();
    virtual void unk3E8();
    virtual void unk3F0();
    virtual void unk3F8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual TESRace* GetRace();
};

class Actor : public ActorVirtuals {
public:
    SEX GetAnimationSex() const;
};

class PlayerCharacter : public Actor {
public:
    Actor* GetActorDoingPlayerCommand();
};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE {
        OPEN_STATE_OPEN = 1
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* ref);
};

namespace InteractionUtils {
bool GetAllAvailableEntryPoints(TESObjectREFR& user, const TESRace& race, SEX sex, bool isPlayer, bool ignoreReserved,
    TESObjectREFR& furniture, BSScrapArray<MarkerData>& markers);
}

namespace ActorUtils {
bool PlayerCanRepairKit(const TESObjectREFR& ref);
bool HasRepairKits(const TESObjectREFR& ref);
}

void* FUN_1404011f0(TESObjectREFR* ref);   // TESObjectREFR::HasContainer

extern PlayerCharacter* DAT_145aa4388;
extern Actor* DAT_1459d6fd0;

extern SettingT<GameSettingCollection> sHUDCommandAttack;
extern SettingT<GameSettingCollection> sHUDCommandCall;
extern SettingT<GameSettingCollection> sHUDCommandFollow;
extern SettingT<GameSettingCollection> sHUDCommandInspect;
extern SettingT<GameSettingCollection> sHUDCommandMove;
extern SettingT<GameSettingCollection> sHUDCommandRetrieve;
extern SettingT<GameSettingCollection> sHUDCommandStay;
extern SettingT<GameSettingCollection> sHUDCommandHeal;
extern SettingT<GameSettingCollection> sHUDCommandAssign;
extern SettingT<GameSettingCollection> sHUDCommandRide;
extern SettingT<GameSettingCollection> sHUDCommandEnter;
extern SettingT<GameSettingCollection> sUnlock;
extern SettingT<GameSettingCollection> sUse;
extern SettingT<GameSettingCollection> sSit;
extern SettingT<GameSettingCollection> sOpen;
extern SettingT<GameSettingCollection> sClose;
extern SettingT<GameSettingCollection> sSteal;
extern SettingT<GameSettingCollection> sRepair;

namespace UIUtils {
const char* GetHUDTextForCommandOnTarget(COMMAND_TYPE aeCommandType, TESObjectREFR* apTarget);
}

// src: PC_PDB_2019 0x1412be630
const char* UIUtils::GetHUDTextForCommandOnTarget(COMMAND_TYPE aeCommandType, TESObjectREFR* apTarget)
{
    const char* text = 0;
    Actor* commandedActor = DAT_145aa4388->GetActorDoingPlayerCommand();

    switch (aeCommandType) {
    case COMMAND_ATTACK:
        text = sHUDCommandAttack.uValue.str;
        break;
    case COMMAND_CALL:
        text = sHUDCommandCall.uValue.str;
        break;
    case COMMAND_FOLLOW:
        text = sHUDCommandFollow.uValue.str;
        break;
    case COMMAND_INSPECT:
        if (apTarget) {
            if (apTarget->IsFurniture()) {
                TESFurniture* furniture = static_cast<TESFurniture*>(apTarget->data.pObjectReference);
                TESRace* race = commandedActor ? commandedActor->GetRace() : 0;
                if (race) {
                    BSScrapArray<InteractionUtils::MarkerData> markersA;
                    if (InteractionUtils::GetAllAvailableEntryPoints(*commandedActor, *race, commandedActor->GetAnimationSex(),
                            commandedActor == DAT_1459d6fd0, false, *apTarget, markersA)
                        && !furniture->CanSleepOn()) {
                        if (apTarget->data.pObjectReference->formType == FORM_TERMINAL) {
                            REFR_LOCK* lock = apTarget->GetLock();
                            if (lock && (lock->flags & 1) && !apTarget->IsAnOwner(commandedActor, true, true))
                                text = sUnlock.uValue.str;
                            else
                                text = sUse.uValue.str;
                        } else {
                            text = furniture->CanSitOn() ? sSit.uValue.str : sHUDCommandInspect.uValue.str;
                        }
                    } else {
                        text = sHUDCommandInspect.uValue.str;
                    }
                } else {
                    text = sHUDCommandInspect.uValue.str;
                }
            } else {
                Actor* targetActor = apTarget->formType == FORM_ACTOR ? static_cast<Actor*>(apTarget) : 0;
                if (!targetActor && apTarget->data.pObjectReference->formType == FORM_DOOR && !apTarget->GetTeleport()) {
                    BGSOpenCloseForm::OPEN_STATE openState = BGSOpenCloseForm::GetOpenState(apTarget);
                    REFR_LOCK* lock = apTarget->GetLock();
                    if (lock && (lock->flags & 1) && commandedActor && !apTarget->IsAnOwner(commandedActor, true, true))
                        text = sUnlock.uValue.str;
                    else
                        text = openState == BGSOpenCloseForm::OPEN_STATE_OPEN ? sClose.uValue.str : sOpen.uValue.str;
                } else {
                    text = sHUDCommandInspect.uValue.str;
                }
            }
        }
        break;
    case COMMAND_MOVE:
        text = sHUDCommandMove.uValue.str;
        break;
    case COMMAND_RETRIEVE:
        if (apTarget) {
            if (FUN_1404011f0(apTarget))
                text = sHUDCommandInspect.uValue.str;
            else
                text = apTarget->IsCrimeToActivate() ? sSteal.uValue.str : sHUDCommandRetrieve.uValue.str;
        }
        break;
    case COMMAND_STAY:
        text = sHUDCommandStay.uValue.str;
        break;
    case COMMAND_HEAL:
        if (ActorUtils::PlayerCanRepairKit(*apTarget) && ActorUtils::HasRepairKits(*DAT_145aa4388))
            text = sRepair.uValue.str;
        else
            text = sHUDCommandHeal.uValue.str;
        break;
    case COMMAND_ASSIGN:
        text = sHUDCommandAssign.uValue.str;
        break;
    case COMMAND_RIDE:
        text = sHUDCommandRide.uValue.str;
        break;
    case COMMAND_ENTER:
        text = sHUDCommandEnter.uValue.str;
        break;
    }
    return text;
}
}   // namespace f4m_1412be630
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
