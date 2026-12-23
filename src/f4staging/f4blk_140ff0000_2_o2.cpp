// src/f4staging/f4blk_140ff0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x140ff2030
namespace f4m_140ff2030 {
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float GetSquaredDistance(const NiPoint3& pt) const
    {
        float dx = x - pt.x;
        float dy = y - pt.y;
        float dz = z - pt.z;
        return dx * dx + dy * dy + dz * dz;
    }
    float x, y, z;
};

struct NiPoint2
{
    float x, y;
};

struct CombatRange
{
    bool InRangeSquared(float distSq, float radius) const
    {
        float minDist = radius + fMin;
        float maxDist = radius + fMax;
        return distSq >= minDist * minDist && distSq <= maxDist * maxDist;
    }
    float fMin;     // 0xac
    float fMax;     // 0xb0
};

struct ActorData
{
    char pad00[0x1bc];
    float fRadius;          // 0x1bc
};

struct CombatActor
{
    char pad00[0x50];
    ActorData* pData;       // 0x50
};

class CombatAimController
{
public:
    virtual ~CombatAimController();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void UpdateAim();               // 0x68

    char pad08[8];
    CombatActor* pActor;                    // 0x10
    char pad18[0x20];
    float fTimeToUpdate;                    // 0x38
    char pad3c[4];
};

extern const float DAT_145ac7a08;

class CombatProjectileAimController : public CombatAimController
{
public:
    bool CheckRange();

    void* pProjectile;                      // 0x40
    float fProjectileSpeed;                 // 0x48
    float fProjectileRadius;                // 0x4c
    float fProjectileDelay;                 // 0x50
    NiPoint3 AnticipatedLocation;           // 0x54
    NiPoint3 AnticipatedRotation;           // 0x60
    NiPoint2 AnticipatedAimAngles;          // 0x6c
    NiPoint3 AnticipatedFireLocation;       // 0x74
    NiPoint3 TargetLocation;                // 0x80
    NiPoint3 TargetLocationOffset;          // 0x8c
    NiPoint3 AimOffset;                     // 0x98
    float fImpactTime;                      // 0xa4
    float fFireTime;                        // 0xa8
    CombatRange Range;                      // 0xac
};

// src: PC_PDB_2019 0x140ff2030
bool CombatProjectileAimController::CheckRange()
{
    if (fTimeToUpdate < DAT_145ac7a08)
        UpdateAim();
    float radius = pActor->pData->fRadius;
    float maxDist = radius + Range.fMax;
    float minDist = radius + Range.fMin;
    float distSq = AnticipatedLocation.GetSquaredDistance(TargetLocation);
    return distSq >= minDist * minDist && !(distSq > maxDist * maxDist);
}
}   // namespace f4m_140ff2030

// @f4 0x140ff20e0
namespace f4m_140ff20e0 {
// FUN_140ff20e0: per-frame update: refreshes the object when the global time has passed its
// next-refresh time, then advances the interpolated value toward its target scaled by the
// global rate.

extern float DAT_145ac7a08;
extern float DAT_145ad71f8;

struct InterpRange
{
    float FUN_140ca6970(const void* a_bounds);
};

struct InterpValue
{
    void FUN_1410b8b10(void* a_target, float a_amount, float a_step);
};

class TimedInterpolator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Refresh();

    void FUN_140ff20e0(float a_delta);

    unsigned char pad08[0x10];
    unsigned char target[0x20];
    float nextRefresh;
    unsigned char pad3c[0x24];
    InterpRange range;
    unsigned char pad61[0xb];
    unsigned char bounds[0x8];
    InterpValue value;
};

void TimedInterpolator::FUN_140ff20e0(float a_delta)
{
    if (DAT_145ac7a08 > nextRefresh) {
        Refresh();
    }
    float amount = range.FUN_140ca6970(bounds);
    value.FUN_1410b8b10(target, amount, DAT_145ad71f8 * a_delta);
}
}   // namespace f4m_140ff20e0

// @f4 0x140ff2630
namespace f4m_140ff2630 {
extern const float DAT_142c48d68;

// A 3D point.
struct Point_140ff2630
{
    float x;
    float y;
    float z;
};

struct Object_140ff2630
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void Handle(void* a, void* b, Point_140ff2630* point, void* data); // slot 11

    void FUN_140ff2630(void* a, void* b);

    uint8_t pad08[0x78];
    uint8_t data[8]; // 0x80
};

void Object_140ff2630::FUN_140ff2630(void* a, void* b)
{
    Point_140ff2630 point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = DAT_142c48d68;
    Handle(a, b, &point, data);
}
}   // namespace f4m_140ff2630

// @f4 0x140ff2670
namespace f4m_140ff2670 {
// src: modding community (NiPoint3)
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }

    float x;
    float y;
    float z;
};

// src: RTTI (.?AVCombatProjectileAimController@@); fields from this function
class CombatProjectileAimController {
public:
    virtual ~CombatProjectileAimController();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void AimAt(void* a, void* b, const NiPoint3& limits, const NiPoint3& target);

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    uint32_t unk88;
    NiPoint3 aimOffset;  // 8C
};

// src: RTTI (slot 6 of CombatProjectileAimController's vtable) and a reasoned name. Aims at the given point shifted by
// the controller's aim offset, with no limit on the vertical spread.
void AimAtOffset(CombatProjectileAimController* controller, void* a, void* b, const NiPoint3& point)
{
    controller->AimAt(a, b, NiPoint3(0.0f, 0.0f, FLT_MAX), point + controller->aimOffset);
}
}   // namespace f4m_140ff2670

// @f4 0x140ff2e50
namespace f4m_140ff2e50 {
// Tracked entry: a key part at 0x18 and state flags at 0x34.
struct TrackedEntry
{
    uint8_t headerData[0x18];
    uint8_t key[0x1c];  // 0x18
    uint32_t flags;     // 0x34

    void FUN_140ff2e50();
};

void FUN_140ff1f90(TrackedEntry* entry, void* key);

// Marks the entry as removed (clears bit 8, sets bit 6) and processes its key.
void TrackedEntry::FUN_140ff2e50()
{
    flags &= ~0x100u;
    flags |= 0x40;
    FUN_140ff1f90(this, key);
}
}   // namespace f4m_140ff2e50

// @f4 0x140ff2e70
namespace f4m_140ff2e70 {
// Clears the flag word at +0x34.
// src: reasoned name

class FlagWordOwner
{
public:
    void Apply();

    char pad00[0x34];
    unsigned int m_flags;   // +0x34
};

void FlagWordOwner::Apply()
{
    m_flags &= 0xffffffbf;
}
}   // namespace f4m_140ff2e70

// @f4 0x140ff2ff0
namespace f4m_140ff2ff0 {
extern void FUN_140ca67a0(uint64_t, uint64_t);
extern uint8_t FUN_140ff3070(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t FUN_140ff2ff0(uint64_t argument1, uint64_t argument2, uint64_t argument3, float *argument4, uint64_t argument5, uint64_t argument6, float *argument7)
{
  uint32_t value1;

  value1 = FUN_140ff3070(argument1, argument2, argument3, argument6, (uint64_t)argument7);
  FUN_140ca67a0(argument5, (uint64_t)argument7);
  *argument7 = *argument4 + *argument7;
  argument7[1] = argument4[1] + argument7[1];
  argument7[2] = argument4[2] + argument7[2];
  return value1;
}
}   // namespace f4m_140ff2ff0
