// src/f4staging/f4blk_141fe0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141fee9a0
namespace f4m_141fee9a0 {
class hkcdPlanarGeometry;
class hkcdVertexGeometry;

namespace hkndPlanarSimplificationImpl {
    struct Simplifier {
        std::uint8_t pad[0xE0];

        Simplifier(hkcdPlanarGeometry* planarGeometry, hkcdVertexGeometry const* vertexGeometry);
        ~Simplifier();
        void execute();
    };
}

class hkcdPlanarGeometrySimplifier {
public:
    static void execute(hkcdPlanarGeometry* planarGeometry, hkcdVertexGeometry const* vertexGeometry);
};

// src: PC_PDB_2019 0x141fee9a0
void hkcdPlanarGeometrySimplifier::execute(hkcdPlanarGeometry* planarGeometry, hkcdVertexGeometry const* vertexGeometry) {
    hkndPlanarSimplificationImpl::Simplifier s(planarGeometry, vertexGeometry);
    s.execute();
}
}   // namespace f4m_141fee9a0

// @f4 0x141fee9e0
namespace f4m_141fee9e0 {
class hkcdPlanarGeometry;
class hkcdPlanarSolid;

class hkcdVertexGeometry {
public:
    class VPolygonCollectionBase {
    public:
        struct VPolygonIdDiscriminant {};
        typedef hkHandle<hkUint32, 0, VPolygonIdDiscriminant> VPolygonId;
    };
};

class hkcdPlanarGeometryPolygonCollection {
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        T* p = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        this->m_data = p;
        m_localMemory = p;
    }

    void ReleaseLocal()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkndPlanarSimplificationImpl {
    class Simplifier {
    public:
        Simplifier(hkcdPlanarGeometry* planarGeometry, const hkcdVertexGeometry* vertexGeometry);
        ~Simplifier();

        bool buildSimplifyingSolidForBoundedGroup(
            hkcdPlanarSolid& solidOut,
            const hkArray<hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId, hkContainerHeapAllocator>& vPolyIds,
            hkLocalArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& pPolyIds,
            hkcdPlanarGeometryPrimitives::PlaneId& supportPlaneId,
            hkUint32 flags);

        hkUint64 m_pad[28];
    };
}

class hkcdPlanarGeometrySimplifier {
public:
    static void buildSimplifyingSolidForPolygonGroup(
        hkcdPlanarGeometry* planarGeometry,
        const hkcdVertexGeometry* vertexGeometry,
        const hkArray<hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId, hkContainerHeapAllocator>& vPolyIds,
        hkcdPlanarSolid* solidOut);
};

// src: PC_PDB_2019 0x141fee9e0
void hkcdPlanarGeometrySimplifier::buildSimplifyingSolidForPolygonGroup(
    hkcdPlanarGeometry* planarGeometry,
    const hkcdVertexGeometry* vertexGeometry,
    const hkArray<hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId, hkContainerHeapAllocator>& vPolyIds,
    hkcdPlanarSolid* solidOut)
{
    hkndPlanarSimplificationImpl::Simplifier s(planarGeometry, vertexGeometry);
    int numPolys = vPolyIds.getSize();
    hkLocalArray<hkcdPlanarGeometryPolygonCollection::PolygonId> pPolyIds(numPolys);
    pPolyIds.setSize(numPolys);
    {
        hkcdPlanarGeometryPrimitives::PlaneId supportPlaneId = hkcdPlanarGeometryPrimitives::PlaneId::invalid();
        s.buildSimplifyingSolidForBoundedGroup(*solidOut, vPolyIds, pPolyIds, supportPlaneId, 0);
    }
    pPolyIds.ReleaseLocal();
}
}   // namespace f4m_141fee9e0

