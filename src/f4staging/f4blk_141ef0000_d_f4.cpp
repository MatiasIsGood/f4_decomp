// src/f4staging/f4blk_141ef0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141efd960
namespace f4m_141efd960 {
namespace hkcdPlanarGeometryPrimitives {
template <int BlockSize> class Collection : public hkReferencedObject {
public:
  hkArray<int> m_storage;
  unsigned m_primaryBitmap, m_secondaryBitmaps[26], m_freeBlocks[26][32];
  void clear();
};
}

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdConvexCellsCollection {
public:
    struct CellIdDiscriminant;
};
class hkcdPlanarGeometryPolygonCollection {
public:
    struct PolygonIdDiscriminant;
};
typedef hkHandle<unsigned,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
typedef hkHandle<unsigned,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkArray<PolygonId> Polygons;
class hkcdPlanarEntity : public hkReferencedObject {
    hkcdPlanarEntityDebugger *m_debugger;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    void getAllPolygons(Polygons&) const;
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection *,const int *__restrict);
    void appendGeometryPolygons(const hkcdPlanarGeometry &,const Polygons &,bool,Polygons &,int);
    void keepPolygons(const Polygons &);
};
class hkcdConvexCellsTree3D : public hkcdPlanarEntity {
public:
    hkcdConvexCellsCollection *m_cells;
    hkcdPlanarGeometry *m_mesh;
    PolygonId m_boundingPolys[6];
    bool m_buildCellConnectivity;
    void collectSolidCells(hkArray<CellId> &) const;
    void extractBoundaryPolygonsFromCellIds(const hkArray<CellId> &,hkcdPlanarGeometry &,Polygons &);
    void getUniquePolygonIdsFromCellIds(const hkArray<CellId> &,Polygons &);
};
namespace hkAlgorithm {
template <class T> class less {
public:
  bool operator()(const T&, const T&) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less>
inline void quickSort(T *data, int size, Less less) {
  if (size > 1)
    quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) {
  quickSort(data, size, less<T>());
}
}
extern void FUN_141f346f0(Polygons *, Polygons &);

class hkcdPlanarSolid : public hkcdPlanarEntity {
public:
  struct ArraySlot {
    unsigned m_offset, m_size;
  };
  struct SlotFreeList {
    hkArray<ArraySlot> m_elements;
    int m_firstFree;
    SlotFreeList() : m_firstFree(-1) {}
  };
  struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28> {
    SlotFreeList m_arrays;
    virtual ~ArrayMgr();
  };
  struct NodeIdDiscriminant;
  typedef hkHandle<unsigned,0xffffffff,NodeIdDiscriminant> NodeId;
  void *m_nodes;
  hkcdPlanarGeometryPlanesCollection *m_planes;
  NodeId m_rootNodeId;
friend class hkcdPlanarCsgOperand;
protected:
  void classifyPolygons(hkcdPlanarGeometry &,NodeId,const Polygons &,Polygons &,Polygons &,Polygons &,ArrayMgr &) const;
public:
  void computeBoundary(hkcdConvexCellsTree3D *,hkcdPlanarGeometry &,hkcdPlanarEntityDebugger *);
};

class hkcdPlanarCsgOperand : public hkcdPlanarEntity {
    hkcdPlanarGeometry* m_geometry;
public:
    void buildDanglingGeometry(bool, bool, hkcdPlanarSolid*);
};
// src: PC_PDB_2019 0x141efd960
void hkcdPlanarCsgOperand::buildDanglingGeometry(bool split, bool negPart, hkcdPlanarSolid* cutoutSolid) {
    if (m_geometry && split) {
        Polygons inside, boundary, outside, all;
        m_geometry->getAllPolygons(all);
        {
            hkcdPlanarGeometry& geometry = *m_geometry;
            hkcdPlanarSolid::ArrayMgr manager;
            manager.clear();
            cutoutSolid->classifyPolygons(geometry, cutoutSolid->m_rootNodeId, all, inside, boundary, outside, manager);
        }
        if (negPart) {
            hkAlgorithm::quickSort(reinterpret_cast<unsigned*>(outside.begin()), outside.getSize());
            m_geometry->keepPolygons(outside);
        } else {
            hkAlgorithm::quickSort(reinterpret_cast<unsigned*>(inside.begin()), inside.getSize());
            m_geometry->keepPolygons(inside);
        }
    }
}
}   // namespace f4m_141efd960

// @f4 0x141efdbf0
namespace f4m_141efdbf0 {
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPolygonCollection {
public:
  struct PolygonIdDiscriminant;
  typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
};
typedef hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId> PolygonIds;
class hkcdPlanarGeometry : public hkReferencedObject {
public:
  char m_geometryStorage[32];
  hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection *, int,
                     hkcdPlanarEntityDebugger *);
  void getAllPolygons(PolygonIds &) const;
  void appendGeometryPolygons(const hkcdPlanarGeometry &, const PolygonIds &,
                              bool, PolygonIds &, int);
};
class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
  hkRefPtr<hkcdPlanarGeometry> m_geometry, m_extraGeometry;
  const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;
};
void FUN_141efdbf0(const hkcdPlanarCsgOperand *operand,
                   hkRefPtr<hkcdPlanarGeometry> &result) {
  if (!operand->m_extraGeometry) {
    result = operand->m_geometry;
    return;
  }
  result.setAndDontIncrementRefCount(
      new hkcdPlanarGeometry(const_cast<hkcdPlanarGeometryPlanesCollection *>(
                                 operand->getPlanesCollection()),
                             0, 0));
  PolygonIds polygons, added;
  operand->m_geometry->getAllPolygons(polygons);
  result->appendGeometryPolygons(*operand->m_geometry, polygons, false, added,
                                 0);
  polygons.setSize(0);
  operand->m_extraGeometry->getAllPolygons(polygons);
  result->appendGeometryPolygons(*operand->m_extraGeometry, polygons, false,
                                 added, 0);
}
}   // namespace f4m_141efdbf0

