// src/f4staging/f4blk_141f80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141f83080
namespace f4m_141f83080 {
// src: PC_PDB_2019 0x141f83080
void _intersectPlanes(hkVector4fParameter plane0, hkVector4fParameter plane1, hkVector4fParameter plane2, hkVector4f& intersectPoint)
{
    hkVector4f b;
    b.set(-plane0.getComponent<3>(), -plane1.getComponent<3>(), -plane2.getComponent<3>());
    hkMatrix3f A;
    A.setRows(plane0, plane1, plane2);
    hkResult result = A.invert(1.192092896e-07F);
    if (result == HK_SUCCESS)
    {
        intersectPoint._setRotatedDir(A, b);
    }
}
}   // namespace f4m_141f83080

// @f4 0x141f83180
namespace f4m_141f83180 {
// src: PC_PDB_2019 0x141f83180
// _createConvexGeometry (Havok/Cloth/Cloth/Collide/Shape/ConvexGeometry/hclConvexGeometryShape.cpp): builds the convex
// hull of the vertices, simplifies it when it has more than 256 triangles, and writes it out as a geometry.

// src: Havok SDK (hkBool)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = b ? 1 : 0; }

    char m_bool;
};

// src: Havok SDK (hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: PC_PDB_2019 (hkStridedVertices)
struct hkStridedVertices
{
    const float* m_vertices;   // 00
    int m_numVertices;         // 08
    int m_striding;            // 0c
};

struct hkGeometry;

// src: PC_PDB_2019 (hkgpConvexHull, only what this function uses)
class hkgpConvexHull
{
public:
    enum Inputs
    {
        SOURCE_VERTICES = 0,
        INTERNAL_VERTICES = 1
    };

    // src: PC_PDB_2019 (hkgpConvexHull::BuildConfig, the two flags this function sets)
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;   // 00
        char pad01[0xe - 0x1];
        hkBool m_ensurePlaneEnclosing;   // 0e
        char pad0f[0x10 - 0xf];
    };

    // src: PC_PDB_2019 (hkgpConvexHull::SimplifyConfig)
    struct SimplifyConfig
    {
        SimplifyConfig();

        int m_maxVertices;                     // 00
        hkBool m_ensureContainment;            // 04
        float m_minArea;                       // 08
        float m_minEdgeLength;                 // 0c
        hkBool m_removeUnreferencedVertices;   // 10
        hkBool m_forceRebuild;                 // 11
    };

    int build(const hkStridedVertices& points, const BuildConfig& config);
    void buildIndices(float weldTolerance, hkBool hashMassProperties);
    int getNumVertices() const;
    int getNumTriangles() const;
    hkResult FUN_141812e00(const SimplifyConfig& config);   // simplifies the hull to the configuration
    void generateGeometry(Inputs inputs, hkGeometry& geometryOut, int material, bool triangulate) const;
};

void _createConvexGeometry(hkgpConvexHull& convexHull, const hkStridedVertices& stridedVertsIn, hkGeometry& convexGeometryOut,
    bool offlineProcess)
{
    hkgpConvexHull::BuildConfig buildConfig;
    buildConfig.m_allowLowerDimensions = true;
    buildConfig.m_ensurePlaneEnclosing = offlineProcess;
    convexHull.build(stridedVertsIn, buildConfig);
    convexHull.buildIndices(0.99999f, false);

    if (convexHull.getNumTriangles() > 256)
    {
        hkgpConvexHull::SimplifyConfig simplifyConfig;
        simplifyConfig.m_minArea = offlineProcess ? 1e-5f : 0.0f;
        simplifyConfig.m_removeUnreferencedVertices = offlineProcess;
        simplifyConfig.m_ensureContainment = offlineProcess;
        simplifyConfig.m_maxVertices = 128;
        simplifyConfig.m_forceRebuild = convexHull.getNumVertices() != stridedVertsIn.m_numVertices;
        convexHull.FUN_141812e00(simplifyConfig);
    }

    convexHull.generateGeometry(hkgpConvexHull::INTERNAL_VERTICES, convexGeometryOut, -1, true);
}
}   // namespace f4m_141f83180

// @f4 0x141f83280
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f83280 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

