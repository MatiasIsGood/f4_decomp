// src/f4staging/f4blk_1418c0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418c3f40
namespace f4m_1418c3f40 {
class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbRagdollDriver;

class hkbContext {
public:
  hkbContext(hkbCharacter *character, hkbPhysicsInterface *physicsInterface = 0,
             hkbAttachmentManager *attachmentManager = 0) throw();
  ~hkbContext() throw();
private:
  char m_data[0x58];
};

class hkbGeneratorOutput {
public:
  struct OutputSetup {
    int m_numPoseLocal;
    int m_a, m_b, m_c, m_d;
    int m_numTracks;
    hkArray<int> m_extra;
    int m_e;
    OutputSetup() throw() : m_numPoseLocal(1), m_a(0), m_b(0), m_c(0), m_d(0), m_numTracks(0x15), m_e(0) {}
    ~OutputSetup() throw() {}
  };
  hkbGeneratorOutput(const OutputSetup &setup) throw();
  ~hkbGeneratorOutput() throw() {
    if (m_deleteTracks) {
      void *p = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
    }
  }
  void *m_tracks;
  bool m_deleteTracks;
};

class hkbBehaviorGraph {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void activate(const hkbContext &context);
  virtual void update(const hkbContext &context, hkReal timestep);
  __forceinline void activateNoThrow(const hkbContext &context) throw() { activate(context); }
  __forceinline void updateNoThrow(const hkbContext &context, hkReal timestep) throw() { update(context, timestep); }
  char m_pad[0x1aa - 8];
  hkBool m_isActive;
};

class hkbWorldListener {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void postGenerateCallback(hkbCharacter *character, hkReal timestep);
  __forceinline void postGenerateNoThrow(hkbCharacter *character, hkReal timestep) throw() {
    postGenerateCallback(character, timestep);
  }
};

struct hkbEventQueue {
  void *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
  void clear() {
    m_head = 0;
    m_tail = 0;
    m_elementsInUse = 0;
  }
};

struct hkbCharacterSetup {
  char m_pad[0x20];
  void *m_skeleton;
};

class hkbCharacter {
public:
  char m_pad0[0x40];
  hkbRagdollDriver *m_ragdollDriver;
  char m_pad1[0x78 - 0x48];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
  char m_pad2[0xb8 - 0x88];
  hkbEventQueue *m_eventQueue;
};

extern void FUN_14187f5f0(hkbCharacter const *self, void *setup) throw();
extern void FUN_1416fde60(hkbRagdollDriver *self, hkbContext const &context, float timeRemainder) throw();
extern void FUN_14173c880(hkbBehaviorGraph *self, hkbContext const &context, hkbGeneratorOutput &output,
                          bool setCharacterPose, float timeOffset, bool doUpdateActiveNodesFirst) throw();
extern void FUN_14187e9c0(hkbCharacter *self, bool cleanupOutput) throw();

class hkbWorld {
public:
  void singleStepCharacter(hkbCharacter *character, hkReal deltaTime);

protected:
  void applySceneModifiers(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                           int numCharacters) throw();
  void copyPoseToCharacters(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                            int numCharacters) throw();

private:
  char m_pad0[0x20];
  hkArray<hkbCharacter *> m_characters;
  hkArray<hkbWorldListener *> m_listeners;
  char m_pad1[0xf0 - 0x40];
  hkbAttachmentManager *m_attachmentManager;
  hkbPhysicsInterface *m_physicsInterface;
  char m_pad2[0x130 - 0x100];
  hkUint8 m_simulationState;
};

// src: PC_PDB_2019 0x1418c3f40
void hkbWorld::singleStepCharacter(hkbCharacter *character, hkReal deltaTime) {
  hkbBehaviorGraph *behavior = character->m_behaviorGraph;
  hkbRagdollDriver *ragdollDriver = character->m_ragdollDriver;
  if (!character->m_setup->m_skeleton || !behavior) return;
  hkbContext context(character, m_physicsInterface, m_attachmentManager);
  bool wasActive = true;
  if (!behavior->m_isActive) {
    behavior->activateNoThrow(context);
    wasActive = false;
  }
  if (deltaTime != 0.0f) behavior->updateNoThrow(context, deltaTime);
  {
    hkbGeneratorOutput::OutputSetup setup;
    FUN_14187f5f0(character, &setup);
    hkbGeneratorOutput output(setup);
    if (ragdollDriver) FUN_1416fde60(ragdollDriver, context, 0.0f);
    FUN_14173c880(behavior, context, output, false, 0.0f, false);
    applySceneModifiers(&context, &output, 0.0f, 1);
    copyPoseToCharacters(&context, &output, deltaTime, 1);
  }
  if (!wasActive) FUN_14187e9c0(character, false);
  character->m_eventQueue->clear();
  for (int i = 0; i < m_listeners.getSize(); ++i) {
    m_listeners[i]->postGenerateNoThrow(character, 0.0f);
  }
  if (m_simulationState == 2) m_simulationState = 1;
}
}   // namespace f4m_1418c3f40
