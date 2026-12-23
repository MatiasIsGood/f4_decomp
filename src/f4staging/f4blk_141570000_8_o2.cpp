// src/f4staging/f4blk_141570000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141578160
namespace f4m_141578160 {
namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA,
	                   hkAabb& aabbOutB);
};
}

// src: PC_PDB_2019 0x141578160
void hkcdStaticTree::Codec3Axis::unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB,
                                        hkAabb& aabbOutA, hkAabb& aabbOutB)
{
	hkVector4f extent;
	extent.setSub(parent.m_max, parent.m_min);
	{
		hkVector4f scale;
		scale.m_quad = _mm_set1_ps(1.0f / 226.0f);
		extent.mul(scale);
	}

	hkIntVector bitsA;
	bitsA.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(childA.m_xyz));
	bitsA.setSplit8To32(bitsA);

	hkIntVector bitsB;
	bitsB.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(childB.m_xyz));
	bitsB.setSplit8To32(bitsB);

	hkIntVector mask;
	mask.m_quad = _mm_set_epi32(0, 0x0f, 0x0f, 0x0f);

	hkIntVector iminA_i;
	iminA_i.setShiftRight32<4>(bitsA);
	hkIntVector imaxA_i;
	imaxA_i.setAnd(bitsA, mask);

	hkVector4f iminA;
	iminA_i.convertS32ToF32(iminA);
	hkVector4f imaxA;
	imaxA_i.convertS32ToF32(imaxA);
	iminA.mul(iminA);
	imaxA.mul(imaxA);

	hkIntVector iminB_i;
	iminB_i.setShiftRight32<4>(bitsB);
	hkIntVector imaxB_i;
	imaxB_i.setAnd(bitsB, mask);

	hkVector4f iminB;
	iminB_i.convertS32ToF32(iminB);
	hkVector4f imaxB;
	imaxB_i.convertS32ToF32(imaxB);
	iminB.mul(iminB);
	imaxB.mul(imaxB);

	aabbOutA.m_min.setAddMul(parent.m_min, iminA, extent);
	aabbOutA.m_max.setSubMul(parent.m_max, imaxA, extent);
	aabbOutB.m_min.setAddMul(parent.m_min, iminB, extent);
	aabbOutB.m_max.setSubMul(parent.m_max, imaxB, extent);
}
}   // namespace f4m_141578160

// @f4 0x141578260
namespace f4m_141578260 {
class hkRefCountedProperties;

// src: reasoned names for the size and byte offset of the inline vertices
struct SphereVertexArray
{
    hkUint16 m_size;
    hkUint16 m_offset;

    hkVector4f* begin()
    {
        return reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(this) + m_offset);
    }
};

// src: PC_PDB_2019 0x141578260 and the base shape layout
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
protected:
    enum
    {
        CONVEX_DISPATCH = 1,
        SPHERE_FLAGS = 0x111
    };

    hknpShape(float radius)
    {
        m_convexRadius = radius;
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = CONVEX_DISPATCH;
        m_userData = 0;
    }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019 0x141578260 and the relative vertex array layout
class hknpConvexShape : public hknpShape
{
protected:
    hknpConvexShape(float radius, hkUint16 vertexOffset, hkUint16 numVertices)
        : hknpShape(radius)
    {
        m_vertices.m_offset = vertexOffset;
        m_vertices.m_size = numVertices;
    }

    __declspec(align(16)) SphereVertexArray m_vertices;
};

// src: PC_PDB_2019 0x141578260
class hknpSphereShape : public hknpConvexShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, float radius);

private:
    enum
    {
        NUM_VERTICES = 4,
        VERTEX_OFFSET = 16
    };

    hknpSphereShape(const hkVector4f& center, float radius)
        : hknpConvexShape(radius, VERTEX_OFFSET, NUM_VERTICES)
    {
        m_flags = SPHERE_FLAGS;
        hkVector4f* vertices = m_vertices.begin();
        vertices[0] = center;
        vertices[1] = center;
        vertices[2] = center;
        vertices[3] = center;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(0);
        vertices[2].setInt24W(0);
        vertices[3].setInt24W(0);
    }
};

