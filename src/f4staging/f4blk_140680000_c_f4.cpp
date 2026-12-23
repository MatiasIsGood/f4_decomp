// src/f4staging/f4blk_140680000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <limits.h>

// @f4 0x14068c3d0
namespace f4m_14068c3d0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* entry;
};

class NiNode;
class TESRace;

class NiAVObject
{
public:
    struct VTable
    {
        void (*refObjectAndRTTISlots[4])();
        NiNode* (*IsNode)(NiAVObject*);
    };

    const VTable* vtable;
};

class NiNode : public NiAVObject
{};

class TESObjectREFR
{
public:
    struct VTable
    {
        void (*formAndReferenceSlots[140])();
        NiAVObject* (*Get3D)(const TESObjectREFR*);
        void (*referenceSlots[4])();
        TESRace* (*GetRace)(const TESObjectREFR*);
    };

    const VTable* vtable;
};

namespace BGSCharacterMorph
{
struct TransformMinMax;

struct BoneTransformMap
{
    struct Entry
    {
        BSFixedString name;
        TransformMinMax* transform;
        Entry* next;
    };

    unsigned int hashState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    const void* allocatorState;
    Entry* entries;
};

class FacialBoneRegion
{
public:
    unsigned char regionProperties[0x48];
    BoneTransformMap boneTransforms;
};
}

class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int regionID) const;
};

namespace BSFaceGenUtils
{
namespace
{
const unsigned int MaxTintBones = 128;

struct ClearBoneTint
{};

struct FindTintBones
{
    FindTintBones(BSFixedString (&boneNames)[MaxTintBones], unsigned int& boneCount, NiNode*& sceneRoot)
        : names(boneNames), count(boneCount), root(sceneRoot)
    {}

    BSFixedString (&names)[MaxTintBones];
    unsigned int& count;
    NiNode*& root;
};

struct ApplyBoneTint
{
    ApplyBoneTint(unsigned int& boneCount, BSFixedString (&boneNames)[MaxTintBones])
        : count(boneCount), names(boneNames)
    {}

    unsigned int& count;
    BSFixedString (&names)[MaxTintBones];
};
}

void FUN_1406923d0(NiAVObject* object, const ClearBoneTint& tint);
void FUN_140691e60(const BGSCharacterMorph::BoneTransformMap& bones, const FindTintBones& tint);
void FUN_1406924b0(NiAVObject* object, const ApplyBoneTint& tint);

// src: PC_PDB_2019 0x14068c3d0
void AddBoneTint(TESObjectREFR* reference, int regionID)
{
    NiAVObject* object = reference->vtable->Get3D(reference);
    NiNode* root = object->vtable->IsNode(object);
    FUN_1406923d0(root, ClearBoneTint());

    if (regionID != INT_MAX)
    {
        unsigned int count = 0;
        BSFixedString names[MaxTintBones];
        const TESRace* race = reference->vtable->GetRace(reference);
        if (race)
        {
            const BGSCharacterMorph::FacialBoneRegion* region = race->GetFacialBoneRegion(static_cast<unsigned int>(regionID));
            if (region)
            {
                FUN_140691e60(region->boneTransforms, FindTintBones(names, count, root));
                FUN_1406924b0(root, ApplyBoneTint(count, names));
            }
        }
    }
}
}
}   // namespace f4m_14068c3d0
