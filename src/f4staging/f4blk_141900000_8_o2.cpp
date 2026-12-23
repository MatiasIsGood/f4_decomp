// src/f4staging/f4blk_141900000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419083b0
namespace f4m_1419083b0 {
class hkcdVertex : public hkVector4f {};

class hkcdShapeWithSupport
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex& vertexOut) const;
};

class hknpConvexConvexShapeBaseInterface
{
public:
    virtual void UnknownVirtual00();
    virtual void getSupportingVertices(const void* __restrict shapeA, const hkVector4f& directionA, const void* __restrict shapeB, const hkTransformf& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4f* vertexBinAout) const;
};

// src: PC_PDB_2019 0x1419083b0
void hknpConvexConvexShapeBaseInterface::getSupportingVertices(const void* __restrict shapeA, const hkVector4f& directionA, const void* __restrict shapeB, const hkTransformf& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4f* vertexBinAout) const
{
    static_cast<const hkcdShapeWithSupport*>(shapeA)->getSupportingVertex(directionA, *vertexAinAOut);

    hkVector4f negDir;
    negDir.setNeg<4>(directionA);
    hkVector4f directionB;
    directionB._setRotatedInverseDir(aTb.getRotation(), negDir);
    static_cast<const hkcdShapeWithSupport*>(shapeB)->getSupportingVertex(directionB, *vertexBinBOut);

    const hkcdVertex& vertexBinB = *vertexBinBOut;
    hkVector4f vertexB;
    vertexB._setTransformedPos(aTb, vertexBinB);
    vertexBinAout->setXYZ_W(vertexB, vertexBinB);
}
}   // namespace f4m_1419083b0
