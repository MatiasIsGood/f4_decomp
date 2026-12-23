// src/f4staging/f4blk_140650000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x14065c0c0
namespace f4m_14065c0c0 {
enum RACE_SIZE {
    RACE_SIZE_SMALL = 0,
    RACE_SIZE_MEDIUM = 1,
    RACE_SIZE_LARGE = 2,
    RACE_SIZE_EXTRALARGE = 3,
};

extern SettingT<GameSettingCollection> fSneakMaxDistance;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult;
extern SettingT<GameSettingCollection> fSneakFlyingDistanceMult;
extern SettingT<GameSettingCollection> fSneakDetectionSizeSmall;
extern SettingT<GameSettingCollection> fSneakDetectionSizeNormal;
extern SettingT<GameSettingCollection> fSneakDetectionSizeLarge;
extern SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge;
extern SettingT<GameSettingCollection> fSneakLargeActorDistanceMult;

class AiFormulas {
public:
    static float GetDetectionDistance(RACE_SIZE aeTargetSize, bool abExterior, bool abFlying, bool abTargetObserved);
};

// src: PC_PDB_2019 0x14065c0c0
float AiFormulas::GetDetectionDistance(RACE_SIZE aeTargetSize, bool abExterior, bool abFlying, bool abTargetObserved) {
    float fDistance = fSneakMaxDistance.uValue.f;
    if (abExterior) {
        fDistance *= fSneakExteriorDistanceMult.uValue.f;
    }
    fDistance *= abTargetObserved ? fSneakTargetObservedDistanceMult.uValue.f : 1.0f;
    fDistance *= abFlying ? fSneakFlyingDistanceMult.uValue.f : 1.0f;

    float fSizeMult;
    switch (aeTargetSize) {
    case RACE_SIZE_SMALL:
        fSizeMult = fSneakDetectionSizeSmall.uValue.f;
        break;
    case RACE_SIZE_MEDIUM:
        fSizeMult = fSneakDetectionSizeNormal.uValue.f;
        break;
    case RACE_SIZE_LARGE:
        fSizeMult = fSneakDetectionSizeLarge.uValue.f;
        break;
    case RACE_SIZE_EXTRALARGE:
        fSizeMult = fSneakDetectionSizeVeryLarge.uValue.f;
        break;
    default:
        return fDistance;
    }
    if (fSizeMult > 1.0f) {
        fDistance *= fSneakLargeActorDistanceMult.uValue.f * fSizeMult;
    }
    return fDistance;
}
}   // namespace f4m_14065c0c0

// @f4 0x14065c160
namespace f4m_14065c160 {
class Actor;
class BGSLightingTemplate;

// src: PC_PDB_2019 0x1410287b0
class CombatGroup
{
public:
    bool GetTargetObserved(Actor* apTarget) const;
};

// src: reasoned layout, with the interior flag in the cell record.
class TESObjectCELL
{
    std::aligned_storage<0x40, 8>::type cellForm;

public:
    enum CellFlag
    {
        kInterior = 1
    };
    unsigned short sCellFlags;
};

// src: reasoned layout, with the lighting template used for interior lighting.
class TESWorldSpace
{
    std::aligned_storage<0x190, 8>::type worldSpaceData;

public:
    BGSLightingTemplate* pLightingTemplate;
};

// src: PDB 1.10.155
enum RACE_SIZE : int;

struct RACE_DATA
{
    std::aligned_storage<0x2C, 4>::type raceAttributes;
    RACE_SIZE eRaceSize;
};

class TESRace
{
    std::aligned_storage<0x180, 8>::type raceForm;

public:
    RACE_DATA Data;
};

// src: reasoned declaration for virtual slots whose signatures are unrecovered.
template <unsigned int Count>
class ActorVirtualSlots : public ActorVirtualSlots<Count - 1>
{
    virtual void UnidentifiedVirtual(ActorVirtualSlots<Count>*) = 0;
};

template <>
class ActorVirtualSlots<0>
{};

// src: PC_PDB_2019 0x14040f290, 0x14040f620
class TESObjectREFR : public ActorVirtualSlots<242>
{
    std::aligned_storage<0xB0, 8>::type referenceData;

public:
    TESWorldSpace* GetWorldspace();
    float GetDistanceFromReference(const TESObjectREFR* apReference, bool abIgnoreWorldSpace,
                                   bool abIgnoreZ) const;

