// src/f4staging/f4blk_141620000_8_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

// @f4 0x141628a00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141628a00 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class ScrapHeap;
extern void FUN_141b14580(ScrapHeap *self, void *apMem);
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
extern bool FUN_14162c790(void *self, void *apTable, unsigned auiHashValue, const short &aKey, const short &aValue,
                          void *arPreviousValueHandler);
extern void FUN_141643870(void *self);
// The folded no-op visitor gets the two short fields of each occupied entry by reference.
extern void FUN_141642860(const short &key, const short &value);

static __forceinline unsigned HashOf(short key) {
    unsigned hash;
    FUN_141b107a0(hash, (unsigned short)key, 0);
    return hash;
}
struct ScrapTable_1416308a0 {
    struct Entry {
        short key, value;
        Entry *next;
    };
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    ScrapHeap *heap;
    Entry *entries;

    // The constructor receives the table subobject following the map header.
    explicit ScrapTable_1416308a0(unsigned count);
    __forceinline ~ScrapTable_1416308a0() {
        if (entries) {
            Entry *entry = entries;
            for (unsigned left = capacity; left; ++entry) {
                --left;
                if (entry->next) {
                    FUN_141642860(entry->key, entry->value);
                    entry->next = 0;
                }
            }
            FUN_141b14580(heap, entries);
        }
    }
    __forceinline void SetAt(const short &key, const short &value) {
        unsigned hash = HashOf(key);
        struct NoOpPreviousValueFunctor {
        } handler;
        while (!FUN_14162c790(this, entries, hash, key, value, &handler))
            FUN_141643870(this);
    }
    __forceinline void Remap(short &bone) const {
        unsigned hash = HashOf(bone);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                Entry *end = sentinel;
                do {
                    if (entry->key == bone) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        bool ok = found != 0;
        Entry *result = 0;
        if (ok)
            result = found;
        if (ok)
            bone = result->value;
    }
};

template <class K, class V> class BSTScrapHashMap {
  public:
    void *allocator;
    ScrapTable_1416308a0 table;
    explicit BSTScrapHashMap(unsigned count) : table(count) {}
};

class hkbnpRagdollSkeletonRemapData : public hkReferencedObject {
  public:
    char RagdollSkeletonRemapper[48];
    explicit hkbnpRagdollSkeletonRemapData(const BSTScrapHashMap<short, short> &remap);
};
class hkbnpRagdollScaledSkeleton : public hkReferencedObject {
  public:
    float fScale;
    explicit hkbnpRagdollScaledSkeleton(float scale);
};
class hkaSkeleton : public hkReferencedObject {
  public:
    const char *m_name;
    hkArray<short> m_parentIndices;
    char m_bones[16];
    hkArray<hkQsTransformf> m_referencePose;
};
class hkaSkeletonMapperData {
  public:
    struct SimpleMapping {
        short m_boneA, m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
    struct ChainMapping {
        short m_startBoneA, m_endBoneA, m_startBoneB, m_endBoneB;
        hkQsTransformf m_startAFromBTransform, m_endAFromBTransform;
    };
    hkRefPtr<const hkaSkeleton> m_skeletonA, m_skeletonB;
    hkArray<short> m_partitionMap;
    char m_simpleMappingPartitionRanges[16], m_chainMappingPartitionRanges[16];
    hkArray<SimpleMapping> m_simpleMappings;
    hkArray<ChainMapping> m_chainMappings;
    hkArray<short> m_unmappedBones;
    hkQsTransformf m_extractedMotionMapping;
    bool m_keepUnmappedLocal;
    int m_mappingType;
};
class hkaSkeletonMapper : public hkReferencedObject {
  public:
    hkaSkeletonMapperData m_mapping;
    explicit hkaSkeletonMapper(const hkaSkeletonMapperData &mapping);
};
class hkbCharacterSetup : public hkReferencedObject {
  public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper, m_animationToRagdollSkeletonMapper;
};
class hkbRagdollInterface : public hkReferencedObject {};
class hkbCharacter : public hkReferencedObject {
  public:
    hkArray<hkbCharacter *> m_nearbyCharacters;
    hkUint64 m_userData;
    short m_currentLod, m_numTracksInLod;
    void *m_generatorOutput;
    const char *m_name;
    void *m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    void *m_characterControllerDriver, *m_footIkDriver, *m_handIkDriver, *m_dockingDriver, *m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
};
struct hknpBodyId {
    int value;
};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    char shapeAndMotion[72];
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
class ScopedReadAccess {
    hknpThreadSafetyCheck &check;

