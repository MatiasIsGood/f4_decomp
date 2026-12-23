// src/f4staging/f4blk_141f20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f2e2c0
namespace f4m_141f2e2c0 {
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

template<typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarSolid
{
public:
    enum
    {
        NODE_TYPE_FREE      = 15,
        INVALID_PLANE_ID    = 0x0FFFFFFF,
        FLIPPED_PLANE_BIT   = 0x10000000,
        NUM_BOUNDING_PLANES = 6
    };

    struct PlaneId
    {
        PlaneId() {}

        explicit PlaneId(hkUint32 value) : m_value(value) {}

        hkUint32 value() const { return m_value; }

        hkUint32 valueUnflipped() const { return m_value & ~FLIPPED_PLANE_BIT; }

        bool isValid() const { return m_value != INVALID_PLANE_ID; }

        hkUint32 m_value;
    };

    struct Node
    {
        hkUint32 m_parent;
        hkUint32 m_left;
        hkUint32 m_right;
        hkUint32 m_nextFreeNodeId;
        PlaneId  m_planeId;
        hkUint32 m_data;
        hkUint32 m_typeAndFlags;
    };

    class NodeStorage : public hkReferencedObject
    {
    public:
        hkArray<Node> m_storage;
    };

    void shiftPlaneIds(int offsetValue);

    unsigned char                                    m_base[24];
    hkRefPtr<NodeStorage>                            m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    hkUint32                                         m_rootNodeId;
};

// Adds offsetValue to the plane id of every allocated node that uses a non-boundary plane.
// src: PC_PDB_2019 0x141f2e2c0
void hkcdPlanarSolid::shiftPlaneIds(int offsetValue)
{
    for (int k = m_nodes->m_storage.getSize() - 1; k >= 0; k--)
    {
        Node& node = m_nodes->m_storage[k];
        const PlaneId planeId = node.m_planeId;
        if (node.m_typeAndFlags != NODE_TYPE_FREE && planeId.isValid() && (int)planeId.valueUnflipped() >= NUM_BOUNDING_PLANES)
        {
            node.m_planeId = PlaneId(planeId.value() + offsetValue);
        }
    }
}
}   // namespace f4m_141f2e2c0

// @f4 0x141f2e330
namespace f4m_141f2e330 {
// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarSolid.h, hkcdPlanarSolid.inl, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	protected:

		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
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
			__forceinline void clear() { m_typeAndFlags = NODE_TYPE_FREE; }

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
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }
			__forceinline int getCapacity() const					{ return m_storage.getSize(); }
			__forceinline void release(NodeId nodeId)
			{
				accessNode(nodeId).m_nextFreeNodeId = m_firstFreeNodeId;
				accessNode(nodeId).clear();
				m_firstFreeNodeId = nodeId;
			}

			protected:

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline const Node& getNode(NodeId nodeId) const	{ return m_nodes->getNode(nodeId); }
		__forceinline Node& accessNode(NodeId nodeId)			{ return m_nodes->accessNode(nodeId); }

		__forceinline bool canCollapse(NodeId nodeId) const
		{
			if ( !nodeId.isValid() ) return false;
			const Node& node		= getNode(nodeId);
			const Node& nodeLeft	= getNode(node.m_left);
			const Node& nodeRight	= getNode(node.m_right);
			return	(nodeLeft.m_typeAndFlags == nodeRight.m_typeAndFlags) &&
					((nodeLeft.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_IN) || (nodeLeft.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_OUT));
		}

		hkBool32 collapseIdenticalLabels();

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// Collapses internal nodes whose two children are the same leaf label, walking up to the root.
// src: PC_PDB_2019 0x141f2e330
hkBool32 hkcdPlanarSolid::collapseIdenticalLabels()
{
	int numIterations = -1;
	bool found;
	do
	{
		found = false;
		numIterations++;
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			if ( getNode(NodeId(ni)).m_typeAndFlags == NODE_TYPE_INTERNAL )
			{
				for (NodeId nodeId(ni); canCollapse(nodeId); nodeId = getNode(nodeId).m_parent)
				{
					accessNode(nodeId).m_typeAndFlags = getNode(getNode(nodeId).m_left).m_typeAndFlags;
					m_nodes->release(accessNode(nodeId).m_left);
					m_nodes->release(accessNode(nodeId).m_right);
					accessNode(nodeId).m_left	= NodeId::invalid();
					accessNode(nodeId).m_right	= NodeId::invalid();
					found = true;
				}
			}
		}
	} while ( found );

	return numIterations;
}
}   // namespace f4m_141f2e330