class hclShape : public hkReferencedObject
{
    int m_type;
};
struct ConvexGridSizeN;
extern const hkVector4fComparison DAT_142ea8140;
extern const hkVector4f DAT_142ea8230;
class hclConvexGeometryShape : public hclShape
{
    friend struct ConvexGridSizeN;
    hkArray<unsigned short> m_tetrahedraGrid;
    hkArray<unsigned char> m_gridCells;
    hkArray<hkMatrix4f> m_tetrahedraEquations;
    hkTransformf m_localFromWorld, m_worldFromLocal;
    hkAabb m_objAabb;
    hkVector4f m_geomCentroid, m_invCellSize;
    unsigned short m_gridRes;
    template <class GridSize>
    void _getClosestPoint(const hkVector4f& worldPos, const hkSimdFloat32& particleRadius,
                          unsigned short particleIndex, hkVector4f& pointOnSurface, hkVector4f& normal,
                          hkSimdFloat32& signedDistance) const;
};
struct ConvexGridSizeN
{
    const hclConvexGeometryShape* m_shape;
    unsigned short m_currentGridCell, m_numTetrahedra;
    inline ConvexGridSizeN(const hclConvexGeometryShape* shape, const hkVector4f& local) : m_shape(shape)
    {
        hkVector4f grid;
        grid.setSub(local, m_shape->m_objAabb.m_min);
        grid.mul(m_shape->m_invCellSize);
        hkVector4f clamped;
        hkVector4f zero;
        zero.setZero();
        const hkVector4fComparison negative =
            hkVector4fComparison::convert(_mm_cmplt_ps(grid.m_quad, zero.m_quad));
        clamped.setSelect(negative, zero, grid);
        clamped.add(DAT_142ea8230);
        hkIntVector bits;
        bits.m_quad = _mm_castps_si128(clamped.m_quad);
        hkIntVector yBits, zBits;
        yBits.setShiftLeft128<4>(bits);
        zBits.setShiftLeft128<8>(bits);
        unsigned x = hkUint16(bits.getU32<0>() >> 6);
        unsigned y = hkUint16(yBits.getU32<0>() >> 6);
        unsigned z = hkUint16(zBits.getU32<0>() >> 6);
        unsigned res = m_shape->m_gridRes;
        if (x >= res)
            x = res - 1;
        if (y >= res)
            y = res - 1;
        if (z >= res)
            z = res - 1;
        unsigned cell = (x * res + y) * res + z;
        m_currentGridCell = m_shape->m_tetrahedraGrid[static_cast<int>(cell)];
        m_numTetrahedra = m_shape->m_tetrahedraGrid[static_cast<int>(cell + 1)] - m_currentGridCell;
        hkMath::prefetch128(&m_shape->m_gridCells[m_currentGridCell]);
    }
    inline unsigned short getNumTetrahedra() const { return m_numTetrahedra; }
    inline void next(hkMatrix4f& result)
    {
        result = m_shape->m_tetrahedraEquations[m_shape->m_gridCells[m_currentGridCell]];
        ++m_currentGridCell;
        hkMath::forcePrefetch<256>(&m_shape->m_tetrahedraEquations[m_shape->m_gridCells[m_currentGridCell]]);
    }
};
// src: PC_PDB_2019 0x141f83280
template <class GridSize>
void hclConvexGeometryShape::_getClosestPoint(const hkVector4f& worldPos, const hkSimdFloat32& particleRadius,
                                              unsigned short particleIndex, hkVector4f& pointOnSurface,
                                              hkVector4f& normal, hkSimdFloat32& signedDistance) const
{
    hkVector4f local;
    local._setTransformedPos(m_localFromWorld, worldPos);
    signedDistance = hkSimdFloat32::getConstant<HK_QUADREAL_256>();
    hkVector4f radii;
    radii.setAll(particleRadius);
    hkAabb bounds;
    bounds.m_min.setSub(m_objAabb.m_min, radii);
    bounds.m_max.setAdd(m_objAabb.m_max, radii);
    if (!bounds.containsPoint(local))
        return;

    const hkVector4fComparison xMask = DAT_142ea8140;
    hkVector4f zeros;
    zeros.setZero();
    hkVector4f radiusX;
    radiusX.setSelect(xMask, radii, zeros);
    local.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    GridSize cells(this, local);
    for (unsigned short i = 0; i < cells.getNumTetrahedra(); ++i)
    {
        hkMatrix4f tetrahedronEquations;
        cells.next(tetrahedronEquations);
        hkVector4f distances;
        tetrahedronEquations.multiplyVector(local, distances);
        hkVector4fComparison inside = distances.lessEqual(radiusX);
        if (inside.allAreSet())
        {
            hkVector4f ray, face;
            ray.setSub(local, m_geomCentroid);
            ray.normalize<3>();
            tetrahedronEquations.getRow(0, face);
            hkSimdFloat32 d = distances.getComponent<0>();
            hkSimdFloat32 t = -distances.getComponent<0>() / face.dot<3>(ray);
            normal = face;
            signedDistance = d;
            pointOnSurface.setAddMul(local, ray, t);
            normal._setRotatedDir(m_worldFromLocal.getRotation(), normal);
            pointOnSurface._setTransformedPos(m_worldFromLocal, pointOnSurface);
            return;
        }
        if (!inside.anyIsSet<hkVector4ComparisonMask::MASK_X>())
            return;
    }
}
template void hclConvexGeometryShape::_getClosestPoint<ConvexGridSizeN>(const hkVector4f&,
                                                                        const hkSimdFloat32&, unsigned short,
                                                                        hkVector4f&, hkVector4f&,
                                                                        hkSimdFloat32&) const;
}   // namespace f4m_141f83280
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f83650
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f83650 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

