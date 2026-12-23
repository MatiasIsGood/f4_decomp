// src/f4staging/f4blk_1418b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b35a0
namespace f4m_1418b35a0 {
class Dummy;
struct hkStringMapOperations {};

template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  ~hkCachedHashMap() throw();
  hkResult get(hkUlong key, hkUlong *out) const throw();
  hkUlong m_pad[3];
};

template <class V, class A> class hkStringMap {
public:
  hkStringMap() : m_map(hkStringMapOperations()) {}
  hkResult get(const char *key, V *out) const { hkUlong tmp; if (m_map.get((hkUlong)key, &tmp) == HK_SUCCESS) { *out = (V)tmp; return HK_SUCCESS; } return HK_FAILURE; }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    if (capacity) {
      this->m_data = hkAllocateStack<T>(capacity);
    } else {
      this->m_data = 0;
    }
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

struct hkbBundleStrings {
  hkStringPtr m_bundleName;
  hkArray<hkStringPtr> m_animationNames;
};
class hkbCharacterStringData {
public:
  char m_pad[0x30];
  hkArray<hkbBundleStrings> m_bundleNames;
};

class hkbNode {
public:
  char m_pad[0x43];
  hkUint8 m_type;
};
class hkbClipGenerator : public hkbNode {
public:
  char m_pad1[0x88 - 0x44];
  hkStringPtr m_animationBundleName;
  hkStringPtr m_animationName;
  char m_pad2[0xbc - 0x98];
  hkInt16 m_animationBindingIndex;
  char m_pad3[0xd0 - 0xbe];
  hkRefPtr<hkReferencedObject> m_animationControl;
};
class hkbBehaviorGraph {
public:
  char m_pad[0xc0];
  hkbNode *m_rootGenerator;
};

class hkbUtils {
public:
  struct NodeBehaviorPair {
    hkbNode *m_nodeTemplate;
    hkbBehaviorGraph *m_behavior;
  };
};

extern int FUN_1416ddfb0(int, const char *, const char *, int);

extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct NodeInfoTempAllocator {
  hkMemoryAllocator &get(const void *) const { return DAT_14382a4c8; }
};
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }
class AnimationNameBuf;
extern void FUN_14175b850(AnimationNameBuf *self, const char *s) throw();
extern void FUN_14175bb70(AnimationNameBuf *self, const char *s) throw();
extern void FUN_14175d180(AnimationNameBuf *self) throw();
extern const char *FUN_141654c00(const char *haystack, int needle) throw();
extern void FUN_1418821c0(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags, void *nodeInfo) throw();
class AnimationNameBuf {
public:
  AnimationNameBuf(const char *s) throw() { FUN_14175b850(this, s); }
  ~AnimationNameBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  int getLength() const throw() { return m_size - 1; }
  const char *cString() const throw() { return m_data; }
  void assign(const char *s) throw() { FUN_14175bb70(this, s); }
  void lowerCase() throw() { FUN_14175d180(this); }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

class hkbBehaviorLinkingUtils {
public:
  struct BundleBindingInfo {
    int m_startingIndex;
    hkStringMap<int, hkContainerHeapAllocator> m_animationNameToIndex;
  };
  static void linkClipBindings(const hkbCharacterStringData *stringData, hkbBehaviorGraph *rootBehavior,
                               hkArray<hkbUtils::NodeBehaviorPair> &clipsFailingToLink);

private:
  static void buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
      hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
      hkArray<BundleBindingInfo> &bundleInfoMapStorage,
      hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap);
};