// @f4 0x141feec70
namespace f4m_141feec70 {
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntity : public hkReferencedObject {
  hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
  typedef hkHandle<unsigned, 0, struct VPolygonIdDiscriminant> VPolygonId;
  struct VPolygon {
    unsigned m_materialId, m_userData;
  };
  struct Edge;
  struct VPolygonCollection : public hkReferencedObject {
    hkArray<unsigned> m_storage;

    struct Block {
      unsigned previousBlock, nextBlock, size;
      bool isFree() const { return previousBlock >> 31; }
    };
    const Block *blockAt(unsigned address) const {
      return reinterpret_cast<const Block *>(&m_storage[int(address)]);
    }
    const VPolygon &accessPolygon(VPolygonId polygon) const {
      return *reinterpret_cast<const VPolygon *>(&m_storage[polygon.value()]);
    }
    VPolygonId getNextPolygonId(VPolygonId polygon) const {
      return VPolygonId(next(polygon.valueUnchecked()));
    }
    unsigned next(unsigned address) const {
      const unsigned limit = m_storage.getSize() - 4;
      do {
        const Block *block = blockAt(address);
        if (!block->isFree()) {
          while (!(m_storage[address++] & 0x40000000u)) {
          }
        } else {
          address += block->size;
        }
      } while (address < limit && blockAt(address)->isFree());
      return address < limit ? address : 0;
    }
  };
  struct Vertex;
  struct Line;
  hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
  hkArray<Vertex> m_vertices;
  hkArray<Line> m_lines;
  hkArray<Edge> m_edges;
  VPolygonCollection m_polys;
};

class hkcdPlanarGeometry;
namespace hkndPlanarSimplificationImpl {
struct PolyMtlPair {
  unsigned m_materialId;
  hkcdVertexGeometry::VPolygonId m_polygonId;
};
class Simplifier {
  hkcdPlanarGeometry &m_planarGeom;
  const hkcdVertexGeometry &m_vertexGeom;

public:
  void execute();
};
} // namespace hkndPlanarSimplificationImpl
using namespace hkndPlanarSimplificationImpl;
extern bool FUN_141ff0f50(const PolyMtlPair &, const PolyMtlPair &);
extern void FUN_141ff02d0(PolyMtlPair *, int, int,
                          bool (*)(const PolyMtlPair &, const PolyMtlPair &));
extern void FUN_141fef280(Simplifier *, const PolyMtlPair *, int, unsigned);
// src: PC_PDB_2019 0x141feec70
void Simplifier::execute() {
  typedef hkcdVertexGeometry::VPolygonId PolygonId;
  const hkcdVertexGeometry &geom = m_vertexGeom;
  const hkcdVertexGeometry::VPolygonCollection &polys = geom.m_polys;
  hkArray<PolyMtlPair> pairs;
  for (PolygonId id = polys.getNextPolygonId(PolygonId(0)); id.isValid();
       id = polys.getNextPolygonId(id)) {
    const hkcdVertexGeometry::VPolygon &polygon = polys.accessPolygon(id);
    PolyMtlPair &pair = pairs.expandOne();
    pair.m_materialId = polygon.m_materialId & 0x1fffffffu;
    pair.m_polygonId = id;
  }
  int count = pairs.getSize();
  if (count > 1)
    FUN_141ff02d0(pairs.begin(), 0, count - 1, FUN_141ff0f50);
  PolyMtlPair &sentinel = pairs.expandOne();
  sentinel.m_materialId = ~0u;
  sentinel.m_polygonId = PolygonId(0);
  int start = 0;
  unsigned material = ~0u;
  for (int i = 0; i <= count; ++i) {
    const PolyMtlPair &pair = pairs[i];
    if (material != pair.m_materialId) {
      FUN_141fef280(this, &pairs[start], i - start, material);
      material = pair.m_materialId;
      start = i;
    }
  }
}
}   // namespace f4m_141feec70

// @f4 0x141feef00
namespace f4m_141feef00 {
using hkcdPlanarGeometryPrimitives::PlaneId;

namespace hkcdPlanarGeometryPrimitives
{
template <int NumIdBits>
class Collection : public hkReferencedObject
{
public:
    void clear();

protected:
    enum { PAYLOAD_MASK = (1u << (NumIdBits + 1)) - 1 };
    hkArray<hkUint32> m_storage;
    hkUint32 m_usedFreeLists;
    int m_freeListSizes[NumIdBits - 2];
    hkUint32 m_freeLists[NumIdBits - 2][32];
};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    struct Polygon
    {
        hkUint32 m_material;
        hkUint32 m_positiveCell;
        hkUint32 m_negativeCell;
        hkUint32 m_supportPlane;

        PlaneId getSupportPlaneId() const { return PlaneId(m_supportPlane & PAYLOAD_MASK); }
    };

    const Polygon& getPolygon(PolygonId id) const
    {
        return *reinterpret_cast<const Polygon*>(&m_storage[static_cast<int>(id.value())]);
    }
};

typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    void appendGeometryPolygons(const hkcdPlanarGeometry& source, const hkArray<PolygonId>& sourceIds,
                                bool flipPolygons, hkArray<PolygonId>& appendedIds, int planeOffset);

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;

private:
    class VertexStorage;
    hkRefPtr<VertexStorage> m_vertices;
};

class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
    public:
        struct VPolygonIdDiscriminant;
        typedef hkHandle<hkUint32, 0, VPolygonIdDiscriminant> VPolygonId;

        PolygonId getSourcePolygonId(VPolygonId id) const
        {
            const hkUint32* polygon = &m_storage[static_cast<int>(id.value())];
            return PolygonId(polygon[1] & PAYLOAD_MASK);
        }
    };

    class VPolygonCollection : public VPolygonCollectionBase {};

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    struct Vertex;
    struct Line;
    struct Edge;
    hkArray<Vertex> m_vertices;
    hkArray<Line> m_lines;
    hkArray<Edge> m_edges;
    VPolygonCollection m_polygons;
};

typedef hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId VPolygonId;

class hkPseudoRandomGenerator
{
    hkUint32 m_seed;
    hkUint32 m_state;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    void clear();
    void buildTree2D(hkcdPlanarGeometry& geometry, hkPseudoRandomGenerator& random,
                     hkArray<PlaneId>& splitPlanes, const hkArray<PolygonId>& polygons,
                     hkcdPlanarEntityDebugger* debugger);
    unsigned int collapseIdenticalLabels();

private:
    class NodeStorage;
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    int m_rootNodeId;
};

