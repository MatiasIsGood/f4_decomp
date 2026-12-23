// src/f4staging/f4blk_1416d0000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416df4c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416df4c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties *m_properties;
  char m_padding[8];
};
template <class T> struct hkRelArray {
  unsigned short m_size, m_offset;
  const T *begin() const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
  }
};
class hknpConvexShape : public hknpShape {
public:
  hkRelArray<hkcdVertex> m_vertices;
  const hkcdVertex *getVertices() const { return m_vertices.begin(); }
  int getNumberOfVertices() const { return m_vertices.m_size; }
};
class hknpDecoratorShape : public hknpShape {
protected:
  const hknpShape *m_coreShape;
  int m_coreShapeSize;
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
  hkVector4f m_scale, m_translation;

public:
  virtual void calcAabb(const hkTransformf &transform, hkAabb &bounds) const;
};

// src: PC_PDB_2019 0x1416df4c0
void hknpScaledConvexShapeBase::calcAabb(const hkTransformf &transform, hkAabb &bounds) const {
  hkVector4f localMin;
  localMin.setConstant<HK_QUADREAL_MAX>();
  hkVector4f localMax;
  localMax.setNeg<4>(localMin);
  const hknpConvexShape *convex = static_cast<const hknpConvexShape *>(m_coreShape);
  const hkcdVertex *vertices = convex->getVertices();
  for (int remaining = convex->getNumberOfVertices(); remaining > 0; remaining -= 4) {
    localMin.setMin(localMin, vertices[0]);
    localMax.setMax(localMax, vertices[0]);
    localMin.setMin(localMin, vertices[1]);
    localMax.setMax(localMax, vertices[1]);
    localMin.setMin(localMin, vertices[2]);
    localMax.setMax(localMax, vertices[2]);
    localMin.setMin(localMin, vertices[3]);
    localMax.setMax(localMax, vertices[3]);
    vertices += 4;
  }

  hkVector4f center, halfExtents;
  hkVector4f centerSum;
  centerSum.setAdd(localMin, localMax);
  center.setMul(centerSum, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
  hkVector4f extentSub;
  extentSub.setSub(localMax, localMin);
  halfExtents.setMul(extentSub, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
  center.mul(m_scale);
  center.add(m_translation);
  halfExtents.mul(m_scale);

  hkVector4f axis0;
  axis0.setBroadcast<0>(halfExtents);
  hkVector4f axis1;
  axis1.setBroadcast<1>(halfExtents);
  hkVector4f axis2;
  axis2.setBroadcast<2>(halfExtents);
  axis0.mul(transform.getRotation().getColumn<0>());
  axis1.mul(transform.getRotation().getColumn<1>());
  axis2.mul(transform.getRotation().getColumn<2>());
  axis0.setAbs(axis0);
  axis1.setAbs(axis1);
  axis2.setAbs(axis2);
  hkVector4f positive;
  positive.setAdd(axis0, axis1);
  positive.add(axis2);
  hkVector4f worldCenter;
  worldCenter._setTransformedPos(transform, center);
  hkVector4f negative;
  negative.setNeg<4>(positive);
  hkVector4f maximum = worldCenter;
  maximum.add(positive);
  negative.add(worldCenter);
  bounds.m_max = maximum;
  bounds.m_min = negative;
  bounds.expandBy(hkSimdFloat32::fromFloat(m_convexRadius));
}
}   // namespace f4m_1416df4c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416df6c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416df6c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties *m_properties;
  char m_padding[8];
};
template <class T> struct hkRelArray {
  unsigned short m_size, m_offset;
  const T *begin() const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) +
                                       m_offset);
  }
};
class hknpConvexShape : public hknpShape {
public:
  hkRelArray<hkcdVertex> m_vertices;
  const hkcdVertex *getVertices() const { return m_vertices.begin(); }
  int getNumberOfVertices() const { return m_vertices.m_size; }
};
class hknpDecoratorShape : public hknpShape {
protected:
  const hknpShape *m_coreShape;
  int m_coreShapeSize;
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
  hkVector4f m_scale, m_translation;

public:
  virtual void getSupportingVertex(const hkVector4f &direction,
                                   hkcdVertex *svOut) const;
};

