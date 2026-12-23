// src/f4staging/f4blk_1415b0000_7_f5_mhkvolatile-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415b7e50
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_1415b7e50 {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HKVOLATILE_SPECIAL_MEMBERS 1

extern const hkUint32 DAT_142dbe8c0[];

class hkcdVertex : public hkVector4f
{
public:
	__forceinline void assign(const hkVector4f& v) { m_quad = v.m_quad; }
	__forceinline hkcdVertex& operator=(const hkVector4f& v) { assign(v); return *this; }
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
	hkUint8 m_xyz[3];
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
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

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

		__forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }
		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : ((index & ~(N - 1)) - (index & (N - 1)) + (N - 1));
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
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				static __declspec(align(16)) const hkUint32 maskX[4] = { 0x7ff, 0, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x7ff, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3ff, 0 };
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y); hkVector4f v; z.convertS32ToF32(v); output.setAddMul(offset, v, scale);
			}
			else
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				hkVector4f v; xyz.convertS32ToF32(v); output.setAddMul(offset, v, scale);
			}
		}

		static __forceinline void decode(const T& vertex, const CodecParameters& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_origin, decoder.m_scale, output);
		}
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices { hkUint32 m_data; };
		struct Primitives { hkUint32 m_data; };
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

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
	{
		static __declspec(align(16)) const hkUint32 maskX[4] = { 0x1fffff, 0, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x1fffff, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3fffff, 0 };
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
		hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
		z.setOr(z, x); z.setOr(z, y);
		hkVector4f v; z.convertS32ToF32(v);
		output.setAddMul(offset, v, scale);
	}

	static __forceinline void decode(const hkUint64& vertex, const CodecParameters& decoder, hkVector4f& output)
	{
		decode(vertex, decoder.m_origin, decoder.m_scale, output);
	}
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

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], parms, verticesOut[i]);
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], parms, verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], parms, verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* verticesOut, int maxVertices) const
		{
			const int customIndex = m_primitives[primitiveIndex].getIndex(0);
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
			case 0:
				{
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedParms, count, &m_sharedVertices[dataOffset], verticesOut);
				}
				break;

			case 1:
				{
					CodecParameters config;
					PackedCodec::setupParameters(aabb, config);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(config, count, reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;

			case 2:
				{
					CodecParameters config;
					Custom16Codec::setupParameters(aabb, config);
					decompressCustomPrimitiveVertices<Custom16Codec, hkUint16>(config, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;

			default:
				{
					if (1)
					{
						char assertBuf[512];
						hkErrStream ostr(assertBuf, sizeof(assertBuf));
						ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
						if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
						{
							__debugbreak();
						}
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

	struct BaseBinaryQuery
	{
		Decoder m_decoders[2];
	};
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX = 0,
		CONVEX_POLYTOPE = 1,
		SPHERE = 2,
		CAPSULE = 3,
		TRIANGLE = 4
	};
};

extern const hknpShapeType::Enum DAT_142dbdef0[];

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	enum Preset { INVALID_BODY_ID = 0x7fffffff };
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
	__forceinline hknpBodyId(Preset p) : hknpBodyIdBase(p) {}
	__forceinline explicit hknpBodyId(int v) : hknpBodyIdBase(v) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	enum Preset { INVALID_MATERIAL_ID = 0xffff };
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
	__forceinline hknpMaterialId(Preset p) : hknpMaterialIdBase(p) {}
	__forceinline explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody
{
public:
	__forceinline hknpBodyId getId() const { return m_id; }
	hkUint8 m_reserved00[0x60];
	hknpBodyId m_id;
};

class hknpShape : public hkReferencedObject
{
public:
	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const void* m_properties;
};

class hknpCompressedMeshShape : public hknpShape
{
public:
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

class hknpShapeKeyMask : public hkBaseObject
{
public:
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
	virtual void init();
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkPadSpu<float> m_maxDistance;
	hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

class hknpShapeUtil
{
public:
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
		hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut);
};

namespace hkcdGsk
{
	enum GetClosestPointStatus
	{
		STATUS_OK_NOT_PENTRATING = 0,
		STATUS_OK_PENETRATING = 1,
		STATUS_PD_HEURISTIC_SAMPLING = 2,
		STATUS_PD_OUT_OF_MEMORY = 3,
		STATUS_OK_FLAG = 4,
		STATUS_PD_DISTANCE_TOO_BIG = 5,
		STATUS_PENETRATING = 6,
		STATUS_PD_UNSOLVABLE = 7
	};

	struct GetClosestPointInput
	{
		__forceinline GetClosestPointInput()
		:	m_handlePenetration(1),
			m_coreCollisionTolerance(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>()),
			m_terminationGrowthRate(1.4f)
		{
		}

		hkTransformf m_aTb;
		hkPadSpu<hkUint32> m_handlePenetration;
		hkSimdFloat32 m_coreCollisionTolerance;
		hkPadSpu<float> m_terminationGrowthRate;
	};

	struct GetClosestPointOutput
	{
		hkSimdFloat32 m_distance;
		hkVector4f m_normalInA;
		hkVector4f m_pointAinA;
	};

	struct Cache
	{
		hkUint8 m_vertexIds[4];
		hkUint8 m_dimAb;
	};

	GetClosestPointStatus getClosestPoint(const hkcdVertex* vertsA, int numVertsA, const hkcdVertex* vertsB, int numVertsB,
		const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

static __forceinline void hkcdPointTriangleProject(
	hkVector4fParameter point,
	hkVector4fParameter vA,
	hkVector4fParameter vB,
	hkVector4fParameter vC,
	hkVector4f& closestPointOut)
{
	hkVector4f zero; zero.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
	hkVector4f one; one.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

	hkVector4f ab; ab.setSub(vB, vA);
	hkVector4f bc; bc.setSub(vC, vB);
	hkVector4f ca; ca.setSub(vA, vC);
	hkVector4f ap; ap.setSub(point, vA);
	hkVector4f bp; bp.setSub(point, vB);
	hkVector4f cp; cp.setSub(point, vC);

	hkVector4f normal; normal.setCross(ab, bc);
	hkVector4f c0; c0.setCross(ab, ap);
	hkVector4f c1; c1.setCross(bc, bp);
	hkVector4f c2; c2.setCross(ca, cp);

	hkVector4f dots;
	hkVector4Util::dot3_3vs3(c0, normal, c1, normal, c2, normal, dots);

	if (dots.greater(zero).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		hkSimdFloat32 ratio; ratio.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(normal.dot<3>(ap), normal.lengthSquared<3>());
		closestPointOut.setSubMul(point, normal, ratio);
	}
	else
	{
		hkVector4f edgeLenSq;
		hkVector4Util::dot3_3vs3(ab, ab, bc, bc, ca, ca, edgeLenSq);
		hkVector4f proj;
		hkVector4Util::dot3_3vs3(ap, ab, bp, bc, cp, ca, proj);
		hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, edgeLenSq);
		t.setClamped(t, zero, one);

		hkVector4f d0; d0.setSubMul(ap, ab, t.getComponent<0>());
		hkVector4f d1; d1.setSubMul(bp, bc, t.getComponent<1>());
		hkVector4f d2; d2.setSubMul(cp, ca, t.getComponent<2>());

		hkVector4f best; best.setSelect(d0.lengthSquared<3>().less(d1.lengthSquared<3>()), d0, d1);
		best.setSelect(best.lengthSquared<3>().less(d2.lengthSquared<3>()), best, d2);

		closestPointOut.setSub(point, best);
	}
}

static __forceinline void getClosestPointsConvexConvex(
	const hkcdVertex* verticesA, int numVerticesA, const hknpQueryFilterData& filterDataA, const hknpShapeQueryInfo& shapeInfoA,
	const hkcdVertex* verticesB, int numVerticesB, const hknpQueryFilterData& filterDataB, const hknpShapeQueryInfo& shapeInfoB,
	const hkTransformf& aToB, hknpCollisionQueryCollector* collector)
{
	const hkcdVertex* vertsA = verticesA;
	const hkcdVertex* vertsB = verticesB;
	if (shapeInfoA.m_shapeIsScaled)
	{
		hkcdVertex* scaledA = hkAllocateStack<hkcdVertex>(numVerticesA);
		for (hkLong i = 0; i < numVerticesA; ++i)
		{
			const hkcdVertex& vIn = verticesA[i];
			hkVector4f v;
			v.setMul(shapeInfoA.m_shapeScale, vIn);
			v.add(shapeInfoA.m_shapeScaleOffset);
			scaledA[i].setXYZ_W(v, vIn);
		}
		vertsA = scaledA;
	}
	if (shapeInfoB.m_shapeIsScaled)
	{
		hkcdVertex* scaledB = hkAllocateStack<hkcdVertex>(numVerticesB);
		for (hkLong i = 0; i < numVerticesB; ++i)
		{
			const hkcdVertex& vIn = verticesB[i];
			hkVector4f v;
			v.setMul(shapeInfoB.m_shapeScale, vIn);
			v.add(shapeInfoB.m_shapeScaleOffset);
			scaledB[i].setXYZ_W(v, vIn);
		}
		vertsB = scaledB;
	}

	const float radiusBf = shapeInfoB.m_shapeConvexRadius;
	const float radiusAf = shapeInfoA.m_shapeConvexRadius;
	const hkSimdFloat32 radiusB = hkSimdFloat32::fromFloat(radiusBf);
	const hkSimdFloat32 radiusA = hkSimdFloat32::fromFloat(radiusAf);
	const hkSimdFloat32 sumRadius = radiusA + radiusB;

	hkVector4f normal; normal.setZero();
	hkVector4f position; position.setZero();
	hkSimdFloat32 distance = collector->getEarlyOutThreshold();
	bool hit;

	if (numVerticesA == 1 && numVerticesB == 3)
	{
		hkVector4f pointInB;
		pointInB._setTransformedPos(aToB, vertsA[0]);
		hkVector4f closestPoint;
		hkcdPointTriangleProject(pointInB, vertsB[0], vertsB[1], vertsB[2], closestPoint);

		hkVector4f delta; delta.setSub(pointInB, closestPoint);
		hkSimdFloat32 dist = delta.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
		dist = dist - sumRadius;
		if (dist.isLess(distance))
		{
			hit = true;
			normal = delta;
			position.setAddMul(closestPoint, delta, radiusB);
			distance = dist;
		}
		else
		{
			hit = false;
		}
	}
	else
	{
		hkcdGsk::GetClosestPointInput input;
		input.m_aTb = aToB;

		hkcdGsk::Cache cache;
		*reinterpret_cast<hkUint32*>(cache.m_vertexIds) = 0;
		cache.m_dimAb = 0x41;

		hkcdGsk::GetClosestPointOutput output;
		hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(vertsB, numVerticesB, vertsA, numVerticesA, input, &cache, output);
		hkSimdFloat32 dist = output.m_distance - sumRadius;
		if (status <= hkcdGsk::STATUS_OK_FLAG && dist.isLess(distance))
		{
			hit = true;
			position.setSubMul(output.m_pointAinA, output.m_normalInA, radiusB);
			distance = dist;
			normal.setNeg<4>(output.m_normalInA);
		}
		else
		{
			hit = false;
		}
	}

	if (shapeInfoB.m_shapeIsScaled)
	{
		hkDeallocateStack(const_cast<hkcdVertex*>(vertsB), numVerticesB);
	}
	if (shapeInfoA.m_shapeIsScaled)
	{
		hkDeallocateStack(const_cast<hkcdVertex*>(vertsA), numVerticesA);
	}

	if (hit)
	{
		hknpCollisionResult result;
		result.m_fraction = distance.getReal();
		result.m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
		result.m_position._setTransformedPos(*shapeInfoB.m_shapeToWorld, position);
		result.m_normal._setRotatedDir(shapeInfoB.m_shapeToWorld->getRotation(), normal);
		result.m_queryBodyInfo.m_bodyId = shapeInfoA.m_body ? shapeInfoA.m_body->getId() : hknpBodyId::invalid();
		result.m_queryBodyInfo.m_shapeKey = shapeInfoA.m_shapeKeyPath.getKey();
		result.m_queryBodyInfo.m_shapeMaterialId = filterDataA.m_materialId;
		result.m_queryBodyInfo.m_shapeCollisionFilterInfo = filterDataA.m_collisionFilterInfo;
		result.m_queryBodyInfo.m_shapeUserData = filterDataA.m_userData;
		result.m_hitBodyInfo.m_bodyId = shapeInfoB.m_body ? shapeInfoB.m_body->getId() : hknpBodyId::invalid();
		result.m_hitBodyInfo.m_shapeKey = shapeInfoB.m_shapeKeyPath.getKey();
		result.m_hitBodyInfo.m_shapeMaterialId = filterDataB.m_materialId;
		result.m_hitBodyInfo.m_shapeCollisionFilterInfo = filterDataB.m_collisionFilterInfo;
		result.m_hitBodyInfo.m_shapeUserData = filterDataB.m_userData;
		collector->addHit(result);
	}
}

namespace hknpCompressedMeshShapeInternals
{
static __forceinline int decodePrimitiveVertices(
	const hknpCompressedMeshShapeTree::Decoder& decoder,
	int primitiveIndex,
	hkcdStaticMeshTreeBase::Primitive::Type pType,
	hkcdVertex* __restrict verticesOut,
	int* __restrict numVerticesOut,
	float defaultConvexRadius,
	float* __restrict convexRadiusOut)
{
	int numKeys = 1;
	float convexRadius = defaultConvexRadius;
	if (pType != hkcdStaticMeshTreeBase::Primitive::CUSTOM)
	{
		decoder.decodePrimitive(primitiveIndex, verticesOut);
		verticesOut[0].setInt24W(0);
		verticesOut[1].setInt24W(1);
		verticesOut[2].setInt24W(2);
		verticesOut[3].setInt24W(3);
		if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
		{
			numKeys = 2;
			verticesOut[4] = verticesOut[0];
			verticesOut[5] = verticesOut[2];
			verticesOut[6] = verticesOut[3];
			verticesOut[7] = verticesOut[0];
			verticesOut[3] = verticesOut[0];
			verticesOut[0].setInt24W(0);
			verticesOut[1].setInt24W(1);
			verticesOut[2].setInt24W(2);
			verticesOut[3].setInt24W(0);
			verticesOut[4].setInt24W(0);
			verticesOut[5].setInt24W(1);
			verticesOut[6].setInt24W(2);
			verticesOut[7].setInt24W(0);
		}
		*numVerticesOut = 4;
	}
	else
	{
		hkAabb aabb;
		if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == 0)
		{
			aabb.setEmpty();
		}
		else
		{
			decoder.getPrimitiveAabb(primitiveIndex, aabb);
		}

		int numVertices = decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, verticesOut, 112);
		for (int i = 0; i < numVertices; ++i)
		{
			verticesOut[i].setInt24W(i);
		}
		while (numVertices & 3)
		{
			verticesOut[numVertices] = verticesOut[numVertices - 1];
			++numVertices;
		}
		*numVerticesOut = numVertices;

		if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
		{
			convexRadius = reinterpret_cast<const hkHalf*>(&decoder.getCustomPrimitive(primitiveIndex)[2])->getReal();
		}
	}
	*convexRadiusOut = convexRadius;
	return numKeys;
}

struct BaseBinaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
{
	int m_bitsShiftA;
	int m_bitsShiftB;

	__forceinline bool filterPrimitiveKeyInA(hknpShapeKey key, const hknpShapeKeyMask* mask) const
	{
		return mask && !mask->isShapeKeyEnabled(key << m_bitsShiftA);
	}
	__forceinline bool filterPrimitiveKeyInB(hknpShapeKey key, const hknpShapeKeyMask* mask) const
	{
		return mask && !mask->isShapeKeyEnabled(key << m_bitsShiftB);
	}
};

struct GetClosestPointsToMeshQueryBase : BaseBinaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpClosestPointsQuery* m_query;
	const hknpCompressedMeshShape* m_queryShape;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpShapeTagCodec* m_queryShapeTagCodec;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hkTransformf m_queryToTarget;
	hkTransformf m_targetToQuery;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;

	template <typename NodeContextType>
	void processLeaves(const NodeContextType& leafA, const NodeContextType& leafB);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415b7e50
template <>
void hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase::processLeaves<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leafA,
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leafB)
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;

	int primitiveIndex[2];
	primitiveIndex[0] = leafA->getData();
	primitiveIndex[1] = leafB->getData();

	Primitive::Type pType[2];
	pType[0] = m_decoders[0].getPrimitiveType(primitiveIndex[0]);
	pType[1] = m_decoders[1].getPrimitiveType(primitiveIndex[1]);
	if (pType[0] == Primitive::INVALID || pType[1] == Primitive::INVALID)
	{
		return;
	}

	hkcdVertex vertexBuffer[2][112];
	const hkcdVertex* vertices[2] = { vertexBuffer[0], vertexBuffer[1] };
	int numVertices[2];
	int numKeys[2];
	float convexRadius[2];
	hkUint16 shapeTag[2];
	const hknpCompressedMeshShape* shapes[2] = { m_queryShape, m_targetShape };

	for (int i = 0; i < 2; ++i)
	{
		shapeTag[i] = m_decoders[i].getPrimitiveData(primitiveIndex[i]);
		numKeys[i] = decodePrimitiveVertices(m_decoders[i], primitiveIndex[i], pType[i], vertexBuffer[i], &numVertices[i], shapes[i]->m_convexRadius, &convexRadius[i]);
	}

	for (int i = 0; i < numKeys[0]; ++i)
	{
		const hknpShapeKey keyA = m_decoders[0].getPrimitiveKey(primitiveIndex[0], i);
		if (filterPrimitiveKeyInA(keyA, m_queryShapeInfo->m_shapeKeyMask))
		{
			continue;
		}

		hknpShapeQueryInfo queryChildShapeInfo; queryChildShapeInfo.setFromInfo(*m_queryShapeInfo);
		queryChildShapeInfo.m_shapeKeyPath.appendSubKey(keyA, m_decoders[0].m_mesh->m_bitsPerKey);
		queryChildShapeInfo.m_shapeConvexRadius = convexRadius[0];

		if (i == 1)
		{
			vertices[0] = &vertexBuffer[0][4];
		}

		for (int j = 0; j < numKeys[1]; ++j)
		{
			const hknpShapeKey keyB = m_decoders[1].getPrimitiveKey(primitiveIndex[1], j);
			if (filterPrimitiveKeyInB(keyB, m_targetShapeInfo->m_shapeKeyMask))
			{
				continue;
			}

			hknpQueryFilterData queryShapeFilterData = m_query->m_filterData;
			hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
			hknpShapeQueryInfo targetChildShapeInfo; targetChildShapeInfo.setFromInfo(*m_targetShapeInfo);
			targetChildShapeInfo.m_shapeKeyPath.appendSubKey(keyB, m_decoders[1].m_mesh->m_bitsPerKey);
			targetChildShapeInfo.m_shapeConvexRadius = convexRadius[1];

			if (m_queryContext->m_shapeTagCodec)
			{
				m_queryShapeTagCodec->decode(shapeTag[0], hknpCollisionQueryType::GET_CLOSEST_POINTS, m_queryShapeInfo->m_body,
					m_queryShapeInfo->m_rootShape, m_queryShape, queryChildShapeInfo.m_shapeKeyPath.getKey(), 0, &queryShapeFilterData);
				m_targetShapeTagCodec->decode(shapeTag[1], hknpCollisionQueryType::GET_CLOSEST_POINTS, m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape, m_targetShape, targetChildShapeInfo.m_shapeKeyPath.getKey(), 0, &targetChildShapeFilterData);

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData = queryShapeFilterData;
					shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
					shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					shapeFilterInputA.m_shapeKey = queryChildShapeInfo.m_shapeKeyPath.getKey();
					shapeFilterInputA.m_shape = 0;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
					shapeFilterInputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
					{
						continue;
					}
				}
			}

			if (j == 1)
			{
				vertices[1] = &vertexBuffer[1][4];
			}

			hknpShapeQueryInfo* shapeInfos[2] = { &queryChildShapeInfo, &targetChildShapeInfo };
			for (int k = 0; k < 2; ++k)
			{
				hknpShapeQueryInfo* shapeInfo = shapeInfos[k];
				if (pType[k] == Primitive::CUSTOM && shapeInfo->m_shapeIsScaled)
				{
					hknpShapeUtil::calcScalingParameters(
						DAT_142dbdef0[m_decoders[k].getCustomPrimitiveType(primitiveIndex[k])],
						vertices[k],
						numVertices[k],
						hknpShape::ScaleMode(shapeInfo->m_shapeScaleMode.val()),
						&shapeInfo->m_shapeScale,
						&shapeInfo->m_shapeConvexRadius.ref(),
						&shapeInfo->m_shapeScaleOffset);
				}
			}

			getClosestPointsConvexConvex(
				vertices[0], numVertices[0], queryShapeFilterData, queryChildShapeInfo,
				vertices[1], numVertices[1], targetChildShapeFilterData, targetChildShapeInfo,
				m_queryToTarget, m_collector);
		}
	}
}
}   // namespace f4m_1415b7e50
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
