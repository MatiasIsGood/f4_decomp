// src/f4staging/f4blk_141980000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14198a010
namespace f4m_14198a010 {
void FUN_14198a010(int64_t argument1,int argument2)
{
  short value1;
  short value2;
  int64_t value3;
  int64_t value4;
  int value5;
  int value6;

  value6 = 0;
  value4 = 0;
  if (0 < argument2) {
    do {
      value1 = *(short *)(argument1 + value4 * 2);
      value5 = value6;
      for (value3 = value4;
          (0 < value5 && (value2 = *(short *)(argument1 + -2 + value3 * 2), value1 < value2));
          value3 = value3 + -1) {
        value5 = value5 + -1;
        *(short *)(argument1 + value3 * 2) = value2;
      }
      value6 = value6 + 1;
      value4 = value4 + 1;
      *(short *)(argument1 + value3 * 2) = value1;
    } while (value6 < argument2);
  }
  return;
}
}   // namespace f4m_14198a010

// @f4 0x14198a080
namespace f4m_14198a080 {
void FUN_14198a080(int64_t argument1,int argument2)
{
  short value1;
  short value2;
  int64_t value3;
  int64_t value4;
  int value5;
  int value6;

  value6 = 0;
  value4 = 0;
  if (0 < argument2) {
    do {
      value1 = *(short *)(argument1 + value4 * 2);
      value5 = value6;
      for (value3 = value4;
          (0 < value5 && (value2 = *(short *)(argument1 + -2 + value3 * 2), value1 < value2));
          value3 = value3 + -1) {
        value5 = value5 + -1;
        *(short *)(argument1 + value3 * 2) = value2;
      }
      value6 = value6 + 1;
      value4 = value4 + 1;
      *(short *)(argument1 + value3 * 2) = value1;
    } while (value6 < argument2);
  }
  return;
}
}   // namespace f4m_14198a080

// @f4 0x14198a350
namespace f4m_14198a350 {
typedef int16_t hkInt16;

namespace hkString
{
    int strCmp(const char* string1, const char* string2);
}

class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~uintptr_t(OWNED_FLAG));
    }

    operator const char*() const { return cString(); }

    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

struct hkaBone;
struct hkQsTransformf;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;

    struct Partition
    {
        hkStringPtr m_name;
        hkInt16     m_startBoneIndex;
        hkInt16     m_numBones;
    };

    hkInt16 getPartitionIndexFromName(const char* partitionName) const;

    hkStringPtr                                         m_name;
    hkArray<hkInt16, hkContainerHeapAllocator>          m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator>          m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator>   m_referencePose;
    hkArray<float, hkContainerHeapAllocator>            m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator>      m_floatSlots;
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator>        m_partitions;
};

