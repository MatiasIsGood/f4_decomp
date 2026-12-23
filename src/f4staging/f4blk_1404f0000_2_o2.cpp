// src/f4staging/f4blk_1404f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1404f2400
namespace f4m_1404f2400 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;
class TESObjectREFR;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: TBO_InstanceData (refcounted instance data of an object)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    void FUN_1402f7b50(TESForm* object, TBO_InstanceData* data);    // the constructor

    TESForm* m_object;                  // 00
    TBO_InstanceData* m_instanceData;   // 08
};

// stand-in: HitData (what a hit did)
struct HitData {
    void FUN_140fbde20();               // the constructor
    void FUN_140fbdef0();               // the destructor

    uint8_t pad00[0xc4];
    uint32_t m_flags;                   // c4
    uint8_t padc8[0xd0 - 0xc8];
    uint32_t m_dealtDamage;             // d0
    uint8_t padd4[0xe0 - 0xd4];
};

class ActorValueInfo;

// stand-in: ActorValueOwner (the actor value interface of an actor)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float vf008(ActorValueInfo* value);     // 08: the current value
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030(int32_t modifier, ActorValueInfo* value, float delta);   // 30: changes a modifier
};

// stand-in: the interface at Actor+0x110
class ActorState {
public:
    virtual ~ActorState();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual bool vf020();               // 20: whether the actor is dead
};

// stand-in: the magic effect whose value the kill restores
class EffectSetting {
public:
    uint8_t pad00[0x100];
    ActorValueInfo* m_primaryValue;     // 100
    uint8_t pad108[0x114 - 0x108];
    uint8_t m_flags;                    // 114
};

// stand-in: the race-like data returned by FUN_140d6fdc0
class ActorKillData {
public:
    EffectSetting* FUN_14055f600(uint32_t index);   // an effect of this data
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual bool vf3f0();               // 3f0
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588();
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual void vf600();
    virtual void vf608();
    virtual void vf610();
    virtual void vf618();
    virtual void vf620();
    virtual void vf628();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650();
    virtual void vf658();
    virtual void vf660();
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720();
    virtual void vf728();
    virtual void vf730();
    virtual void vf738();
    virtual void vf740();
    virtual void vf748();
    virtual void vf750();
    virtual void vf758();
    virtual void vf760();
    virtual void vf768();
    virtual void vf770();
    virtual void vf778();
    virtual void vf780();
    virtual void vf788();
    virtual void vf790();
    virtual void vf798();
    virtual void vf7a0();
    virtual void vf7a8();
    virtual void vf7b0();
    virtual void vf7b8();
    virtual void vf7c0();
    virtual void vf7c8();
    virtual void vf7d0();
    virtual void vf7d8();
    virtual void vf7e0();
    virtual void vf7e8();
    virtual void vf7f0();
    virtual void vf7f8();
    virtual void vf800();
    virtual void vf808();
    virtual void vf810();
    virtual void vf818();
    virtual void vf820();
    virtual void vf828(bool arg);       // 828

    uint8_t pad08[0x58 - 0x08];
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140d78330(Actor* killer, float damage, bool sendEvent, bool ragdollInstant);  // kills the actor
    ActorKillData* FUN_140d6fdc0();
    bool FUN_140e03ea0();
    void FUN_140d9da90(HitData& hit, BGSObjectInstance& weapon, uint32_t arg3, bool arg4, bool arg5, bool arg6);   // applies a hit

    ActorValueOwner m_actorValueOwner;  // 58
    uint8_t pad60[0x110 - 0x60];
    ActorState m_actorState;            // 110
    uint8_t pad118[0x130 - 0x118];
    uint32_t m_lifeFlags;               // 130
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
};

extern PlayerCharacter* DAT_145aa4388;              // the player