class hclShape : public hkReferencedObject {
  int m_type;
};
struct ConvexGridSizeOne;
extern const hkVector4fComparison DAT_142ea8140;
class hclConvexGeometryShape : public hclShape {
  friend struct ConvexGridSizeOne;
  hkArray<unsigned short> m_tetrahedraGrid;
  hkArray<unsigned char> m_gridCells;
  hkArray<hkMatrix4f> m_tetrahedraEquations;
  hkTransformf m_localFromWorld, m_worldFromLocal;
  hkAabb m_objAabb;
  hkVector4f m_geomCentroid, m_invCellSize;
  unsigned short m_gridRes;
  template <class GridSize>
  void _getClosestPoint(const hkVector4f &worldPos,
                        const hkSimdFloat32 &particleRadius,
                        unsigned short particleIndex,
                        hkVector4f &pointOnSurface, hkVector4f &normal,
                        hkSimdFloat32 &signedDistance) const;
};
struct ConvexGridSizeOne {
  const hclConvexGeometryShape *m_shape;
  const hkMatrix4f *m_currentTetrahedra;
  hkUint16 m_numTetrahedra;
  ConvexGridSizeOne(const hclConvexGeometryShape *shape, const hkVector4f &)
      : m_shape(shape), m_currentTetrahedra(m_shape->m_tetrahedraEquations.begin()),
        m_numTetrahedra(hkUint16(m_shape->m_tetrahedraEquations.getSize())) {}
  int getNumTetrahedra() const { return m_numTetrahedra; }
  void next(hkMatrix4f &result) { result = *m_currentTetrahedra++; }
};
// src: PC_PDB_2019 0x141f83650
template <class GridSize>
void hclConvexGeometryShape::_getClosestPoint(
    const hkVector4f &worldPos, const hkSimdFloat32 &particleRadius,
    unsigned short particleIndex, hkVector4f &pointOnSurface,
    hkVector4f &normal, hkSimdFloat32 &signedDistance) const {
  hkVector4f local;
  local._setTransformedPos(m_localFromWorld, worldPos);
  signedDistance = hkSimdFloat32::getConstant<HK_QUADREAL_256>();
  hkVector4f radii;
  radii.setAll(particleRadius);
  hkAabb bounds = m_objAabb;
  bounds.expandBy(particleRadius);
  hkVector4fComparison hi = local.lessEqual(bounds.m_max);
  hkVector4fComparison lo = bounds.m_min.lessEqual(local);
  hi.setAnd(lo, hi);
  if (!hi.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    return;

  const hkVector4fComparison xMask = DAT_142ea8140;
  hkVector4f zeros;
  zeros.setZero();
  radii.setSelect(xMask, radii, zeros);
  local.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  GridSize cells(this, local);
  for (unsigned short i = 0; i < cells.getNumTetrahedra(); ++i) {
    hkMatrix4f tetrahedronEquations;
    cells.next(tetrahedronEquations);
    hkVector4f distances;
    tetrahedronEquations.multiplyVector(local, distances);
    hkVector4fComparison inside = distances.lessEqual(radii);
    if (inside.allAreSet()) {
      hkVector4f ray, face;
      ray.setSub(local, m_geomCentroid);
      ray.normalize<3>();
      tetrahedronEquations.getRow(0, face);
      hkSimdFloat32 d = distances.getComponent<0>();
      hkSimdFloat32 t = -d / face.dot<3>(ray);
      normal = face;
      signedDistance = d;
      pointOnSurface.setAddMul(local, ray, t);
      normal._setRotatedDir(m_worldFromLocal.getRotation(), normal);
      pointOnSurface._setTransformedPos(m_worldFromLocal, pointOnSurface);
      return;
    }
    if (!inside.anyIsSet<hkVector4ComparisonMask::MASK_X>())
      return;
  }
}
template void hclConvexGeometryShape::_getClosestPoint<ConvexGridSizeOne>(
    const hkVector4f &, const hkSimdFloat32 &, unsigned short, hkVector4f &,
    hkVector4f &, hkSimdFloat32 &) const;
}   // namespace f4m_141f83650
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f83ce0
namespace f4m_141f83ce0 {
// Data references bound by address: the two vtables and the shared allocator.
extern uint64_t DAT_142e880c8;  // ??_7hclConvexHeightFieldShape@@6B@  (src: RTTI)
extern uint64_t DAT_142c4a7c0;  // ??_7hkBaseObject@@6B@  (src: RTTI)
extern uint64_t DAT_14382a4d0;  // shared allocator object

typedef void (*DeallocateFn)(void* self, void* block, uint32_t size);

// The vtable slot is observed with an ordered view while the object is live.
union VTableSlot {
    uint64_t plain;
    volatile uint64_t ordered;
};

// hclConvexHeightFieldShape layout, fields named at their offsets.  src: RTTI.
struct hclConvexHeightFieldShape {
    VTableSlot vtable;       // 0x00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* block;             // 0x30
    uint32_t field38;        // 0x38
    volatile uint32_t flags; // 0x3c
};

// Release the owned block when present, then restore the base-object state.  src: RTTI.
void FUN_141f83ce0(hclConvexHeightFieldShape* self)
{
    uint64_t base_vt = (uint64_t)&DAT_142c4a7c0;
    self->vtable.ordered = (uint64_t)&DAT_142e880c8;
    uint32_t f = self->flags;
    self->field38 = 0;
    if ((int32_t)f >= 0) {
        void* b = self->block;
        DeallocateFn* vt = (DeallocateFn*)DAT_14382a4d0;
        void* a = (void*)&DAT_14382a4d0;
        uint32_t n = f & 0x3fffffff;
        vt[4](a, b, n);
    }
    self->block = 0;
    self->flags = 0x80000000;
    self->vtable.plain = base_vt;
}
}   // namespace f4m_141f83ce0

