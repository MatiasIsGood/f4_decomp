// src/f4staging/f4blk_1419f0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f2380
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419f2380 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkgpCgo {
public:
    struct Tracker;
    struct Config {
        int m_semantic, m_combinator;
        float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
        float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
        hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
        Tracker* m_tracker;
        int m_solverAccuracy;
        float m_minDistance, m_minConvergence;
        hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
    };
};
struct hkgpCgoInternal : hkgpCgo {
    Config m_config;
    bool projectVertex(const hkArray<hkVector4f>& planes, hkVector4f& vertex) const;
};
// src: PC_PDB_2019 0x1419f2380
bool hkgpCgoInternal::projectVertex(const hkArray<hkVector4f>& planes, hkVector4f& vertex) const {
    hkSimdFloat32 previousMovement = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 minimumDistance; minimumDistance.setFromFloat(m_config.m_minDistance);
    int iterations = planes.getSize();
    for (int iteration = 0; iteration < iterations; ++iteration) {
        hkVector4f projected = vertex;
        hkVector4fComparison changed; changed.set<hkVector4ComparisonMask::MASK_NONE>();
        for (int i = 0; i < planes.getSize(); ++i) {
            const hkVector4f& plane = planes[i];
            hkSimdFloat32 distance = plane.dot4xyz1(projected);
            hkVector4fComparison below = distance.less(minimumDistance);
            hkVector4f candidate; candidate.setSubMul(projected, plane, distance);
            projected.setSelect(below, candidate, projected);
            changed.setOr(changed, below);
        }
        if (!changed.anyIsSet()) return true;
        hkVector4f displacement; displacement.setSub(vertex, projected);
        hkSimdFloat32 movement = displacement.lengthSquared<3>();
        if (movement.isGreater(previousMovement)) return false;
        previousMovement = movement;
        vertex = projected;
    }
    return false;
}
}   // namespace f4m_1419f2380
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419f2ef0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419f2ef0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkgpCgoInternal
{
public:
	struct HTriangle;

	struct Action
	{
		hkUint32 m_collapse : 1;
		hkUint32 m_solved : 1;
	};

	struct ProcessConfig
	{
		hkArray<HTriangle> m_ring;
		hkArray<hkVector4f> m_planes;
		hkSimdFloat32 m_vtxError;
		hkSimdFloat32 m_vertexW;
		int m_edgeIndices[2];
		hkUint8 m_pad48[0x50 - 0x48];
		hkVector4f m_edgeVertices[2];
		Action m_action;
		hkUint8 m_pad74[0x80 - 0x74];
		hkSimdFloat32 m_maxError;
		hkVector4f m_vertex;
	};

	struct ProcessedVertex
	{
		hkVector4f m_x;
		hkSimdFloat32 m_error;
		hkVector4f m_extra;
	};

	bool projectVertex(const hkArray<hkVector4f>& planes, hkVector4f& vertex) const;
	bool processVertex(const ProcessConfig& pcfg, const hkVector4f& vertex, ProcessedVertex& pv) const;
	bool solveVertex(ProcessConfig& pcfg, bool project, const hkVector4f& vertex) const;
};

// src: PC_PDB_2019 0x1419f2ef0
bool hkgpCgoInternal::solveVertex(ProcessConfig& pcfg, bool project, const hkVector4f& vertex) const
{
	hkVector4f position = vertex;
	if (!project || projectVertex(pcfg.m_planes, position))
	{
		ProcessedVertex pv;
		if (processVertex(pcfg, position, pv))
		{
			Action action;
			action.m_collapse = 0;
			action.m_solved = 1;
			pcfg.m_action = action;
			pcfg.m_vertex = pv.m_x;
			pcfg.m_maxError = pv.m_error;
			return true;
		}
	}
	return false;
}
}   // namespace f4m_1419f2ef0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
