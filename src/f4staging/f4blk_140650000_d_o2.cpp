// src/f4staging/f4blk_140650000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <emmintrin.h>
#include <math.h>

// @f4 0x14065d010
namespace f4m_14065d010 {
extern "C" float DAT_14371c1a0;

float FUN_14065d010(float scalar)
{
    float val = DAT_14371c1a0;
    return val + scalar;
}
}   // namespace f4m_14065d010

// @f4 0x14065d030
namespace f4m_14065d030 {
extern "C" float DAT_14371c188;

float FUN_14065d030(float scalar)
{
    float factor = DAT_14371c188;
    return scalar * factor;
}
}   // namespace f4m_14065d030

// @f4 0x14065d360
namespace f4m_14065d360 {
extern float DAT_14371c6e8;
extern float DAT_14371c700;
extern float DAT_14371c718;
extern float DAT_14371c730;
extern float DAT_14371c748;
extern float DAT_14371c760;
extern float DAT_14371c790;
extern float DAT_14371c7a8;
extern float DAT_14371c7c0;
extern float DAT_14371c7d8;
extern float DAT_14371c7f0;
extern float DAT_142c4b1a0;

struct Shared_14065d360
{
    virtual void unk00(uint32_t flags) = 0;

    long refCount;                      

    void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            unk00(1);
    }
};

struct TrackedRef_14065d360
{
    void* unk00;                        
    Shared_14065d360* object;
};

void FUN_1402f7b50(TrackedRef_14065d360* ref, void* source, bool flag);
void FUN_140560d00(uint32_t code, void* context, TrackedRef_14065d360* first,
                   TrackedRef_14065d360* second, float* result);

// src: PC_PDB_2019 0x14065d360
int FUN_14065d360(float first, float second, uint32_t index, float fourth,
                  void* context, void* source1, void* source2, bool flag)
{
    TrackedRef_14065d360 ref2;
    TrackedRef_14065d360 ref1;

    float value = DAT_14371c700 * first + DAT_14371c6e8;
    value = value + (DAT_14371c730 * second + DAT_14371c718);
    value = value + (static_cast<float>(index) * DAT_14371c760 + DAT_14371c748);
    value = value + (DAT_14371c7a8 * fourth + DAT_14371c790);

    FUN_1402f7b50(&ref2, source1, false);
    FUN_1402f7b50(&ref1, source2, false);
    FUN_140560d00(0x38, context, &ref2, &ref1, &value);

    if (flag)
        value *= DAT_14371c7f0;

    value = value > DAT_14371c7d8 ? DAT_14371c7d8
          : (value >= DAT_14371c7c0 ? value : DAT_14371c7c0);

    int truncated = static_cast<int>(value);
    int adjusted = truncated + (value - static_cast<float>(truncated) >= DAT_142c4b1a0 ? 1 : 0);
    float rounded = static_cast<float>(adjusted);
    int result = static_cast<int>(rounded);
    if (ref1.object) ref1.object->DecRef();
    if (ref2.object) ref2.object->DecRef();
    return result;
}
}   // namespace f4m_14065d360

// @f4 0x14065d510
namespace f4m_14065d510 {
extern "C" float DAT_14371aca0;
extern "C" float DAT_14371ac88;
extern "C" float DAT_14371ac70;
extern "C" float DAT_142c4b1a0;
extern "C" float FUN_141b12e50(float a, float b);

float FUN_14065d510(int x)
{
    float xf = (float)x;
    float v = DAT_14371aca0 - (xf * DAT_14371ac88 + DAT_14371ac70);
    v *= DAT_142c4b1a0;
    return FUN_141b12e50(0.0f, v);
}
}   // namespace f4m_14065d510

// @f4 0x14065d5c0
namespace f4m_14065d5c0 {
struct SettingValue // src: reasoned
{
    char pad[8];
    float f;
};

struct PerActivitySettings // src: reasoned
{
    SettingValue* StartMin;
    SettingValue* StartMax;
    SettingValue* DurMin;
    SettingValue* DurMax;
};

extern PerActivitySettings DAT_14371c630[];

float FUN_141b12e50(float min, float max);

// AiFormulas::ComputeRandomSandboxActivityStartAndDuration // src: PDB 1.10.155
void __fastcall FUN_14065d5c0(
    int aiActivity,
    float* afStartOut,
    float* afDurationOut)
{
    PerActivitySettings* pSettings = &DAT_14371c630[aiActivity];
    float fStartMax = pSettings->StartMax->f;
    float fStartMin = pSettings->StartMin->f;
    if (fStartMin > fStartMax)
        fStartMax = fStartMax + 24.0f;
    float fStart = FUN_141b12e50(fStartMin, fStartMax);
    if ((fStart - 24.0f) >= 0.0f)
        fStart = fStart - 24.0f;
    *afStartOut = fStart;
    *afDurationOut = FUN_141b12e50(pSettings->DurMin->f, pSettings->DurMax->f);
}
}   // namespace f4m_14065d5c0

