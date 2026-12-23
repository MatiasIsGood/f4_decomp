// src/f4staging/f4blk_141230000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>

// @f4 0x14123e160
namespace f4m_14123e160 {
extern float DAT_142c48d60;

class BGSAttackData
{
public:
    char pad00[0x1c];
    float fAttackChance;        // 0x1c
    char pad20[0x8];
    uint32_t uiFlags;           // 0x28
    bool IsBlockable() const { return (uiFlags >> 2) & 1; }
};

class TESCombatStyle
{
public:
    char pad00[0x50];
    float fMultA;               // 0x50
    float fMultB;               // 0x54
    float fMultC;               // 0x58
};

class Actor : public TESObjectREFR
{
public:
    bool GetBlocking() const;
    TESCombatStyle* GetCombatStyle() const;
};

class CombatUtilities
{
public:
    static bool IsTargetWithinStrikeAngle(Actor* apActor, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngle, float* apOut, bool abFlag);
    static bool IsTargetIncapacitated(Actor* apActor);
};

class CombatAIFormulas
{
public:
    static float CalcAttackChance(Actor* apActor, Actor* apTarget, BGSAttackData* apAttackData);
};

// src: PC_PDB_2019 0x14123e160
float CombatAIFormulas::CalcAttackChance(Actor* apActor, Actor* apTarget, BGSAttackData* apAttackData)
{
    float fChance = apAttackData->fAttackChance;
    if (CombatUtilities::IsTargetIncapacitated(apTarget))
    {
        TESCombatStyle* pStyle = apActor->GetCombatStyle();
        fChance *= apAttackData->IsBlockable() ? pStyle->fMultB : pStyle->fMultA;
    }
    else if (apAttackData->IsBlockable())
    {
        if (apTarget->GetBlocking() && CombatUtilities::IsTargetWithinStrikeAngle(apTarget, apActor, 0, DAT_142c48d60, 0, false))
            fChance *= apActor->GetCombatStyle()->fMultC;
    }
    return fChance;
}
}   // namespace f4m_14123e160

// @f4 0x14123e230
namespace f4m_14123e230 {
extern const float DAT_142c48d60;
extern float DAT_14371d5b8;
extern float DAT_14371d5a0;
extern float DAT_14371d4c8;
extern float DAT_14371d4b0;
extern float DAT_145ac7a08;
extern float DAT_14371d360;
extern float DAT_14371d348;

struct AITimeStamp {
    float fTimeStamp;

    float GetElapsedTime() const {
        return DAT_145ac7a08 - fTimeStamp;
    }
};

struct Block64 {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

class TESCombatStyle {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    uint64_t m_fieldC0;
    uint64_t m_fieldC8;
    uint64_t m_fieldD0;
    uint64_t m_fieldD8;
    uint32_t uiFlags;

    bool AllowMeleeRetarget() const {
        return (static_cast<uint8_t>(uiFlags >> 4) & 1) != 0;
    }
};

class TESRace {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    uint64_t m_field1C0;
    uint64_t m_field1C8;
    uint64_t m_field1D0;
    uint32_t uiFlags;

    bool CanCripple() const {
        return (static_cast<uint8_t>(uiFlags >> 19) & 1) != 0;
    }
};

class CombatState {
public:
    Block64 m_blk0;
    uint64_t m_field40;
    uint64_t m_field48;
    uint64_t m_field50;
    AITimeStamp kLastAttackTime;

    AITimeStamp GetLastAttackTime() const {
        return kLastAttackTime;
    }
};

class CombatController {
public:
    Block64 m_blk0;
    uint64_t m_field40;
    CombatState* pCombatState;
};

class Actor {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    Block64 m_blk7;
    Block64 m_blk8;
    Block64 m_blk9;
    Block64 m_blk10;
    Block64 m_blk11;
    uint64_t m_field300;
    uint64_t m_field308;
    uint64_t m_field310;
    uint64_t m_field318;
    uint64_t m_field320;
    CombatController* pCombatController;
    Block64 m_blk12;
    Block64 m_blk13;
    Block64 m_blk14;
    uint64_t m_field3F0;
    uint64_t m_field3F8;
    uint64_t m_field400;
    uint64_t m_field408;
    uint64_t m_field410;
    TESRace* pRace;

