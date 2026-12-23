// src/f4staging/f4blk_141760000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141765e50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141765e50 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkInertiaTensorComputer::computeSphereSurfaceMassProperties (0x141765e50, 490 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?computeSphereSurfaceMassProperties@hkInertiaTensorComputer@@SA?AUhkResult@@MMMAEAUhkMassProperties@@@Z
// signature:  public: static struct hkResult __cdecl hkInertiaTensorComputer::computeSphereSurfaceMassProperties(float,float,float,struct hkMassProperties &)
// params:     float radius, float mass, float surfaceThickness, hkMassProperties & result
// locals:     m, resultSmall, resultBig  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1417652b0 hkInertiaTensorComputer::computeSphereVolumeMassProperties
// callee:     0x14169ce20 hkMatrix3f::sub  (by address: FUN_14169ce20)
// callee:     0x14169ce90 hkMatrix3f::mul
//   note:     hkMatrix3f::mul is a member of the shared hkMatrix3f: public: void __cdecl hkMatrix3f::mul(class hkSimdFloat32 const &)
// lines:      59 statement groups from the dev PDB line table (1.10.155 rva 0x1765e40, relocations only)
//   +0x00..+0x11 hkinertiatensorcomputer.cpp:67  4 ins
//   +0x12..+0x24 hkinertiatensorcomputer.cpp:69  4 ins
//   +0x25..+0x27 hkinertiatensorcomputer.cpp:67  1 ins
//   +0x28..+0x2a hkinertiatensorcomputer.cpp:70  1 ins
//   +0x2b..+0x2f hkinertiatensorcomputer.cpp:69  1 ins
//   +0x30..+0x31 hkinertiatensorcomputer.cpp:70  1 ins
//   +0x32..+0x3f hkinertiatensorcomputer.cpp:72  3 ins
//   +0x40..+0x43 hkinertiatensorcomputer.cpp:77  1 ins
//   +0x44..+0x47 hkinertiatensorcomputer.cpp:76  1 ins
//   +0x48..+0x4b hkinertiatensorcomputer.cpp:77  1 ins
//   +0x4c..+0x50 hkinertiatensorcomputer.cpp:78  2 ins
//   +0x51..+0x5d hkinertiatensorcomputer.cpp:84  3 ins
//   +0x5e..+0x6d hkinertiatensorcomputer.cpp:92  2 ins
//   +0x6e..+0x77 hkinertiatensorcomputer.cpp:103  2 ins
//   +0x78..+0x80 hkinertiatensorcomputer.cpp:100  1 ins
//   +0x81..+0x91 hkinertiatensorcomputer.cpp:101  2 ins
//   +0x92..+0x95 hkinertiatensorcomputer.cpp:93  1 ins
//   +0x96..+0x99 hkinertiatensorcomputer.cpp:90  1 ins
//   +0x9a..+0x9d hkinertiatensorcomputer.cpp:93  1 ins
//   +0x9e..+0xa1 hkinertiatensorcomputer.cpp:90  1 ins
//   +0xa2..+0xa5 hkinertiatensorcomputer.cpp:93  1 ins
//   +0xa6..+0xa9 hkinertiatensorcomputer.cpp:94  1 ins
//   +0xaa..+0xb8 hkinertiatensorcomputer.cpp:100  3 ins
//   +0xb9..+0xbc hkinertiatensorcomputer.cpp:93  1 ins
//   +0xbd..+0xc0 hkinertiatensorcomputer.cpp:94  1 ins
//   +0xc1..+0xc3 hkinertiatensorcomputer.cpp:103  1 ins
//   +0xc4..+0xc7 hkinertiatensorcomputer.cpp:100  1 ins
//   +0xc8..+0xcb hkinertiatensorcomputer.cpp:101  1 ins
//   +0xcc..+0xcf hkinertiatensorcomputer.cpp:103  1 ins
//   +0xd0..+0xd3 hkinertiatensorcomputer.cpp:94  1 ins
//   +0xd4..+0xdf hkinertiatensorcomputer.cpp:101  3 ins
//   +0xe0..+0xe9 hkinertiatensorcomputer.cpp:103  3 ins  calls ?computeSphereVolumeMassProperties@hkInertiaTensorComputer@@
//   +0xea..+0xf4 hkinertiatensorcomputer.cpp:105  2 ins
//   +0xf5..+0x10e hkinertiatensorcomputer.cpp:107  7 ins  calls ?computeSphereVolumeMassProperties@hkInertiaTensorComputer@@
//   +0x10f..+0x128 hkinertiatensorcomputer.cpp:113  4 ins
//   +0x129..+0x12c hkinertiatensorcomputer.cpp:112  1 ins
//   +0x12d..+0x130 hkinertiatensorcomputer.cpp:114  1 ins
//   +0x131..+0x134 hkinertiatensorcomputer.cpp:112  1 ins
//   +0x135..+0x13c hkinertiatensorcomputer.cpp:113  2 ins
//   +0x13d..+0x140 hkinertiatensorcomputer.cpp:114  1 ins
//   +0x141..+0x148 hkinertiatensorcomputer.cpp:113  2 ins
//   +0x149..+0x14d hkinertiatensorcomputer.cpp:114  1 ins  calls FUN_14169ce20
//   +0x14e..+0x153 hkinertiatensorcomputer.cpp:116  1 ins
//   +0x154..+0x159 hkinertiatensorcomputer.cpp:117  1 ins
//   +0x15a..+0x162 hkinertiatensorcomputer.cpp:120  2 ins
//   +0x163..+0x167 hkinertiatensorcomputer.cpp:116  1 ins
//   +0x168..+0x16c hkinertiatensorcomputer.cpp:117  1 ins
//   +0x16d..+0x170 hkinertiatensorcomputer.cpp:119  1 ins
//   +0x171..+0x175 hkinertiatensorcomputer.cpp:116  1 ins
//   +0x176..+0x179 hkinertiatensorcomputer.cpp:117  1 ins
//   +0x17a..+0x17e hkinertiatensorcomputer.cpp:120  1 ins
//   +0x17f..+0x183 hkinertiatensorcomputer.cpp:119  1 ins
//   +0x184..+0x187 hkinertiatensorcomputer.cpp:120  1 ins
//   +0x188..+0x18b hkinertiatensorcomputer.cpp:119  1 ins
//   +0x18c..+0x18e hkinertiatensorcomputer.cpp:120  1 ins
//   +0x18f..+0x193 hkinertiatensorcomputer.cpp:119  1 ins
//   +0x194..+0x1ad hkinertiatensorcomputer.cpp:120  4 ins  calls ?mul@hkMatrix3f@@QEAAXAEBVhkSimdFloat32@@@Z
//   +0x1ae..+0x1d0 hkinertiatensorcomputer.cpp:122  5 ins
//   +0x1d1..+0x1e9 hkinertiatensorcomputer.cpp:123  5 ins
//   statement order: 67 69 67 70 69 70 72 77 76 77 78 84 92 103 100 101 93 90 93 90 93 94 100 93 94 103 100 101 103 94 101 103 105 107 113 112 114 112 113 114 113 114 116 117 120 116 117 119 116 117 120 119 120 119 120 119 120 122 123
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkInertiaTensorComputer.obj  (module hkInertiaTensorComputer.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/GeometryUtilities/hkGeometryUtilities.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h:80
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkInertiaTensorComputer;
struct hkMassProperties;
// Havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h:80  (size 0x1)
class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereSurfaceMassProperties(float radius, float mass, float surfaceThickness, hkMassProperties & result);   // the target
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties & result);   // callee 0x1417652b0
};
// havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h:27  (size 0x50)
struct hkMassProperties
{
    float m_volume;   // 0x0
    float m_mass;   // 0x4
    hkVector4f m_centerOfMass;   // 0x10
    hkMatrix3f m_inertiaTensor;   // 0x20
};
extern "C" void FUN_14169ce20(hkMatrix3f* self, hkMatrix3f const & a);   // hkMatrix3f::sub (its decorated name ?sub@hkMatrix3f@@QEAAXAEBV1@@Z is not in the checker's symbol map, so the call binds by address)

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkInertiaTensorComputer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkMassProperties hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 80 ? 1 : -1];
typedef char hkl_off1_m_volume[offsetof(hkl_t1, m_volume) == 0 ? 1 : -1];
typedef char hkl_off1_m_mass[offsetof(hkl_t1, m_mass) == 4 ? 1 : -1];
typedef int8_t hkl_off1_m_centerOfMass[offsetof(hkl_t1, m_centerOfMass) == 16 ? 1 : -1];
typedef char hkl_off1_m_inertiaTensor[offsetof(hkl_t1, m_inertiaTensor) == 32 ? 1 : -1];