// @f4 0x14065d660
namespace f4m_14065d660 {
extern SettingT<GameSettingCollection> fSandboxDurationBase;
extern SettingT<GameSettingCollection> fSandboxEnergyMult;
extern SettingT<GameSettingCollection> fSandboxDurationRangeMult;

// Per sandbox sub-process type: the fSandboxDurationMult* and fSandboxEnergyMult* settings.
extern Setting* DAT_1437192e0[7];
extern Setting* DAT_143719318[7];

namespace BSRandom {
float Float(float min, float max);
}

class AiFormulas
{
public:
    static float ComputeRandomSandboxSubProcessDuration(float energy, int type);
};

// src: PC_PDB_2019 0x14065d660
float AiFormulas::ComputeRandomSandboxSubProcessDuration(float energy, int type)
{
    float duration = (fSandboxEnergyMult.uValue.f * DAT_143719318[type]->uValue.f * energy + 1.0f) * (fSandboxDurationBase.uValue.f * DAT_1437192e0[type]->uValue.f);
    float minDuration = (1.0f - fSandboxDurationRangeMult.uValue.f) * duration;
    float maxDuration = (fSandboxDurationRangeMult.uValue.f + 1.0f) * duration;
    return BSRandom::Float(minDuration, maxDuration);
}
}   // namespace f4m_14065d660

// @f4 0x14065d6d0
namespace f4m_14065d6d0 {
extern "C" void* FUN_14006b1f0();
extern "C" float DAT_14371c808;

struct Vtbl_14065d6d0 {
    void* unk00;
    float (__fastcall* fn08)(void* self, void* arg);
};

struct Obj_14065d6d0 {
    uint64_t unk_field_1[11];
    Vtbl_14065d6d0* vtbl;
};

extern "C" float FUN_14065d6d0(void* self)
{
    Obj_14065d6d0* obj;
    if (self != nullptr) {
        obj = reinterpret_cast<Obj_14065d6d0*>(reinterpret_cast<uint8_t*>(self) - 0x58);
    } else {
        obj = nullptr;
    }
    float half = DAT_14371c808;
    void* result = FUN_14006b1f0();
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x248);
    Vtbl_14065d6d0* vtbl = obj->vtbl;
    float value = vtbl->fn08(&obj->vtbl, arg);
    return value * half;
}
}   // namespace f4m_14065d6d0

// @f4 0x14065d720
namespace f4m_14065d720 {
extern "C" void* FUN_14006b1f0();
extern "C" float DAT_14371c820;

struct Vtbl_14065d6d0 {
    void* unk00;
    float (__fastcall* fn08)(void* self, void* arg);
};

struct Obj_14065d6d0 {
    uint64_t unk_field_1[11];
    Vtbl_14065d6d0* vtbl;
};

extern "C" float FUN_14065d720(void* self)
{
    Obj_14065d6d0* obj;
    if (self != nullptr) {
        obj = reinterpret_cast<Obj_14065d6d0*>(reinterpret_cast<uint8_t*>(self) - 0x58);
    } else {
        obj = nullptr;
    }
    float half = DAT_14371c820;
    void* result = FUN_14006b1f0();
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x248);
    Vtbl_14065d6d0* vtbl = obj->vtbl;
    float value = vtbl->fn08(&obj->vtbl, arg);
    return value * half;
}
}   // namespace f4m_14065d720

// @f4 0x14065d770
namespace f4m_14065d770 {
struct Primary_14065d770
{
    char pad[0x418];
    char* component;
};

bool FUN_14065df90(Primary_14065d770* self);
float FUN_140054d70(void* component, void* arg);

float FUN_14065d770(void* secondary, void* arg)
{
    float result = 0.0f;
    if (secondary)
    {
        Primary_14065d770* self = (Primary_14065d770*)((char*)secondary - 0x58);
        if (self && !FUN_14065df90(self))
            result = FUN_140054d70(self->component + 0xa8, arg);
    }
    return result;
}
}   // namespace f4m_14065d770

