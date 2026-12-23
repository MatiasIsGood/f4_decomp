// src/f4staging/f4blk_1415c0000_d_f4_mhkvolatile-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"

// @f4 0x1415cd7c0
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_1415cd7c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HKVOLATILE_SPECIAL_MEMBERS 1

extern const hkIntVector DAT_143830df0;
extern const hkUint32 DAT_142dbe8c0[];

namespace hkAabbUtil
{
	void calcAabb(const hkTransformf& BtoA, const hkAabb& aabbInB, hkAabb& aabbOutA);
}

class hkcdVertex : public hkVector4f
{
public:
	__forceinline void assign(const hkVector4f& v) { m_quad = v.m_quad; }
	__forceinline hkcdVertex& operator=(const hkVector4f& v) { assign(v); return *this; }
};

template <typename T>
class hkRelArray
{
public:
	__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
	__forceinline int getSize() const { return m_size; }
	__forceinline void _setSize(int size) { m_size = hkUint16(size); }
	__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

template <typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector bits0, bits1;
		bits0.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&childA));
		bits0.setSplit8To32(bits0);
		bits1.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&childB));
		bits1.setSplit8To32(bits1);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits0);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits1);
		hkIntVector imaxA; imaxA.setAnd(bits0, DAT_143830df0);
		hkIntVector imaxB; imaxB.setAnd(bits1, DAT_143830df0);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }
	__forceinline const CodecType* getNode(int index, bool /*useCache*/ = true) const { return &m_nodes[index]; }
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }
	__forceinline hkUint32 isInternal(const NodeContext& context) const { return context->isInternal(); }

	__forceinline void initializeRootContext(NodeContext& context, bool /*useCache*/ = true) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache = true) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache = true) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}

	template <typename QueryType>
	__forceinline void processLeaf(const NodeContext& context, QueryType& query) const
	{
		query.processLeaf(context);
	}

	int findLeafByValue(int value) const;
	void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
};

template <typename StorageType>
int Tree<StorageType>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec& node = this->m_nodes[i];
		if (!node.isInternal() && value == node.getData())
		{
			return i;
		}
	}
	return -1;
}