// @f4 0x141f83d50
namespace f4m_141f83d50 {
// src: PC_PDB_2019 0x141f83d50 (function name, parameter names)
// src: PDB 1.10.155 (class, member and method names and layouts of the stand-in types below); the cloth library is
// not in the Havok 2014.1.0 SDK we hold, hkArray::setSize is (the shared prelude)

// src: PDB 1.10.155 (class, base)
class hclShape : public hkReferencedObject
{
public:
    unsigned char unknown010[8];
};

// src: PDB 1.10.155 (class, members m_res, m_resIncBorder, m_heights and m_faces, setResolution)
class hclConvexHeightFieldShape : public hclShape
{
public:
    void setResolution(int res);

    unsigned short m_res;
    unsigned short m_resIncBorder;
    unsigned char unknown01c[4];
    unsigned char unknown020[0x10];
    hkArray<unsigned char, hkContainerHeapAllocator> m_heights;
    int m_faces[6];
    unsigned char unknown058[8];
    unsigned char unknown060[0x50];
};

// a square grid of heights with a border on each of the six faces
void hclConvexHeightFieldShape::setResolution(int res)
{
    m_res = static_cast<unsigned short>(res);
    m_resIncBorder = static_cast<unsigned short>(res + 2);

    m_heights.setSize(m_resIncBorder * m_resIncBorder * 6);
    for (int face = 0; face < 6; face++)
    {
        m_faces[face] = m_resIncBorder * m_resIncBorder * face;
    }
}
}   // namespace f4m_141f83d50

// @f4 0x141f83e50
namespace f4m_141f83e50 {
extern "C" void FUN_1416550a0(void* dst, void* src, uint32_t size);
extern "C" void FUN_141507f00(void* dst, void* src, void* arg);

struct Cls_141f83e50 {
    uint8_t unk00[0x60];
    uint8_t unk60[0x40];
};

extern "C" Cls_141f83e50* FUN_141f83e50(void* src, void* arg, Cls_141f83e50* self)
{
    FUN_1416550a0(self, src, 0xb0);
    uint8_t tmp[0x40];
    __m128* s = reinterpret_cast<__m128*>(self->unk60);
    __m128* d = reinterpret_cast<__m128*>(tmp);
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    FUN_141507f00(self->unk60, tmp, arg);
    return self;
}
}   // namespace f4m_141f83e50