// @f4 0x14065d7e0
namespace f4m_14065d7e0 {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float DAT_14371c850;

float FUN_14065d7e0()
{
    return DAT_14371c850;
}
}   // namespace f4m_14065d7e0

// @f4 0x14065d7f0
namespace f4m_14065d7f0 {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float DAT_14371ca00;

float FUN_14065d7f0()
{
    return DAT_14371ca00;
}
}   // namespace f4m_14065d7f0

// @f4 0x14065da30
namespace f4m_14065da30 {
extern "C" void* FUN_14006b1f0(void* self);
extern "C" float FUN_1406a1f70(void* self, void* param);
extern "C" float DAT_14371ca48;
extern "C" float DAT_14371ca60;

extern "C" float FUN_14065da30(void* self)
{
    void* p = FUN_14006b1f0(self);
    void* param = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18);
    float c6 = DAT_14371ca48;
    float c7 = DAT_14371ca60;
    float v = FUN_1406a1f70(self, param);
    return v * c6 + c7;
}
}   // namespace f4m_14065da30

// @f4 0x14065da90
namespace f4m_14065da90 {
extern "C" void* FUN_14006b1f0(void* self);
extern "C" float FUN_1406a1f70(void* self, void* param);
extern "C" float DAT_14371ca78;
extern "C" float DAT_14371ca90;

extern "C" float FUN_14065da90(void* self)
{
    void* p = FUN_14006b1f0(self);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x248);
    float k6 = DAT_14371ca78;
    float k7 = DAT_14371ca90;
    float v = FUN_1406a1f70(self, arg);
    return v * k6 + k7;
}
}   // namespace f4m_14065da90

// @f4 0x14065daf0
namespace f4m_14065daf0 {
// addr: 0x14065daf0
// src: PC_PDB_2019 0x14065daf0
// src: public symbol name, PC_PDB_2019 0x14065daf0
// AiFormulas::AVDeriveHealth(apOwner, arInfo)

class ActorValueInfo_14065daf0;

class ActorValue_14065daf0
{
public:
    char pad00[0xc0];
    const ActorValueInfo_14065daf0* pEndurance;     // 0xc0
};

class ActorValueOwner_14065daf0
{
public:
    virtual void slot0();
    virtual float GetValue(const ActorValueInfo_14065daf0* akInfo) const;
    virtual float GetBaseValue(const ActorValueInfo_14065daf0* akInfo) const;
};

class ActorBase_14065daf0
{
public:
    virtual void v0();
    char pad08[0x50];
};

class Actor_14065daf0 : public ActorBase_14065daf0, public ActorValueOwner_14065daf0
{
};

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_14065daf0& FUN_14006b1f0();
// ActorValueInfo::ClampActorValue
float FUN_14069f6a0(const ActorValueInfo_14065daf0* apInfo, float afValue);
// Actor::GetLevel
uint16_t FUN_140d79e90(const Actor_14065daf0* apActor);

extern Actor_14065daf0* DAT_1459d6fd0;  // player
extern float DAT_14371cb20;             // health gained per endurance point per level
extern float DAT_14371cb08;             // health gained per endurance point
extern float DAT_14371cb38;             // health gained per level

float FUN_14065daf0(const ActorValueOwner_14065daf0* apOwner, const ActorValueInfo_14065daf0& arInfo)
{
    float fHealth = 0.0f;
    const Actor_14065daf0* pActor = static_cast<const Actor_14065daf0*>(apOwner);
    if (pActor && pActor == DAT_1459d6fd0)
    {
        const ActorValueInfo_14065daf0* pAV = FUN_14006b1f0().pEndurance;
        const ActorValueInfo_14065daf0* pClamp = FUN_14006b1f0().pEndurance;
        float fEndurance = FUN_14069f6a0(pClamp, pActor->GetBaseValue(pAV));
        int iLevel = FUN_140d79e90(pActor) - 1;
        int iBonus = iLevel > 0 ? iLevel : 0;
        fHealth = (DAT_14371cb20 * fEndurance + DAT_14371cb38) * (float)iBonus + DAT_14371cb08 * fEndurance;
    }
    return fHealth;
}
}   // namespace f4m_14065daf0

