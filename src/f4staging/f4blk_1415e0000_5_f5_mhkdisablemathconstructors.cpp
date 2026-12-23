// src/f4staging/f4blk_1415e0000_5_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415e5280
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_FLOAT_MAX")
#pragma push_macro("HK_REAL_MAX")
namespace f4m_1415e5280 {
// src: PC_PDB_2019 0x1415e5280 (hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos,
//      compressed/hknpcompressedmeshshapeinternals.inl:67-192; layouts from the PDB facts in hklayout.h)
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1 SDK, Common/Base/Math/Functions/hkMathFuncs.h:21 and Common/Base/Math/Header/hkMathHeaderAliases2.h:117
#define HK_FLOAT_MAX 3.40282e+38f
#define HK_REAL_MAX HK_FLOAT_MAX

// src: PC_PDB_2019 (hknpShapeType::Enum, first enumerators)
struct hknpShapeType
{
	enum Enum { CONVEX = 0, CONVEX_POLYTOPE = 1, SPHERE = 2, CAPSULE = 3 };
};

// src: Havok 2014.1 SDK, Common/Base/Container/RelArray/hkRelArray.h and hkRelArray.inl:26-29,41-44,53-56
template <typename T>
class hkRelArray
{
	public:
		__forceinline hkUint16 getSize() const { return m_size; }
		__forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
		__forceinline const T& operator[](int index) const { const T* ptr = reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); return ptr[index]; }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// src: Havok 2014.1 SDK, Geometry/Internal/Types/hkcdVertex.h:14,27
class hkcdVertex : public hkVector4f
{
	public:
		__forceinline int getId() const { return getInt16W(); }
};

class hknpConvexShape;

// src: PC_PDB_2019 hknpShape (size 0x30)
class hknpShape : public hkReferencedObject
{
	public:
		enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
		enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };

		virtual ~hknpShape();
		virtual hknpShapeType::Enum getType() const;

		// shape/hknpshape.inl:146
		__forceinline const hknpConvexShape* asConvexShape() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;	// 0x10
		hkUint8 m_numShapeKeyBits;				// 0x12
		hkUint8 m_dispatchType;					// 0x13
		hkReal m_convexRadius;					// 0x14
		hkUint64 m_userData;					// 0x18
		void* m_properties;						// 0x20
		hkUint8 m_pad28[8];
};

// src: PC_PDB_2019 hknpConvexShape (size 0x40)
class hknpConvexShape : public hknpShape
{
	public:
		__forceinline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }

		hkRelArray<hkcdVertex> m_vertices;	// 0x30
		hkUint8 m_pad34[0xc];
};

// shape/hknpshape.inl:146
__forceinline const hknpConvexShape* hknpShape::asConvexShape() const
{
	return m_flags.get(IS_CONVEX_SHAPE) ? static_cast<const hknpConvexShape*>(this) : 0;
}

// src: PC_PDB_2019 hknpConvexPolytopeShape (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:
		hkUint32 m_planes;		// 0x40 hkRelArray<hkVector4f>
		hkUint32 m_faces;		// 0x44
		hkUint32 m_indices;		// 0x48
		hkUint32 m_pad4c;
};

// src: PC_PDB_2019 hknpCapsuleShape (size 0x70)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:
		hkVector4f m_a;	// 0x50
		hkVector4f m_b;	// 0x60
};

// src: PC_PDB_2019 hknpDecoratorShape (size 0x40)
class hknpDecoratorShape : public hknpShape
{
	public:
		const hknpShape* m_coreShape;	// 0x30
		int m_coreShapeSize;			// 0x38
};

// src: PC_PDB_2019 hknpScaledConvexShapeBase (size 0x60)
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
	public:
		hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

		// scaled/hknpscaledconvexshape.inl:86
		__forceinline void scaleVertex(const hkVector4f& vertex, hkVector4f& scaledVertexOut) const
		{
			scaledVertexOut.setAddMul(m_translation, vertex, m_scale);
		}

		hkVector4f m_scale;			// 0x40
		hkVector4f m_translation;	// 0x50
};

