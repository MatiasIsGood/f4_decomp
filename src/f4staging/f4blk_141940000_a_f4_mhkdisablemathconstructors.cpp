// src/f4staging/f4blk_141940000_a_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14194a560
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14194a560 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase
{
	struct Triangle;

	struct Vertex
	{
		Vertex*		m_next;
		Vertex*		m_prev;
		void*		m_reserved[2];
		hkVector4f	m_position;
		hkVector4f	m_normal;
	};

	struct Edge
	{
		Edge() {}
		Edge(Triangle* t, int index) : m_triangle(t), m_index(index) {}

		Triangle*	m_triangle;
		int			m_index;
	};

	struct Triangle
	{
		Triangle*	next() const { return m_next; }
		Vertex*		vertex(int i) const { return m_vertices[i]; }
		Triangle*	link(int i) const { return (Triangle*)(m_links[i] & ~(hkUlong)3); }

		Triangle*	m_next;
		Triangle*	m_prev;
		Vertex*		m_vertices[3];
		hkUlong		m_links[3];
		hkVector4f	m_plane;
	};
};

// Function-local static Edge shared by the mesh queries (an invalid edge) and its init guard.
extern hkgpMeshBase::Edge DAT_145b07e60;
extern unsigned int DAT_145b07e70;

struct NearestFeaturePolicy
{
	NearestFeaturePolicy() : m_triangle(0) { m_normal.setZero(); }

	hkVector4f					m_normal;
	hkVector4f					m_barycentric;
	hkgpMeshBase::Triangle*		m_triangle;
};

struct hkGeometryProcessing
{
	static hkSimdFloat32 __cdecl squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& normal, hkVector4f* barycentric);
};

// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::closest<hkcdDynamicTree::Tree<DynamicStoragePtr>,NearestFeaturePolicy>
hkSimdFloat32 FUN_141959630(const void* tree, const hkVector4f& x, NearestFeaturePolicy& policy, const hkSimdFloat32& maxDistance);

class hkgpMesh
{
public:
	struct Location
	{
		struct Region
		{
			enum Type { NONE, TRIANGLE, EDGE, VERTEX };
			Region() {}
			Region(Type type, const hkgpMeshBase::Edge& feature) : m_type(type), m_feature(feature) {}
			Type				m_type;
			hkgpMeshBase::Edge	m_feature;
		};

		hkVector4f		m_normal;
		hkVector4f		m_pseudoNormal;
		hkVector4f		m_coordinates;
		hkVector4f		m_projection;
		hkSimdFloat32	m_squaredDistance;
		hkSimdFloat32	m_inside;
		Region			m_region;
	};

	void locate(const hkVector4f& x, Location& location, hkBool useTree) const;

	void*						m_reserved0[6];
	hkgpMeshBase::Triangle*		m_triangles;
	void*						m_reserved1;
	const void*					m_iconvexoverlap;
	void*						m_trianglesTree;
	hkArray<hkVector4f>			m_randSamples;
	hkArray<hkVector4f>			m_planes;
	hkArray<hkgpMeshBase::Triangle*>	m_planeRoots;
	void*						m_convexHull;
	bool						m_hasErrors;
	bool						m_hasPerVertexNormals;
	hkReal						m_epsMinEdgeSqLength;
	hkReal						m_epsMinTwiceTriangleArea;
};

static inline hkBool tryTree(const hkgpMesh* mesh, hkBool useTree, const hkVector4f& x, NearestFeaturePolicy& nfp, hkSimdFloat32& minDistance, const hkSimdFloat32& maxDist)
{
	if (useTree) { minDistance = FUN_141959630(mesh->m_trianglesTree, x, nfp, maxDist); return true; }
	return false;
}