    TESObjectCELL* pParentCell;

private:
    std::aligned_storage<0x50, 8>::type referenceRuntimeData;
};

// src: PDB 1.10.155
class ActorState
{
    void* stateVtable;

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
    unsigned int nActionState;
};

// src: PC_PDB_2019 0x14065c160
class Actor : public TESObjectREFR
{
    std::aligned_storage<0x18, 8>::type magicTarget;

public:
    virtual CombatGroup* GetCombatGroup();

    ActorState actorState;

private:
    std::aligned_storage<0x2E0, 8>::type actorData;

public:
    TESRace* pRace;
};

// src: PC_PDB_2019 0x14065c0c0, 0x14065c160
class AiFormulas
{
public:
    static float GetDetectionDistance(RACE_SIZE aeRaceSize, bool abExterior, bool abFlying,
                                      bool abTargetObserved);
    static float CalculateDetectionDistanceAttenuation(Actor* apActor, Actor* apTarget);
};

extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;

// src: reasoned name for the exterior detection rules.
static inline bool IsExteriorForDetection(Actor* apTarget)
{
    TESObjectCELL* pParentCell = apTarget->pParentCell;
    bool bExterior;
    if (pParentCell)
        bExterior = (pParentCell->sCellFlags & TESObjectCELL::kInterior) == 0;
    else
        bExterior = true;
    if (bExterior) {
        TESWorldSpace* pWorldSpace = apTarget->GetWorldspace();
        bExterior = !pWorldSpace || !pWorldSpace->pLightingTemplate;
    }

    return bExterior;
}

// src: PC_PDB_2019 0x14065c160
float AiFormulas::CalculateDetectionDistanceAttenuation(Actor* apActor, Actor* apTarget)
{
    CombatGroup* pCombatGroup;
    float fDetectionDistance =
        GetDetectionDistance(apTarget->pRace->Data.eRaceSize, IsExteriorForDetection(apTarget),
                             (apActor->actorState.nFlyState != 0 && apActor->actorState.nFlyState != 5) ||
         (apTarget->actorState.nFlyState != 0 && apTarget->actorState.nFlyState != 5),
                             (pCombatGroup = apActor->GetCombatGroup()) && pCombatGroup->GetTargetObserved(apTarget));
    float fDistance = apActor->GetDistanceFromReference(apTarget, false, false);
    float fAttenuation = (fDetectionDistance - fDistance) / fDetectionDistance;
    if (!(fAttenuation > 0.0f))
        fAttenuation = 0.0f;
    return powf(fAttenuation, fSneakDistanceAttenuationExponent.uValue.f);
}
}   // namespace f4m_14065c160

// @f4 0x14065c2b0
namespace f4m_14065c2b0 {
class TESWorldSpace;

struct LoadedData_14065c2b0
{
    uint8_t unk00[0x40];
    uint8_t loaded3D : 1; // 0x40 bit 0
    uint8_t unk40_1 : 7;
};

// src: Bethesda's TESObjectREFR (GetWorldspace is a named function)
class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();
    bool FUN_14065c2b0();

    uint8_t               unk000[0xb8];
    LoadedData_14065c2b0* loaded; // 0xb8
};

struct WorldSpace_14065c2b0
{
    uint8_t unk000[0x190];
    void*   unk190; // 0x190
};

bool TESObjectREFR::FUN_14065c2b0()
{
    bool result = true;
    if (loaded)
    {
        result = !loaded->loaded3D;
    }
    if (result)
    {
        WorldSpace_14065c2b0* world = (WorldSpace_14065c2b0*)GetWorldspace();
        result = !world || !world->unk190;
    }
    return result;
}
}   // namespace f4m_14065c2b0

// @f4 0x14065cb60
namespace f4m_14065cb60 {
enum SOUND_LEVEL { SOUND_LEVEL_LOUD, SOUND_LEVEL_NORMAL, SOUND_LEVEL_SILENT, SOUND_LEVEL_VERY_LOUD, SOUND_LEVEL_QUIET };

extern Setting DAT_143719a68;
extern Setting DAT_143719a50;
extern Setting DAT_143719a20;
extern Setting DAT_143719a80;
extern Setting DAT_143719a38;

class AiFormulas
{
public:
    static int GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult);
};

