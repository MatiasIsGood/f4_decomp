// src/f4staging/f4blk_1419a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a4b20
namespace f4m_1419a4b20 {
// Havok 2014.1 hkaBone.h
class hkaBone
{
	public:
		hkStringPtr m_name;
		hkBool m_lockTranslation;
};

// Havok 2014.1 hkaSkeleton.h, hkaSkeleton.inl
class hkLocalFrame;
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

		__forceinline hkInt16 getPartitionIndexFromName( const char* partitionName ) const
		{
			const int numPartitions = m_partitions.getSize();

			for ( hkInt16 i = 0; i < numPartitions; ++i )
			{
				if ( hkString::strCmp( partitionName, m_partitions[i].m_name ) == 0 )
				{
					return i;
				}
			}

			return -1;
		}

		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<class hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
		hkArray<struct LocalFrameOnBone> m_localFrames;
		hkArray<struct Partition> m_partitions;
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
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkInt16 m_boneA;
			hkInt16 m_boneB;
			hkQsTransform m_aFromBTransform;
		};

		struct ChainMapping
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkInt16 m_startBoneA;
			hkInt16 m_endBoneA;
			hkInt16 m_startBoneB;
			hkInt16 m_endBoneB;
			hkQsTransform m_startAFromBTransform;
			hkQsTransform m_endAFromBTransform;
		};

		struct PartitionMappingRange
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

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

// Havok 2014.1 hkaSkeletonUtils.h
typedef int (__cdecl* hkStringCompareFunc)(const char*, const char*);

// Havok 2014.1 hkaSkeletonMapperUtils.h
class hkaSkeletonMapperUtils
{
	public:
		struct UserChain
		{
			const char* m_start;
			const char* m_end;
		};

		struct UserMapping
		{
			const char* m_boneIn;
			const char* m_boneOut;
		};

		class ExtractedMotionParams
		{
			public:
				enum ExtractedMotionMode
				{
					HK_USE_BOUNDING_BOX_DIAGONAL = 0,
					HK_USE_BONE_LENGTHS = 1,
					HK_USE_FACTORS_DIRECTLY = 2
				};

				hkEnum< hkaSkeletonMapperUtils::ExtractedMotionParams::ExtractedMotionMode, hkInt32 > m_mode;
				hkInt32 m_extractedMotionBoneA;
				hkInt32 m_extractedMotionBoneB;
				hkReal m_extractedMotionFactorA;
				hkReal m_extractedMotionFactorB;
		};

		struct Params
		{
			const hkaSkeleton* m_skeletonA;
			const hkaSkeleton* m_skeletonB;
			hkStringCompareFunc m_compareNames;
			hkReal m_positionMatchTolerance;
			hkReal m_rotationMatchTolerance;
			hkArray<UserMapping> m_userPartitionMappingsAtoB;
			hkArray<UserChain> m_userChains;
			hkArray<UserMapping> m_userMappingsAtoB;
			hkArray<UserMapping> m_userMappingsBtoA;
			hkBool m_autodetectPartitionMap;
			hkBool m_autodetectSimple;
			hkBool m_autodetectChains;
			hkEnum< hkaSkeletonMapperData::MappingType, hkInt32 > m_mappingType;
			ExtractedMotionParams m_motionParams;
		};

		static bool __cdecl createPartitionMapping(const Params& params, hkaSkeletonMapperData& aToB, hkaSkeletonMapperData& bToA);
};

// hkError::messageWarning (not in the shared map)
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// hkSingleton<hkError>::s_instance (not in the shared map)
extern hkError* DAT_145b03130;

