// src/f4staging/f4blk_141f20000_e_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f2e8b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f2e8b0 {
// src: PC_PDB_2019 0x141f2e8b0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h (PolygonId handle)
class hkcdPlanarGeometryPolygonCollection
{
	public:
		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

// src: Havok 2014.1.0 hkcdPlanarGeometry.h (classify, split)
class hkcdPlanarGeometry
{
	public:
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId splitPlaneId) const;
		void split(PolygonId polygonId, PlaneId splitPlaneId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

// src: Havok 2014.1.0 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

	protected:
		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 hkcdPlanarSolid.h, hkcdPlanarSolid.inl
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:
		struct Node;
		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline Node& accessNode(NodeId nodeId);
			__forceinline int getCapacity() const;

		protected:
			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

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
			__forceinline bool isAllocated() const;

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct ArrayMgr;

		void classifyInsideOrBoundaryPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn, hkArray<PolygonId>& insideOrBoundPolyIds, ArrayMgr* arrayMgr);

		__forceinline Node& accessNode(NodeId nodeId);

	protected:
		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::accessNode(NodeId nodeId)
{
	return m_storage[nodeId.value()];
}

__forceinline int hkcdPlanarSolid::NodeStorage::getCapacity() const
{
	return m_storage.getSize();
}

__forceinline bool hkcdPlanarSolid::Node::isAllocated() const
{
	return m_typeAndFlags != NODE_TYPE_FREE;
}

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::accessNode(NodeId nodeId)	{	return m_nodes->accessNode(nodeId);	}

// hkArray<PolygonId>::swap, an out-of-line member template instance
void FUN_141f346f0(hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>* self, hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& other);

// src: Havok 2013.2 hkcdPlanarSolid.cpp:1185 (classifyInsideOrBoundaryPolygons)
//	Special case of the classifies, where only the inside OR boundary polys are needed
void hkcdPlanarSolid::classifyInsideOrBoundaryPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn, hkArray<PolygonId>& insideOrBoundPolyIds, ArrayMgr* arrayMgr)
{
	typedef hkcdPlanarGeometryPredicates::Orientation Orientation;
	hkArray< hkArray<PlaneId> > solidCellsPlaneIds;

	// First, get all the solid nodes
	int biggestArrayId = -1;
	int numPlanesinBiggestArray = -1;
	for (int k = m_nodes->getCapacity() - 1; k >= 0; k--)
	{
		NodeId nodeId(k);
		Node* node = &accessNode(nodeId);
		if ( node->isAllocated() )
		{
			if ( node->m_typeAndFlags == NODE_TYPE_IN )
			{
				hkArray<PlaneId>& solidCellPlaneIds = solidCellsPlaneIds.expandOne();
				// We got one, collect all the planes that form the convex solid cell
				int nbPlanes = 0;
				while ( node->m_parent.isValid() )
				{
					node = &accessNode(node->m_parent);
					nbPlanes++;
				}
				if ( nbPlanes > numPlanesinBiggestArray )
				{
					numPlanesinBiggestArray	= nbPlanes;
					biggestArrayId			= solidCellsPlaneIds.getSize() - 1;
				}
				solidCellPlaneIds.reserve(nbPlanes);
				node = &accessNode(nodeId);
				NodeId prevNodeId = nodeId;
				while ( node->m_parent.isValid() )
				{
					const NodeId parentId	= node->m_parent;
					node					= &accessNode(parentId);
					if ( node->m_left == prevNodeId )
					{
						solidCellPlaneIds.pushBack(node->m_planeId);
					}
					else
					{
						solidCellPlaneIds.pushBack(hkcdPlanarGeometryPrimitives::getOppositePlaneId(node->m_planeId));
					}
					prevNodeId = parentId;
				}
			}
		}
	}

	const int numSolidCells = solidCellsPlaneIds.getSize();
	if ( numSolidCells == 0 )
	{
		return;
	}

	// Compute a common plane path
	if ( numSolidCells > 1 )
	{
		hkArray<PlaneId> commonPlanePath;
		commonPlanePath.append(solidCellsPlaneIds[biggestArrayId]);
		for (int i = 0 ; i < numSolidCells ; i++)
		{
			if ( i == biggestArrayId )		continue;
			// Find the common planes (starting from the end)
			hkArray<PlaneId>& currPlaneArray = solidCellsPlaneIds[i];
			int numCommonPlanes = 0;
			for (int p = currPlaneArray.getSize() - 1, pRef = commonPlanePath.getSize() - 1 ; p >= 0 && pRef >= 0 ; p--, pRef--)
			{
				if ( currPlaneArray[p].value() == commonPlanePath[p].value() )
				{
					numCommonPlanes++;
				}
				else
				{
					break;
				}
			}
			commonPlanePath.setSize(numCommonPlanes);
		}
		solidCellsPlaneIds.pushBack(commonPlanePath);
	}

	// Classify all the polys against the common plane path, then against all solid cells
	hkArray<PolygonId> polysOnCommonPath, currInsidePolyIds, nextInsidePolyIds;
	insideOrBoundPolyIds.setSize(0);
	insideOrBoundPolyIds.reserve(polygonsIn.getSize()*2);
	nextInsidePolyIds.reserve(polygonsIn.getSize()*2);
	currInsidePolyIds.append(polygonsIn);

	for (int sc = solidCellsPlaneIds.getSize() - 1 ; sc >= 0 ; sc--)
	{
		hkArray<PlaneId>& currPlaneArray = solidCellsPlaneIds[sc];
		if ( sc != solidCellsPlaneIds.getSize() - 1 )
		{
			currInsidePolyIds.setSize(0);
			currInsidePolyIds.append(polysOnCommonPath);
		}
		for (int p = currPlaneArray.getSize() - 1 ; p >= 0 ; p--)
		{
			for (int polyIdx = currInsidePolyIds.getSize() - 1 ; polyIdx >= 0 ; polyIdx--)
			{
				const PolygonId polyId	= currInsidePolyIds[polyIdx];
				const Orientation ori	= polySoup.classify(polyId, currPlaneArray[p]);

				switch ( ori )
				{
				case hkcdPlanarGeometryPredicates::IN_FRONT_OF:	break;
				case hkcdPlanarGeometryPredicates::BEHIND:		nextInsidePolyIds.pushBack(polyId);	break;
				case hkcdPlanarGeometryPredicates::INTERSECT:
					{
						// We need to split the polygon into 2 parts
						PolygonId splitInside, splitOutside;
						polySoup.split(polyId, currPlaneArray[p], splitInside, splitOutside);

						nextInsidePolyIds.pushBack(splitInside);
					}
					break;
				default:
					{
						nextInsidePolyIds.pushBack(polyId);		// Add on boundary as well
					}
					break;
				}
			}

			// Swap poly ids
			FUN_141f346f0(&currInsidePolyIds, nextInsidePolyIds);
			nextInsidePolyIds.setSize(0);
		}

		// Add the polys to the results
		if ( sc != solidCellsPlaneIds.getSize() - 1 || solidCellsPlaneIds.getSize() == 1 )
		{
			insideOrBoundPolyIds.append(currInsidePolyIds);
		}
		else
		{
			polysOnCommonPath.append(currInsidePolyIds);
		}
	}

}
}   // namespace f4m_141f2e8b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