// src: PC_PDB_2019 hknpShapeInstance (size 0x80)
struct hknpShapeInstance
{
	enum Flags { HAS_TRANSLATION = 0x2, HAS_ROTATION = 0x4, HAS_SCALE = 0x8, FLIP_ORIENTATION = 0x10, SCALE_SURFACE = 0x20, IS_ENABLED = 0x40 };

	__forceinline const hkTransformf& getTransform() const { return m_transform; }
	__forceinline const hkVector4f& getScale() const { return m_scale; }
	__forceinline const hknpShape* getShape() const { return m_shape.val(); }
	__forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
	__forceinline hknpShape::ScaleMode getScaleMode() const
	{
		return (getFlags() & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
	}

	hkTransformf m_transform;			// 0x00
	hkVector4f m_scale;					// 0x40
	hkRefPtr<const hknpShape> m_shape;	// 0x50
	hkUint16 m_shapeTag;				// 0x58
	hkUint16 m_destructionTag;			// 0x5a
	hkUint8 m_padding[30];				// 0x5c
};

// src: PC_PDB_2019 hknpCompressedMeshShapeCinfo (size 0x38; virtual order from hknpDefaultCompressedMeshShapeCinfo's vftable)
class hknpCompressedMeshShapeCinfo
{
	public:
		virtual ~hknpCompressedMeshShapeCinfo();
		virtual int getNumVertices() const = 0;
		virtual int getNumTriangles() const = 0;
		virtual void getVertex(int vertexIndex, hkVector4f& vertexOut) const = 0;
		virtual void getIndices(int triangleIndex, int* indices) const = 0;
		virtual hkUint16 getTriangleShapeTag(int triangleIndex) const = 0;
		virtual int getNumConvexShapes() const = 0;
		virtual const hknpShapeInstance& getConvexShape(int index) const = 0;
		virtual hkUint16 getConvexShapeTag(int index) const = 0;

		hkReal m_convexRadius;								// 0x08
		hkBool m_mergeCoplanarTriangles;					// 0x0c
		hkReal m_mergeCoplanarTrianglesTolerance;			// 0x10
		hkBool m_flagInteriorTriangles;						// 0x14
		hkReal m_triangleDegeneracyTolerance;				// 0x18
		hkReal m_maxConvexShapeError;						// 0x1c
		hkBool m_preserveVertexOrder;						// 0x20
		hkBool m_optimizeForSpeed;							// 0x21
		hkArray<hkUint32>* m_triangleIndexToShapeKeyMap;	// 0x28
		hkArray<hkUint8>* m_triangleIndexToVertexOrderMap;	// 0x30
};

// src: PC_PDB_2019 hknpConvexShapeUtil
class hknpConvexShapeUtil
{
	public:
		static int __cdecl getNumberOfUniqueVertices(const hknpConvexShape* shape);
};

// src: Havok 2014.1 SDK, Common/Base/Container/Array/hkFixedInplaceArray.h:57,69
template <typename T, int N>
class hkFixedInplaceArray
{
	public:
		__forceinline T& expandOne() { return m_data[m_size++]; }
		__forceinline void pushBack(const T& e) { expandOne() = e; }

		T m_data[N];
		int m_size;
};

// src: PC_PDB_2019 hkcdStaticMeshTreeBase::BuildCustomInfos (size 0x40)
struct hkcdStaticMeshTreeBase
{
	enum CompressionMode { CM_GLOBAL = 0, CM_LOCAL_4 = 1, CM_LOCAL_2 = 2, CM_AUTO = 3 };

	struct BuildCustomInfos
	{
		hkAabb m_aabb;							// 0x00
		int m_numVertices;						// 0x20
		int m_customType;						// 0x24
		hkUint8 m_layerData;					// 0x28
		hkFixedInplaceArray<hkUint16, 3> m_tags;	// 0x2c
		hkReal m_maxError;						// 0x38
		CompressionMode m_compression;			// 0x3c
	};
};

// src: PC_PDB_2019 hknpCompressedMeshShapeInternals (compressed/hknpcompressedmeshshapeinternals.h:124,154; .inl:216)
struct hknpCompressedMeshShapeInternals
{
	union F32I32
	{
		float m_f32;
		int m_i32;
	};