// src: PC_PDB_2019 0x14198a350
hkInt16 hkaSkeleton::getPartitionIndexFromName(const char* partitionName) const
{
    const int numPartitions = m_partitions.getSize();
    for (hkInt16 i = 0; i < numPartitions; i++)
    {
        if (hkString::strCmp(partitionName, m_partitions[i].m_name) == 0)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace f4m_14198a350

// @f4 0x14198a4c0
namespace f4m_14198a4c0 {
// Havok 2014.1 hkaAdditiveAnimationUtility.h
class hkaAdditiveAnimationUtility
{
	public:
		struct Input
		{
			int m_numberOfTransformTracks;
			int m_numberOfPoses;
			const hkQsTransform* m_baseData;
			const hkQsTransform* m_originalData;
		};

		static void __cdecl createAdditiveFromPose( const Input& input, hkQsTransform* deltaOut );
		static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: PC_PDB_2019 0x14198a4c0
void hkaAdditiveAnimationUtility::createAdditiveFromPose( const Input& input, hkQsTransform* deltaOut )
{
	for ( int p = input.m_numberOfPoses - 1; p >= 0; p-- )
	{
		for ( int t = 0; t < input.m_numberOfTransformTracks; ++t )
		{
			computeDefaultAdditiveTransform( input.m_originalData[p * input.m_numberOfTransformTracks + t], input.m_baseData[t], deltaOut[p * input.m_numberOfTransformTracks + t] );
		}
	}
}
}   // namespace f4m_14198a4c0

// @f4 0x14198a550
namespace f4m_14198a550 {
// Havok 2014.1 hkaAdditiveAnimationUtility.h
class hkaAdditiveAnimationUtility
{
	public:
		struct Input
		{
			int m_numberOfTransformTracks;
			int m_numberOfPoses;
			const hkQsTransform* m_baseData;
			const hkQsTransform* m_originalData;
		};

		static void __cdecl createAdditiveFromAnimation( const Input& input, hkQsTransform* deltaOut );
		static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: PC_PDB_2019 0x14198a550
void hkaAdditiveAnimationUtility::createAdditiveFromAnimation( const Input& input, hkQsTransform* deltaOut )
{
	for ( int p = input.m_numberOfPoses - 1; p >= 0; p-- )
	{
		for ( int t = 0; t < input.m_numberOfTransformTracks; ++t )
		{
			computeDefaultAdditiveTransform( input.m_originalData[p * input.m_numberOfTransformTracks + t], input.m_baseData[p * input.m_numberOfTransformTracks + t], deltaOut[p * input.m_numberOfTransformTracks + t] );
		}
	}
}
}   // namespace f4m_14198a550

// @f4 0x14198a5d0
namespace f4m_14198a5d0 {
// Havok 2014.1 hkaAdditiveAnimationUtility.h
class hkaAdditiveAnimationUtility
{
	public:
		struct ReferencePoseInput
		{
			int m_numberOfTransformTracks;
			int m_numberOfPoses;
			const hkQsTransform* m_originalData;
			hkQsTransform* m_referencePose;
			int m_numReferencePose;
			hkInt16* m_transformTrackToBoneIndices;
			hkInt32 m_numTransformTrackToBoneIndices;
		};

		static void __cdecl createAdditiveFromReferencePose( const ReferencePoseInput& input, hkQsTransform* deltaOut );
		static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: PC_PDB_2019 0x14198a5d0
void hkaAdditiveAnimationUtility::createAdditiveFromReferencePose( const ReferencePoseInput& input, hkQsTransform* deltaOut )
{
	hkBool identityMapping = false;
	if ( input.m_transformTrackToBoneIndices == 0 )
	{
		identityMapping = true;
	}

	for ( int p = input.m_numberOfPoses - 1; p >= 0; p-- )
	{
		for ( int t = 0; t < input.m_numberOfTransformTracks; t++ )
		{
			const hkQsTransform& orig = input.m_originalData[p * input.m_numberOfTransformTracks + t];
			hkQsTransform& out = deltaOut[p * input.m_numberOfTransformTracks + t];
			const hkInt16 bone = identityMapping ? hkInt16( t ) : input.m_transformTrackToBoneIndices[t];
			computeDefaultAdditiveTransform( orig, input.m_referencePose[bone], out );
		}
	}
}
}   // namespace f4m_14198a5d0

// @f4 0x14198adb0
#pragma push_macro("g_vectorfConstants")
namespace f4m_14198adb0 {
#define g_vectorfConstants DAT_143828450

class hkLocalFrame {
public:
    void getTransformToRoot(hkTransformf &transform) const;
};
class hkbSpatialQueryInterface {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void lock();
    virtual void unlock();
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8();
    virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13();
    virtual void getRigidBodyTransformImpl(void *rigidBody, hkQsTransformf &transformOut) const;
    virtual void getRigidBodyFutureTransformImpl(void *rigidBody, hkReal timestep, hkQsTransformf &futureTransformOut) const;
};
class hkaSkeleton;
class hkbGeneratorOutput {
public:
    struct Tracks {
        int header[5];
        short worldFromModelOffset;
    } *m_tracks;
    const hkQsTransformf& worldFromModel() const {
        return *reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(m_tracks) + m_tracks->worldFromModelOffset);
    }
};
struct hkbCharacterSetup {
    hkReferencedObject base;
    hkArray<void*> m_retargetingSkeletonMappers;
    const hkaSkeleton* m_animationSkeleton;
};
class hkbCharacter {
public:
    char characterState[48];
    hkbGeneratorOutput* m_generatorOutput;
    void* m_drivers[8];
    hkbCharacterSetup* m_setup;
};
class hkbLodUtils {
public:
    static void transformLocalBoneToModelBone(int, const hkbGeneratorOutput&, const hkaSkeleton*, hkQsTransformf&);
};
typedef hkPointerMap<hkbCharacter*,hkbGeneratorOutput*,hkContainerHeapAllocator> CharacterOutputs;
class hkbHandle : public hkReferencedObject {
public:
    const hkLocalFrame* m_frame;
    void* m_rigidBody;
    hkbCharacter* m_character;
    short m_animationBoneIndex;
    void getWorldFromHandleTransform(hkbPhysicsInterface*, hkTransformf&, const CharacterOutputs*) const;
};

// src: PC_PDB_2019 0x14198adb0
void hkbHandle::getWorldFromHandleTransform(hkbPhysicsInterface* physicsInterface, hkTransformf& worldFromHandle, const CharacterOutputs* characterOutputs) const {
    if (!m_rigidBody && !m_character) {
        worldFromHandle.setIdentity();
        return;
    }
    hkTransformf localFromFrame;
    if (!m_frame) localFromFrame.setIdentity();
    else m_frame->getTransformToRoot(localFromFrame);
    if (m_rigidBody) {
        if (!physicsInterface) {
            worldFromHandle.setIdentity();
            return;
        }
        hkQsTransformf transform;
        physicsInterface->lock();
        physicsInterface->getRigidBodyTransformImpl(m_rigidBody, transform);
        worldFromHandle.setMul(transform, localFromFrame);
        physicsInterface->unlock();
    } else {
        hkQsTransformf modelFromLocalQs;
        hkbGeneratorOutput* output;
        const hkQsTransformf* transform;
        if (m_animationBoneIndex == -1) {
            modelFromLocalQs.setIdentity();
            output = m_character->m_generatorOutput;
            transform = &output->worldFromModel();
        } else {
            const hkaSkeleton* skeleton = m_character->m_setup->m_animationSkeleton;
            output = m_character->m_generatorOutput;
            if (characterOutputs) output = characterOutputs->getWithDefault(m_character, output);
            hkbLodUtils::transformLocalBoneToModelBone(m_animationBoneIndex, *output, skeleton, modelFromLocalQs);
            transform = &output->worldFromModel();
        }
        hkQsTransformf worldFromLocalQs;
        worldFromLocalQs.setMul(*transform,modelFromLocalQs);
        hkTransformf worldFromLocal;
        worldFromLocal.setTranslation(worldFromLocalQs.m_translation);
        worldFromLocal.setRotation(worldFromLocalQs.m_rotation);
        worldFromHandle.setMul(worldFromLocal, localFromFrame);
    }
}
}   // namespace f4m_14198adb0
#pragma pop_macro("g_vectorfConstants")