// src: PC_PDB_2019 0x141578260
hknpSphereShape* hknpSphereShape::createSphereShape(const hkVector4f& center, float radius)
{
    const int allocationSize = sizeof(hknpSphereShape) + NUM_VERTICES * sizeof(hkVector4f);
    void* storage = hkMemoryRouter::getInstance().heap().blockAlloc(allocationSize);
    hknpSphereShape* shape = new (storage) hknpSphereShape(center, radius);
    shape->setMemorySizeAndFlags(allocationSize);
    return shape;
}
}   // namespace f4m_141578260

// @f4 0x141578360
namespace f4m_141578360 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkFinishLoadedObjectFlag
{
public:
    int32_t unknown000;
};

class hknpConvexShape
{
public:
    hknpConvexShape(hkFinishLoadedObjectFlag flag);
    virtual void unknown000();
};

class hknpSphereShape : public hknpConvexShape
{
public:
    uint8_t unknown008[0x8];
    uint16_t unknown010;

    hknpSphereShape(hkFinishLoadedObjectFlag flag)
        : hknpConvexShape(flag)
    {
        if (flag.unknown000 != 0)
        {
            unknown010 |= 0x111;
        }
    }
};

hknpSphereShape FUN_141578360(hkFinishLoadedObjectFlag flag)
{
    return hknpSphereShape(flag);
}
}   // namespace f4m_141578360

// @f4 0x1415783a0
namespace f4m_1415783a0 {
float FUN_1415783a0()
{
    return 3.1415927f;
}
}   // namespace f4m_1415783a0

// @f4 0x1415783b0
namespace f4m_1415783b0 {
struct Object_1415783b0 {
    uint8_t unk00[0x14];
    float unk14;
    uint8_t unk18[0x18];
    uint16_t unk30;
    uint16_t unk32;
};

void FUN_1417ba080(void* output, void* arg, void* end, float value, void* extra);
void FUN_1414d9650(Object_1415783b0* self, void* arg, void* extra);

void FUN_1415783b0(Object_1415783b0* self, void* arg, void* extra)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x30;
    uint16_t offset = *reinterpret_cast<uint16_t*>(base + 2);
    int result;
    FUN_1417ba080(&result, arg, base + offset, self->unk14, extra);
    if (result == 1)
        FUN_1414d9650(self, arg, extra);
}
}   // namespace f4m_1415783b0

// @f4 0x141578640
namespace f4m_141578640 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141578640 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141578640
template <>
hkResult hkArrayBase<Elem_141578640>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141578640)));
    }
    return hkResult(0);
}
}   // namespace f4m_141578640

// @f4 0x141578690
namespace f4m_141578690 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

struct AllocatorObject
{
    virtual void unknown000();
    virtual void* unknown008(int size);
};

struct ThreadLocal
{
    uint8_t unknown000[0x58];
    AllocatorObject* allocator;
};

void* FUN_141578690(int numVertices, int sizeOfBaseClass, int& shapeSizeOut)
{
    int vertexPart = ((numVertices >> 2) * 64 + 15) & ~15;
    int basePart = ((sizeOfBaseClass + 15) & ~15) + 15;
    shapeSizeOut = (vertexPart + basePart) & ~15;

    ThreadLocal* local = (ThreadLocal*)TlsGetValue(DAT_145b02960);
    int size = shapeSizeOut;
    return local->allocator->unknown008(size);
}
}   // namespace f4m_141578690

// @f4 0x141578730
namespace f4m_141578730 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Grows the capacity to at least n (doubling when that is larger). (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkResult _reserve2(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141578730
    hkResult reserve(int n)
    {
        return this->_reserve2(Allocator::get(this), n);
    }
};

template hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserve(int n);
}   // namespace f4m_141578730

