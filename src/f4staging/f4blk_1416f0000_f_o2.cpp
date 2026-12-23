// src/f4staging/f4blk_1416f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x1416ff3a0
namespace f4m_1416ff3a0 {
// src: PC_PDB_2019 0x1416ff3a0
// hkbRagdollDriver::postPhysics

extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkMemoryAllocator;
class hkQsTransformf;
class hkbContext;
class hkbCharacter;
class hkbRagdollInterface;
class hkbRagdollController;

class hkMemoryRouter
{
public:
    static void easyFree(hkMemoryAllocator& allocator, void* data);

    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;
};

inline hkMemoryRouter& getMemoryRouter()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkaSkeletonUtils
{
public:
    static void blendPoses(unsigned int numBones, const hkQsTransformf* __restrict poseA, const hkQsTransformf* poseB, float weight, hkQsTransformf* poseOut);
};

class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_POSE = 2,
        TRACK_RIGID_BODY_RAGDOLL_CONTROLS = 13,
        TRACK_POWERED_RAGDOLL_CONTROLS = 15
    };

    struct TrackHeader
    {
        int16_t m_capacity;
        int16_t m_numData;
        int16_t m_dataOffset;
        int16_t m_elementSizeBytes;
        float m_onFraction;
        int8_t m_flags;
        int8_t m_type;
    };

    struct TrackMasterHeader
    {
        int32_t m_numBytes;
        int32_t m_numTracks;
        int8_t m_unused[8];
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track && !(m_tracks->m_trackHeaders[track].m_flags & 0x10);
    }

    int getNumPoseLocal() const
    {
        return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    }

    hkQsTransformf* accessPoseLocal() const
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    bool isActive(int track, float& onFraction) const
    {
        bool active = false;
        if (isValid(track))
        {
            onFraction = m_tracks->m_trackHeaders[track].m_onFraction;
            active = onFraction > 0.0f;
        }
        return active;
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

struct hkbWorldFromModelModeData
{
    int16_t m_poseMatchingBone0;
    int16_t m_poseMatchingBone1;
    int16_t m_poseMatchingBone2;
    int8_t m_mode;
};

class hkbRagdollDriver
{
public:
    virtual ~hkbRagdollDriver();

    void postPhysics(const hkbContext& context, float timeRemainder, hkbGeneratorOutput& inOut);

protected:
    void saveRagdollPoseHiResLocal(const hkbContext& context, hkbGeneratorOutput& inOut);
    void discardRagdollPoseWS();
    void updateRagdollPoseWS(const hkbContext& context, float timestep);

private:
    void extractRagdollPoseInternal(const hkbContext& context, hkbGeneratorOutput& inOut, float rigidBodyOnFraction, float poweredOnFraction, bool computeWorldFromModel, bool useCharacterWorldFromModel, int poseMatchingBone0, int poseMatchingBone1, int poseMatchingBone2);

public:
    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    bool m_autoAddRemoveRagdollToWorld;
    bool m_useAsynchronousStepping;
    bool m_wroteTransformToCharacter;
    float m_lastWorldFromModel[12];
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    void* m_attachedRigidBodyMapElements;
    uint64_t m_attachedRigidBodyMapState;
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    bool m_firstGenerateAfterRagdollIsAddedToWorld;
    bool m_firstGenerateAfterRigidBodyControllerActive;
    bool m_firstGenerateAfterPoweredControllerActive;
    bool m_isEnabled;
    bool m_isPoweredControllerEnabled;
    bool m_isRigidBodyControllerEnabled;
    bool m_ragdollPoseWasUsed;
    bool m_allBonesKeyframed;
    bool m_lastDriveHadPoweredRagdoll;
};

void hkbRagdollDriver::postPhysics(const hkbContext& context, float timeRemainder, hkbGeneratorOutput& inOut)
{
    if (inOut.isValid(hkbGeneratorOutput::TRACK_POSE) && m_ragdollInterface && m_isEnabled)
    {
        if (!m_isRigidBodyControllerEnabled && !m_isPoweredControllerEnabled)
        {
            saveRagdollPoseHiResLocal(context, inOut);
            if (m_ragdollBlendOutTime > m_ragdollBlendOutTimeElapsed)
            {
                discardRagdollPoseWS();
                if (m_ragdollPoseHiResLocal)
                {
                    const float weight = m_ragdollBlendOutTimeElapsed / m_ragdollBlendOutTime;
                    const int numPoseLocal = inOut.isValid(hkbGeneratorOutput::TRACK_POSE) ? inOut.getNumPoseLocal() : 0;
                    hkaSkeletonUtils::blendPoses(numPoseLocal, m_ragdollPoseHiResLocal, inOut.accessPoseLocal(), weight, inOut.accessPoseLocal());
                }
            }
            m_lastFrameRigidBodyOnFraction = 0.0f;
            m_lastFramePoweredOnFraction = 0.0f;
        }
        else
        {
            hkQsTransformf* hiResPose = m_ragdollPoseHiResLocal;
            if (hiResPose)
            {
                hkMemoryRouter::easyFree(getMemoryRouter().heap(), hiResPose);
                m_ragdollPoseHiResLocal = 0;
            }
            updateRagdollPoseWS(context, timeRemainder);

            float rigidBodyOnFraction = 0.0f;
            float poweredOnFraction = 0.0f;
            float onFraction;
            if (inOut.isActive(hkbGeneratorOutput::TRACK_RIGID_BODY_RAGDOLL_CONTROLS, onFraction))
                rigidBodyOnFraction = onFraction;
            if (inOut.isActive(hkbGeneratorOutput::TRACK_POWERED_RAGDOLL_CONTROLS, onFraction))
                poweredOnFraction = onFraction;

            if (!m_ragdollPoseWasUsed && !m_allBonesKeyframed)
            {
                extractRagdollPoseInternal(context, inOut, rigidBodyOnFraction, poweredOnFraction, true,
                    m_worldFromModelModeDataInternal.m_mode == 2, -1, -1, -1);
            }
            m_lastFrameRigidBodyOnFraction = rigidBodyOnFraction;
            m_lastFramePoweredOnFraction = poweredOnFraction;
        }
    }
}
}   // namespace f4m_1416ff3a0

