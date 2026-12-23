// src/f4staging/f4blk_141580000_e_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14158ebd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14158ebd0 {
// Q14: the game's Havok library was built with this switch, kept for the bytes; 15374 B with it (exact), 15374 B without it with 4445 bytes differing
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
template <typename StorageT>
struct hkBitFieldStorage
{
	StorageT m_words;
	int m_numBits;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
template <typename StorageT>
class hkBitFieldBase
{
protected:
	StorageT m_storage;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
class hkBitField : public hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32> > > {};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkFixedInplaceArray.h
template <typename T, int Capacity>
class hkFixedInplaceArray
{
public:
	hkFixedInplaceArray() : m_size(0) {}

	int getSize() const { return m_size; }
	void clear() { m_size = 0; }
	T* begin() { return m_data; }
	void append(const T* items, int count) { while (count--) pushBack(*items++); }
	void setSize(int size) { m_size = size; }
	T& expandOne() { return m_data[m_size++]; }
	T& operator[](int i) { return m_data[i]; }
	void pushBack(const T& e) { expandOne() = e; }

	T m_data[Capacity];
	int m_size;
};

namespace hkAlgorithm
{
	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
	template <typename T, typename L>
	void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl
	template <typename T, typename L>
	inline void quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}
}

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
public:
	struct IVertices
	{
		virtual ~IVertices() {}
		virtual int getNumVertices() const = 0;
		virtual void getVertex(int index, hkVector4& vertexOut) const = 0;
		virtual bool isWeldingAllowed(int vertexA, int vertexB) const;
	};

};

namespace hkcdDynamicTree
{
	// src: PDB 1.10.155 (class and members)
	template <typename IndexT>
	struct CodecRaw
	{
		// The library marks its plain data types with this member; hkArray then constructs and destroys nothing.
		// Q14: kept for the bytes; 15374 B with the 9 declarations in this file (exact), 15390 B without them with 6522 bytes differing
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		typedef IndexT Index;

		void getAabb(hkAabb& aabb) const { aabb = m_aabb; }
		void setAabb(const hkAabb& aabb) { m_aabb = aabb; }
		Index getChild(int index) const { return m_children[index]; }
		void setChild(int index, Index value) { m_children[index] = value; }
		Index getData() const { return getChild(1); }
		template <typename T>
		void setData(T data) { setChild(1, (Index)data); }
		Index getParent() const { return m_parent; }
		hkBool32 isInternal() const { return (hkBool32)m_children[0]; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	// src: PDB 1.10.155 (class and members)
	struct CodecRawUlong : public CodecRaw<hkUlong> {};

	// src: PDB 1.10.155 (class and members)
	struct AnisotropicMetric
	{
		// src: PDB 1.10.155 (class and members)
		struct MetricData
		{
			hkVector4 m_center;
			hkVector4 m_extent;
		};

	};

	// src: PDB 1.10.155 (class and members)
	template <int StorageKind, typename MetricT, typename CodecT>
	struct DynamicStorage : public MetricT
	{
		typedef CodecT Node;
		typedef typename CodecT::Index Index;

		Node* getNodesBuffer() { return m_nodes.begin(); }
		const Node* getNodesBuffer() const { return m_nodes.begin(); }

		hkResult reserveLeaves(int count) { return reserveNodes(count * 2); }
		hkResult reserveNodes(int numNodes);

		hkArray<Node> m_nodes;
		Index m_firstFree;
	};

	// Q14: the body is kept for the bytes, because from it the compiler knows that the call does not keep the address of the result; 15374 B with it (exact), 15406 B with the declaration alone with 11254 bytes differing
	template <int StorageKind, typename MetricT, typename CodecT>
	hkResult DynamicStorage<StorageKind, MetricT, CodecT>::reserveNodes(int numNodes)
	{
		if (numNodes)
		{
			hkResult reserved;
			const int firstNew = hkMath::max2(1, m_nodes.getSize());
			if (StorageKind) reserved = m_nodes.reserveExactly(m_nodes.getSize() + numNodes);
			else reserved = m_nodes.reserve(m_nodes.getSize() + numNodes + 1);
			if (reserved != HK_SUCCESS) return HK_FAILURE;

			const int prevSize = m_nodes.getSize();
			m_nodes.expandBy(m_nodes.getCapacity() - m_nodes.getSize());
			hkString::memSet(m_nodes.begin() + prevSize, 0, (m_nodes.getSize() - prevSize) * sizeof(Node));
			for (int i = firstNew, last = m_nodes.getSize() - 1; i <= last; ++i)
			{
				reinterpret_cast<Index&>(m_nodes[i]) = i < last ? Index(i + 1) : m_firstFree;
			}
			m_firstFree = firstNew;
		}
		return HK_SUCCESS;
	}

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CodecT> {};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		typedef typename StorageT::Node Node;
		typedef typename StorageT::Index Index;

		void detachBranch(Index node, Index data, Tree& branch);

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 15278 B with plain inline with 14432 bytes differing
		__forceinline void refitUpdate(Index leaf, const hkAabb& aabb)
		{
			Node* node = getNode(leaf);
			node->setAabb(aabb);
			Index parent = node->getParent();
			while (parent)
			{
				node = getNode(parent);
				hkAabb parentAabb; node->getAabb(parentAabb);
				if (parentAabb.notContains(aabb))
				{
					parentAabb.includeAabb(aabb);
					node->setAabb(parentAabb);
					parent = node->getParent();
				}
				else break;
			}
		}

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 14933 B with plain inline with 14275 bytes differing
		template <typename CollectorT>
		__forceinline void collectLeavesWithCollector(Index node, CollectorT& collector) const
		{
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						if (!getNode(node, false)->isInternal()) collector.append(this, node);
					}
				}
				else
				{
					collector.append(this, node);
				}
			}
		}

		const Node* getNode(Index node, bool useCache) const { return this->getNodesBuffer() + node; }
		Node* getNode(Index node) { return this->getNodesBuffer() + node; }

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 14990 B with plain inline with 14401 bytes differing
		__forceinline int countLeaves(Index node) const
		{
			int count = 0;
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						count += getNode(node, false)->isInternal() ? 0 : 1;
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		Index nextLeftNode(Index node, Index root) const
		{
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					return getNode(node, false)->getChild(0);
				}
				else
				{
					return nextRightNode(node, root);
				}
			}
			return 0;
		}

		Index nextRightNode(Index node, Index root) const
		{
			if (node)
			{
				Index parent = getNode(node, false)->getParent();
				while (parent != root && internalIndex(parent, node))
				{
					node = parent;
					parent = getNode(node, false)->getParent();
				}
				Index rightNode = parent ? getNode(parent, false)->getChild(1) : node;
				if (parent != root || rightNode != node)
				{
					return rightNode;
				}
			}
			return 0;
		}

		int internalIndex(Index node, Index child) const
		{
			return getNode(node, false)->getChild(1) == child ? 1 : 0;
		}

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};
}

