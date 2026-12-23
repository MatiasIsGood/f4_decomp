// src/f4staging/f4blk_141990000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141991760
namespace f4m_141991760 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4c8;
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }
class PathBuf;
extern void FUN_14175b850(PathBuf *self, const char *s) throw();
extern void FUN_14175c850(PathBuf *self, const char *s, int len) throw();
class PathBuf {
public:
  PathBuf(const char *s) throw() { FUN_14175b850(this, s); }
  ~PathBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  void append(const char *s) throw() { FUN_14175c850(this, s, -1); }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

struct hkStringMapOperations {};
template <class Ops, class A> class hkCachedHashMap {
public:
  hkUlong getWithDefault(hkUlong key, hkUlong def) const;
  hkUlong m_mapState[3];
};
template <typename V, typename A> class hkStringMap {};

class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbAssetLoader;
class hkbCharacterStringData;
class hkbAnimationBindingSet;
class hkbWorld;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbGenerator;
class hkbProjectAssetManager;
class hkbSymbolIdMap;

struct hkbUtils {
  struct NodeBehaviorPair {
    void *m_node;
    hkbBehaviorGraph *m_behavior;
  };
};

class hkaSkeleton : public hkReferencedObject {};

class hkbRagdollInterface : public hkReferencedObject {
public:
  virtual void vf4();
  virtual hkbRagdollInterface *clone() const;
};

class hkbProjectStringData {
public:
  char m_pad[0x50];
  hkStringPtr m_animationPath;
  char m_pad2[0x78 - 0x58];
  hkStringPtr m_rootPath;
};

class hkbProjectData : public hkReferencedObject {
public:
  char m_pad[0x10];
  hkbProjectStringData *m_stringData;
};

struct hkbCharacterData {
  char m_pad[0xb0];
  hkbCharacterStringData *m_stringData;
};

class hkbCharacterSetup : public hkReferencedObject {
public:
  char m_pad[0x10];
  hkaSkeleton *m_skeleton;
  void *m_ragdollToAnimationSkeletonMapper;
  void *m_animationToRagdollSkeletonMapper;
  char m_pad2[0x40 - 0x38];
  hkbCharacterData *m_data;
};

struct hkbCharacterStringDataArrays {
  char m_pad[0x80];
  hkArray<hkStringPtr> m_mirrorA;
  hkArray<hkStringPtr> m_mirrorB;
};

class hkbBehaviorGraph : public hkReferencedObject {
public:
  char m_pad[0x1ab - 0x10];
  hkBool m_isTemplate;
  hkbBehaviorGraph *cloneShallow(hkbGenerator *optionalRootGenerator);
  void initializeMirroredEventMapping(const hkStringMap<int, hkContainerHeapAllocator> &nameToIdMap,
                                      const hkArray<hkStringPtr> &mirrorStringA,
                                      const hkArray<hkStringPtr> &mirrorStringB);
};

class hkbCharacter : public hkReferencedObject {
public:
  hkbCharacter(int id);
  char m_pad0[0x78 - 0x10];
  hkRefPtr<hkbCharacterSetup> m_setup;
  hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
  hkRefPtr<hkbProjectData> m_projectData;
  char m_pad1[0xd8 - 0x90];
  void setAssetManager(hkbProjectAssetManager *assetManager);
  void setAnimationBindingSet(hkbAnimationBindingSet *animationBindingSet);
  void initializeLua();
  void setRagdollInterface(hkbRagdollInterface *ragdoll);
  hkbAnimationBindingSet *accessAnimationBindingSet();
  void setBehavior(hkbBehaviorGraph *newBehavior);
  void optimizeCapabilities();
  void allocateOutput();
  friend class hkbProjectAssetManager;

private:
  void refreshOutput();
};

class hkbContext {
public:
  hkbContext(hkbCharacter *character, hkbPhysicsInterface *physicsInterface, hkbAttachmentManager *attachmentManager);
  ~hkbContext();
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  char m_pad[0x50];
};

class hkbWorld {
public:
  void link(hkbCharacter *character, hkbBehaviorGraph *templateBehavior);
};

class hkbBehaviorLinkingUtils {
public:
  static void linkClipBindings(const hkbCharacterStringData *stringData, hkbBehaviorGraph *rootBehavior,
                               hkArray<hkbUtils::NodeBehaviorPair> &clipsFailingToLink);
  static void precomputeNodeTemplates(hkbContext &context, hkbBehaviorGraph *behaviorTemplate);
};

class hkbBehaviorLoadingUtils {
public:
  static void loadClips(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *bindingSet,
                        hkbAssetLoader &assetLoader, hkbBehaviorGraph *rootBehavior, const hkaSkeleton &skeleton,
                        const char *animationPath, const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                        const hkArrayBase<const char *> *assetsToLoad,
                        hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap);
};

class hkbRagdollUtils {
public:
  static void addCharacterPropertyToRagdollRigidBodies(hkbPhysicsInterface *physicsInterface, hkbCharacter *character,
                                                       unsigned short propertyKey, int *rigidBodyIndices,
                                                       int numRigidBodyIndices);
};

class hkbProjectAssetManager : public hkReferencedObject {
public:
  struct CharacterInfo {
    hkbCharacterSetup *m_characterSetup;
    hkbRagdollInterface *m_ragdollInterface;
    hkStringPtr m_projectName;
  };
  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
  };
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;

