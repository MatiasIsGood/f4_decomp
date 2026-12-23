// src/f4staging/f4blk_141910000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141910a00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141910a00 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpCollision2dUtil_computePlanesInA (0x141910a00, 349 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  
// params:     bothShapesAreConvexPolytope, shapeA, faceA, shapeB, faceB, aTb, planeAinAout, minAngleAOut, planeBinAout, minAngleBOut
// locals:     planeBinB, minAngleBOutMem, minAngleAOutMem, planeAinAMem, planeBinBMem  (names only: the PDB facts carry no local types)
// inlined:    getFaceInfo, transformPlaneEquation, load
// vcalls:     through vtable slots +0x68 (slot 13)
// lines:      22 statement groups from the dev PDB line table (1.10.155 rva 0x19109f0, identical)
//   +0x00..+0x17 hknpcollision2dfastprocessutil.inl:46  7 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x18..+0x1b hknpcollision2dfastprocessutil.inl:48  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x1c..+0x4c hknpcollision2dfastprocessutil.inl:51  10 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x4d..+0x4f hknpcollision2dfastprocessutil.inl:52  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x50..+0x51 hknpcollision2dfastprocessutil.inl:51  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x52..+0x81 hknpcollision2dfastprocessutil.inl:52  11 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x82..+0x83 hknpcollision2dfastprocessutil.inl:54  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x84..+0x9d hknpcollision2dfastprocessutil.inl:59  6 ins  calls qword ptr [rax + 0x68]  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x9e..+0xa9 hknpcollision2dfastprocessutil.inl:62  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xaa..+0xae hknpcollision2dfastprocessutil.inl:61  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xaf..+0xb0 hknpcollision2dfastprocessutil.inl:62  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xb1..+0xc5 hknpcollision2dfastprocessutil.inl:64  6 ins  calls qword ptr [rax + 0x68]  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xc6..+0xcd hknpcollision2dfastprocessutil.inl:66  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xce..+0xd5 hknpcollision2dfastprocessutil.inl:67  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xd6..+0xdd hknpcollision2dfastprocessutil.inl:66  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xde..+0xe3 hknpcollision2dfastprocessutil.inl:67  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xe4..+0xeb hknpcollision2dfastprocessutil.inl:69  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xec..+0xf0 hknpcollision2dfastprocessutil.inl:70  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xf1..+0x14a hknpcollision2dfastprocessutil.inl:69  25 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x14b..+0x14f hknpcollision2dfastprocessutil.inl:70  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x150..+0x156 hknpcollision2dfastprocessutil.inl:69  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x157..+0x15c hknpcollision2dfastprocessutil.inl:70  3 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   statement order: 46 48 51 52 51 52 54 59 62 61 62 64 66 67 66 67 69 70 69 70 69 70
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpCollision2DFastProcessUtil.obj  (module hknpCollision2DFastProcessUtil.obj, compiler 17.0.61219.0, build_diff identical, tier high)
// source:     Havok/Physics/Internal/Collide/Agent/ProcessCollision2DFast/hknpCollision2DFastProcessUtil.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// types:      0 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif


class hkcdVertex : public hkVector4f
{
public:
};
class hknpShapeSignals;
class hknpShapeKeyMask;
struct hknpCollisionDispatchType
{
    enum Enum {};
};
struct hknpShapeType
{
    enum Enum {};
};
class hkRefCountedProperties;
template<class T0> class hkRelArray
{
public:
    inline const T0& operator[](int index) const { return ((const T0*)((const char*)this + m_offset))[index]; }
    unsigned short m_size;
    unsigned short m_offset;
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };
    inline void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const
    {
        planeOut = m_planes[faceId];
        minAngleOut = m_faces[faceId].m_minHalfAngle;
    }
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
typedef char sz_shape[sizeof(hknpConvexPolytopeShape) == 80 ? 1 : -1];
typedef char off_planes[offsetof(hknpConvexPolytopeShape, m_planes) == 64 ? 1 : -1];

void hknpCollision2dUtil_computePlanesInA(int bothShapesAreConvexPolytope, hknpShape const * shapeA, int faceA, hknpShape const * shapeB, int faceB, hkTransformf const & aTb, hkVector4f * planeAinAout, int * minAngleAOut, hkVector4f * planeBinAout, int * minAngleBOut)
{
    hkVector4f planeBinB;
    if (bothShapesAreConvexPolytope)
    {
        const hknpConvexPolytopeShape* polyA = static_cast<const hknpConvexPolytopeShape*>(shapeA);
        const hknpConvexPolytopeShape* polyB = static_cast<const hknpConvexPolytopeShape*>(shapeB);
        polyB->hknpConvexPolytopeShape::getFaceInfo(faceB, planeBinB, *minAngleBOut);
        polyA->hknpConvexPolytopeShape::getFaceInfo(faceA, *planeAinAout, *minAngleAOut);
    }
    else
    {
        int minAngleBOutMem;
        hkVector4f planeBinBMem;
        shapeB->getFaceInfo(faceB, planeBinBMem, minAngleBOutMem);
        planeBinB = planeBinBMem;
        *minAngleBOut = minAngleBOutMem;
        int minAngleAOutMem;
        hkVector4f planeAinAMem;
        shapeA->getFaceInfo(faceA, planeAinAMem, minAngleAOutMem);
        *planeAinAout = planeAinAMem;
        *minAngleAOut = minAngleAOutMem;
    }
    hkVector4fUtil::transformPlaneEquation(aTb, planeBinB, *planeBinAout);
}
}   // namespace f4m_141910a00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
