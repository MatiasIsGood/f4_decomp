// src/f4staging/f4blk_140e00000_4_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiPoint2.h"

// @f4 0x140e045e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e045e0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESForm;
class TBO_InstanceData;
class Actor;

enum ACTOR_STANCE { ACTOR_STANCE_DEFAULT };
enum ACTOR_STANCE_MODIFIER { ACTOR_STANCE_MODIFIER_DEFAULT };
enum ACTOR_STANCE_LOCATION { ACTOR_STANCE_LOCATION_DEFAULT };

class BGSEquipIndex { public: unsigned int uiIndex; };
class ActorStance { public: unsigned char ucStance; unsigned char ucStanceModifier; bool bMirrored; };

class TBO_InstanceData { public: virtual void DeleteThis(unsigned int); volatile long uiRefCount; };
class EquippedItemData { public: virtual ~EquippedItemData(); virtual void DeleteThis(); volatile long uiRefCount; };

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T> class AnimationStanceFireLocationData {
public:
    T kDefault;
    char cCountX;
    char cCountY;
    float fMinX;
    float fMinY;
    float fStepX;
    float fStepY;
    T* pGrid;
};

class EquippedWeaponData : public EquippedItemData {
public:
    const AnimationStanceFireLocationData<NiPoint3>* GetFireLocationData(unsigned int auiStanceKey) const;
};

class EquippedWeapon {
public:
    EquippedWeapon() : kInstance(0, 0), pEquipSlot(0), spData(0) { kEquipIndex.uiIndex = 0xffffffff; }
    ~EquippedWeapon() {
        EquippedItemData* pData = spData;
        if (pData) {
            long lOld = _InterlockedExchangeAdd(&pData->uiRefCount, -1) - 1;
            if (lOld == 0) pData->DeleteThis();
        }
        TBO_InstanceData* pInstance = kInstance.spInstanceData;
        if (pInstance && _InterlockedDecrement(&pInstance->uiRefCount) == 0) pInstance->DeleteThis(1);
    }
    BGSObjectInstance kInstance;
    void* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedWeaponData* spData;
};

class AIProcess {
public:
    bool GetEquippedWeapon(BGSEquipIndex aeIndex, EquippedWeapon& arWeapon) const;
};

class Actor {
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
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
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
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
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
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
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
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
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
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void Unk5b8();
    virtual void Unk5c0();
    virtual void Unk5c8();
    virtual void Unk5d0();
    virtual void Unk5d8();
    virtual void Unk5e0();
    virtual void Unk5e8();
    virtual void Unk5f0();
    virtual void Unk5f8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648();
    virtual void Unk650();
    virtual void Unk658();
    virtual void Unk660();
    virtual void Unk668();
    virtual void Unk670();
    virtual void Unk678();
    virtual void Unk680();
    virtual void Unk688();
    virtual void Unk690();
    virtual void Unk698();
    virtual void Unk6a0();
    virtual void Unk6a8();
    virtual void Unk6b0();
    virtual void Unk6b8();
    virtual void Unk6c0();
    virtual void Unk6c8();
    virtual void Unk6d0();
    virtual void Unk6d8();
    virtual void Unk6e0();
    virtual float GetFireHeightOffset() const;
    bool GetFireLocationOffset(BGSEquipIndex aEquipIndex, ActorStance const& arStance, NiPoint2 const& arAimAngles, NiPoint3& arFireLocationOffset) const;
    ActorStance GetFullStance() const;
    float GetStanceLocationHeight(ACTOR_STANCE_LOCATION aeLocation, const ActorStance& arStance) const;
    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060;
    uint64_t unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0;
    uint64_t unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120;
    uint64_t unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;
    uint64_t unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0;
    uint64_t unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240;
    uint64_t unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0;
    uint64_t unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    AIProcess* pCurrentProcess;
};

class PlayerCharacter {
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
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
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
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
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
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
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
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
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
    virtual bool IsInThirdPersonView() const;
};

unsigned int GetStanceKey(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeModifier);
namespace ActorUtils { void ApplyActorRotation(const NiPoint3& arRotation, NiPoint3& arPoint); }

extern const float DAT_143794574;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern Actor* DAT_1459d6fd0;
template <class T> class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

