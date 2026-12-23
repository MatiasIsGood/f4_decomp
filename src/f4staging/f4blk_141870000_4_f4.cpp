// src/f4staging/f4blk_141870000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141874150
namespace f4m_141874150 {
// src: Havok stack-backed array semantics
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        T* localMemory = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_data = localMemory;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = localMemory;
    }

    __forceinline ~hkLocalArray()
    {
        T* const localMemory = m_localMemory;
        if (localMemory == this->m_data) {
            this->clear();
        }
        const int stackAlignment = 128;
        const int numBytes = m_initialCapacity * static_cast<int>(sizeof(T));
        const int alignedBytes = (numBytes + stackAlignment - 1) & -stackAlignment;
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMemory, alignedBytes);
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141874150
class hkaAnimationBinding
{
public:
    enum BlendHint : int;
};

class hkaSkeleton;

// src: Havok mapping data layout and PC_PDB_2019 0x141874150
class hkaSkeletonMapperData
{
    struct SimpleMapping;
    struct ChainMapping;
    struct PartitionMappingRange;

    hkRefPtr<const hkaSkeleton> m_skeletonA;
    hkRefPtr<const hkaSkeleton> m_skeletonB;
    hkArray<short> m_partitionMap;
    hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges;
    hkArray<PartitionMappingRange> m_chainMappingPartitionRanges;
    hkArray<SimpleMapping> m_simpleMappings;
    hkArray<ChainMapping> m_chainMappings;
    hkArray<short> m_unmappedBones;
    hkQsTransformf m_extractedMotionMapping;
    hkBool m_keepUnmappedLocal;
    enum MappingType : int;
    hkEnum<MappingType, int> m_mappingType;
};

// src: PC_PDB_2019 0x141874150
class hkaSkeletonMapper : public hkReferencedObject
{
public:
    void mapPoseLocalSpace(const hkQsTransformf* poseALocalSpaceOriginal, hkQsTransformf* poseBLocalSpaceInOut,
                           const short* boneToTrackIndicesA, const short* boneToTrackIndicesB,
                           hkaAnimationBinding::BlendHint blendHint, const float* weightsA, float* weightsBOut) const;

private:
    // src: PC_PDB_2019 0x141875440
    static void mapPoseLocalSpaceInternal(const hkaSkeletonMapperData& mapping,
                                          const hkQsTransformf* poseALocalSpaceOriginal,
                                          hkQsTransformf* poseBLocalSpaceInOut, const short* boneToTrackIndicesA,
                                          const short* boneToTrackIndicesB, const hkArray<short>& partitionIndices,
                                          hkaAnimationBinding::BlendHint blendHint, bool useTrackIndices,
                                          const float* weightsA, float* weightsBOut);

    hkaSkeletonMapperData m_mapping;
};

// src: PC_PDB_2019 0x141874150
void hkaSkeletonMapper::mapPoseLocalSpace(const hkQsTransformf* poseALocalSpaceOriginal,
                                        hkQsTransformf* poseBLocalSpaceInOut, const short* boneToTrackIndicesA,
                                        const short* boneToTrackIndicesB, hkaAnimationBinding::BlendHint blendHint,
                                        const float* weightsA, float* weightsBOut) const
{
    hkLocalArray<short> partitionIndices(0);
    mapPoseLocalSpaceInternal(m_mapping, poseALocalSpaceOriginal, poseBLocalSpaceInOut, boneToTrackIndicesA,
                              boneToTrackIndicesB, partitionIndices, blendHint, true, weightsA, weightsBOut);
}
}   // namespace f4m_141874150

// @f4 0x1418743d0
namespace f4m_1418743d0 {
// Havok 2014.1 hkaBone.h
class hkaBone
{
	public:
		hkStringPtr m_name;
		hkBool m_lockTranslation;
};

// Havok 2014.1 hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
	public:
		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
};

// Havok 2014.1 hkaSkeletonMapperData.h
class hkaSkeletonMapperData
{
	public:
		enum MappingType
		{
			HK_RAGDOLL_MAPPING = 0,
			HK_RETARGETING_MAPPING = 1
		};

		struct SimpleMapping
		{
			hkInt16 m_boneA;
			hkInt16 m_boneB;
			hkQsTransform m_aFromBTransform;
		};

		struct ChainMapping
		{
			hkInt16 m_startBoneA;
			hkInt16 m_endBoneA;
			hkInt16 m_startBoneB;
			hkInt16 m_endBoneB;
			hkQsTransform m_startAFromBTransform;
			hkQsTransform m_endAFromBTransform;
		};

		struct PartitionMappingRange
		{
			int m_startMappingIndex;
			int m_numMappings;
		};