// @f4 0x141f83ec0
namespace f4m_141f83ec0 {
// src: PDB 1.10.155
class hclConvexHeightFieldShape
{
public:
    void getClosestPoint(const hkVector4f& localPos, const hkSimdFloat32& particleRadius,
                         unsigned short particleIndex, hkVector4f& pointOnSurface,
                         hkVector4f& normal, hkSimdFloat32& signedDistance) const;

};

// src: PC_PDB_2019 0x141f84130
void FUN_141f84130(const hclConvexHeightFieldShape* shape, const hkVector4f& localPos,
                   float particleRadius, hkVector4f& pointOnSurface, const hkVector4f& normal);

// src: PC_PDB_2019 0x141f83ec0
void hclConvexHeightFieldShape::getClosestPoint(const hkVector4f& localPos,
                                                const hkSimdFloat32& particleRadius,
                                                unsigned short particleIndex,
                                                hkVector4f& pointOnSurface,
                                                hkVector4f& normal,
                                                hkSimdFloat32& signedDistance) const
{
    FUN_141f84130(this, localPos, particleRadius, pointOnSurface, normal);

    __m128 delta = _mm_mul_ps(_mm_sub_ps(localPos.m_quad, pointOnSurface.m_quad), normal.m_quad);
    __m128 xy = _mm_add_ps(_mm_shuffle_ps(delta, delta, 0x55), _mm_shuffle_ps(delta, delta, 0x00));
    signedDistance.m_real = _mm_add_ps(xy, _mm_shuffle_ps(delta, delta, 0xaa));
}
}   // namespace f4m_141f83ec0

// @f4 0x141f83f30
namespace f4m_141f83f30 {
// src: PC_PDB_2019 0x141f83f30
// Havok/Cloth/Cloth/Collide/Shape/ConvexHeightfield/hclConvexHeightFieldShape.cpp

class hclConvexHeightFieldShape
{
public:
	void getClosestPoint4(hkVector4f const* const localPos, hkVector4f const& particleRadii,
	                      unsigned short const* const particleIndices, hkVector4f* const pointOnSurface,
	                      hkVector4f* const normal, hkVector4f& signedDistance) const;
};

extern "C" void FUN_141f83ec0(hclConvexHeightFieldShape const* self, hkVector4f const& localPos,
                              hkSimdFloat32 const& radius, unsigned short index,
                              hkVector4f& pointOnSurface, hkVector4f& normal, hkVector4f& dist);

void hclConvexHeightFieldShape::getClosestPoint4(hkVector4f const* const localPos, hkVector4f const& particleRadii,
	unsigned short const* const particleIndices, hkVector4f* const pointOnSurface, hkVector4f* const normal,
	hkVector4f& signedDistance) const
{
	hkVector4f dist[4];
	hkSimdFloat32 radius(particleRadii.m_quad.m128_f32[0]);

	FUN_141f83ec0(this, localPos[0], radius, particleIndices[0], pointOnSurface[0], normal[0], dist[0]);
	radius.setFromFloat(particleRadii.m_quad.m128_f32[1]);
	FUN_141f83ec0(this, localPos[1], radius, particleIndices[1], pointOnSurface[1], normal[1], dist[1]);
	radius.setFromFloat(particleRadii.m_quad.m128_f32[2]);
	FUN_141f83ec0(this, localPos[2], radius, particleIndices[2], pointOnSurface[2], normal[2], dist[2]);
	radius.setFromFloat(particleRadii.m_quad.m128_f32[3]);
	FUN_141f83ec0(this, localPos[3], radius, particleIndices[3], pointOnSurface[3], normal[3], dist[3]);

	float* sd = (float*)&signedDistance;
	hkVector4f d0 = dist[0];
	hkVector4f d2 = dist[2];
	signedDistance.m_quad.m128_f32[0] = d0.m_quad.m128_f32[0];
	signedDistance.m_quad.m128_f32[2] = d2.m_quad.m128_f32[0];
	hkVector4f d1 = dist[1];
	signedDistance.m_quad.m128_f32[1] = d1.m_quad.m128_f32[0];
	_mm_store_ss(sd + 3, _mm_load_ps((const float*)&dist[3]));
}
}   // namespace f4m_141f83f30
