// src/f4staging/f4blk_141620000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <float.h>
#include <math.h>
#include "BSTArray.h"

// @f4 0x141620ec0
namespace f4m_141620ec0 {
class NiPoint3 {
public:
    float x, y, z;
    float SquaredDistance(const NiPoint3 &rhs) const {
        float dx=x-rhs.x, dy=y-rhs.y, dz=z-rhs.z;
        return dx*dx + dy*dy + dz*dz;
    }
};
struct BSAnimationUpdateData {
    float fDeltaTime;
    const NiPoint3 *pOptionalEyePosition;
    void *pUpdateFunctor;
    unsigned short usMinUpdateBones;
    bool bForceUpdate, bCanInterpolate, bVisible, bEnableFootIK;
};
class hkbBehaviorGraph {
public:
    char graphState[0x1aa];
    bool m_isActive;
};
class NiAVObject {
public:
    char transforms[0xa0];
    NiPoint3 worldTranslate;
    float worldScale;
    NiPoint3 boundCenter;
    union { float boundRadius; unsigned boundRadiusBits; };
};
class hkbGeneratorOutput {
public:
    struct Tracks {
        int size, m_numTracks;
        char headers[0x30];
        float poseOnFraction;
        unsigned char poseFlags;
    } *m_tracks;
    bool HasPose() const {
        if (m_tracks->m_numTracks > 2 && !(m_tracks->poseFlags & 16))
            return m_tracks->poseOnFraction > 0;
        return false;
    }
};
class hkaSkeleton {
public:
    char beforeBoneCount[0x30];
    int numBones;
};
class hkbCharacterData {
public:
    char configuration[0x98];
    void *m_footIkDriverInfo;
};
class hkbCharacterSetup {
public:
    char mapperData[0x20];
    hkaSkeleton *m_animationSkeleton;
    char bindingData[0x18];
    hkbCharacterData *m_data;
};
class hkbRagdollDriver;
class hkbFootIkDriver;
class hkbCharacter {
public:
    char outputData[0x40];
    hkbRagdollDriver *m_ragdollDriver;
    void *m_ragdollInterface, *m_characterControllerDriver;
    hkbFootIkDriver *m_footIkDriver;
    char otherDrivers[0x18];
    hkbCharacterSetup *m_setup;
    char runtimeState[0x58];
};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbContext {
    void *contextState[12];
public:
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *) throw();
    ~hkbContext() throw();
};
class bhkWorld {
public:
    char listenerData[0x30];
    hkbPhysicsInterface *spBehaviorInterface;
};
class BShkbAnimationGraph;
class bhkIWorldStepListener;
extern bhkIWorldStepListener DAT_145b02d10;
extern float DAT_146542c28, DAT_14382b4e8, DAT_14382b500, DAT_14382b518, DAT_14382b530, DAT_14382b548;
extern bool DAT_14382b560;
extern float FUN_141705910(const hkbBehaviorGraph &) throw();
extern void FUN_141627e00(hkbGeneratorOutput &, unsigned, const hkaSkeleton &) throw();
extern void FUN_1416fde60(hkbRagdollDriver *, const hkbContext &, float) throw();
extern void FUN_14163c4f0(bhkIWorldStepListener *, BShkbAnimationGraph *) throw();
extern void FUN_141d72090(bhkWorld *, bhkIWorldStepListener &) throw();
extern void FUN_1417263e0(hkbFootIkDriver *, float) throw();
class BShkbAnimationGraph {
    struct RagdollDispatch {
        void *driverMethods[19];
        bool (*hasRagdoll)(BShkbAnimationGraph *);
    } *dispatch;
    char eventSources[0x1c0];
    hkbCharacter CharacterInstance;
    BSTArrayHeapAllocator boneMappingAllocator;
    BSTArrayBase BoneMappingA;
    char controllerAndLodData[0x350-0x2b4];
    float fInterpolationTimeOffsetA[2];
    char projectData[0x20];
    hkbBehaviorGraph *sphkbBehaviorGraph;
    unsigned __int64 uiHolderID;
    NiAVObject *spSkeletonRoot;
    hkbGeneratorOutput *pOutput, *pLastOutput;
    void *pSwapData;
    float fTimestep, fCurrentOutputWeight, fPreviousOutputWeight;
    bhkWorld *pPhysicsWorld;
    unsigned short usNumBones;
    bool bDirtyNonTransTargets, bIsInLoad, bIsInActivate, bUpdate, bGenerate, bUseBoneLOD, bControlsGamebryoAnimation, bFootIKEnabled;
    unsigned short GetBoneLOD(const NiPoint3 *, bool, bool &, unsigned short) throw();
    void UpdateHavokState(float) throw();
    void UpdateImpl(const BSAnimationUpdateData &);
};
// src: PC_PDB_2019 0x141620ec0
void BShkbAnimationGraph::UpdateImpl(const BSAnimationUpdateData &arUpdateData) {
    bFootIKEnabled = arUpdateData.bEnableFootIK;
    if (!CharacterInstance.m_setup || !CharacterInstance.m_setup->m_animationSkeleton ||
        !sphkbBehaviorGraph || !sphkbBehaviorGraph->m_isActive)
        return;
    float dt = arUpdateData.fDeltaTime;
    usNumBones = 0;
    bUpdate = bGenerate = true;
    bool blodBasedFootIKEnable = true;
    fInterpolationTimeOffsetA[0] -= dt;
    fInterpolationTimeOffsetA[1] -= dt;
    short older = fInterpolationTimeOffsetA[1] > fInterpolationTimeOffsetA[0];
    if (!arUpdateData.bForceUpdate && fInterpolationTimeOffsetA[older] >= 0 &&
        fInterpolationTimeOffsetA[older ^ 1] > -FLT_MAX) {
        bUpdate = false;
        usNumBones = GetBoneLOD(arUpdateData.pOptionalEyePosition, arUpdateData.bVisible, blodBasedFootIKEnable, arUpdateData.usMinUpdateBones);
        bGenerate = false;
    } else {
        std::swap(pLastOutput, pOutput);
        short newest = older;
        older ^= 1;
        bool interpolate = false;
        if (arUpdateData.pOptionalEyePosition && !arUpdateData.bForceUpdate && arUpdateData.bCanInterpolate &&
            !bControlsGamebryoAnimation && (!arUpdateData.bVisible || pLastOutput->HasPose())) {
            float distanceSq = FLT_MAX;
            if (spSkeletonRoot && arUpdateData.bVisible)
                distanceSq = spSkeletonRoot->worldTranslate.SquaredDistance(*arUpdateData.pOptionalEyePosition);
            if (spSkeletonRoot && spSkeletonRoot->boundRadiusBits != 0) {
                float scale = 80.0f / spSkeletonRoot->boundRadius;
                distanceSq *= scale * scale;
            }
            if (distanceSq > DAT_14382b518 * DAT_14382b518) {
                float interval = DAT_14382b500;
                if (distanceSq < DAT_14382b530 * DAT_14382b530)
                    interval = DAT_14382b4e8 + (sqrtf(distanceSq) - DAT_14382b518) / (DAT_14382b530 - DAT_14382b518) * (interval - DAT_14382b4e8);
                float eventTime = FUN_141705910(*sphkbBehaviorGraph);
                if (eventTime <= interval)
                    interval = eventTime - dt * 0.5f;
                float next = fInterpolationTimeOffsetA[newest] + interval;
                if (next > dt * (1.0f + DAT_14382b548)) {
                    fInterpolationTimeOffsetA[older] = next;
                    dt = interval;
                    interpolate = true;
                }
            }
        }
        if (!interpolate) {
            if (-fInterpolationTimeOffsetA[newest] < dt)
                dt = -fInterpolationTimeOffsetA[newest];
            if (dt < 0) {
                dt = 0;
            } else {
                fInterpolationTimeOffsetA[0] = 0;
                fInterpolationTimeOffsetA[1] = -FLT_MAX;
                if (pLastOutput)
                    FUN_141627e00(*pLastOutput, 0, *CharacterInstance.m_setup->m_animationSkeleton);
            }
        }
    }
    if (dispatch->hasRagdoll(this) && !bIsInLoad) {
        hkbContext context(&CharacterInstance, pPhysicsWorld->spBehaviorInterface, 0);
        FUN_1416fde60(CharacterInstance.m_ragdollDriver, context, DAT_146542c28);
        FUN_14163c4f0(&DAT_145b02d10, this);
        FUN_141d72090(pPhysicsWorld, DAT_145b02d10);
    }
    if (bGenerate && bUpdate) {
        unsigned short numBones;
        if (arUpdateData.bForceUpdate) {
            int bones = CharacterInstance.m_setup->m_animationSkeleton->numBones;
            int mappings = static_cast<int>(BoneMappingA.size);
            numBones = static_cast<unsigned short>(mappings < bones ? mappings : bones);
        } else {
            numBones = GetBoneLOD(arUpdateData.pOptionalEyePosition, arUpdateData.bVisible, blodBasedFootIKEnable, arUpdateData.usMinUpdateBones);
        }
        usNumBones = static_cast<unsigned short>(numBones);
        UpdateHavokState(dt);
    }
    fTimestep = arUpdateData.fDeltaTime;
    if (DAT_14382b560 && CharacterInstance.m_setup->m_data && CharacterInstance.m_setup->m_data->m_footIkDriverInfo &&
        CharacterInstance.m_footIkDriver && spSkeletonRoot) {
        FUN_1417263e0(CharacterInstance.m_footIkDriver, arUpdateData.fDeltaTime);
        bFootIKEnabled = arUpdateData.bEnableFootIK && blodBasedFootIKEnable;
    }
}
}   // namespace f4m_141620ec0
