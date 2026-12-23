// src/f4staging/f4blk_141d80000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d8c310
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d8c310 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpShapeCollector;

class hknpShape : public hkReferencedObject {
public:
    virtual hkUint32 getType() const;
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    hkUint64 m_pad28;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_childShape;
};

struct hknpTriangleVecBlock {
    hkVector4f v0, v1, v2, v3;
};

class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(float convexRadius);

    hknpTriangleVecBlock m_blk0;
    hknpTriangleVecBlock m_blk1;
    hknpTriangleVecBlock m_blk2;
    hkVector4f m_v12, m_v13, m_v14;
};

struct hknpCollectorScratch256 {
    hknpTriangleVecBlock b0, b1, b2, b3;
};

class hknpShapeCollectorBase {
public:
    __forceinline hknpShapeCollectorBase(hknpInplaceTriangleShape* pBuf)
    {
        m_shapeKey = 0xffffffffu;
        m_numShapeTags = 0;
        m_shapeBuffer = pBuf;
        m_internalFlags = 0;
    }

    __forceinline void reset(const hkTransformf& transform, hkVector4fParameter scale, hkUint32 flags)
    {
        m_transform.setRotation(transform.getRotation());
        m_shape = 0;
        m_parentShape = 0;
        m_shapeKey = 0xffffffffu;
        m_numShapeTags = 0;
        m_internalFlags = 0;
        m_flags = flags;
        m_scale = scale;
        m_transform.setTranslation(transform.getTranslation());

        if (transform.getRotation().isApproximatelyEqualSimd(hkMatrix3f::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= 4;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= 1;
            }
        }
    }

    hkTransformf m_transform;                   // 0x000
    hkVector4f m_scale;                         // 0x040
    hkUint32 m_flags;                           // 0x050
    hkUint32 m_pad54;                           // 0x054
    const hknpShape* m_shape;                   // 0x058
    hkUint64 m_pad60;                           // 0x060
    hknpInplaceTriangleShape* m_shapeBuffer;    // 0x068
    const hknpShape* m_parentShape;             // 0x070
    hkUint32 m_shapeKey;                        // 0x078
    int m_numShapeTags;                         // 0x07c
    hknpCollectorScratch256 m_scratch080;       // 0x080..0x180
    hkUint32 m_internalFlags;                   // 0x180
    hkUint32 m_pad184;                          // 0x184
    hkUint64 m_pad188;                          // 0x188
    hkVector4f m_v190, m_v1a0, m_v1b0, m_v1c0, m_v1d0, m_v1e0, m_v1f0; // 0x190..0x200
    hknpCollectorScratch256 m_scratch200;       // 0x200..0x300
    hknpCollectorScratch256 m_scratch300;       // 0x300..0x400
    hkVector4f m_v400;                          // 0x400
    hkUint16 m_shapeTags[10];                   // 0x410..0x424
    hkUint32 m_pad424;                          // 0x424
    hkUint64 m_pad428;                          // 0x428
    hkVector4f m_v430, m_v440;                  // 0x430..0x450
    hknpCollectorScratch256 m_scratch450;       // 0x450..0x550
    hknpCollectorScratch256 m_scratch550;       // 0x550..0x650
    hknpCollectorScratch256 m_scratch650;       // 0x650..0x750
    hknpCollectorScratch256 m_scratch750;       // 0x750..0x850
    hknpCollectorScratch256 m_scratch850;       // 0x850..0x950
    hknpCollectorScratch256 m_scratch950;       // 0x950..0xa50
    hknpCollectorScratch256 m_scratcha50;       // 0xa50..0xb50
    hknpCollectorScratch256 m_scratchb50;       // 0xb50..0xc50
};

class hknpShapeCollector : public hknpShapeCollectorBase {
public:
    __forceinline hknpShapeCollector()
        : hknpShapeCollectorBase(&m_inplaceTriangleShape)
        , m_inplaceTriangleShape(0.01f)
    {
        reset(hkTransformf::getIdentity(), hkVector4f::getConstant<HK_QUADREAL_1>(), 8);
    }

    hknpInplaceTriangleShape m_inplaceTriangleShape; // 0xc50..0xd40
};

class hknpShapeTagCodec {
public:
    struct DecodeOutput {
        DecodeOutput()
            : m_materialId(0xffff)
            , m_collisionFilterInfo(0)
            , m_userData(0)
        {
        }

        hkUint16 m_materialId;
        hkUint32 m_collisionFilterInfo;
        hkUint64 m_userData;
    };

    virtual ~hknpShapeTagCodec();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void decode(hkUint16 shapeTag, int type, const void* body, const hknpShape* rootShape,
                        const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* leafShape,
                        DecodeOutput* out) const;
};

extern hknpShapeTagCodec* DAT_1465434b8;

namespace bhkUtilFunctions {
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int aKey);
}

// src: PC_PDB_2019 0x141d8c310
unsigned int bhkUtilFunctions::GetMaterialForShape(const hknpShape* apShape, unsigned int aKey)
{
    unsigned int uiMat = 0;
    if (aKey == 0xffffffffu) {
        uiMat = static_cast<unsigned int>(apShape->m_userData);
    } else if (apShape->m_flags & 4) {
        hknpShapeCollector leafShapeCollector;
        for (int i = 0; i < 10; ++i)
            leafShapeCollector.m_shapeTags[i] = 0xffff;

        apShape->getLeafShapes(&aKey, 1, &leafShapeCollector);

        hknpShapeTagCodec::DecodeOutput decoded;
        DAT_1465434b8->decode(
            leafShapeCollector.m_shapeTags[0],
            0,
            0,
            apShape,
            leafShapeCollector.m_parentShape,
            aKey,
            leafShapeCollector.m_shape,
            &decoded);

        if (decoded.m_userData == 0 && leafShapeCollector.m_shape && leafShapeCollector.m_shape->getType() == 11) {
            const hknpShape* pChild = static_cast<const hknpDecoratorShape*>(leafShapeCollector.m_shape)->m_childShape;
            if (pChild)
                decoded.m_userData = pChild->m_userData;
        }

        uiMat = static_cast<unsigned int>(decoded.m_userData);
        if (!uiMat)
            uiMat = static_cast<unsigned int>(apShape->m_userData);
    }

    return uiMat;
}
}   // namespace f4m_141d8c310
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
