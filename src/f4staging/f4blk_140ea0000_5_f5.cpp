// src/f4staging/f4blk_140ea0000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140ea5ab0
namespace f4m_140ea5ab0 {
// Stand-in declarations of the classes this function touches; fields the shared headers do not have yet
// are named at their offsets.
class Actor;
class BipedAnim;
class NiPoint3;
class IPostAnimationChannelUpdateFunctor;
struct BSTSmartPointerIntrusiveRefCount;

// The engine's reference-counting pointer.
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

// What one animation graph update needs to know.
struct BSAnimationUpdateData {
    BSAnimationUpdateData(float afDeltaTime,
                          const NiPoint3* apOptionalEyePosition = NULL,
                          IPostAnimationChannelUpdateFunctor* apUpdateFunctor = NULL,
                          unsigned short ausMinUpdateBones = 0,
                          bool abForceUpdate = false,
                          bool abCanInterpolate = true,
                          bool abVisible = true,
                          bool abEnableFootIK = true)
        : fDeltaTime(afDeltaTime)
        , pOptionalEyePosition(apOptionalEyePosition)
        , pUpdateFunctor(apUpdateFunctor)
        , usMinUpdateBones(ausMinUpdateBones)
        , bForceUpdate(abForceUpdate)
        , bCanInterpolate(abCanInterpolate)
        , bVisible(abVisible)
        , bEnableFootIK(abEnableFootIK)
    {
    }

    float fDeltaTime;
    const NiPoint3* pOptionalEyePosition;
    IPostAnimationChannelUpdateFunctor* pUpdateFunctor;
    unsigned short usMinUpdateBones;
    bool bForceUpdate;
    bool bCanInterpolate;
    bool bVisible;
    bool bEnableFootIK;
};

// The animation graph variables of one holder.
class IAnimationGraphManagerHolder {
public:
    virtual void unkvf000() = 0;
    virtual void unkvf008() = 0;
    virtual void unkvf010() = 0;
    virtual void unkvf018() = 0;
    virtual void unkvf020() = 0;
    virtual void unkvf028() = 0;
    virtual void unkvf030() = 0;
    virtual void unkvf038() = 0;
    virtual void unkvf040() = 0;
    virtual void unkvf048() = 0;
    virtual void unkvf050() = 0;
    virtual void unkvf058() = 0;
    virtual void unkvf060() = 0;
    virtual void unkvf068() = 0;
    virtual void unkvf070() = 0;
    virtual void unkvf078() = 0;
    virtual void unkvf080() = 0;
    virtual void unkvf088() = 0;
    virtual void unkvf090() = 0;
    virtual bool GetGraphVariableImpl(const BSFixedString& arName, float& arValue) const = 0;

    bool GetGraphVariable(const BSFixedString& arName, float& arValue) const
    {
        return GetGraphVariableImpl(arName, arValue);
    }

    bool SetGraphVariable(const BSFixedString& arName, float afValue);
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& arData);
};