	static __forceinline hkInt16 encode16(const hkReal& x)
	{
		F32I32 roundingFactor; roundingFactor.m_i32 = 0x3f808000;
		F32I32 value; value.m_f32 = roundingFactor.m_f32 * x;
		return hkInt16(value.m_i32 >> 16);
	}

	struct GeometryProvider
	{
		struct PrimitiveCache
		{
			// compressed/hknpcompressedmeshshapeinternals.h:155
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(PrimitiveCache)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PrimitiveCache)); }

			// compressed/hknpcompressedmeshshapeinternals.h:157
			PrimitiveCache() { m_aabb.setEmpty(); }

			hkAabb m_aabb;					// 0x00
			hkArray<hkVector4f> m_vertices;	// 0x20
		};

		void getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const;

		const hknpCompressedMeshShapeCinfo& m_cInfo;	// 0x00
		mutable hkArray<PrimitiveCache*> m_primitiveCaches;		// 0x08
	};
};

void hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const
{
	const hknpShapeInstance& instance = m_cInfo.getConvexShape(primitiveIndex);
	const hknpConvexShape* convexShape = instance.getShape()->asConvexShape();
	hkVector4f scale = instance.getScale();

	if (m_cInfo.m_maxConvexShapeError < HK_REAL_MAX)
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_AUTO;
		buildInfo.m_maxError = m_cInfo.m_maxConvexShapeError;
	}
	else
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_LOCAL_4;
	}

	PrimitiveCache* primitiveCache = m_primitiveCaches[primitiveIndex];
	hkReal convexRadius = convexShape->m_convexRadius;
	const bool isSphere = hknpConvexShapeUtil::getNumberOfUniqueVertices(convexShape) == 1;
	const bool isCapsule = convexShape->getType() == hknpShapeType::CAPSULE;

	if (isSphere)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			hkVector4f center;
			center.setMul(convexShape->getVertices()[0], scale.getComponent<0>());
			center.setTransformedPos(instance.getTransform(), center);
			primitiveCache->m_vertices.pushBack(center);
			primitiveCache->m_aabb.setFromCenterRadius(center, hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 0;
	}
	else if (isCapsule)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hknpCapsuleShape* capsule = static_cast<const hknpCapsuleShape*>(convexShape);
			primitiveCache->m_vertices.setSize(2);
			hkVector4f scaledVertexA; scaledVertexA.setMul(capsule->m_a, scale);
			primitiveCache->m_vertices[0].setTransformedPos(instance.getTransform(), scaledVertexA);
			hkVector4f scaledVertexB; scaledVertexB.setMul(capsule->m_b, scale);
			primitiveCache->m_vertices[1].setTransformedPos(instance.getTransform(), scaledVertexB);
			primitiveCache->m_aabb.setFromLine(primitiveCache->m_vertices[0], primitiveCache->m_vertices[1]);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 1;
	}
	else
	{
		hknpScaledConvexShapeBase scaledShape(convexShape, scale, instance.getScaleMode());
		convexRadius = scaledShape.m_convexRadius;

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hkcdVertex* vertices = convexShape->getVertices().begin();
			const int numVerticesPadded = convexShape->getVertices().getSize();

			primitiveCache->m_vertices.setSize(numVerticesPadded);

			int numVertices = 0;
			int lastIndex = -1;
			for (int i = 0; i < numVerticesPadded; i++, numVertices++)
			{
				if (lastIndex == vertices[i].getId())
				{
					break;
				}
				lastIndex = vertices[i].getId();

				hkVector4f scaledVertex;
				scaledShape.scaleVertex(vertices[i], scaledVertex);
				primitiveCache->m_vertices[numVertices].setTransformedPos(instance.getTransform(), scaledVertex);
				primitiveCache->m_aabb.includePoint(primitiveCache->m_vertices[numVertices]);
			}

			primitiveCache->m_vertices.setSize(numVertices);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 2;
	}

	if (convexRadius != m_cInfo.m_convexRadius || isSphere || isCapsule)
	{
		buildInfo.m_tags.pushBack(encode16(convexRadius));
	}

	buildInfo.m_aabb = primitiveCache->m_aabb;
	buildInfo.m_numVertices = primitiveCache->m_vertices.getSize();
}
}   // namespace f4m_1415e5280
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_FLOAT_MAX")
#pragma pop_macro("HK_REAL_MAX")