// src: rebuilt from the listing and PDB layouts (Havok hkInertiaTensorComputer.cpp, 2014 SDK has header only)
extern "C" const hkSimdFloat32 DAT_1438287a0;
hkResult hkInertiaTensorComputer::computeSphereSurfaceMassProperties(float radius, float mass, float surfaceThickness, hkMassProperties& result)
{
    hkSimdFloat32 m(mass);
    if (!m.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 r(radius);
    hkSimdFloat32 t(surfaceThickness);
    if (!r.isGreater(t))
        return HK_FAILURE;
    if (!t.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 bigMass = DAT_1438287a0 * r * r * r;
    hkSimdFloat32 k = DAT_1438287a0;
    hkSimdFloat32 smallR = r - t;
    hkSimdFloat32 smallMass = smallR * k * smallR * smallR;
    hkMassProperties resultBig; resultBig.m_volume = 0; resultBig.m_mass = 0;
    hkMassProperties resultSmall; resultSmall.m_volume = 0; resultSmall.m_mass = 0;
    resultBig.m_centerOfMass.setZero(); resultBig.m_inertiaTensor.setZero();
    resultSmall.m_centerOfMass.setZero(); resultSmall.m_inertiaTensor.setZero();
    if (computeSphereVolumeMassProperties(r.getReal(), bigMass.getReal(), resultBig) == HK_FAILURE) return HK_FAILURE;
    if (computeSphereVolumeMassProperties(smallR.getReal(), smallMass.getReal(), resultSmall) == HK_FAILURE) return HK_FAILURE;
    result.m_centerOfMass.setZero();
    result.m_inertiaTensor = resultBig.m_inertiaTensor;
    FUN_14169ce20(&result.m_inertiaTensor, resultSmall.m_inertiaTensor);
    result.m_mass = resultBig.m_mass - resultSmall.m_mass;
    result.m_volume = resultBig.m_volume - resultSmall.m_volume;
    m.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(m, bigMass - smallMass);
    hkSimdFloat32 nm; nm.setFromFloat(result.m_mass);
    nm.mul(m);
    result.m_inertiaTensor.mul(m);
    result.m_mass = nm.getReal();
    return HK_SUCCESS;
}
}   // namespace f4m_141765e50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