		hkRefPtr<const hkaSkeleton> m_skeletonA;
		hkRefPtr<const hkaSkeleton> m_skeletonB;
		hkArray<hkInt16> m_partitionMap;
		hkArray<struct PartitionMappingRange> m_simpleMappingPartitionRanges;
		hkArray<struct PartitionMappingRange> m_chainMappingPartitionRanges;
		hkArray<struct SimpleMapping> m_simpleMappings;
		hkArray<struct ChainMapping> m_chainMappings;
		hkArray<hkInt16> m_unmappedBones;
		hkQsTransform m_extractedMotionMapping;
		hkBool m_keepUnmappedLocal;
		hkEnum< hkaSkeletonMapperData::MappingType, hkInt32 > m_mappingType;
};

class hkaAnimation;

// Havok 2014.1 hkaAnimationBinding.h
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
		hkArray< hkInt16 > m_transformTrackToBoneIndices;
		hkArray< hkInt16 > m_floatTrackToFloatSlotIndices;
		hkArray< hkInt16 > m_partitionIndices;
		hkEnum<BlendHint, hkInt8> m_blendHint;
};

// Havok 2014.1 hkaSkeletonUtils.h, only what this function uses.
class hkaSkeletonUtils
{
	public:
		static hkBool __cdecl getBoneChain(const hkaSkeleton& skeleton, hkInt16 startBone, hkInt16 endBone, hkArray<hkInt16>& bonesOut);
};

// Havok 2014.1 hkaSkeletonMapper.h, only what this function uses.
class hkaSkeletonMapper : public hkReferencedObject
{
	public:
		void initializeBindingMaps(
			const hkaAnimationBinding* binding,
			hkArray< hkInt16 >& srcBoneToTrackIndicesOut,
			hkArray< hkInt16 >& dstBoneToTrackIndicesOut,
			hkArray< hkInt16 >& dstTrackToBoneIndicesOut ) const;

		class hkaSkeletonMapperData m_mapping;
};

// src: PC_PDB_2019 0x1418743d0
void hkaSkeletonMapper::initializeBindingMaps( const hkaAnimationBinding* binding, hkArray< hkInt16 >& srcBoneToTrackIndicesOut, hkArray< hkInt16 >& dstBoneToTrackIndicesOut, hkArray< hkInt16 >& dstTrackToBoneIndicesOut ) const
{
	srcBoneToTrackIndicesOut.clear();
	dstTrackToBoneIndicesOut.clear();
	dstBoneToTrackIndicesOut.clear();

	const hkaSkeleton* skeletonA = m_mapping.m_skeletonA;
	const hkaSkeleton* skeletonB = m_mapping.m_skeletonB;

	// Invert the track to bone map of the source animation
	srcBoneToTrackIndicesOut.setSize( skeletonA->m_bones.getSize(), -1 );
	for ( hkInt16 t = 0; t < binding->m_transformTrackToBoneIndices.getSize(); t++ )
	{
		srcBoneToTrackIndicesOut[ binding->m_transformTrackToBoneIndices[t] ] = t;
	}

	dstBoneToTrackIndicesOut.setSize( skeletonB->m_bones.getSize(), -1 );

	// Simple mappings
	for ( hkInt16 i = 0; i < m_mapping.m_simpleMappings.getSize(); i++ )
	{
		const hkaSkeletonMapperData::SimpleMapping& mapping = m_mapping.m_simpleMappings[i];
		if ( srcBoneToTrackIndicesOut[ mapping.m_boneA ] >= 0 )
		{
			const hkInt16 boneB = mapping.m_boneB;  // Q14: named copy before pushBack (const T& argument)
			dstTrackToBoneIndicesOut.pushBack( boneB );
		}
	}

	// Chain mappings
	for ( hkInt16 c = 0; c < m_mapping.m_chainMappings.getSize(); c++ )
	{
		hkArray< hkInt16 > chainA;
		hkArray< hkInt16 > chainB;

		if ( !hkaSkeletonUtils::getBoneChain( *skeletonA, m_mapping.m_chainMappings[c].m_startBoneA, m_mapping.m_chainMappings[c].m_endBoneA, chainA ) )
		{
			continue;
		}
		if ( !hkaSkeletonUtils::getBoneChain( *skeletonB, m_mapping.m_chainMappings[c].m_startBoneB, m_mapping.m_chainMappings[c].m_endBoneB, chainB ) )
		{
			continue;
		}

		bool complete = true;
		for ( int b = 0; b < chainA.getSize(); b++ )
		{
			if ( srcBoneToTrackIndicesOut[ chainA[b] ] < 0 )
			{
				complete = false;
				break;
			}
		}

		if ( !complete )
		{
			continue;
		}

		for ( int b = 0; b < chainB.getSize(); b++ )
		{
			const hkInt16 bone = chainB[b];  // Q14: named copy before pushBack (const T& argument)
			dstTrackToBoneIndicesOut.pushBack( bone );
		}
	}
	// Invert the track to bone map of the destination
	dstBoneToTrackIndicesOut.setSize( skeletonB->m_bones.getSize(), -1 );
	for ( hkInt16 t = 0; t < dstTrackToBoneIndicesOut.getSize(); t++ )
	{
		dstBoneToTrackIndicesOut[ dstTrackToBoneIndicesOut[t] ] = t;
	}
}
}   // namespace f4m_1418743d0

