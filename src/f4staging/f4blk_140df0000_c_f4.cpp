// src/f4staging/f4blk_140df0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dfcc00
namespace f4m_140dfcc00 {
// Actor::GetAttackReach: the actor's melee reach with a weapon (the race's unarmed weapon when none), scaled.

class TESForm;
class TESRace;
class TESObjectWEAP;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long iRefCount;    // 08
};

class TESObjectWEAP_InstanceData : public TBO_InstanceData
{
public:
    float QReach() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0xcc); }
};

class TESObjectWEAP
{
public:
    float QReach() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x264); }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;                   // 00
    TBO_InstanceData* pInstanceData;    // 08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}

    T* QObject() const { return reinterpret_cast<T*>(pObject); }
};

class TESRace
{
public:
    TESObjectWEAP* QUnarmedWeapon() const { return *reinterpret_cast<TESObjectWEAP* const*>(reinterpret_cast<const char*>(this) + 0x5f8); }
};

extern TESObjectWEAP* DAT_1459d6f70;    // the default unarmed weapon
extern class Actor* DAT_1459d6fd0;      // the player
extern float DAT_143726d80;
extern float DAT_143726c00;

struct VATSState
{
    uint64_t uiUnk00[8];
    int iMode;                          // 40
};
extern VATSState* DAT_1458e2a30;

class CombatFormulas
{
public:
    static float CalcWeaponReach(float afReach);
};

class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual TESRace* GetVisualsRace() const;

    float GetScale() const;
};

class ActorState
{
public:
    virtual ~ActorState();

    uint32_t uiFlags1;                  // 08
    uint32_t uiFlags2;                  // 0C
};

class Actor : public TESObjectREFR
{
public:
    float GetAttackReach(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;

    TESObjectWEAP* GetUnarmedWeapon() const
    {
        TESObjectWEAP* pWeapon = GetVisualsRace()->QUnarmedWeapon();
        return pWeapon ? pWeapon : DAT_1459d6f70;
    }

    const ActorState* QActorState() const { return reinterpret_cast<const ActorState*>(reinterpret_cast<const char*>(this) + 0x128); }
};

// src: PC_PDB_2019 0x140dfcc00
float Actor::GetAttackReach(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const
{
    float fReach;
    if ((QActorState()->uiFlags1 & 0x0E000000) == 0x0C000000)
    {
        fReach = DAT_143726d80;
    }
    else
    {
        BGSObjectInstanceT<TESObjectWEAP> kWeapon(arWeapon.pObject
            ? arWeapon
            : BGSObjectInstanceT<TESObjectWEAP>((TESForm*)GetUnarmedWeapon(), 0));
        fReach = CombatFormulas::CalcWeaponReach(kWeapon.pInstanceData
            ? static_cast<TESObjectWEAP_InstanceData*>(kWeapon.pInstanceData)->QReach()
            : kWeapon.QObject()->QReach());
    }
    fReach *= GetScale();
    if (this == DAT_1459d6fd0 && DAT_1458e2a30->iMode == 1)
        fReach *= DAT_143726c00;
    return fReach;
}
}   // namespace f4m_140dfcc00
