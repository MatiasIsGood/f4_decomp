// src/f4staging/f4blk_141fa0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fac420
namespace f4m_141fac420 {
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct AnimationTempAllocator {
    hkMemoryAllocator &get(const void *) const { return DAT_14382a4c8; }
};
class hkaQuantizedAnimation {
public:
    static void sampleFullPose(const unsigned char *headerData, int numBones, int numFloats,
    hkQsTransformf *bonesOut, float *floatsOut, float *boneWeightsOut,
    float *floatWeightsOut, const hkQsTransformf *referencePose,
    const float *referenceFloats, float time, bool useSlerp, float frameSteppingTolerance);
    static void sampleFullPose(const unsigned char *, int, int, hkQsTransformf *,
        float *, float *, float *, const hkQsTransformf *, const float *,
        hkQsTransformf *, hkQsTransformf *, float *, float *, float, bool, float);
};
struct PoseHeader {
    unsigned short headerSize, numBones, numFloats;
};

void hkaQuantizedAnimation::sampleFullPose(const unsigned char *headerData, int numBones, int numFloats,
    hkQsTransformf *bonesOut, float *floatsOut, float *boneWeightsOut,
    float *floatWeightsOut, const hkQsTransformf *referencePose,
    const float *referenceFloats, float time, bool useSlerp, float frameSteppingTolerance) {
    const PoseHeader *header = reinterpret_cast<const PoseHeader *>(headerData);
    hkArray<hkQsTransformf, AnimationTempAllocator> bones0((header->numBones + 3) & ~3);
    hkArray<hkQsTransformf, AnimationTempAllocator> bones1((header->numBones + 3) & ~3);
    hkArray<float, AnimationTempAllocator> floats0((header->numFloats + 3) & ~3);
    hkArray<float, AnimationTempAllocator> floats1((header->numFloats + 3) & ~3);
    hkaQuantizedAnimation::sampleFullPose(headerData, numBones, numFloats, bonesOut,
        floatsOut, boneWeightsOut, floatWeightsOut, referencePose, referenceFloats,
        bones0.begin(), bones1.begin(), floats0.begin(), floats1.begin(),
        time, useSlerp, frameSteppingTolerance);
}
}   // namespace f4m_141fac420