// @f4 0x141f2e750
namespace f4m_141f2e750 {
class hkcdPlanarGeometryPlanesCollection;
class hkGeometry;

// Havok 2014.1 hkcdPlanarEntity.h, only what this function uses.
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
};

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPrimitives::PlaneId					PlaneId;
		typedef hkcdPlanarGeometryPlanesCollection						PlanesCollection;

		virtual void extractGeometry(hkGeometry& geomOut) const {}

	protected:

		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// Havok 2014.1 hkcdPlanarSolid.h, hkcdPlanarSolid.inl, only what this function uses.
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct Node;
		struct NodeIdDiscriminant {}; typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		struct NodeStorage : public hkReferencedObject
		{
			public:

				__forceinline const Node& getNode(NodeId nodeId) const;
				__forceinline Node& accessNode(NodeId nodeId);
				__forceinline int getCapacity() const;
				__forceinline void release(NodeId nodeId);

			protected:

				hkArray<Node> m_storage;
				NodeId m_firstFreeNodeId;
		};

	public:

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
			__forceinline void clear();

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

	public:

		hkBool32 collapseUnknownLabels();

		__forceinline const Node& getNode(NodeId nodeId) const;
		__forceinline Node& accessNode(NodeId nodeId);

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const PlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

__forceinline const hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::getNode(NodeId nodeId) const
{
	return m_storage[nodeId.value()];
}

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::accessNode(NodeId nodeId)
{
	return m_storage[nodeId.value()];
}

__forceinline int hkcdPlanarSolid::NodeStorage::getCapacity() const
{
	return m_storage.getSize();
}

__forceinline void hkcdPlanarSolid::NodeStorage::release(NodeId nodeId)
{
	accessNode(nodeId).m_nextFreeNodeId = m_firstFreeNodeId;
	accessNode(nodeId).clear();
	m_firstFreeNodeId = nodeId;
}

__forceinline const hkcdPlanarSolid::Node& hkcdPlanarSolid::getNode(NodeId nodeId) const	{	return m_nodes->getNode(nodeId);	}
__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::accessNode(NodeId nodeId)			{	return m_nodes->accessNode(nodeId);	}

__forceinline bool hkcdPlanarSolid::Node::isAllocated() const
{
	return m_typeAndFlags != NODE_TYPE_FREE;
}

__forceinline void hkcdPlanarSolid::Node::clear()
{
	m_typeAndFlags = NODE_TYPE_FREE;
}

// Collapses internal nodes that still have an unknown child into their other child.
// src: PC_PDB_2019 0x141f2e750
hkBool32 hkcdPlanarSolid::collapseUnknownLabels()
{
	hkBool32 numCollapsed = 0;
	bool found = true;
	while ( found )
	{
		found = false;
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			const NodeId nodeId(ni);
			Node& node = accessNode(nodeId);
			if ( node.m_typeAndFlags == NODE_TYPE_INTERNAL )
			{
				const Node& nodeLeft	= getNode(node.m_left);
				const Node& nodeRight	= getNode(node.m_right);
				if ( (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) || (nodeRight.m_typeAndFlags == NODE_TYPE_UNKNOWN) )
				{
					const NodeId childId	= (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) ? node.m_right : node.m_left;
					Node& child				= accessNode(childId);
					if ( node.m_parent.isValid() )
					{
						Node& parent = accessNode(node.m_parent);
						if ( parent.m_left == nodeId )
						{
							parent.m_left = childId;
						}
						else
						{
							parent.m_right = childId;
						}
					}
					else
					{
						m_rootNodeId = childId;
					}

					if ( child.isAllocated() )
					{
						child.m_parent = node.m_parent;
					}

					const NodeId unknownId = (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) ? node.m_left : node.m_right;
					m_nodes->release(unknownId);
					m_nodes->release(nodeId);
					numCollapsed++;
					found = true;
				}
			}
		}
	}

	return numCollapsed;
}
}   // namespace f4m_141f2e750