// The form and handle part of a reference, with the primary virtual table.
class TESObjectREFRBase {
public:
    virtual void unkvf000() = 0;
    virtual void unkvf008() = 0;
    virtual void unkvf010() = 0;
    virtual void unkvf018() = 0;
    virtual void unkvf020() = 0;
    virtual void unkvf028() = 0;
    virtual void unkvf030() = 0;
    virtual void unkvf038() = 0;
    virtual void unkvf040() = 0;
    virtual void unkvf048() = 0;
    virtual void unkvf050() = 0;
    virtual void unkvf058() = 0;
    virtual void unkvf060() = 0;
    virtual void unkvf068() = 0;
    virtual void unkvf070() = 0;
    virtual void unkvf078() = 0;
    virtual void unkvf080() = 0;
    virtual void unkvf088() = 0;
    virtual void unkvf090() = 0;
    virtual void unkvf098() = 0;
    virtual void unkvf0A0() = 0;
    virtual void unkvf0A8() = 0;
    virtual void unkvf0B0() = 0;
    virtual void unkvf0B8() = 0;
    virtual void unkvf0C0() = 0;
    virtual void unkvf0C8() = 0;
    virtual void unkvf0D0() = 0;
    virtual void unkvf0D8() = 0;
    virtual void unkvf0E0() = 0;
    virtual void unkvf0E8() = 0;
    virtual void unkvf0F0() = 0;
    virtual void unkvf0F8() = 0;
    virtual void unkvf100() = 0;
    virtual void unkvf108() = 0;
    virtual void unkvf110() = 0;
    virtual void unkvf118() = 0;
    virtual void unkvf120() = 0;
    virtual void unkvf128() = 0;
    virtual void unkvf130() = 0;
    virtual void unkvf138() = 0;
    virtual void unkvf140() = 0;
    virtual void unkvf148() = 0;
    virtual void unkvf150() = 0;
    virtual void unkvf158() = 0;
    virtual void unkvf160() = 0;
    virtual void unkvf168() = 0;
    virtual void unkvf170() = 0;
    virtual void unkvf178() = 0;
    virtual void unkvf180() = 0;
    virtual void unkvf188() = 0;
    virtual void unkvf190() = 0;
    virtual void unkvf198() = 0;
    virtual void unkvf1A0() = 0;
    virtual void unkvf1A8() = 0;
    virtual void unkvf1B0() = 0;
    virtual void unkvf1B8() = 0;
    virtual void unkvf1C0() = 0;
    virtual void unkvf1C8() = 0;
    virtual void unkvf1D0() = 0;
    virtual void unkvf1D8() = 0;
    virtual void unkvf1E0() = 0;
    virtual void unkvf1E8() = 0;
    virtual void unkvf1F0() = 0;
    virtual void unkvf1F8() = 0;
    virtual void unkvf200() = 0;
    virtual void unkvf208() = 0;
    virtual void unkvf210() = 0;
    virtual void unkvf218() = 0;
    virtual void unkvf220() = 0;
    virtual void unkvf228() = 0;
    virtual void unkvf230() = 0;
    virtual void unkvf238() = 0;
    virtual void unkvf240() = 0;
    virtual void unkvf248() = 0;
    virtual void unkvf250() = 0;
    virtual void unkvf258() = 0;
    virtual void unkvf260() = 0;
    virtual void unkvf268() = 0;
    virtual void unkvf270() = 0;
    virtual void unkvf278() = 0;
    virtual void unkvf280() = 0;
    virtual void unkvf288() = 0;
    virtual void unkvf290() = 0;
    virtual void unkvf298() = 0;
    virtual void unkvf2A0() = 0;
    virtual void unkvf2A8() = 0;
    virtual void unkvf2B0() = 0;
    virtual void unkvf2B8() = 0;
    virtual void unkvf2C0() = 0;
    virtual void unkvf2C8() = 0;
    virtual void unkvf2D0() = 0;
    virtual void unkvf2D8() = 0;
    virtual void unkvf2E0() = 0;
    virtual void unkvf2E8() = 0;
    virtual void unkvf2F0() = 0;
    virtual void unkvf2F8() = 0;
    virtual void unkvf300() = 0;
    virtual void unkvf308() = 0;
    virtual void unkvf310() = 0;
    virtual void unkvf318() = 0;
    virtual void unkvf320() = 0;
    virtual void unkvf328() = 0;
    virtual void unkvf330() = 0;
    virtual void unkvf338() = 0;
    virtual void unkvf340() = 0;
    virtual void unkvf348() = 0;
    virtual void unkvf350() = 0;
    virtual void unkvf358() = 0;
    virtual void unkvf360() = 0;
    virtual void unkvf368() = 0;
    virtual void unkvf370() = 0;
    virtual void unkvf378() = 0;
    virtual void unkvf380() = 0;
    virtual void unkvf388() = 0;
    virtual void unkvf390() = 0;
    virtual void unkvf398() = 0;
    virtual void unkvf3A0() = 0;
    virtual void unkvf3A8() = 0;
    virtual void unkvf3B0() = 0;
    virtual void unkvf3B8() = 0;
    virtual void unkvf3C0() = 0;
    virtual void unkvf3C8() = 0;
    virtual void unkvf3D0() = 0;
    virtual void unkvf3D8() = 0;
    virtual void unkvf3E0() = 0;
    virtual void unkvf3E8() = 0;
    virtual void unkvf3F0() = 0;
    virtual void unkvf3F8() = 0;
    virtual void unkvf400() = 0;
    virtual void unkvf408() = 0;
    virtual void unkvf410() = 0;
    virtual void unkvf418() = 0;
    virtual void unkvf420() = 0;
    virtual void unkvf428() = 0;
    virtual void unkvf430() = 0;
    virtual void unkvf438() = 0;
    virtual void unkvf440() = 0;
    virtual void unkvf448() = 0;
    virtual void unkvf450() = 0;
    virtual void unkvf458() = 0;
    virtual void unkvf460() = 0;
    virtual void unkvf468() = 0;
    virtual void unkvf470() = 0;
    virtual void unkvf478() = 0;
    virtual void unkvf480() = 0;
    virtual void unkvf488() = 0;
    virtual void unkvf490() = 0;
    virtual void unkvf498() = 0;
    virtual void unkvf4A0() = 0;
    virtual void unkvf4A8() = 0;
    virtual void unkvf4B0() = 0;
    virtual void unkvf4B8() = 0;
    virtual void unkvf4C0() = 0;
    virtual void unkvf4C8() = 0;
    virtual void unkvf4D0() = 0;
    virtual void unkvf4D8() = 0;
    virtual void unkvf4E0() = 0;
    virtual void unkvf4E8() = 0;
    virtual void unkvf4F0() = 0;
    virtual void unkvf4F8() = 0;
    virtual void unkvf500() = 0;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(
        bool abFirstPerson) const = 0;

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
public:
    const BSAnimationUpdateData& SetupAnimationUpdateDataForReference(BSAnimationUpdateData& arData);

protected:
    bool UpdateWeaponAnimations(
        const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped,
        const BSAnimationUpdateData& arData);

public:
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
};

