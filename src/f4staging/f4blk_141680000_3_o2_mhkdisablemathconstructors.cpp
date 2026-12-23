// src/f4staging/f4blk_141680000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141683db0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141683db0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
};
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
    class DynamicStorage6;
    struct Codec3Axis6;
    template<class Storage> class Tree {
    public:
        struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
        struct NodeContext : Slot { const Codec3Axis6* m_node; };
    };
}
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpExternMeshShapeInternals {
    struct ShapeCastQueryBase {
        // The bytes preceding m_collector belong to the base query.
        unsigned char queryFields[136];
        hknpCollisionQueryCollector* m_collector;
        unsigned char remainingBaseFields[16];
    };
    struct ShapeCastQueryScaled : ShapeCastQueryBase {
        template<class Tree, class Node> unsigned int processNode(const Node& node) const;
        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
};
namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& bounds, hkAabb& result);
}

// Test the query ray against the node bounds expanded by the swept shape's half extent.
// src: PC_PDB_2019 0x141683db0
template<> unsigned int hknpExternMeshShapeInternals::ShapeCastQueryScaled::processNode<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& node) const
{
	hkSimdFloat32 fraction;
	fraction = m_collector->m_earlyOutThreshold;
	hkAabb targetAabbWs;
	hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWs);
	hkAabb extAabb;
	extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);
	extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);
	hkVector4f d0;
	d0.setSub(extAabb.m_min, m_ray.m_origin);
	hkVector4f d1 = extAabb.m_max;
	d1.setSub(d1, m_ray.m_origin);
	hkVector4f t0 = d0;
	t0.setMul(t0, m_ray.m_invDirection);
	hkVector4f t1 = d1;
	t1.setMul(t1, m_ray.m_invDirection);
	hkVector4f tmin;
	tmin.setMin(t0, t1);
	hkVector4f tmax;
	tmax.setMax(t0, t1);
	hkSimdFloat32 entry = tmin.horizontalMax<3>();
	entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	hkSimdFloat32 exit = tmax.horizontalMin<3>();
	hkSimdFloat32 limit = fraction;
	exit.setMin(exit, limit);
	return entry.isLessEqual(exit);
}
}   // namespace f4m_141683db0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