// src: string in the executable (console command table: KillActor)
bool Cmd_KillActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* killer = 0;
    int32_t limb = -1;
    int32_t cause = -1;
    FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &killer, &limb, &cause);
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && !actor->m_actorState.vf020()) {
        if (actor == DAT_145aa4388 && actor->vf3f0())
            limb = -1;
        if ((actor->m_lifeFlags & 0x1e0000) == 0xe0000)
            actor->vf828(false);
        actor->FUN_140d78330(killer, 0.0f, true, false);
        ActorKillData* data = actor->FUN_140d6fdc0();
        if (data) {
            EffectSetting* effect = data->FUN_14055f600(0);
            if (effect && (effect->m_flags & 8) && (effect->m_flags & 0x40) && !actor->FUN_140e03ea0()) {
                ActorValueInfo* value = effect->m_primaryValue;
                BGSObjectInstance weapon;
                weapon.FUN_1402f7b50(0, 0);
                HitData hit;
                hit.FUN_140fbde20();
                actor->m_actorValueOwner.vf030(2, value, actor->m_actorValueOwner.vf008(value));
                hit.m_flags |= 0x80;
                hit.m_dealtDamage = 0;
                actor->FUN_140d9da90(hit, weapon, 0, false, false, false);
                hit.FUN_140fbdef0();
                TBO_InstanceData* instanceData = weapon.m_instanceData;
                if (instanceData && _InterlockedDecrement(&instanceData->m_refCount) == 0)
                    delete instanceData;
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f2400

// @f4 0x1404f2830
namespace f4m_1404f2830 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiAVObject;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void Resurrect(bool resetInventory, bool attach3D);

    NiAVObject* FUN_140405e50();        // the reference's loaded 3D
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ResurrectActor)
bool Cmd_ResurrectActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    int32_t animate = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &animate))
        return false;
    if (actor) {
        const bool has3D = actor->FUN_140405e50() != 0;
        actor->Resurrect(true, has3D);
    }
    return true;
}
}   // namespace f4m_1404f2830

// @f4 0x1404f2910
namespace f4m_1404f2910 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class Actor;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440(bool arg1, bool arg2);   // 440
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void* vf460();              // 460: the loaded 3D data
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588(bool arg);       // 588
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual bool vf600(bool arg);       // 600
    virtual void vf608();
    virtual void vf610();
    virtual void vf618();
    virtual void vf620();
    virtual void vf628();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650(const NiPoint3* position, bool arg2);   // 650: moves an actor
    virtual void vf658();
    virtual void vf660(bool arg1, bool arg2);   // 660
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720();
    virtual void vf728();
    virtual void vf730();
    virtual void vf738();
    virtual void vf740();
    virtual void vf748();
    virtual void vf750();
    virtual void vf758();
    virtual void vf760();
    virtual void vf768();
    virtual void vf770();
    virtual void vf778();
    virtual void vf780();
    virtual void vf788();
    virtual void vf790();
    virtual void vf798();
    virtual void vf7a0();
    virtual void vf7a8();
    virtual void vf7b0();
    virtual void vf7b8();
    virtual void vf7c0();
    virtual void vf7c8();
    virtual void vf7d0();
    virtual void vf7d8();
    virtual void vf7e0();
    virtual void vf7e8();
    virtual void vf7f0();
    virtual void vf7f8();
    virtual void vf800();
    virtual void vf808();
    virtual void vf810();
    virtual void vf818();
    virtual void vf820();
    virtual void vf828(uint32_t state);     // 828

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    TESWorldSpace* FUN_14040f290();     // the reference's worldspace
    void FUN_14040d170(TESObjectCELL* cell, TESWorldSpace* worldSpace);    // sets the reference's cell
    void FUN_14040c060(const NiPoint3* position);  // moves the reference
    void FUN_1403ee090(void* arg1, void* arg2);    // moves the reference to its editor location

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xb8 - 0x1b];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padc0[0xd0 - 0xc0];
    NiPoint3 m_position;                // d0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140d96ff0();
    void FUN_140d7f6f0(TESObjectREFR* target);
    void FUN_140d79250(int32_t arg);

    uint8_t pade0[0x300 - 0xe0];
    void* m_currentProcess;             // 300
};

// stand-in: TES (the loaded world)
class TES {
public:
    bool FUN_1400f73a0(TESObjectCELL* cell, bool arg2);    // whether a cell is attached
    uint32_t FUN_1400f8b00(TESObjectCELL* cell, bool arg2);
};

// stand-in: the manager at DAT_1458cee90
class CellLoadManager {
public:
    void FUN_1400e3d80(TESObjectREFR* ref, uint32_t arg2, uint32_t arg3);
};

extern TES* DAT_145aa4288;                          // the loaded world
extern CellLoadManager* DAT_1458cee90;