  hkbCharacter *createCharacter(const char *projectName, const char *characterName, const char *behaviorName,
                                hkbWorld *world, int characterId,
                                const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                                const hkStringMap<int, hkContainerHeapAllocator> *eventNameToIdMap,
                                const hkArrayBase<const char *> *assetsToLoad,
                                hkbAnimationBindingSet *animationBindingSet);

private:
  AnimationBindingSetInfo *accessAnimationBindingSetInfo(hkbAnimationBindingSet *animationBindingSet,
                                                         CharacterInfo *characterInfo);
  void unlinkBehavior(hkbBehaviorGraph *rootBehaviorTemplate);

  Map m_projectDatas;
  Map m_behaviorGraphs;
  Map m_characterInfos;
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
  hkbAssetLoader *m_behaviorAssetLoader;
  hkbPhysicsInterface *m_physicsInterface;
  hkPointerMap<void *, int, hkContainerHeapAllocator> m_animationAssetsToLoadCountMap;
  hkInt8 m_managementMode;
};

// src: PC_PDB_2019 0x141991760
hkbCharacter *hkbProjectAssetManager::createCharacter(
    const char *projectName, const char *characterName, const char *behaviorName, hkbWorld *world, int characterId,
    const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
    const hkStringMap<int, hkContainerHeapAllocator> *eventNameToIdMap,
    const hkArrayBase<const char *> *assetsToLoad, hkbAnimationBindingSet *animationBindingSet) {
  CharacterInfo *characterInfo = (CharacterInfo *)m_characterInfos.getWithDefault((hkUlong)characterName, 0);
  if (!characterInfo) return 0;
  hkbProjectData *projectData = (hkbProjectData *)m_projectDatas.getWithDefault((hkUlong)projectName, 0);
  hkbCharacterSetup *setup = characterInfo->m_characterSetup;
  hkbCharacterData *characterData = setup->m_data;
  hkbBehaviorGraph *behavior = (hkbBehaviorGraph *)m_behaviorGraphs.getWithDefault((hkUlong)behaviorName, 0);
  hkaSkeleton *skeleton = setup->m_skeleton;
  if (!projectData || !characterData || !behavior || !skeleton) return 0;

  hkbCharacter *character = new hkbCharacter(characterId);
  character->m_setup = setup;
  character->refreshOutput();
  character->m_projectData = projectData;
  character->setAssetManager(this);
  character->setAnimationBindingSet(animationBindingSet);
  character->initializeLua();

  if (characterInfo->m_ragdollInterface && m_physicsInterface && setup->m_animationToRagdollSkeletonMapper &&
      setup->m_ragdollToAnimationSkeletonMapper) {
    hkbRagdollInterface *ragdoll = characterInfo->m_ragdollInterface->clone();
    character->setRagdollInterface(ragdoll);
    ragdoll->removeReference();
    hkbRagdollUtils::addCharacterPropertyToRagdollRigidBodies(m_physicsInterface, character, 0x1400, 0, 0);
  }

  hkbAnimationBindingSet *bindingSet = character->accessAnimationBindingSet();
  hkbCharacterStringData *stringData = characterData->m_stringData;
  if (m_managementMode == 1) {
    hkArray<hkbUtils::NodeBehaviorPair> clipsFailingToLink;
    hkbBehaviorLinkingUtils::linkClipBindings(stringData, behavior, clipsFailingToLink);
  } else {
    hkbProjectStringData *stringDataP = projectData->m_stringData;
    PathBuf path(stringDataP->m_rootPath.cString());
    path.append(stringDataP->m_animationPath.cString());
    hkbBehaviorLoadingUtils::loadClips(stringData, bindingSet, *m_behaviorAssetLoader, behavior, *skeleton,
                                       path.cString(), annotationToEventIdMap, assetsToLoad,
                                       &m_animationAssetsToLoadCountMap);
  }

  AnimationBindingSetInfo *info = accessAnimationBindingSetInfo(bindingSet, characterInfo);
  info->m_characters.pushBack(character);

  bool linked = false;
  if (world) {
    unlinkBehavior(behavior);
    if (!behavior->m_isTemplate) {
      world->link(character, behavior);
      linked = true;
    }
  }
  if (!linked) {
    hkbContext context(character, 0, 0);
    context.m_rootBehavior = behavior;
    hkbBehaviorLinkingUtils::precomputeNodeTemplates(context, behavior);
  }
  hkbBehaviorGraph *clone = behavior->cloneShallow(0);
  character->setBehavior(clone);
  clone->removeReference();

  if (eventNameToIdMap) {
    hkbCharacterStringDataArrays *s = (hkbCharacterStringDataArrays *)character->m_setup->m_data->m_stringData;
    character->m_behaviorGraph->initializeMirroredEventMapping(*eventNameToIdMap, s->m_mirrorA, s->m_mirrorB);
  }
  character->optimizeCapabilities();
  character->allocateOutput();
  return character;
}
}   // namespace f4m_141991760
