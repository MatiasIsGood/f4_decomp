// src/f4staging/f4blk_140dc0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"

// @f4 0x140dc30e0
namespace f4m_140dc30e0 {
extern float DAT_142c48d68;

uint32_t FUN_140dc30e0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 - 0x68);
    const float value31 = DAT_142c48d68;
    *reinterpret_cast<uint32_t*>(arg2) = value1;
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(arg1 - 0x64);
    const float value161 = *reinterpret_cast<const float*>(arg2);
    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value131;
    const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg1 - 0x60);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value221;
    if (!(value31 != value161)) {
        *reinterpret_cast<uint32_t*>(arg2) = 0;
    }
    return value221;
}
}   // namespace f4m_140dc30e0

// @f4 0x140dc31d0
namespace f4m_140dc31d0 {
struct NiPoint3 {
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 DAT_145c08da0;

class MovementController {
public:
    virtual void Unk00();
};

class VehicleBody {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void Unk3d();
    virtual void Unk3e();
    virtual void Unk3f();
    virtual void* GetPhysics();

    uint8_t unk008[0x248];
    NiPoint3 velocity;
};

class Actor {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual void Unk0be();
    virtual void Unk0bf();
    virtual bool IsMovementBlocked(bool checkMount);

    uint8_t unk008[0x2f8];
    void* vehicle;
};

struct ActorHost;
Actor* FUN_140e0f8e0(ActorHost* host);
VehicleBody* FUN_140e72d50(void* vehicle);
void FUN_14040c4f0(Actor* actor, NiPoint3* velocity);

struct SpeedSource {
    float FUN_140dc31d0();
};

// The current speed of the owning actor (its vehicle's speed when riding).
float SpeedSource::FUN_140dc31d0() {
    NiPoint3 velocity(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
    Actor* actor = FUN_140e0f8e0(reinterpret_cast<ActorHost*>(reinterpret_cast<char*>(this) - 0x128));
    VehicleBody* body;
    if (actor->vehicle && (body = FUN_140e72d50(actor->vehicle)) != 0 && body->GetPhysics() && !actor->IsMovementBlocked(true)) {
        velocity = body->velocity;
    } else {
        FUN_14040c4f0(actor, &velocity);
    }
    return sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
}
}   // namespace f4m_140dc31d0

// @f4 0x140dc3cd0
namespace f4m_140dc3cd0 {
namespace Movement
{
    // src: PDB 1.10.155
    struct MaxSpeeds
    {
        float Speeds[7][4];
    };

    // src: PDB 1.10.155
    struct TypeData
    {
        BSFixedString TypeName;
        MaxSpeeds DefaultData;
        float fFloatHeight;
        float fFlightAngleGain;
    };
}

enum RaceFlag2
{
    RaceFlag2_AllowRun = 10
};

template <class E, class U>
struct BSTEnumSet
{
    U bits;

    bool IsSet(E flag) const
    {
        return (bits >> flag) & 1;
    }
};

// src: PDB 1.10.155
struct ActorValue
{
    unsigned char pad_0000[0x210];
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    unsigned char pad_0218[0x20];
    ActorValueInfo* pSPEED_MULT;
};

// src: PDB 1.10.155
class TESRace
{
public:
    unsigned char pad_0000[0x180];
    struct RaceData
    {
        unsigned char pad_0000[0x58];
        BSTEnumSet<RaceFlag2, unsigned int> uiFlags2;
    } Data;
};

class ActorMovementView : public TESObjectREFR
{
public:
    unsigned char pad_0110[0x308];
    TESRace* pRace;

    void FUN_140dc3cd0(Movement::TypeData& arInOutMovementTypeData) const;
};

extern "C"
{
    extern const float DAT_142c48d60;
    extern const unsigned char DAT_142c48f30;
    extern const float DAT_142c4b198;
    extern const float DAT_142c4b7a8;
    extern unsigned DAT_1437925c4;
    extern float DAT_143792af0;
    extern ActorMovementView* DAT_1459d6fd0;
}

extern "C"
{
    ActorValue* FUN_14006b1f0();
    float FUN_1403f8540(ActorMovementView const* actor);
    void FUN_140560d00(int entryPoint, ActorMovementView* actor, float* value);
    float FUN_140663bc0(float drawnWeaponWeight);
    float FUN_140ca6740(ActorMovementView const* actor);
    bool FUN_140d72380(ActorMovementView const* actor);
    void FUN_140daff70(ActorMovementView const* actor, Movement::TypeData& movementTypeData);
    void FUN_140dec080(Movement::MaxSpeeds* speeds, float factor);
    void FUN_140dec130(Movement::MaxSpeeds* speeds, float factor);
    void FUN_140dec1b0(Movement::MaxSpeeds* speeds, float factor);
    unsigned char FUN_140df76c0(ActorMovementView const* actor);
}

// src: PC_PDB_2019 0x140dc3cd0
void ActorMovementView::FUN_140dc3cd0(Movement::TypeData& arInOutMovementTypeData) const
{
    FUN_140daff70(this, arInOutMovementTypeData);

    float fweightFactor = DAT_142c4b7a8;
    FUN_140560d00(97, const_cast<ActorMovementView*>(this), &fweightFactor);
    fweightFactor = fweightFactor * DAT_142c4b198;

    const float drawnWeaponWeight = FUN_140ca6740(this);
    const float havokMovementMultiplier = FUN_140663bc0(drawnWeaponWeight);
    float v6 = DAT_142c48d60;
    const float runSpeedFactor = (v6 - havokMovementMultiplier) * (v6 - fweightFactor) + havokMovementMultiplier;
    FUN_140dec130(&arInOutMovementTypeData.DefaultData, runSpeedFactor);

    const float scale = FUN_1403f8540(this);
    FUN_140dec1b0(&arInOutMovementTypeData.DefaultData, scale);

    ActorValue* actorValues = FUN_14006b1f0();
    const float speedValue = GetActorValue(*actorValues->pSPEED_MULT);
    const float speedValueFactor = fabsf(speedValue) * DAT_142c4b198;
    if (speedValueFactor != 0.0f)
        v6 = speedValueFactor;
    FUN_140dec1b0(&arInOutMovementTypeData.DefaultData, v6);

    if (this == DAT_1459d6fd0 || FUN_140df76c0(this) != DAT_1437925c4 || pRace->Data.uiFlags2.IsSet(RaceFlag2_AllowRun))
    {
        if (!FUN_140d72380(this))
        {
            unsigned int* speed = reinterpret_cast<unsigned int*>(&arInOutMovementTypeData.DefaultData.Speeds[0][2]);
            for (__int64 index = 7; index != 0; --index)
            {
                speed[0] = speed[-1];
                speed += 4;
            }
        }
    }
    else
    {
        FUN_140dec1b0(&arInOutMovementTypeData.DefaultData, 0.0f);
    }

    actorValues = FUN_14006b1f0();
    float rotationSpeedFactor = DAT_143792af0;
    const float rotationSpeedValue = GetActorValue(*actorValues->pROTATION_SPEED_CONDITION) * DAT_142c4b198;
    if (rotationSpeedFactor <= rotationSpeedValue)
        rotationSpeedFactor = rotationSpeedValue;
    FUN_140dec080(&arInOutMovementTypeData.DefaultData, rotationSpeedFactor);
    arInOutMovementTypeData.fFlightAngleGain = rotationSpeedFactor * arInOutMovementTypeData.fFlightAngleGain;
}
}   // namespace f4m_140dc3cd0