// src: string in the executable (console command table: ResetReference)
bool Cmd_ResetReference_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* target = 0;
    if (thisObj) {
        if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target))
            return false;
        Actor* actor = thisObj->AsActor();
        if (actor) {
            if (target && actor->vf600(false) && actor->m_currentProcess) {
                if (actor->vf460()) {
                    actor->vf828(5);
                    actor->FUN_140d96ff0();
                    actor->FUN_140d7f6f0(target);
                    return true;
                }
                actor->vf650(&target->m_position, true);
                TESObjectCELL* cell = target->m_parentCell;
                actor->FUN_14040d170(cell, target->FUN_14040f290());
                actor->vf660(true, true);
                return true;
            }
            actor->FUN_140d79250(-1);
            if (actor->vf460())
                actor->vf440(false, true);
            actor->vf660(false, false);
        }
        thisObj->vf588(false);
        if (target)
            thisObj->FUN_14040c060(&target->m_position);
        else
            thisObj->FUN_1403ee090(0, 0);
        TESObjectCELL* cell = thisObj->m_parentCell;
        if (cell) {
            if (thisObj->vf460() && !DAT_145aa4288->FUN_1400f73a0(cell, false)) {
                thisObj->vf440(false, true);
                return true;
            }
            if (!thisObj->vf460() && DAT_145aa4288->FUN_1400f73a0(cell, false)) {
                CellLoadManager* manager = DAT_1458cee90;
                manager->FUN_1400e3d80(thisObj, DAT_145aa4288->FUN_1400f8b00(cell, false), 0);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f2910

// @f4 0x1404f2b90
namespace f4m_1404f2b90 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
    virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual void vf28(); virtual void vf30(); virtual void vf38(); virtual void vf40();
    virtual void vf48(); virtual void vf50(); virtual void vf58(); virtual void vf60();
    virtual void vf68(); virtual void vf70(); virtual void vf78(); virtual void vf80();
    virtual void vf88(); virtual void vf90(); virtual void vf98(); virtual void vfA0();
    virtual void vfA8(); virtual void vfB0(); virtual void vfB8(); virtual void vfC0();
    virtual void vfC8(); virtual void vfD0(); virtual void vfD8(); virtual void vfE0();
    virtual void vfE8(); virtual void vfF0(); virtual void vfF8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8();
    virtual const char* GetFormEditorID();          // 1d0

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }
    bool IsScriptLocked() const { return (m_avFlags >> 3) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values, bit 3: not for scripts)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);            // 08
    virtual float GetPermanentActorValue(const ActorValueInfo& info);   // 10
    virtual float GetBaseActorValue(const ActorValueInfo& info);        // 18
    virtual void vf20(); virtual void vf28();
    virtual void ModActorValue(uint32_t modifier, const ActorValueInfo& info, float delta);   // 30
    virtual void vf38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);   // 40
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

// stand-in: TESObjectREFR (only its actor value owner is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner m_actorValueOwner;  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ForceValue)
bool Cmd_ForceValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ActorValueInfo* info = 0;
    float value = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &info, &value))
        return false;

    if (thisObj && info) {
        if (!info->IsScriptLocked()) {
            float current = thisObj->m_actorValueOwner.GetActorValue(*info);
            thisObj->m_actorValueOwner.ModActorValue(0, *info, value - current);
        } else if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("Actor Value '%s' cannot be modified in scripts or the console.", info->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404f2b90

// @f4 0x1404f2ca0
namespace f4m_1404f2ca0 {
// Always true (a trivial override).
bool FUN_1404f2ca0()
{
    return true;
}
}   // namespace f4m_1404f2ca0

// @f4 0x1404f2cb0
namespace f4m_1404f2cb0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d1570(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f2cb0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d1570(&state, 0, 0, value);
}
}   // namespace f4m_1404f2cb0

// @f4 0x1404f2cf0
namespace f4m_1404f2cf0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d15e0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f2cf0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d15e0(&state, 0, 0, value);
}
}   // namespace f4m_1404f2cf0

// @f4 0x1404f2d30
namespace f4m_1404f2d30 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d1650(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f2d30(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d1650(&state, 0, 0, value);
}
}   // namespace f4m_1404f2d30

// @f4 0x1404f2d70
namespace f4m_1404f2d70 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d16c0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f2d70(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d16c0(&state, 0, 0, value);
}
}   // namespace f4m_1404f2d70

// @f4 0x1404f2db0
namespace f4m_1404f2db0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d1750(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f2db0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d1750(&state, 0, 0, value);
}
}   // namespace f4m_1404f2db0