// @f4 0x1416ff5a0
namespace f4m_1416ff5a0 {
class hkbRagdollInterface;
class hkbRagdollController;
class hkbCharacter;

struct hkbWorldFromModelModeData
{
    short m_poseMatchingBone0;
    short m_poseMatchingBone1;
    short m_poseMatchingBone2;
    char m_mode;
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    void reset();
    void setRagdollInterface(hkbRagdollInterface* ragdollInterface);

protected:
    void discardRagdollPoseWS();

    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    char m_attachedRigidBodyToIndexMap[16];
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
    hkBool m_firstGenerateAfterRigidBodyControllerActive;
    hkBool m_firstGenerateAfterPoweredControllerActive;
    hkBool m_isEnabled;
    hkBool m_isPoweredControllerEnabled;
    hkBool m_isRigidBodyControllerEnabled;
    hkBool m_ragdollPoseWasUsed;
    hkBool m_allBonesKeyframed;
    hkBool m_lastDriveHadPoweredRagdoll;
};

extern hkFloat32 DAT_1438314c0[];

// src: PC_PDB_2019 0x1416ff5a0
void hkbRagdollDriver::reset()
{
    setRagdollInterface(m_ragdollInterface);

    if (m_lastPoseLocal != 0)
    {
        hkDeallocateChunk(m_lastPoseLocal, m_lastNumPoseLocal, HK_MEMORY_CLASS_BEHAVIOR);
        m_lastPoseLocal = 0;
        m_lastNumPoseLocal = 0;
    }

    discardRagdollPoseWS();

    if (m_ragdollPoseHiResLocal != 0)
    {
        hkDeallocate(m_ragdollPoseHiResLocal);
        m_ragdollPoseHiResLocal = 0;
    }

    m_timeRigidBodyControllerActive = 0.0f;
    m_ragdollBlendOutTimeElapsed = m_ragdollBlendOutTime;
    union { const hkFloat32* r; const hkQsTransformf* q; } identity;
    identity.r = DAT_1438314c0;
    m_lastWorldFromModel = *identity.q;
    m_lastFrameRigidBodyOnFraction = 0.0f;
    m_lastFramePoweredOnFraction = 0.0f;
    m_firstGenerateAfterRagdollIsAddedToWorld = true;
    m_isPoweredControllerEnabled = false;
    m_ragdollPoseWasUsed = false;
}
}   // namespace f4m_1416ff5a0

// @f4 0x1416ff6a0
namespace f4m_1416ff6a0 {
// hkbRagdollDriver::addAttachedRigidBody
// src: PC_PDB_2019 0x1416ff6a0

class hkaSkeleton {
public:
    char pad00[0x28];          // 00
    hkArray<void*> m_bones;    // 28
};

class hkbRagdollInterface {
public:
    virtual ~hkbRagdollInterface();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;
    virtual void unk40();
    virtual void unk48();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
    void addAttachedRigidBody(hkReferencedObject* rb);

