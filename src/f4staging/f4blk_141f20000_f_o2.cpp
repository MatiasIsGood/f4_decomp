// src/f4staging/f4blk_141f20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f2f160
namespace f4m_141f2f160 {
// src: PC_PDB_2019 0x141f2f160
template <class T> class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBitField
{
public:
    void set(int i) { m_words[i >> 5] |= (1 << (i & 0x1f)); }
    hkArray<unsigned int> m_words;
    int m_numBits;
};

struct hkcdPlanarSolidNode
{
    char pad00[0x10];
    unsigned int m_planeId;      // +0x10
    char pad14[0x4];
    unsigned int m_typeAndFlags; // +0x18
};

class hkcdPlanarSolidNodeStorage
{
public:
    char pad00[0x10];
    hkArray<hkcdPlanarSolidNode> m_nodes; // +0x10
};

class hkcdPlanarSolid
{
public:
    void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;
    char pad00[0x18];
    hkcdPlanarSolidNodeStorage* m_nodes; // +0x18
};

void hkcdPlanarSolid::collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const
{
    for (int i = m_nodes->m_nodes.getSize() - 1; i >= 0; i--)
    {
        const hkcdPlanarSolidNode& node = m_nodes->m_nodes[i];
        const unsigned int planeId = node.m_planeId;
        if (node.m_typeAndFlags != 0xf && planeId != 0xfffffff)
            usedPlaneIdsOut.set(planeId & ~0x10000000);
    }
    for (int k = 5; k >= 0; k--)
        usedPlaneIdsOut.set(k);
}
}   // namespace f4m_141f2f160

// @f4 0x141f2f5b0
namespace f4m_141f2f5b0 {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline int getCapacity() const					{ return m_storage.getSize(); }

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline const Node& getNode(NodeId nodeId) const { return m_nodes->getNode(nodeId); }

		int computeMaxDepth() const;

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f2f5b0
int hkcdPlanarSolid::computeMaxDepth() const
{
	int maxDepth = 0;
	for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
	{
		const NodeId nodeId(ni);
		const Node& node = getNode(nodeId);
		NodeId parentId = nodeId;
		if ( (node.m_typeAndFlags == NODE_TYPE_INTERNAL) &&
			 node.m_left.isValid() && (getNode(node.m_left).m_typeAndFlags != NODE_TYPE_INTERNAL) &&
			 node.m_right.isValid() && (getNode(node.m_right).m_typeAndFlags != NODE_TYPE_INTERNAL) )
		{
			int depth = 0;
			for ( ; parentId.isValid(); parentId = getNode(parentId).m_parent)
			{
				depth++;
			}
			maxDepth = hkMath::max2(depth, maxDepth);
		}
	}
	return maxDepth;
}
}   // namespace f4m_141f2f5b0

// @f4 0x141f2f640
namespace f4m_141f2f640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    unsigned int m20; // +0x20
};


void* FUN_141f2f640(Object* apArg1)
{
    Object2* value = apArg1->m18;
    apArg1->m18->m18 = 0;
    value->m20 = 0xffffffff;
    apArg1->m28 = 0xffffffff;
    return value;
}
}   // namespace f4m_141f2f640

// @f4 0x141f2f660
namespace f4m_141f2f660 {
struct hkcdPlanarSolidNode { char unk00[0x18]; unsigned int m_label; };
struct NodeStorage { char unk00[0x10]; hkcdPlanarSolidNode* m_data; int m_size; };
class hkcdPlanarSolid
{
public:
    virtual void v0();
    char unk08[0x10];
    NodeStorage* m_nodes;
    void* m_planes;
    unsigned int m_rootNodeId;
    int FUN_141f2f660(unsigned int label) const;
};
// src: PC_PDB_2019 0x141f2f660
int hkcdPlanarSolid::FUN_141f2f660(unsigned int label) const
{
    int n = 0;
    for (int i = m_nodes->m_size - 1; i >= 0; --i)
    {
        unsigned int l = m_nodes->m_data[i].m_label;
        if (l != 15 && l == label)
            ++n;
    }
    return n;
}
}   // namespace f4m_141f2f660

// @f4 0x141f2f6b0
namespace f4m_141f2f6b0 {
struct hkcdPlanarSolidNode
{
    char pad00[0x18];
    uint32_t m_typeAndFlags;     // 0x18
};

struct hkcdPlanarSolidNodeStorage
{
    char pad00[0x10];
    hkcdPlanarSolidNode* m_data;     // 0x10
    int m_size;                      // 0x18
};

class hkcdPlanarEntity
{
public:
    char pad00[0x18];
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    int computeNumLeafNodes() const;

    hkcdPlanarSolidNodeStorage* m_nodes;     // 0x18
};

// src: PC_PDB_2019 0x141f2f6b0
int hkcdPlanarSolid::computeNumLeafNodes() const
{
    int numLeaves = 0;
    for (int i = m_nodes->m_size - 1; i >= 0; i--)
    {
        const hkcdPlanarSolidNode& node = m_nodes->m_data[i];
        if (node.m_typeAndFlags != 0xf && node.m_typeAndFlags != 0)
            numLeaves++;
    }
    return numLeaves;
}
}   // namespace f4m_141f2f6b0

// @f4 0x141f2f8a0
namespace f4m_141f2f8a0 {
// src: PC_PDB_2019 0x141f2f8a0

struct hkPseudoRandomGenerator
{
	unsigned int m_seed;
	unsigned int m_current;

	unsigned int getRand32()
	{
		m_current = m_current * 1664525 + 1013904223;
		return m_current;
	}
};

struct hkcdPlanarGeometryPolygonCollection
{
	struct PolygonIdDiscriminant {};
	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

struct hkcdPlanarGeometry
{
	hkcdPlanarGeometryPredicates::Orientation approxClassify(PolygonId polygonId, PlaneId planeId) const;
};

struct hkcdPlanarSolid
{
	int pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng, const PlaneId* planeIds, int numPlanes, const PolygonId* polygonIds, int numPolygons);
};

int hkcdPlanarSolid::pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng, const PlaneId* planeIds, int numPlanes, const PolygonId* polygonIds, int numPolygons)
{
	int bestPlane = -1;
	int bestScore = -0x7FFFFFFF;

	for (int trial = 0; trial < 5; ++trial)
	{
		unsigned int candidate = rng.getRand32() % (unsigned int)numPlanes;
		PlaneId planeId = planeIds[(int)candidate];
		int numFront = 0;
		int numSplit = 0;
		int numBehind = 0;

		for (int i = 0; i < numPolygons; ++i)
		{
			if (i == (int)candidate)
				continue;

			switch (geom.approxClassify(polygonIds[i], planeId))
			{
			case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
				++numFront;
				break;
			case hkcdPlanarGeometryPredicates::BEHIND:
				++numBehind;
				break;
			case hkcdPlanarGeometryPredicates::INTERSECT:
				++numSplit;
				break;
			default:
				break;
			}
		}

		int score = numFront - 8 * numSplit;
		if (score > bestScore)
		{
			bestScore = score;
			bestPlane = (int)candidate;
		}
	}
	return bestPlane;
}
}   // namespace f4m_141f2f8a0
