// src/f4staging/f4blk_1418d0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418dab50
namespace f4m_1418dab50 {
class hknpShape;

class hkLocalFrame : public hkReferencedObject {
};

class hknpBody {
public:
    hkTransformf m_transform;                // 0x00
    hkUint32 m_flags;                        // 0x40
    hkUint32 m_collisionFilterInfo;          // 0x44
    const hknpShape* m_shape;                // 0x48
};

struct hknpBodyCinfo {
    hknpBodyCinfo();

    const hknpShape* m_shape;                // 0x00
    hkUint32 m_reservedBodyId;               // 0x08
    hkUint32 m_motionId;                     // 0x0c
    hkUint8 m_qualityId;                     // 0x10
    hkUint16 m_materialId;                   // 0x12
    hkUint32 m_collisionFilterInfo;          // 0x14
    hkUint32 m_flags;                        // 0x18
    hkReal m_collisionLookAheadDistance;     // 0x1c
    hkStringPtr m_name;                      // 0x20
    hkUlong m_userData;                      // 0x28
    hkVector4f m_position;                   // 0x30
    hkQuaternionf m_orientation;             // 0x40
    hkUint8 m_spuFlags;                      // 0x50
    hkRefPtr<hkLocalFrame> m_localFrame;     // 0x58
};

struct hknpMotionCinfo {
    void initializeFromBody(const hknpBody& body, hkReal massOrNegativeDensity);
    void initializeWithMass(const hknpBodyCinfo* bodyCinfos, int numBodyCinfos, hkReal mass);
    void initializeWithDensity(const hknpBodyCinfo* bodyCinfos, int numBodyCinfos, hkReal density);
    void initializeAsKeyFramed(const hknpBodyCinfo* bodyCinfos, int numBodyCinfos);

    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
};

// src: PC_PDB_2019 0x1418dab50
void hknpMotionCinfo::initializeFromBody(const hknpBody& body, hkReal massOrNegativeDensity)
{
    hknpBodyCinfo cinfo;
    cinfo.m_shape = body.m_shape;
    cinfo.m_position = body.m_transform.getTranslation();
    cinfo.m_orientation.set(body.m_transform.getRotation());

    if (massOrNegativeDensity > 0.0f)
        initializeWithMass(&cinfo, 1, massOrNegativeDensity);
    else if (massOrNegativeDensity < 0.0f)
        initializeWithDensity(&cinfo, 1, -massOrNegativeDensity);
    else
        initializeAsKeyFramed(&cinfo, 1);
}
}   // namespace f4m_1418dab50
