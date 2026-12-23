// src/f4staging/f4blk_1416d0000_f_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416df360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416df360 {
// src: Havok/Physics/Physics/Collide/Shape/Decorator/Scaled/hknpScaledConvexShape.cpp (PC_PDB_2019 hknpScaledConvexShapeBase::hknpScaledConvexShapeBase, params childShape/scale/mode)
// Layout and virtual order: PC_PDB_2019 class records for hknpShape, hknpConvexShape, hknpDecoratorShape and hknpScaledConvexShapeBase; hkRelArray begin/getSize // src: hk2014_1_0_r1 hkRelArray.inl:41-56
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream
{
public:
	class Writer;
};
template<class T0> class hkRelArray;
class hkcdVertex;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkRefCountedProperties;
namespace hkcdGsk {
	struct Cache;
}
struct hknpAabbQuery;
struct hknpCdBody;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
struct hknpSolverInfo;
struct hknpShapeType
{
	enum Enum {};
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
struct hkSignal
{
	unsigned __int64 m_slots;
};
struct hkSignal0 : public hkSignal
{
};
template<class T0> struct hkSignal1;
template<> struct hkSignal1<unsigned char> : public hkSignal
{
	void fire(unsigned char value);
};
class hknpShapeSignals
{
public:
	struct ShapeMutatedSignal : public hkSignal1<unsigned char>
	{
	};
	struct ShapeDestroyedSignal : public hkSignal0
	{
	};
	enum MutationFlagsEnum {};
	ShapeMutatedSignal m_shapeMutated;
	ShapeDestroyedSignal m_shapeDestroyed;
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
	enum ScaleMode {};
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
template<> class hkRelArray<hkcdVertex>
{
public:
	const hkcdVertex * begin() const { return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const char*>(this) + m_offset); }
	unsigned short getSize() const { return m_size; }
	unsigned short m_size;
	unsigned short m_offset;
};
class hkcdVertex : public hkVector4f
{
public:
};
class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
class hknpDecoratorShape : public hknpShape
{
public:
	hknpDecoratorShape(const hknpShape* shape);
	const hknpShape* m_coreShape;
	int m_coreShapeSize;
};
class hknpShapeUtil
{
public:
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex * __restrict vertices, int numVertices, hknpShape::ScaleMode mode, hkVector4f * __restrict scaleInOut, float * __restrict radiusInOut, hkVector4f * __restrict offsetOut);
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
	hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);
	__forceinline void setScale(const hkVector4f& scale, hknpShape::ScaleMode mode)
	{
		m_scale = scale;
		m_convexRadius = static_cast<const hknpConvexShape*>(m_coreShape)->m_convexRadius;
		hknpShapeUtil::calcScalingParameters(static_cast<const hknpConvexShape*>(m_coreShape)->getType(), static_cast<const hknpConvexShape*>(m_coreShape)->m_vertices.begin(), static_cast<const hknpConvexShape*>(m_coreShape)->m_vertices.getSize(), mode, &m_scale, &m_convexRadius, &m_translation);
		m_scale.setInt24W(m_scale.allComponentsEqual<3>());
		if (getMutationSignals())
		{
			getMutationSignals()->m_shapeMutated.fire(3);
		}
	}
	hkVector4f m_scale;
	hkVector4f m_translation;
protected:
	__forceinline void init(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode)
	{
		m_coreShape = childShape;
		m_coreShapeSize = 0;
		m_flags.orWith(childShape->m_flags.get(0x110));
		setScale(scale, mode);
	}
};
hknpScaledConvexShapeBase::hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode)
	: hknpDecoratorShape(childShape)
{
	init(childShape, scale, mode);
}
}   // namespace f4m_1416df360
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
