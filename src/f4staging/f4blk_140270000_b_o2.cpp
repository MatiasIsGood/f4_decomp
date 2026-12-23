// src/f4staging/f4blk_140270000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14027b8e0
namespace f4m_14027b8e0 {
extern const char DAT_142c68ec0[];

const char* FUN_14027b8e0(int32_t index)
{
    switch (index)
    {
    case 0: return "CONVEX";
    case 1: return "CONVEX_POLYTOPE";
    case 2: return "SPHERE";
    case 3: return "CAPSULE";
    case 4: return "TRIANGLE";
    case 5: return "COMPRESSED_MESH";
    case 6: return "EXTERN_MESH";
    case 7: return "STATIC_COMPOUND";
    case 8: return "DYNAMIC_COMPOUND";
    case 9: return "HEIGHT_FIELD";
    case 10: return "COMPRESSED_HEIGHT_FIELD";
    case 11: return "SCALED_CONVEX";
    case 12: return "MASKED";
    case 13: return "MASKED_COMPOUND";
    case 14: return DAT_142c68ec0;
    case 15: return "DUMMY";
    case 16: return "USER_0";
    case 17: return "USER_1";
    case 18: return "USER_2";
    case 19: return "USER_3";
    default: return "INVALID";
    }
}
}   // namespace f4m_14027b8e0

// @f4 0x14027ba00
namespace f4m_14027ba00 {
namespace NVFlex
{
// src: PC_PDB_2019 0x14027ba00
NiPoint3 NiPoint3Max(NiPoint3 const& a, NiPoint3 const& b)
{
    NiPoint3 result;
    result.x = a.x > b.x ? a.x : b.x;
    result.y = a.y > b.y ? a.y : b.y;
    result.z = a.z > b.z ? a.z : b.z;
    return result;
}
}
}   // namespace f4m_14027ba00

// @f4 0x14027bac0
namespace f4m_14027bac0 {
struct Point3 {
    float x;
    float y;
    float z;
};

float FUN_141b12f30();

// Returns the point moved along each axis by a fresh number from the routine times `amount`.
Point3 FUN_14027bac0(const Point3& point, float amount)
{
    Point3 result = point;
    result.x += FUN_141b12f30() * amount;
    result.y += FUN_141b12f30() * amount;
    result.z += FUN_141b12f30() * amount;
    return result;
}
}   // namespace f4m_14027bac0

// @f4 0x14027bb30
namespace f4m_14027bb30 {
extern float DAT_142c52e94;

float FUN_141b12f30();

struct Point3 {
    float x;
    float y;
    float z;
};

struct Mover {
    Point3 position;           // 0x00

    Mover* FUN_14027bb30(const Point3* source);
};

Mover* Mover::FUN_14027bb30(const Point3* source)
{
    this->position.x = source->x;
    this->position.y = source->y;
    this->position.z = source->z;
    this->position.x += FUN_141b12f30() * DAT_142c52e94;
    this->position.y += FUN_141b12f30() * DAT_142c52e94;
    this->position.z += FUN_141b12f30() * DAT_142c52e94;
    return this;
}
}   // namespace f4m_14027bb30