    TESCombatStyle* GetCombatStyle() const;
};

class CombatFormulas {
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& arActor);
};

class CombatAIFormulas {
public:
    static float CalcModifiedOffensiveMult(Actor* apActor);
    static float CalcMeleeRetargetAttackChance(Actor* apActor);
};

float LerpByFactor(float afFactor, float afMin, float afMax);
float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

inline float GetCrippleAttackChanceMult(const Actor* apActor) {
    if (apActor->pRace->CanCripple()) {
        unsigned int uiCrippled = CombatFormulas::GetNumCrippledAttackConditions(*apActor);
        if (uiCrippled > 1) {
            return DAT_14371d4c8;
        }
        if (uiCrippled != 0) {
            return DAT_14371d4b0;
        }
    }
    return DAT_142c48d60;
}

// src: PC_PDB_2019 0x14123e230
float CombatAIFormulas::CalcMeleeRetargetAttackChance(Actor* apActor) {
    float fChance = 0.0f;
    if (apActor->GetCombatStyle()->AllowMeleeRetarget()) {
        fChance = LerpByFactor(CalcModifiedOffensiveMult(apActor), DAT_14371d5a0, DAT_14371d5b8);
        fChance *= GetCrippleAttackChanceMult(apActor);

        CombatController* pController = apActor->pCombatController;
        if (pController) {
            float fMaxTime = DAT_14371d360;
            float fElapsed = pController->pCombatState->GetLastAttackTime().GetElapsedTime();
            if (fElapsed >= fMaxTime) {
                fElapsed = fMaxTime;
            }
            fChance *= MapRangeClamped(fElapsed, 0.0f, fMaxTime, DAT_142c48d60, DAT_14371d348);
        }
    }
    return fChance;
}
}   // namespace f4m_14123e230

// @f4 0x14123e340
namespace f4m_14123e340 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_14371d5e8;
extern float DAT_14371d600;

// src: reasoned name (passes the float at offset 0x6C of the object FUN_140dfcb30 returns, with the two global limits
// DAT_14371d5e8 and DAT_14371d600, on to FUN_14123ba30).
float FUN_14123e340(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0x6C), DAT_14371d5e8, DAT_14371d600);
}
}   // namespace f4m_14123e340

// @f4 0x14123e3f0
namespace f4m_14123e3f0 {
extern float DAT_14371d6d8;
extern float DAT_14371d6c0;

float LerpByFactor(float a, float b, float c);

struct Obj_14123e3f0
{
    float FUN_14123e3f0();
};

float FUN_14123b710(Obj_14123e3f0* self);

float Obj_14123e3f0::FUN_14123e3f0()
{
    return LerpByFactor(FUN_14123b710(this), DAT_14371d6c0, DAT_14371d6d8);
}
}   // namespace f4m_14123e3f0

// @f4 0x14123e4e0
namespace f4m_14123e4e0 {
struct CombatPath;
struct CombatActor;

extern const float DAT_14371d7f8;
extern const float DAT_14371d7e0;

float FUN_14123b710(CombatPath* path);
bool FUN_1410b1ef0(CombatActor* actor);
float FUN_14123ba30(float score, float threshold, float scale);
float FUN_1410b8320(CombatActor* actor, CombatPath* path);

float FUN_14123e4e0(CombatPath* path, CombatActor* actor)
{
    float score = FUN_14123b710(path);
    if (FUN_1410b1ef0(actor))
        score = 0.0f;
    const float adjustedScore = FUN_14123ba30(score, DAT_14371d7e0, DAT_14371d7f8);
    return FUN_1410b8320(actor, path) + adjustedScore;
}
}   // namespace f4m_14123e4e0

// @f4 0x14123e550
namespace f4m_14123e550 {
extern "C" float FUN_14123b710(void* self);
extern "C" bool FUN_1410b1ef0(void* self);
extern "C" float FUN_14123ba30(float a, float b, float c);
extern "C" float FUN_1410b8320(void* self, void* other);
extern "C" float DAT_14371d828;
extern "C" float DAT_14371d810;

extern "C" float FUN_14123e550(void* self, void* other)
{
    float f = FUN_14123b710(self);
    if (FUN_1410b1ef0(other)) {
        f = 0.0f;
    }
    float lerped = FUN_14123ba30(f, DAT_14371d810, DAT_14371d828);
    float result = FUN_1410b8320(other, self);
    return result + lerped;
}
}   // namespace f4m_14123e550