namespace hkcdStaticTree
{
	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		static void unpack(const hkAabb& parentAabb, const Codec3Axis& child, hkAabb& childAabb);

		hkUint8 m_xyz[3];
	};

	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis4 : public Codec3Axis
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkBool32 isInternal() const { return m_data & 1; }
		int getDelta() const { return m_data & 0xfe; }
		void setData(int data) { m_data = (hkUint8)(data << 1); }
		int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis5 : public Codec3Axis
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkBool32 isInternal() const { return m_hiData & 0x80; }
		int getData() const { return (m_hiData << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DynamicStorage
	{
		typedef CodecT Node;

		int getNumNodes() const { return m_nodes.getSize(); }
		const Node* getNode(int index, bool useCache) const { return &m_nodes[index]; }

		hkArray<CodecT> m_nodes;
	};

	// src: PDB 1.10.155 (class and members)
	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	public:
		DynamicStorage4() {}
	};

	// src: PDB 1.10.155 (class and members)
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		typedef typename StorageT::Node Node;

		Tree() { m_domain.setEmpty(); }
		~Tree() {}
		int findLeafByValue(int value) const
		{
			for (int i = 0, n = this->getNumNodes(); i < n; ++i)
			{
				const Node* p = this->getNode(i, false);
				if (!p->isInternal())
				{
					if (value == p->getData()) return i;
				}
			}
			return -1;
		}

		int getRoot() const { return 0; }
		void getDomain(hkAabb& aabbOut) const { aabbOut = m_domain; }
		void getNodeAabb(int node, hkAabb& aabb) const;
		template <typename DynamicTreeT>
		void convertFromDynamicTree(const DynamicTreeT& source);

		hkAabb m_domain;
	};

	// src: PC_PDB_2019 0x1415e6460
	// Q14: the body is kept for the bytes, because from it the compiler knows that the call does not keep the address of the box; 15374 B with it (exact), 15406 B with the declaration alone with 11406 bytes differing
	template <typename StorageT>
	void Tree<StorageT>::getNodeAabb(int node, hkAabb& aabb) const
	{
		int currentNode = getRoot();
		hkAabb currentAabb; getDomain(currentAabb);
		while (currentNode != node)
		{
			const Node* parentNode = this->getNode(currentNode, false);
			const int childrenIndex[2] = { currentNode + 1, currentNode + parentNode->getDelta() };
			const int child = childrenIndex[node >= childrenIndex[1] ? 1 : 0];
			hkAabb childAabb; Codec3Axis::unpack(currentAabb, *this->getNode(child, false), childAabb);
			currentAabb = childAabb;
			currentNode = child;
		}
		aabb = currentAabb;
	}
}

// The inverse of the largest value of each axis, { 1 / MASK_X, 1 / MASK_Y, 1 / MASK_Z, 1 }, for the codecs with 64, 32 and 16 bits.
extern hkVector4 DAT_14382ab70[3];

