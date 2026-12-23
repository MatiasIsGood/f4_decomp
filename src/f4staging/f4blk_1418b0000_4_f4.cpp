// src/f4staging/f4blk_1418b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b4fd0
namespace f4m_1418b4fd0 {
class hkbNode;
class hkbBehaviorGraph;
class hkbSymbolIdMap;
class hkaAnimationBinding;

extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return DAT_14382a4c8; }
};

struct NodeBehaviorPair {
  hkbNode *m_node;
  const hkbBehaviorGraph *m_behavior;
};

class hkaAnimationBinding : public hkReferencedObject {};
class hkaAnimationControl : public hkReferencedObject {
public:
  float m_localTime, m_weight;
  hkArray<unsigned char> m_transformTrackWeights, m_floatTrackWeights;
  hkRefPtr<hkaAnimationBinding> m_binding;
};
class hkaDefaultAnimationControl : public hkaAnimationControl {
public:
  hkaDefaultAnimationControl(const hkaAnimationBinding *, hkBool, int);
  char m_playbackState[128];
};

class hkbNode {
public:
  char m_pad0[0x40];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
};

class hkbClipGenerator : public hkbNode {
public:
  char m_pad1[0xd0 - sizeof(hkbNode)];
  hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

class hkbBehaviorReferenceGenerator : public hkbNode {
public:
  char m_pad1[0xa8 - sizeof(hkbNode)];
  hkRefPtr<hkReferencedObject> m_firstRef;
  hkRefPtr<hkReferencedObject> m_secondRef;
};

class hkbBehaviorGraph : public hkbNode {
public:
  char m_pad1[0xc0 - sizeof(hkbNode)];
  hkbNode *m_rootGenerator;
  char m_pad2[0xf0 - 0xc8];
  hkbSymbolIdMap *m_eventIdMap;
  hkbSymbolIdMap *m_attributeIdMap;
  hkbSymbolIdMap *m_variableIdMap;
};

extern void FUN_14173cd20(hkbBehaviorGraph *self, hkbSymbolIdMap *eventIdMap) throw();
extern void FUN_14173cdb0(hkbBehaviorGraph *self, hkbSymbolIdMap *attributeIdMap) throw();
extern void FUN_14173ce40(hkbBehaviorGraph *self, hkbSymbolIdMap *variableIdMap) throw();
extern void FUN_1418821c0(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags,
                          hkArray<NodeBehaviorPair, BehaviorTempAllocator> &nodeInfo) throw();
extern void FUN_1418ac5f0(hkbClipGenerator *self, hkaDefaultAnimationControl *animationControl) throw();

class hkbBehaviorLinkingUtils {
private:
  static void copyIdMappersAndAnimationBindingsInternal(hkbBehaviorGraph *from, hkbBehaviorGraph *to,
                                                        hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator> &processedBehaviors);
};

// src: PC_PDB_2019 0x1418b4fd0
void hkbBehaviorLinkingUtils::copyIdMappersAndAnimationBindingsInternal(
    hkbBehaviorGraph *from, hkbBehaviorGraph *to,
    hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator> &processedBehaviors) {
  if (processedBehaviors.isValid(processedBehaviors.findKey(from))) return;
  processedBehaviors.insert(from, 1);
  FUN_14173cd20(to, from->m_eventIdMap);
  FUN_14173cdb0(to, from->m_attributeIdMap);
  FUN_14173ce40(to, from->m_variableIdMap);
  hkArray<NodeBehaviorPair, BehaviorTempAllocator> nodeInfo;
  FUN_1418821c0(from->m_rootGenerator, from, 0, nodeInfo);
  for (int i = 0; i < nodeInfo.getSize(); i++) {
    const NodeBehaviorPair &fromNodeInfo = nodeInfo[i];
    const int type = fromNodeInfo.m_node->m_type;
    if (type == 4) {
      hkbClipGenerator *fromClip = static_cast<hkbClipGenerator *>(fromNodeInfo.m_node);
      hkaDefaultAnimationControl *fromControl = fromClip->m_animationControl;
      if (fromControl) {
        hkbClipGenerator *toClip = reinterpret_cast<hkbClipGenerator *>(
            reinterpret_cast<char *>(to) + static_cast<int>(reinterpret_cast<hkUlong>(fromNodeInfo.m_node) - reinterpret_cast<hkUlong>(from)));
        hkaDefaultAnimationControl *control =
            new hkaDefaultAnimationControl(fromControl->m_binding, true, -1);
        FUN_1418ac5f0(toClip, control);
        control->removeReference();
      }
    } else if (type == 0x62) {
      hkbBehaviorReferenceGenerator *fromRef = static_cast<hkbBehaviorReferenceGenerator *>(fromNodeInfo.m_node);
      hkbBehaviorReferenceGenerator *toRef = reinterpret_cast<hkbBehaviorReferenceGenerator *>(
          reinterpret_cast<char *>(to) + static_cast<int>(reinterpret_cast<hkUlong>(fromNodeInfo.m_node) - reinterpret_cast<hkUlong>(from)));
      hkReferencedObject *secondRef = fromRef->m_secondRef;
      toRef->m_secondRef = secondRef;
      hkReferencedObject *firstRef = fromRef->m_firstRef;
      toRef->m_firstRef = firstRef;
    } else if (type == 1) {
      hkbBehaviorGraph *fromGraph = static_cast<hkbBehaviorGraph *>(fromNodeInfo.m_node);
      hkbBehaviorGraph *toGraph = reinterpret_cast<hkbBehaviorGraph *>(
          reinterpret_cast<char *>(to) + static_cast<int>(reinterpret_cast<hkUlong>(fromNodeInfo.m_node) - reinterpret_cast<hkUlong>(from)));
      copyIdMappersAndAnimationBindingsInternal(fromGraph, toGraph, processedBehaviors);
    }
  }
}
}   // namespace f4m_1418b4fd0
