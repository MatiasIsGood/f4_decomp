// src/f4staging/f4blk_140270000_f_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14027fe80
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14027fe80 {
// Sets the four vertices of a triangle shape and its four planes: the plane is the normalised
// triangle plane through the first three vertices, stored as planes 0, 2 and 3 and negated as plane 1.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Container/RelArray/hkRelArray.h and .inl (the two begin members, declared HK_FORCE_INLINE there);
// src: PDB 1.10.155 (class and member names, the layout: a relative array of the element type); a private stand-in until include/ has the class
template <typename T>
struct hkRelArray
{
    __forceinline T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    __forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdVertex.h (assign, declared HK_FORCE_INLINE there);
// src: PDB 1.10.155 (class, base, getId; the layout is the base vector); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
public:
    __forceinline void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    int getId() const;
};

// src: PDB 1.10.155 (class, bases, members m_flags..m_properties, the layout; untouched ranges are gaps named by their offset); a private stand-in until include/ has the class
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    unsigned char unknown028[8];
};

// src: PDB 1.10.155 (class, base, member m_vertices, the layout; the reserved range is a gap named by its offset); a private stand-in until include/ has the class
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
};

// src: PDB 1.10.155 (class, base, members m_planes, m_faces and m_indices, the layout); a private stand-in until include/ has the class
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // src: PDB 1.10.155 (nested struct Face and its members); a private stand-in until include/ has the type
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

// src: PC_PDB_2019 0x14027fe80 (function name and parameters)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d);
};

void hknpTriangleShape::_setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
{
    // __restrict on a local pointer is the idiom of the shipped Havok 2014.1 source (T* HK_RESTRICT name = ...); the hknp source is not shipped to cite,
    // and the bytes need it on verts: without it the function compiles to 315 bytes against 355
    hkcdVertex* __restrict verts = m_vertices.begin();
    hkVector4f* planes = m_planes.begin();
    hkVector4f normal;
    hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
    // Q14: the inverse length of the normal, taken before the plane's w is rewritten, kept for the bytes (the PDB lists no such local)
    const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
    normal.setXYZ_W(normal, -a.dot<3>(normal));
    normal.mul(invNormalLen);
    verts[0].assign(a);
    verts[1].assign(b);
    verts[2].assign(c);
    verts[3].assign(d);
    verts[0].setInt24W(0);
    verts[1].setInt24W(1);
    verts[2].setInt24W(2);
    verts[3].setInt24W(3);
    planes[0] = normal;
    planes[1].setNeg<4>(normal);
    planes[2] = normal;
    planes[3] = normal;
}
}   // namespace f4m_14027fe80
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
