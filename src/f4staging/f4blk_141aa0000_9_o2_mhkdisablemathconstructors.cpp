// src/f4staging/f4blk_141aa0000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa9820
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aa9820 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry;

enum hkDisplayGeometryType
{
    HK_DISPLAY_SPHERE,
    HK_DISPLAY_BOX,
    HK_DISPLAY_CAPSULE,
    HK_DISPLAY_CYLINDER,
    HK_DISPLAY_CONE
};

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkDisplayGeometry(hkDisplayGeometryType type) : m_type(type), m_geometry(0)
    {
        m_transform.setIdentity();
    }
    virtual ~hkDisplayGeometry();

protected:
    hkGeometry* m_geometry;             // 0x10
    hkTransformf m_transform;           // 0x20
    hkDisplayGeometryType m_type;       // 0x60
};

class hkDisplayCone : public hkDisplayGeometry
{
public:
    hkDisplayCone(hkReal coneAngle, hkReal coneHeight, int numSegments, const hkVector4f& coneAxis, const hkVector4f& startPos);
    virtual ~hkDisplayCone();

protected:
    hkVector4f m_startPos;              // 0x70
    hkVector4f m_coneAxis;              // 0x80
    int m_numSegments;                  // 0x90
    hkReal m_coneAngle;                 // 0x94
    hkReal m_coneHeight;                // 0x98
};

