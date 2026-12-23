// src/f4staging/f4blk_140660000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include "BSTArray.h"

// @f4 0x1406606a0
namespace f4m_1406606a0 {
float FUN_141b12e50(float, float);

float FUN_1406606a0(float first, float second)
{
    float low = first < second ? first : second;
    float high = first > second ? first : second;
    if (low != high) {
        return FUN_141b12e50(low, high);
    }
    return low;
}
}   // namespace f4m_1406606a0

// @f4 0x140660850
namespace f4m_140660850 {
template<class T> inline T Max(const T& a,const T& b) {return a > b ? a : b;}
template<class T> inline T Min(const T& a,const T& b) {return a < b ? a : b;}

extern SettingT<GameSettingCollection> fDeathForceDamageMin;
extern SettingT<GameSettingCollection> fDeathForceDamageMax;
extern SettingT<GameSettingCollection> fDeathForceForceMin;
extern SettingT<GameSettingCollection> fDeathForceForceMax;
extern SettingT<GameSettingCollection> fDeathForceRangedDamageMin;
extern SettingT<GameSettingCollection> fDeathForceRangedDamageMax;
extern SettingT<GameSettingCollection> fDeathForceRangedForceMin;
extern SettingT<GameSettingCollection> fDeathForceRangedForceMax;

class CombatFormulas
{
public:
    static float GetDeathForce(float afDamage, bool abRanged);
};

// src: PC_PDB_2019 0x140660850
float CombatFormulas::GetDeathForce(float afDamage, bool abRanged)
{
    float damageMin, damageMax, forceMin, forceMax;
    if (abRanged)
    {
        damageMin = fDeathForceRangedDamageMin.uValue.f;
        damageMax = fDeathForceRangedDamageMax.uValue.f;
        forceMin = fDeathForceRangedForceMin.uValue.f;
        forceMax = fDeathForceRangedForceMax.uValue.f;
    }
    else
    {
        damageMin = fDeathForceDamageMin.uValue.f;
        damageMax = fDeathForceDamageMax.uValue.f;
        forceMin = fDeathForceForceMin.uValue.f;
        forceMax = fDeathForceForceMax.uValue.f;
    }
    float t = (fabsf(afDamage) - damageMin) / (damageMax - damageMin);
    t = Min(1.0f,Max(t,0.0f));
    return (forceMax - forceMin) * t + forceMin;
}
}   // namespace f4m_140660850

// @f4 0x1406609c0
namespace f4m_1406609c0 {
// The actor whose mode can override the roll: its mode at +0x2B0.
struct R09C0Actor {
    char unk000[0x2B0];   // 000
    int32_t mode;         // 2B0
};

// The package whose mode can override the roll: its mode at +0x118.
struct R09C0Package {
    char unk000[0x118];   // 000
    int32_t mode;         // 118
};

// What the roll is for: the actor and, when set, its package.
struct R09C0Context {
    R09C0Actor* actor;        // 00
    R09C0Package* package;    // 08
};

extern int32_t DAT_143728bb0;  // the bonus added to the first chance's skill
extern int32_t DAT_143728b98;  // the bonus added to the second chance

uint32_t FUN_141b12c80(int32_t range);  // a random number

// src: reasoned name (rolls for two outcomes; the real name is not known yet).
// Rolls 0-99 against the first chance (the flat sum, or the base scaled by skill per cent) and then the second
// chance, both scaled; then lets the package's (or actor's) mode force the outcome (1: second, 2: first, 3: none).
void FUN_1406609c0(void* unused, R09C0Context* context, int32_t firstBase, int32_t secondBase, int32_t skill,
                   bool flat, float scale, bool* second, bool* first)
{
    *second = false;
    *first = false;
    const uint32_t roll = FUN_141b12c80(-1) % 100;
    const int32_t firstChance = flat ? skill + firstBase
                                     : static_cast<int32_t>(static_cast<float>(skill + DAT_143728bb0) * (static_cast<float>(firstBase) * 0.01f));
    if (static_cast<float>(static_cast<int32_t>(roll)) < static_cast<float>(firstChance) * scale) {
        *first = true;
    } else if (static_cast<float>(static_cast<int32_t>(roll)) < static_cast<float>(DAT_143728b98 + secondBase) * scale) {
        *second = true;
    }
    if (context->actor && (*first || *second)) {
        const int32_t mode = context->package ? context->package->mode : context->actor->mode;
        switch (mode) {
        case 1:
            *first = false;
            *second = true;
            break;
        case 2:
            *first = true;
            *second = false;
            break;
        case 3:
            *first = false;
            *second = false;
            break;
        }
    }
}
}   // namespace f4m_1406609c0

// @f4 0x140660b30
namespace f4m_140660b30 {
extern float DAT_142c48d60;

float FUN_140660b30(float first, float second, float third)
{
    float difference = DAT_142c48d60 - third;
    if (difference < 0.0f)
        return 0.0f;
    return sqrtf(difference) * (second - first) + first;
}
}   // namespace f4m_140660b30