class hkcdConvexCellsTree2D : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdPlanarGeometry> m_cellGeometry;
    hkRefPtr<hkcdPlanarGeometry> m_sourceGeometry;
    PlaneId m_supportPlane;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        T* const localMemory = m_localMemory;
        if (localMemory == this->begin()) {
            this->clear();
        }
        hkDeallocateStack(localMemory, m_initialCapacity);
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkAlgorithm
{
template <typename T>
class less
{
public:
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};

template <typename T, typename Compare>
void quickSortRecursive(T* values, int first, int last, Compare compare);

template <typename T>
__forceinline void quickSort(T* values, int count)
{
    const less<T> compare = {};
    if (count > 1) {
        quickSortRecursive(values, 0, count - 1, compare);
    }
}

template <typename T>
__forceinline int removeDuplicatesFromSortedList(T* values, int count)
{
    if (count == 0) {
        return 0;
    }

    int last = 0;
    for (int i = 1; i < count; ++i) {
        if (values[last] != values[i]) {
            values[++last] = values[i];
        }
    }
    return last + 1;
}
}

namespace hkndPlanarSimplificationImpl
{
struct EdgePolyPair
{
    hkUint32 m_edgeId;
    VPolygonId m_polygonId;
};

struct PolyMtlPair
{
    VPolygonId m_polygonId;
    hkUint32 m_materialId;
};

class Simplifier
{
public:
    bool buildSimplifyingSolidForBoundedGroup(hkcdPlanarSolid& solid, const hkArray<VPolygonId>& group,
                                              hkLocalArray<PolygonId>& sourceIds, PlaneId& supportPlane,
                                              unsigned int materialId);

protected:
    void collectBoundaryEdges(const hkArray<VPolygonId>& group, hkArray<EdgePolyPair>& edges);
    void extractBoundaryPlanes(PlaneId supportPlane, const hkArray<EdgePolyPair>& edges, hkArray<PlaneId>& planes);

    hkcdPlanarGeometry* m_geometry;
    const hkcdVertexGeometry* m_vertexGeometry;
    hkArray<EdgePolyPair> m_boundaryEdges;
    hkArray<PolyMtlPair> m_polygonMaterials;
    hkArray<PlaneId> m_boundaryPlanes;
    hkcdPlanarGeometry m_scratchGeometry;
    hkcdPlanarSolid m_scratchSolid;
    hkcdConvexCellsTree2D m_cellsTree;
    hkPseudoRandomGenerator m_random;
};

// src: PC_PDB_2019 0x141feef00
bool Simplifier::buildSimplifyingSolidForBoundedGroup(hkcdPlanarSolid& solid, const hkArray<VPolygonId>& group,
                                                      hkLocalArray<PolygonId>& sourceIds, PlaneId& supportPlane,
                                                      unsigned int)
{
    const hkcdPlanarGeometry* geometry = m_geometry;
    const hkcdVertexGeometry* vertexGeometry = m_vertexGeometry;
    const int count = group.getSize();
    const hkcdPlanarGeometryPolygonCollection& polygons = *geometry->m_polygons.val();

    hkArray<EdgePolyPair>& boundaryEdges = m_boundaryEdges;
    boundaryEdges.setSize(0);
    collectBoundaryEdges(group, boundaryEdges);
    if (boundaryEdges.getSize() == 0) {
        return false;
    }

    hkLocalArray<PolygonId> scratchIds(count);
    scratchIds.reserve(count);
    scratchIds.setSizeUnchecked(count);
    for (int i = count - 1; i >= 0; --i) {
        const PolygonId id = vertexGeometry->m_polygons.getSourcePolygonId(group[i]);
        const hkcdPlanarGeometryPolygonCollection::Polygon& polygon = polygons.getPolygon(id);
        sourceIds[i] = id;
        supportPlane = polygon.getSupportPlaneId();
    }

    hkArray<PlaneId>& boundaryPlanes = m_boundaryPlanes;
    boundaryPlanes.setSize(0);
    extractBoundaryPlanes(supportPlane, boundaryEdges, boundaryPlanes);
    const int numPlanes = boundaryPlanes.getSize();
    hkAlgorithm::quickSort(reinterpret_cast<hkUint32*>(boundaryPlanes.begin()), numPlanes);
    const int uniquePlanes = hkAlgorithm::removeDuplicatesFromSortedList(boundaryPlanes.begin(), numPlanes);
    boundaryPlanes.setSize(uniquePlanes);

    m_scratchGeometry.m_polygons->clear();
    solid.clear();
    m_cellsTree.m_cellGeometry->m_polygons->clear();
    m_scratchGeometry.appendGeometryPolygons(*m_geometry, sourceIds, false, scratchIds, 0);
    solid.buildTree2D(m_scratchGeometry, m_random, boundaryPlanes, scratchIds, m_scratchGeometry.m_debugger.val());
    solid.collapseIdenticalLabels();
    return true;
}
}
}   // namespace f4m_141feef00