// src: PDB 1.10.155 (class and members)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// src: PDB 1.10.155 (class and members)
	enum CompressionMode { CM_GLOBAL = 0, CM_LOCAL_4 = 1, CM_LOCAL_2 = 2, CM_AUTO = 3 };

	// src: PDB 1.10.155 (class and members)
	struct Primitive
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		enum Type { INVALID = 0, TRIANGLE = 1, QUAD = 2, CUSTOM = 3 };

		hkUint8 m_indices[4];
	};

	// src: PDB 1.10.155 (class and members)
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		enum Flags { SF_REQUIRE_TREE = 1 };

		// Q14: the class's own operator delete, kept for the bytes; 15374 B with it (exact), 15374 B without it with 13 bytes differing
		static void operator delete(void* p, hk_size_t nbytes)
		{
			if (p)
			{
				hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Section));
			}
		}

		Section() {}

		struct SharedVertices
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

			void setFirstShared(hkUint32 value) { m_data = (value << 8) | (m_data & 0xff); }
			void setFirstLocal(hkUint32 value) { m_data = (m_data & ~0xffu) | value; }

			hkUint32 m_data;
		};

		struct Primitives
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

			hkUint32 getFirst() const { return m_data >> 8; }
			void setFirst(hkUint32 value) { m_data = (value << 8) | (m_data & 0xff); }
			hkUint32 getCount() const { return m_data & 0xff; }
			void setCount(hkUint32 value) { m_data = (m_data & ~0xffu) | value; }

			hkUint32 m_data;
		};

		struct DataRuns
		{
			hkUint32 getFirst() const { return m_data >> 8; }
			void setFirst(hkUint32 value) { m_data = (value << 8) | (m_data & 0xff); }
			hkUint32 getCount() const { return m_data & 0xff; }
			void setCount(hkUint32 value) { m_data = (m_data & ~0xffu) | value; }

			hkUint32 m_data;
		};

		hkReal m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildConfig
	{
		enum Vrp { VRP_EMBED_ADAPTIVE = 0, VRP_EMBED_GLOBAL = 1, VRP_EXTERN = 2 };
		enum Pbd { PBD_IGNORE = 0, PBD_MARK = 1, PBD_REMOVE = 2 };

		hkBool m_globalOptimizations;
		hkBool m_compactData;
		hkBool m_forceConvexQuads;
		hkBool m_preserveVertexOrder;
		hkBool m_vertexHasFlags;
		int m_balanceThreshold;
		Vrp m_vrp;
		Pbd m_pbd;
		int m_verbosity;
		hkBool m_weldVertices;
		hkReal m_weldTolerance;
		hkReal m_convexRadius;
		hkReal m_degenerateTolerance;
		hkReal m_maxCompressionError;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildMapping
	{
		hkArray<hkUint32> m_triangleIndexToKey;
		hkArray<hkUint32> m_customIndexToKey;
		hkArray<hkUint8> m_triangleVertexRotations;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildCustomInfos
	{
		BuildCustomInfos() : m_numVertices(0), m_customType(0), m_layerData(0), m_maxError(3.40282e+38f), m_compression(CM_LOCAL_4)
		{
			m_aabb.setEmpty();
		}

		hkAabb m_aabb;
		int m_numVertices;
		int m_customType;
		hkUint8 m_layerData;
		hkFixedInplaceArray<hkUint16, 3> m_tags;
		hkReal m_maxError;
		CompressionMode m_compression;
	};

	// src: PDB 1.10.155 (class and members)
	struct CodecParameters
	{
		CodecParameters() { m_origin.setZero(); m_scale.setZero(); }

		void load(const hkReal data[6]) { m_origin.load<4, HK_IO_NATIVE_ALIGNED>(data); m_scale.load<3, HK_IO_NATIVE_ALIGNED>(data + 3); m_scale.zeroComponent<3>(); }
		void store(hkReal data[6]) const { m_origin.store<4, HK_IO_NATIVE_ALIGNED>(data); m_scale.store<3, HK_IO_NATIVE_ALIGNED>(data + 3); }

		hkVector4 m_origin;
		hkVector4 m_scale;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename T, int BitsX, int BitsY>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BitsX - BitsY,
			SHIFT_Z = BitsX + BitsY,
			MASK_X = (1 << BitsX) - 1,
			MASK_Y = (1 << BitsY) - 1,
			MASK_Z = (1 << BITS_Z) - 1,
			SCALE_ROW = sizeof(T) == 8 ? 0 : sizeof(T) == 4 ? 1 : 2
		};

		static void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			hkVector4 bitScales = DAT_14382ab70[SCALE_ROW];
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(bitScales);
		}

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 13885 B with plain inline with 13249 bytes differing
		static __forceinline void encode(const hkAabb& aabb, const hkVector4& vertex, T& output)
		{
			hkVector4 delta; delta.setSub(aabb.m_max, aabb.m_min); delta.setMax(delta, hkVector4::getConstant<HK_QUADREAL_0>());
			hkVector4 invDelta; invDelta.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(delta);
			hkVector4 offset; offset.setSub(vertex, aabb.m_min);
			hkVector4 fractions; fractions.setMul(offset, invDelta); fractions.setClampedZeroOne(fractions);
			const T x = T(fractions(0) * hkReal(MASK_X) + 0.5f);
			const T y = T(fractions(1) * hkReal(MASK_Y) + 0.5f);
			const T z = T(fractions(2) * hkReal(MASK_Z) + 0.5f);
			const T packed = (z << SHIFT_Z) | (y << BitsX) | x;
			output = packed;
		}

		static void decode(const CodecParameters& config, const T& vertex, hkVector4& output)
		{
			__declspec(align(16)) static const hkUint32 s_maskX[4] = { MASK_X, 0, 0, 0 };
			__declspec(align(16)) static const hkUint32 s_maskY[4] = { 0, MASK_Y, 0, 0 };
			__declspec(align(16)) static const hkUint32 s_maskZ[4] = { 0, 0, MASK_Z, 0 };
			hkVector4 unpacked;
			if (sizeof(T) == 4)
			{
				hkIntVector a; a.load<1>((const hkUint32*)&vertex);
				hkIntVector x, y, z;
				z.setShiftRight32<SHIFT_Z % 32>(a); z.setBroadcast<0>(z); z.setAnd(z, (const hkIntVector&)s_maskZ);
				y.setShiftRight32<BitsX>(a); y.setBroadcast<0>(y); y.setAnd(y, (const hkIntVector&)s_maskY);
				x.setAnd(a, (const hkIntVector&)s_maskX);
				hkIntVector i; i.setOr(x, z); i.setOr(i, y);
				i.convertS32ToF32(unpacked);
			}
			else if (sizeof(T) == 8)
			{
				hkIntVector a; a.load<2>((const hkUint32*)&vertex);
				hkIntVector x, y, z;
				y.setShiftRight128<BitsX / 8>(a);
				y.setShiftRight32<BitsX % 8>(y);
				y.setAnd(y, (const hkIntVector&)s_maskY);
				z.setShiftRight32<SHIFT_Z % 32>(a);
				z.setBroadcast<1>(z);
				z.setAnd(z, (const hkIntVector&)s_maskZ);
				x.setAnd(a, (const hkIntVector&)s_maskX);
				hkIntVector i; i.setOr(x, z); i.setOr(i, y);
				i.convertS32ToF32(unpacked);
			}
			else
			{
				hkIntVector i; i.set((int)(vertex & MASK_X), (int)((vertex >> BitsX) & MASK_Y), (int)((vertex >> SHIFT_Z) & MASK_Z), 0);
				i.convertS32ToF32(unpacked);
			}
			output.setAddMul(config.m_origin, unpacked, config.m_scale);
		}

		static void decode(const hkAabb& aabb, const T& vertex, hkVector4& output)
		{
			hkVector4 delta; delta.setSub(aabb.m_max, aabb.m_min);
			const int x = (int)(vertex & MASK_X);
			const int y = (int)((vertex >> BitsX) & MASK_Y);
			const int z = (int)((vertex >> SHIFT_Z) & MASK_Z);
			hkVector4 fractions; fractions.set(x / hkReal(MASK_X), y / hkReal(MASK_Y), z / hkReal(MASK_Z));
			output.setAddMul(aabb.m_min, fractions, delta);
		}

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 15230 B with plain inline with 14264 bytes differing
		static __forceinline void roundTrip(const hkAabb& aabb, const hkVector4& vertexIn, hkVector4& vertexOut)
		{
			T packed;
			encode(aabb, vertexIn, packed);
			decode(aabb, packed, vertexOut);
		}
	};

	// src: PDB 1.10.155 (class and members)
	template <typename DataT>
	struct PrimitiveDataRunBase
	{
		const DataT& getValue() const { return m_value; }
		void setValue(const DataT& value) { m_value = value; }
		int getIndex() const { return m_index; }
		void setIndex(int index) { m_index = (hkUint8)index; }
		int getCount() const { return m_count; }
		void setCount(int count) { m_count = (hkUint8)count; }

		DataT m_value;
		hkUint8 m_index;
		hkUint8 m_count;
	};

	// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 15278 B with plain inline with 13998 bytes differing
	template <typename T, typename BlockT>
	static __forceinline void swapBlocks(BlockT* blocks, int numBlocks)
	{
		const int valuesPerBlock = sizeof(BlockT) / sizeof(T);
		for (int i = 0; i < numBlocks; ++i)
		{
			const BlockT original = blocks[i];
			const T* from = (const T*)&original;
			BlockT swapped = 0;
			T* to = (T*)&swapped;
			for (int j = 0; j < valuesPerBlock; ++j)
			{
				to[valuesPerBlock - j - 1] = from[j];
			}
			blocks[i] = swapped;
		}
	}

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (class and members)
struct hknpCompressedMeshShapeTreeDataRunData
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hknpCompressedMeshShapeTreeDataRunData() {}
	hknpCompressedMeshShapeTreeDataRunData(hkUint16 data) : m_data(data) {}
	operator hkUint16() const { return m_data; }

	hkUint16 m_data;
};

// src: PDB 1.10.155 (class and members)
template <typename KeyT, typename SharedVertexT, int PrimitiveBits, int SectionBits>
struct hkcdStaticMeshTreeCommonConfig {};

