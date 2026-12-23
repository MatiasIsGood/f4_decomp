// src/f4staging/f4blk_141fd0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fd6980
namespace f4m_141fd6980 {
static const unsigned payloadMask = 0x1fffffff;
static const unsigned endPayload = 0x20000000;

static inline void setPayload(unsigned &word, unsigned value) {
    word = (word & ~payloadMask) | (value & payloadMask);
}
struct BoundaryCell {
    unsigned m_userData, m_flags, m_polygons[6];
};
struct BoundaryPolygon {
    unsigned m_materialId, m_posCellId, m_negCellId, m_supportId;
    enum { POLY_SURFACE_INVALID = 4 };
    void setBoundaryConnectivity(unsigned positive) {
        m_posCellId &= ~payloadMask;
        m_negCellId &= ~payloadMask;
        m_materialId &= ~payloadMask;
        m_posCellId |= (positive & payloadMask);
        m_materialId |= (POLY_SURFACE_INVALID & payloadMask);
    }
    struct Boundary {
        unsigned plane, vertex;
    } m_bounds[4];
};
struct PrimitiveCollection : hkReferencedObject {
    hkArray<unsigned> m_storage;
};
extern unsigned FUN_141f18920(PrimitiveCollection *self, unsigned &allocSizeOut);
struct hkcdConvexCellsCollection : PrimitiveCollection {
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;

    CellId allocBoundaryCell() {
        unsigned words = 8;
        CellId id(FUN_141f18920(this, words));
        BoundaryCell *cell = reinterpret_cast<BoundaryCell *>(&m_storage[id.value()]);
        cell->m_flags = 0;
        cell->m_polygons[5] |= endPayload;
        return id;
    }
};
struct hkcdPlanarGeometryPolygonCollection : PrimitiveCollection {
    struct PolygonIdDiscriminant;
    typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
    BoundaryPolygon &accessPolygon(const PolygonId &id) {
        return *reinterpret_cast<BoundaryPolygon *>(&m_storage[id.value()]);
    }
    PolygonId allocQuad(int plane) {
        unsigned words = 12;
        PolygonId id(FUN_141f18920(this, words));
        BoundaryPolygon *poly = reinterpret_cast<BoundaryPolygon *>(&m_storage[id.value()]);
        setPayload(poly->m_supportId, plane);
        setPayload(poly->m_materialId, 0);
        poly->m_bounds[3].vertex |= endPayload;
        return id;
    }
};
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
typedef hkcdConvexCellsCollection::CellId CellId;
class hkcdPlanarEntity : public hkReferencedObject {
    void *m_debugger;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity {
    void *m_planes;

  public:
    hkcdPlanarGeometryPolygonCollection *m_polys;
    void computePolygonApproxVertices(const PolygonId &);
    BoundaryPolygon *accessPolygon(const PolygonId &id) { return &m_polys->accessPolygon(id); }
    PolygonId addBoundaryQuad(int face) {
        PolygonId id = m_polys->allocQuad(face);
        BoundaryPolygon *poly = accessPolygon(id);
        for (int i = 0; i < 4; ++i)
            setPayload(poly->m_bounds[i].vertex, payloadMask);
        return id;
    }
};
class hkcdConvexCellsTree3D : public hkcdPlanarEntity {
    hkcdConvexCellsCollection *m_cells;
    hkcdPlanarGeometry *m_mesh;
    PolygonId m_boundingPolys[6];
    bool m_buildCellConnectivity;