// @f4 0x14065dbe0
namespace f4m_14065dbe0 {
extern float DAT_14372c528;
extern float DAT_14371caa8;
extern float DAT_14371cac0;

class ActorValueInfo;
class Actor;

class ActorValue
{
public:
    char pad00[8];
    const ActorValueInfo* pHealth;          // 0x08
    char pad10[0x1e0 - 0x10];
    const ActorValueInfo* pFatigue;         // 0x1e0
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueOwner
{
public:
    virtual void slot0();
    virtual float GetValue(const ActorValueInfo* akInfo) const;
    virtual float GetBaseValue(const ActorValueInfo* akInfo) const;
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual float GetModifier(uint32_t aeModifier, const ActorValueInfo* akInfo) const;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kAPMax = 0x9c };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class AiFormulas
{
public:
    static float AVDeriveFatigueAPMax(const ActorValueOwner* apOwner, const ActorValueInfo&);
};

// src: PC_PDB_2019 0x14065dbe0
float AiFormulas::AVDeriveFatigueAPMax(const ActorValueOwner* apOwner, const ActorValueInfo&)
{
    const ActorValueInfo* pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
    float fBase = apOwner->GetBaseValue(pInfo);
    pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
    float fMod = apOwner->GetModifier(1, pInfo);
    float fTotal = fMod + fBase;
    pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pFatigue;
    float ffatigue = apOwner->GetValue(pInfo);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kAPMax, (Actor*)((char*)apOwner - 0x58), &ffatigue);
    float fMin = DAT_14371caa8 * fTotal;
    float fResult = powf((DAT_14372c528 - ffatigue) / DAT_14372c528, DAT_14371cac0) * (fTotal - fMin) + fMin;
    return fResult >= 0.0f ? fResult : 0.0f;
}
}   // namespace f4m_14065dbe0

// @f4 0x14065dd80
namespace f4m_14065dd80 {
extern const float DAT_14371cb68;
extern const float DAT_142c48d60;
extern const float DAT_14371cb50;

void FUN_14065dd80(float value, float* target)
{
    float result = (DAT_14371cb68 * value + DAT_14371cb50) * *target;
    float one = DAT_142c48d60;
    *target = result;
    if (result > one)
        *target = result;
    else
        *target = one;
}
}   // namespace f4m_14065dd80

// @f4 0x14065ddc0
namespace f4m_14065ddc0 {
// Threshold record: the intelligence-value threshold lives at +0x08.
struct IntelligenceThreshold {
    unsigned long long unk00;
    unsigned int threshold;
};

// Last (highest-priority) pointer of a three-entry descending pointer table.
extern IntelligenceThreshold* DAT_1437192d8;

// src: PC_PDB_2019 0x14065ddc0
class AiFormulas {
public:
    static unsigned int GetIntelligenceLevel(unsigned int auiIntelligenceValue);
};
unsigned int AiFormulas::GetIntelligenceLevel(unsigned int auiIntelligenceValue)
{
    unsigned int level = 0;
    unsigned int remaining = 3;
    IntelligenceThreshold** entry = &DAT_1437192d8;
loop:
    if (level != 0) goto done;
    IntelligenceThreshold* p = *entry;
    if (auiIntelligenceValue >= p->threshold) level = remaining;
    --entry;
    --remaining;
    if (remaining != 0) goto loop;
done:
    return level;
}
}   // namespace f4m_14065ddc0

// @f4 0x14065ddf0
namespace f4m_14065ddf0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14065ddf0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14065ddf0

// @f4 0x14065de00
namespace f4m_14065de00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14065de00(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14065de00

// @f4 0x14065de50
namespace f4m_14065de50 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14065de50(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14065de50

// @f4 0x14065dec0
namespace f4m_14065dec0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14065dec0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14065dec0

// @f4 0x14065df20
namespace f4m_14065df20 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_14065df20(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14065df20

// @f4 0x14065df90
namespace f4m_14065df90 {
class ActorValueInfo;
class ActorValue;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue {
public:
    char pad00[0x2a0];
    ActorValueInfo* pTarget;            // 0x2a0
};

class TESRace
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual bool Check(int arg);        // 0xe8
};

class Actor
{
public:
    bool GetEssential(bool arFlag) const;

    char pad00[0x418];
    TESRace* pRace;                     // 0x418
};

extern bool DAT_14371c970;
extern Actor* DAT_1459d6fd0;

namespace {

// src: PC_PDB_2019 0x14065df90
bool AVDeriveRegenRate_CheckException(const Actor& arActor, const ActorValueInfo& arInfo)
{
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pTarget
        && DAT_14371c970
        && &arActor != DAT_1459d6fd0
        && arActor.pRace->Check(0)
        && !arActor.GetEssential(true))
        return true;
    return false;
}

}
}   // namespace f4m_14065df90