extern NiPointer<PlayerCharacter> DAT_145aa4388;

template <class T> inline T Clamp(T aValue, T aMin, T aMax)
{
    if (aValue > aMax) return aMax;
    if (aValue < aMin) return aMin;
    return aValue;
}

template <class T> inline T Min(T aA, T aB) { return aA < aB ? aA : aB; }

template <class T> inline T Lerp(const T& aStart, const T& aEnd, float afT) { return aStart * (1.0f - afT) + aEnd * afT; }

// src: PC_PDB_2019 0x140e045e0
bool Actor::GetFireLocationOffset(BGSEquipIndex aEquipIndex, ActorStance const& arStance, NiPoint2 const& arAimAngles, NiPoint3& arFireLocationOffset) const
{
    arFireLocationOffset.x = NiPoint3::ZERO.x;
    arFireLocationOffset.y = DAT_145c08da4;
    arFireLocationOffset.z = DAT_145c08da8;
    bool bResult = false;
    EquippedWeapon equippedWeapon;
    if (pCurrentProcess && pCurrentProcess->GetEquippedWeapon(aEquipIndex, equippedWeapon)) {
        unsigned int uiStanceKey = GetStanceKey((ACTOR_STANCE)arStance.ucStance, (ACTOR_STANCE_MODIFIER)arStance.ucStanceModifier);
        const AnimationStanceFireLocationData<NiPoint3>* pData = equippedWeapon.spData->GetFireLocationData(uiStanceKey);
        if (pData) {
            float fMirror = arStance.bMirrored ? -1.0f : 1.0f;
            if (pData->cCountX > 0 && pData->cCountY > 0) {
                float fX = (fMirror * arAimAngles.x * DAT_143794574 - pData->fMinX) / pData->fStepX;
                float fY = (-(DAT_143794574 * arAimAngles.y) - pData->fMinY) / pData->fStepY;
                int iMaxY = pData->cCountY - 1;
                int iY = (int)fY;
                if (iY > iMaxY) iY = iMaxY; else if (iY < 0) iY = 0;
                int iMaxX = pData->cCountX - 1;
                int iX = (int)fX;
                if (iX > iMaxX) iX = iMaxX; else if (iX < 0) iX = 0;
                char cY = (char)iY;
                int cX = (char)iX;
                int iNextY = cY + 1;
                int iNextX = cX + 1;
                char cX1 = (char)Min(iNextX, iMaxX);
                char cY1 = (char)Min(iNextY, iMaxY);
                float fFracY = Clamp(fY - cY, 0.0f, 1.0f);
                float fFracX = Clamp(fX - cX, 0.0f, 1.0f);
                const NiPoint3* pGrid = pData->pGrid;
                const NiPoint3& kP00 = pGrid[(unsigned int)(cX * pData->cCountY + cY)];
                const NiPoint3& kP01 = pGrid[(unsigned int)(cX * pData->cCountY + cY1)];
                int iRow1 = cX1 * pData->cCountY;
                const NiPoint3& kP10 = pGrid[(unsigned int)(iRow1 + cY)];
                const NiPoint3& kP11 = pGrid[(unsigned int)(iRow1 + cY1)];
                NiPoint3 kLow = Lerp(kP00, kP10, fFracX);
                NiPoint3 kHigh = Lerp(kP01, kP11, fFracX);
                arFireLocationOffset = Lerp(kLow, kHigh, fFracY);
            } else if (this == DAT_1459d6fd0 && !DAT_145aa4388->IsInThirdPersonView()) {
                float fHeight = GetStanceLocationHeight(ACTOR_STANCE_LOCATION_DEFAULT, GetFullStance());
                arFireLocationOffset = NiPoint3(pData->kDefault.x, pData->kDefault.y, pData->kDefault.z - fHeight);
                ActorUtils::ApplyActorRotation(NiPoint3(arAimAngles.y, 0.0f, arAimAngles.x), arFireLocationOffset);
                arFireLocationOffset.z += GetFireHeightOffset();
            } else {
                arFireLocationOffset = pData->kDefault;
            }
            arFireLocationOffset.x *= fMirror;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140e045e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
