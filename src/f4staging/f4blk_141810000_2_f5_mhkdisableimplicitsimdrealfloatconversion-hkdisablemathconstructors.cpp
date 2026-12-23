// src/f4staging/f4blk_141810000_2_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new.h>
#include "hkPlanarPrelude.h"

// @f4 0x141812ea0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141812ea0 {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1

// src: Havok 2014.1.0 SDK, hkLocalBuffer.h
template <typename ElementType>
class hkFixedArray
{
public:
	__forceinline ElementType& operator[](int position) { return m_data.val()[position]; }
	__forceinline const ElementType& operator[](int position) const { return m_data.val()[position]; }
	__forceinline ElementType* begin() { return m_data.val(); }
	__forceinline const ElementType* begin() const { return m_data.val(); }

protected:
	__forceinline hkFixedArray() {}

	hkPadSpu<ElementType*> m_data;
	hkPadSpu<int> m_size;
};

// src: Havok 2014.1.0 SDK, hkLocalBuffer.h
template <typename ElementType>
class hkLocalBuffer : public hkFixedArray<ElementType>
{
public:
	__forceinline hkLocalBuffer(int itemTotal)
	{
		this->m_data = hkAllocateStack<ElementType>(itemTotal);
		this->m_size = itemTotal;
	}

	__forceinline ~hkLocalBuffer()
	{
		hkDeallocateStack(this->m_data.val(), this->m_size.val());
	}
};

// src: Havok 2014.1.0 SDK, hkStridedVertices.h
struct hkStridedVertices
{
	const hkReal* m_vertices;
	int m_numVertices;
	int m_striding;

	hkStridedVertices(const hkArrayBase<hkVector4f>& points) { set(points.begin(), points.getSize()); }

	template <typename PointType>
	inline void set(const PointType* points, int pointTotal)
	{
		m_vertices = (const hkReal*)points;
		m_numVertices = pointTotal;
		m_striding = sizeof(PointType);
	}
};

// src: Havok 2014.1.0 SDK, hkBitField.h
struct hkBitFieldValue
{
	enum Initialized
	{
		ZERO = 0,
		ONE = 1
	};
};

// src: Havok 2014.1.0 SDK, hkBitField.h
template <class WordStorage>
struct hkBitFieldStorage
{
	__forceinline hkBitFieldStorage(int firstBit, int bitTotal)
		: m_words((bitTotal + 31) >> 5)
		, m_numBits(bitTotal)
	{
		m_words.setSize((bitTotal + 31) >> 5);
	}

	__forceinline int getOffset() const { return 0; }
	__forceinline int getSize() const { return m_numBits; }

	WordStorage m_words;
	int m_numBits;
};

typedef hkBitFieldStorage<hkArray<hkUint32> > hkBitFieldArrayStorage;

// src: Havok 2014.1.0 SDK, hkBitField.h and hkBitField.inl
template <class WordStorage>
class hkBitFieldBase
{
public:
	__forceinline hkBitFieldBase(int bitTotal, hkBitFieldValue::Initialized initialFill)
		: m_storage(0, bitTotal)
	{
		assignAll(initialFill);
	}

	inline ~hkBitFieldBase() {}

	__forceinline void assignAll(int fillValue)
	{
		hkString::memSet4(m_storage.m_words.begin(), -fillValue, m_storage.m_words.getSize());
	}

	__forceinline int getSize() const { return m_storage.getSize(); }

	__forceinline int get(int position) const
	{
		const int wordIdx = (position >> 5) - m_storage.getOffset();
		return ((m_storage.m_words[wordIdx] >> (position & 31)) & 1);
	}

	__forceinline void clear(int position)
	{
		const int wordIdx = (position >> 5) - m_storage.getOffset();
		hkUint32& word = m_storage.m_words[wordIdx];
		word &= ~(1 << (position & 31));
	}

	__forceinline void set(int position)
	{
		const int wordIdx = (position >> 5) - m_storage.getOffset();
		hkUint32& word = m_storage.m_words[wordIdx];
		word |= (1 << (position & 31));
	}

	__forceinline int bitCount() const
	{
		int setTotal = 0;
		const hkUint32* wordArray = m_storage.m_words.begin();
		const int wordTotal = m_storage.m_words.getSize();
		const int lastBit = getSize() - 1;
		hkUint32 lastMask = (~(-1 << (lastBit & 31)) << 1) | 1;

		for (int wordPosition = wordTotal - 1; wordPosition >= 0; wordPosition--, lastMask = (hkUint32)-1)
		{
			setTotal += hkMath::countBitsSet(wordArray[wordPosition] & lastMask);
		}

		return setTotal;
	}

