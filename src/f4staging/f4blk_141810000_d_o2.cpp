// src/f4staging/f4blk_141810000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14181d1a0
namespace f4m_14181d1a0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* FUN_14181d1a0(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace f4m_14181d1a0

// @f4 0x14181d1e0
namespace f4m_14181d1e0 {
struct hkVector4f { float v[4]; };
struct hkContainerHeapAllocator;
template <class T, class A> class hkArray { public: T* m_data; int m_size; int m_capacityAndFlags; };

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class TYPE> TYPE* _bufAlloc(int& reqNumInOut);
};

// src: PC_PDB_2019 0x14181d1e0
template <>
hkArray<hkVector4f, hkContainerHeapAllocator>* hkMemoryAllocator::_bufAlloc<hkArray<hkVector4f, hkContainerHeapAllocator> >(int& reqNumInOut)
{
	const int SIZE_ELEM = sizeof(hkArray<hkVector4f, hkContainerHeapAllocator>);
	int n = reqNumInOut * SIZE_ELEM;
	void* p = bufAlloc(n);
	reqNumInOut = n / SIZE_ELEM;
	return static_cast<hkArray<hkVector4f, hkContainerHeapAllocator>*>(p);
}
}   // namespace f4m_14181d1e0

// @f4 0x14181d220
namespace f4m_14181d220 {
// src: PC_PDB_2019 0x14181d220
// The 2019 PDB name for this address is hkMemoryAllocator::_bufAlloc<hkSphere>.

// The sphere the allocation is made for.
struct hkSphere
{
    float m_values[4]; // 0x00
};

// The engine's allocator, whose vtable entry takes a size request.
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Alloc(int* pBytes); // slot 3
};

// Allocates room for count spheres and corrects count to the number of
// spheres the allocator actually granted.
hkSphere* FUN_14181d220(hkMemoryAllocator& alloc, int& count)
{
    int bytes = count * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    count = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace f4m_14181d220

// @f4 0x14181d260
namespace f4m_14181d260 {
// src: PC_PDB_2019 0x14181d260

void __cdecl f4_14181d260(uint32_t* arr, int count) {
    if (count <= 1) {
        return;
    }
    uint32_t* loStack[64];
    uint32_t* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = arr + (count - 1);

    do {
        uint32_t* lo = loStack[sp];
        uint32_t* hi = hiStack[sp];
        for (;;) {
            uint32_t* i = lo;
            uint32_t* j = hi;
            uint32_t pivot = lo[(hi - lo) >> 1];
            do {
                while (*i < pivot) {
                    ++i;
                }
                while (pivot < *j) {
                    --j;
                }
                if (j >= i) {
                    if (j != i) {
                        uint32_t tmp = *j;
                        *j = *i;
                        *i = tmp;
                    }
                    --j;
                    ++i;
                }
            } while (i <= j);

            if (lo < j) {
                if (i < hi) {
                    if ((hi - i) > (j - lo)) {
                        loStack[sp] = i;
                        hiStack[sp] = hi;
                        ++sp;
                        hi = j;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = j;
                        ++sp;
                        lo = i;
                    }
                    continue;
                }
                hi = j;
                continue;
            }
            if (i < hi) {
                lo = i;
                continue;
            }
            break;
        }
        --sp;
    } while (sp >= 0);
}
}   // namespace f4m_14181d260

// @f4 0x14181d650
namespace f4m_14181d650 {
class hkFourTransposedPointsf;

class hkGeometryProcessing {
public:
  static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f &a, const hkVector4f &b,
                                                        const hkVector4f &c, const hkVector4f &d) {
    hkMatrix3f m;
    m.getColumn<0>().setSub(b, a);
    m.getColumn<1>().setSub(c, a);
    m.getColumn<2>().setSub(d, a);
    return m.getDeterminant();
  }
};

namespace hkgpTopology {
template <class Derived, class Vertex, class Triangle, class VertexRef> struct Edge {
  Triangle *m_triangle;
  unsigned m_index;
  int index() const { return static_cast<int>(m_index); }
  static unsigned nextIndex(unsigned i) { return (9 >> (2 * i)) & 3; }
  static unsigned prevIndex(unsigned i) { return (18 >> (2 * i)) & 3; }
  VertexRef start() const { return m_triangle->vertex(index()); }
  VertexRef end() const { return m_triangle->vertex(nextIndex(m_index)); }
  VertexRef apex() const { return m_triangle->vertex(prevIndex(m_index)); }
  Derived previous() const { return Derived(m_triangle, prevIndex(m_index)); }
  Derived next() const { return Derived(m_triangle, nextIndex(m_index)); }
  hkUlong packedLink() const { return m_triangle->m_links[index()]; }
  Derived across() const { return Derived(packedLink()); }
  Derived self() const { return Derived(m_triangle, m_index); }
  hkUlong id() const { return hkUlong(m_triangle) + m_index; }
  template <class Action> bool applyFan(Action &action) const;
};
} // namespace hkgpTopology

class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    Vertex *vertex(int i) const { return m_vertices[i]; }
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
    Edge(Triangle *face, unsigned corner) {
      m_triangle = face;
      m_index = corner;
    }
    explicit Edge(hkUlong packed) {
      m_index = unsigned(packed & 3);
      m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    }
  };
  struct PositionAsTransform {};
  template <class Transform> struct FanVolume;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs,
        m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  __forceinline hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>(reinterpret_cast<const unsigned *>(v.m_x));
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};

