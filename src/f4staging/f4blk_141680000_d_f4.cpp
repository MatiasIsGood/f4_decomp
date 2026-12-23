// src/f4staging/f4blk_141680000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14168d660
namespace f4m_14168d660 {
// Havok's g_vectorfConstants[HK_QUADREAL_MAX] (the table itself is not in the shared symbol map).
extern const hkQuadFloat32 DAT_143828660;

class hknpExternMeshShapeBuildContext;

namespace hkcdStaticTree {
    // A compressed tree node (6-byte AABB encoding).  src: PC_PDB_2019 (struct name).  Reasoned layout.
    struct Codec3Axis6 {
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    // The nodes of a static tree and the domain they are quantized in.  src: PC_PDB_2019 (struct layout)
    struct DefaultTreeStorage6 {
        DefaultTreeStorage6()
        {
            // hkAabb::setEmpty(), with the HK_QUADREAL_MAX constant named as data.
            m_domain.m_min.m_quad = DAT_143828660;
            m_domain.m_max.setNeg<4>(m_domain.m_min);
        }

        hkArray<Codec3Axis6> m_nodes;
        hkAabb m_domain;
    };
}

// A SIMD-friendly AABB tree.  src: PC_PDB_2019 (class name and member)
class hkcdSimdTree {
public:
    struct Node {
        hkVector4 m_lx;
    };

    hkcdSimdTree() { clear(); }
    virtual ~hkcdSimdTree();

    void clear();

    hkArray<Node> m_nodes;
};

// src: PC_PDB_2019 (struct layout)
struct hknpExternMeshShapeData : public hkReferencedObject {
    hknpExternMeshShapeData();

    hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
    hkcdSimdTree m_simdTree;
    hknpExternMeshShapeBuildContext* m_buildContext;
};

// src: PC_PDB_2019 0x14168d660
hknpExternMeshShapeData::hknpExternMeshShapeData() : m_buildContext(nullptr)
{
}
}   // namespace f4m_14168d660

// @f4 0x14168dc70
namespace f4m_14168dc70 {
class hkSignal {
public:
    void destroy();
    void* slots;
};
struct OwnedShapeSignal : public hkSignal { ~OwnedShapeSignal() { destroy(); } };
class hknpShapeSignals {
public:
    OwnedShapeSignal m_shapeMutated,m_shapeDestroyed;
};
struct hkcdSimdTree : public hkBaseObject {
    struct Node { unsigned char storage[112]; };
    struct BuildContext {
        virtual ~BuildContext();
        void* m_parallel;
        int m_numLevelToUnfold,m_log2ClusterSize,m_singlePassThreshold;
        bool m_refitOnly;
        hkArray<hkVector4f> m_points;
    };
    virtual ~hkcdSimdTree() {}
    hkArray<Node> m_nodes;
};
struct __declspec(novtable) hknpExternMeshShapeBuildContext : public hkcdSimdTree::BuildContext {
    virtual ~hknpExternMeshShapeBuildContext();
    hkcdSimdTree m_backBuffer;
    hknpShapeSignals m_signals;
};
// src: PC_PDB_2019 0x14168dc70
hknpExternMeshShapeBuildContext::~hknpExternMeshShapeBuildContext() {}
}   // namespace f4m_14168dc70
