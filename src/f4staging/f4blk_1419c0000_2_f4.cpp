// src/f4staging/f4blk_1419c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419c2eb0
namespace f4m_1419c2eb0 {
class hkLocalFrame;
class hknpShape;
struct hknpBodyCinfo {
    const hknpShape* m_shape;
    unsigned m_reservedBodyId, m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo, m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkLocalFrame* m_localFrame;
};

struct hknpConstraintCinfo {
    const void* m_constraintData;
    unsigned m_bodyA, m_bodyB;
    unsigned char m_flags;
};
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpMotionCinfo;

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArray<hknpMaterial> m_materials;
    hkArray<hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
};

struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
    hkaBone() : m_lockTranslation(false) {}
};

class hkaSkeleton : public hkReferencedObject {
public:
    __forceinline hkaSkeleton() {}
    virtual ~hkaSkeleton();
    virtual const hkClass* getClassType() const;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    struct LocalFrameOnBone { hkLocalFrame* m_localFrame; short m_boneIndex; };
    struct Partition { hkStringPtr m_name; short m_startBoneIndex, m_numBones; };
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

namespace hknpRagdollUtils {
// src: symbol map
hkaSkeleton* createSkeletonFromPhysicsSystem(const hknpPhysicsSystemData* system) {
    hkaSkeleton* skeleton = new hkaSkeleton;
    for (int i = 0; i < system->m_constraintCinfos.getSize() + 1; ++i) {
        hkUint16 parent = i == 0 ? hkUint16(-1) : hkUint16(system->m_constraintCinfos[i-1].m_bodyB);
        skeleton->m_parentIndices.expandOne() = parent;
        const hknpBodyCinfo& body = system->m_bodyCinfos[i];
        hkQsTransformf bodyTransform(hkQsTransformf::IDENTITY);
        bodyTransform.m_rotation = body.m_orientation;
        bodyTransform.m_translation = body.m_position;
        if (i == 0) {
            skeleton->m_referencePose.expandOne() = bodyTransform;
        } else {
            const hknpBodyCinfo& parentBody = system->m_bodyCinfos[parent];
            hkQsTransformf parentTransform(hkQsTransformf::IDENTITY);
            parentTransform.m_rotation = parentBody.m_orientation;
            parentTransform.m_translation = parentBody.m_position;
            skeleton->m_referencePose.expandOne().setMulInverseMul(parentTransform, bodyTransform);
        }
        hkaBone& bone = skeleton->m_bones.expandOne();
        bone.m_lockTranslation = (i != 0);
        bone.m_name = body.m_name;
    }
    skeleton->m_name = system->m_bodyCinfos[0].m_name;
    if (!skeleton->m_bones.getSize()) {
        skeleton->removeReference();
        skeleton = 0;
    }
    return skeleton;
}
}
}   // namespace f4m_1419c2eb0