	WordStorage m_storage;
};

// src: Havok 2014.1.0 SDK, hkBitField.h
class hkBitField : public hkBitFieldBase<hkBitFieldArrayStorage>
{
public:
	typedef hkBitFieldBase<hkBitFieldArrayStorage> Base;

	__forceinline hkBitField(int bitTotal, hkBitFieldValue::Initialized initialFill) : Base(bitTotal, initialFill) {}

	~hkBitField();
};

class hkgpConvexHullImpl;

// src: PC_PDB_2019 hkgpConvexHull
class hkgpConvexHull : public hkReferencedObject
{
public:
	struct Vertex {};
	struct Triangle {};
	struct IUserObject;

	// src: Havok 2014.1.0 SDK, hkgpConvexHull.h
	struct BuildConfig
	{
		hkBool m_allowLowerDimensions;
		hkBool m_alwaysComputeProjectionPlane;
		hkReal m_minCosAngle;
		hkBool m_setSourceIndices;
		hkBool m_buildIndices;
		hkBool m_buildMassProperties;
		hkBool m_sortInputs;
		hkBool m_internalInputs;
		hkBool m_checkForDegeneratedMassProperties;
		hkBool m_ensurePlaneEnclosing;
	};

	float collapseEdges(const float tolerance, int maxNumVertices);

	int build(const hkVector4f* points, int numPoints, const BuildConfig& config);
	int build(const hkStridedVertices& points, const BuildConfig& config);

	BuildConfig& getConfiguration();

	hkBool isPointInside(const hkVector4f& point, hkBool usePlanes, float planeThickness) const;

	int getNumVertices() const;
	int getNumTriangles() const;

	Vertex* getFirstVertex() const;
	Vertex* getNext(const Vertex* vertex) const;

	Triangle* getFirstTriangle() const;
	Triangle* getNext(const Triangle* triangle) const;

	hkVector4f getPlaneEquation(const Triangle* triangle) const;
	Vertex* getVertex(const Triangle* triangle, int index) const;

	const hkVector4f& getSourcePosition(const Vertex* vertex) const;

	int getIndex(const Vertex* vertex) const;
	int getPlaneIndex(const Triangle* triangle) const;

	hkSimdFloat32 getMaxWidth() const;
	void getWidthBounds(hkSimdFloat32& minWidth, hkSimdFloat32& maxWidth) const;

	hkgpConvexHullImpl* m_data;
	void* m_userData;
	IUserObject* m_userObject;
};

extern const char DAT_142dcb200[];

class hkFourTransposedPointsf
{
public:
	hkVector4f m_vertices[3];
};

namespace hkGeometryProcessing
{
template <class T, int Count, class Allocator>
class PoolAllocator
{
public:
	struct Item
	{
		unsigned char m_data[sizeof(T)];
		__declspec(align(16)) void* m_pool;
	};
	struct Pool
	{
		Item m_items[Count];
		Item* m_free;
		Pool* m_links[2];
		int m_used;
	};

	Pool* m_firstPool;
	PoolAllocator() : m_firstPool(0) {}
	Item* allocateItem()
	{
		Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
		if (pool)
		{
			Item* item = pool->m_free;
			pool->m_free = *reinterpret_cast<Item**>(item);
			item->m_pool = pool;
			++pool->m_used;
			return item;
		}
		return 0;
	}
	T* allocate()
	{
		Item* item = allocateItem();
		if (item)
		{
			return new (item) T();
		}
		return 0;
	}

private:
	Pool* allocateNewPool();
};
} // namespace hkGeometryProcessing

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_PTR>
struct Edge
{
	Edge() : m_triangle(0), m_index(0) {}
	Edge(TRIANGLE* triangle, unsigned int index) : m_triangle(triangle), m_index(index) {}
	Edge(unsigned __int64 uid) : m_triangle(reinterpret_cast<TRIANGLE*>(uid & ~3ULL)), m_index(static_cast<unsigned int>(uid & 3)) {}
	static int ip1mod3(int i) { return (9 >> (i + i)) & 3; }
	TRIANGLE* triangle() const { return m_triangle; }
	int index() const { return static_cast<int>(m_index); }
	unsigned __int64 uid() const { return reinterpret_cast<unsigned __int64>(triangle()) + m_index; }
	EDGE next() const
	{
		EDGE e;
		e.m_triangle = m_triangle;
		e.m_index = ip1mod3(m_index);
		return e;
	}
	EDGE link() const { return EDGE(triangle()->m_links[index()]); }
	bool operator==(const Edge& other) const { return uid() == other.uid(); }
	bool operator!=(const Edge& other) const { return uid() != other.uid(); }
	bool isValid() const { return triangle() != 0; }
	bool isBound() const { return (triangle()->m_links[index()] & ~3ULL) != 0; }
	VERTEX_PTR& start() const { return triangle()->vertex(index()); }
	VERTEX_PTR& end() const { return triangle()->vertex(ip1mod3(index())); }
	void bind(const Edge& other) const
	{
		triangle()->m_links[index()] = other.uid();
		if (other.isValid())
		{
			other.triangle()->m_links[other.index()] = uid();
		}
	}