// @f4 0x14123e5c0
namespace f4m_14123e5c0 {
extern float DAT_14371d798;
extern float DAT_14371d7b0;
extern float DAT_14371d7c8;

float FUN_14123b710();
void FUN_14123ba90(float, float, float, float);

void FUN_14123e5c0()
{
    FUN_14123ba90(FUN_14123b710() * 2.0f - 1.0f, DAT_14371d798, DAT_14371d7b0, DAT_14371d7c8);
}
}   // namespace f4m_14123e5c0

// @f4 0x14123e600
namespace f4m_14123e600 {
struct Actor;

extern float DAT_14371d2d0;
extern float DAT_14371d2e8;

float FUN_14123b710(Actor* apActor);                                   // src: PDB 1.10.155 (CalcDefensiveMult)
float FUN_14123ba30(float aValue, float aMin, float aMax);            // src: PDB 1.10.155 (Interpolate)
float FUN_14123e6c0(Actor* apActor, Actor* apTarget);                 // src: PDB 1.10.155 (CalcBashChanceMult)

// src: PDB 1.10.155
namespace CombatAIFormulas
{
    float CalcBashChance(Actor* apActor, Actor* apTarget);
}

float CombatAIFormulas::CalcBashChance(Actor* apActor, Actor* apTarget)
{
    float defensiveMult = FUN_14123b710(apActor);
    float interpolated = FUN_14123ba30(defensiveMult, DAT_14371d2d0, DAT_14371d2e8);
    float bashChanceMult = FUN_14123e6c0(apActor, apTarget);
    return bashChanceMult * interpolated;
}
}   // namespace f4m_14123e600

// @f4 0x14123e660
namespace f4m_14123e660 {
// FUN_14123e660: multiplies the target's base factor by its clamped modifier.

extern float DAT_14371d318;
extern float DAT_14371d330;

float FUN_14123ba30(float a_value, float a_min, float a_max);

struct FactorSource
{
    float FUN_14123e660(void* a_target);
    float FUN_14123b7b0(void* a_target);
    float FUN_14123e6c0(void* a_target);
};

float FactorSource::FUN_14123e660(void* a_target)
{
    float modifier = FUN_14123ba30(FUN_14123b7b0(a_target), DAT_14371d318, DAT_14371d330);
    return FUN_14123e6c0(a_target) * modifier;
}
}   // namespace f4m_14123e660

// @f4 0x14123e6c0
namespace f4m_14123e6c0 {
struct Result_14123e6c0
{
    uint8_t unk00[0x5c];    
    float unk5c;            
    float unk60;            
    float unk64;            
    float unk68;            
};

struct Subject_14123e6c0
{
    uint8_t unk00[0x134];   
    uint8_t unk134;         
};

extern int DAT_1436e000c;
extern float DAT_142c48d60;
extern float DAT_14371d300;

Result_14123e6c0* FUN_140dfcb30(void* first, Subject_14123e6c0* second);
bool FUN_140e00bc0(Subject_14123e6c0* subject);
bool FUN_140e00a20(Subject_14123e6c0* subject, int value);
bool FUN_140db86a0(Subject_14123e6c0* subject);
bool FUN_1410b04d0(Subject_14123e6c0* subject, void* first, int mode, float scale, void* unused, bool flag);

float FUN_14123e6c0(void* first, Subject_14123e6c0* second)
{
    Result_14123e6c0* result = FUN_140dfcb30(first, second);
    float value = result->unk5c;

    if (second->unk134 & 0xc0)
        value *= result->unk60;
    else if (FUN_140e00bc0(second))
        value *= result->unk68;
    else if (FUN_140e00a20(second, DAT_1436e000c))
        value *= result->unk64;
    else if (FUN_140db86a0(second))
        if (FUN_1410b04d0(second, first, 0, DAT_142c48d60, 0, false))
            value *= DAT_14371d300;

    return value;
}
}   // namespace f4m_14123e6c0