// @f4 0x140660b60
namespace f4m_140660b60 {
// Eases from start to end by the square root of the remaining fraction; 0 once past the end.
float FUN_140660b60(float start, float end, float duration, float elapsed)
{
    float fraction = elapsed / duration;
    if (fraction > 1.0f)
    {
        return 0.0f;
    }
    float remaining = 1.0f - fraction;
    if (remaining < 0.0f)
    {
        return 0.0f;
    }
    return sqrtf(remaining) * (end - start) + start;
}
}   // namespace f4m_140660b60

// @f4 0x140660be0
namespace f4m_140660be0 {
// src: PC_PDB_2019 0x140660be0

namespace BSRandom { float Float(float minValue, float maxValue); }

template <class T>
inline T Max(T aLeft, T aRight)
{
    return aLeft > aRight ? aLeft : aRight;
}

extern int DAT_143729d20;
extern float DAT_143729d38;
extern float DAT_143729cf0;
extern float DAT_143729d08;
extern float DAT_143729cd8;


class CombatFormulas
{
public:
    static bool GetVATSKillCamera(unsigned short aiPlayerLevel, unsigned short aiTargetLevel);
};

bool CombatFormulas::GetVATSKillCamera(unsigned short aiPlayerLevel, unsigned short aiTargetLevel)
{
    float fChance = Max((float)DAT_143729d20, (float)aiPlayerLevel * DAT_143729d38);
    float difference = static_cast<float>(aiPlayerLevel - aiTargetLevel);
    float bonus = DAT_143729cf0 * Max(fChance - difference, 0.0f);
    fChance = DAT_143729cd8 + (bonus < DAT_143729d08 ? bonus : DAT_143729d08);

    bool bKillCamera = false;
    if (fChance >= BSRandom::Float(0.0f, 1.0f))
        bKillCamera = true;

    return bKillCamera;
}
}   // namespace f4m_140660be0

// @f4 0x140660cf0
namespace f4m_140660cf0 {
class ActorValueInfo;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();                 // 00

    void* sourceFiles;                  // 08
    unsigned int formFlags;             // 10
    unsigned int formID;                // 14
    unsigned short inGameFormFlags;     // 18
    unsigned char formType;             // 1a
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    long m_uiRefCount;                  // 08
};

// src: PC_PDB_2019 (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 (ActorValueOwner; the first three virtual slots)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();                                                     // 00
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;                // 08
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;       // 10
};

// src: PC_PDB_2019 (TESObjectREFR: the bases up to ActorValueOwner at 58)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (ENUM_FORM_ID)
enum ENUM_FORM_ID
{
    ENUM_FORM_ID_DMGT = 0xc
};

// src: PC_PDB_2019 (BGSDamageType)
// src: reasoned layout (the resistance actor value at 20)
class BGSDamageType : public TESForm
{
public:
    ActorValueInfo* pResistance;        // 20
};

// src: PC_PDB_2019 (BGSBodyPart::PART_DATA)
// src: reasoned layout (the resistance actor value at 80, the damage multiplier at 96)
struct PART_DATA
{
    unsigned __int64 unk0;              // 00
    unsigned __int64 unk8;              // 08
    unsigned __int64 unk10;             // 10
    unsigned __int64 unk18;             // 18
    unsigned __int64 unk20;             // 20
    unsigned __int64 unk28;             // 28
    unsigned __int64 unk30;             // 30
    unsigned __int64 unk38;             // 38
    unsigned __int64 unk40;             // 40
    unsigned __int64 unk48;             // 48
    unsigned __int64 unk50;             // 50
    unsigned __int64 unk58;             // 58
    unsigned __int64 unk60;             // 60
    unsigned __int64 unk68;             // 68
    unsigned __int64 unk70;             // 70
    unsigned __int64 unk78;             // 78
    ActorValueInfo* pActorValue;        // 80
    unsigned __int64 unk88;             // 88
    unsigned int unk90;                 // 90
    unsigned short unk94;               // 94
    unsigned char ucDamageMult;         // 96
};

// src: PC_PDB_2019 (BGSBodyPart; 0x150 bytes)
// src: reasoned layout (the members before Data are not used here)
class BGSBodyPart
{
public:
    unsigned __int64 unk0;              // 00  NodeName
    unsigned __int64 unk8;              // 08  TargetName
    unsigned __int64 unk10;             // 10  HitReactionVariablePrefix
    unsigned __int64 unk18;             // 18  RuntimeHitReactionData
    unsigned __int64 unk20;             // 20
    unsigned __int64 unk28;             // 28
    unsigned __int64 unk30;             // 30
    unsigned __int64 unk38;             // 38
    unsigned __int64 unk40;             // 40  PartName
    unsigned __int64 unk48;             // 48  GoreObjectName
    unsigned __int64 unk50;             // 50  ExplosionSpecialDebris
    unsigned __int64 unk58;             // 58
    unsigned __int64 unk60;             // 60
    unsigned __int64 unk68;             // 68
    unsigned __int64 unk70;             // 70
    unsigned __int64 unk78;             // 78
    PART_DATA Data;                     // 80
};

