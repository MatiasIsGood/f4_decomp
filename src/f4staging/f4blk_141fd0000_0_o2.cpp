// src/f4staging/f4blk_141fd0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fd02b0
namespace f4m_141fd02b0 {
namespace hkaBlend
{
	template <class T, int N>
	void blendAddMul(T* blendedTransforms, float* blendedWeights, const T* transforms, const float* weights, const hkSimdFloat32& alpha, int numTransforms);
}

// src: PC_PDB_2019 0x141fd02b0
void blendInPartitions(const hkQsTransformf* partitionPose, int numBones,
	const float* partitionSpaceBoneWeights, int trackOutputOffset,
	hkQsTransformf* outputPose, float* outputBoneWeights)
{
	int firstAligned = (trackOutputOffset + 3) & ~3;
	int alignedCount = (numBones - firstAligned + trackOutputOffset) & ~3;
	int sourceIndex = 0;
	for (int outputIndex = trackOutputOffset; outputIndex < firstAligned; ++outputIndex)
	{
		if (sourceIndex >= numBones)
			break;
		float weight = partitionSpaceBoneWeights[sourceIndex];
		outputPose[outputIndex].blendAddMul(partitionPose[sourceIndex], hkSimdFloat32(weight));
		outputBoneWeights[outputIndex] += weight;
		++sourceIndex;
	}
	if (alignedCount > 0)
	{
		hkSimdFloat32 sampleAlpha = hkSimdFloat32::convert(_mm_set1_ps(1.0f));
		hkaBlend::blendAddMul<hkQsTransformf, 3>(outputPose + firstAligned, outputBoneWeights + firstAligned,
			partitionPose + sourceIndex, partitionSpaceBoneWeights + sourceIndex,
			sampleAlpha, alignedCount);
		sourceIndex += alignedCount;
	}
	int endIndex = trackOutputOffset + numBones;
	for (int outputIndex = trackOutputOffset + sourceIndex; outputIndex < endIndex; ++outputIndex, ++sourceIndex)
	{
		float weight = partitionSpaceBoneWeights[sourceIndex];
		outputPose[outputIndex].blendAddMul(partitionPose[sourceIndex], hkSimdFloat32(weight));
		outputBoneWeights[outputIndex] += weight;
	}
}
}   // namespace f4m_141fd02b0

// @f4 0x141fd0580
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141fd0580 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
extern void FUN_14198a850(const hkQsTransformf &, const hkQsTransformf &, int,
                          hkQsTransformf &);
extern void FUN_141fd0cc0(hkQsTransformf *, const hkQsTransformf *,
                          const float *, const hkSimdFloat32 &, int, int);

// src: PC_PDB_2019 0x141fd0580
void addInPartitions(const hkQsTransformf *partitionPose, short numBones,
                     const float *partitionSpaceBoneWeights,
                     unsigned char additiveFlag, int trackOutputOffset,
                     hkQsTransformf *outputPose) {
  const int hint = (additiveFlag & 1) ? 2 : 1;
  const int aligned = (trackOutputOffset + 3) & ~3;
  const int bulk = (numBones - aligned + trackOutputOffset) & ~3;
  int bone = 0;
  for (int i = trackOutputOffset; i < aligned && bone < numBones; ++i, ++bone) {
    float w = partitionSpaceBoneWeights[bone];
    hkQsTransformf additiveResult;
    FUN_14198a850(outputPose[trackOutputOffset + bone], partitionPose[bone],
                  hint, additiveResult);
    outputPose[i].setInterpolate4(outputPose[i], additiveResult,
                                  hkSimdFloat32::convert(_mm_set1_ps(w)));
  }
  if (bulk > 0) {
    FUN_141fd0cc0(outputPose + aligned, partitionPose + bone,
                  partitionSpaceBoneWeights + bone,
                  hkSimdFloat32::convert(_mm_set1_ps(1.0f)), bulk, hint);
    bone += bulk;
  }
  const int end = trackOutputOffset + numBones;
  for (int i = trackOutputOffset + bone; i < end; ++bone, ++i) {
    float w = partitionSpaceBoneWeights[bone];
    hkQsTransformf additiveResult;
    FUN_14198a850(outputPose[i], partitionPose[bone], hint, additiveResult);
    outputPose[i].setInterpolate4(outputPose[i], additiveResult,
                                  hkSimdFloat32::convert(_mm_set1_ps(w)));
  }
}
}   // namespace f4m_141fd0580
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