	TRIANGLE* m_triangle;
	unsigned int m_index;
};
} // namespace hkgpTopology

struct hkgpAbstractMeshDefinitions
{
	template <typename T, typename BASE, typename ALLOCATOR>
	struct List
	{
		struct Item : public BASE
		{
			T* m_next;
			T* m_prev;
			Item& operator=(const Item&) { return *this; }
			Item() {}
		protected:
			Item(const Item&) {}
		};

		ALLOCATOR m_allocator;
		T* m_used;
		int m_numUsed;
		unsigned int m_uid;
		T* allocate()
		{
			T* item = m_allocator.allocate();
			if (item)
			{
				item->m_prev = 0;
				item->m_next = m_used;
				if (m_used)
				{
					m_used->m_prev = item;
				}
				++m_numUsed;
				m_used = item;
			}
			return item;
		}
	};
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	hkgpAbstractMeshDefinitions::List<VERTEX, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> > m_vertices;
	hkgpAbstractMeshDefinitions::List<TRIANGLE, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> > m_triangles;
};

class hkgpConvexHullImpl
{
public:
	struct Vertex;
	struct Triangle;

	struct Vertex : public hkgpAbstractMeshDefinitions::List<Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, hkContainerHeapAllocator> >::Item
	{
		hkVector4f m_source;
		int m_x[3];
		float m_scratch;
		int m_refs;
		int m_index;
		int operator[](int i) const { return m_x[i]; }
		Vertex() : m_scratch(0.0f), m_index(-1) {}
		__forceinline void coordinateAsVector4(hkVector4f& r) const
		{
			hkIntVector iv;
			iv.loadNotAligned<3>(reinterpret_cast<const hkUint32*>(m_x));
			iv.convertS32ToF32(r);
		}
	};

	struct Plane
	{
		int m_c[3];
		__int64 m_d;
		int m_index;
		Plane() : m_index(-1) {}
	};

	struct Triangle : public hkgpAbstractMeshDefinitions::List<Triangle, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<Triangle, 32, hkContainerHeapAllocator> >::Item
	{
		Vertex* m_vertices[3];
		unsigned __int64 m_links[3];
		Plane m_plane;
		int m_pid;
		int m_index;
		Triangle() : m_index(-1) {}
		Vertex*& vertex(int i) { return m_vertices[i]; }
		void setVertices(Vertex* a, Vertex* b, Vertex* c)
		{
			m_vertices[0] = a;
			m_vertices[1] = b;
			m_vertices[2] = c;
		}
	};

	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> Base;
		Edge() {}
		Edge(Triangle* triangle, unsigned int index) : Base(triangle, index) {}
		Edge(unsigned __int64 uid) : Base(uid) {}
	};

	typedef hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> Mesh;

	int build(const hkVector4f* points, int numPoints, bool internalInputs, const hkVector4f* projectionPlane);
	bool isPointInside(const hkVector4f& point, bool usePlanes, float planeThickness) const;

	__forceinline void checkIndexing() const
	{
		if (!m_hasIndexing)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, 512);
			ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
			if (hkError::messageError(0x79f9d886, assertBuf, DAT_142dcb200, 358))
			{
				__debugbreak();
			}
		}
	}

	hkgpConvexHull::BuildConfig m_config;
	hkgpConvexHull* m_hull;
	Mesh m_mesh;
	hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
	hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
	hkVector4f m_centroids[2];
	hkAabb m_boundingBoxes[2];
	hkVector4f m_projectionAxis;
	hkVector4f m_projectionPlane;
	hkVector4f m_origin;
	hkVector4f m_scale;
	hkVector4f m_scaleInv;
	hkTransformf m_localTransform;
	hkVector4f m_inertia;
	hkMatrix3f m_inertiaMatrix;
	hkSimdFloat32 m_volume;
	hkSimdFloat32 m_surface;
	int m_dimensions;
	int m_pid;
	unsigned int m_uid;
	bool m_hasMassProperties;
	bool m_degeneratedMassProperties;
	bool m_hasIndexing;

	static __forceinline hkVector4f planeFromTriangle(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
	{
		hkVector4f e0; e0.setSub(b, a);
		hkVector4f e1; e1.setSub(c, a);
		hkVector4f n; n.setCross(e0, e1);
		hkVector4f p; p.setMul(n, n.lengthInverse<3>());
		p.setPlaneConstant(a);
		return p;
	}
};