  public:
    explicit ScopedReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    ~ScopedReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld {
  public:
    char worldHeader[32];
    hknpBody *m_bodies;
    char worldState[0x690 - 40];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    __forceinline const hknpBody &getBody(hknpBodyId id) {
        ScopedReadAccess read(m_threadSafetyCheck);
        const hknpBody &body = m_bodies[id.value];
        return body;
    }
};
class hknpPhysicsSystemData : public hkReferencedObject {
  public:
    char m_materials[16], m_motionProperties[16], m_motionCinfos[16], m_bodyCinfos[16], m_constraintCinfos[16];
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
};
class hknpPhysicsSystem : public hkReferencedObject {
  public:
    hknpPhysicsSystemData *m_data;
    hknpWorld *m_world;
    hkArray<hknpBodyId> m_bodyIds;
};
class hknpRagdoll : public hknpPhysicsSystem {};
class hkbnpRagdollInterface : public hkbRagdollInterface {
  public:
    void *m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    void setRigidBodyDisabled(hknpBodyId bodyId, bool abDisabled);
};
class bhkPhysicsSystem {
  public:
    char objectState[16];
    hknpPhysicsSystemData *spSystemData;
    hknpPhysicsSystem *spSystemInstance;
    hknpPhysicsSystemData *AccessSystemData();
    __forceinline bool HasObject(const hkClass &type) {
        bool found = false;
        auto &objects = AccessSystemData()->m_referencedObjects;
        for (int i = 0; i < objects.getSize() && !found; ++i) {
            const hkReferencedObject *object = objects[i];
            if (object && object->getClassType() == &type)
                found = true;
        }
        return found;
    }
    bool IsSameInstance(hknpPhysicsSystem *apSystemInstance) const;
};
class bhkRagdollSystem : public bhkPhysicsSystem {
  public:
    const hkaSkeleton *GetSkeleton() const;
    hkbnpRagdollInterface *CreateRagdollInterface() const;
};
class bhkNPCollisionObject {
  public:
    struct VTable {
        void *baseMethods[25];
        bhkNPCollisionObject *(*AsNPCollisionObject)(bhkNPCollisionObject *);
    } *vfptr;
    void *ownerState[2];
    unsigned short m_uFlags;
    bhkPhysicsSystem *spSystem;
};
class NiNode;
class NiAVObject {
  public:
    struct VTable {
        void *baseMethods[4];
        NiNode *(*AsNode)(NiAVObject *);
    } *vfptr;
    char objectAndTransforms[0xf8];
    bhkNPCollisionObject *m_spCollisionObject;
    char flagsAndUserData[24];
};
class NiNode : public NiAVObject {
  public:
    struct Children {
        void *vfptr;
        NiAVObject **data;
        unsigned short capacity, size;
    } m_kChildren;
};
class BSFlattenedBoneRef {
  public:
    NiAVObject *spBaseObj;
    int iBone;
};
struct FindSystem {
    bhkRagdollSystem *&result;
};
struct FindBone {
    bhkRagdollSystem *system;
    NiAVObject *object;
    unsigned &index;
};
struct MarkRagdoll {
    bhkRagdollSystem *system;
};
extern int FUN_14162ec90(NiAVObject *root, FindSystem &visit);
extern int FUN_14162ed70(NiAVObject *root, FindBone &visit);
extern int FUN_14162ebc0(NiAVObject *root, MarkRagdoll &visit);
extern void FUN_141628000(hkbCharacter &arCharacter, hkbRagdollInterface *apInterface);
extern hkbnpRagdollInterface *FUN_141734f80(hkbRagdollInterface *apRagdollInterface);
extern void FUN_141889b20(float scaleR, hkQsTransformf *poseInOut, int numTransforms);
extern void FUN_1400273b0(const hkReferencedObject *self);
extern bool DAT_14382b590;
extern const hkClass DAT_145b068b0, DAT_145b06860, DAT_145b06810;
extern const float DAT_14382b4a0;

namespace {
// src: PC_PDB_2019 0x141628a00
bool ReplaceRagdoll(hkbCharacter &arCharacterInstance, NiAVObject &arRoot,
                    const BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> &arBoneMappingA) {
    bool replaced = false;
    if (DAT_14382b590 && arCharacterInstance.m_setup && arCharacterInstance.m_ragdollInterface &&
        arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper &&
        arCharacterInstance.m_setup->m_animationToRagdollSkeletonMapper) {
        bhkRagdollSystem *pragdollSystem = 0;
        FindSystem find = {pragdollSystem};
        FUN_14162ec90(&arRoot, find);
        if (pragdollSystem) {
            if (pragdollSystem->spSystemInstance) {
                if (arCharacterInstance.m_ragdollInterface->getClassType() == &DAT_145b068b0) {
                    const hkaSkeletonMapper *mapper =
                        arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper;
                    bool valid = true;
                    BSTScrapHashMap<short, short> ragdollSkeletonRemap(
                        mapper->m_mapping.m_simpleMappings.getSize());
                    ScrapTable_1416308a0 &table = ragdollSkeletonRemap.table;
                    for (const auto &mapping : mapper->m_mapping.m_simpleMappings) {
                        const BSFlattenedBoneRef *bones =
                            static_cast<const BSFlattenedBoneRef *>(arBoneMappingA.data);
                        unsigned index = mapping.m_boneB;
                        if (bones[index].iBone < 0 && bones[index].spBaseObj &&
                            bones[index].spBaseObj->m_spCollisionObject) {
                            unsigned uiBoneIdxAV = ~0u;
                            FindBone lookup = {pragdollSystem, bones[index].spBaseObj, uiBoneIdxAV};
                            FUN_14162ed70(&arRoot, lookup);
                            if (uiBoneIdxAV != ~0u) {
                                if (mapping.m_boneA != (short)uiBoneIdxAV)
                                    table.SetAt(mapping.m_boneA, (short)uiBoneIdxAV);
                            } else {
                                valid = false;
                            }
                        } else {
                            valid = false;
                        }
                    }
                    if (!valid) {
                        FUN_141628000(arCharacterInstance, 0);
                    } else {
                        if (table.capacity - table.freeCount > 0) {
                            if (!pragdollSystem->HasObject(DAT_145b06860)) {
                                auto *data = new hkbnpRagdollSkeletonRemapData(ragdollSkeletonRemap);
                                pragdollSystem->AccessSystemData()->m_referencedObjects.pushBack(data);
                                FUN_1400273b0(data);
                            }
                            auto *toAnimation = new hkaSkeletonMapper(mapper->m_mapping);
                            toAnimation->m_mapping.m_skeletonA = pragdollSystem->GetSkeleton();
                            for (auto &mapping : toAnimation->m_mapping.m_simpleMappings)
                                table.Remap(mapping.m_boneA);
                            for (auto &chain : toAnimation->m_mapping.m_chainMappings) {
                                table.Remap(chain.m_startBoneA);
                                table.Remap(chain.m_endBoneA);
                            }
                            arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper
                                .setAndDontIncrementRefCount(toAnimation);
                            auto *toRagdoll = new hkaSkeletonMapper(
                                arCharacterInstance.m_setup->m_animationToRagdollSkeletonMapper->m_mapping);
                            toRagdoll->m_mapping.m_skeletonB = pragdollSystem->GetSkeleton();
                            for (auto &mapping : toRagdoll->m_mapping.m_simpleMappings)
                                table.Remap(mapping.m_boneB);
                            for (auto &chain : toRagdoll->m_mapping.m_chainMappings) {
                                table.Remap(chain.m_startBoneB);
                                table.Remap(chain.m_endBoneB);
                            }
                            arCharacterInstance.m_setup->m_animationToRagdollSkeletonMapper
                                .setAndDontIncrementRefCount(toRagdoll);
                        }
                        if (!pragdollSystem->HasObject(DAT_145b06810)) {
                            auto *scaled = new hkbnpRagdollScaledSkeleton(DAT_14382b4a0);
                            pragdollSystem->AccessSystemData()->m_referencedObjects.pushBack(scaled);
                            scaled->removeReference();
                            const hkaSkeleton *skeleton = pragdollSystem->GetSkeleton();
                            FUN_141889b20(DAT_14382b4a0,
                                          const_cast<hkQsTransformf *>(skeleton->m_referencePose.begin()),
                                          skeleton->m_referencePose.getSize());
                        }
                        auto *replacement = pragdollSystem->CreateRagdollInterface();
                        FUN_141628000(arCharacterInstance, replacement);
                        replacement->removeReference();
                    }
                } else {
                    auto *current = FUN_141734f80(arCharacterInstance.m_ragdollInterface);
                    if (current && !pragdollSystem->IsSameInstance(current->m_ragdoll)) {
                        auto *replacement = pragdollSystem->CreateRagdollInterface();
                        FUN_141628000(arCharacterInstance, replacement);
                        FUN_1400273b0(replacement);
                    }
                }
                if (arCharacterInstance.m_ragdollInterface) {
                    auto *current = FUN_141734f80(arCharacterInstance.m_ragdollInterface);
                    hknpRagdoll *ragdoll = current->m_ragdoll;
                    hknpWorld *world = ragdoll->m_world;
                    for (hknpBodyId id : ragdoll->m_bodyIds) {
                        const hknpBody &body = world->getBody(id);
                        current->setRigidBodyDisabled(id, (body.m_collisionFilterInfo & 0x4000) != 0);
                    }
                    MarkRagdoll mark = {pragdollSystem};
                    unsigned i = 0;
                    int result = 0;
                    NiAVObject *object = &arRoot;
                    if (object) {
                        auto *collision = object->m_spCollisionObject;
                        if (collision && collision->vfptr->AsNPCollisionObject(collision) &&
                            collision->spSystem == mark.system)
                            collision->m_uFlags |= 0x400;
                        NiNode *node = object->vfptr->AsNode(object);
                        if (node) {
                            unsigned count = node->m_kChildren.size;
                            for (; i < count && result != 1; ++i) {
                                NiAVObject *child = node->m_kChildren.data[i];
                                result = FUN_14162ebc0(child, mark);
                            }
                        }
                    }
                }
            }
        } else {
            FUN_141628000(arCharacterInstance, 0);
        }
        replaced = true;
    } else if (arCharacterInstance.m_ragdollInterface &&
               !arCharacterInstance.m_setup->m_ragdollToAnimationSkeletonMapper)
        FUN_141628000(arCharacterInstance, 0);
    return replaced;
}
}
}   // namespace f4m_141628a00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