// @f4 0x141874af0
namespace f4m_141874af0 {
extern "C" {
    void FUN_1416ddfb0(int id, const char* msg, const char* file, int line);
    extern const char DAT_142dcc310[];
    extern const char DAT_142dcc340[];
}

struct hkaBone141874af0 {
    hkStringPtr m_name;
    hkUint8 m_lockTranslation;
};

struct hkaSkeleton141874af0 {
    hkUint8 m_hdr[0x28];
    hkArray<hkaBone141874af0> m_bones;
};

struct hkaSimpleMapping141874af0 {
    hkInt16 m_boneA;
    hkInt16 m_boneB;
    hkQsTransformf m_aFromBTransform;
};

struct hkaSkeletonMapperData141874af0 {
    const hkaSkeleton141874af0* m_skeletonA;
    const hkaSkeleton141874af0* m_skeletonB;
    hkUint8 m_mid[0x30];
    hkArray<hkaSimpleMapping141874af0> m_simpleMappings;
    hkUint8 m_tail[0x54];
    int m_mappingType;

    void checkMapping() const;
};

void hkaSkeletonMapperData141874af0::checkMapping() const {
    if (m_mappingType == 0) {
        for (int i = 0; i < m_simpleMappings.getSize(); ++i) {
            const hkaBone141874af0& boneA = m_skeletonA->m_bones[m_simpleMappings[i].m_boneA];
            const hkaBone141874af0& boneB = m_skeletonB->m_bones[m_simpleMappings[i].m_boneB];
            if (boneB.m_lockTranslation) {
                hkSimdFloat32 err = m_simpleMappings[i].m_aFromBTransform.m_translation.lengthSquared<3>();
                hkSimdFloat32 tol = hkSimdFloat32::fromFloat(1e-4f);
                if (err > tol) {
                    char buf[512];
                    hkErrStream os(buf, 512);
                    os << "Bones A:" << boneA.m_name << " and B:" << boneB.m_name << " are not fully aligned (error :" << err << DAT_142dcc310;
                    FUN_1416ddfb0(0xabbaefbf, buf, "Mapper\\hkaSkeletonMapper.cpp", 0x3a0);
                }
            }
        }
    }
    if (m_mappingType == 0) {
        for (int i = 0; i < m_skeletonB->m_bones.getSize(); ++i) {
            if (m_skeletonB->m_bones[i].m_lockTranslation) {
                return;
            }
        }
        char buf[512];
        hkErrStream os(buf, 512);
        os << DAT_142dcc340;
        FUN_1416ddfb0(0xabba77a5, buf, "Mapper\\hkaSkeletonMapper.cpp", 0x3b7);
    }
}
}   // namespace f4m_141874af0

// @f4 0x141874d00
namespace f4m_141874d00 {
// Havok 2014.1 hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray( int capacity )
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline hkBool wasReallocated() const
		{
			return m_localMemory != this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if( wasReallocated() != true )
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		T* m_localMemory;
		int m_initialCapacity;
};

// Havok 2014.1 hkaBone.h
class hkaBone
{
	public:
		hkStringPtr m_name;
		hkBool m_lockTranslation;
};

// Havok 2014.1 hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
	public:
		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
};

// Havok 2014.1 hkaSkeletonMapperData.h
class hkaSkeletonMapperData
{
	public:
		enum MappingType
		{
			HK_RAGDOLL_MAPPING = 0,
			HK_RETARGETING_MAPPING = 1
		};

		struct SimpleMapping
		{
			hkInt16 m_boneA;
			hkInt16 m_boneB;
			hkQsTransform m_aFromBTransform;
		};

		struct ChainMapping
		{
			hkInt16 m_startBoneA;
			hkInt16 m_endBoneA;
			hkInt16 m_startBoneB;
			hkInt16 m_endBoneB;
			hkQsTransform m_startAFromBTransform;
			hkQsTransform m_endAFromBTransform;
		};

		struct PartitionMappingRange
		{
			int m_startMappingIndex;
			int m_numMappings;
		};

