// src/f4staging/f4blk_141900000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1419060a0
namespace f4m_1419060a0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbd3f8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1419060a0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbd3f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1419060a0

// @f4 0x1419060e0
namespace f4m_1419060e0 {
// src: PC_PDB_2019 0x1419060e0

namespace hkcdGsk
{
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkPadSpu
{
public:
	T m_storage;
};

namespace hkcdGskBase
{
	class ShapeInterface
	{
	public:
		virtual void getSupportMapping() = 0;
		virtual void getVertices() = 0;
		virtual void getAabb() = 0;
		virtual void getCenter() = 0;
		virtual void getExtents() = 0;
		virtual void getNumVertices() = 0;
		virtual void getVertex() = 0;
		virtual void isConvex() = 0;
		virtual void getRadius() = 0;
		virtual void getScaling() = 0;
		virtual void getTransform() = 0;
		virtual void unpackCache(hkcdGsk::Cache const* cache, int dim, hkcdVertex* vertices) const = 0;
	};
}

class hknpConvexConvexShapeBaseInterface : public hkcdGskBase::ShapeInterface
{
public:
	void _unpackCache(hkcdGsk::Cache const* cache, void const* shapeA, void const* shapeB,
	                  hkPadSpu<int>& dimA, hkcdVertex* verticesOfAinA,
	                  hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const;
};

void hknpConvexConvexShapeBaseInterface::_unpackCache(
	hkcdGsk::Cache const* cache, void const* shapeA, void const* shapeB,
	hkPadSpu<int>& dimA, hkcdVertex* verticesOfAinA,
	hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const
{
	dimA.m_storage = static_cast<int>(cache->m_dimAb) >> 6;
	dimB.m_storage = static_cast<int>(cache->m_dimAb) & 3;

	static_cast<hkcdGskBase::ShapeInterface const*>(shapeA)->unpackCache(
		cache, dimA.m_storage, verticesOfAinA);
	static_cast<hkcdGskBase::ShapeInterface const*>(shapeB)->unpackCache(
		reinterpret_cast<hkcdGsk::Cache const*>(reinterpret_cast<unsigned char const*>(cache)
			+ (static_cast<int>(cache->m_dimAb) >> 6)), dimB.m_storage, verticesOfBinB);
}
}   // namespace f4m_1419060e0

// @f4 0x141906160
namespace f4m_141906160 {
// src: PC_PDB_2019 0x141906160 (Havok/Physics/Internal/Collide/Process/CvxHelper/hknpCvxCollisionProcessHelper.cpp)
// Unpacks a GSK cache: the dimensions of both sides, then each shape turns its vertex ids into vertices.

typedef unsigned char hkUint8;

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkcdVertex)
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 (hkPadSpu<T>)
template <class T>
class hkPadSpu
{
public:
    hkPadSpu& operator=(const T& t) { m_storage = t; return *this; }
    operator T() const { return m_storage; }

    T m_storage;
};

// src: PC_PDB_2019 (hkcdGsk::Cache)
namespace hkcdGsk {
struct Cache
{
    int getDimA() const { return m_dimAb >> 6; }
    int getDimB() const { return m_dimAb & 3; }

    hkUint8 m_vertexIds[4];   // +0
    hkUint8 m_dimAb;          // +4
};
}

// src: PC_PDB_2019 (hknpShape, reduced; slot 11 per the Havok SDK)
class hknpShape
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, hkcdVertex* vertexOut) const;   // slot 11
};

// src: PC_PDB_2019 (hkcdGskBase::ShapeInterface)
namespace hkcdGskBase {
struct ShapeInterface
{
};
}

// src: PC_PDB_2019 (hknpConvexConvexShapeBaseInterface)
struct hknpConvexConvexShapeBaseInterface : public hkcdGskBase::ShapeInterface
{
    void _unpackCacheInlinedImpl(const hkcdGsk::Cache* cache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA,
                                 hkcdVertex* verticesOfAinA, hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const;
};

void hknpConvexConvexShapeBaseInterface::_unpackCacheInlinedImpl(const hkcdGsk::Cache* cache, const void* shapeA,
                                                                 const void* shapeB, hkPadSpu<int>& dimA,
                                                                 hkcdVertex* verticesOfAinA, hkPadSpu<int>& dimB,
                                                                 hkcdVertex* verticesOfBinB) const
{
    const hknpShape* sA = static_cast<const hknpShape*>(shapeA);
    const hknpShape* sB = static_cast<const hknpShape*>(shapeB);
    dimA = cache->getDimA();
    dimB = cache->getDimB();
    sA->convertVertexIdsToVertices(cache->m_vertexIds, dimA, verticesOfAinA);
    sB->convertVertexIdsToVertices(cache->m_vertexIds + cache->getDimA(), dimB, verticesOfBinB);
}
}   // namespace f4m_141906160
