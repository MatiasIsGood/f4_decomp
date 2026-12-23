// src/f4staging/f4blk_1418e0000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418e0990
namespace f4m_1418e0990 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct hkbSyncVariableSetup;
class hkbGeneratorOutput;
class hkbBindableCollector;
class hkbEvent;
class hkbNode;
class hkbVariableBindingSet;
class hkbBehaviorGraph {
public:
  char m_graphState[430];
  bool m_checkNodeValidity;
  hkbNode *getNodeClone(hkbNode *nodeTemplate) const;
};
class hkbCharacter {
public:
  char m_drivers[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbGeneratorOutputListener : public hkReferencedObject {
public:
  virtual void handleOutput(const hkbNode &node, const hkbGeneratorOutput &output) = 0;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
  char m_pad[0x30 - 0x18];
  hkbGeneratorOutputListener *m_generatorOutputListener;
  hkbSyncVariableSetup *m_syncVariableSetup;
  hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};
struct hkbNodeInfo {
  char m_pad[0x3c];
  hkFlags<hkInt8, hkInt8> m_flags;
  bool hasActivateBeenCalled() const { return m_flags.anyIsSet(1 << 4); }
};
class hkbBindable : public hkReferencedObject {
public:
  hkbVariableBindingSet *m_variableBindingSet;
  char m_cachedBindables[16];
  hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
  virtual void collectBindables(hkbBindableCollector &);
  virtual unsigned copyVariablesToMembers(hkbSyncVariableSetup &,
                                          hkbBehaviorGraph &, bool);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  virtual void activate(const hkbContext &);
  virtual void update(const hkbContext &, float);
  virtual void handleEvent(const hkbContext &, hkbEvent);
  virtual void deactivate(const hkbContext &);
  virtual int getMaxNumChildren(int);
  virtual void getChildren(int, void *);
  virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
  virtual void precompute(const hkbContext &);
  virtual void cloneNode(hkbBehaviorGraph &);
  virtual void createInternalState();
  virtual void getInternalState(hkReferencedObject &);
  virtual void getInternalStateUser(const hkbBehaviorGraph &, hkReferencedObject &);
  virtual void setInternalState(const hkReferencedObject &);
  virtual void setInternalStateUser(const hkbContext &, const hkReferencedObject &, void *);
  virtual void getActiveEvents(void *);
  virtual void getActiveVariablesSpecial(void *);
  hkUint64 m_userData;
  char m_name[8];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};
class hkbModifier : public hkbNode {
public:
  virtual void modify(const hkbContext &, hkbGeneratorOutput &);
  virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
  hkBool m_enable;
};
class hkbModifierUtils {
  static void enableModifier(const hkbContext &, hkbModifier &);
  static bool disableModifier(const hkbContext &, hkbModifier &);

public:
  static void modify(const hkbContext &, hkbModifier &, hkbGeneratorOutput &, float);
};

// src: PC_PDB_2019 0x1418e0990
void hkbModifierUtils::modify(const hkbContext &context, hkbModifier &modifier,
                              hkbGeneratorOutput &inOut, float timeOffset) {
  hkMonitorStream::getInstance().timer("TthkbModifierUtils::modify");
  hkbNode *nodeClone = context.root()->getNodeClone(&modifier);
  if (nodeClone && nodeClone->m_nodeInfo &&
      nodeClone->m_nodeInfo->hasActivateBeenCalled()) {
    hkbModifier *modifierClone =
        static_cast<hkbModifier *>(context.root()->getNodeClone(&modifier));
    if (modifier.m_userData & 2) {
      hkMonitorStream::getInstance().timer(DAT_142c630d0);
      return;
    }
    hkbVariableBindingSet *bindingSet = modifierClone->m_variableBindingSet;
    unsigned bindings = 0;
    if (bindingSet) {
      bindings = modifierClone->copyVariablesToMembers(
          *context.m_syncVariableSetup, *context.root(), false);
    }
    hkStringPtr errorString;
    if (!context.root()->m_checkNodeValidity ||
        modifierClone->isValid(context.m_character, errorString)) {
      bool ok = true;
      if (modifierClone->m_enable) {
        enableModifier(context, *modifierClone);
        if (timeOffset == 0.0f) {
          modifierClone->modify(context, inOut);
        } else {
          modifierClone->predictiveModify(context, inOut, timeOffset);
        }
        if (context.m_generatorOutputListener) {
          context.m_generatorOutputListener->handleOutput(modifier, *(const hkbGeneratorOutput *)&inOut);
        }
      } else {
        ok = disableModifier(context, *modifierClone);
      }
      if (ok && bindingSet && bindings) {
        modifierClone->copyVariablesToMembers(*context.m_syncVariableSetup,
                                              *context.root(), true);
      }
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
  } else {
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
  }
}
}   // namespace f4m_1418e0990