// src: PDB 1.10.155 (class and members)
template <typename ConfigT, typename DataRunT>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	// src: PDB 1.10.155 (class and members)
	struct EdgeBase
	{
		int t() const { return m_t; }
		int s(int i) const { return (int(m_s) + i) % 3; }

		hkUint32 m_t : 30;
		hkUint32 m_s : 2;
	};

	// src: PDB 1.10.155 (class and members)
	struct Quad
	{
		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 13368 B with plain inline with 12953 bytes differing
		template <typename ProviderT>
		__forceinline int index(const ProviderT& provider, int i) const
		{
			switch (i)
			{
				case 0: return provider.getIndex(m_edges[0].t(), m_edges[0].s(1));
				case 1: return provider.getIndex(m_edges[0].t(), m_edges[0].s(2));
				case 2: return provider.getIndex(m_edges[1].t(), m_edges[1].s(1));
				case 3: return provider.getIndex(m_edges[1].t(), m_edges[1].s(2));
			}
			return -1;
		}

		EdgeBase m_edges[2];
		hkReal m_value;
	};

	// src: PDB 1.10.155 (class and members)
	struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
	{
		DynamicTree();
		~DynamicTree();
	};

	template <typename ProviderT>
	struct BuildGeometryProvider;

	// src: PDB 1.10.155 (class and members)
	struct SubTree
	{
		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 14958 B with plain inline with 14409 bytes differing
		__forceinline SubTree(const DynamicTree& tree, hkUlong node, int layer)
			: m_node(node), m_layer(layer), m_numLeaves(tree.countLeaves(node)), m_numVertices(-1)
		{
		}

		template <typename ProviderT>
		int countVertices(const DynamicTree& tree, const ProviderT& provider, const hkArray<Quad>& quads) const;

		hkUlong m_node;
		int m_layer;
		int m_numLeaves;
		int m_numVertices;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename ProviderT>
	struct BuildGeometryProvider : public hkGeometryUtils::IVertices
	{
		int getNumTriangles() const { return m_provider.getNumTriangles(); }
		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 15421 B with plain inline with 14319 bytes differing
		__forceinline void getIndices(int ti, int* indices) const
		{
			m_provider.getIndices(ti, indices);
			indices[0] = m_vMap[indices[0]];
			indices[1] = m_vMap[indices[1]];
			indices[2] = m_vMap[indices[2]];
		}
		template <typename T>
		void getTriangleData(int ti, T& data) const { m_provider.getTriangleData(ti, data); }
		void getCustomPrimitiveInfos(int cpi, BuildCustomInfos& infos) const { m_provider.getCustomPrimitiveInfos(cpi, infos); }
		template <typename T>
		void getCustomPrimitiveData(int cpi, T& data) const { m_provider.getCustomPrimitiveData(cpi, data); }
		void getCustomPrimitiveVertex(int cpi, int vi, hkVector4& vertexOut) const { m_provider.getCustomPrimitiveVertex(cpi, vi, vertexOut); }
		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 14800 B with plain inline with 14114 bytes differing
		__forceinline int getIndex(int ti, int vi) const { int i[3]; getIndices(ti, i); return i[vi]; }

		const ProviderT& m_provider;
		hkArray<int> m_vMap;
		hkBitField m_validTriangles;
	};

	// src: PDB 1.10.155 (class and members)
	struct RootToSectionData
	{
		int numPrimitives() const { return m_data.getSize(); }

		hkAabb m_aabb;
		hkFixedInplaceArray<hkUlong, 128> m_data;
		hkFixedInplaceArray<hkUlong, 128> m_leaves;
	};

	// src: PDB 1.10.155 (class and members)
	struct LeavesDataCollector
	{
		LeavesDataCollector(RootToSectionData& rts) : m_rts(rts) {}

		template <typename TreeT, typename IndexT>
		void append(const TreeT* tree, IndexT leaf) { m_rts.m_leaves.pushBack(leaf); m_rts.m_data.pushBack(tree->getNode(leaf, false)->getData()); }

		RootToSectionData& m_rts;
	};

	// src: PDB 1.10.155 (class and members)
	struct BranchLeavesRemapCollector
	{
		BranchLeavesRemapCollector() : m_index(0) {}

		template <typename TreeT, typename IndexT>
		void append(const TreeT* tree, IndexT leaf) { const_cast<TreeT*>(tree)->getNode(leaf)->setData((IndexT)m_index++); }

		int m_index;
	};

	// src: PDB 1.10.155 (class and members)
	struct VertexMap
	{
		VertexMap() : m_section(-1), m_index(-1) {}

		int m_section;
		int m_index;
	};

	// src: PDB 1.10.155 (class and members)
	struct PrimitiveMap
	{
		int m_sources[2];
	};

	// src: PDB 1.10.155 (class and members)
	struct DataSorter
	{
		DataSorter(const hknpCompressedMeshShapeTreeDataRunData* data) : m_data(data) {}
		bool operator()(int x, int y) const { return m_data[x] < m_data[y]; }

		const hknpCompressedMeshShapeTreeDataRunData* m_data;
	};

	struct Utilities
	{
		// src: PDB 1.10.155 (class and members)
		struct QuantizersInfos
		{
			int m_size[3];
			int m_count[3];
			int m_numTags;
		};

		template <typename ProviderT>
		static bool buildStep3(const BuildConfig& config, QuantizersInfos& qInfos, ProviderT& provider, BuildMapping& mapping, hkArray<Quad>& quads, hkArray<SubTree>& roots, DynamicTree& masterTree, hkcdStaticMeshTree& mesh);
	};

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<DataRunT> m_primitiveDataRuns;
};

struct hknpShapeInstance;

// src: PDB 1.10.155 (class and members)
class hknpCompressedMeshShapeCinfo
{
public:
	virtual ~hknpCompressedMeshShapeCinfo();
	virtual int getNumVertices() const = 0;
	virtual int getNumTriangles() const = 0;
	virtual void getVertex(int index, hkVector4& vertexOut) const = 0;
	virtual void getIndices(int index, int* indices) const = 0;
	virtual hkUint16 getTriangleShapeTag(int index) const;
	virtual int getNumConvexShapes() const = 0;
	virtual const hknpShapeInstance& getConvexShape(int index) const = 0;
	virtual hkUint16 getConvexShapeTag(int index) const;

	hkReal m_convexRadius;
	hkBool m_mergeCoplanarTriangles;
	hkReal m_mergeCoplanarTrianglesTolerance;
	hkBool m_flagInteriorTriangles;
	hkReal m_triangleDegeneracyTolerance;
	hkReal m_maxConvexShapeError;
	hkBool m_preserveVertexOrder;
	hkBool m_optimizeForSpeed;
	hkArray<hkUint32>* m_triangleIndexToShapeKeyMap;
	hkArray<hkUint8>* m_triangleIndexToVertexOrderMap;
};

// src: PDB 1.10.155 (class and members)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> 
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
};

namespace hknpCompressedMeshShapeInternals
{
	// src: PDB 1.10.155 (class and members)
	struct GeometryProvider
	{
		// src: PDB 1.10.155 (class and members)
		struct PrimitiveCache
		{
			hkAabb m_aabb;
			hkArray<hkVector4> m_vertices;
		};

		int getNumTriangles() const { return m_cInfo.getNumTriangles(); }
		void getIndices(int ti, int* indices) const { m_cInfo.getIndices(ti, indices); }
		template <typename T>
		void getTriangleData(int ti, T& data) const { data = m_cInfo.getTriangleShapeTag(ti); }
		void getCustomPrimitiveInfos(int cpi, hkcdStaticMeshTreeBase::BuildCustomInfos& infos) const;
		template <typename T>
		void getCustomPrimitiveData(int cpi, T& data) const { data = m_cInfo.getConvexShapeTag(cpi); }
		void getCustomPrimitiveVertex(int cpi, int vi, hkVector4& vertexOut) const { vertexOut = m_primitiveCaches[cpi]->m_vertices[vi]; }