// @f4 0x141efdfa0
namespace f4m_141efdfa0 {
// Havok 2014.1 hkBitField.h
template <class Storage>
struct hkBitFieldStorage
{
	public:
		__forceinline hkBitFieldStorage()
		:	m_words(0)
		,	m_numBits(0)
		{}

		__forceinline int getOffset() const	{	return 0;	}

	public:
		Storage m_words;
		int m_numBits;
};

typedef hkBitFieldStorage< hkArray<hkUint32> >	hkBitFieldArrayStorage;

// Havok 2014.1 hkBitField.h
template <class Storage>
class hkBitFieldBase
{
	public:
		__forceinline hkBitFieldBase() : m_storage() {}
		inline ~hkBitFieldBase() {}

		__forceinline int getNumWords() const { return m_storage.getOffset() + m_storage.m_words.getSize(); }
		__forceinline int getOffset() const { return m_storage.getOffset(); }
		__forceinline hkUint32* accessWords() { return m_storage.m_words.begin(); }
		__forceinline const hkUint32* getWords() const { return m_storage.m_words.begin(); }

		template <class S>
		__forceinline void setNot(const hkBitFieldBase<S>& a);

		void setSizeAndFill(int startBit, int numBits, int fillValue);

	public:
		Storage m_storage;
};

// Havok 2014.1 hkBitField.inl
namespace hkBitFieldImpl
{
	static __forceinline hkUint32 __cdecl op_not_b(hkUint32 a, hkUint32 b) { return ~b; }

	template <class T, class U, class Op>
	static __forceinline void __cdecl inplaceBitwiseOp(hkBitFieldBase<U>& ret, const hkBitFieldBase<T>& a, Op op)
	{
		const int deltaOffset = a.getOffset() - ret.getOffset();

		hkUint32* __restrict		wThis	= &ret.accessWords()[deltaOffset];
		const hkUint32* __restrict	wOther	= a.getWords();

		int len = a.getNumWords() - a.getOffset();
		while ( len-- )
		{
			wThis[len] = op(wThis[len], wOther[len]);
		}
	}
}

// Havok 2014.1 hkBitField.inl
template <class Storage>
template <class S>
__forceinline void hkBitFieldBase<Storage>::setNot(const hkBitFieldBase<S>& a)
{
	hkBitFieldImpl::inplaceBitwiseOp(*this, a, hkBitFieldImpl::op_not_b);
}

// Havok 2014.1 hkBitField.h
class hkBitField : public hkBitFieldBase< hkBitFieldArrayStorage >
{
	public:
		typedef hkBitFieldBase< hkBitFieldArrayStorage > Base;

		__forceinline hkBitField() : Base() {}
};

// Havok 2014.1 hkcdPlanarGeometryPlanesCollection.h
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::Plane			Plane;
		typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12>		OrientationCache;

		hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other);
		virtual ~hkcdPlanarGeometryPlanesCollection();

		void removePlanes(const hkBitField& planesToRemove, hkArray<int>* planeRemapOut);

		__forceinline int getNumPlanes() const { return m_planes.getSize(); }

	protected:
		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};

// Havok 2014.1 hkcdPlanarCsgOperand.h
class hkcdPlanarCsgOperand : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPlanesCollection	PlanesCollection;

		const PlanesCollection* getPlanesCollection() const;
		void setPlanesCollection(const PlanesCollection* newPlanes, const int* __restrict planeRemapTable);
		void removeUnusedPlanes();

	protected:
		void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;
};

// src: PC_PDB_2019 0x141efdfa0
void hkcdPlanarCsgOperand::removeUnusedPlanes()
{
	// Collect the planes used by the operand
	PlanesCollection* planes = const_cast<PlanesCollection*>(getPlanesCollection());
	const int numPlanes = planes->getNumPlanes();
	hkBitField usedPlaneIds;
	usedPlaneIds.setSizeAndFill(0, numPlanes, 0);
	collectUsedPlaneIds(usedPlaneIds);

	// Use a temporary copy while the planes are removed
	PlanesCollection tempPlanes(*planes);
	planes->addReference();
	setPlanesCollection(&tempPlanes, 0);

	// Remove the unused planes and remap
	hkArray<int> remapTable;
	usedPlaneIds.setNot(usedPlaneIds);
	planes->removePlanes(usedPlaneIds, &remapTable);
	setPlanesCollection(planes, remapTable.begin());
	planes->removeReference();
}
}   // namespace f4m_141efdfa0
