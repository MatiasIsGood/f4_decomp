// src/f4staging/f4blk_141610000_d_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x14161d570
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14161d570 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float DAT_14382b4d0;

class NiTransform {
public:
    float rotate[12];
    NiPoint3 translate;
    float scale;
};
class BSFlattenedBoneRef {
public:
    void* object;
    const NiTransform& GetWorldTransform() const;
};
struct BSBoneLODSetting {
    float distanceSquared;
    unsigned short bones;
    bool footIK;
};
class NiAVObject {
public:
    char objectData[0x6c];
    float localScale;
    char worldRotation[0x30];
    NiPoint3 worldPosition;
    float worldScale;
    NiPoint3 boundCenter;
    float boundRadius;
};
struct GraphSkeleton {
    char skeletonData[0x30];
    unsigned boneCount;
};
struct GraphSetup {
    char setupData[0x20];
    GraphSkeleton* skeleton;
};
template <class T>
struct BoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned int i) const { return static_cast<T*>(data)[i]; }
};
class BShkbAnimationGraph {
    char characterData[0x240];
    GraphSetup* setup;
    char remainingCharacterData[0x58];
    BoneArray<BSFlattenedBoneRef> BoneMappingA;
    BoneArray<void*> NonTransControllerA;
    BoneArray<BSBoneLODSetting> BoneLODA;
    char eventAndProjectData[0xa0];
    NiAVObject* spSkeletonRoot;
public:
    unsigned short GetBoneLOD(const NiPoint3* apOptionalEyePosition, bool abVisible, bool& abFootIKEnabled, unsigned short ausMinBones);
};

// src: PC_PDB_2019 0x14161d570
unsigned short BShkbAnimationGraph::GetBoneLOD(const NiPoint3* apOptionalEyePosition, bool abVisible, bool& abFootIKEnabled, unsigned short ausMinBones) {
    unsigned totalMapped = BoneMappingA.size;
    unsigned totalAvailable = setup->skeleton->boneCount;
    abFootIKEnabled = false;
    unsigned short mapped = static_cast<unsigned short>(totalMapped);
    unsigned short available = static_cast<unsigned short>(totalAvailable);
    unsigned short minimum = ausMinBones < mapped ? ausMinBones : mapped;
    unsigned short count = minimum;
    NiAVObject* root = spSkeletonRoot;
    if (root && abVisible) {
        count = available < mapped ? available : mapped;
        abFootIKEnabled = true;
        if (apOptionalEyePosition) {
            float invScale = DAT_14382b4d0 / spSkeletonRoot->localScale;
            float invScaleSquared = invScale * invScale;
            NiPoint3 delta;
            delta.x = spSkeletonRoot->worldPosition.x - apOptionalEyePosition->x;
            delta.y = spSkeletonRoot->worldPosition.y - apOptionalEyePosition->y;
            delta.z = spSkeletonRoot->worldPosition.z - apOptionalEyePosition->z;
            float distance = invScaleSquared * (delta.y * delta.y + delta.x * delta.x);
            for (unsigned i = 0; i < BoneLODA.size; ++i) {
                const BSBoneLODSetting& setting = BoneLODA[i];
                if (!(distance > setting.distanceSquared)) break;
                count = setting.bones > minimum ? setting.bones : minimum;
                abFootIKEnabled = setting.footIK;
            }
        }
    } else if (!count && root && BoneMappingA.size > 0 && BoneMappingA[0].object) {
        NiPoint3 delta = BoneMappingA[0].GetWorldTransform().translate;
        delta.x -= root->boundCenter.x;
        delta.y -= root->boundCenter.y;
        delta.z -= root->boundCenter.z;
        if (delta.y * delta.y + delta.x * delta.x + delta.z * delta.z > root->boundRadius * root->boundRadius) count = 1;
    }
    return count;
}
}   // namespace f4m_14161d570
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
