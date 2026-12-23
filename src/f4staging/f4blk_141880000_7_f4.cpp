// src/f4staging/f4blk_141880000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141887060
namespace f4m_141887060 {
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_localCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->begin()) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_localCapacity);
    }

private:
    T* m_localMemory;
    int m_localCapacity;
};

class hkaSkeletonUtils
{
public:
    static void getLeaves(const hkaSkeleton& skeleton, hkArray<short>& leavesOut);
};

// src: PC_PDB_2019 0x141887060
void hkaSkeletonUtils::getLeaves(const hkaSkeleton& skeleton, hkArray<short>& leavesOut)
{
    hkLocalArray<hkBool> isParent(skeleton.m_bones.getSize());
    isParent.setSize(skeleton.m_bones.getSize(), false);

    for (int bone = 0; bone < skeleton.m_parentIndices.getSize(); ++bone) {
        const short parent = skeleton.m_parentIndices[bone];
        if (parent != -1) {
            isParent[parent] = true;
        }
    }
    for (short bone = 0; bone < skeleton.m_bones.getSize(); ++bone) {
        if (!isParent[bone]) {
            leavesOut.pushBack(bone);
        }
    }
}
}   // namespace f4m_141887060

// @f4 0x141887460
namespace f4m_141887460 {
struct hkaBone { hkStringPtr m_name; hkBool m_lockTranslation; };
struct hkaAnnotationTrack {
    hkStringPtr m_trackName;
    struct Annotation;
    hkArray<Annotation> m_annotations;
};
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    hkRefPtr<hkReferencedObject> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};
class hkaAnimationBinding : public hkReferencedObject {
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short> m_transformTrackToBoneIndices;
};
class hkaSkeletonUtils {
public:
    static hkResult bindByName(const hkaSkeleton&, const hkaAnimation&, int (*)(const char*, const char*), hkaAnimationBinding&);
};
extern int FUN_1416ddfb0(int, const char*, const char*, int);

// src: PC_PDB_2019 0x141887460
hkResult hkaSkeletonUtils::bindByName(const hkaSkeleton& skeleton, const hkaAnimation& anim,
    int (*compare)(const char*, const char*), hkaAnimationBinding& bindingOut) {
    if (!bindingOut.m_transformTrackToBoneIndices.getSize() ||
        bindingOut.m_transformTrackToBoneIndices.getSize() != anim.m_numberOfTransformTracks) {
        char assertBuf[512];
        { hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << "Binding is not initiialized";
          FUN_1416ddfb0(0x654e3435, assertBuf, "Rig\\hkaSkeletonUtils.cpp", 581); }
        return HK_FAILURE;
    }
    if (anim.m_annotationTracks.getSize() != anim.m_numberOfTransformTracks) {
        char assertBuf[512];
        { hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << "No track names present in animation";
          FUN_1416ddfb0(0x654e3437, assertBuf, "Rig\\hkaSkeletonUtils.cpp", 588); }
        return HK_FAILURE;
    }
    for (int i = 0; i < skeleton.m_bones.getSize(); ++i) {
        if (!skeleton.m_bones[i].m_name.cString()) {
            char assertBuf[512];
            { hkErrStream ostr(assertBuf, sizeof(assertBuf));
              ostr << "No bone name for bone " << i;
              FUN_1416ddfb0(0x654e3437, assertBuf, "Rig\\hkaSkeletonUtils.cpp", 598); }
            return HK_FAILURE;
        }
    }
    for (int t = 0; t < anim.m_numberOfTransformTracks; ++t) {
        const char* trackName = anim.m_annotationTracks[t].m_trackName.cString();
        bool found = false;
        for (short b = 0; b < skeleton.m_bones.getSize(); ++b) {
            if (compare(skeleton.m_bones[b].m_name.cString(), trackName) == 0) {
                bindingOut.m_transformTrackToBoneIndices[t] = b;
                found = true;
            }
        }
        if (!found) {
            char assertBuf[512];
            { hkErrStream ostr(assertBuf, sizeof(assertBuf));
              ostr << "No match for track " << trackName;
              FUN_1416ddfb0(0x654e3438, assertBuf, "Rig\\hkaSkeletonUtils.cpp", 620); }
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141887460

// @f4 0x1418877b0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418877b0 {
#define g_vectorfConstants DAT_143828450

extern const hkQuadFloat32 DAT_143828450[HK_QUADREAL_END];

class hkaSkeletonUtils
{
public:
    static void __cdecl calcAabb(unsigned int numBones, const hkQsTransformf* poseLocal, const hkInt16* parentIndices, const hkQsTransformf& worldFromModel, hkAabb& aabbOut);
    static void __cdecl transformLocalPoseToWorldPose(int numBones, const hkInt16* parentIndices, const hkQsTransformf& worldFromModel, const hkQsTransformf* __restrict poseLocal, hkQsTransformf* __restrict poseWorld);
};

// src: PC_PDB_2019 0x1418877b0
void __cdecl hkaSkeletonUtils::calcAabb(unsigned int numBones, const hkQsTransformf* poseLocal, const hkInt16* parentIndices, const hkQsTransformf& worldFromModel, hkAabb& aabbOut)
{
    aabbOut.setEmpty();

    hkArray<hkQsTransformf> poseWorld;
    poseWorld.setSize(numBones);

    hkaSkeletonUtils::transformLocalPoseToWorldPose(numBones, parentIndices, worldFromModel, poseLocal, poseWorld.begin());

    for (unsigned int i = 0; i < numBones; ++i)
    {
        aabbOut.includePoint(poseWorld[i].m_translation);
    }
}
}   // namespace f4m_1418877b0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141887fa0
namespace f4m_141887fa0 {
// hkBitField.h (Havok 2014.1)
struct hkBitFieldValue
{
	enum Initialized
	{
		ZERO = 0,
		ONE = 1
	};
};

template <class Storage>
struct hkBitFieldStorage
{
	__forceinline hkBitFieldStorage(int startBit, int numBits)
		: m_words((numBits + 31) >> 5)
		, m_numBits(numBits)
	{
		m_words.setSize((numBits + 31) >> 5);
	}

	Storage m_words;
	int m_numBits;
};

template <unsigned N>
struct hkBitFieldInplaceStorage : hkBitFieldStorage< hkInplaceArray<hkUint32, N> >
{
	__forceinline hkBitFieldInplaceStorage(int startBit, int numBits)
		: hkBitFieldStorage< hkInplaceArray<hkUint32, N> >(startBit, numBits)
	{}
};

template <class Storage>
class hkBitFieldBase
{
public:
	hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue);

	__forceinline void assignAll(int bitVal)
	{
		hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
	}

	Storage m_storage;
};

// hkBitField.inl (Havok 2014.1)
// src: PC_PDB_2019 0x141887fa0
template <>
hkBitFieldBase< hkBitFieldInplaceStorage<8> >::hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
	: m_storage(0, numBits)
{
	assignAll(initialValue);
}
}   // namespace f4m_141887fa0