// @f4 0x14123e810
namespace f4m_14123e810 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123e810(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123e810

// @f4 0x14123e890
namespace f4m_14123e890 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123e890(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123e890

// @f4 0x14123e920
namespace f4m_14123e920 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14123e920(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123e920

// @f4 0x14123e940
namespace f4m_14123e940 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14123e940(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123e940

// @f4 0x14123e990
namespace f4m_14123e990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123e990(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123e990

// @f4 0x14123e9e0
namespace f4m_14123e9e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123e9e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123e9e0

// @f4 0x14123eac0
namespace f4m_14123eac0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123eac0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123eac0

// @f4 0x14123eb10
namespace f4m_14123eb10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123eb10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123eb10

// @f4 0x14123ec40
#pragma push_macro("VPAD10")
#pragma push_macro("VPAD50")
namespace f4m_14123ec40 {
// src: PC_PDB_2019 0x14123ec40

extern const float DAT_14371cc70;
extern const float DAT_14371cc88;
extern const float DAT_14371cca0;
extern const float DAT_14371ccb8;
extern const float DAT_14371ccd0;
extern const float DAT_14371cce8;
extern const float DAT_14371cd00;
extern const float DAT_14371cd18;
extern const float DAT_14371cd30;
extern const float DAT_14371cd48;
extern const unsigned int DAT_14371cd60;

class Actor;
float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);
float FUN_14123b770(Actor* apActor);

class TESCombatStyle {
public:
    uint64_t f00[0xb8 / 8];
    float fB8;
};

struct Slot790Ret {
    uint64_t f00[0x30 / 8];
    unsigned int ui30;
};

struct Actor328Sub48 {
    uint64_t f00[0x54 / 8];
    uint32_t f50;
    float f54;
};

struct Actor328 {
    uint64_t f00[0x48 / 8];
    Actor328Sub48* p48;
};

#define VPAD10(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3(); virtual void v##n##_4(); virtual void v##n##_5(); virtual void v##n##_6(); virtual void v##n##_7(); virtual void v##n##_8(); virtual void v##n##_9()
#define VPAD50(n) VPAD10(n##0); VPAD10(n##1); VPAD10(n##2); VPAD10(n##3); VPAD10(n##4)

class Actor {
public:
    virtual ~Actor();
    VPAD50(a); VPAD50(b); VPAD50(c); VPAD50(d);
    VPAD10(e); VPAD10(f); VPAD10(g); VPAD10(h);
    virtual void v_last();
    virtual Slot790Ret* GetSlot790();

    uint64_t f08[(0x328 - 0x08) / 8];
    Actor328* p328;

    TESCombatStyle* GetCombatStyle() const;
};

class CombatAIFormulas {
public:
    static float CalcDefensiveMultOffset(Actor* apActor);
    static float Interpolate(float afT, float afMin, float afMid, float afMax);
    static float CalcOptimalRangeMult(Actor* apActor);
};

// src: PC_PDB_2019 0x14123ec40
float CombatAIFormulas::CalcOptimalRangeMult(Actor* apActor)
{
    TESCombatStyle* pStyle = apActor->GetCombatStyle();
    float fDefMult = Interpolate(
        FUN_14123b770(apActor),
        DAT_14371cc70,
        DAT_14371cc88,
        DAT_14371cca0);
    float fStyleMult = Interpolate(
        pStyle->fB8 * 2.0f - 1.0f,
        DAT_14371ccb8,
        DAT_14371ccd0,
        DAT_14371cce8);
    float fExtraMult = 1.0f;
    if (apActor->p328 && apActor->GetSlot790()->ui30 >= DAT_14371cd60) {
        fExtraMult = MapRangeClamped(
            apActor->p328->p48->f54,
            DAT_14371cd00,
            DAT_14371cd18,
            DAT_14371cd30,
            DAT_14371cd48);
    }
    return fStyleMult * fDefMult * fExtraMult;
}
}   // namespace f4m_14123ec40
#pragma pop_macro("VPAD10")
#pragma pop_macro("VPAD50")

// @f4 0x14123eeb0
namespace f4m_14123eeb0 {
extern "C" float FUN_14123b770();
extern "C" void FUN_14123ba90(float, float, float, float);

extern float DAT_143722aa8;
extern float DAT_143722ac0;
extern float DAT_143722ad8;

void FUN_14123eeb0()
{
    FUN_14123ba90(FUN_14123b770(), DAT_143722aa8, DAT_143722ac0, DAT_143722ad8);
}
}   // namespace f4m_14123eeb0