// src: PC_PDB_2019 0x1419a4b20
bool hkaSkeletonMapperUtils::createPartitionMapping(const Params& params, hkaSkeletonMapperData& aToB, hkaSkeletonMapperData& bToA)
{
	if ( params.m_mappingType == hkaSkeletonMapperData::HK_RETARGETING_MAPPING )
	{
		aToB.m_mappingType = hkaSkeletonMapperData::HK_RETARGETING_MAPPING;
		bToA.m_mappingType = params.m_mappingType;

		hkArray<hkInt16>& partitionMapAtoB = aToB.m_partitionMap;
		hkArray<hkInt16>& partitionMapBtoA = bToA.m_partitionMap;
		partitionMapAtoB.clear();
		partitionMapBtoA.clear();

		const hkaSkeleton* skelA = params.m_skeletonA;
		const hkaSkeleton* skelB = params.m_skeletonB;

		const int numPartitions = skelA->m_partitions.getSize();
		if ( numPartitions != skelB->m_partitions.getSize() )
		{
			return false;
		}

		partitionMapAtoB.setSize( numPartitions, -1 );
		partitionMapBtoA.setSize( numPartitions, -1 );

		const int numUserMappings = params.m_userPartitionMappingsAtoB.getSize();
		for ( int i = 0; i < numUserMappings; i++ )
		{
			const UserMapping& mapping = params.m_userPartitionMappingsAtoB[i];
			hkInt16 partitionA = skelA->getPartitionIndexFromName( mapping.m_boneIn );
			hkInt16 partitionB = skelB->getPartitionIndexFromName( mapping.m_boneOut );

			if ( partitionA != -1 && partitionB != -1 )
			{
				partitionMapAtoB[partitionA] = partitionB;
				partitionMapBtoA[partitionB] = partitionA;
			}
			else
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Couldn't find partition for mapping (" << mapping.m_boneIn << " - " << mapping.m_boneOut << ")";
				FUN_1416ddfb0(0xaa1c6bb4, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 228);
			}
		}

		if ( params.m_autodetectPartitionMap )
		{
			for ( hkInt16 partitionA = 0; partitionA < numPartitions; partitionA++ )
			{
				for ( hkInt16 partitionB = 0; partitionB < numPartitions; partitionB++ )
				{
					const char* nameA = skelA->m_partitions[partitionA].m_name;
					const char* nameB = skelB->m_partitions[partitionB].m_name;
					if ( hkString::strCmp( nameA, nameB ) == 0 &&
						 partitionMapAtoB[partitionA] == -1 && partitionMapBtoA[partitionB] == -1 )
					{
						partitionMapAtoB[partitionA] = partitionB;
						partitionMapBtoA[partitionB] = partitionA;
						break;
					}
				}
			}
		}

		bool ok = true;
		for ( int i = 0; i < numPartitions; i++ )
		{
			if ( partitionMapAtoB[i] == -1 )
			{
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Couldn't find partition for mapping: " << skelA->m_partitions[i].m_name.cString();
					FUN_1416ddfb0(0xab1c6ba4, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 261);
				}
				ok = false;
			}
			else if ( partitionMapBtoA[i] == -1 )
			{
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Couldn't find partition for mapping: " << skelB->m_partitions[i].m_name.cString();
					FUN_1416ddfb0(0xab6ba1c4, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 266);
				}
				ok = false;
			}
		}

		if ( ok )
		{
			hkaSkeletonMapperData::PartitionMappingRange range;
			range.m_startMappingIndex = -1;
			range.m_numMappings = 0;

			aToB.m_simpleMappingPartitionRanges.setSize( numPartitions, range );
			aToB.m_chainMappingPartitionRanges.setSize( numPartitions, range );
			bToA.m_simpleMappingPartitionRanges.setSize( numPartitions, range );
			bToA.m_chainMappingPartitionRanges.setSize( numPartitions, range );

			DAT_145b03130->sectionBegin( 0x54e4323e, "hkaSkeletonMapperUtils::createPartitionMapping" );
			for ( int i = 0; i < numPartitions; i++ )
			{
				char reportBuf[512];
				hkErrStream ostr(reportBuf, sizeof(reportBuf));
				ostr << "Creating partition map " << params.m_skeletonA->m_partitions[i].m_name << " - " << params.m_skeletonB->m_partitions[ partitionMapAtoB[i] ].m_name;
				hkError::messageReport(-1, reportBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 289);
			}
			DAT_145b03130->sectionEnd();
		}

		return ok;

	}

	return true;
}
}   // namespace f4m_1419a4b20