    char pad10[0x48];                                              // 10
    hkPointerMap<hkReferencedObject*, int> m_attachedRigidBodies;  // 58
    char pad68[0x08];                                              // 68
    hkbRagdollInterface* m_ragdollInterface;                       // 70
};

void hkbRagdollDriver::addAttachedRigidBody(hkReferencedObject* rb)
{
    hkbRagdollInterface* ragdoll = m_ragdollInterface;
    if (ragdoll != 0) {
        int boneIndex = -1;
        if (rb != 0) {
            for (int i = 0; i < hkInt16(ragdoll->getSkeleton()->m_bones.getSize()); ++i) {
                if (rb == ragdoll->getRigidBodyOfBone(i)) {
                    boneIndex = i;
                    break;
                }
            }
        }
        if (boneIndex != -1) {
            m_attachedRigidBodies.insert(rb, 1);
        }
    }
}
}   // namespace f4m_1416ff6a0

// @f4 0x1416ff740
namespace f4m_1416ff740 {
struct Object;
struct Local8;

struct Member58_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x58];
	Member58_Object k58;
	unsigned __int64 u70;
};

struct Local8
{
	char pad00[0x8];
};

void FUN_1416dcbc0(void*, void*, unsigned __int64);

void FUN_1416ff740(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	if (apThis->u70)
	{
	FUN_1416dcbc0(&apThis->k58, &kLocal8, auiArg1);
	}
}
}   // namespace f4m_1416ff740

// @f4 0x1416ff7a0
namespace f4m_1416ff7a0 {
extern "C" {
  extern float DAT_145b04740;
  extern float DAT_14382e03c;
  void FUN_1416550a0(void* dst, const void* src, uint32_t n);
  void FUN_141889b20(float scale, void* arr, uint32_t n);
}

// FUN_1416ff7a0: copy an array of stride-48 records, then scale them by a factor.
void FUN_1416ff7a0(bool cond, uint32_t count, void* src, void* dst, float factor)
{
    if (!dst) return;
    if (!src) return;
    float scale = cond ? DAT_145b04740 : DAT_14382e03c;
    FUN_1416550a0(dst, src, count * 48);
    scale *= factor;
    FUN_141889b20(scale, dst, count);
}
}   // namespace f4m_1416ff7a0

// @f4 0x1416ff820
namespace f4m_1416ff820 {
extern const float DAT_145b04740;
extern const float DAT_14382e03c;

void FUN_1416ff820(uint8_t enabled, __m128* source, __m128* destination)
{
    float scale = enabled != 0 ? DAT_145b04740 : DAT_14382e03c;
    destination[0] = source[0];
    destination[1] = source[1];
    __m128 third = source[2];
    __m128 scaled = _mm_mul_ps(_mm_set1_ps(scale), destination[0]);
    destination[2] = third;
    destination[0] = scaled;
}
}   // namespace f4m_1416ff820

// @f4 0x1416ff870
namespace f4m_1416ff870 {
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<char *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
  enum ConstraintSource { NO_CONSTRAINTS, REFERENCE_POSE, CURRENT_POSE };
  void mapPose(const hkQsTransformf *poseAModelSpace, const hkQsTransformf *originalPoseBLocalSpace,
               hkQsTransformf *poseBModelSpace, ConstraintSource source) const;
  hkaSkeleton *m_skeletonA;
  hkaSkeleton *m_skeletonB;
};

class hkaSkeletonUtils {
public:
  static void transformLocalPoseToModelPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseLocal,
                                            hkQsTransformf *__restrict poseModelOut);
  static void transformModelPoseToLocalPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseModel,
                                            hkQsTransformf *__restrict poseLocalOut);
};

class hkbCharacterSetup {
public:
  char m_pad[0x30];
  hkaSkeletonMapper *m_animationToRagdollSkeletonMapper;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
  void mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *highResPoseLocal, int numBonesHighResPose,
                                            hkQsTransformf *lowResPoseLocal, int numBonesLowResPose) const;

protected:
  char m_pad[0x58];
  hkbCharacter *m_character;
};

