// src/f4staging/f4blk_1414e0000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414e3b20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414e3b20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCompositeShape
{
public:
    hknpCompositeShape();
    virtual ~hknpCompositeShape();

protected:
    enum ShapeFlags { HEIGHT_FIELD_FLAGS = 0x208 };

    char m_referenceData[8];
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    char m_compositeData[0x4c];
};

class hknpHeightFieldShapeCinfo
{
public:
    hkUint8 m_dispatchType;
    hkVector4f m_scale;
    int m_xRes;
    int m_zRes;
    int m_minMaxTreeCoarseness;
    float m_minHeight;
    float m_maxHeight;
};

class hknpMinMaxQuadTree
{
    struct Level;
    hkArrayBase<Level> m_levels;
    char m_treeData[0x20];
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo);

private:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};

// src: PC_PDB_2019 0x1414e3b20
hknpHeightFieldShape::hknpHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo)
{
    m_flags |= HEIGHT_FIELD_FLAGS;
    m_dispatchType = cinfo.m_dispatchType;
    m_intSizeX = cinfo.m_xRes - 1;
    m_intSizeZ = cinfo.m_zRes - 1;
    m_intToFloatScale = cinfo.m_scale;
    m_floatToIntScale.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(m_intToFloatScale);

    m_numBitsX = 32 - hkMath::countLeadingZeros(m_intSizeX);
    m_numBitsZ = 32 - hkMath::countLeadingZeros(m_intSizeZ);
    m_numShapeKeyBits = static_cast<hkUint8>(m_numBitsZ + 1 + m_numBitsX);

    m_aabb.m_min.set(0.0f, cinfo.m_minHeight, 0.0f, 0.0f);
    m_aabb.m_max.set(static_cast<float>(m_intSizeX), cinfo.m_maxHeight,
                    static_cast<float>(m_intSizeZ), 0.0f);
    m_aabb.m_min.mul(m_intToFloatScale);
    m_aabb.m_max.mul(m_intToFloatScale);
    m_minMaxTreeCoarseness = cinfo.m_minMaxTreeCoarseness;
    m_includeShapeKeyInSdfContacts = false;
}
}   // namespace f4m_1414e3b20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