		const hknpCompressedMeshShapeCinfo& m_cInfo;
		mutable hkArray<PrimitiveCache*> m_primitiveCaches;
	};
}

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTree;
typedef MeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> MeshProvider;

// src: PC_PDB_2019 0x14158ebd0
template <>
template <>
bool MeshTree::Utilities::buildStep3<MeshProvider>(const BuildConfig& config, QuantizersInfos& qInfos, MeshProvider& provider, BuildMapping& mapping, hkArray<Quad>& quads, hkArray<SubTree>& roots, DynamicTree& masterTree, MeshTree& mesh)
{
	const int firstTriangle = quads.getSize();
	const int firstCustom = firstTriangle + provider.getNumTriangles();

	// Split the subtrees that are too large for one section.
	for (int i = 0; i < roots.getSize(); ++i)
	{
		if (roots[i].m_numLeaves >= 128 || roots[i].countVertices(masterTree, provider, quads) >= 256)
		{
			const int subtreeLayer = roots[i].m_layer;
			const DynamicTree::Node* splitNode = masterTree.getNode(roots[i].m_node);
			roots.pushBack(SubTree(masterTree, splitNode->getChild(1), subtreeLayer));
			roots[i--] = SubTree(masterTree, splitNode->getChild(0), subtreeLayer);
		}
	}

	mesh.m_sections.setSize(roots.getSize());
	hkString::memSet(mesh.m_sections.begin(), 0, mesh.m_sections.getSize() * sizeof(Section));

	int numShared = 0;
	int numLocal = 0;
	int numAllPrimitives = 0;
	hkArray<VertexMap> vertexMaps(provider.getNumVertices(), VertexMap());
	hkAabb meshDomain; masterTree.getNode(masterTree.m_root)->getAabb(meshDomain);
	CodecParameters sharedParms; VertexCODEC<hkUint64, 21, 21>::setupParameters(meshDomain, sharedParms);
	int sources[2] = { -1, -1 };
	hkArray<RootToSectionData> sections(roots.getSize());

	hkArray<hkPointerMap<int, int> > externVerticesMaps;
	if (config.m_vrp == BuildConfig::VRP_EXTERN)
	{
		externVerticesMaps.setSize(roots.getSize());
	}

	// Decide which vertices are local to a section and which are shared.
	{
		int numPromoted = 0;
		for (int rootIndex = 0; rootIndex < roots.getSize(); ++rootIndex)
		{
			hkAabb rootAabb; masterTree.getNode(roots[rootIndex].m_node)->getAabb(rootAabb);

			LeavesDataCollector leafCollector(sections[rootIndex]);
			masterTree.collectLeavesWithCollector(roots[rootIndex].m_node, leafCollector);

			const int numPrimitives = sections[rootIndex].numPrimitives();

			numAllPrimitives += numPrimitives;

			for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				const int customIndex = (int)sections[rootIndex].m_data[primitiveIndex] - firstCustom;
				if (customIndex >= 0)
				{
					BuildCustomInfos bci; provider.getCustomPrimitiveInfos(customIndex, bci);
					numShared += bci.m_numVertices;
				}
				else if (config.m_vrp != BuildConfig::VRP_EXTERN)
				{
					int indices[4] = { 0, 0, 0, 0 };
					{
						const int item = (int)sections[rootIndex].m_data[primitiveIndex];
						if (item >= firstTriangle)
						{
							sources[0] = item - quads.getSize();
							sources[1] = -1;
							provider.getIndices(sources[0], indices);
							indices[3] = indices[2];
						}
						else
						{
							const Quad& quad = quads[item];
							sources[0] = quad.m_edges[0].m_t;
							sources[1] = quad.m_edges[1].m_t;
							indices[0] = quad.index(provider, 0);
							indices[1] = quad.index(provider, 1);
							indices[2] = quad.index(provider, 2);
							indices[3] = quad.index(provider, 3);
						}
					}
					for (int i = 0; i < 4; ++i)
					{
						VertexMap& mapEntry = vertexMaps[indices[i]];
						if (mapEntry.m_section != -2)
						{
							if (config.m_vrp == BuildConfig::VRP_EMBED_GLOBAL)
							{
								numLocal++;
								mapEntry.m_section = rootIndex + 1;
							}
							else if (config.m_vertexHasFlags)
							{
								hkVector4 vertex; provider.getVertex(indices[i], vertex);
								const int flagBits = vertex.getInt24W();
								if (flagBits & 1)
								{
									numLocal++;
									mapEntry.m_section = rootIndex + 1;
								}
							}

							if (mapEntry.m_section == -1 && config.m_maxCompressionError < 3.40282e+38f)
							{
								hkVector4 vertex; provider.getVertex(indices[i], vertex);
								hkVector4 unpacked; VertexCODEC<hkUint32, 11, 11>::roundTrip(rootAabb, vertex, unpacked);
								const hkSimdReal distance = vertex.distanceTo<HK_ACC_FULL, HK_SQRT_SET_ZERO>(unpacked);
								if (distance.getReal() > config.m_maxCompressionError)
								{
									numPromoted++;
									numLocal++;
									mapEntry.m_section = rootIndex + 1;
								}
							}

							if (mapEntry.m_section == -1) { numLocal++; mapEntry.m_section = rootIndex; }
							else if (mapEntry.m_section != rootIndex) { numLocal--; numShared++; mapEntry.m_section = -2; }
						}
					}
				}
			}
		}

		if ((config.m_verbosity & 1) && numPromoted)
		{
			char reportBuf[512];
			hkErrStream ostr(reportBuf, sizeof(reportBuf));
			ostr << "Promoted " << numPromoted << " vertices in order to comply with compression error constraint.";
			hkError::messageReport(0, reportBuf, 0, 0);
		}

		// The quantization domain of each section.
		for (int rootIndex = 0; rootIndex < roots.getSize(); ++rootIndex)
		{
			Section& section = mesh.m_sections[rootIndex];
			const int numPrimitives = sections[rootIndex].numPrimitives();
			hkAabb quantizationDomain; quantizationDomain.setEmpty();
			for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				if ((int)sections[rootIndex].m_data[primitiveIndex] - firstCustom < 0)
				{
					int indices[4] = { 0, 0, 0, 0 };
					{
						const int item = (int)sections[rootIndex].m_data[primitiveIndex];
						if (item >= firstTriangle)
						{
							sources[0] = item - quads.getSize();
							sources[1] = -1;
							provider.getIndices(sources[0], indices);
							indices[3] = indices[2];
						}
						else
						{
							const Quad& quad = quads[item];
							sources[0] = quad.m_edges[0].m_t;
							sources[1] = quad.m_edges[1].m_t;
							indices[0] = quad.index(provider, 0);
							indices[1] = quad.index(provider, 1);
							indices[2] = quad.index(provider, 2);
							indices[3] = quad.index(provider, 3);
						}
					}
					for (int i = 0; i < 4; ++i)
					{
						if (vertexMaps[indices[i]].m_section != -2)
						{
							hkVector4 x; provider.getVertex(indices[i], x);
							quantizationDomain.includePoint(x);
						}
					}
				}
			}
			sections[rootIndex].m_aabb = quantizationDomain;

			CodecParameters codecParms;
			VertexCODEC<hkUint32, 11, 11>::setupParameters(quantizationDomain, codecParms);
			codecParms.store(section.m_codecParms);
		}

		mesh.m_primitives.reserve(numAllPrimitives);
		mesh.m_sharedVerticesIndex.reserve(numShared * 4);
		mesh.m_sharedVertices.reserve(numShared);
		mesh.m_packedVertices.reserve(numLocal);

		// Pack the local vertices and refit the tree to what the packed vertices decode to.
		for (int rootIndex = 0; rootIndex < roots.getSize(); ++rootIndex)
		{
			Section& section = mesh.m_sections[rootIndex];
			CodecParameters packedParms; packedParms.load(section.m_codecParms);
			RootToSectionData& data = sections[rootIndex];
			const int numPrimitives = data.numPrimitives();
			section.m_numPackedVertices = 0;
			section.m_firstPackedVertex = mesh.m_packedVertices.getSize();

			for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				hkAabb leafAabb; masterTree.getNode(data.m_leaves[primitiveIndex])->getAabb(leafAabb);
				const int customIndex = (int)sections[rootIndex].m_data[primitiveIndex] - firstCustom;
				if (customIndex < 0)
				{
					int indices[4] = { 0, 0, 0, 0 };
					{
						const int item = (int)sections[rootIndex].m_data[primitiveIndex];
						if (item >= firstTriangle)
						{
							sources[0] = item - quads.getSize();
							sources[1] = -1;
							provider.getIndices(sources[0], indices);
							indices[3] = indices[2];
						}
						else
						{
							const Quad& quad = quads[item];
							sources[0] = quad.m_edges[0].m_t;
							sources[1] = quad.m_edges[1].m_t;
							indices[0] = quad.index(provider, 0);
							indices[1] = quad.index(provider, 1);
							indices[2] = quad.index(provider, 2);
							indices[3] = quad.index(provider, 3);
						}
					}
					for (int i = 0; i < 4; ++i)
					{
						VertexMap& mapEntry = vertexMaps[indices[i]];
						if (mapEntry.m_section == rootIndex)
						{
							if (mapEntry.m_index == -1)
							{
								mapEntry.m_index = section.m_numPackedVertices++;
								hkVector4 orgVertex; provider.getVertex(indices[i], orgVertex);
								VertexCODEC<hkUint32, 11, 11>::encode(data.m_aabb, orgVertex, mesh.m_packedVertices.expandOne());
							}

							hkVector4 decoded;
							VertexCODEC<hkUint32, 11, 11>::decode(packedParms, mesh.m_packedVertices[section.m_firstPackedVertex + mapEntry.m_index], decoded);
							leafAabb.includePoint(decoded);
						}
						else if (mapEntry.m_section == -2)
						{
							hkVector4 orgVertex, decoded; hkUint64 qtzVertex;
							provider.getVertex(indices[i], orgVertex);
							VertexCODEC<hkUint64, 21, 21>::encode(meshDomain, orgVertex, qtzVertex);
							VertexCODEC<hkUint64, 21, 21>::decode(sharedParms, qtzVertex, decoded);
							leafAabb.includePoint(decoded);
						}
						else
						{
							hkPointerMap<int, int>& externVertices = externVerticesMaps[rootIndex];
							if (!externVertices.hasKey(indices[i]))
							{
								hkVector4 orgVertex; provider.getVertex(indices[i], orgVertex);
								externVertices.insert(indices[i], section.m_numPackedVertices++);
								mesh.m_packedVertices.expandOne() = indices[i];
								leafAabb.includePoint(orgVertex);
							}
							mapEntry.m_index = 0;
						}
					}
				}
				else
				{
					BuildCustomInfos bci; provider.getCustomPrimitiveInfos(customIndex, bci);
					for (int i = 0; i < bci.m_numVertices; ++i)
					{
						hkVector4 orgVertex, decoded; hkUint64 qtzVertex;
						provider.getCustomPrimitiveVertex(customIndex, i, orgVertex);
						VertexCODEC<hkUint64, 21, 21>::encode(meshDomain, orgVertex, qtzVertex);
						VertexCODEC<hkUint64, 21, 21>::decode(sharedParms, qtzVertex, decoded);
						leafAabb.includePoint(decoded);
					}
				}

				leafAabb.setIntersection(leafAabb, meshDomain);
				masterTree.refitUpdate(data.m_leaves[primitiveIndex], leafAabb);
			}
		}
	}

	hkFixedInplaceArray<hknpCompressedMeshShapeTreeDataRunData, 128> primitiveData;
	hkFixedInplaceArray<int, 128> primitiveIndices;
	hkFixedInplaceArray<int, 128> primitiveRevIndices;
	hkFixedInplaceArray<PrimitiveMap, 128> primitiveMaps;
	hkFixedInplaceArray<Primitive, 128> primitiveBuffer;
	hkArray<hkInt16>::Temp sharedIndexOf(65536 + 256);
	DynamicTree branch; branch.reserveLeaves(128);
	int pageIndex = 0;
	int numPageVertices = 0;
	for (int rootIndex = 0; rootIndex < roots.getSize(); ++rootIndex)
	{
		Section& section = mesh.m_sections[rootIndex];
		const int numPrimitives = sections[rootIndex].numPrimitives();
		const int sharedIndexStart = mesh.m_sharedVerticesIndex.getSize();
		const int primitiveStart = mesh.m_primitives.getSize();
		const int sharedStart = mesh.m_sharedVertices.getSize();

		// Take the tree of the section out of the master tree.
		masterTree.detachBranch(roots[rootIndex].m_node, rootIndex, branch);
		{
			BranchLeavesRemapCollector leafRemap;
			branch.collectLeavesWithCollector(branch.m_root, leafRemap);
		}
		section.convertFromDynamicTree(branch);

		const int firstIndexOfPass = mesh.m_sharedVerticesIndex.getSize();
		// A second pass starts a new page when the shared vertices do not fit.
		for (int pass = 0; pass < 2; ++pass)
		{
			for (int i = 0; i < sharedIndexOf.getSize(); ++i) sharedIndexOf[i] = -1;

			section.m_sharedVertices.setFirstShared(sharedIndexStart);
			section.m_sharedVertices.setFirstLocal(section.m_numPackedVertices);
			section.m_primitives.setFirst(mesh.m_primitives.getSize());
			section.m_primitives.setCount((hkUint8)numPrimitives);
			section.m_dataRuns.setFirst(mesh.m_primitiveDataRuns.getSize());
			section.m_dataRuns.setCount(0);
			section.m_page = (hkUint8)pageIndex;
			section.m_numSharedIndices = 0;
			section.m_flags = 0;
			section.m_layerData = (hkUint8)roots[rootIndex].m_layer;

			primitiveRevIndices.setSize(numPrimitives);
			primitiveIndices.setSize(numPrimitives);
			primitiveData.setSize(numPrimitives);
			primitiveMaps.setSize(numPrimitives);
			for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				primitiveIndices[primitiveIndex] = primitiveIndex;

				Primitive& newPrimitive = mesh.m_primitives.expandOne();
				const int customIndex = (int)sections[rootIndex].m_data[primitiveIndex] - firstCustom;
				if (customIndex >= 0)
				{
					const hkUint8 leafIndex = (hkUint8)section.findLeafByValue(primitiveIndex);
					const hkUint8 indexStart = (hkUint8)(section.m_numPackedVertices + mesh.m_sharedVerticesIndex.getSize() - sharedIndexStart);
					const int firstVertex = mesh.m_sharedVertices.getSize();
					hkAabb domain; section.getNodeAabb(leafIndex, domain);
					BuildCustomInfos bci; provider.getCustomPrimitiveInfos(customIndex, bci);
					hkSimdReal maxError; maxError.setFromFloat(bci.m_maxError);

					newPrimitive.m_indices[0] = indexStart;
					newPrimitive.m_indices[1] = leafIndex;
					newPrimitive.m_indices[2] = leafIndex;
					newPrimitive.m_indices[3] = leafIndex;

					// Two bytes for each vertex.
					if (bci.m_compression == CM_LOCAL_2 || bci.m_compression == CM_AUTO)
					{
						const int numWords = (int)((bci.m_numVertices + 1) * sizeof(hkUint16) / sizeof(hkUint64));
						CodecParameters codecParms; VertexCODEC<hkUint16, 5, 5>::setupParameters(domain, codecParms);
						hkUint16* packedOut = (hkUint16*)mesh.m_sharedVertices.expandBy(numWords);
						bool fits = true;
						for (int i = 0; i < bci.m_numVertices; ++i)
						{
							hkVector4 x; provider.getCustomPrimitiveVertex(customIndex, i, x);
							VertexCODEC<hkUint16, 5, 5>::encode(domain, x, packedOut[i]);
							if (bci.m_compression == CM_AUTO)
							{
								hkVector4 unpackedX;
								VertexCODEC<hkUint16, 5, 5>::decode(codecParms, packedOut[i], unpackedX);
								if (unpackedX.distanceTo(x) > maxError)
								{
									mesh.m_sharedVertices.setSize(firstVertex);
									fits = false;
									break;
								}
							}
						}
						if (fits) bci.m_compression = CM_LOCAL_2;
					}

					// Four bytes for each vertex.
					if (bci.m_compression == CM_LOCAL_4 || bci.m_compression == CM_AUTO)
					{
						const int numWords = (int)((bci.m_numVertices + 1) * sizeof(hkUint32) / sizeof(hkUint64));
						CodecParameters codecParms; VertexCODEC<hkUint32, 11, 11>::setupParameters(domain, codecParms);
						hkUint32* packedOut = (hkUint32*)mesh.m_sharedVertices.expandBy(numWords);
						bool fits = true;
						for (int i = 0; i < bci.m_numVertices; ++i)
						{
							hkVector4 x; provider.getCustomPrimitiveVertex(customIndex, i, x);
							VertexCODEC<hkUint32, 11, 11>::encode(domain, x, packedOut[i]);
							if (bci.m_compression == CM_AUTO)
							{
								hkVector4 unpackedX;
								VertexCODEC<hkUint32, 11, 11>::decode(codecParms, packedOut[i], unpackedX);
								if (unpackedX.distanceTo(x) > maxError)
								{
									mesh.m_sharedVertices.setSize(firstVertex);
									fits = false;
									break;
								}
							}
						}
						if (fits) bci.m_compression = CM_LOCAL_4;
					}

					// Eight bytes for each vertex, in the domain of the mesh.
					if (bci.m_compression == CM_GLOBAL || bci.m_compression == CM_AUTO)
					{
						hkUint64* packedOut = mesh.m_sharedVertices.expandBy(bci.m_numVertices);
						for (int i = 0; i < bci.m_numVertices; ++i)
						{
							hkVector4 x; provider.getCustomPrimitiveVertex(customIndex, i, x);
							VertexCODEC<hkUint64, 21, 21>::encode(meshDomain, x, packedOut[i]);
						}

						bci.m_compression = CM_GLOBAL;
					}

					{
						const int numBlocks = mesh.m_sharedVertices.getSize() - firstVertex;
						switch (bci.m_compression)
						{
							case CM_LOCAL_2: swapBlocks<hkUint16>(mesh.m_sharedVertices.begin() + firstVertex, numBlocks); break;
							case CM_LOCAL_4: swapBlocks<hkUint32>(mesh.m_sharedVertices.begin() + firstVertex, numBlocks); break;
						}
					}

					if (bci.m_compression == CM_LOCAL_2 || bci.m_compression == CM_LOCAL_4)
					{
						section.m_flags |= Section::SF_REQUIRE_TREE;
					}

					qInfos.m_count[bci.m_compression] += bci.m_numVertices;
					qInfos.m_size[bci.m_compression] += (mesh.m_sharedVertices.getSize() - firstVertex) * sizeof(hkUint64);
					qInfos.m_numTags += bci.m_tags.getSize();

					const hkUint16 vertexBits = (hkUint16)((bci.m_numVertices & 0xff) << 8);
					const hkUint16 tagBits = (hkUint16)((bci.m_tags.getSize() & 3) << 6);
					const hkUint16 compressionBits = (hkUint16)((bci.m_compression & 3) << 4);
					const hkUint16 typeBits = (hkUint16)(bci.m_customType & 0xf);
					const hkUint16 header = vertexBits | tagBits | compressionBits | typeBits;

					mesh.m_sharedVerticesIndex.pushBack(header);
					mesh.m_sharedVerticesIndex.pushBack((hkUint16)numPageVertices);

					for (int i = 0; i < bci.m_tags.getSize(); ++i)
					{
						mesh.m_sharedVerticesIndex.pushBack(bci.m_tags[i]);
					}

					numPageVertices += mesh.m_sharedVertices.getSize() - firstVertex;

					primitiveMaps[primitiveIndex].m_sources[0] = -(customIndex + 1);
					primitiveMaps[primitiveIndex].m_sources[1] = 0;
					provider.getCustomPrimitiveData(customIndex, primitiveData[primitiveIndex]);
				}
				else
				{
					int indices[4] = { 0, 0, 0, 0 };
					{
						const int item = (int)sections[rootIndex].m_data[primitiveIndex];
						if (item >= firstTriangle)
						{
							sources[0] = item - quads.getSize();
							sources[1] = -1;
							provider.getIndices(sources[0], indices);
							indices[3] = indices[2];
						}
						else
						{
							const Quad& quad = quads[item];
							sources[0] = quad.m_edges[0].m_t;
							sources[1] = quad.m_edges[1].m_t;
							indices[0] = quad.index(provider, 0);
							indices[1] = quad.index(provider, 1);
							indices[2] = quad.index(provider, 2);
							indices[3] = quad.index(provider, 3);
						}
					}
					for (int corner = 0; corner < 4; ++corner)
					{
						VertexMap& mapEntry = vertexMaps[indices[corner]];
						if (mapEntry.m_index < 0)
						{
							mapEntry.m_index = numPageVertices++;

							hkVector4 x; provider.getVertex(indices[corner], x);
							VertexCODEC<hkUint64, 21, 21>::encode(meshDomain, x, mesh.m_sharedVertices.expandOne());
						}
						if (mapEntry.m_section == -2)
						{
							if (sharedIndexOf[mapEntry.m_index] == -1)
							{
								sharedIndexOf[mapEntry.m_index] = (hkInt16)(section.m_numPackedVertices + mesh.m_sharedVerticesIndex.getSize() - sharedIndexStart);
								mesh.m_sharedVerticesIndex.pushBack((hkUint16)mapEntry.m_index);
							}
							newPrimitive.m_indices[corner] = (hkUint8)sharedIndexOf[mapEntry.m_index];
						}
						else if (mapEntry.m_section != -1)
						{
							newPrimitive.m_indices[corner] = (hkUint8)mapEntry.m_index;
						}
						else
						{
							int externIndex = 0; externVerticesMaps[rootIndex].get(indices[corner], &externIndex);
							newPrimitive.m_indices[corner] = (hkUint8)externIndex;
						}
					}

					primitiveMaps[primitiveIndex].m_sources[0] = sources[0];
					primitiveMaps[primitiveIndex].m_sources[1] = sources[1];
					provider.getTriangleData(sources[0], primitiveData[primitiveIndex]);
				}

				if (numPageVertices > 65536) break;
			}

			if (numPageVertices > 65536)
			{
				// Undo the section and start a new page.
				mesh.m_primitives.setSize(primitiveStart);
				mesh.m_sharedVertices.setSize(sharedStart);
				mesh.m_sharedVerticesIndex.setSize(sharedIndexStart);

				while (mesh.m_sharedVertices.getSize() % 65536) mesh.m_sharedVertices.pushBack(0);

				for (int i = 0; i < vertexMaps.getSize(); ++i) if (vertexMaps[i].m_section == -2) vertexMaps[i].m_index = -1;

				numPageVertices = 0;
				pageIndex++;
			}
			else
			{
				break;
			}
		}

		const int numIndices = mesh.m_sharedVerticesIndex.getSize() - firstIndexOfPass;
		section.m_numSharedIndices = (hkUint8)numIndices;

		// Sort the primitives by their data.
		DataSorter byData(primitiveData.begin());
		hkAlgorithm::quickSort(primitiveIndices.begin(), primitiveIndices.getSize(), byData);

		for (int i = 0; i < numPrimitives; ++i)
		{
			primitiveRevIndices[primitiveIndices[i]] = i;
		}

		primitiveBuffer.clear();
		primitiveBuffer.append(mesh.m_primitives.begin() + section.m_primitives.getFirst(), numPrimitives);
		for (int i = 0; i < numPrimitives; ++i)
		{
			mesh.m_primitives[section.m_primitives.getFirst() + primitiveIndices[i]] = primitiveBuffer[i];
		}

		for (int i = 0; i < section.getNumNodes(); ++i)
		{
			if (!section.m_nodes[i].isInternal())
			{
				section.m_nodes[i].setData(primitiveIndices[section.m_nodes[i].getData()]);
			}
		}

		// Map the input triangles and custom primitives to their keys.
		for (int i = 0; i < primitiveMaps.getSize(); ++i)
		{
			const PrimitiveMap& sourceMap = primitiveMaps[i];
			const hkUint32 key = (rootIndex << 8) | (primitiveIndices[i] << 1);
			if (sourceMap.m_sources[0] < 0 && sourceMap.m_sources[1] == 0)
			{
				mapping.m_customIndexToKey[-(sourceMap.m_sources[0] + 1)] = key;
			}
			else
			{
				for (int j = 0; j < 2; ++j)
				{
					if (sourceMap.m_sources[j] >= 0)
					{
						mapping.m_triangleIndexToKey[sourceMap.m_sources[j]] = key | j;
					}
				}
			}
		}

		// Runs of equal data.
		for (int i = 0; i < numPrimitives;)
		{
			hknpCompressedMeshShapeTreeDataRun& dataRun = mesh.m_primitiveDataRuns.expandOne();
			dataRun.setValue(primitiveData[primitiveRevIndices[i]]);
			dataRun.setIndex(i);
			dataRun.setCount(1);
			for (int j = i + 1; j < numPrimitives; ++j)
			{
				if (dataRun.getValue() == primitiveData[primitiveRevIndices[j]])
					dataRun.setCount(dataRun.getCount() + 1);
				else
					break;
			}
			i += dataRun.getCount();
			section.m_dataRuns.setCount(section.m_dataRuns.getCount() + 1);
		}

		// Share the runs with an earlier section that has the same ones.
		if (config.m_compactData)
		{
			const hknpCompressedMeshShapeTreeDataRun* sectionRuns = &mesh.m_primitiveDataRuns[section.m_dataRuns.getFirst()];
			for (int i = 0, n = section.m_dataRuns.getFirst() - section.m_dataRuns.getCount(); i < n; ++i)
			{
				bool same = true;
				const hknpCompressedMeshShapeTreeDataRun* earlierRuns = &mesh.m_primitiveDataRuns[i];
				for (int j = 0; j < (int)section.m_dataRuns.getCount(); ++j)
				{
					if (sectionRuns[j].getIndex() != earlierRuns[j].getIndex() || sectionRuns[j].getCount() != earlierRuns[j].getCount() || sectionRuns[j].getValue() != earlierRuns[j].getValue())
					{
						same = false;
						break;
					}
				}
				if (same)
				{
					section.m_dataRuns.setFirst(i);
					mesh.m_primitiveDataRuns.popBack(section.m_dataRuns.getCount());
					break;
				}
			}
		}
	}

	mesh.convertFromDynamicTree(masterTree);

	for (int i = 0; i < mesh.getNumNodes(); ++i)
	{
		if (!mesh.m_nodes[i].isInternal())
		{
			mesh.m_sections[mesh.m_nodes[i].getData()].m_leafIndex = (hkUint16)i;
		}
	}

	mesh.m_nodes.optimizeCapacity(0, true);
	mesh.m_primitives.optimizeCapacity(0, true);
	mesh.m_packedVertices.optimizeCapacity(0, true);
	mesh.m_sharedVertices.optimizeCapacity(0, true);
	mesh.m_sharedVerticesIndex.optimizeCapacity(0, true);
	mesh.m_primitiveDataRuns.optimizeCapacity(0, true);
	for (int i = 0; i < mesh.m_sections.getSize(); ++i) mesh.m_sections[i].m_nodes.optimizeCapacity(0, true);

	return true;
}
}   // namespace f4m_14158ebd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