template <typename StorageType>
void Tree<StorageType>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + node.getDelta() };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(getIndex(0), getIndex(1), getIndex(2), getIndex(3)); }
		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	template <int N>
	static __forceinline int fetchIndex(hkUint32 i)
	{
		return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1));
	}

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
			config.m_origin = aabb.m_min;
		}

		static __forceinline void decode(const T& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			hkVector4f v;
			if (sizeof(T) == 4)
			{
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8)
			{
				hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(offset, v, scale);
		}

		static __forceinline void decode(const T& vertex, const CodecParameters& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_origin, decoder.m_scale, output);
		}
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
		};
		struct Primitives
		{
			hkUint32 m_data;
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline int getCount() const { return m_data & 0xff; }
		};

		float m_codecParms[6];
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

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
	__forceinline operator hkUint16() const { return m_value; }
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;

	__forceinline int getIndex() const { return m_index; }
	__forceinline int getCount() const { return m_count; }
	__forceinline const hknpCompressedMeshShapeTreeDataRunData& getValue() const { return m_value; }
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Custom16Codec;

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline const Primitive& getPrimitive(int primitiveIndex) const { return m_primitives[primitiveIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return getPrimitive(primitiveIndex).getType(); }

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedParms, vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedVertices[index], m_packedParms, vertexOut);
			}
		}

		__forceinline void decodePrimitive(int primitiveIndex, hkVector4f* verticesOut) const
		{
			const Primitive& p = getPrimitive(primitiveIndex);
			decodeVertex(p.getIndex(0), verticesOut[0]);
			decodeVertex(p.getIndex(1), verticesOut[1]);
			decodeVertex(p.getIndex(2), verticesOut[2]);
			decodeVertex(p.getIndex(3), verticesOut[3]);
		}

		__forceinline hkUint32 getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		__forceinline int getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 6) & 3;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 4) & 3;
		}

		__forceinline int getCustomPrimitiveNumVertices(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] >> 8;
		}

		__forceinline int getCustomPrimitiveType(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] & 0xf;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		template <typename T, int BITS_X, int BITS_Y, int SWAP_N>
		static __forceinline void decompressCustomPrimitiveVertices(const T* data, int count, hkVector4fParameter origin, hkVector4fParameter scale, hkcdVertex* __restrict verticesOut)
		{
			typedef hkcdStaticMeshTreeBase::VertexCODEC<T, BITS_X, BITS_Y> Codec;
			int i = 0;
			for (; i < count - 1; i += 2)
			{
				Codec::decode(data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], origin, scale, verticesOut[i]);
				Codec::decode(data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i + 1)], origin, scale, verticesOut[i + 1]);
			}
			for (; i < count; ++i)
			{
				Codec::decode(data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], origin, scale, verticesOut[i]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(primitiveIndex);
			const int customIndex = p.getIndex(0);
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
			case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					decompressCustomPrimitiveVertices<hkUint64, 21, 21, 1>(data, count, m_sharedParms.m_origin, m_sharedParms.m_scale, verticesOut);
				}
				break;

			case 1:
				{
					const hkVector4f offset = aabb.m_min;
					CodecParameters config;
					PackedCodec::setupParameters(aabb, config);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<hkUint32, 11, 11, 2>(data32, count, offset, config.m_scale, verticesOut);
				}
				break;

			case 2:
				{
					const hkVector4f offset = aabb.m_min;
					CodecParameters config;
					Custom16Codec::setupParameters(aabb, config);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<hkUint16, 5, 5, 4>(data16, count, offset, config.m_scale, verticesOut);
				}
				break;

			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline const hknpCompressedMeshShapeTreeDataRunData& getPrimitiveData(int primitiveIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int bounds[2];
			bounds[0] = 0;
			bounds[1] = m_section->m_dataRuns.getCount() - 1;
			int n = bounds[1] - bounds[0] + 1;
			while (n > 4)
			{
				const int mid = (bounds[0] + bounds[1]) >> 1;
				const int offset = primitiveIndex - runs[mid].getIndex();
				if (offset >= 0)
				{
					if (offset < runs[mid].getCount())
					{
						return runs[mid].getValue();
					}
					bounds[0] = mid + 1;
				}
				else
				{
					bounds[1] = mid;
				}
				n = bounds[1] - bounds[0] + 1;
			}
			const DataRunType* run = &runs[bounds[0]];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->getIndex();
				if (offset >= 0 && offset < run->getCount())
				{
					found = run;
					break;
				}
			}
			return found->getValue();
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCompositeShape;

struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() { reset(); }
	__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }

	__forceinline hknpShapeKey getKey() const { return m_key; }
	__forceinline int getSize() const { return m_size; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
	}

	hknpShapeKey m_key;
	int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* other) { setFromInfo(*other); }

	__forceinline void setFromInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		hkPadSpu<const hknpBody*> m_body;
		hkPadSpu<const hknpShape*> m_rootShape;
		hkPadSpu<const hknpShape*> m_parentShape;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, hknpQueryFilterData* filterDataInOut) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkcdRay m_ray;
	hkPadSpu<float> m_accuracy;
	hkPadSpu<float> m_startTolerance;
	hkPadSpu<float> m_hitTolerance;
	hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
	void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
		const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
		const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
		const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
		hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
		IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
		IS_SPHERE_SHAPE = 1 << 8
	};

	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	__forceinline void init(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_flags.clear();
		m_numShapeKeyBits = 0;
		m_dispatchType = hkUint8(dispatchType);
		m_convexRadius = 0.0f;
		m_userData = 0;
	}
	__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType) { init(dispatchType); }

	virtual hknpShapeType::Enum getType() const;

	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
	__forceinline void init(int numVertices, hkReal radius, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(sizeOfBaseClass - 0x30);
		m_vertices._setSize(numVertices);
	}
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		init(numVertices, radius, sizeOfBaseClass);
	}
	static __forceinline hknpConvexShape* createInPlace(void* buffer, int numVertices, hkReal radius)
	{
		hknpConvexShape* shape = new (buffer) hknpConvexShape(numVertices, radius, sizeof(hknpConvexShape));
		shape->setMemorySizeAndFlags(0);
		return shape;
	}

	__forceinline const hkcdVertex* getVertices() const { return m_vertices.begin(); }
	__forceinline hkcdVertex* accessVertices() { return m_vertices.begin(); }
	__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

	hkUint64 m_reserved28;
	hkRelArray<hkcdVertex> m_vertices;
	hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
