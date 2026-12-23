// src/f4staging/f4blk_1419f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419f2100
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419f2100 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

struct hkgpIndexedMeshDefinitions
{
    struct IndexedVertex
    {
        unsigned char m_links[0x10];
        int m_index;
    };

    struct Triangle
    {
        unsigned char m_links[0x10];
        IndexedVertex* m_vertices[3];
        unsigned char m_topology[0x18];
        hkUint64 m_index;
        int m_set;
        int m_material;
        int m_flags;
        int m_lidx;
    };
};

class hkGeometry : public hkReferencedObject
{
public:
    hkArray<hkVector4f> m_vertices;
};

class hkgpCgoInternal
{
public:
    void updatePlane(const hkgpIndexedMeshDefinitions::Triangle* triangle);

private:

    struct TriangleInfo
    {
        hkVector4f m_plane;
        unsigned char m_simplificationData[0x30];
    };

    unsigned char m_configuration[0x2c];
    hkBool m_flipPlanes;
    unsigned char m_meshConfiguration[0x2b];
    hkGeometry* m_geometry;
    unsigned char m_simplifierData[0xa0];
    hkArray<TriangleInfo> m_triangles;
};

// src: PC_PDB_2019 0x1419f2100
void hkgpCgoInternal::updatePlane(const hkgpIndexedMeshDefinitions::Triangle* triangle)
{
    const hkVector4f* positions = m_geometry->m_vertices.begin();
    const hkVector4f& first = positions[triangle->m_vertices[0]->m_index];
    TriangleInfo& triangleInfo = m_triangles[static_cast<int>(triangle->m_index)];
    const bool flipPlane = m_flipPlanes;
    hkVector4f edge1;
    hkVector4f edge2;
    edge1.setSub(positions[triangle->m_vertices[1]->m_index], first);
    edge2.setSub(positions[triangle->m_vertices[2]->m_index], first);
    const int rotateXYZ = _MM_SHUFFLE(3, 0, 2, 1);
    const hkQuadFloat32 a = edge1.getQuad();
    const hkQuadFloat32 b = edge2.getQuad();
    const hkQuadFloat32 cross = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(b, b, rotateXYZ), a),
                                          _mm_mul_ps(_mm_shuffle_ps(a, a, rotateXYZ), b));
    hkVector4f plane(_mm_shuffle_ps(cross, cross, rotateXYZ));
    plane.normalize<3>();
    plane.setPlaneConstant(first);
    triangleInfo.m_plane = plane;
    if (flipPlane)
        triangleInfo.m_plane.setNeg<4>(plane);
}
}   // namespace f4m_1419f2100
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419f2230
namespace f4m_1419f2230 {
class hkgpCgoInternal
{
public:
	void computeError(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes, const hkVector4f& vertex, hkSimdFloat32& value) const;
};

// src: PC_PDB_2019 0x1419f2230
void hkgpCgoInternal::computeError(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes, const hkVector4f& vertex, hkSimdFloat32& value) const
{
	hkVector4f x; x.setXYZ_W(vertex, hkVector4f::getConstant<HK_QUADREAL_1>());
	hkVector4f maxDistances; maxDistances.setZero();
	const int numPlanes = planes.getSize();
	int i = 0;
	for (; i < numPlanes - 3; i += 4)
	{
		hkVector4f distances;
		hkVector4UtilImpl<hkFloat32>::dot4_4vs4(planes[i + 0], x, planes[i + 1], x, planes[i + 2], x, planes[i + 3], x, distances);
		distances.mul(distances);
		maxDistances.setMax(maxDistances, distances);
	}
	hkSimdFloat32 maxDistance = maxDistances.horizontalMax<4>();
	for (; i < numPlanes; ++i)
	{
		const hkSimdFloat32 distance = planes[i].dot<4>(x);
		maxDistance.setMax(maxDistance, distance * distance);
	}
	value = maxDistance.sqrt();
}
}   // namespace f4m_1419f2230

// @f4 0x1419f24b0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419f24b0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

struct hkgpCgo {
  struct Config {
    int m_semantic, m_combinator;
    float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
    float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
    int m_maxVertices;
    hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
    hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
    void *m_tracker;
    int m_solverAccuracy;
    float m_minDistance, m_minConvergence;
    hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
  };
};
struct hkgpCgoInternal : hkgpCgo {
  Config m_config;
  struct ProcessConfig {
    hkArray<int> m_ring;
    hkArray<hkVector4f> m_planes;
    hkSimdFloat32 m_vtxError, m_vertexW;
    int m_edgeIndices[2];
    hkVector4f m_edgeVertices[2];
    int m_action;
    hkSimdFloat32 m_maxError;
    hkVector4f m_vertex;
  };
  struct ProcessedVertex {
    hkVector4f m_vertex;
    hkSimdFloat32 m_error;
    bool m_valid;
  };
  bool checkInside(const hkArray<hkVector4f> &, const hkVector4f &) const;
  void computeError(const hkArray<hkVector4f> &, const hkVector4f &, hkSimdFloat32 &) const;
  bool processVertex(const ProcessConfig &, const hkVector4f &, ProcessedVertex &) const;
};

inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(const hkVector4f &point, const hkVector4f &lineStart,
                                                     const hkVector4f &lineEnd, hkVector4f *projectionOut) {
  hkVector4f delta, origin;
  delta.setSub(lineStart, lineEnd);
  origin.setSub(lineStart, point);
  hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
  fraction.setClampedZeroOne(fraction);
  hkVector4f &projection = origin;
  projection.subMul(delta, fraction);
  hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
  if (projectionOut) {
    hkVector4f onLine;
    onLine.setAdd(point, projection);
    projectionOut->setXYZ_W(onLine, fraction);
  }
  return distanceSq;
}
// src: PC_PDB_2019 0x1419f24b0
bool hkgpCgoInternal::processVertex(const ProcessConfig &pcfg, const hkVector4f &vertexIn,
                                    ProcessedVertex &vertexOut) const {
  const hkSimdFloat32 maxShrink = hkSimdFloat32::fromFloat(m_config.m_maxShrink);
  const hkSimdFloat32 minDistance = hkSimdFloat32::fromFloat(m_config.m_minDistance);
  const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(m_config.m_maxDistance);
  hkVector4f &vertex = vertexOut.m_vertex;
  vertexOut.m_error = pcfg.m_maxError;
  vertexOut.m_vertex = vertexIn;
  vertexOut.m_valid = false;
  if (m_config.m_project && !checkInside(pcfg.m_planes, vertexIn))
    return false;
  if (!m_config.m_proportionalShrinking && !maxShrink.isEqualZero()) {
    hkVector4f projection;
    hkcdPointSegmentDistanceSquared(vertexOut.m_vertex, pcfg.m_edgeVertices[0], pcfg.m_edgeVertices[1],
                                    &projection);
    vertex.setInterpolate(vertex, projection, maxShrink);
  }
  hkSimdFloat32 error;
  computeError(pcfg.m_planes, vertexOut.m_vertex, error);
  if (m_config.m_useAccumulatedError)
    error.add(pcfg.m_vtxError);
  hkSimdFloat32 limit = pcfg.m_maxError;
  switch (m_config.m_semantic) {
  case 1:
    limit.setInterpolate(minDistance, maxDistance, pcfg.m_vertexW);
    break;
  case 2:
    limit = pcfg.m_vertexW;
    break;
  case 3:
    error.mul(pcfg.m_vertexW);
    break;
  case 4:
    error.add(pcfg.m_vertexW);
    break;
  }
  limit.setMin(limit, pcfg.m_maxError);
  if (error < limit) {
    vertexOut.m_error = error;
    vertexOut.m_valid = true;
    if (m_config.m_proportionalShrinking && !maxShrink.isEqualZero()) {
      hkSimdFloat32 amount = (error / limit) * maxShrink;
      amount.setClampedZeroOne(amount);
      hkVector4f projection;
      hkcdPointSegmentDistanceSquared(vertexOut.m_vertex, pcfg.m_edgeVertices[0], pcfg.m_edgeVertices[1],
                                      &projection);
      vertex.setInterpolate(vertex, projection, amount);
    }
  }
  return vertexOut.m_valid;
}
}   // namespace f4m_1419f24b0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419f2dd0
namespace f4m_1419f2dd0 {
extern const __m128 DAT_143828480;

namespace hkgpCgo { struct Config { unsigned char m_reserved[0x44]; hkReal m_minDistance; }; }
struct hkgpCgoInternal
{
    hkgpCgo::Config m_config;
    bool checkInside(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes,
                     const hkVector4f& vertex) const;
};

// src: PC_PDB_2019 0x1419f2dd0
bool hkgpCgoInternal::checkInside(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes,
                                  const hkVector4f& vertex) const
{
    hkSimdFloat32 minSimd; minSimd.m_real = _mm_load_ps1(&m_config.m_minDistance);
    hkVector4f point;
    point.m_quad = _mm_shuffle_ps(vertex.m_quad, _mm_unpackhi_ps(vertex.m_quad, DAT_143828480), 0xc4);
    hkVector4f minv; minv.setAll(minSimd);
    const int numPlanes = planes.getSize();
    int planeIndex = 0;
    for (hkInt64 i = 0; i < numPlanes - 3; i += 4)
    {
        hkVector4f distances;
        hkVector4Util::dot4_1vs4(point, planes[planeIndex], planes[planeIndex+1],
                                 planes[planeIndex+2], planes[planeIndex+3], distances);
        if (distances.less(minv).anyIsSet()) return false;
        planeIndex += 4;
    }
    for (; planeIndex < numPlanes; ++planeIndex)
    {
        hkSimdFloat32 dot = planes[planeIndex].dot4(point);
        if (dot < minv.getComponent<0>()) return false;
    }
    return true;
}
}   // namespace f4m_1419f2dd0