namespace
{
// src: PC_PDB_2019 EdgeCollapseData
struct EdgeCollapseData
{
	hkVector4f m_collapsedVertex;
	hkSimdFloat32 m_cost;

	static __forceinline bool checkMatrixInversion(const hkMatrix4f& m, const hkMatrix4f& mInv, const hkSimdFloat32& epsilon)
	{
		hkMatrix4f check1; check1.setMul(m, mInv);
		hkMatrix4f check2; check2.setMul(mInv, m);
		hkMatrix4f id; id.setIdentity();
		check1.sub(id);
		check2.sub(id);

		hkMxVector<4> mx1; mx1.moveLoad(&check1.getColumn<0>());
		hkMxVector<4> mx2; mx2.moveLoad(&check2.getColumn<0>());
		mx1.setAbs(mx1);
		mx2.setAbs(mx2);
		mx1.setMax(mx1, mx2);

		hkVector4f maxErr;
		mx1.horizontalMax<4>(maxErr);
		return maxErr.horizontalMax<4>() < epsilon;
	}

	__forceinline void updateCost(const hkMxVector<4>& metrics)
	{
		hkMxVector<4> tmp = metrics;
		hkMxSingle<4> v; v.setVector(m_collapsedVertex);
		tmp.mul(v);
		hkVector4f costVec;
		tmp.horizontalAdd<4>(costVec);
		hkSimdFloat32 cost = costVec.dot<4>(m_collapsedVertex);
		m_cost.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), cost);
	}

	__forceinline void setFromErrorMetrics(hkgpConvexHull* hull, unsigned int edge, const hkVector4f* verts, hkMxVector<4>* qems, const hkSimdFloat32& tol, const hkSimdFloat32& eps)
	{
		const int i0 = edge >> 16;
		const int i1 = edge & 0xFFFF;
		const hkVector4f v0 = verts[i0];
		const hkVector4f v1 = verts[i1];

		hkMxVector<4> q; q.setAdd(qems[i0], qems[i1]);
		hkMatrix4f m;
		{
			hkVector4f lastRow;
			lastRow.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			hkMxVector<4> mat = q;
			mat.setVector<3>(lastRow);
			mat.storeTransposed4(m);
		}
		hkMatrix4f mInv;
		hkResult inversionResult = mInv.setInverse(m, eps);
		if (inversionResult == HK_SUCCESS && checkMatrixInversion(m, mInv, eps))
		{
			m_collapsedVertex.setXYZ_W(mInv.getColumn<3>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			if (hull->isPointInside(m_collapsedVertex, true, tol.getReal()))
			{
				updateCost(q);
				return;
			}
		}
		m_collapsedVertex.setAdd(v1, v0);
		m_collapsedVertex.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		updateCost(q);
	}
};

// src: PC_PDB_2019 0x14181be60
template <int EDGE_INDEX>
static __forceinline void _addUniqueEdge(const hkgpConvexHull* hull, hkgpConvexHull::Triangle* triangle, hkArray<hkUint32, hkContainerTempAllocator>& edgesOut)
{
	const hkgpConvexHullImpl::Edge edge(static_cast<hkgpConvexHullImpl::Triangle*>(triangle), EDGE_INDEX);
	const hkgpConvexHullImpl::Edge link = edge.link();
	const int neighbourPlane = hull->getPlaneIndex(link.triangle());
	if (hull->getPlaneIndex(triangle) != neighbourPlane)
	{
		const hkUint32 firstIndex = hull->getIndex(edge.start());
		const hkUint32 secondIndex = hull->getIndex(edge.next().start());
		hkUint32 key;
		if (firstIndex < secondIndex)
		{
			key = (firstIndex << 16) | (hkUint16)secondIndex;
		}
		else
		{
			key = (secondIndex << 16) | (hkUint16)firstIndex;
		}

		if (edgesOut.indexOf(key) == -1)
		{
			edgesOut.pushBackUnchecked(key);
		}
	}
}
}