// src: PC_PDB_2019 0x1418b35a0
void hkbBehaviorLinkingUtils::linkClipBindings(const hkbCharacterStringData *stringData,
    hkbBehaviorGraph *rootBehavior, hkArray<hkbUtils::NodeBehaviorPair> &clipsFailingToLink)
{
  if (!rootBehavior) {
    return;
  }

  hkArray<hkbUtils::NodeBehaviorPair, NodeInfoTempAllocator> nodeInfos;
  FUN_1418821c0(rootBehavior->m_rootGenerator, rootBehavior, 0, &nodeInfos);

  if (stringData && stringData->m_bundleNames.getSize()) {
    hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> bundleNameToBundleInfoMap;
    hkLocalArray<BundleBindingInfo> bundleInfoMapStorage(stringData->m_bundleNames.getSize());
    hkStringMap<int, hkContainerHeapAllocator> looseAnimationNameToIdxMap;
    buildClipNameDataToBundleNameData(stringData, bundleNameToBundleInfoMap, bundleInfoMapStorage,
                                      looseAnimationNameToIdxMap);

    for (int i = 0; i < nodeInfos.getSize(); i++) {
      hkbNode *node = nodeInfos[i].m_nodeTemplate;
      if (node->m_type == 4) {
        hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(node);
        const char *name = clip->m_animationName.cString();
        AnimationNameBuf animationName(name ? FUN_141654c00(name, '\\') : "");
        if (animationName.getLength() == 0) {
          animationName.assign(clip->m_animationName.cString());
        } else {
          animationName.lowerCase();
        }

        if (clip->m_animationControl) {
          clip->m_animationBindingIndex = -1;
          continue;
        }

        int bindingIndex = 0;
        bool linked = false;
        if (clip->m_animationBundleName.cString()) {
          BundleBindingInfo *info;
          if (bundleNameToBundleInfoMap.get(clip->m_animationBundleName.cString(), &info) == HK_SUCCESS) {
            int animationIndex = 0;
            linked = info->m_animationNameToIndex.get(animationName.cString(), &animationIndex) == HK_SUCCESS;
            bindingIndex = animationIndex + info->m_startingIndex;
          }
          if (!linked) {
            char assertBuf[512];
            {
              hkErrStream ostr(assertBuf, sizeof(assertBuf));
              ostr << "Animation " << clip->m_animationName << " expected to be in " << clip->m_animationBundleName
                   << " not found, will try and link against loose animation";
              FUN_1416ddfb0(0xabba6fdd, assertBuf, "Utils\\hkbBehaviorLinkingUtils.cpp", 0x3ee);
            }
          }
        }
        if (!linked && clip->m_animationName.cString()) {
          linked = looseAnimationNameToIdxMap.get(animationName.cString(), &bindingIndex) == HK_SUCCESS;
        }
        if (linked) {
          clip->m_animationBindingIndex = static_cast<hkInt16>(bindingIndex);
        } else {
          clipsFailingToLink.pushBack(nodeInfos[i]);
          clip->m_animationBindingIndex = -1;
        }
      }
    }
  } else {
    clipsFailingToLink.reserve(nodeInfos.getSize());
    for (int i = 0; i < nodeInfos.getSize(); i++) {
      hkbNode *node = nodeInfos[i].m_nodeTemplate;
      if (node->m_type == 4) {
        hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(node);
        if (!clip->m_animationControl) {
          clipsFailingToLink.pushBack(nodeInfos[i]);
        }
        clip->m_animationBindingIndex = -1;
      }
    }
  }
}
}   // namespace f4m_1418b35a0

// @f4 0x1418b3b60
namespace f4m_1418b3b60 {
class hkbBehaviorGraph;
class hkbCharacter;
class hkbNode;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbWorld;
class hkbParametricMotionGenerator;

class hkbContext {
public:
    hkbContext(hkbCharacter *character, hkbPhysicsInterface *physicsInterface = 0,
               hkbAttachmentManager *attachmentManager = 0) throw();
    ~hkbContext() throw();
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    mutable hkbBehaviorGraph *m_behavior;
private:
    char m_data[0x58 - 0x18];
};

struct hkbNodeChildInfo {
    hkbNode *m_node;
    hkbNode *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};
struct hkbNodeInfo {
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    hkbBehaviorGraph *m_behavior;
    hkbNode *m_rootwardmostParentClone;
    hkbNode *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
};

extern void FUN_1414b0100(void *self) throw();
extern void FUN_1414b01c0(void *self) throw();
struct ErrorString {
    __forceinline ErrorString() throw() { FUN_1414b0100(this); }
    __forceinline ~ErrorString() throw() { FUN_1414b01c0(this); }
    char m_data[8];
};

class hkbBehaviorGraph {
public:
    char m_pad[0x1aa];
    hkBool m_isActive;
    char m_pad2[3];
    hkBool m_checkNodeValidity;
};

enum hkbNodeType { NODE_TYPE_CLIP_GENERATOR = 4, NODE_TYPE_PARAMETRIC_MOTION_GENERATOR = 12 };

class hkbNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void activate(const hkbContext &context);
    virtual void update(const hkbContext &context, hkReal timestep);
    virtual void handleEvent(const hkbContext &context, int e);
    virtual void deactivate(const hkbContext &context);
    virtual void v11(); virtual void v12();
    virtual bool isValid(const hkbCharacter *character, ErrorString &errorString) const;
    virtual void precompute(const hkbContext &context);
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28();
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo> &activeChildren, const hkbContext &context);
    __forceinline void activateSafe(const hkbContext &context) throw() { activate(context); }
    __forceinline void deactivateSafe(const hkbContext &context) throw() { deactivate(context); }
    __forceinline void precomputeSafe(const hkbContext &context) throw() { precompute(context); }
    __forceinline bool isValidSafe(const hkbCharacter *character, ErrorString &errorString) throw() {
        return isValid(character, errorString);
    }
    __forceinline void computePartitionInfoSafe(const hkArray<hkbNodeChildInfo> &activeChildren,
                                                const hkbContext &context) throw() {
        computePartitionInfo(activeChildren, context);
    }
    char m_pad[0x42 - 8];
    hkInt8 m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo *m_nodeInfo;
};

class hkbWorld {
public:
    char m_pad[0xf8];
    hkbPhysicsInterface *m_physicsInterface;
};

class hkbCharacter {
public:
    char m_pad[0x80];
    hkbBehaviorGraph *m_behaviorGraph;
    char m_pad2[0xa0 - 0x88];
    hkbWorld *m_world;
};