static __forceinline void selectSupportingVertex(const hkcdVertex *vertices,
                                                 int numVertices,
                                                 const hkVector4f &direction,
                                                 hkcdVertex *result) {
  const hkVector4f *cursor = vertices;
  hkMxVectorf<4> bestVertices;
  bestVertices.moveLoad(cursor);
  hkMxSinglef<4> broadcastDirection;
  broadcastDirection.setVector(direction);
  cursor += 4;
  int remaining = numVertices - 4;
  hkMxRealf<4> bestDots;
  bestDots.setDot<3>(broadcastDirection, bestVertices);
  while (remaining > 0) {
    hkMxVectorf<4> batch;
    batch.moveLoad(cursor);
    hkMxRealf<4> batchDots;
    batchDots.setDot<3>(broadcastDirection, batch);
    hkMxMaskf<4> better;
    hkMxVectorf<4> batchDotVectors;
    batchDotVectors.setBroadcast(batchDots);
    bestDots.less(batchDotVectors, better);
    bestDots.setSelect(better, batchDots, bestDots);
    bestVertices.setSelect(better, batch, bestVertices);
    cursor += 4;
    remaining -= 4;
  }
  hkVector4f winner;
  {
    hkVector4fComparison secondWins = bestDots.getReal<1>().greater(bestDots.getReal<0>());
    hkVector4fComparison fourthWins = bestDots.getReal<3>().greater(bestDots.getReal<2>());
    hkSimdFloat32 dot01;
    dot01.setSelect(secondWins, bestDots.getReal<1>(), bestDots.getReal<0>());
    hkVector4f vertex01;
    vertex01.setSelect(secondWins, bestVertices.getVector<1>(), bestVertices.getVector<0>());
    hkSimdFloat32 dot23;
    dot23.setSelect(fourthWins, bestDots.getReal<3>(), bestDots.getReal<2>());
    hkVector4f vertex23;
    vertex23.setSelect(fourthWins, bestVertices.getVector<3>(), bestVertices.getVector<2>());
    hkVector4fComparison firstPairWins = dot01.greater(dot23);
    winner.setSelect(firstPairWins, vertex01, vertex23);
  }
  *static_cast<hkVector4f *>(result) = winner;
}

// src: PC_PDB_2019 0x1416df6c0
void hknpScaledConvexShapeBase::getSupportingVertex(const hkVector4f &direction,
                                                    hkcdVertex *svOut) const {
  hkVector4f scaledDirection = direction;
  scaledDirection.mul(m_scale);
  const hknpConvexShape *convex = static_cast<const hknpConvexShape *>(m_coreShape);
  hkcdVertex vertex;
  selectSupportingVertex(convex->getVertices(), convex->getNumberOfVertices(), scaledDirection, &vertex);
  hkVector4f transformed;
  transformed.setAddMul(m_translation, m_scale, vertex);
  svOut->setXYZ_W(transformed, vertex);
}
}   // namespace f4m_1416df6c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416dfa20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416dfa20 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?convertVertexIdsToVertices@hknpScaledConvexShapeBase@@UEBAXPEBEHPEAVhkcdVertex@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Decorator/Scaled/hknpScaledConvexShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkRefCountedProperties;
class hkcdVertex;
struct hknpCollisionDispatchType;
class hknpDecoratorShape;
class hknpScaledConvexShapeBase;
class hknpShape;
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpDecoratorShape : public hknpShape
{
public:
	const hknpShape* m_coreShape;
	int m_coreShapeSize;
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
	virtual void convertVertexIdsToVertices(unsigned char const * ids, int numVerts, hkcdVertex * verticesOut) const;
	hkVector4f m_scale;
	hkVector4f m_translation;
};
class hkcdVertex : public hkVector4f
{
public:
};
extern const unsigned char DAT_1436d8db8[];
void hknpScaledConvexShapeBase::convertVertexIdsToVertices(unsigned char const * ids, int numVerts, hkcdVertex * verticesOut) const
{
    const char* rel = (const char*)m_coreShape + 0x30;
    const hkcdVertex* vertices = (const hkcdVertex*)(rel + *(const unsigned short*)(rel + 2));
    long long n = numVerts;
    hkVector4f v0 = vertices[ids[0]];
    hkVector4f v1 = vertices[ids[1] & DAT_1436d8db8[n + 1]];
    hkVector4f v2 = vertices[ids[2] & DAT_1436d8db8[n]];
    verticesOut[0] = (const hkcdVertex&)v0;
    verticesOut[1] = (const hkcdVertex&)v1;
    verticesOut[2] = (const hkcdVertex&)v2;
    hkcdVertex* p = verticesOut;
    if (n > 0)
    {
        do
        {
            hkVector4f v;
            v.setAddMul(m_translation, m_scale, *p);
            p->setXYZ_W(v, *p);
            ++p;
        } while (--n != 0);
    }
}
}   // namespace f4m_1416dfa20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416dfc20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416dfc20 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkRefCountedProperties;

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleInOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 m_pad28;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_coreShape;
    hkUint32 m_coreShapeSize;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleInOut) const;

    hkVector4f m_scale;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1416dfc20