// src: PC_PDB_2019 0x14194a560
void hkgpMesh::locate(const hkVector4f& x, Location& location, hkBool useTree) const
{
	if (!m_hasPerVertexNormals)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "assignVertexNormals not called";
		if (hkError::messageError(0x672b48d7, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 969))
		{
			__debugbreak();
		}
	}

	// Q14: zero vector made first, compared against the coordinates below
	hkVector4f zero; zero.setZero();
	NearestFeaturePolicy nfp;
	hkSimdFloat32 minDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	if (tryTree(this, useTree, x, nfp, minDistance, hkSimdFloat32::getConstant<HK_QUADREAL_MAX>()))
	{
	}
	else
	{
		for (hkgpMeshBase::Triangle* t = m_triangles; t; t = t->next())
		{
			hkVector4f normal, barycentric;
			const hkVector4f vertices[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
			const hkSimdFloat32 distanceSquared = hkGeometryProcessing::squaredDistanceFromPointToTriangle(x, vertices[0], vertices[1], vertices[2], normal, &barycentric);
			if (distanceSquared.isLess(minDistance))
			{
				nfp.m_triangle = t;
				nfp.m_normal = normal;
				nfp.m_barycentric = barycentric;
				minDistance = distanceSquared;
			}
		}
	}

	hkSimdFloat32 absDistance; absDistance.setAbs(minDistance);
	const hkVector4fComparison isZero = absDistance.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 squaredDistance = minDistance;
	squaredDistance.zeroIfTrue(isZero);

	location.m_pseudoNormal.setZero();
	if (nfp.m_triangle)
	{
		hkgpMeshBase::Triangle* t = nfp.m_triangle;
		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
		location.m_normal = nfp.m_normal;
		location.m_coordinates = nfp.m_barycentric;
		location.m_squaredDistance = squaredDistance;
		location.m_normal.normalizeIfNotZero<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();

		const hkgpMeshBase::Vertex* v0 = t->vertex(0);
		const hkgpMeshBase::Vertex* v1 = t->vertex(1);
		const hkgpMeshBase::Vertex* v2 = t->vertex(2);
		location.m_projection.setMul(t->vertex(0)->m_position, location.m_coordinates.getComponent<0>());
		location.m_projection.addMul(t->vertex(1)->m_position, location.m_coordinates.getComponent<1>());
		location.m_projection.addMul(t->vertex(2)->m_position, location.m_coordinates.getComponent<2>());
		// Q14: region mask taken after the projection
		const int mask = location.m_coordinates.notEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>();

		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		location.m_pseudoNormal = t->m_plane;
		location.m_region = Location::Region(Location::Region::TRIANGLE, hkgpMeshBase::Edge(t, 0));

		switch (mask)
		{
		case hkVector4ComparisonMask::MASK_Z:
			location.m_pseudoNormal = v2->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 2));
			break;
		case hkVector4ComparisonMask::MASK_Y:
			location.m_pseudoNormal = v1->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 1));
			break;
		case hkVector4ComparisonMask::MASK_YZ:
			if (hkgpMeshBase::Triangle* n = t->link(1)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 1));
			break;
		case hkVector4ComparisonMask::MASK_X:
			location.m_pseudoNormal = v0->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 0));
			break;
		case hkVector4ComparisonMask::MASK_XZ:
			if (hkgpMeshBase::Triangle* n = t->link(2)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 2));
			break;
		case hkVector4ComparisonMask::MASK_XY:
			if (hkgpMeshBase::Triangle* n = t->link(0)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 0));
			break;
		case hkVector4ComparisonMask::MASK_XYZ:
			if (location.m_squaredDistance.isEqualZero()) location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
			break;
		default:
			break;
		}

		if (!location.m_normal.dot<3>(location.m_pseudoNormal).isGreaterZero())
		{
			location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
		}
	}
	else
	{
		location.m_normal.setZero();
		location.m_coordinates.setZero();
		location.m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		location.m_region.m_type = Location::Region::NONE;
		if (!(DAT_145b07e70 & 1))
		{
			DAT_145b07e70 |= 1;
			DAT_145b07e60.m_triangle = 0;
			DAT_145b07e60.m_index = 0;
		}
		location.m_region.m_feature = DAT_145b07e60;
	}
}
}   // namespace f4m_14194a560
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194ae40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14194ae40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

        struct Item
        {
            T m_data;
            Pool* m_pool;
        };

        struct Pool
        {
            Item m_items[PoolSize];
            Item* m_free;
            Pool* m_prev;
            Pool* m_next;
            int m_used;
        };

        T* allocate(const T& x)
        {
            Pool* pool = m_firstPool;
            if (!pool || !pool->m_free) pool = allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                pool->m_used++;
                new (&item->m_data) T(x);
                return &item->m_data;
            }
            return 0;
        }

    private:
        Pool* allocateNewPool();
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            T* next() const { return (m_next); }
            T* prev() const { return (m_prev); }

            Item() {}
            Item(const Item&) {}
            T* m_next;
            T* m_prev;
        };

        T* getFirst() const { return (m_used); }

        T* allocate(const T& x)
        {
            T* item = m_allocator.allocate(x);
            if (item)
            {
                item->m_prev = 0;
                item->m_next = m_used;
                if (m_used) m_used->m_prev = item;
                m_numUsed++;
                m_used = item;
            }
            return (item);
        }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        VERTEX& vertex(int i) { return (m_vertices[i]); }
        Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpMeshBase
{
    struct BaseVertex
    {
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, BaseVertex>
    {
        hkVector4 m_source;
        hkVector4 m_position;
        hkVector4 m_normal;
        hkVector4 m_data;
        int m_refs;
        int m_tag;
    };

    struct BaseTriangle
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkVector4 m_plane;
        int m_partId;
        int m_tag;      // src: reasoned (copied with the triangle; meaning not seen here)
        int m_marker;   // src: reasoned
        void* m_userData[2];  // src: reasoned (two pointer-sized fields at 0x60)
    };

    struct Edge
    {
        typedef Triangle tTriangle;
        typedef hkUlong Uid;
        Edge() {}
        Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        // Q14: the uid by value, index decoded first, as in the verified hkgpMesh Edge (0x141949820)
        Edge(Uid id) { m_index = (int)(id & 3); m_triangle = (Triangle*)(id & ~(hkUlong)3); }
        Edge link() const { return (Edge(m_triangle->link(m_index))); }
        Uid uid() const { return (hkUlong)m_triangle + (unsigned int)m_index; }
        Triangle* triangle() const { return (m_triangle); }
        bool isValid() const { return (triangle() != 0); }
        void bind(const Edge& edge) const
        {
            m_triangle->link(m_index) = edge.uid();
            if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
        }
    private:
        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle>
{
public:
    void append(hkgpMesh* other);
    void invalidateConvexHull();
};

// Q14: the game calls this instance's kept copy (0x1419657d0) while it inlines the vertex list's allocate;
// declared here, not defined, so it stays a call.
template <>
hkgpMeshBase::Triangle* hkgpMesh::TriangleList::allocate(const hkgpMeshBase::Triangle& x);

// src: PC_PDB_2019 0x14194ae40
void hkgpMesh::append(hkgpMesh* other)
{
    hkMap<hkUlong, hkUlong> vmap;
    hkMap<hkUlong, hkUlong> emap;
    for (Vertex* v = other->m_vertices.getFirst(); v; v = v->next())
    {
        vmap.insert((hkUlong)v, (hkUlong)m_vertices.allocate(*v));
    }
    for (Triangle* t = other->m_triangles.getFirst(); t; t = t->next())
    {
        Triangle* nt = m_triangles.allocate(*t);
        for (int i = 0; i < 3; ++i)
        {
            nt->vertex(i) = (Vertex*)vmap.getWithDefault((hkUlong)nt->vertex(i), 0);
        }
        for (int i = 0; i < 3; ++i)
        {
            Edge te(t, i);
            Edge ne(nt, i);
            // Q14: the link read through ne.link() at the test and again for the key (the game tests the raw link with
            // test reg,-4 and decodes it after); a named link Edge decodes it before the test.
            if (ne.link().isValid())
            {
                Edge le(emap.getWithDefault(ne.link().uid(), 0));
                if (le.isValid())
                {
                    emap.remove(te.uid());
                    ne.bind(le);
                }
                else
                {
                    emap.insert(te.uid(), ne.uid());
                }
            }
        }
    }
    invalidateConvexHull();
}
}   // namespace f4m_14194ae40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
