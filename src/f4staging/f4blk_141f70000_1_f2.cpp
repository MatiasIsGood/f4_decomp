// src/f4staging/f4blk_141f70000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f71770
namespace f4m_141f71770 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
};

class hkbNode;
class hkbEventPayload : public hkReferencedObject {};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
struct hkbEvent {
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventQueue {};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
};
class hkbCharacter {
public:
  char m_characterData[128];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  __forceinline hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};

extern void FUN_14164a090(void *self, const hkbEvent &element) throw();
class hkbGeneratorOutput;
class hkbNode { char m_nodeState[0x50]; };
class hkbModifier : public hkbNode { char m_modifierState[0x10]; };
struct hkbEventProperty {
    int m_id;
    hkbEventPayload *m_payload;
};
class MovementInterface {
public:
    virtual ~MovementInterface();
    virtual bool isActive(const hkbContext &);
    virtual void getActorPosition(const hkbContext &, hkVector4f &, const hkVector4f &);
    virtual void getMovementDirection(const hkbContext &, hkVector4f &);
};
extern MovementInterface *DAT_145b06910;

class BSPassByTargetTriggerModifier : public hkbModifier {
    hkVector4f m_targetPosition;
    float m_radius;
    hkVector4f m_movementDirection;
    hkbEventProperty m_triggerEvent;
    bool m_targetPassed;
public:
    void modify(const hkbContext &context, hkbGeneratorOutput &inOut);
};

// src: PC_PDB_2019 0x141f71770
void BSPassByTargetTriggerModifier::modify(const hkbContext &context, hkbGeneratorOutput &inOut) {
    hkMonitorStream::getInstance().timer("TtBSPassByTargetTriggerModifier");
    if (DAT_145b06910 && DAT_145b06910->isActive(context)) {
        hkVector4f actorPosition;
        if (DAT_145b06910)
            DAT_145b06910->getActorPosition(context, actorPosition, m_targetPosition);
        hkVector4f toTarget;
        toTarget.setSub(m_targetPosition, actorPosition);
        if (toTarget.normalizeWithLength<3>().getReal() < m_radius) {
            if (DAT_145b06910)
                DAT_145b06910->getMovementDirection(context, m_movementDirection);
            m_movementDirection.normalize<3>();
            hkBool passed = m_movementDirection.dot<3>(toTarget).getReal() < 0.0f;
            if (passed && !m_targetPassed && m_triggerEvent.m_id != -1) {
                hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
                hkbEventQueue *queue = context.events();
                hkbEvent event = {m_triggerEvent.m_id, m_triggerEvent.m_payload, this};
                if (map)
                    event.m_id = map->getExternalId(event.m_id);
                FUN_14164a090(queue, event);
            }
            m_targetPassed = passed;
        } else {
            m_targetPassed = false;
        }
    } else {
        m_targetPassed = false;
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_141f71770
