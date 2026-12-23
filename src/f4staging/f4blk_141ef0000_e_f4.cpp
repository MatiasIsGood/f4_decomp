// src/f4staging/f4blk_141ef0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141efef70
namespace f4m_141efef70 {

// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarGeometry.h, hkcdPlanarSolid.h,
// hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h, hkcdPlanarCsgOperand.h, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPolygonCollection
{
	public:

		struct PolygonIdDiscriminant;
		typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

class hkcdConvexCellsCollection
{
	public:

		struct CellIdDiscriminant;
		typedef hkHandle<hkUint32, 0, CellIdDiscriminant> CellId;
		struct Cell;
};
class hkcdVertexGeometry;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		__forceinline const hkcdPlanarEntityDebugger* getDebugger() const	{ return m_debugger; }

	protected:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPrimitives::Plane Plane;
		typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

		enum Bounds
		{
			BOUND_POS_X	= 0,
			BOUND_NEG_X	= 1,
			BOUND_POS_Y	= 2,
			BOUND_NEG_Y	= 3,
			BOUND_POS_Z	= 4,
			BOUND_NEG_Z	= 5,
			NUM_BOUNDS	= 6,
		};

		hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other);

	protected:

		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdVertexGeometry VertexStorage;

		hkcdPlanarGeometry(PlanesCollection* planesCollection, hkcdPlanarGeometryPolygonCollection* polygonCollection, hkcdPlanarEntityDebugger* debugger = 0);
		virtual ~hkcdPlanarGeometry();

		__forceinline const hkcdPlanarGeometryPolygonCollection& getPolygons() const	{ return *m_polys; }

	protected:

		hkRefPtr<PlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		struct NodeIdDiscriminant;
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		struct NodeStorage;

		hkcdPlanarSolid(NodeStorage* nodeStorage, NodeId rootNodeId, const PlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger = 0);
		virtual ~hkcdPlanarSolid();

		void setPlanesCollection(const PlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes);

		__forceinline const NodeStorage* getNodes() const		{ return m_nodes; }
		__forceinline const NodeId getRootNodeId() const		{ return m_rootNodeId; }

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const PlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
	public:

		__forceinline const CellStorage* getCells() const			{ return m_cells; }
		__forceinline const hkcdPlanarGeometry* getGeometry() const	{ return m_mesh; }

	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		hkcdConvexCellsTree3D(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, const hkcdConvexCellsTree3D& other);
		virtual ~hkcdConvexCellsTree3D();

	protected:

		PolygonId m_boundingPolys[PlanesCollection::NUM_BOUNDS];
		bool m_buildCellConnectivity;
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

		struct GeomSource
		{
			public:

				__forceinline void* __cdecl operator new(hk_size_t, void* p)	{ return p; }
				__forceinline void __cdecl operator delete(void*, void*)	{ }

				~GeomSource();

			public:

				hkRefPtr<hkcdPlanarGeometry> m_geometry;
				hkInt32 m_materialOffset;
				hkInt32 m_numMaterialIds;
				hkBool32 m_flipPolygons;
		};

		hkcdPlanarCsgOperand();
		virtual ~hkcdPlanarCsgOperand();

		const PlanesCollection* getPlanesCollection() const;
		void setPlanesCollection(const PlanesCollection* newPlanes, const int* __restrict planeRemapTable);

		__forceinline void setGeometry(hkcdPlanarGeometry* geom)		{ m_geometry = geom; }
		__forceinline void setSolid(hkcdPlanarSolid* solid)			{ m_solid = solid; }
		__forceinline void setRegions(hkcdConvexCellsTree3D* regions)	{ m_regions = regions; }

		static void __cdecl createOperandWithSharedDataAndClonedPlanes(const hkcdPlanarCsgOperand* operandSrc, hkRefPtr<hkcdPlanarCsgOperand>& operandDst);

	protected:

		hkRefPtr<hkcdPlanarGeometry> m_geometry;
		hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
		hkRefPtr<hkcdPlanarSolid> m_solid;
		hkArray<GeomSource> m_geomSources;
		hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// Copies the operand: new planes collection, new geometry / solid / regions sharing the source data.
// src: PC_PDB_2019 0x141efef70
void __cdecl hkcdPlanarCsgOperand::createOperandWithSharedDataAndClonedPlanes(const hkcdPlanarCsgOperand* operandSrc, hkRefPtr<hkcdPlanarCsgOperand>& operandDst)
{
	const PlanesCollection* srcPlanes = operandSrc->getPlanesCollection();
	PlanesCollection* dstPlanes = new PlanesCollection(*srcPlanes);

	hkcdPlanarCsgOperand* dst = new hkcdPlanarCsgOperand();
	dst->setPlanesCollection(dstPlanes, 0);

	// Geometry
	const hkcdPlanarGeometry* srcGeom = operandSrc->m_geometry;
	hkRefPtr<hkcdPlanarGeometry> dstGeom;
	if ( srcGeom )
	{
		dstGeom.setAndDontIncrementRefCount(new hkcdPlanarGeometry(dstPlanes, const_cast<hkcdPlanarGeometryPolygonCollection*>(&srcGeom->getPolygons()), const_cast<hkcdPlanarEntityDebugger*>(srcGeom->getDebugger())));
		dst->setGeometry(dstGeom);
	}

	// Regions
	if ( const hkcdConvexCellsTree3D* srcRegions = operandSrc->m_regions )
	{
		hkRefPtr<hkcdPlanarGeometry> regionsGeom;
		regionsGeom.setAndDontIncrementRefCount(new hkcdPlanarGeometry(dstPlanes, const_cast<hkcdPlanarGeometryPolygonCollection*>(&srcRegions->getGeometry()->getPolygons())));

		hkRefPtr<hkcdConvexCellsTree3D> dstRegions;
		dstRegions.setAndDontIncrementRefCount(new hkcdConvexCellsTree3D(const_cast<hkcdConvexCellsCollection*>(srcRegions->getCells()), regionsGeom, *srcRegions));
		dst->setRegions(dstRegions);
	}

	// Solid
	if ( const hkcdPlanarSolid* srcSolid = operandSrc->m_solid )
	{
		hkRefPtr<hkcdPlanarSolid> dstSolid;
		dstSolid.setAndDontIncrementRefCount(new hkcdPlanarSolid(const_cast<hkcdPlanarSolid::NodeStorage*>(srcSolid->getNodes()), srcSolid->getRootNodeId(), dstPlanes, const_cast<hkcdPlanarEntityDebugger*>(srcSolid->getDebugger())));
		dstSolid->setPlanesCollection(dstPlanes, 0, false);
		dst->setSolid(dstSolid);
	}

	// Geometry sources
	const int numSources = operandSrc->m_geomSources.getSize();
	for (int k = 0; k < numSources; k++)
	{
		dst->m_geomSources.pushBack(operandSrc->m_geomSources[k]);
		if ( operandSrc->m_geomSources[k].m_geometry == srcGeom )
		{
			dst->m_geomSources[dst->m_geomSources.getSize() - 1].m_geometry = dstGeom;
		}
	}

	operandDst.setAndDontIncrementRefCount(dst);
	dstPlanes->removeReference();
}
}   // namespace f4m_141efef70