public:
	__forceinline void init(hkVector4fParameter center)
	{
		m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
		hkcdVertex* vertices = accessVertices();
		vertices[0] = static_cast<const hkcdVertex&>(center);
		vertices[1] = static_cast<const hkcdVertex&>(center);
		vertices[2] = static_cast<const hkcdVertex&>(center);
		vertices[3] = static_cast<const hkcdVertex&>(center);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(0);
		vertices[2].setInt24W(0);
		vertices[3].setInt24W(0);
	}

	__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		: hknpConvexShape(4, radius, sizeof(hknpSphereShape))
	{
		init(center);
	}

	static __forceinline hknpSphereShape* createInPlace(hkVector4fParameter center, hkReal radius, hkUint8* buffer, int /*bufferSize*/)
	{
		hknpSphereShape* shape = new (buffer) hknpSphereShape(center, radius);
		shape->setMemorySizeAndFlags(0);
		return shape;
	}

	virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	__forceinline void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
		const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
		const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
		const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
		m_planes._setSize(numPlanes);
		m_planes._setOffset(verticesEnd - 0x40);
		m_faces._setSize(numFaces);
		m_faces._setOffset(planesEnd - 0x44);
		m_indices._setSize(numIndices);
		m_indices._setOffset(facesEnd - 0x48);
	}

	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		init(numVertices, numFaces, numIndices, sizeOfBaseClass);
	}

	__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
	hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		: hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
	{
		init(a, b);
	}

	static __forceinline hknpCapsuleShape* createInPlace(hkVector4fParameter a, hkVector4fParameter b, hkReal radius, hkUint8* buffer, int /*bufferSize*/)
	{
		hknpCapsuleShape* shape = new (buffer) hknpCapsuleShape(a, b, radius);
		shape->setMemorySizeAndFlags(0);
		return shape;
	}

	virtual hknpShapeType::Enum getType() const;

protected:
	void init(hkVector4fParameter a, hkVector4fParameter b);

public:
	hkVector4f m_a;
	hkVector4f m_b;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
	{
		hkcdVertex* vertices = accessVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkVector4Util::setNormalOfTriangle(plane, a, b, c);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setXYZ_W(plane, -plane.dot<3>(a));
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(d);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(3);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}

	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		hkcdVertex* vertices = accessVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkVector4Util::setNormalOfTriangle(plane, a, b, c);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setXYZ_W(plane, -plane.dot<3>(a));
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(a);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(0);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}

	__forceinline void convertToSingleTriangle()
	{
		hkcdVertex* v = m_vertices.begin();
		v[3] = v[0];
	}
};

class hknpShapeUtil
{
public:
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
		hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut);

	static __forceinline void calcScalingParameters(const hknpConvexShape& convexShape,
		hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut)
	{
		const hkcdVertex* vertices = convexShape.getVertices();
		calcScalingParameters(convexShape.getType(), vertices, convexShape.getNumberOfVertices(), mode, scaleInOut, radiusInOut, offsetOut);
	}
};

template <typename ArrayType>
class hkBitFieldStorage
{
public:
	ArrayType m_words;
	int m_numBits;
};

template <typename Storage>
class hkBitFieldBase
{
public:
	__forceinline int getSize() const { return m_storage.m_numBits; }
	__forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }

	Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > hkBitField;

