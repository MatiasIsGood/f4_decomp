// src/f4staging/f4blk_1410a0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1410a7580
namespace f4m_1410a7580 {
extern float DAT_145ac7a08;

struct Inner
{
    uint8_t unknown000[0x44];
    uint8_t unknown044;
};

struct Object
{
    uint8_t unknown000[0xb8];
    Inner* unknown0b8;
};

struct Target
{
    uint8_t unknown000[0x4c];
    float unknown04c;
};

bool FUN_1410a7580(Target* target, Object* object)
{
    if (object != nullptr)
    {
        Inner* inner = object->unknown0b8;
        if (inner != nullptr && inner->unknown044 == 8)
        {
            if (DAT_145ac7a08 < target->unknown04c)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_1410a7580

// @f4 0x1410a75d0
namespace f4m_1410a75d0 {
float FUN_1406c7d90(float a, float b);
float FUN_141b8f7d0(NiPoint3 const* v);

extern float DAT_1437232d0;
extern float DAT_145ad8748;
extern float DAT_142c4b1a0;
extern float DAT_142c48f30[4];

class CombatThreat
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
    virtual bool CheckDetection(NiPoint3 const& arActorLocation, float afActorHeading) const;

    char pad10[0x10];
    NiPoint3 ThreatLocation;
};

// src: PC_PDB_2019 0x1410a75d0
bool CombatThreat::CheckDetection(NiPoint3 const& arActorLocation, float afActorHeading) const
{
    NiPoint3 vec;
    vec.x = ThreatLocation.x - arActorLocation.x;
    vec.y = ThreatLocation.y - arActorLocation.y;
    vec.z = ThreatLocation.z - arActorLocation.z;

    float angle;
    if (vec.x != 0.0f || vec.y != 0.0f)
        angle = FUN_141b8f7d0(&vec);
    else
        angle = afActorHeading;

    float delta = FUN_1406c7d90(afActorHeading, angle);
    float limit = DAT_145ad8748 * DAT_1437232d0 * DAT_142c4b1a0;
    return limit > (delta >= 0.0f ? delta : -delta);
}
}   // namespace f4m_1410a75d0

// @f4 0x1410a7a20
namespace f4m_1410a7a20 {
// The float threshold.  src: reasoned name
extern "C" float DAT_145ac7a08;

// Runs the final test on the object.  src: reasoned name
extern "C" bool FUN_140e00c30(void* aObject);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x4c];
    float m_f4c;  // 0x4c
};

// The sub-record.  src: reasoned name
struct Sub
{
    char pad000[0x44];
    unsigned char m_b44;  // 0x44
};

// The candidate object.  src: reasoned name
struct Obj
{
    char pad000[0x1a];
    unsigned char m_b1a;  // 0x1a
    char pad01b[0x9d];
    void* m_pB8;          // 0xb8
};

// Reports whether the object qualifies.
// src: reasoned name
bool FUN_1410a7a20(Self* self, Obj* a2)
{
    if (a2 != NULL)
    {
        Sub* sub = (Sub*)a2->m_pB8;
        if (sub != NULL)
        {
            if (sub->m_b44 == 8)
            {
                if (DAT_145ac7a08 < self->m_f4c)
                    return FUN_140e00c30(a2->m_b1a == 0x41 ? a2 : NULL);
            }
        }
    }
    return false;
}
}   // namespace f4m_1410a7a20
