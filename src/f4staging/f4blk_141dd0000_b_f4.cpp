// src/f4staging/f4blk_141dd0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ddb330
namespace f4m_141ddb330 {
// src: PC_PDB_2019 (class name)
class hclShape : public hkReferencedObject {
};

// src: PC_PDB_2019 (class name)
class hclPointContactPlanesShape : public hclShape {
public:
    hclPointContactPlanesShape();

    uint8_t unk10[0x20 - 0x10];
};

// src: PC_PDB_2019 (class name). Only the pinch-detection fields this unit sets.
class hclCollidable : public hkReferencedObject {
public:
    hclCollidable(const hclShape* shape);

    uint8_t unk10[0x80 - 0x10];
    hkBool m_pinchDetectionEnabled;
    hkInt8 m_pinchDetectionPriority;
    uint8_t unk82[0x84 - 0x82];
    hkReal m_pinchDetectionRadius;
    uint8_t unk88[0x90 - 0x88];
};

// src: PC_PDB_2019 (class name). Only the landscape collision settings this unit reads.
class hclSimClothData : public hkReferencedObject {
public:
    uint8_t unk10[0x2c - 0x10];
    hkBool m_doNormals;
    uint8_t unk2D[0x140 - 0x2d];
    hkBool m_landscapePinchDetectionEnabled;
    hkInt8 m_landscapePinchDetectionPriority;
    uint8_t unk142[0x144 - 0x142];
    hkReal m_landscapePinchDetectionRadius;
};

class hclCollisionTriangles;
class hclCollisionConvexes;

// src: PC_PDB_2019 (class layout)
class hclSimClothInstance {
public:
    void addLandscapeCollision(hclCollisionTriangles* landscapeTriangles, hclCollisionConvexes* landscapeConvexes);
    void enableCollisionAabbsUpdate(bool enable);

    uint8_t unk00[0x10];
    const hclSimClothData* m_simClothData;
    uint8_t unk18[0xf0 - 0x18];
    hclCollidable* m_landscapePlanes;
    hclCollisionTriangles* m_landscapeTriangles;
    hclCollisionConvexes* m_landscapeConvexes;
};

// src: PC_PDB_2019 0x141ddb330
void hclSimClothInstance::addLandscapeCollision(hclCollisionTriangles* landscapeTriangles, hclCollisionConvexes* landscapeConvexes)
{
    hclPointContactPlanesShape* shape = new hclPointContactPlanesShape();
    m_landscapePlanes = new hclCollidable(shape);
    shape->removeReference();
    if (m_simClothData->m_doNormals && m_simClothData->m_landscapePinchDetectionEnabled) {
        m_landscapePlanes->m_pinchDetectionEnabled = m_simClothData->m_landscapePinchDetectionEnabled;
        m_landscapePlanes->m_pinchDetectionPriority = m_simClothData->m_landscapePinchDetectionPriority;
        m_landscapePlanes->m_pinchDetectionRadius = m_simClothData->m_landscapePinchDetectionRadius;
    }
    m_landscapeTriangles = landscapeTriangles;
    m_landscapeConvexes = landscapeConvexes;
    enableCollisionAabbsUpdate(true);
}
}   // namespace f4m_141ddb330

// @f4 0x141ddb650
namespace f4m_141ddb650 {
class hclShape : public hkReferencedObject { int m_type; };
class hclCollidable : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity,m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape* m_shape;
    hclCollidable(const hclShape* shape);
    virtual ~hclCollidable();
};

// src: PC_PDB_2019 0x141ddb650
hclCollidable::hclCollidable(const hclShape* shape):m_shape(shape) {
    shape->addReference();
    m_transform.setIdentity();
    m_linearVelocity.setZero();
    m_angularVelocity.setZero();
    m_name=static_cast<const char*>(0);
    m_pinchDetectionEnabled=false;
    m_pinchDetectionPriority=0;
    m_pinchDetectionRadius=0.01f;
}
}   // namespace f4m_141ddb650
