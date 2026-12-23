// src/f4staging/f4blk_142000000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x142007960
namespace f4m_142007960 {
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};
class hkaPose {
    const hkaSkeleton *m_skeleton;
    hkArray<hkQsTransformf> m_localPose, m_modelPose;
    hkArray<unsigned> m_boneFlags;
    const hkQsTransformf &calculateBoneModelSpace(int) const;
public:
    const hkQsTransformf &getBoneModelSpace(int index) const {
        if (!(m_boneFlags[index] & 2)) return m_modelPose[index];
        return calculateBoneModelSpace(index);
    }
};
class BSDirectAtModifier {
public:
    char bindableState[0x38];
    hkStringPtr m_name;
    char nodeState[0x1c];
    short m_sourceBoneIndex;
    char boneConfiguration[0x36];
    float m_sourceBonePoseCaptureBlendGain;
    char runtimeState[0x34];
    hkBool m_buseSourceBonePoseCapture;
    float m_sourceBonePoseGain;
    hkQsTransformf m_sourceBonePoseCapture, m_sourceBonePose;
};
namespace BSCustomUtils {
float CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep);
}
extern hkError *DAT_145b03130;
extern const char DAT_142eac420[], DAT_142eac460[];

// src: PC_PDB_2019 0x142007960
void GetSourceBonePose(BSDirectAtModifier &arMod, const hkaSkeleton &arSkeleton,
                       const hkaPose &arPose, float aTimeStep) {
    int index = arMod.m_sourceBoneIndex;
    if (index == -1 || index >= arSkeleton.m_bones.getSize()) {
        if (index >= arSkeleton.m_bones.getSize()) {
            hkStringBuf errStr;
            errStr.printf(DAT_142eac420, arMod.m_name.cString());
            DAT_145b03130->message(hkError::MESSAGE_WARNING, 0, errStr.cString(), DAT_142eac460, 77);
        }
        index = 0;
    }
    const hkQsTransformf source = arMod.m_buseSourceBonePoseCapture ?
        arMod.m_sourceBonePoseCapture : arPose.getBoneModelSpace(index);
    if (arMod.m_sourceBonePoseGain < 1.0f) {
        arMod.m_sourceBonePoseGain = hkMath::clamp(arMod.m_sourceBonePoseGain +
            BSCustomUtils::CalcTimeDeltaAdjustedGain(arMod.m_sourceBonePoseCaptureBlendGain, aTimeStep), 0.0f, 1.0f);
        if (hkMath::equal(arMod.m_sourceBonePoseGain, 1.0f, 0.01f))
            arMod.m_sourceBonePoseGain = 1.0f;
        arMod.m_sourceBonePose.setInterpolate4(arMod.m_sourceBonePose, source,
            hkSimdFloat32::fromFloat(arMod.m_sourceBonePoseGain));
    } else {
        arMod.m_sourceBonePose = source;
    }
}
}   // namespace f4m_142007960