template <class Transform> struct hkgpConvexHullImpl::FanVolume {
  hkgpConvexHullImpl *m_hull;
  float m_volume;

  __forceinline bool operator()(Edge edge) {
    const hkVector4f origin = m_hull->worldPosition(*edge.end());
    const hkVector4f start = m_hull->worldPosition(*edge.start());
    const hkVector4f apex = m_hull->worldPosition(*edge.apex());
    const hkVector4f oppositeApex = m_hull->worldPosition(*edge.across().apex());
    const hkSimdFloat32 volume =
        hkGeometryProcessing::tetrahedronVolume6(origin, start, apex, oppositeApex);
    m_volume += volume.getReal();
    return true;
  }
};

typedef hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex,
                           hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>
    HullEdge;
typedef hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform> HullFanVolume;

// src: PC_PDB_2019 0x14181d650
template <> template <> bool HullEdge::applyFan<HullFanVolume>(HullFanVolume &action) const {
  const auto start = self();
  auto edge = start;
  do {
    if (!action(edge))
      return false;
    const hkUlong link = edge.previous().packedLink();
    const unsigned corner = unsigned(link) & 3;
    const auto face = reinterpret_cast<hkgpConvexHullImpl::Triangle *>(link & ~hkUlong(3));
    edge = hkgpConvexHullImpl::Edge(face, corner);
    if (!face)
      break;
    if (hkUlong(face) + corner == start.id())
      return true;
  } while (true);

  // At a boundary, visit the remaining triangles from the other direction.
  edge = start.across().next();
  while (edge.m_triangle) {
    if (!action(edge))
      return false;
    edge = edge.across().next();
  }
  return true;
}
}   // namespace f4m_14181d650

// @f4 0x14181da80
namespace f4m_14181da80 {
// src: Havok 2014.1.0 SDK
class hkgpTopology {
public:
    typedef uintptr_t Uid;
    template<class T> static void unpackUid(Uid id, T*& triangle, unsigned& index) {
        index = unsigned(id & 3);
        triangle = reinterpret_cast<T*>(id & ~Uid(3));
    }
    template<class EDGE, class VERTEX, class TRIANGLE, class VERTEX_MEMBER>
    struct Edge {
        TRIANGLE* m_triangle;
        unsigned m_index;

        Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        static unsigned ip1mod3(unsigned i) { return (9 >> (i << 1)) & 3; }
        static unsigned ip2mod3(unsigned i) { return (18 >> (i << 1)) & 3; }
        EDGE self() const { return EDGE(m_triangle, m_index); }
        EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }
        EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }
        EDGE link() const { return EDGE(m_triangle->link(m_index)); }
        EDGE turnCw() const { return prev().link(); }
        EDGE turnCcw() const { return link().next(); }
        VERTEX_MEMBER& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        Uid uid() const { return reinterpret_cast<Uid>(m_triangle) + m_index; }
        bool isValid() const { return m_triangle != 0; }
        bool operator!=(const EDGE& e) const { return uid() != e.uid(); }
        template<class FNC> bool applyFan(FNC& fnc) const;
    };
};



class hkgpConvexHullImpl {
public:
    struct Vertex {
        Vertex* m_next;
        Vertex* m_prev;
        float m_source[4];
        float m_position[4];
    };

    // src: Havok 2014.1.0 SDK
    struct Triangle {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkgpTopology::Uid m_links[3];
        Vertex*& vertex(int i) { return m_vertices[i]; }
        hkgpTopology::Uid& link(int i) { return m_links[i]; }
    };

    struct Edge;
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> EdgeBase;
    struct Edge : EdgeBase {
        Edge(Triangle* t, unsigned i) : EdgeBase(t, i) {}
        Edge(const hkgpTopology::Uid& id) : EdgeBase(id) {}
    };

    struct FanIncrementAndCheck {
        bool m_visited;
        bool operator()(const Edge& edge) {
            float& count = edge.end()->m_position[3];
            count += 1.0f;
            if (count > 1.0f)
                m_visited = true;
            return true;
        }
    };
};

// src: PC_PDB_2019 0x14181da80
// src: Havok 2014.1.0 SDK
template<> template<>
bool hkgpConvexHullImpl::EdgeBase::applyFan(hkgpConvexHullImpl::FanIncrementAndCheck& fnc) const {
    hkgpConvexHullImpl::Edge base(self());
    hkgpConvexHullImpl::Edge curr(base);
    do {
        if (!fnc(curr))
            return false;
        curr = curr.turnCw();
    } while (curr.isValid() && curr != base);
    if (!curr.isValid()) {
        curr = base.turnCcw();
        while (curr.isValid()) {
            if (!fnc(curr))
                return false;
            curr = curr.turnCcw();
        }
    }
    return true;
}
}   // namespace f4m_14181da80