void hknpScaledConvexShapeBase::getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleInOut) const
{
    m_coreShape->getFaceInfo(faceId, planeOut, minAngleInOut);

    if (m_scale.getInt24W() != 0) {
        planeOut.setW(m_scale.getComponent<0>() * planeOut.getComponent<3>());
        { hkVector4f p = planeOut; p.setW(p.getComponent<3>() - m_translation.dot<3>(p)); planeOut = p; }
    } else {
        hkVector4f plane = planeOut;
        hkSimdFloat32 d = plane.getComponent<3>();
        hkVector4f invScale;
        invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(m_scale);
        plane.mul(invScale);
        hkSimdFloat32 invLen = plane.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        plane.setW(d);
        plane.mul(invLen);
        planeOut = plane;
        { hkVector4f p = planeOut; p.setW(p.getComponent<3>() - m_translation.dot<3>(p)); planeOut = p; }

        float fOrigAngle = static_cast<float>(minAngleInOut) * 0.006159985903650522f;
        hkVector4f normScale;
        normScale.setMul(m_scale.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(), m_scale);
        normScale.setAbs(normScale);
        float fMinScale = normScale.horizontalMin<3>().getReal();
        int iAngle = static_cast<int>(((fMinScale * fOrigAngle) * 510.0f) * 0.31830987334251404f + 0.5f);
        if (iAngle < 0)
            iAngle = 0;
        else if (iAngle > 255)
            iAngle = 255;
        minAngleInOut = iAngle;
    }
}
}   // namespace f4m_1416dfc20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416dfe50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416dfe50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: Reciprocal refinement constants used by the scaled shape.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkcdGsk
{
public:
    struct Cache;
};

class hkcdVertex;
class hkRefCountedProperties;
class hknpShapeSignals;

struct hknpShapeType
{
    enum Enum { Invalid };
};

// src: PC_PDB_2019 shape hierarchy and virtual method names
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint,
        const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId,
        hkVector4f& planeOut, int& minAngleOut) const;

protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

// src: PC_PDB_2019 base class and decorator child shape
class hknpDecoratorShape : public hknpShape
{
protected:
    __declspec(align(16)) hkRefPtr<const hknpShape> m_childShape;
};

// src: PC_PDB_2019 0x1416dfe50
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint,
        const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId,
        hkVector4f& planeOut, int& minAngleOut) const;

protected:
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1416dfe50
int hknpScaledConvexShapeBase::getSupportingFace(const hkVector4f& direction,
    const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB,
    unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const
{
    hkVector4f inverseScale;
    inverseScale.setReciprocal(m_scale);

    hkVector4f surfacePointLocal;
    surfacePointLocal.setSub(surfacePoint, m_translation);
    surfacePointLocal.mul(inverseScale);

    hkVector4f directionLocal;
    if (m_scale.getInt24W() == 0) {
        directionLocal = direction;
        hkVector4Util::scalePlane(inverseScale, directionLocal);
    } else {
        directionLocal.setMul(inverseScale, direction);
    }

    hkVector4f planeOutLocal = directionLocal;
    const int faceId = m_childShape->getSupportingFace(directionLocal, surfacePointLocal,
        gskCache, useB, prevFaceId, planeOutLocal, minAngleOut);

    if (m_scale.getInt24W() == 0) {
        minAngleOut = 0;
        hkVector4Util::scalePlane(m_scale, planeOutLocal);
    } else {
        planeOutLocal.setW(planeOutLocal.getW() * m_scale.getComponent<0>());
    }

    hkVector4Util::translatePlane(m_translation, planeOutLocal);
    planeOut = planeOutLocal;
    return faceId;
}
}   // namespace f4m_1416dfe50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