class hknpCompositeShape : public hknpShape
{
public:
	hkUint8 m_compositeData[0x38];
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	const void* m_data;
	hkBitField m_quadIsFlat;

	__forceinline hkBool32 isTrianglePartOfQuad(hknpShapeKey key) const
	{
		return m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1);
	}
};

static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(const hkVector4f& rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkVector4f dNear; dNear.setMul(rayInvDirection, aabb.m_min);
	hkVector4f dFar; dFar.setMul(aabb.m_max, rayInvDirection);
	hkVector4f tNearV; tNearV.setMin(dNear, dFar);
	hkVector4f tFarV; tFarV.setMax(dNear, dFar);
	hkSimdFloat32 maxFrac = *fractionInOut;
	hkSimdFloat32 nearVal = tNearV.horizontalMax<3>();
	hkSimdFloat32 farVal = tFarV.horizontalMin<3>();
	nearVal.setMax(nearVal, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	*fractionInOut = nearVal;
	farVal.setMin(farVal, maxFrac);
	return nearVal.isLessEqual(farVal);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkAabb shifted;
	shifted.m_min.setSub(aabb.m_min, ray.m_origin);
	shifted.m_max.setSub(aabb.m_max, ray.m_origin);
	return hkcdRayDirectionAabbIntersect(ray.m_invDirection, shifted, fractionInOut);
}

namespace hknpCompressedMeshShapeInternals
{
struct KeyMask;

struct BaseUnaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
{
	int m_bitsShift;
	const KeyMask* m_mask;

	__forceinline bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hknpShapeKey primitiveKey) const
	{
		return !mask || mask->isShapeKeyEnabled(primitiveKey << m_bitsShift);
	}
};

static __forceinline const hknpShape* decodeCustomPrimitive(
	const hknpCompressedMeshShapeTree::Decoder& decoder,
	int primitiveIndex,
	hkReal defaultRadius,
	hkVector4fParameter scale,
	hkUint8* shapeBuffer)
{
	enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

	hkReal radius;
	if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
	{
		radius = reinterpret_cast<const hkHalf&>(decoder.getCustomPrimitive(primitiveIndex)[2]).getReal();
	}
	else
	{
		radius = defaultRadius;
	}

	hkAabb aabb;
	if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == 0)
	{
		aabb.setEmpty();
	}
	else
	{
		decoder.getPrimitiveAabb(primitiveIndex, aabb);
	}

	int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
	const int shapeType = decoder.getCustomPrimitiveType(primitiveIndex);
	int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);

	hkcdVertex customVertices[2];
	hknpConvexShape* shape;
	hkcdVertex* vertices;
	if (shapeType == CUSTOM_CONVEX)
	{
		hknpConvexShape* convex = hknpConvexShape::createInPlace(shapeBuffer, numAllocatedVertices, radius);
		vertices = convex->accessVertices();
		shape = convex;
	}
	else
	{
		radius = radius * scale(0);
		shape = 0;
		vertices = customVertices;
	}

	decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

	if (shapeType == CUSTOM_SPHERE)
	{
		shape = hknpSphereShape::createInPlace(vertices[0], radius, shapeBuffer, 512);
	}
	else if (shapeType == CUSTOM_CAPSULE)
	{
		shape = hknpCapsuleShape::createInPlace(vertices[0], vertices[1], radius, shapeBuffer, 512);
		numVertices = 8;
		numAllocatedVertices = 8;
	}

	hkcdVertex* shapeVertices = shape->accessVertices();
	for (int i = 0; i < numVertices; ++i)
	{
		shapeVertices[i].mul(scale);
		shapeVertices[i].setInt24W(i);
	}
	for (int i = numVertices; i < numAllocatedVertices; ++i)
	{
		shapeVertices[i] = shapeVertices[numVertices - 1];
	}
	return shape;
}