// src: PC_PDB_2019 0x141812ea0
float hkgpConvexHull::collapseEdges(const float tolerance, int maxNumVertices)
{
	if (tolerance < 0.0f)
	{
		return 0.0f;
	}

	hkSimdFloat32 maxError = getMaxWidth() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
	maxError.setMin(hkSimdFloat32::fromFloat(tolerance), maxError);

	const int numVertices = getNumVertices();
	const int numTriangles = getNumTriangles();

	const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>().sqrt();

	hkLocalBuffer<hkVector4f> sourcePositions(numVertices);

	hkArray<hkVector4f, hkContainerTempAllocator> positions(numVertices);

	for (Vertex* vertex = getFirstVertex(); vertex; vertex = getNext(vertex))
	{
		const int index = getIndex(vertex);

		const hkVector4f position = getSourcePosition(vertex);

		sourcePositions[index] = position;
		positions[index] = position;
	}

	hkLocalBuffer<hkMxVector<4> > qems(numVertices);

	hkString::memClear16(qems.begin(), (numVertices * sizeof(hkMxVector<4>)) / 16);

	hkArray<hkUint32, hkContainerTempAllocator> edges;

	edges.reserve(numTriangles * 3);

	{
		hkArray<hkArray<hkVector4f> > vertexPlanes(numVertices);

		for (Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
		{
			_addUniqueEdge<0>(this, triangle, edges);
			_addUniqueEdge<1>(this, triangle, edges);
			_addUniqueEdge<2>(this, triangle, edges);

			const hkVector4f plane = getPlaneEquation(triangle);

			for (int k = 0; k < 3; ++k)
			{
				const int index = getIndex(getVertex(triangle, k));

				bool isNewPlane = true;

				for (int j = 0; j < vertexPlanes[index].getSize(); ++j)
				{
					if (vertexPlanes[index][j].allEqual<3>(plane, eps))
					{
						isNewPlane = false;
						break;
					}
				}

				vertexPlanes[index].pushBack(plane);

				if (isNewPlane)
				{
					hkMxVector<4> q;
					q.setAsBroadcast(plane);
					hkMxSingle<4> planeSingle;
					planeSingle.setVector(plane);
					q.mul(planeSingle);
					qems[index].add(q);
				}
			}
		}
	}

	hkBitField orphanedVertexIndices(numVertices, hkBitFieldValue::ONE);

	hkArray<EdgeCollapseData, hkContainerTempAllocator> collapsedEdges(edges.getSize());

	hkSimdFloat32 minError = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	int best = -1;

	for (int i = 0; i < edges.getSize(); ++i)
	{
		EdgeCollapseData& data = collapsedEdges[i];
		data.setFromErrorMetrics(this, edges[i], positions.begin(), qems.begin(), maxError, eps);

		if (data.m_cost < minError)
		{
			minError = data.m_cost;
			best = i;
		}

		orphanedVertexIndices.clear(edges[i] >> 16);
		orphanedVertexIndices.clear(edges[i] & 0xffff);
	}

	int numLeft = numVertices - orphanedVertexIndices.bitCount();

	const hkSimdFloat32 maxErrorSquared = maxError * maxError;

	for (; numLeft > maxNumVertices || (minError < maxErrorSquared && edges.getSize() > 6); --numLeft)
	{
		const int firstVertex = edges[best] >> 16;
		const int secondVertex = edges[best] & 0xffff;

		positions[firstVertex] = collapsedEdges[best].m_collapsedVertex;

		orphanedVertexIndices.set(secondVertex);

		qems[firstVertex].add(qems[secondVertex]);

		edges.removeAt(best);
		collapsedEdges.removeAt(best);

		int i;
		for (i = edges.getSize() - 1; i >= 0; --i)
		{
			int firstIndex = edges[i] >> 16;
			int secondIndex = edges[i] & 0xffff;

			if (firstIndex != firstVertex && secondIndex != firstVertex)
			{
				if (firstIndex == secondVertex)
				{
					firstIndex = firstVertex;
				}
				else if (secondIndex == secondVertex)
				{
					secondIndex = firstVertex;
				}
				else
				{
					continue;
				}
			}

			if (firstIndex > secondIndex)
			{
				hkMath::swap(firstIndex, secondIndex);
			}

			const hkUint32 newKey = (firstIndex << 16) | (secondIndex & 0xffff);

			edges[i] = newKey;

			if (edges.lastIndexOf(newKey) == i)
			{
				collapsedEdges[i].setFromErrorMetrics(this, newKey, positions.begin(), qems.begin(), maxError, eps);
			}
			else
			{
				edges.removeAt(i);
				collapsedEdges.removeAt(i);
			}
		}

		best = 0;

		minError = collapsedEdges[best].m_cost;

		for (i = 1; i < edges.getSize(); ++i)
		{
			const hkSimdFloat32& cost = collapsedEdges[i].m_cost;
			if (cost < minError)
			{
				minError = cost;
				best = i;
			}
		}
	}

	for (int i = numVertices - 1; i >= 0; --i)
	{
		if (orphanedVertexIndices.get(i))
		{
			positions.removeAt(i);
		}
	}

	if (positions.getSize() < numVertices)
	{
		if (numLeft < 3 || build(hkStridedVertices(positions), getConfiguration()) < 2)
		{
			build(sourcePositions.begin(), numVertices, getConfiguration());
			return 0.0f;
		}

		return maxError.getReal();
	}
	else
	{
		return 0.0f;
	}
}

// @f4-second-body 0x141811b40
int hkgpConvexHull::build(const hkVector4f* points, int numPoints, const BuildConfig& config)
{
	m_data->m_config = config;
	return m_data->build(points, numPoints, false, 0);
}

// @f4-second-body 0x141818d90
hkBool hkgpConvexHull::isPointInside(const hkVector4f& point, hkBool usePlanes, float planeThickness) const
{
	return m_data->isPointInside(point, usePlanes, planeThickness);
}

// @f4-second-body 0x141818f50
hkgpConvexHull::BuildConfig& hkgpConvexHull::getConfiguration()
{
	return m_data->m_config;
}

// @f4-second-body 0x141819440
int hkgpConvexHull::getNumVertices() const
{
	return m_data->m_mesh.m_vertices.m_numUsed;
}

// @f4-second-body 0x141819450
hkgpConvexHull::Vertex* hkgpConvexHull::getFirstVertex() const
{
	return m_data->m_mesh.m_vertices.m_used;
}

// @f4-second-body 0x141819460
int hkgpConvexHull::getIndex(const Vertex* vertex) const
{
	m_data->checkIndexing();
	return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_index;
}

// @f4-second-body 0x141819520
hkgpConvexHull::Vertex* hkgpConvexHull::getNext(const Vertex* vertex) const
{
	return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_next;
}

// @f4-second-body 0x141819590
const hkVector4f& hkgpConvexHull::getSourcePosition(const Vertex* vertex) const
{
	return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_source;
}

// @f4-second-body 0x1418195a0
int hkgpConvexHull::getNumTriangles() const
{
	return m_data->m_mesh.m_triangles.m_numUsed;
}

// @f4-second-body 0x1418195b0
hkgpConvexHull::Triangle* hkgpConvexHull::getFirstTriangle() const
{
	return m_data->m_mesh.m_triangles.m_used;
}

// @f4-second-body 0x141819680
hkgpConvexHull::Triangle* hkgpConvexHull::getNext(const Triangle* triangle) const
{
	return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->m_next;
}

// @f4-second-body 0x141819690
int hkgpConvexHull::getPlaneIndex(const Triangle* triangle) const
{
	m_data->checkIndexing();
	return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->m_plane.m_index;
}

// @f4-second-body 0x141819750
hkVector4f hkgpConvexHull::getPlaneEquation(const Triangle* triangle) const
{
	const hkVector4f a = getSourcePosition(getVertex(triangle, 0));
	const hkVector4f b = getSourcePosition(getVertex(triangle, 1));
	const hkVector4f c = getSourcePosition(getVertex(triangle, 2));
	return hkgpConvexHullImpl::planeFromTriangle(a, b, c);
}

// @f4-second-body 0x1418198a0
hkgpConvexHull::Vertex* hkgpConvexHull::getVertex(const Triangle* triangle, int index) const
{
	return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->m_vertices[index];
}

// @f4-second-body 0x141819940
hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
	hkSimdFloat32 minWidth;
	hkSimdFloat32 maxWidth;
	getWidthBounds(minWidth, maxWidth);
	return minWidth;
}
}   // namespace f4m_141812ea0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
