// src/f4staging/f4blk_142010000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142019540
namespace f4m_142019540 {

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkaSkeleton;

// hkString::memSet (the shared map names this address memCmp: folded)
extern "C" void FUN_1416550c0(void* dst, int c, int n);

// Havok 2014.1 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
	public:
		__forceinline T& operator[] (int i) { return m_data.val()[i]; }
		__forceinline const T& operator[] (int i) const { return m_data.val()[i]; }
		__forceinline T* begin() { return m_data.val(); }

	protected:
		__forceinline hkFixedArray() {}

		hkPadSpu<T*> m_data;
		hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
	public:
		__forceinline hkLocalBuffer(int capacity, const char* what = 0)
		{
			this->m_data = hkAllocateStack<T>(capacity);
			this->m_size = capacity;
		}

		__forceinline ~hkLocalBuffer()
		{
			hkDeallocateStack(this->m_data.val(), this->m_size);
		}

		__forceinline int getSize() const { return this->m_size; }
};
// Havok 2014.1 hkaAnimation.h
class hkaAnimation : public hkReferencedObject
{
	public:
		enum AnimationType
		{
			HK_UNKNOWN_ANIMATION = 0,
			HK_INTERLEAVED_ANIMATION,
			HK_MIRRORED_ANIMATION,
			HK_SPLINE_COMPRESSED_ANIMATION,
			HK_QUANTIZED_COMPRESSED_ANIMATION,
			HK_PREDICTIVE_COMPRESSED_ANIMATION,
			HK_REFERENCE_POSE_ANIMATION,
		};

		struct DataChunk
		{
			const hkUint8* m_data;
			hkUint32 m_size;
		};

		hkEnum<hkaAnimation::AnimationType, hkInt32> m_type;
		hkReal m_duration;
		int m_numberOfTransformTracks;
		int m_numberOfFloatTracks;
		hkRefPtr< const class hkaAnimatedReferenceFrame > m_extractedMotion;
		hkArray< class hkaAnnotationTrack > m_annotationTracks;
};

// Havok 2014.1 hkaPredictiveCompressedAnimation.h
class hkaPredictiveCompressedAnimation : public hkaAnimation
{
	public:
		void sampleFullPose(	hkUint32 frameIndex, hkReal frameDelta,
								const hkUint8* compressedData,
								const hkQsTransform* refBones, const hkReal* refFloats,
								int numBones, int numFloats,
								hkQsTransform* bonesOut, hkReal* floatsOut,
								hkUint8* boneWeightsInOut, hkUint8* floatWeightsInOut ) const;

		static void __cdecl samplePartialWithDataChunks(	int frameIndex, hkReal frameDelta,
															int numTransformTracks, int numFloatTracks,
															const hkQsTransform* referenceBones, const hkReal* referenceFloats,
															const DataChunk* chunks, int numChunks,
															hkQsTransform* transformTracksOut, hkReal* floatTracksOut );

	private:
		enum IntArrayID
		{
			BLOCK_OFFSETS,
			FIRST_FLOAT_BLOCK_OFFSETS,
			IS_ANIMATED_BITMAP,
			IS_FIXED_RANGE_BITMAP,
			DYNAMIC_BONE_TRACK_INDEX,
			DYNAMIC_FLOAT_TRACK_INDEX,
			STATIC_BONE_TRACK_INDEX,
			STATIC_FLOAT_TRACK_INDEX,
			RENORM_QUATERNION_INDEX,

			NUM_INT_ARRAYS
		};

		enum FloatArrayID
		{
			STATIC_VALUES,
			DYNAMIC_SCALES,
			DYNAMIC_OFFSETS,

			NUM_FLOAT_ARRAYS
		};

		hkArray<hkUint8> m_compressedData;
		hkArray<hkUint16> m_intData;
		hkInt32 m_intArrayOffsets[NUM_INT_ARRAYS];
		hkArray<hkReal> m_floatData;
		hkInt32 m_floatArrayOffsets[NUM_FLOAT_ARRAYS];
		hkInt32 m_numBones;
		hkInt32 m_numFloatSlots;
		hkInt32 m_numFrames;
		hkInt32 m_firstFloatBlockScaleAndOffsetIndex;
		const hkaSkeleton* m_skeleton;
		hkInt32 m_maxCompressedBytesPerFrame;
};

// src: PC_PDB_2019 0x142019540
void __cdecl hkaPredictiveCompressedAnimation::samplePartialWithDataChunks(	int frameIndex, hkReal frameDelta,
																			int numTransformTracks, int numFloatTracks,
																			const hkQsTransform* referenceBones, const hkReal* referenceFloats,
																			const DataChunk* chunks, int numChunks,
																			hkQsTransform* transformTracksOut, hkReal* floatTracksOut )
{
	const hkaPredictiveCompressedAnimation* anim = reinterpret_cast<const hkaPredictiveCompressedAnimation*>(chunks[0].m_data);
	const int numBones = anim->m_numBones;
	const int numFloats = anim->m_numFloatSlots;

	hkLocalBuffer<hkQsTransform> bones((numBones + 3) & ~3);
	hkLocalBuffer<hkReal> floats((numFloats + 3) & ~3);
	hkLocalBuffer<hkUint8> boneWeights((numBones + 15) & ~15);
	hkLocalBuffer<hkUint8> floatWeights((numFloats + 15) & ~15);

	FUN_1416550c0(boneWeights.begin(), 0xff, numBones);
	FUN_1416550c0(floatWeights.begin(), 0xff, numFloats);

	anim->sampleFullPose(frameIndex, frameDelta, chunks[1].m_data, referenceBones, referenceFloats,
		numBones, numFloats, bones.begin(), floats.begin(), boneWeights.begin(), floatWeights.begin());

	int i, j;
	for (i = 0, j = 0; i < numBones && j < numTransformTracks; ++i)
	{
		if (boneWeights[i] > 0)
		{
			*transformTracksOut++ = bones[i];
			j++;
		}
	}

	for (i = 0, j = 0; i < numFloats && j < numFloatTracks; ++i)
	{
		if (floatWeights[i] > 0)
		{
			*floatTracksOut++ = floats[i];
			j++;
		}
	}
}
}   // namespace f4m_142019540
