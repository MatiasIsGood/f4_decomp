// src/f4staging/f4blk_141020000_5_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141025390
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141025390 {
#define NIPOINT3_SPECIAL_MEMBERS

namespace CombatMathUtilities
{
    class Shape
    {
        char shapeData[0x4];
    };

    struct __declspec(align(16)) Axis
    {
        float x, y, z, w;
    };

    class __declspec(align(16)) Box : public Shape
    {
    public:
        Axis Axes[3];
        NiPoint3 Center;
        NiPoint3 Extents;
    };
}

class CombatObject
{
public:
    virtual ~CombatObject();
    char objectData[8];
};

class CombatCluster : public CombatObject
{
public:
    NiPoint3 GetPosition(const NiPoint3& arLocation) const;

    char MemberArray[0x18];
    CombatMathUtilities::Box Box;
    float fHeading;
};

NiPoint3 CombatCluster::GetPosition(const NiPoint3& arLocation) const
{
    auto t1 = arLocation.y;
    NiPoint3 kLocal(
        Box.Axes[0].x * (arLocation.x - (&Box.Center.x)[0]) + Box.Axes[0].y * (t1 - Box.Center.y) + Box.Axes[0].z * (arLocation.z - Box.Center.z),
        Box.Axes[0x1].x * (arLocation.x - Box.Center.x) + Box.Axes[1].y * (t1 - Box.Center.y) + Box.Axes[1].z * (arLocation.z - Box.Center.z),
        Box.Axes[2].x * (arLocation.x - Box.Center.x) + Box.Axes[2].y * (t1 - Box.Center.y) + Box.Axes[2].z * (arLocation.z - Box.Center.z));
    return NiPoint3(kLocal.x / Box.Extents.x, kLocal.y / Box.Extents.y, kLocal.z / Box.Extents.z);
}
}   // namespace f4m_141025390
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