struct ShapeCastQueryBase : BaseUnaryQuery
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;

	hkTransformf m_queryToMesh;
	hknpCollisionQueryContext* m_queryContext;
	const hknpShapeCastQuery* m_query;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpQueryFilterData* m_targetShapeFilterData;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpCompositeShape* m_targetShape;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;
	hknpCollisionQueryCollector* m_startCollector;

	__forceinline hkSimdFloat32 getFraction() const
	{
		return m_collector->getEarlyOutThreshold();
	}

	__forceinline void processLeaf(int primitiveIndex)
	{
		const Primitive::Type pType = m_decoder.getPrimitiveType(primitiveIndex);
		if (pType == Primitive::INVALID)
		{
			return;
		}

		const hkBool32 isTriangleOrQuad = (pType == Primitive::TRIANGLE || pType == Primitive::QUAD);
		int numKeys = 1;
		hkVector4f vertices[4];
		__declspec(align(16)) hkUint8 shapeBuffer[2048];
		const hknpShape* targetChildShape;

		if (isTriangleOrQuad)
		{
			m_decoder.decodePrimitive(primitiveIndex, vertices);
			hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
			triangle->_setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
			triangle->m_convexRadius = m_targetShape->m_convexRadius;
			targetChildShape = triangle;
			if (pType == Primitive::QUAD)
			{
				const hknpShapeKey quadKey = m_decoder.getPrimitiveKey(primitiveIndex);
				if (!static_cast<const hknpCompressedMeshShape*>(m_targetShape)->isTrianglePartOfQuad(quadKey))
				{
					numKeys = 2;
					triangle->convertToSingleTriangle();
				}
			}
		}
		else
		{
			targetChildShape = decodeCustomPrimitive(
				m_decoder,
				primitiveIndex,
				m_targetShape->m_convexRadius,
				hkVector4f::getConstant<HK_QUADREAL_1>(),
				shapeBuffer);
		}

		const hkUint16 targetShapeTag = m_decoder.getPrimitiveData(primitiveIndex);

		for (int i = 0; i < numKeys; ++i)
		{
			const hknpShapeKey targetPrimitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, i);
			if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask.val(), targetPrimitiveKey))
			{
				continue;
			}

			if (i > 0)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(vertices[0], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}

			hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
			hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
			targetChildShapeInfo.m_parentShape = m_targetShape;
			targetChildShapeInfo.m_shapeKeyPath.appendSubKey(targetPrimitiveKey, m_decoder.m_mesh->m_bitsPerKey);
			targetChildShapeInfo.m_shapeConvexRadius = targetChildShape->m_convexRadius;

			if (m_queryContext->m_shapeTagCodec)
			{
				m_targetShapeTagCodec->decode(
					targetShapeTag,
					hknpCollisionQueryType::SHAPE_CAST,
					m_targetShapeInfo->m_body.val(),
					m_targetShapeInfo->m_rootShape.val(),
					m_targetShape,
					targetChildShapeInfo.m_shapeKeyPath.getKey(),
					targetChildShape,
					&targetChildShapeFilterData);

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData = m_query->m_filterData;
					shapeFilterInputA.m_body = m_queryShapeInfo->m_body.val();
					shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape.val();
					shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape.val();
					shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
					shapeFilterInputA.m_shape = m_query->m_shape;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body.val();
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape.val();
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
					shapeFilterInputB.m_shape = targetChildShape;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
					{
						continue;
					}
				}
			}

			if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
			{
				hknpShapeUtil::calcScalingParameters(
					*static_cast<const hknpConvexShape*>(targetChildShape),
					hknpShape::ScaleMode(targetChildShapeInfo.m_shapeScaleMode.val()),
					&targetChildShapeInfo.m_shapeScale,
					&targetChildShapeInfo.m_shapeConvexRadius.ref(),
					&targetChildShapeInfo.m_shapeScaleOffset);
			}

			m_queryContext->m_dispatcher->castShape(
				m_queryContext,
				*m_query,
				*m_queryShapeInfo,
				targetChildShape,
				targetChildShapeFilterData,
				targetChildShapeInfo,
				m_queryToMesh,
				m_queryAndTargetSwapped,
				m_collector,
				m_startCollector);
		}
	}

	template <typename NodeContextType>
	__forceinline void processLeaf(const NodeContextType& leaf)
	{
		processLeaf(leaf->getData());
	}
};

