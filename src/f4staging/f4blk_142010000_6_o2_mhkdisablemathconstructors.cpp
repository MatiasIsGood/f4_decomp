// src/f4staging/f4blk_142010000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x142016bb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142016bb0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAnimatedReferenceFrame;
struct hkaAnnotationTrack;
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
	const char* m_name;                                        // 10 (hkStringPtr)
	hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;  // 18
	hkArray<hkaBone, hkContainerHeapAllocator> m_bones;          // 28
	hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;  // 38
	hkArray<hkReal, hkContainerHeapAllocator> m_referenceFloats;       // 48
};

class hkaAnimation : public hkReferencedObject
{
public:
	virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const = 0;  // 20
	virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut,
		hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;   // 28
	virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks,
		hkQsTransformf* transformOut) const;   // 30
	virtual void sampleIndividualFloatTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks,
		hkReal* out) const;   // 38
	virtual int getSizeInBytes() const = 0;         // 40
	virtual int getNumOriginalFrames() const = 0;   // 48

	// The SDK declares this HK_FORCE_INLINE; the game inlines it here (an out-of-line copy exists in another unit).
	__forceinline void getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const;

	enum AnimationType { HK_UNKNOWN_ANIMATION = 0 };
	hkEnum<AnimationType, hkInt32> m_type;   // 10
	hkReal m_duration;                  // 14
	int m_numberOfTransformTracks;      // 18
	int m_numberOfFloatTracks;          // 1C
	hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion;   // 20
	hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;   // 28
};

__forceinline void hkaAnimation::getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const
{
	const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;

	const hkSimdReal t = hkSimdReal::fromFloat(time);
	const hkSimdReal duration = hkSimdReal::fromFloat(m_duration);
	hkSimdReal maxFrame; maxFrame.setFromInt32(maxFrameIndex);
	hkSimdReal frameFloat = (t / duration) * maxFrame;
	frameFloat.zeroIfFalse(duration.greaterZero());
	hkSimdReal frameFloor; frameFloor.setFloor(frameFloat);
	hkInt32 frame; frameFloor.storeSaturateInt32(&frame);
	frameOut = frame;

	if (frameOut > maxFrameIndex - 1)
	{
		frameOut = maxFrameIndex - 1;
		deltaOut = 1.0f;
	}
	else
	{
		hkSimdReal delta; delta.setClampedZeroOne(frameFloat - frameFloor);
		deltaOut = delta.getReal();
	}
}

class hkaPredictiveCompressedAnimation : public hkaAnimation
{
public:
	void sampleFullPose(hkQsTransformf* bonesOut, hkReal* floatsOut, hkReal time) const;
	void sampleFullPose(hkUint32 frameIndex, hkReal frameDelta, const hkUint8* compressedData,
		const hkQsTransformf* refBones, const hkReal* refFloats, int numBones, int numFloats,
		hkQsTransformf* bonesOut, hkReal* floatsOut, hkUint8* boneWeightsInOut, hkUint8* floatWeightsInOut) const;

	hkArray<hkUint8, hkContainerHeapAllocator> m_compressedData;   // 38
	hkArray<hkUint16, hkContainerHeapAllocator> m_intData;         // 48
	int m_intArrayOffsets[9];                                      // 58
	hkArray<hkReal, hkContainerHeapAllocator> m_floatData;         // 80
	int m_floatArrayOffsets[3];                                    // 90
	int m_numBones;                                                // 9C
	int m_numFloatSlots;                                           // A0
	int m_numFrames;                                               // A4
	int m_firstFloatBlockScaleAndOffsetIndex;                      // A8
	const hkaSkeleton* m_skeleton;                                 // B0
	int m_maxCompressedBytesPerFrame;                              // B8
};

// src: PC_PDB_2019 0x142016bb0
void hkaPredictiveCompressedAnimation::sampleFullPose(hkQsTransformf* bonesOut, hkReal* floatsOut, hkReal time) const
{
	hkUint32 frameIndex;
	hkReal frameDelta;
	getFrameAndDelta(time, frameIndex, frameDelta);

	sampleFullPose(frameIndex, frameDelta, 0, m_skeleton->m_referencePose.begin(),
		m_skeleton->m_referenceFloats.begin(), m_numBones, m_numFloatSlots, bonesOut, floatsOut, 0, 0);
}
}   // namespace f4m_142016bb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