class hkbClipGenerator : public hkbNode {
public:
    char m_pad3[0xbc - 0x50];
    hkInt16 m_animationBindingIndex;
    char m_pad4[0xe8 - 0xbe];
    void *m_animationControl;
};

extern void FUN_141882210(const hkbContext &context, hkArray<hkbNodeInfo *> &nodeClonesOut) throw();
extern hkbNode *FUN_14173d880(const hkbBehaviorGraph *self, hkbNode *nodeTemplate) throw();
extern void FUN_1419b18a0(hkbNode *self, const hkbNode &gen, bool shouldCleanup) throw();

static __forceinline void reactivateNode(hkbClipGenerator *node, const hkbContext &context) {
    if (node->m_animationControl) {
        node->deactivateSafe(context);
        node->activateSafe(context);
        ErrorString errorString;
        if (node->m_cloneState != 1) {
            hkbCharacter *c = context.m_character;
            hkbBehaviorGraph *root = context.m_rootBehavior ? context.m_rootBehavior : c->m_behaviorGraph;
            if (!root->m_checkNodeValidity || node->isValidSafe(c, errorString))
                node->computePartitionInfoSafe(node->m_nodeInfo->m_activeChildren, context);
        }
    }
}

class hkbBehaviorLinkingUtils {
public:
    static void reactivateClips(const hkArrayBase<hkbCharacter *> &characters,
                                const hkArrayBase<hkBool> &bindingIndicesUpdated);
};

// src: PC_PDB_2019 0x1418b3b60
void hkbBehaviorLinkingUtils::reactivateClips(const hkArrayBase<hkbCharacter *> &characters,
                                              const hkArrayBase<hkBool> &bindingIndicesUpdated) {
    for (int i = 0; i < characters.getSize(); i++) {
        hkbCharacter *character = characters[i];
        hkbBehaviorGraph *behavior = character->m_behaviorGraph;
        if (behavior && behavior->m_isActive) {
            hkbContext context(character, character->m_world->m_physicsInterface, 0);
            context.m_behavior = character->m_behaviorGraph;
            hkArray<hkbNodeInfo *> nodeInfos;
            FUN_141882210(context, nodeInfos);
            for (int j = 0; j < nodeInfos.getSize(); j++) {
                hkbNode *nodeTemplate = nodeInfos[j]->m_nodeTemplate;
                switch (nodeTemplate->m_type) {
                case NODE_TYPE_PARAMETRIC_MOTION_GENERATOR: {
                    hkbNode *nodeClone = FUN_14173d880(behavior, nodeTemplate);
                    nodeTemplate->precomputeSafe(context);
                    if (nodeClone)
                        FUN_1419b18a0(nodeClone, *nodeTemplate, true);
                    break;
                }
                case NODE_TYPE_CLIP_GENERATOR: {
                    hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(nodeTemplate);
                    hkbClipGenerator *clipClone = static_cast<hkbClipGenerator *>(FUN_14173d880(behavior, nodeTemplate));
                    int idx = clip->m_animationBindingIndex;
                    if (idx >= 0 && bindingIndicesUpdated[idx]) {
                        if (clipClone)
                            reactivateNode(clipClone, context);
                        reactivateNode(clip, context);
                    }
                    break;
                }
                }
            }
        }
    }
}
}   // namespace f4m_1418b3b60

// @f4 0x1418b3e70
namespace f4m_1418b3e70 {
class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
    hkRefPtr<hkReferencedObject> m_binding;
    hkUint8 m_pad18[0x18];

    hkbAnimationBindingWithTriggers();
};

struct BundleDesc {
    hkUint8 m_pad0[0x10];
    int m_numBindings;
    int m_pad14;
};

struct SrcBindingSet {
    hkUint8 m_pad0[0x30];
    hkArray<BundleDesc> m_bundles;
};

struct DstBindingSet {
    hkUint8 m_pad0[0x10];
    hkArray<hkbAnimationBindingWithTriggers*> m_bindings;
    hkArray<hkRefPtr<hkReferencedObject> > m_bundles;
};

void initAnimationBindingSet(const SrcBindingSet* src, DstBindingSet* dst) {
    if (!src || !dst) {
        return;
    }
    if (dst->m_bindings.getSize() != 0 || dst->m_bundles.getSize() != 0) {
        return;
    }
    dst->m_bundles.setSize(src->m_bundles.getSize());
    for (int i = 0; i < src->m_bundles.getSize(); ++i) {
        const BundleDesc& bundle = src->m_bundles[i];
        dst->m_bundles[i] = 0;
        int start = dst->m_bindings.getSize();
        dst->m_bindings.expandBy(bundle.m_numBindings);
        for (int j = 0; j < bundle.m_numBindings; ++j) {
            hkbAnimationBindingWithTriggers* b = new hkbAnimationBindingWithTriggers();
            b->m_binding = 0;
            dst->m_bindings[start + j] = b;
        }
    }
}
}   // namespace f4m_1418b3e70