struct ShapeCastQueryScaled : ShapeCastQueryBase
{
	hkcdRay m_ray;
	hkVector4f m_halfExtent;
	hkTransformf m_targetToWorldWithScale;
	mutable int m_selectResult;

	template <typename NodeContextType>
	__forceinline hkBool32 processNode(const NodeContextType& context) const
	{
		hkSimdFloat32 frac = getFraction();
		hkAabb aabb;
		hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, aabb);
		hkAabb enlarged;
		enlarged.m_min.setSub(aabb.m_min, m_halfExtent);
		enlarged.m_max.setAdd(m_halfExtent, aabb.m_max);
		return hkcdIntersectRayAabb(m_ray, enlarged, &frac);
	}

	template <typename NodeContextType>
	__forceinline int processChildren(const NodeContextType* children) const
	{
		hkAabb aabb0;
		hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, aabb0);
		hkAabb aabb1;
		hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, aabb1);
		hkAabb enlarged[2];
		enlarged[0].m_min.setSub(aabb0.m_min, m_halfExtent);
		enlarged[0].m_max.setAdd(m_halfExtent, aabb0.m_max);
		enlarged[1].m_min.setSub(aabb1.m_min, m_halfExtent);
		enlarged[1].m_max.setAdd(m_halfExtent, aabb1.m_max);
		hkSimdFloat32 f[2];
		f[0] = getFraction();
		f[1] = f[0];
		const hkBool32 hit0 = hkcdIntersectRayAabb(m_ray, enlarged[0], &f[0]);
		const hkBool32 hit1 = hkcdIntersectRayAabb(m_ray, enlarged[1], &f[1]);
		const int mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
		if (mask == 3)
		{
			m_selectResult = (f[1] < f[0]) ? 1 : 0;
		}
		return mask;
	}

	__forceinline int select() const { return m_selectResult; }
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
template <int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }
	__forceinline ElementType& push() { return m_stack.expandOne(); }
	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

template <template <int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template <typename TreeType, typename StackType, typename QueryType>
	static void unary(const TreeType& tree, StackType& stackInstance, QueryType& query);
};

// src: PC_PDB_2019 0x1415cd7c0
template <> template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
	hkcdStaticMeshTreeBase::Section,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
	hknpCompressedMeshShapeInternals::ShapeCastQueryScaled
>(
	const hkcdStaticMeshTreeBase::Section& tree,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance,
	hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& query)
{
	typedef hkcdStaticMeshTreeBase::Section TreeType;
	typedef hkcdTreeQueriesStacks::Dynamic<64, TreeType::Slot> LocalStackType;

	if (!tree.isEmpty())
	{
		LocalStackType& stack = reinterpret_cast<LocalStackType&>(stackInstance);
		const int stackBase = stack.getSize();
		TreeType::NodeContext context;

		for (int frontIndex = 0; frontIndex < 1; ++frontIndex)
		{
			tree.initializeRootContext(context, true);
			if (query.processNode(context))
			{
				for (;;)
				{
					if (tree.isInternal(context))
					{
						TreeType::NodeContext children[2];
						tree.fetchChildren(context, children, true);
						switch (query.processChildren(children))
						{
						case 0:
							goto pop_node;
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stack.push());
								context = children[first];
								continue;
							}
						}
					}
					else
					{
						tree.processLeaf(context, query);
					}

				pop_node:
					if (stack.getSize() > stackBase)
					{
						tree.setContextFromSlot(stack.pop(), context, true);
					}
					else
					{
						break;
					}
				}
			}
		}
	}
}
}   // namespace f4m_1415cd7c0
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
