// src/f4staging/f4blk_140660000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <xmmintrin.h>

// @f4 0x1406601f0
namespace f4m_1406601f0 {
uint64_t FUN_140660220(uint32_t, uint64_t, uint32_t, uint64_t);

extern float DAT_143729198;

uint64_t FUN_1406601f0(uint64_t arg1, uint64_t arg2, float arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x140);
    if (!(value1 == 0)) {
        const float value2 = DAT_143729198;
        if (!(!(arg3 > value2))) {
            return FUN_140660220(0, arg1, value1, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1406601f0

// @f4 0x140660220
namespace f4m_140660220 {
class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();
    ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESActorBase {
public:
    uint8_t unk00[0x1ac];
    int iLevel;
};

class Actor {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void vfunc58();
    virtual void vfunc59();
    virtual void vfunc60();
    virtual void vfunc61();
    virtual void vfunc62();
    virtual void vfunc63();
    virtual void vfunc64();
    virtual void vfunc65();
    virtual void vfunc66();
    virtual void vfunc67();
    virtual void vfunc68();
    virtual void vfunc69();
    virtual void vfunc70();
    virtual void vfunc71();
    virtual void vfunc72();
    virtual void vfunc73();
    virtual void vfunc74();
    virtual void vfunc75();
    virtual void vfunc76();
    virtual void vfunc77();
    virtual void vfunc78();
    virtual void vfunc79();
    virtual void vfunc80();
    virtual void vfunc81();
    virtual void vfunc82();
    virtual void vfunc83();
    virtual void vfunc84();
    virtual void vfunc85();
    virtual void vfunc86();
    virtual void vfunc87();
    virtual void vfunc88();
    virtual void vfunc89();
    virtual void vfunc90();
    virtual void vfunc91();
    virtual void vfunc92();
    virtual void vfunc93();
    virtual void vfunc94();
    virtual void vfunc95();
    virtual void vfunc96();
    virtual void vfunc97();
    virtual void vfunc98();
    virtual void vfunc99();
    virtual void vfunc100();
    virtual void vfunc101();
    virtual void vfunc102();
    virtual void vfunc103();
    virtual void vfunc104();
    virtual void vfunc105();
    virtual void vfunc106();
    virtual void vfunc107();
    virtual void vfunc108();
    virtual void vfunc109();
    virtual void vfunc110();
    virtual void vfunc111();
    virtual void vfunc112();
    virtual void vfunc113();
    virtual void vfunc114();
    virtual void vfunc115();
    virtual void vfunc116();
    virtual void vfunc117();
    virtual void vfunc118();
    virtual void vfunc119();
    virtual void vfunc120();
    virtual void vfunc121();
    virtual void vfunc122();
    virtual void vfunc123();
    virtual void vfunc124();
    virtual void vfunc125();
    virtual void vfunc126();
    virtual void vfunc127();
    virtual void vfunc128();
    virtual void vfunc129();
    virtual void vfunc130();
    virtual void vfunc131();
    virtual void vfunc132();
    virtual void vfunc133();
    virtual void vfunc134();
    virtual void vfunc135();
    virtual void vfunc136();
    virtual void vfunc137();
    virtual void vfunc138();
    virtual void vfunc139();
    virtual void vfunc140();
    virtual void vfunc141();
    virtual void vfunc142();
    virtual void vfunc143();
    virtual void vfunc144();
    virtual TESActorBase* GetActorBase() throw();
};

class ActorValueOwner {
public:
    virtual void vfunc00();
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        kModStaggerTarget = 0x21,
        kModStaggerAttacker = 0x22
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};

enum STAGGER_MAGNITUDE {
    kStaggerNone = 0,
    kStaggerLarge = 4
};

class CombatFormulas {
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude);
};

static inline Actor* ActorFromOwner(ActorValueOwner* apOwner)
{
    return apOwner ? (Actor*)((char*)apOwner - 0x58) : 0;
}

// src: PC_PDB_2019 0x140660220
STAGGER_MAGNITUDE CombatFormulas::CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude)
{
    Actor* attacker = ActorFromOwner(apAttacker);
    Actor* target = ActorFromOwner(apTarget);
    int attackerLevel = attacker ? attacker->GetActorBase()->iLevel : 1;
    aiStaggerMagnitude += attackerLevel;
    int targetLevel = target ? target->GetActorBase()->iLevel : 1;
    float ftempMagnitude = (float)(aiStaggerMagnitude - targetLevel);
    BGSObjectInstance attackerInstance((TESForm*)attacker, 0);
    BGSObjectInstance targetInstance((TESForm*)target, 0);
    if (attackerInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerAttacker, (Actor*)attackerInstance.pObject, &targetInstance, &ftempMagnitude);
    if (targetInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerTarget, (Actor*)targetInstance.pObject, &attackerInstance, &ftempMagnitude);
    int result = (int)ftempMagnitude;
    if (result > 4)
        result = 4;
    else if (result < 0)
        result = 0;
    return (STAGGER_MAGNITUDE)result;
}
}   // namespace f4m_140660220

// @f4 0x140660370
namespace f4m_140660370 {
extern const float DAT_142c48d60;
extern float DAT_143728d60;
extern float DAT_143728d78;
extern float DAT_143729c90;
extern float DAT_143729ca8;
extern float DAT_143729cc0;

class Actor;
class ActorValueOwner;
class BGSEquipSlot;
class BGSKeyword;
class SpellItem;
class TESForm;
class TESObjectWEAP;

// src: PDB 1.10.155
class TBO_InstanceData
{
public:
	virtual void Release(int a_delete);
	long iRefCount;  // 08
};

// src: PDB 1.10.155
template <class T>
class BSTSmartPointer
{
public:
	T* pPtr;  // 00
};

// src: PDB 1.10.155
class BGSObjectInstance
{
public:
	TESForm* pObject;                                  // 00
	BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 08
};

// src: PDB 1.10.155
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PDB 1.10.155
class NiRefObject
{
public:
	virtual void dtr_NiRefObject();
	long iRefCount;  // 08
};

// src: PDB 1.10.155
struct AttackData
{
	float fDamageMult;            // 00
	float fAttackChance;          // 04
	SpellItem* pAttackSpell;      // 08
	unsigned int uiFlags;         // 10
	float fAttackAngle;           // 14
	float fStrikeAngle;           // 18
	int iStaggerOffset;           // 1C
	BGSKeyword* pAttackType;      // 20
	float fKnockdown;             // 28
	float fRecoveryTime;          // 2C
	float fActionPointsMult;      // 30
};

// src: PDB 1.10.155
class BGSAttackData : public NiRefObject
{
public:
	BSFixedString Event;               // 10
	AttackData Data;                   // 18
	BGSEquipSlot* pWeaponEquipSlot;    // 50
	BGSEquipSlot* pRequiredEquipSlot;  // 58
};

extern "C" float FUN_14016a290(TESForm* apObject, TBO_InstanceData* apInstanceData);
extern "C" const BGSObjectInstanceT<TESObjectWEAP>* FUN_140dffd80(Actor* apActor, BGSObjectInstanceT<TESObjectWEAP>* apResult);
extern "C" void FUN_1402f7bf0(BGSObjectInstance* apInstance, const BGSObjectInstanceT<TESObjectWEAP>* apWeapon);
extern "C" void FUN_140560d00(int aiEntryPoint, Actor* apActor, const BGSObjectInstance* apInstance, float* apValue);

static inline void ReleaseInstanceData(TBO_InstanceData* apInstanceData)
{
	if (apInstanceData != nullptr && _InterlockedDecrement(&apInstanceData->iRefCount) == 0)
		apInstanceData->Release(1);
}

struct CombatFormulas
{
	// src: PC_PDB_2019 0x140660370
	static float CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

float CombatFormulas::CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
	float fActionPoints = 0.0f;

	// ActorValueOwner is a base subobject at offset 0x58 inside Actor
	Actor* pActor = apActor != nullptr ? reinterpret_cast<Actor*>(reinterpret_cast<char*>(apActor) - 0x58) : nullptr;

	if (((unsigned char)(apAttackData->Data.uiFlags >> 1) & 1) != 0)
	{
		if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
			fActionPoints = DAT_143728d78;
		else
			fActionPoints = DAT_143728d60;
	}
	else if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
	{
		BGSObjectInstanceT<TESObjectWEAP> weaponInstance;
		BGSObjectInstance unarmedInstance;

		float fFormWeight = FUN_14016a290(arWeapon.pObject, arWeapon.spInstanceData.pPtr);
		fFormWeight = fFormWeight > 0.0f ? fFormWeight : DAT_142c48d60;
		fActionPoints = (DAT_143729ca8 * fFormWeight + DAT_143729c90) * DAT_143729cc0;

		const BGSObjectInstanceT<TESObjectWEAP>* pUnarmedWeapon = FUN_140dffd80(pActor, &weaponInstance);
		FUN_1402f7bf0(&unarmedInstance, pUnarmedWeapon);
		ReleaseInstanceData(weaponInstance.spInstanceData.pPtr);

		const BGSObjectInstance* pInstance = &unarmedInstance;
		if (arWeapon.pObject != nullptr)
			pInstance = &arWeapon;

		FUN_140560d00(27, pActor, pInstance, &fActionPoints);

		ReleaseInstanceData(unarmedInstance.spInstanceData.pPtr);
	}

	return fActionPoints * apAttackData->Data.fActionPointsMult;
}
}   // namespace f4m_140660370

// @f4 0x1406604c0
namespace f4m_1406604c0 {
extern "C" float DAT_143728d30;
extern "C" float DAT_143728d18;
extern "C" float DAT_143728d48;

struct FUN_1406604c0_Struct {
    uint8_t unk00[0x94];
    float unk94;
    uint8_t unk98[0x08];
    float unka0;
    uint8_t unka4[0x08];
    int32_t unkac;
};

extern "C" float FUN_1406604c0(FUN_1406604c0_Struct* self)
{
    float a = self->unka0 * self->unk94;
    float b = (float)self->unkac * DAT_143728d30 + DAT_143728d48;
    return a * DAT_143728d18 + b;
}
}   // namespace f4m_1406604c0

// @f4 0x140660500
namespace f4m_140660500 {
extern float DAT_142c4b7a8;
extern float DAT_143728b68;
extern float DAT_143728b80;
extern float DAT_143728730;
extern float DAT_143728700;
extern float DAT_143728748;
extern float DAT_142c66c1c;
extern float DAT_143728718;
extern float DAT_1437286e8;
extern float DAT_142c54438;

struct Value_140660500 {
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
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

Value_140660500* FUN_14006b1f0();

struct Object_140660500 {
    virtual void unk00();
    virtual float unk08(uint64_t id);
    virtual void unk10();
    virtual float unk18(uint64_t id);
};

uint32_t FUN_141b12c80(uint32_t max);

bool FUN_140660500(Object_140660500* owner, int arg)
{
    bool result = false;
    uint64_t id = FUN_14006b1f0()->unkd8;
    float value = owner->unk08(id);
    if (value > 0.0f && (value - static_cast<float>(arg)) > 0.0f) {
        id = FUN_14006b1f0()->unkd8;
        float max = owner->unk18(id);
        if (static_cast<float>(arg) / max * DAT_142c4b7a8 > DAT_143728b68) {
            result = true;
        } else if (static_cast<float>(arg) / value * DAT_142c4b7a8 > DAT_143728b80) {
            float chance = (static_cast<float>(arg) * DAT_143728730 + DAT_143728718) /
                           (DAT_142c66c1c * DAT_143728700 + DAT_1437286e8);
            if (chance >= DAT_143728748)
                (&chance)[0] = DAT_143728748;
            unsigned int roll = FUN_141b12c80(0xFFFFFFFFu) % 1000;
            chance *= DAT_142c54438;
            if (static_cast<int>(roll) < static_cast<int>(chance))
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140660500

// @f4 0x140660660
namespace f4m_140660660 {
extern float DAT_143728778;
extern const float DAT_142c66c1c;
extern float DAT_143728760;
extern float DAT_1437287a8;
extern float DAT_143728790;
// src: reasoned — evaluates an integer-scaled value with shared affine factors.
float EvaluateScaledIntegerValue(void *context, int32_t value) {
  (void)context;
  float factor = DAT_142c66c1c * DAT_143728778 + DAT_143728760;
  float result = static_cast<float>(value) * DAT_1437287a8 + DAT_143728790;
  return result * factor;
}
}   // namespace f4m_140660660

// @f4 0x1406606d0
namespace f4m_1406606d0 {
extern "C" float DAT_143728880;
extern "C" float DAT_143728868;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143728958;

extern "C" float FUN_1406606d0(float a, float b)
{
    float t = (DAT_143728868 - DAT_143728880 * b) * a + (DAT_142c48d60 - a) * DAT_143728958;
    return t >= 0.0f ? t : 0.0f;
}
}   // namespace f4m_1406606d0

// @f4 0x140660720
namespace f4m_140660720 {
extern float DAT_1437288b0;
extern float DAT_142c48d60;
extern float DAT_143728910;
extern float DAT_1437288f8;

float FUN_140660720(float value, float range, float fallbackRange)
{
    float low = DAT_1437288b0;
    float delta = value - low;
    float result = DAT_142c48d60;

    if (!(0.0f < delta))
        return DAT_143728910;

    if (!(0.0f < range))
        range = result;

    float span = (DAT_1437288f8 - low) / range;

    if (!(span <= delta))
    {
        result = (result - DAT_143728910) * (delta / span) + DAT_143728910;
    }

    return result;
}
}   // namespace f4m_140660720

// @f4 0x140660790
namespace f4m_140660790 {
extern float DAT_143728910;
extern float DAT_142c48d60;
extern float DAT_143728928;

float FUN_140660790(float value)
{
    return (value - DAT_143728910) / (DAT_142c48d60 - DAT_143728910) * (DAT_142c48d60 - DAT_143728928) + DAT_143728928;
}
}   // namespace f4m_140660790

// @f4 0x1406607d0
namespace f4m_1406607d0 {
extern uint32_t DAT_1459dc2d4;
extern float DAT_1459dc2d0;
extern float DAT_1437288c8;
extern float DAT_1437288e0;
extern float DAT_142c48d60;
extern float DAT_143728940;

float FUN_1406607d0(float value)
{
    float upper = DAT_1437288c8;
    float lower = DAT_1437288e0;
    float one = DAT_142c48d60;
    float clamped = value;
    float scale;

    if ((DAT_1459dc2d4 & 1) == 0)
    {
        scale = (one - DAT_143728940) / (upper - lower);
        DAT_1459dc2d4 |= 1;
        DAT_1459dc2d0 = scale;
    }
    else
    {
        scale = DAT_1459dc2d0;
    }

    if (clamped >= upper)
        clamped = upper;
    if (clamped > lower)
        ;
    else
        clamped = lower;

    return one + (lower - clamped) * scale;
}
}   // namespace f4m_1406607d0

// @f4 0x1406608f0
namespace f4m_1406608f0 {
// addr: 0x1406608f0
// src: reasoned from disassembly, names from PC_PDB_2019 0x1406608f0
extern "C" float powf(float, float);
extern "C" float DAT_143728b08;
extern "C" float DAT_143728ad8;
extern "C" float DAT_143728af0;
extern "C" float DAT_142c4b198;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143725800;
float FUN_1406608f0(float afTargetBaseHealth, float afTargetCurrentHealth, float afActorBaseHealth, float afTargetModfiedDamage, float afDistance) {
    float fHealthLost = (afTargetBaseHealth - afTargetCurrentHealth) * DAT_143728ad8;
    float fDamageRatio = (afTargetModfiedDamage / afActorBaseHealth) * DAT_143728af0;
    float fDist = afDistance - DAT_143728b08;
    float fScaled = (fDist > 0.0f ? fDist : 0.0f) * DAT_142c4b198;
    return powf(DAT_142c48d60 / (fScaled + DAT_142c48d60), DAT_143725800) * (fDamageRatio + fHealthLost);
}
}   // namespace f4m_1406608f0

// @f4 0x140660980
namespace f4m_140660980 {
extern void *FUN_14006b1f0();
// src: reasoned — evaluates an optional object's interface with a shared
// context.
float EvaluateOptionalObjectInterface(void *object) {
  if (object) {
    void *manager = FUN_14006b1f0();
    void *context =
        *reinterpret_cast<void **>(static_cast<uint8_t *>(manager) + 0xA0);
    void *component = static_cast<uint8_t *>(object) + 0x58;
    typedef float (*Evaluate)(void *, void *);
    Evaluate *methods = *static_cast<Evaluate **>(component);
    return methods[1](component, context);
  }
  return 0.0f;
}
}   // namespace f4m_140660980

// @f4 0x140660af0
namespace f4m_140660af0 {
// The unit value.  src: reasoned name
extern "C" float DAT_142c48d60;

// Blends a value between two bounds and returns the falloff weight.
// src: reasoned name
float FUN_140660af0(float value, float upper, float limit)
{
    if (value >= limit)
        return DAT_142c48d60;

    if (upper >= limit) {
        float t = (limit - value) / (upper - value);
        return DAT_142c48d60 - t * t;
    }

    return 0.0f;
}
}   // namespace f4m_140660af0

// @f4 0x140660ba0
namespace f4m_140660ba0 {
extern float DAT_1437293a8;
extern float DAT_1437293c0;

float FUN_140660ba0()
{
    return ((DAT_1437293c0 - DAT_1437293a8) * 0.5f) + DAT_1437293a8;
}
}   // namespace f4m_140660ba0

// @f4 0x140660bd0
namespace f4m_140660bd0 {
// Does nothing (an empty override or callback).
void FUN_140660bd0()
{
}
}   // namespace f4m_140660bd0

// @f4 0x140660c80
namespace f4m_140660c80 {
extern float DAT_143728298;
extern float DAT_143728250;
extern float DAT_143728280;
extern float DAT_143728268;

float FUN_141b12e50(float lo, float hi);

int FUN_140660c80(float level)
{
    float range = DAT_143728298;
    float offset = DAT_143728250;
    float base = DAT_143728280 * level + DAT_143728268;
    float rnd = FUN_141b12e50(-range, range);
    int value = (int)((base + offset) + rnd);
    return value < 0 ? 0 : value;
}
}   // namespace f4m_140660c80