// src: PC_PDB_2019 0x14065cb60
int AiFormulas::GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult)
{
    int iValue = 0;
    switch (aeSoundLevel)
    {
    case 0: iValue = DAT_143719a68.uValue.i; break;
    case 1: iValue = DAT_143719a50.uValue.i; break;
    case 2: iValue = DAT_143719a20.uValue.i; break;
    case 3: iValue = DAT_143719a80.uValue.i; break;
    case 4: iValue = DAT_143719a38.uValue.i; break;
    }
    return (int)(iValue * afSoundLevelMult);
}
}   // namespace f4m_14065cb60

// @f4 0x14065cd20
namespace f4m_14065cd20 {
extern float DAT_14371a730;
extern float DAT_14371a748;
extern float DAT_14371a760;
extern void* DAT_145aa4388;

class Counted_14065cd20
{
public:
    virtual ~Counted_14065cd20();
    volatile long refCount;     // 0x08
};

class Handle_FUN_1402f7b50
{
public:
    Handle_FUN_1402f7b50(void* source, void* flags) throw();
    ~Handle_FUN_1402f7b50() throw()
    {
        Counted_14065cd20* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }

    void* unused;
    Counted_14065cd20* object;  // 0x08
};

void FUN_140560d00(uint32_t id, void* context, Handle_FUN_1402f7b50* handle, float* value) throw();

float FUN_14065cd20(uint32_t kind, void* source)
{
    float value = 0.0f;
    switch (kind)
    {
    case 1:
    case 4:
        value = DAT_14371a730;
        break;
    case 2:
        value = DAT_14371a748;
        break;
    case 3:
        value = DAT_14371a760;
        break;
    }
    Handle_FUN_1402f7b50 handle(source, 0);
    FUN_140560d00(0x79, DAT_145aa4388, &handle, &value);
    return value;
}
}   // namespace f4m_14065cd20

// @f4 0x14065cf60
namespace f4m_14065cf60 {
enum RACE_SIZE { RACE_SIZE_SMALL, RACE_SIZE_MEDIUM, RACE_SIZE_LARGE, RACE_SIZE_EXTRALARGE };

extern float DAT_143719f80;  // fWaterKnockdownSizeSmall
extern float DAT_143719f98;  // fWaterKnockdownSizeNormal
extern float DAT_143719fb0;  // fWaterKnockdownSizeLarge
extern float DAT_143719fc8;  // fWaterKnockdownSizeHuge
extern const float DAT_142c48d60;  // 1.0f

namespace AiFormulas
{
	float GetWaterKnockdownMult(RACE_SIZE aeSize);

	// src: PC_PDB_2019 0x14065cf60
	float GetWaterKnockdownMult(RACE_SIZE aeSize)
	{
		float fMult = DAT_142c48d60;
		switch (aeSize) {
		case RACE_SIZE_SMALL:
			fMult = DAT_143719f80;
			break;
		case RACE_SIZE_MEDIUM:
			fMult = DAT_143719f98;
			break;
		case RACE_SIZE_LARGE:
			fMult = DAT_143719fb0;
			break;
		case RACE_SIZE_EXTRALARGE:
			fMult = DAT_143719fc8;
			break;
		}
		return fMult;
	}
}
}   // namespace f4m_14065cf60

// @f4 0x14065cfb0
namespace f4m_14065cfb0 {
extern "C" float DAT_14371c170;
extern "C" float DAT_14371c158;

extern "C" float FUN_14065cfb0(float scalar)
{
    float half = DAT_14371c170;
    float threshold = DAT_14371c158;

    float diff = scalar - threshold;
    float product = half * scalar;

    if (product > diff)
    {
        return product;
    }

    return diff;
}
}   // namespace f4m_14065cfb0

// @f4 0x14065cfe0
namespace f4m_14065cfe0 {
// Does nothing (an empty override or callback).
void FUN_14065cfe0()
{
}
}   // namespace f4m_14065cfe0

// @f4 0x14065cff0
namespace f4m_14065cff0 {
extern const float DAT_14371c1a0;
extern const float DAT_142c4b1a0;

float FUN_14065cff0(float value)
{
    return (DAT_142c4b1a0 * DAT_14371c1a0) + value;
}
}   // namespace f4m_14065cff0