  public:
    CellId createBoundaryCell();
};

// src: PC_PDB_2019 0x141fd6980
CellId hkcdConvexCellsTree3D::createBoundaryCell() {
    const CellId cellId = m_cells->allocBoundaryCell();
    BoundaryCell *cell = reinterpret_cast<BoundaryCell *>(&m_cells->m_storage[cellId.value()]);
    hkIntVector polyBounds[6];
    polyBounds[0].set(3, 5, 2, 4);
    polyBounds[1].set(3, 4, 2, 5);
    polyBounds[2].set(5, 1, 4, 0);
    polyBounds[3].set(5, 0, 4, 1);
    polyBounds[4].set(3, 0, 2, 1);
    polyBounds[5].set(3, 1, 2, 0);
    for (int i = 0; i < 6; ++i) {
        const PolygonId polyId = m_mesh->addBoundaryQuad(i);
        m_boundingPolys[i] = polyId;
        setPayload(cell->m_polygons[i], polyId.value());
        BoundaryPolygon *poly = m_mesh->accessPolygon(m_boundingPolys[i]);
        if (m_buildCellConnectivity)
            poly->setBoundaryConnectivity(cellId.value());
        for (int j = 0; j < 4; ++j)
            setPayload(poly->m_bounds[j].plane, polyBounds[i].getU32(j));
        m_mesh->computePolygonApproxVertices(m_boundingPolys[i]);
    }
    return cellId;
}
}   // namespace f4m_141fd6980

// @f4 0x141fd6d30
namespace f4m_141fd6d30 {
// Havok: collects the ids of all solid leaf cells of a convex cell tree.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T& operator[](int i) const { return m_data[i]; }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename T, T INVALID, typename Discriminant>
struct hkHandle {
    hkHandle() {}
    explicit hkHandle(T value) : m_value(value) {}

    T value() const { return m_value; }
    bool isValid() const { return m_value != INVALID; }

    T m_value;  // src: reasoned name
};

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok
    int16_t m_referenceCount;    // src: Havok
};

// src: Havok (class name)
class hkcdConvexCellsCollection : public hkReferencedObject {
public:
    // src: Havok (class name)
    struct CellIdDiscriminant;
    typedef hkHandle<uint32_t, 0, CellIdDiscriminant> CellId;

    enum {
        FREE_BLOCK_FLAG = 0x80000000,   // src: reasoned name
        LAST_WORD_FLAG = 0x40000000,    // src: reasoned name
        LEAF_FLAG = 2,                  // src: reasoned name
        SOLID_BIT = 2                   // src: reasoned name
    };

    // src: Havok (class name)
    struct Cell {
        uint32_t isLeaf() const { return m_flags & LEAF_FLAG; }  // src: reasoned name
        uint8_t getLabel() const { return uint8_t(m_flags >> SOLID_BIT); }  // src: reasoned name

        uint32_t m_header;  // src: reasoned name
        uint32_t m_flags;   // src: reasoned name
    };

    // src: reasoned name
    const Cell& getCell(CellId cellId) const
    {
        return reinterpret_cast<const Cell&>(m_storage[cellId.value()]);
    }

    // src: reasoned name
    CellId getNextCellId(CellId prevCellId) const
    {
        uint32_t id = prevCellId.value();
        const uint32_t endId = m_storage.getSize() - 4;
        do {
            const uint32_t* block = &m_storage[id];
            if ((block[0] & FREE_BLOCK_FLAG) == 0) {
                while ((m_storage[id++] & LAST_WORD_FLAG) == 0) {
                }
            } else {
                id += block[2];
            }
        } while (id < endId && (m_storage[id] & FREE_BLOCK_FLAG));
        return CellId(id < endId ? id : 0);
    }

    // src: reasoned name
    CellId getFirstCellId() const { return getNextCellId(CellId(0)); }

    hkArray<uint32_t> m_storage;  // src: reasoned name
};

// src: Havok (class name)
class hkcdConvexCellsTree3D : public hkReferencedObject {
public:
    typedef hkcdConvexCellsCollection::CellId CellId;
    typedef hkcdConvexCellsCollection::Cell Cell;

    // src: PC_PDB_2019 0x141fd6d30
    void collectSolidCells(hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut) const;

    uint64_t unk10;
    hkcdConvexCellsCollection* m_cells;  // src: reasoned name
};

// src: PC_PDB_2019 0x141fd6d30
void hkcdConvexCellsTree3D::collectSolidCells(hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut) const
{
    for (CellId cellId = m_cells->getFirstCellId(); cellId.isValid(); cellId = m_cells->getNextCellId(cellId)) {
        const Cell& cell = m_cells->getCell(cellId);
        if (cell.isLeaf() && (cell.getLabel() & 1)) {
            cellIdsOut.pushBack(cellId);
        }
    }
}
}   // namespace f4m_141fd6d30