// @f4 0x141578820
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141578820 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?castShape@hknpCollisionQueryDispatcherBase@@QEBAXPEAUhknpCollisionQueryContext@@AEBUhknpShapeCastQuery@@AEBUhknpShapeQueryInfo@@PEBVhknpShape@@AEBUhknpQueryFilterData@@2AEBVhkTransformf@@_NPEAVhknpCollisionQueryCollector@@7@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Query/Dispatcher/hknpCollisionQueryDispatcher.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> class hkRelArray;
struct hkAabb16;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkRefCountedProperties;
namespace hkcdGsk {
	struct Cache;
}
struct hkcdRay;
class hkcdVertex;
struct hknpAabbQuery;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCdBody;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
struct hknpSolverInfo;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase
{
public:
	enum BaseType {};
	template<class T0> struct DispatchTable
	{
		T0 m_dispatchTable[11][11];
	};
	void castShape(hknpCollisionQueryContext * queryContext, hknpShapeCastQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpShape const * targetShape, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkTransformf const & queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector) const;
	hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];
	hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;
	hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;
};
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<class T0> class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
struct hknpShapeType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
	virtual hknpShapeSignals * getMutationSignals();
	virtual int getNumberOfSupportVertices() const;
	virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
	virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
	virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
	virtual int getNumberOfFaces() const;
	virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual int getFaceVertices(int faceId, hkVector4f & planeOut, hkcdVertex * const vertexBufferOut) const;
	virtual int getSupportingFace(hkVector4f const & direction, hkVector4f const & surfacePoint, hkcdGsk::Cache const * gskCache, bool useB, unsigned int prevFaceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual float calcMinAngleBetweenFaces() const;
	virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	virtual int getSignedDistanceContacts(hknpCdBody const & queryBody, float maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer & contactPointsOut) const;
	virtual hknpShapeKeyMask * createShapeKeyMask() const;
	virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, hknpShape::GetShapeKeysConfig const & config) const;
	virtual int getLeafShapes(unsigned int const * keys, int numKeys, hknpShapeCollector * collector) const;
	virtual void castRayImpl(hknpCollisionQueryContext * queryContext, hknpRayCastQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryPointImpl(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkArray<unsigned int,hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
	virtual int selectLevelOfDetail(hknpSolverInfo const & si, hknpCdBody const & partner, int previousLevelOfDetail) const;
	virtual void buildMassProperties(hknpShape::MassConfig const & massConfig, hkDiagonalizedMassProperties & massPropertiesOut) const;
	virtual hkResult buildSurfaceGeometry(hknpShape::BuildSurfaceGeometryConfig const & config, hkGeometry * geometryOut) const;
	virtual void checkConsistency() const;
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;
};
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
};
struct hknpCollisionQueryType
{
	enum Enum {};
};
struct hknpWorld;
struct hknpBodyIdPair;
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type {};
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		unsigned int m_shapeKey;
		const hknpShape* m_shape;
	};
	virtual int filterBodyPairs(hknpWorld const& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, hknpCollisionFilter::FilterInput const& queryInput, hknpCollisionFilter::FilterInput const& targetInput) const = 0;
	hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpShapeKeyPath
{
	unsigned int m_key;
	int m_size;
};
struct hknpShapeQueryInfo
{
	hkPadSpu<hknpBody const *> m_body;
	hkPadSpu<hknpShape const *> m_rootShape;
	hkPadSpu<hknpShape const *> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<hkTransformf const *> m_shapeToWorld;
	hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};
struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<hknpShape const *> m_shape;
	hkcdRay m_ray;
	hkPadSpu<float> m_accuracy;
	hkPadSpu<float> m_startTolerance;
	hkPadSpu<float> m_hitTolerance;
	hkPadSpu<hknpBody const *> m_body;
};
void hknpCollisionQueryDispatcherBase::castShape(hknpCollisionQueryContext* queryContext, hknpShapeCastQuery const& query, hknpShapeQueryInfo const& queryShapeInfo, hknpShape const* targetShape, hknpQueryFilterData const& targetShapeFilterData, hknpShapeQueryInfo const& targetShapeInfo, hkTransformf const& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const
{
    queryContext->m_dispatcher = this;
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = query.m_filterData;
        queryInput.m_body = queryShapeInfo.m_body;
        queryInput.m_rootShape = queryShapeInfo.m_rootShape;
        queryInput.m_parentShape = queryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = query.m_shape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = targetShapeInfo.m_body;
        targetInput.m_rootShape = targetShapeInfo.m_rootShape;
        targetInput.m_parentShape = targetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetShape;
        if (!query.m_filter->isCollisionEnabled((hknpCollisionQueryType::Enum)2, !queryAndTargetSwapped, queryInput, targetInput))
            return;
    }
    const hknpShapeType::Enum typeA = query.m_shape->getType();
    const BaseType baseTypeA = queryContext->m_dispatcher->m_baseTypeMap[typeA];
    const hknpShapeType::Enum typeB = targetShape->getType();
    const BaseType baseTypeB = queryContext->m_dispatcher->m_baseTypeMap[typeB];
    m_shapeCastDispatchTable.m_dispatchTable[baseTypeA][baseTypeB](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}   // namespace f4m_141578820
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415789e0
namespace f4m_1415789e0 {
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdPair;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpWorld;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType {
enum Enum { CLOSEST_POINTS = 4 };
}

struct hknpShapeType {
    enum Enum { NUM_SHAPE_TYPES = 20 };
};

struct hknpQueryFilterData {
    hknpQueryFilterData(const hknpQueryFilterData& other)
        : m_materialId(other.m_materialId), m_collisionFilterInfo(other.m_collisionFilterInfo), m_userData(other.m_userData)
    {
    }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKey m_shapeKey;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput : hknpQueryFilterData {
        FilterInput(const hknpShape* shape, const hknpShapeQueryInfo& shapeInfo, const hknpQueryFilterData& filterData)
            : hknpQueryFilterData(filterData)
        {
            m_body = shapeInfo.m_body;
            m_rootShape = shapeInfo.m_rootShape;
            m_parentShape = shapeInfo.m_parentShape;
            m_shapeKey = shapeInfo.m_shapeKey;
            m_shape = shape;
        }

        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hkUint8) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;
};

class hknpShape : public hkReferencedObject {
public:
    virtual hknpShapeType::Enum getType() const;
};

struct hknpClosestPointsQuery {
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkReal m_maxDistance;
    const hknpShape* m_shape;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
};

class hknpCollisionQueryDispatcherBase {
public:
    void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
                          const hknpShapeQueryInfo& queryInfo, const hknpShape* targetShape,
                          const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetInfo,
                          const hkTransformf& queryToTarget, bool swapped, hknpCollisionQueryCollector* collector) const;

private:
    static const int NUM_DISPATCH_TYPES = 11;
    typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&,
                                     const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
                                     const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

    enum DispatchType : int;
    DispatchType m_shapeTypeToDispatchType[hknpShapeType::NUM_SHAPE_TYPES];
    ClosestPointsFunc m_closestPoints[NUM_DISPATCH_TYPES][NUM_DISPATCH_TYPES];
};

// src: PC_PDB_2019 0x1415789e0
void hknpCollisionQueryDispatcherBase::getClosestPoints(
    hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetInfo,
    const hkTransformf& queryToTarget, bool swapped, hknpCollisionQueryCollector* collector) const
{
    context->m_dispatcher = this;
    if (query.m_filter) {
        const hknpCollisionFilter::FilterInput queryInput(query.m_shape, queryInfo, query.m_filterData);
        const hknpCollisionFilter::FilterInput targetInput(targetShape, targetInfo, targetFilterData);
        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::CLOSEST_POINTS, !swapped, queryInput,
                                                 targetInput)) {
            return;
        }
    }
    const DispatchType queryType = context->m_dispatcher->m_shapeTypeToDispatchType[query.m_shape->getType()];
    m_closestPoints[queryType][context->m_dispatcher->m_shapeTypeToDispatchType[targetShape->getType()]](
        context, query, queryInfo, targetShape, targetFilterData, targetInfo, queryToTarget, swapped, collector);
}
}   // namespace f4m_1415789e0

// @f4 0x141578bd0
namespace f4m_141578bd0 {
extern "C" uint32_t DAT_145b02960;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 DAT_142db9ea0;
extern "C" const __m128 DAT_142db9eb0;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_141578bd0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x141578bd0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(DAT_142db9eb0, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(DAT_142db9ea0, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_141578bd0
}   // namespace f4m_141578bd0