// src: PC_PDB_2019 0x1416ff870
void hkbRagdollDriver::mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *highResPoseLocal,
                                                            int numBonesHighResPose,
                                                            hkQsTransformf *lowResPoseLocal,
                                                            int numBonesLowResPose) const {
  const hkaSkeletonMapper *mapper = m_character->m_setup->m_animationToRagdollSkeletonMapper;
  const hkaSkeleton *highSkeleton = mapper->m_skeletonA;
  const hkaSkeleton *lowSkeleton = mapper->m_skeletonB;
  const int numLow = lowSkeleton->m_bones.getSize();
  const int numHigh = highSkeleton->m_bones.getSize();

  hkQsTransformf *highResPoseModel = hkAllocateStack<hkQsTransformf>(numHigh);
  hkQsTransformf *lowResPoseModel = hkAllocateStack<hkQsTransformf>(numLow);

  hkaSkeletonUtils::transformLocalPoseToModelPose(numHigh, highSkeleton->m_parentIndices.begin(), highResPoseLocal,
                                                  highResPoseModel);
  hkaSkeletonUtils::transformLocalPoseToModelPose(numLow, lowSkeleton->m_parentIndices.begin(),
                                                  lowSkeleton->m_referencePose.begin(), lowResPoseModel);
  mapper->mapPose(highResPoseModel, lowSkeleton->m_referencePose.begin(), lowResPoseModel,
                  hkaSkeletonMapper::CURRENT_POSE);
  hkaSkeletonUtils::transformModelPoseToLocalPose(numLow, lowSkeleton->m_parentIndices.begin(), lowResPoseModel,
                                                  lowResPoseLocal);

  hkDeallocateStack(lowResPoseModel, numLow);
  hkDeallocateStack(highResPoseModel, numHigh);
}
}   // namespace f4m_1416ff870

// @f4 0x1416ffa30
namespace f4m_1416ffa30 {
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<char *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
  enum ConstraintSource { NO_CONSTRAINTS, REFERENCE_POSE, CURRENT_POSE };
  void mapPose(const hkQsTransformf *poseAModelSpace, const hkQsTransformf *originalPoseBLocalSpace,
               hkQsTransformf *poseBModelSpace, ConstraintSource source) const;
  hkaSkeleton *m_skeletonA;
  hkaSkeleton *m_skeletonB;
};

class hkaSkeletonUtils {
public:
  static void transformLocalPoseToModelPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseLocal,
                                            hkQsTransformf *__restrict poseModelOut);
  static void transformModelPoseToWorldPose(int numTransforms, const hkQsTransformf &worldFromModel,
                                            const hkQsTransformf *__restrict poseModel,
                                            hkQsTransformf *__restrict poseWorldOut);
  static void transformModelPoseToLocalPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseModel,
                                            hkQsTransformf *__restrict poseLocalOut);
};

class hkbCharacterSetup {
public:
  char m_pad[0x30];
  hkaSkeletonMapper *m_animationToRagdollSkeletonMapper;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
  void mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *highResPoseLocal, int numBonesHighResPose,
                                            hkQsTransformf *lowResPoseLocal, int numBonesLowResPose) const;
  void mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf *highResPoseLocal,
                                            const hkQsTransformf &worldFromModel,
                                            hkQsTransformf *lowResPoseWorld) const;

protected:
  char m_pad[0x58];
  hkbCharacter *m_character;
};

// src: PC_PDB_2019 0x1416ffa30
void hkbRagdollDriver::mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf *highResPoseLocal,
                                                            const hkQsTransformf &worldFromModel,
                                                            hkQsTransformf *lowResPoseWorld) const {
  const hkaSkeletonMapper *mapper = m_character->m_setup->m_animationToRagdollSkeletonMapper;
  const hkaSkeleton *highSkeleton = mapper->m_skeletonA;
  const hkaSkeleton *lowSkeleton = mapper->m_skeletonB;
  const int numLow = lowSkeleton->m_bones.getSize();
  const int numHigh = highSkeleton->m_bones.getSize();

  hkQsTransformf *highResPoseModel = hkAllocateStack<hkQsTransformf>(numHigh);
  hkQsTransformf *lowResPoseModel = hkAllocateStack<hkQsTransformf>(numLow);

  hkaSkeletonUtils::transformLocalPoseToModelPose(numHigh, highSkeleton->m_parentIndices.begin(), highResPoseLocal,
                                                  highResPoseModel);
  hkaSkeletonUtils::transformLocalPoseToModelPose(numLow, lowSkeleton->m_parentIndices.begin(),
                                                  lowSkeleton->m_referencePose.begin(), lowResPoseModel);
  mapper->mapPose(highResPoseModel, lowSkeleton->m_referencePose.begin(), lowResPoseModel,
                  hkaSkeletonMapper::CURRENT_POSE);
  hkaSkeletonUtils::transformModelPoseToWorldPose(numLow, worldFromModel, lowResPoseModel, lowResPoseWorld);

  hkDeallocateStack(lowResPoseModel, numLow);
  hkDeallocateStack(highResPoseModel, numHigh);
}
}   // namespace f4m_1416ffa30
