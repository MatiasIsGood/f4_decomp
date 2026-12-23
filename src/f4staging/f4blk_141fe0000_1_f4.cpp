// src/f4staging/f4blk_141fe0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fe19f0
namespace f4m_141fe19f0 {
struct hkBitFieldStorage {
    hkArray<unsigned> m_words;
    int m_numBits;
    explicit __forceinline hkBitFieldStorage(int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits) {
        m_words.setSize((numBits + 31) >> 5);
    }
};
class hkBitField : public hkBitFieldStorage {
public:
    explicit __forceinline hkBitField(int numBits) : hkBitFieldStorage(numBits) {
        hkString::memSet4(m_words.begin(), 0, m_words.getSize());
    }
    void set(int i) { m_words[i >> 5] |= 1u << (i & 31); }
    int get(int i) const { return (m_words[i >> 5] >> (i & 31)) & 1; }
};
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntity : public hkReferencedObject {
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
    typedef hkHandle<unsigned, 0xffffffffu, struct EdgeIdDiscriminant> EdgeId;
    typedef hkHandle<unsigned, 0, struct VPolygonIdDiscriminant> VPolygonId;
    enum { FLIPPED_EDGE_FLAG = 1 << 28, EDGE_ID_MASK = 0x1fffffff };
    struct VPolygon {
        unsigned m_materialId, m_userData;
        EdgeId getBoundaryEdgeId(int i) const {
            return EdgeId((&m_userData)[1 + i] & EDGE_ID_MASK);
        }
        void setBoundaryEdgeId(int i, EdgeId edge) {
            unsigned& entry = (&m_userData)[1 + i];
            entry = (entry & 0xe0000000u) | (edge.valueUnchecked() & EDGE_ID_MASK);
        }
    };
    struct Edge {
        hkIntVector m_data;
        void set(int start, int end, int line, int id) {
            hkIntVector value;
            value.set(start, end, line, id);
            m_data.setSortS32<2, HK_SORT_ASCENDING>(value);
        }
    };
    struct VPolygonCollection : public hkReferencedObject {
        hkArray<unsigned> m_storage;

        struct Block {
            unsigned previousBlock, nextBlock, size;
            bool isFree() const { return previousBlock >> 31; }
        };
        const Block* blockAt(unsigned address) const {
            return reinterpret_cast<const Block*>(&m_storage[int(address)]);
        }
        VPolygon& accessPolygon(VPolygonId polygon) {
            return *reinterpret_cast<VPolygon*>(&m_storage[polygon.value()]);
        }
        VPolygonId getNextPolygonId(VPolygonId polygon) const { return VPolygonId(next(polygon.valueUnchecked())); }
        unsigned next(unsigned address) const {
            const unsigned limit = m_storage.getSize() - 4;
            do {
                const Block* block = blockAt(address);
                if (!block->isFree()) {
                    while (!(m_storage[address++] & 0x40000000u)) {}
                } else {
                    address += block->size;
                }
            } while (address < limit && blockAt(address)->isFree());
            return address < limit ? address : 0;
        }
        int numBoundaryEdges(VPolygonId id) const {
            const unsigned* edges = &m_storage[id.value() + 1];
            int count = 0;
            while (!(edges[count++] & 0x20000000u)) {}
            return count - 1;
        }
    };
    struct Vertex;
    struct Line;
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex> m_vertices;
    hkArray<Line> m_lines;
    hkArray<Edge> m_edges;
    VPolygonCollection m_polys;
    void remapVertices(const hkArray<int>& remapTable);
};

// src: PC_PDB_2019 0x141fe19f0
void hkcdVertexGeometry::remapVertices(const hkArray<int>& remapTable)
{
    const int numEdges = m_edges.getSize();
    hkBitField flippedEdges(numEdges);
    for (int i = numEdges - 1; i >= 0; --i) {
        Edge& edge = m_edges[i];
        int start = remapTable[edge.m_data.getComponent<0>()];
        int end = remapTable[edge.m_data.getComponent<1>()];
        edge.set(start, end, edge.m_data.getComponent<2>(), i);
        if (edge.m_data.getComponent<0>() != start) flippedEdges.set(i);
    }
    for (VPolygonId id = m_polys.getNextPolygonId(VPolygonId(0)); id.isValid(); id = m_polys.getNextPolygonId(id)) {
        VPolygon& poly = m_polys.accessPolygon(id);
        for (int i = m_polys.numBoundaryEdges(id) - 1; i >= 0; --i) {
            EdgeId edgeId = poly.getBoundaryEdgeId(i);
            unsigned edge = edgeId.value();
            int index = edgeId.valueUnchecked() & ~FLIPPED_EDGE_FLAG;
            if (flippedEdges.get(index)) {
                unsigned flipped = index | (~edge & FLIPPED_EDGE_FLAG);
                poly.setBoundaryEdgeId(i, EdgeId(flipped));
            }
        }
    }
}
}   // namespace f4m_141fe19f0
