// src/f4staging/f4blk_141020000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14102a360
namespace f4m_14102a360 {
void FUN_141036050(void* object, void** results, void* context);

uint64_t FUN_14102a360(void* object, uint64_t value, void* context)
{
    uint64_t result = 0;
    void* slots[2];
    slots[0] = &value;
    slots[1] = &result;
    FUN_141036050(object, slots, context);
    return result;
}
}   // namespace f4m_14102a360

// @f4 0x14102a3a0
namespace f4m_14102a3a0 {
void FUN_141035b20(void* object, void** results, void* context);

uint64_t FUN_14102a3a0(void* object, uint64_t value, void* context)
{
    uint64_t result = 0;
    void* slots[2];
    slots[0] = &value;
    slots[1] = &result;
    FUN_141035b20(object, slots, context);
    return result;
}
}   // namespace f4m_14102a3a0

// @f4 0x14102ab20
namespace f4m_14102ab20 {
class NiPoint3_14102abf0
{
public:
    NiPoint3_14102abf0() {}
    NiPoint3_14102abf0(const NiPoint3_14102abf0& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3_14102abf0& operator=(const NiPoint3_14102abf0& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3_14102abf0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_14102abf0 operator+(const NiPoint3_14102abf0& p) const { return NiPoint3_14102abf0(x + p.x, y + p.y, z + p.z); }
    NiPoint3_14102abf0 operator-(const NiPoint3_14102abf0& p) const { return NiPoint3_14102abf0(x - p.x, y - p.y, z - p.z); }
    NiPoint3_14102abf0 operator*(float s) const { return NiPoint3_14102abf0(x * s, y * s, z * s); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float x, y, z;
};

class CombatGroup_14102abf0
{
public:
    float FUN_14102ab20(NiPoint3_14102abf0& arCenter) const;
    void FUN_14102adb0(NiPoint3_14102abf0* apCorners, bool abFlag) const;
};

// addr: 0x14102abf0
// src: reasoned from PC_PDB_2019 0x14102abf0 (CombatGroup::ComputeTargetBoundingSphere)
// The center is the midpoint of the two opposite box corners, the result is the squared span.
float CombatGroup_14102abf0::FUN_14102ab20(NiPoint3_14102abf0& arCenter) const
{
    NiPoint3_14102abf0 corners[8];
    FUN_14102adb0(corners, false);
    arCenter = (corners[0] + corners[7]) * 0.5f;
    return (corners[0] - corners[7]).SqrLength();
}
}   // namespace f4m_14102ab20

// @f4 0x14102abf0
namespace f4m_14102abf0 {
class NiPoint3_14102abf0
{
public:
    NiPoint3_14102abf0() {}
    NiPoint3_14102abf0(const NiPoint3_14102abf0& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3_14102abf0& operator=(const NiPoint3_14102abf0& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3_14102abf0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_14102abf0 operator+(const NiPoint3_14102abf0& p) const { return NiPoint3_14102abf0(x + p.x, y + p.y, z + p.z); }
    NiPoint3_14102abf0 operator-(const NiPoint3_14102abf0& p) const { return NiPoint3_14102abf0(x - p.x, y - p.y, z - p.z); }
    NiPoint3_14102abf0 operator*(float s) const { return NiPoint3_14102abf0(x * s, y * s, z * s); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float x, y, z;
};

class CombatGroup_14102abf0
{
public:
    float FUN_14102abf0(NiPoint3_14102abf0& arCenter) const;
    void FUN_14102af60(NiPoint3_14102abf0* apCorners, bool abFlag) const;
};

// addr: 0x14102abf0
// src: reasoned from PC_PDB_2019 0x14102abf0 (CombatGroup::ComputeTargetBoundingSphere)
// The center is the midpoint of the two opposite box corners, the result is the squared span.
float CombatGroup_14102abf0::FUN_14102abf0(NiPoint3_14102abf0& arCenter) const
{
    NiPoint3_14102abf0 corners[8];
    FUN_14102af60(corners, false);
    arCenter = (corners[0] + corners[7]) * 0.5f;
    return (corners[0] - corners[7]).SqrLength();
}
}   // namespace f4m_14102abf0

// @f4 0x14102acc0
namespace f4m_14102acc0 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

class CombatGroup
{
public:
    void ComputeMemberBoundingBox(NiPoint3*, bool) const;
    void ComputeTargetBoundingBox(NiPoint3*, bool) const;
    float ComputeTotalBoundingSphere(NiPoint3& arCenter) const;
};

// src: PC_PDB_2019 0x14102acc0
float CombatGroup::ComputeTotalBoundingSphere(NiPoint3& arCenter) const
{
    NiPoint3 corners[8]; // Eight corners of the combined bounding box.
    ComputeMemberBoundingBox(corners, false);
    ComputeTargetBoundingBox(corners, true);
    arCenter = (corners[0] + corners[7]) * 0.5f;
    return (corners[0] - corners[7]).SqrLength();
}
}   // namespace f4m_14102acc0
