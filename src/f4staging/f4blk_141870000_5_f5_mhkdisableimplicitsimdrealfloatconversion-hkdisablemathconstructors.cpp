// src/f4staging/f4blk_141870000_5_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141875440
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_TIMER_BEGIN_LIST")
#pragma push_macro("HK_TIMER_END_LIST")
#pragma push_macro("HK_TIMER_SPLIT_LIST")
namespace f4m_141875440 {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1

class hkMonitorStream
{
public:
	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;
		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};

	struct TimerBeginListCommand : public TimerCommand
	{
		const char* m_nameOfFirstSplit;
	};

	static hkMonitorStream& __cdecl getInstance()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return *hkMonitorStream__m_instance.getData();
	}

	__forceinline char* __cdecl getEnd() { return m_end.val(); }
	__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
	__forceinline hkBool __cdecl memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void __cdecl setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_TIMER_BEGIN_LIST(NAME, FIRSTSPLIT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Lt" NAME; h->m_nameOfFirstSplit = "St" FIRSTSPLIT; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

#define HK_TIMER_SPLIT_LIST(NAME) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "St" NAME; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

#define HK_TIMER_END_LIST() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "lt"; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

template <typename T>
class hkFixedArray
{
public:
	__forceinline T* begin() { return m_data; }
	__forceinline const T* begin() const { return m_data; }
	__forceinline T& operator[](int i) { return m_data[i]; }
	__forceinline const T& operator[](int i) const { return m_data[i]; }
	__forceinline int getSize() const { return m_size; }

protected:
	hkPadSpu<T*> m_data;
	hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
	__forceinline hkLocalBuffer(int n, const char* what = 0)
	{
		(void)what;
		this->m_data = hkAllocateStack<T>(n, what);
		this->m_size = n;
	}

	__forceinline ~hkLocalBuffer()
	{
		hkDeallocateStack<T>(this->m_data, this->m_size);
	}
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
		this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	__forceinline hkBool wasReallocated() const
	{
		return m_localMemory != this->m_data;
	}

	__forceinline ~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T, hkContainerHeapAllocator>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

class hkLocalFrame;

class hkaBone
{
public:
	hkStringPtr m_name;
	hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
	struct LocalFrameOnBone
	{
		hkRefPtr<hkLocalFrame> m_localFrame;
		hkInt16 m_boneIndex;
	};

	struct Partition
	{
		hkStringPtr m_name;
		hkInt16 m_startBoneIndex;
		hkInt16 m_numBones;
	};

	hkStringPtr m_name;
	hkArray<hkInt16> m_parentIndices;
	hkArray<hkaBone> m_bones;
	hkArray<hkQsTransformf> m_referencePose;
	hkArray<hkReal> m_referenceFloats;
	hkArray<hkStringPtr> m_floatSlots;
	hkArray<LocalFrameOnBone> m_localFrames;
	hkArray<Partition> m_partitions;
};

class hkaAnimation;

class hkaAnimationBinding : public hkReferencedObject
{
public:
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2
	};

	hkStringPtr m_originalSkeletonName;
	hkRefPtr<hkaAnimation> m_animation;
	hkArray<hkInt16> m_transformTrackToBoneIndices;
	hkArray<hkInt16> m_floatTrackToFloatSlotIndices;
	hkArray<hkInt16> m_partitionIndices;
	hkEnum<BlendHint, hkInt8> m_blendHint;
};

class hkaPartitionedAnimationUtility
{
public:
	static hkInt16 __cdecl getNumberOfBonesInPartitions(const hkArray<hkaSkeleton::Partition>& partitions);
	static void __cdecl getPartitionsFromIndices(const hkaSkeleton* skeleton, const hkArray<hkInt16>& partitionIndices, hkArray<hkaSkeleton::Partition>& partitionsOut);
};

class hkaSkeletonMapperData
{
public:
	enum MappingType
	{
		HK_RAGDOLL_MAPPING = 0,
		HK_RETARGETING_MAPPING = 1
	};

	struct PartitionMappingRange
	{
		int m_startMappingIndex;
		int m_numMappings;
	};

	struct SimpleMapping
	{
		hkInt16 m_boneA;
		hkInt16 m_boneB;
		hkQsTransformf m_aFromBTransform;
	};

	struct ChainMapping
	{
		hkInt16 m_startBoneA;
		hkInt16 m_endBoneA;
		hkInt16 m_startBoneB;
		hkInt16 m_endBoneB;
		hkQsTransformf m_startAFromBTransform;
		hkQsTransformf m_endAFromBTransform;
	};

	hkRefPtr<const hkaSkeleton> m_skeletonA;
	hkRefPtr<const hkaSkeleton> m_skeletonB;
	hkArray<hkInt16> m_partitionMap;
	hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges;
	hkArray<PartitionMappingRange> m_chainMappingPartitionRanges;
	hkArray<SimpleMapping> m_simpleMappings;
	hkArray<ChainMapping> m_chainMappings;
	hkArray<hkInt16> m_unmappedBones;
	hkQsTransformf m_extractedMotionMapping;
	hkBool m_keepUnmappedLocal;
	hkEnum<MappingType, hkInt32> m_mappingType;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
	static void __cdecl combinedPoseFromAdditivePoseAndReferencePose(
		const hkQsTransformf* additivePose,
		const hkQsTransformf* referencePose,
		const hkInt16* boneToTrackIndices,
		int startBoneIndex,
		int numBones,
		hkaAnimationBinding::BlendHint additiveHint,
		hkQsTransformf* combinedPoseOut);

	static void __cdecl additivePoseFromCombinedPoseAndReferencePose(
		const hkQsTransformf* combinedPose,
		const hkQsTransformf* referencePose,
		const hkInt16* boneToTrackIndices,
		int startBoneIndex,
		int numBones,
		hkaAnimationBinding::BlendHint additiveHint,
		hkQsTransformf* additivePoseOut);

	hkaSkeletonMapperData m_mapping;

private:
	static void __cdecl setMulWithScaling(
		hkaSkeletonMapperData::MappingType type,
		hkQsTransformf& dst,
		const hkQsTransformf& map,
		const hkQsTransformf& src);

	static void __cdecl mapPoseLocalSpaceInternal(
		const hkaSkeletonMapperData& mapping,
		const hkQsTransformf* poseALocalSpaceOriginal,
		hkQsTransformf* poseBLocalSpaceInOut,
		const hkInt16* boneToTrackIndicesA,
		const hkInt16* boneToTrackIndicesB,
		const hkArray<hkInt16>& partitionIndicesA,
		hkaAnimationBinding::BlendHint blendHint,
		bool mapToFullPose,
		const hkReal* weightsA,
		hkReal* weightsBOut);
};

// src: PC_PDB_2019 0x141876ef0 (_normalize3TwoAtOnce)
// @f4-second-body 0x141876ef0
static void FUN_141876ef0(hkVector4f& A, hkVector4f& B)
{
	hkVector4f lenA;
	lenA.setAll(A.lengthSquared<3>());
	hkVector4f lenSq;
	lenSq.setXYZ_W(lenA, B.lengthSquared<3>());
	lenSq.setSqrtInverse(lenSq);
	A.mul(lenSq.getComponent<0>());
	B.mul(lenSq.getComponent<3>());
}

// src: PC_PDB_2019 0x141876f90 (_getBoneIndexFromPartition)
// @f4-second-body 0x141876f90
static int FUN_141876f90(bool mapToFullPose, int boneIndex, int partitionStartIndex, int offset)
{
	return mapToFullPose ? boneIndex : boneIndex - partitionStartIndex + offset;
}

// src: PC_PDB_2019 0x141875440
void hkaSkeletonMapper::mapPoseLocalSpaceInternal(
	const hkaSkeletonMapperData& mapping,
	const hkQsTransformf* poseALocalSpaceOriginal,
	hkQsTransformf* poseBLocalSpaceInOut,
	const hkInt16* boneToTrackIndicesA,
	const hkInt16* boneToTrackIndicesB,
	const hkArray<hkInt16>& partitionIndicesA,
	hkaAnimationBinding::BlendHint blendHint,
	bool mapToFullPose,
	const hkReal* weightsA,
	hkReal* weightsBOut)
{
	HK_TIMER_BEGIN_LIST("MapPoseLocalSpace", "init");

	hkLocalArray<hkaSkeleton::Partition> partitionListA(partitionIndicesA.getSize());
	hkaPartitionedAnimationUtility::getPartitionsFromIndices(mapping.m_skeletonA, partitionIndicesA, partitionListA);

	hkLocalArray<hkaSkeleton::Partition> mappedPartitionListB(partitionIndicesA.getSize());
	for (int i = 0; i < partitionIndicesA.getSize(); i++)
	{
		const int partitionIndexB = mapping.m_partitionMap[partitionIndicesA[i]];
		if (partitionIndexB >= 0)
		{
			mappedPartitionListB.pushBack(mapping.m_skeletonB->m_partitions[partitionIndexB]);
		}
	}

	HK_TIMER_SPLIT_LIST("simpleMappings");

	const bool isAdditive = (blendHint == hkaAnimationBinding::ADDITIVE_DEPRECATED || blendHint == hkaAnimationBinding::ADDITIVE);
	const bool isUnpartitioned = partitionIndicesA.isEmpty();

	const hkInt16 numBonesA = (isUnpartitioned || mapToFullPose)
		? static_cast<hkInt16>(mapping.m_skeletonA->m_bones.getSize())
		: hkaPartitionedAnimationUtility::getNumberOfBonesInPartitions(partitionListA);
	const hkInt16 numBonesB = (isUnpartitioned || mapToFullPose)
		? static_cast<hkInt16>(mapping.m_skeletonB->m_bones.getSize())
		: hkaPartitionedAnimationUtility::getNumberOfBonesInPartitions(mappedPartitionListB);

	hkLocalBuffer<hkQsTransformf> poseALocalSpaceTemp(numBonesA);
	const hkQsTransformf* poseALocalSpace;

	int numTempWeights = 0;
	if (weightsBOut == 0)
	{
		numTempWeights = hkMath::max2(numBonesA, numBonesB);
		weightsBOut = hkAllocateStack<hkReal>(numTempWeights);
		weightsA = weightsBOut;
	}

	const bool hasBoneToTrackIndices = (boneToTrackIndicesA != 0) && (boneToTrackIndicesB != 0);

	if (isAdditive)
	{
		combinedPoseFromAdditivePoseAndReferencePose(
			poseALocalSpaceOriginal,
			mapping.m_skeletonA->m_referencePose.begin(),
			boneToTrackIndicesA,
			0,
			numBonesA,
			blendHint,
			poseALocalSpaceTemp.begin());
		poseALocalSpace = poseALocalSpaceTemp.begin();
	}
	else
	{
		poseALocalSpace = poseALocalSpaceOriginal;
	}

	if (!isUnpartitioned)
	{
		const int numPartitionsB = mapping.m_skeletonB->m_partitions.getSize();
		hkLocalBuffer<hkInt16> partitionOffsetsB(numPartitionsB);
		hkString::memSet(partitionOffsetsB.begin(), 0, numPartitionsB * sizeof(hkInt16));

		for (int i = 0; i < partitionIndicesA.getSize(); i++)
		{
			const int partitionIndexB = mapping.m_partitionMap[partitionIndicesA[i]];
			for (int j = partitionIndexB + 1; j < mapping.m_skeletonB->m_partitions.getSize(); j++)
			{
				partitionOffsetsB[j] += mapping.m_skeletonB->m_partitions[partitionIndexB].m_numBones;
			}
		}

		int boneOffsetA = 0;
		for (int p = 0; p < partitionIndicesA.getSize(); p++)
		{
			const int partitionIndexA = partitionIndicesA[p];
			const int partitionIndexB = mapping.m_partitionMap[partitionIndexA];

			if (partitionIndexB < 0)
			{
				continue;
			}

			const hkaSkeleton::Partition& partitionA = mapping.m_skeletonA->m_partitions[partitionIndexA];
			const hkaSkeleton::Partition& partitionB = mapping.m_skeletonB->m_partitions[partitionIndexB];

			const int simpleStart = mapping.m_simpleMappingPartitionRanges[partitionIndexA].m_startMappingIndex;
			const int numSimple = mapping.m_simpleMappingPartitionRanges[partitionIndexA].m_numMappings;
			for (int i = 0; i < numSimple; i++)
			{
				const int mappingIndex = simpleStart + i;
				hkMath::prefetch128(mapping.m_simpleMappings.begin() + mappingIndex + 2);

				const hkaSkeletonMapperData::SimpleMapping& simple = mapping.m_simpleMappings[mappingIndex];
				const int boneIndexA = FUN_141876f90(mapToFullPose, simple.m_boneA, partitionA.m_startBoneIndex, boneOffsetA);
				const int boneIndexB = FUN_141876f90(mapToFullPose, simple.m_boneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);

				setMulWithScaling(mapping.m_mappingType, poseBLocalSpaceInOut[boneIndexB], simple.m_aFromBTransform, poseALocalSpace[boneIndexA]);
				weightsBOut[boneIndexB] = weightsA[boneIndexA];

				hkMath::prefetch128(hkAddByteOffsetConst(&poseALocalSpace[boneIndexA], 128));
				hkMath::prefetch128(hkAddByteOffset(&poseBLocalSpaceInOut[boneIndexB], 128));
			}

			const int chainStart = mapping.m_chainMappingPartitionRanges[partitionIndexA].m_startMappingIndex;
			const int numChains = mapping.m_chainMappingPartitionRanges[partitionIndexA].m_numMappings;
			for (int i = 0; i < numChains; i++)
			{
				const hkaSkeletonMapperData::ChainMapping& chain = mapping.m_chainMappings[chainStart + i];

				hkVector4f endPosA;
				endPosA.setZero();
				hkVector4f endPosB;
				endPosB.setZero();
				hkSimdFloat32 chainLengthA;
				chainLengthA.setZero();

				bool chainValid = true;
				for (hkInt16 boneA = chain.m_endBoneA; boneA > chain.m_startBoneA; boneA = mapping.m_skeletonA->m_parentIndices[boneA])
				{
					const int boneIndexA = FUN_141876f90(mapToFullPose, boneA, partitionA.m_startBoneIndex, boneOffsetA);
					if (boneIndexA < 0 || (numTempWeights == 0 && weightsA[boneIndexA] == 0.0f))
					{
						chainValid = false;
						break;
					}

					const hkQsTransformf& transA = poseALocalSpace[boneIndexA];
					endPosA._setRotatedDir(transA.m_rotation, endPosA);
					endPosA.add(transA.m_translation);
					chainLengthA = chainLengthA + transA.m_translation.length<3>();
				}

				if (!chainValid)
				{
					continue;
				}

				const int startBoneCheckA = FUN_141876f90(mapToFullPose, chain.m_startBoneA, partitionA.m_startBoneIndex, boneOffsetA);
				if (numTempWeights <= 0 && weightsA[startBoneCheckA] == 0.0f)
				{
					continue;
				}

				hkVector4f chainScale;
				chainScale.setMul(chain.m_endAFromBTransform.m_scale, chainLengthA);

				int numChainBonesB = 1;
				for (hkInt16 boneB = chain.m_endBoneB; boneB > chain.m_startBoneB; boneB = mapping.m_skeletonB->m_parentIndices[boneB])
				{
					const int boneIndexB = FUN_141876f90(mapToFullPose, boneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);
					hkQsTransformf& transB = poseBLocalSpaceInOut[boneIndexB];
					hkVector4f scaledTrans = transB.getTranslation();
					scaledTrans.mul(chainScale);
					transB.setTranslation(scaledTrans);
					endPosB._setRotatedDir(transB.m_rotation, endPosB);
					endPosB.add(transB.m_translation);
					numChainBonesB++;
				}

				const int startBoneIndexA = FUN_141876f90(mapToFullPose, chain.m_startBoneA, partitionA.m_startBoneIndex, boneOffsetA);
				const int startBoneIndexB = FUN_141876f90(mapToFullPose, chain.m_startBoneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);
				const int endBoneIndexA = FUN_141876f90(mapToFullPose, chain.m_endBoneA, partitionA.m_startBoneIndex, boneOffsetA);
				const int endBoneIndexB = FUN_141876f90(mapToFullPose, chain.m_endBoneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);

				setMulWithScaling(mapping.m_mappingType, poseBLocalSpaceInOut[startBoneIndexB], chain.m_startAFromBTransform, poseALocalSpace[startBoneIndexA]);

				FUN_141876ef0(endPosA, endPosB);

				hkQuaternionf shortestRotation;
				hkQuaternionUtil::_computeShortestRotation(endPosB, endPosA, shortestRotation);

				hkQuaternionf chainStartRot;
				chainStartRot.m_vec = chain.m_endAFromBTransform.m_translation;

				hkQuaternionf deltaRot;
				deltaRot.setMulInverse(shortestRotation, chainStartRot);

				poseBLocalSpaceInOut[startBoneIndexB].m_rotation.mul(deltaRot);
				poseBLocalSpaceInOut[endBoneIndexB].m_rotation.setMul(chain.m_endAFromBTransform.m_rotation, poseALocalSpace[endBoneIndexA].m_rotation);

				if (numTempWeights == 0)
				{
					hkSimdFloat32 startWeight;
					startWeight.load<1>(&weightsA[startBoneIndexA]);
					hkSimdFloat32 currentWeight;
					currentWeight.load<1>(&weightsA[endBoneIndexA]);
					const hkSimdFloat32 weightDelta = (startWeight - currentWeight) / hkSimdFloat32::fromInt32(numChainBonesB - 1);

					for (hkInt16 boneB = chain.m_endBoneB; boneB >= chain.m_startBoneB; boneB = mapping.m_skeletonB->m_parentIndices[boneB])
					{
						const int boneIndexB = FUN_141876f90(mapToFullPose, boneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);
						currentWeight.store<1>(&weightsBOut[boneIndexB]);
						currentWeight.add(weightDelta);
					}
				}
			}

			boneOffsetA += partitionA.m_numBones;
		}
	}
	else
	{
		const int numSimpleMappings = mapping.m_simpleMappings.getSize();
		for (int i = 0; i < numSimpleMappings; i++)
		{
			hkMath::prefetch128(mapping.m_simpleMappings.begin() + i + 2);
			const hkaSkeletonMapperData::SimpleMapping& simple = mapping.m_simpleMappings[i];
			int boneA = simple.m_boneA;
			int boneB = simple.m_boneB;
			if (hasBoneToTrackIndices)
			{
				boneA = boneToTrackIndicesA[boneA];
				if (boneA < 0)
				{
					continue;
				}
				boneB = boneToTrackIndicesB[boneB];
			}
			setMulWithScaling(mapping.m_mappingType, poseBLocalSpaceInOut[boneB], simple.m_aFromBTransform, poseALocalSpace[boneA]);
			weightsBOut[boneB] = weightsA[boneA];
			hkMath::prefetch128(hkAddByteOffsetConst(&poseALocalSpace[boneA], 128));
			hkMath::prefetch128(hkAddByteOffset(&poseBLocalSpaceInOut[boneB], 128));
		}

		HK_TIMER_SPLIT_LIST("chainMappings");

		const int numChainMappings = mapping.m_chainMappings.getSize();
		for (int i = 0; i < numChainMappings; i++)
		{
			const hkaSkeletonMapperData::ChainMapping& chain = mapping.m_chainMappings[i];
			hkVector4f endPosA;
			endPosA.setZero();
			hkVector4f endPosB;
			endPosB.setZero();
			hkSimdFloat32 chainLengthA;
			chainLengthA.setZero();

			bool chainValid = true;
			for (hkInt16 boneA = chain.m_endBoneA; boneA > chain.m_startBoneA; boneA = mapping.m_skeletonA->m_parentIndices[boneA])
			{
				const hkInt16 trackA = hasBoneToTrackIndices ? boneToTrackIndicesA[boneA] : boneA;
				if (trackA < 0 || (numTempWeights == 0 && weightsA[boneA] == 0.0f))
				{
					chainValid = false;
					break;
				}
				const hkQsTransformf& transA = poseALocalSpace[trackA];
				endPosA._setRotatedDir(transA.m_rotation, endPosA);
				endPosA.add(transA.m_translation);
				chainLengthA = chainLengthA + transA.m_translation.length<3>();
			}

			if (hasBoneToTrackIndices)
			{
				if (!chainValid || boneToTrackIndicesA[chain.m_startBoneA] < 0)
				{
					continue;
				}
				if (numTempWeights <= 0 && weightsA[chain.m_startBoneA] == 0.0f)
				{
					continue;
				}
			}
			else
			{
				if (!chainValid)
				{
					continue;
				}
			}

			hkVector4f chainScale;
			chainScale.setMul(chain.m_endAFromBTransform.m_scale, chainLengthA);

			int numChainBonesB = 1;
			for (hkInt16 boneB = chain.m_endBoneB; boneB > chain.m_startBoneB; boneB = mapping.m_skeletonB->m_parentIndices[boneB])
			{
				const hkInt16 trackB = hasBoneToTrackIndices ? boneToTrackIndicesB[boneB] : boneB;
				hkQsTransformf& transB = poseBLocalSpaceInOut[trackB];
				transB.m_translation.mul(chainScale);
				endPosB._setRotatedDir(transB.m_rotation, endPosB);
				endPosB.add(transB.m_translation);
				numChainBonesB++;
			}

			int startBoneIndexA = chain.m_startBoneA;
			int startBoneIndexB = chain.m_startBoneB;
			int endBoneIndexA = chain.m_endBoneA;
			int endBoneIndexB = chain.m_endBoneB;
			if (hasBoneToTrackIndices)
			{
				startBoneIndexA = boneToTrackIndicesA[startBoneIndexA];
				startBoneIndexB = boneToTrackIndicesB[startBoneIndexB];
				endBoneIndexA = boneToTrackIndicesA[endBoneIndexA];
				endBoneIndexB = boneToTrackIndicesB[endBoneIndexB];
			}

			setMulWithScaling(mapping.m_mappingType, poseBLocalSpaceInOut[startBoneIndexB], chain.m_startAFromBTransform, poseALocalSpace[startBoneIndexA]);
			FUN_141876ef0(endPosA, endPosB);

			hkQuaternionf shortestRotation;
			hkQuaternionUtil::_computeShortestRotation(endPosB, endPosA, shortestRotation);

			hkQuaternionf chainStartRot;
			chainStartRot.m_vec = chain.m_endAFromBTransform.m_translation;

			hkQuaternionf deltaRot;
			deltaRot.setMulInverse(shortestRotation, chainStartRot);

			poseBLocalSpaceInOut[startBoneIndexB].m_rotation.mul(deltaRot);
			poseBLocalSpaceInOut[endBoneIndexB].m_rotation.setMul(chain.m_endAFromBTransform.m_rotation, poseALocalSpace[endBoneIndexA].m_rotation);

			if (numTempWeights == 0)
			{
				hkSimdFloat32 startWeight;
				startWeight.load<1>(&weightsA[startBoneIndexA]);
				hkSimdFloat32 currentWeight;
				currentWeight.load<1>(&weightsA[endBoneIndexA]);
				const hkSimdFloat32 weightDelta = (startWeight - currentWeight) / hkSimdFloat32::fromInt32(numChainBonesB - 1);
				for (hkInt16 boneB = chain.m_endBoneB; boneB >= chain.m_startBoneB; boneB = mapping.m_skeletonB->m_parentIndices[boneB])
				{
					const hkInt16 trackB = hasBoneToTrackIndices ? boneToTrackIndicesB[boneB] : boneB;
					currentWeight.store<1>(&weightsBOut[trackB]);
					currentWeight.add(weightDelta);
				}
			}
		}
	}

	if (isAdditive)
	{
		additivePoseFromCombinedPoseAndReferencePose(
			poseBLocalSpaceInOut,
			mapping.m_skeletonB->m_referencePose.begin(),
			boneToTrackIndicesB,
			0,
			numBonesB,
			blendHint,
			poseBLocalSpaceInOut);
	}

	if (numTempWeights > 0)
	{
		hkDeallocateStack<hkReal>(weightsBOut, numTempWeights);
	}

	HK_TIMER_END_LIST();
}
}   // namespace f4m_141875440
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_TIMER_BEGIN_LIST")
#pragma pop_macro("HK_TIMER_END_LIST")
#pragma pop_macro("HK_TIMER_SPLIT_LIST")