// src: PC_PDB_2019 (BGSTypedFormValuePair)
class BGSTypedFormValuePair
{
public:
    // src: PC_PDB_2019 (BGSTypedFormValuePair::SharedVal)
    union SharedVal
    {
        unsigned int i;
        float f;
    };
};

// src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T* iterator;
    iterator begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    iterator end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

// src: PC_PDB_2019 (ActorValue: the actor value table)
// src: reasoned layout (the two entries used here)
class ActorValue
{
public:
    unsigned __int64 unk0;              // 00
    unsigned __int64 unk8;              // 08
    unsigned __int64 unk10;             // 10
    unsigned __int64 unk18;             // 18
    unsigned __int64 unk20;             // 20
    unsigned __int64 unk28;             // 28
    unsigned __int64 unk30;             // 30
    unsigned __int64 unk38;             // 38
    unsigned __int64 unk40;             // 40
    unsigned __int64 unk48;             // 48
    unsigned __int64 unk50;             // 50
    unsigned __int64 unk58;             // 58
    unsigned __int64 unk60;             // 60
    unsigned __int64 unk68;             // 68
    unsigned __int64 unk70;             // 70
    unsigned __int64 unk78;             // 78
    unsigned __int64 unk80;             // 80
    unsigned __int64 unk88;             // 88
    unsigned __int64 unk90;             // 90
    unsigned __int64 unk98;             // 98
    unsigned __int64 unka0;             // a0
    ActorValueInfo* pDamageResist;      // a8
    unsigned __int64 unkb0;             // b0
    unsigned __int64 unkb8;             // b8
    unsigned __int64 unkc0;             // c0
    unsigned __int64 unkc8;             // c8
    unsigned __int64 unkd0;             // d0
    ActorValueInfo* pEnduranceCondition;    // d8
};

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
struct BSTSingletonImplicit
{
    // src: PC_PDB_2019 0x14006b1f0
    static T& QInstance();
};

namespace ActorUtils
{
    // src: PC_PDB_2019 0x140ca6300
    float GetEquippedArmorDamageResistance(Actor& arActor, const ActorValueInfo* apResistance);
}

// src: PC_PDB_2019 (the calcLimbDamage lambda of CalcTargetedLimbDamage: it captures farmorResist and arTarget by
// reference). Its call operator is kept out of line at 0x140662580; a lambda here would get another name.
struct CalcLimbDamageLambda
{
    float& rfArmorResist;
    Actor& rTarget;

    // src: PC_PDB_2019 0x140662580 (the lambda's operator())
    float FUN_140662580(float afDamage, const ActorValueInfo* apResistance) const;
};

// src: reasoned name (the player character)
extern Actor* DAT_1459d6fd0;
// src: reasoned names (float constants and settings used by the formula)
extern const float DAT_142c4b198;
extern const float DAT_142c48d60;
extern const float DAT_142c4b7a8;
extern float DAT_1437283a0;

// src: PC_PDB_2019 (CombatFormulas)
class CombatFormulas
{
public:
    static float CalcTargetedLimbDamage(Actor& arTarget, const BGSBodyPart& arBodyPart, float afPhysicalDamage,
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apDamageTypes);
};

// src: PC_PDB_2019 0x140660cf0
float CombatFormulas::CalcTargetedLimbDamage(Actor& arTarget, const BGSBodyPart& arBodyPart, float afPhysicalDamage,
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apDamageTypes)
{
    float farmorResist = ActorUtils::GetEquippedArmorDamageResistance(arTarget, arBodyPart.Data.pActorValue);
    CalcLimbDamageLambda calcLimbDamage = { farmorResist, arTarget };

    float fDamage = calcLimbDamage.FUN_140662580(afPhysicalDamage, BSTSingletonImplicit<ActorValue>::QInstance().pDamageResist);
    if (apDamageTypes) {
        for (BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& rEntry : *apDamageTypes) {
            BGSTypedFormValuePair::SharedVal value = rEntry.second;
            TESForm* pForm = rEntry.first;
            if (pForm && pForm->formType == ENUM_FORM_ID_DMGT) {
                const ActorValueInfo* pResistance = static_cast<BGSDamageType*>(pForm)->pResistance;
                fDamage += pResistance ? calcLimbDamage.FUN_140662580(value.f, pResistance) : value.f;
            }
        }
    }

    ActorValue& rActorValues = BSTSingletonImplicit<ActorValue>::QInstance();
    float fCondition = arTarget.GetPermanentActorValue(*rActorValues.pEnduranceCondition);
    float fLimbHealth = static_cast<float>(arBodyPart.Data.ucDamageMult) * fCondition * DAT_142c4b198;

    float fResult = fDamage;
    if (fLimbHealth == 0.0f) {
        fResult = 0.0f;
    } else {
        fResult /= fLimbHealth;
        if (fResult > DAT_142c48d60)
            fResult = DAT_142c48d60;
        else if (fResult < 0.0f)
            fResult = 0.0f;
    }

    fResult *= DAT_142c4b7a8;
    if (&arTarget == DAT_1459d6fd0)
        fResult *= DAT_1437283a0;
    return fResult;
}
}   // namespace f4m_140660cf0