// @f4 0x1404f2df0
namespace f4m_1404f2df0 {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;
struct Form;

struct ConditionContext
{
    ObjectReference* subject;
    void* parameters[11];
    uint32_t flags;
    bool swapSubjectAndTarget;
};

ConditionContext* FUN_14072a7d0(ConditionContext* context, ObjectReference* subject);
bool FUN_1404e37d0(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ObjectReference** references, uint32_t* selector);
bool FUN_1404d17e0(ConditionContext* context, const void* selector,
    const void* conditionData, float* result);

bool FUN_1404f2df0(const ConditionParameters* parameters, const uint8_t* script,
    ObjectReference* subject, ConditionSource* source, ConditionState* state,
    ObjectReference** references, float* result, uint32_t* cursor)
{
    uint32_t selector = 0;
    if (!FUN_1404e37d0(parameters, script, cursor, subject, source, state, references, &selector))
        return false;

    ConditionContext context;
    FUN_14072a7d0(&context, subject);
    const void* parsedSelector = reinterpret_cast<const void*>(static_cast<uintptr_t>(selector));
    return FUN_1404d17e0(&context, parsedSelector, 0, result);
}
}   // namespace f4m_1404f2df0

// @f4 0x1404f2e80
namespace f4m_1404f2e80 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d18a0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f2e80(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d18a0(&state, 0, 0, value);
}
}   // namespace f4m_1404f2e80

// @f4 0x1404f2ec0
namespace f4m_1404f2ec0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESActorBaseData (the ACBS flags of an actor base)
class TESActorBaseData {
public:
    void FUN_140149720(uint32_t flag, bool set, bool markChanged);  // sets or clears a base flag
};

// stand-in: TESNPC (only the actor base data is used here)
class TESNPC {
public:
    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetEssential)
bool Cmd_SetEssential_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESNPC* npc = 0;
    int32_t essential = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &npc,
            &essential))
        return false;
    if (npc) {
        const bool isEssential = essential > 0;
        TESActorBaseData* data = &npc->m_actorData;
        if (isEssential)
            data->FUN_140149720(0x800, false, true);
        data->FUN_140149720(2, isEssential, true);
    }
    return true;
}
}   // namespace f4m_1404f2ec0

// @f4 0x1404f2f90
namespace f4m_1404f2f90 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: NiPoint4
struct __declspec(align(16)) NiPoint4 {
    void Set(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }
    NiPoint4& operator=(const NiPoint4& p) { Set(p.x, p.y, p.z, p.w); return *this; }

    float x, y, z, w;
};

// stand-in: NiMatrix3
struct NiMatrix3 {
    NiPoint4 entry[3];
};

// stand-in: NiAVObject (only the local rotation is used here)
class NiAVObject {
public:
    uint8_t pad00[0x30];
    NiMatrix3 m_localRotate;            // 30
};

// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual NiAVObject* GetCurrent3D(); // 460

    void FUN_14040be70(float angle);    // sets the X angle
    void FUN_14040bf00(float angle);    // sets the Y angle
    void FUN_14040bf90(float angle);    // sets the Z angle
    NiMatrix3 FUN_140408790();          // the rotation matrix of the angles

    uint8_t pad08[0xc0 - 0x08];
    NiPoint3 m_angle;                   // c0
};

extern float DAT_1436f0e08;             // radians per degree
extern float DAT_145b5b6d0;             // the seconds the last frame took
extern float DAT_1459da0e0;             // 2 pi

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Rotate)
bool Cmd_Rotate_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    int32_t degreesPerSecond = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis, &degreesPerSecond))
        return false;
    if (thisObj) {
        NiAVObject* obj = thisObj->GetCurrent3D();
        if (obj) {
            float angle = 0.0f;
            switch (axis) {
            case 'X': angle = thisObj->m_angle.x; break;
            case 'Y': angle = thisObj->m_angle.y; break;
            case 'Z': angle = thisObj->m_angle.z; break;
            }
            angle += degreesPerSecond * DAT_1436f0e08 * DAT_145b5b6d0;
            while (angle >= DAT_1459da0e0)
                angle -= DAT_1459da0e0;
            while (!(angle >= 0.0f))
                angle += DAT_1459da0e0;
            switch (axis) {
            case 'X': thisObj->FUN_14040be70(angle); break;
            case 'Y': thisObj->FUN_14040bf00(angle); break;
            case 'Z': thisObj->FUN_14040bf90(angle); break;
            }
            obj->m_localRotate = thisObj->FUN_140408790();
        }
    }
    return true;
}
}   // namespace f4m_1404f2f90