		hkRefPtr<const hkaSkeleton> m_skeletonA;
		hkRefPtr<const hkaSkeleton> m_skeletonB;
		hkArray<hkInt16> m_partitionMap;
		hkArray<struct PartitionMappingRange> m_simpleMappingPartitionRanges;
		hkArray<struct PartitionMappingRange> m_chainMappingPartitionRanges;
		hkArray<struct SimpleMapping> m_simpleMappings;
		hkArray<struct ChainMapping> m_chainMappings;
		hkArray<hkInt16> m_unmappedBones;
		hkQsTransform m_extractedMotionMapping;
		hkBool m_keepUnmappedLocal;
		hkEnum< hkaSkeletonMapperData::MappingType, hkInt32 > m_mappingType;
};

// Havok 2014.1 hkaSkeletonMapper.h
class hkaSkeletonMapper : public hkReferencedObject
{
	public:
		static void __cdecl checkMappingLocalSpace(const hkaSkeletonMapperData& mapping);
		static bool __cdecl checkTransform( hkaSkeletonMapperData::MappingType type, const hkQsTransform& q );
};

// hkError::messageWarning (not in the shared map)
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 0x141874d00
void hkaSkeletonMapper::checkMappingLocalSpace(const hkaSkeletonMapperData& mapping)
{
	const int numBonesB = mapping.m_skeletonB->m_bones.getSize();
	hkLocalArray<int> mappedCount(numBonesB);
	mappedCount.setSizeUnchecked(numBonesB);
	for (int i = 0; i < numBonesB; i++)
	{
		mappedCount[i] = 0;
	}

	for (int i = 0; i < mapping.m_simpleMappings.getSize(); i++)
	{
		const hkaSkeletonMapperData::SimpleMapping& sm = mapping.m_simpleMappings[i];

		if (!checkTransform(mapping.m_mappingType, sm.m_aFromBTransform))
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Improper mapping transform found";
			FUN_1416ddfb0(0xabbabac1, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 981);
		}

		if (sm.m_boneA < 0 || sm.m_boneA >= mapping.m_skeletonA->m_bones.getSize())
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Invalid mapped bone found";
			FUN_1416ddfb0(0xabba3f01, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 986);
		}

		if (sm.m_boneB < 0 || sm.m_boneB >= mapping.m_skeletonB->m_bones.getSize())
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Invalid mapped bone found";
			FUN_1416ddfb0(0xabbaeab2, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 991);
		}

		mappedCount[sm.m_boneB]++;
		if (mappedCount[sm.m_boneB] > 1)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Improperly mapped bone found";
			FUN_1416ddfb0(0xabba819f, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 999);
		}
	}

	for (int i = 0; i < mapping.m_chainMappings.getSize(); i++)
	{
		const hkaSkeletonMapperData::ChainMapping& cm = mapping.m_chainMappings[i];

		if (!checkTransform(mapping.m_mappingType, cm.m_startAFromBTransform))
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Improper mapping transform found";
			FUN_1416ddfb0(0xabbabac1, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 1012);
		}

		if (!checkTransform(mapping.m_mappingType, cm.m_endAFromBTransform))
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Improper mapping transform found";
			FUN_1416ddfb0(0xabbabac1, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 1017);
		}

		if (cm.m_endBoneA <= cm.m_startBoneA)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Invalid chain found";
			FUN_1416ddfb0(0xabba819f, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 1022);
		}

		if (cm.m_endBoneB <= cm.m_startBoneB)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Invalid chain found";
			FUN_1416ddfb0(0xabba819f, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 1027);
		}

		if (cm.m_endBoneA < 0 || cm.m_endBoneA >= mapping.m_skeletonA->m_bones.getSize())
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Invalid bone found";
			FUN_1416ddfb0(0x17626ee1, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 1032);
		}

		if (cm.m_startBoneA < 0 || cm.m_startBoneA >= mapping.m_skeletonA->m_bones.getSize())
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Invalid bone found";
			FUN_1416ddfb0(0x6073fdc, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 1037);
		}

		if (cm.m_endBoneB < 0 || cm.m_endBoneB >= mapping.m_skeletonB->m_bones.getSize())
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Invalid bone found";
			FUN_1416ddfb0(0x19a18bfd, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 1042);
		}

		if (cm.m_startBoneB < 0 || cm.m_startBoneB >= mapping.m_skeletonB->m_bones.getSize())
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Invalid bone found";
			FUN_1416ddfb0(0xfb695b1, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 1047);
		}

		for (int b = cm.m_endBoneB; b >= cm.m_startBoneB; b = mapping.m_skeletonB->m_parentIndices[b])
		{
			mappedCount[b]++;
			if (mappedCount[b] > 1)
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Improperly mapped bone found. Bone \"" << mapping.m_skeletonB->m_bones[b].m_name << "\" has been mapped more than once.";
				FUN_1416ddfb0(0xabba819f, assertBuf, "Mapper\\hkaSkeletonMapper.cpp", 1059);
			}
		}
	}
}
}   // namespace f4m_141874d00
