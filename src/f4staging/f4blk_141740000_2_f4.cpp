// src/f4staging/f4blk_141740000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141742ad0
namespace f4m_141742ad0 {
class hkbBehaviorGraph;
class hkbNode;
class hkbSyncVariableSetup;

extern void FUN_1418d16d0(hkbSyncVariableSetup *self, hkbBehaviorGraph &currentBehavior);
extern unsigned __int64 FUN_1416dc990(void *self, unsigned __int64 key, unsigned __int64 def);
extern void FUN_1414b0100(void *self) throw();
extern void FUN_1414b01c0(void *self) throw();

class hkbCharacter {
public:
  char m_pad[0x80];
  hkbBehaviorGraph *m_behavior;
};

struct hkbNodeInfo {
  char m_pad[0x3a];
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags {
    FLAG_NONE = 0,
    FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4,
    FLAG_IS_MODIFIER_ENABLED = 1 << 6
  };
  hkFlags<Flags, hkInt8> m_flags;
  bool hasActivateBeenCalled() const { return m_flags.anyIsSet(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  void clearHasActivateBeenCalled() { m_flags.andWith(~FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  void clearIsModifierEnabled() { m_flags.andWith(~FLAG_IS_MODIFIER_ENABLED); }
  void setHasActivateBeenCalled() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  void assignHasActivateBeenCalled(bool b) {
    m_flags.setWithMask((hkInt8)((~((hkUint32)b - 1)) & FLAG_HAS_ACTIVATE_BEEN_CALLED), FLAG_HAS_ACTIVATE_BEEN_CALLED);
  }
  void assignIsModifierEnabled(bool b) {
    m_flags.setWithMask((hkInt8)((~((hkUint32)b - 1)) & FLAG_IS_MODIFIER_ENABLED), FLAG_IS_MODIFIER_ENABLED);
  }
};

struct hkbNodeInternalStateInfo {
  char m_pad[0x20];
  hkReferencedObject *m_internalState;
  hkUint16 m_nodeId;
  hkBool m_hasActivateBeenCalled;
  hkBool m_isModifierEnabled;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
  char m_pad[0x38 - 0x18];
  mutable hkbSyncVariableSetup *m_syncVariableSetup;
  char m_pad2[0x48 - 0x40];
  void *m_nodeIdToInternalState;
  hkbBehaviorGraph *getRootBehavior() const { return m_rootBehavior != 0 ? m_rootBehavior : m_character->m_behavior; }
};

struct StrBuf {
  char m_s[8];
  StrBuf() throw() { FUN_1414b0100(this); }
  ~StrBuf() throw() { FUN_1414b01c0(this); }
};

class hkbNode {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &sync, hkbBehaviorGraph &root, bool reverse);
  virtual void v6();
  virtual void activate(const hkbContext &context);
  virtual void v8();
  virtual void v9();
  virtual void deactivate(const hkbContext &context);
  virtual void v11();
  virtual void v12();
  virtual bool isValid(const hkbCharacter *character, StrBuf &errorString) const;
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void setInternalState(const hkReferencedObject &internalState);
  virtual void setInternalStateUser(const hkbContext &context, const hkReferencedObject &internalState, void *map);
  char m_pad[0x40 - 8];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

struct hkbModifier : hkbNode {
  hkBool m_enable;
};

class hkbBehaviorGraph {
public:
  char m_pad[0x1ae];
  hkBool m_checkNodeValidity;
  hkbNode *getOrCreateNodeClone(const hkbContext &context, hkbNode *nodeTemplate, bool mightBeOrphan);
private:
  hkbNode *addNodeReference(const hkbContext &context, hkbNode *nodeTemplate, bool reset);
  void requestUpdateActiveNodesInternal(const hkbContext &context, hkbNode *nodeClone, bool reset);
};

// src: PC_PDB_2019 0x141742ad0
hkbNode *hkbBehaviorGraph::addNodeReference(const hkbContext &context, hkbNode *nodeTemplate, bool reset) {
  hkbNode *nodeClone = getOrCreateNodeClone(context, nodeTemplate, false);
  hkbNodeInfo &nodeInfo = *nodeClone->m_nodeInfo;
  if (reset || !nodeInfo.hasActivateBeenCalled()) {
    hkBool32 hasOutputBindings =
        nodeClone->copyVariablesToMembers(*context.m_syncVariableSetup, *context.getRootBehavior(), false);
    if (reset && nodeInfo.hasActivateBeenCalled()) {
      nodeClone->deactivate(context);
      nodeInfo.clearHasActivateBeenCalled();
      nodeInfo.clearIsModifierEnabled();
      if (hasOutputBindings) {
        nodeClone->copyVariablesToMembers(*context.m_syncVariableSetup, *context.getRootBehavior(), true);
      }
    }
    nodeInfo.setHasActivateBeenCalled();
    StrBuf errorString;
    if (!m_checkNodeValidity || nodeClone->isValid(context.m_character, errorString)) {
      nodeClone->activate(context);
      if (nodeClone->m_type >= 64) {
        nodeInfo.assignIsModifierEnabled(static_cast<bool>(static_cast<hkbModifier *>(nodeClone)->m_enable));
      }
      void *map = context.m_nodeIdToInternalState;
      if (map) {
        hkbNodeInternalStateInfo *info =
            (hkbNodeInternalStateInfo *)FUN_1416dc990(map, (unsigned __int64)(__int64)(hkInt16)nodeTemplate->m_id, 0);
        if (info) {
          if (info->m_internalState) {
            nodeClone->setInternalState(*info->m_internalState);
            nodeClone->setInternalStateUser(context, *info->m_internalState, map);
          }
          nodeInfo.assignHasActivateBeenCalled(static_cast<bool>(info->m_hasActivateBeenCalled));
          nodeInfo.assignIsModifierEnabled(static_cast<bool>(info->m_isModifierEnabled));
        }
      }
      if (hasOutputBindings) {
        nodeClone->copyVariablesToMembers(*context.m_syncVariableSetup, *context.getRootBehavior(), true);
      }
      hkbBehaviorGraph *prevBehavior = context.m_behavior;
      if (nodeClone->m_type == 1) {
        context.m_behavior = (hkbBehaviorGraph *)nodeClone;
        FUN_1418d16d0(context.m_syncVariableSetup, *(hkbBehaviorGraph *)nodeClone);
      }
      requestUpdateActiveNodesInternal(context, nodeClone, reset);
      context.m_behavior = prevBehavior;
      FUN_1418d16d0(context.m_syncVariableSetup, *prevBehavior);
    }
  }
  nodeInfo.m_numParents++;
  return nodeClone;
}
}   // namespace f4m_141742ad0