// What an actor is doing right now.
struct IMovementInterface {
    virtual void unkvf000() = 0;
};

struct IMovementState : public IMovementInterface {
};

class ActorState : public IMovementState {
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class MagicTarget {
public:
    virtual void unkvf000() = 0;

    uint64_t unk008;
    uint64_t unk010;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    uint64_t unk138;
    uint64_t unk140;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
};

// The gun states an actor's weapon can be in.
enum GUN_STATE {
    kGunStateFireSighted = 6,
    kGunStateReloadSighted = 8
};

class CombatFormulas {
public:
    static float CalculateAimCrippleWobble(const Actor& arActor);
    static float CalculateAimModelWobble(Actor& arActor);
};

class PlayerCharacter : public Actor {
public:
    virtual void UpdateAnimation(float afDelta);

    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint32_t CharGenHUDMode;
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    bool bStaminaTutorialShown : 1;
    bool bGoToJailQueued : 1;
    bool bDoorAutosaveQueued : 1;
    bool bSprintToggled : 1;
    bool bUseHighSpeedLoading : 1;
    bool bSceneActionActive : 1;
    bool bSayingHello : 1;
    bool bDisabledRadio : 1;
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
    bool bIdleChatter : 1;
    bool bSwitchingPerspectives : 1;
    bool bOnElevator : 1;
    bool bSayCommandResponse : 1;
    bool bInLooksMenu : 1;
    bool bPlayingTimeFrozen : 1;
    bool bEverModded : 1;
};

extern PlayerCharacter* DAT_145aa4388;
extern BSFixedString DAT_1458d5348;
extern BSFixedString DAT_1458d5350;
extern BSFixedString DAT_1458d5358;
extern float DAT_143729d80;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// The per-thread allocation context, restored when the scope ends.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext)
        : uiPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 0x140ea5ab0
void PlayerCharacter::UpdateAnimation(float afDelta)
{
    PlayerCharacter* pPlayer = DAT_145aa4388;
    pPlayer->SetGraphVariable(DAT_1458d5358, CombatFormulas::CalculateAimCrippleWobble(*pPlayer));

    if (nGunState == kGunStateFireSighted || nGunState == kGunStateReloadSighted) {
        DAT_145aa4388->SetGraphVariable(
            DAT_1458d5348,
            bUsingScopeWithOverlay ? CombatFormulas::CalculateAimModelWobble(*DAT_145aa4388) : 0.0f);

        float fcurrentWobbleSpeed = 1.0f;
        DAT_145aa4388->GetGraphVariable(DAT_1458d5350, fcurrentWobbleSpeed);
        if (bSteadyingWeapon) {
            float fFadedOut = fcurrentWobbleSpeed - DAT_143729d80 * afDelta;
            fcurrentWobbleSpeed = fFadedOut < 0.0f ? 0.0f : fFadedOut;
        } else {
            float fFadedIn = fcurrentWobbleSpeed + DAT_143729d80 * afDelta;
            fcurrentWobbleSpeed = fFadedIn > 1.0f ? 1.0f : fFadedIn;
        }
        DAT_145aa4388->SetGraphVariable(DAT_1458d5350, fcurrentWobbleSpeed);
    }

    MemoryContextScope contextScope(0x73);
    BSAnimationUpdateData updateData(afDelta);
    if (UpdateAnimationGraphManager(SetupAnimationUpdateDataForReference(updateData))) {
        updateData.pUpdateFunctor = NULL;
        UpdateWeaponAnimations(GetBiped(true), updateData);
        UpdateWeaponAnimations(GetBiped(false), updateData);
    }
}
}   // namespace f4m_140ea5ab0