// src: PC_PDB_2019 0x141aa9820
hkDisplayCone::hkDisplayCone(hkReal coneAngle, hkReal coneHeight, int numSegments, const hkVector4f& coneAxis, const hkVector4f& startPos)
    : hkDisplayGeometry(HK_DISPLAY_CONE),
      m_startPos(startPos),
      m_coneAxis(coneAxis),
      m_numSegments(numSegments),
      m_coneAngle(coneAngle),
      m_coneHeight(coneHeight)
{
}
}   // namespace f4m_141aa9820
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa9cf0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aa9cf0 {
// src: rebuilt from the listing and PDB layouts (Havok 2014 hkDisplayCone.h:50 declaration; body not in the SDK)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkDisplayCone::generateConeVertices (0x141aa9cf0, 490 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?generateConeVertices@hkDisplayCone@@IEAAXAEAV?$hkArray@VhkVector4f@@UhkContainerHeapAllocator@@@@@Z
// signature:  protected: void __cdecl hkDisplayCone::generateConeVertices(class hkArray<class hkVector4f,struct hkContainerHeapAllocator> &)
// params:     hkArray<hkVector4f,hkContainerHeapAllocator> & conePoints
// locals:     rotationFromNormal, rotationAboutAxis, offsetDirection, perpVector  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414d7140 hkArrayUtil::_reserve
// callee:     0x14169a0a0 hkQuaternionf::setAxisAngle
// callee:     0x1416541e0 hkVector4f::setRotatedDir
//   note:     hkArrayUtil::_reserve is a member of the shared hkArrayUtil: public: static struct hkResult __cdecl hkArrayUtil::_reserve(class hkMemoryAllocator &,void *,int,int)
//   note:     hkQuaternionf::setAxisAngle is a member of the shared hkQuaternionf: public: void __cdecl hkQuaternionf::setAxisAngle(class hkVector4f const &,float)
//   note:     hkVector4f::setRotatedDir is a member of the shared hkVector4f: public: void __cdecl hkVector4f::setRotatedDir(class hkQuaternionf const &,class hkVector4f const &)
// lines:      24 statement groups from the dev PDB line table (1.10.155 rva 0x1aa9ce0, relocations only)
//   +0x00..+0x17 hkdisplaycone.cpp:52  6 ins
//   +0x18..+0x2a hkdisplaycone.cpp:58  4 ins
//   +0x2b..+0x30 hkdisplaycone.cpp:52  2 ins
//   +0x31..+0x5e hkdisplaycone.cpp:58  12 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@
//   +0x5f..+0x6f hkdisplaycone.cpp:62  3 ins
//   +0x70..+0x79 hkdisplaycone.cpp:65  2 ins
//   +0x7a..+0xd7 hkdisplaycone.cpp:62  27 ins
//   +0xd8..+0x11f hkdisplaycone.cpp:63  20 ins
//   +0x120..+0x127 hkdisplaycone.cpp:65  1 ins
//   +0x128..+0x132 hkdisplaycone.cpp:63  3 ins
//   +0x133..+0x13f hkdisplaycone.cpp:65  2 ins  calls ?setAxisAngle@hkQuaternionf@@QEAAXAEBVhkVector4f@@M@Z
//   +0x140..+0x15f hkdisplaycone.cpp:67  6 ins  calls ?setAxisAngle@hkQuaternionf@@QEAAXAEBVhkVector4f@@M@Z
//   +0x160..+0x175 hkdisplaycone.cpp:71  4 ins  calls ?setRotatedDir@hkVector4f@@QEAAXAEBVhkQuaternionf@@AEBV1@@Z
//   +0x176..+0x17f hkdisplaycone.cpp:73  3 ins
//   +0x180..+0x181 hkdisplaycone.cpp:58  1 ins
//   +0x182..+0x188 hkdisplaycone.cpp:75  2 ins
//   +0x189..+0x197 hkdisplaycone.cpp:78  3 ins
//   +0x198..+0x19b hkdisplaycone.cpp:75  1 ins
//   +0x19c..+0x1a3 hkdisplaycone.cpp:76  1 ins
//   +0x1a4..+0x1a6 hkdisplaycone.cpp:77  1 ins
//   +0x1a7..+0x1aa hkdisplaycone.cpp:76  1 ins
//   +0x1ab..+0x1b7 hkdisplaycone.cpp:77  3 ins
//   +0x1b8..+0x1ca hkdisplaycone.cpp:78  5 ins  calls ?setRotatedDir@hkVector4f@@QEAAXAEBVhkQuaternionf@@AEBV1@@Z
//   +0x1cb..+0x1e9 hkdisplaycone.cpp:80  8 ins
//   statement order: 52 58 52 58 62 65 62 63 65 63 65 67 71 73 58 75 78 75 76 77 76 77 78 80
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkDisplayCone.obj  (module hkDisplayCone.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Visualize/Shape/hkDisplayCone.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Visualize/hkVisualize.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/visualize/shape/hkdisplaycone.h:14
// types:      4 defined here, 0 forward-declared, 1 enums
// enums:      hkDisplayGeometryType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayCone;
class hkDisplayGeometry;
struct hkGeometry;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
// Havok/common/visualize/shape/hkdisplaygeometry.h:19  (size 0x70)
class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
// Havok/common/visualize/shape/hkdisplaycone.h:14  (size 0xa0)
class hkDisplayCone : public hkDisplayGeometry
{
public:
protected:
    void generateConeVertices(hkArray<hkVector4f,hkContainerHeapAllocator> & conePoints);   // the target
public:
    hkVector4f m_startPos;   // 0x70
    hkVector4f m_coneAxis;   // 0x80
    int m_numSegments;   // 0x90
    float m_coneAngle;   // 0x94
    float m_coneHeight;   // 0x98
};
// Havok/common/base/types/geometry/hkgeometry.h:19  (size 0x30)
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    // Havok/common/base/types/geometry/hkgeometry.h:35  (size 0x10)
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.

void hkDisplayCone::generateConeVertices(hkArray<hkVector4f,hkContainerHeapAllocator>& conePoints)
{
    conePoints.setSize(m_numSegments);
    hkVector4f perpVector;
    hkVector4Util::calculatePerpendicularVector(m_coneAxis, perpVector);
    perpVector.normalize<3>();
    hkQuaternionf rotationFromNormal; rotationFromNormal.setAxisAngle(perpVector, m_coneAngle);
    hkQuaternionf rotationAboutAxis; rotationAboutAxis.setAxisAngle(m_coneAxis, 6.2831855f / (float)m_numSegments);
    hkVector4f offsetDirection; offsetDirection.setRotatedDir(rotationFromNormal, m_coneAxis);
    for (int i = 0; i < m_numSegments; i++)
    {
        conePoints[i] = m_startPos;
        conePoints[i].addMul(hkSimdFloat32::fromFloat(m_coneHeight), offsetDirection);
        offsetDirection.setRotatedDir(rotationAboutAxis, offsetDirection);
    }
}
}   // namespace f4m_141aa9cf0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa9fa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aa9fa0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkDisplayGeometry() : m_geometry(0), m_type(5)
    {
        m_transform.getColumn(0) = DAT_143828620;
        m_transform.getColumn(1) = DAT_143828630;
        m_transform.getColumn(2) = DAT_143828640;
        m_transform.getTranslation().setZero();
    }
    virtual ~hkDisplayGeometry();

    void* m_geometry;
    hkTransformf m_transform;
    int m_type;
};

class hkDisplaySemiCircle : public hkDisplayGeometry
{
public:
    hkDisplaySemiCircle(const hkVector4f& center, const hkVector4f& normal, const hkVector4f& startPerp,
                        float thetaMin, float thetaMax, float radius, int numSegments);
    virtual ~hkDisplaySemiCircle();

    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    float m_thetaMin;
    float m_thetaMax;
    float m_radius;
    int m_numSegments;
};

// src: PC_PDB_2019 0x141aa9fa0
hkDisplaySemiCircle::hkDisplaySemiCircle(const hkVector4f& center, const hkVector4f& normal,
                                         const hkVector4f& startPerp, float thetaMin, float thetaMax,
                                         float radius, int numSegments)
    : m_normal(normal), m_perp(startPerp), m_center(center), m_thetaMin(thetaMin), m_thetaMax(thetaMax),
      m_radius(radius), m_numSegments(numSegments)
{
}
}   // namespace f4m_141aa9fa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
