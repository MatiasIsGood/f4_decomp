// src/f4staging/f4blk_1418d0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418d32a0
namespace f4m_1418d32a0 {
class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbVariableBindingSet;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbNodeInfo;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbProjectStringData;
class hkbContext;

enum hkbTransitionEffectEventMode : int;

class hkbProjectData : public hkReferencedObject
{
public:
    hkVector4 m_worldUpWS;
    hkRefPtr<hkbProjectStringData> m_stringData;
    hkEnum<hkbTransitionEffectEventMode, hkInt8> m_defaultEventMode;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
};

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
public:
    virtual void activate(const hkbContext& context);

private:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbTransitionEffect : public hkbGenerator
{
protected:
    enum SelfTransitionMode { SELF_TRANSITION_MODE_RESET = 1 };
    SelfTransitionMode computeSelfTransitionMode(const hkbContext& context, hkbGenerator* generator);

    hkEnum<SelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkEnum<hkbTransitionEffectEventMode, hkInt8> m_eventMode;
    hkEnum<hkbTransitionEffectEventMode, hkInt8> m_defaultEventMode;
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbGeneratorTransitionEffect : public hkbTransitionEffect
{
    enum ChildState : int;
    enum ToGeneratorState { TO_GENERATOR_INACTIVE };
    enum Stage { BLENDING_IN, PLAYING_TRANSITION, BLENDING_OUT };

    hkRefPtr<hkbGenerator> m_transitionGenerator;
    float m_blendInDuration;
    float m_blendOutDuration;
    hkBool m_syncToGeneratorStartTime;
    hkEnum<ChildState, hkInt8> m_childState[2];
    float m_timeInTransition;
    float m_duration;
    float m_effectiveBlendInDuration;
    float m_effectiveBlendOutDuration;
    hkEnum<ToGeneratorState, hkInt8> m_toGeneratorState;
    hkBool m_echoTransitionGenerator;
    hkEnum<SelfTransitionMode, hkInt8> m_toGeneratorSelfTransitionMode;
    hkBool m_justActivated;
    hkBool m_updateActiveNodes;
    hkEnum<Stage, hkInt8> m_stage;

public:
    virtual void activate(const hkbContext& context);
};

class hkbGeneratorTransitionEffectUtils
{
public:
    static void getCappedBlendInAndBlendOutDuration(const hkbGeneratorTransitionEffect& effect, float& blendInDuration,
                                                   float& blendOutDuration);
};

// src: reasoned name, hkbGeneratorTransitionEffect activation override
void hkbGeneratorTransitionEffect::activate(const hkbContext& context)
{
    m_timeInTransition = 0.0f;
    m_duration = 0.0f;
    m_toGeneratorState = TO_GENERATOR_INACTIVE;
    m_justActivated = true;
    m_echoTransitionGenerator = computeSelfTransitionMode(context, m_transitionGenerator) != SELF_TRANSITION_MODE_RESET;
    m_toGeneratorSelfTransitionMode = computeSelfTransitionMode(context, m_toGenerator);
    m_defaultEventMode = context.m_character->m_projectData->m_defaultEventMode;
    m_effectiveBlendInDuration = m_blendInDuration;
    m_effectiveBlendOutDuration = m_blendOutDuration;

    if (m_duration == 0.0f) {
        if (m_effectiveBlendInDuration == 0.0f)
            m_stage = PLAYING_TRANSITION;
        else
            m_stage = BLENDING_IN;
    } else {
        float blendInDuration;
        float blendOutDuration;
        hkbGeneratorTransitionEffectUtils::getCappedBlendInAndBlendOutDuration(*this, blendInDuration, blendOutDuration);

        hkEnum<Stage, hkInt8> stage;
        if (m_timeInTransition < blendInDuration)
            stage = BLENDING_IN;
        else
            stage = blendOutDuration > m_duration - m_timeInTransition ? BLENDING_OUT : PLAYING_TRANSITION;
        m_stage = hkMath::max2(m_stage, stage);
    }
}
}   // namespace f4m_1418d32a0

// @f4 0x1418d33d0
namespace f4m_1418d33d0 {
class hkbContext;
class hkbVariableBindingSet;
class hkbNodeInfo;

class hkbBindable : public hkReferencedObject {
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbBehaviorGraph {
public:
    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool force);
};

class hkbCharacter {
public:
    hkUint8 precedingBehavior[0x80];
    hkbBehaviorGraph* m_behavior;
};

class hkbContext {
public:
    hkbBehaviorGraph& getBehavior() const { return *(m_behavior ? m_behavior : m_character->m_behavior); }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class hkbGeneratorTransitionEffect : public hkbNode {
public:
    virtual void update(const hkbContext& context, float timestep);

private:
    enum ChildState : signed char { BLENDING_IN, PLAYING_TRANSITION, BLENDING_OUT };

    void updateInternal(const hkbContext& context);

    hkUint8 precedingElapsedTime[0xbc - sizeof(hkbNode)];
    float m_time;
    float m_duration;
    float m_blendInDuration;
    float m_blendOutDuration;
    hkUint8 precedingUpdateFlag[4];
    hkBool m_updateActiveNodes;
    hkEnum<ChildState, char> m_childState;
};

class hkbGeneratorTransitionEffectUtils {
public:
    static void getCappedBlendInAndBlendOutDuration(const hkbGeneratorTransitionEffect& effect,
                                                    float& blendIn, float& blendOut);
};

// src: PC_PDB_2019 0x1418d33d0
void hkbGeneratorTransitionEffect::update(const hkbContext& context, float timestep)
{
    m_time += timestep;
    const ChildState previousState = m_childState;
    updateInternal(context);

    if (m_duration == 0.0f) {
        if (m_blendInDuration == 0.0f)
            m_childState = PLAYING_TRANSITION;
        else
            m_childState = BLENDING_IN;
    } else {
        float blendIn;
        float blendOut;
        hkbGeneratorTransitionEffectUtils::getCappedBlendInAndBlendOutDuration(*this, blendIn, blendOut);
        hkEnum<ChildState, char> nextState;
        if (m_time < blendIn)
            nextState = BLENDING_IN;
        else
            nextState = blendOut > m_duration - m_time ? BLENDING_OUT : PLAYING_TRANSITION;
        m_childState = hkMath::max2(m_childState, nextState);
    }

    // The context supplies a graph directly or through its character.
    hkbBehaviorGraph& behavior = context.getBehavior();
    behavior.requestUpdateActiveNodes(context, this, (m_childState != previousState) | bool(m_updateActiveNodes));
    m_updateActiveNodes = false;
}
}   // namespace f4m_1418d33d0

// @f4 0x1418d38f0
namespace f4m_1418d38f0 {
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
class hkbGenerator;
class hkbGeneratorTransitionEffect;

class hkbGeneratorSyncInfo {
public:
  hkbGeneratorSyncInfo() throw();
  static void *operator new(size_t n) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  char m_syncPoints[0x80];
  float m_duration, m_localTime, m_playbackSpeed;
  hkInt8 m_numSyncPoints;
  hkBool m_isCyclic, m_isMirrored, m_isAdditive;
  char m_syncPointsOfInterval[0x10];
  float m_fraction;
  float m_nativePlaybackSpeed;
};

class hkbCharacter {
public:
  char state[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

class hkbGeneratorTransitionEffectUtils {
public:
  static void getCappedBlendInAndBlendOutDuration(const hkbGeneratorTransitionEffect &gen, float &blendInDuration,
                                                  float &blendOutDuration) throw();
};

extern hkbNode *FUN_14173d880(const hkbBehaviorGraph *self, hkbNode *nodeTemplate) throw();
extern bool FUN_14173d510(hkbBehaviorGraph *self, float echoDuration, hkbGenerator *generatorTemplate) throw();
extern void FUN_14173d450(hkbBehaviorGraph *self, const hkbContext &context, hkbGenerator *generatorTemplate,
                          float localTime) throw();
extern void FUN_1416550a0(void *dst, const void *src, int n) throw();

class hkbNode {
public:
  virtual void vslot();
  char m_pad0[0x43 - 8];
  hkUint8 m_type;
  char m_pad1[0x78 - 0x44];
  bool isTransitionEffect() const { return m_type >= 48 && m_type < 64; }
};
class hkbGenerator : public hkbNode {
public:
  hkbGeneratorSyncInfo *m_syncInfo;
  hkInt8 m_pad[4];
};
class hkbTransitionEffect : public hkbGenerator {
protected:
  signed char m_selfTransitionMode, m_eventMode, m_defaultEventMode;
  hkReferencedObject *m_patchedBindingInfo;
  hkbGenerator *m_fromGenerator, *m_toGenerator;
};
class hkbGeneratorTransitionEffect : public hkbTransitionEffect {
public:
  virtual void updateSync(const hkbContext &context);

private:
  void updateInternal(const hkbContext &context);
  hkbGenerator *m_transitionGenerator;
  float m_blendInDuration, m_blendOutDuration;
  hkBool m_syncToGeneratorStartTime;
  signed char m_childState[2];
  float m_timeInTransition, m_duration, m_effectiveBlendInDuration, m_effectiveBlendOutDuration;
  signed char m_toGeneratorState;
  hkBool m_echoTransitionGenerator;
  signed char m_toGeneratorSelfTransitionMode;
  hkBool m_justActivated, m_updateActiveNodes;
  signed char m_stage;
  friend class hkbGeneratorTransitionEffectUtils;
};

// src: PC_PDB_2019 0x1418d38f0
void hkbGeneratorTransitionEffect::updateSync(const hkbContext &context) {
  hkbBehaviorGraph *rootBehavior = context.getRootBehavior();
  hkbGenerator *transitionClone = static_cast<hkbGenerator *>(FUN_14173d880(rootBehavior, m_transitionGenerator));
  hkbGeneratorSyncInfo *transitionSync = transitionClone->m_syncInfo;
  if (!m_syncInfo)
    m_syncInfo = new hkbGeneratorSyncInfo();
  hkbGeneratorSyncInfo *syncInfo = m_syncInfo;
  if (transitionSync->m_duration != 0.0f) {
    const float oldDuration = m_duration;
    m_duration = transitionSync->m_duration;
    if (oldDuration != 0.0f && oldDuration != m_duration) {
      const float ratio = m_duration / oldDuration;
      m_timeInTransition *= ratio;
      m_effectiveBlendInDuration *= ratio;
      m_effectiveBlendOutDuration *= ratio;
    }
  }
  if (m_justActivated) {
    m_justActivated = false;
    if (m_echoTransitionGenerator) {
      FUN_14173d510(rootBehavior, m_duration - transitionSync->m_localTime, m_transitionGenerator);
    }
    updateInternal(context);
  }
  if (m_toGeneratorState == 1) {
    float blendIn, blendOut;
    hkbGeneratorTransitionEffectUtils::getCappedBlendInAndBlendOutDuration(*this, blendIn, blendOut);
    bool done = false;
    if (blendOut > 0.0f) {
      hkbGeneratorSyncInfo *toSync;
      if (m_toGenerator->isTransitionEffect())
        toSync = m_toGenerator->m_syncInfo;
      else
        toSync = static_cast<hkbGenerator *>(FUN_14173d880(rootBehavior, m_toGenerator))->m_syncInfo;
      if (toSync->m_duration != 0.0f && toSync->m_isCyclic && m_syncToGeneratorStartTime) {
        const float localTime = hkMath::max2(0.0f, toSync->m_duration - blendOut);
        if (localTime != 0.0f) {
          FUN_14173d450(rootBehavior, context, m_toGenerator, localTime);
          m_toGeneratorState = 3;
          done = true;
        }
      }
    }
    if (!done) {
      m_toGeneratorState = 2;
      m_updateActiveNodes = true;
    }
  }
  FUN_1416550a0(syncInfo, transitionSync, sizeof(hkbGeneratorSyncInfo));
  syncInfo->m_isMirrored = false;
  if (m_stage == 0) {
    syncInfo->m_isAdditive =
        syncInfo->m_isAdditive && static_cast<hkbGenerator *>(FUN_14173d880(rootBehavior, m_fromGenerator))->m_syncInfo->m_isAdditive;
  } else if (m_stage == 2) {
    syncInfo->m_isAdditive =
        syncInfo->m_isAdditive && static_cast<hkbGenerator *>(FUN_14173d880(rootBehavior, m_toGenerator))->m_syncInfo->m_isAdditive;
  }
}
}   // namespace f4m_1418d38f0

// @f4 0x1418d3b50
namespace f4m_1418d3b50 {
uint8_t FUN_1418d3b50(int64_t argument1)
{
  if (((0.0 < *(float *)(argument1 + 0xbc)) &&
      (*(float *)(argument1 + 0xc0) - *(float *)(argument1 + 0xbc) <= 0.0)) &&
     (*(char *)(argument1 + 0xcc) == '\x03')) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_1418d3b50

// @f4 0x1418d3bb0
namespace f4m_1418d3bb0 {
class hkbGeneratorTransitionEffect;

// src: PC_PDB_2019 0x1419bec40
class hkbGeneratorTransitionEffectUtils
{
public:
    static void getCappedBlendInAndBlendOutDuration(const hkbGeneratorTransitionEffect& effect, float& blendInDuration, float& blendOutDuration);
};

// src: Havok (hkEnum<ENUM, STORAGE>)
template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum() {}
    hkEnum(ENUM e) { m_storage = (STORAGE)e; }
    operator ENUM() const { return (ENUM)m_storage; }
    void operator=(ENUM e) { m_storage = (STORAGE)e; }

    STORAGE m_storage;
};

// src: Havok (hkMath::max2)
namespace hkMath
{
    template <typename T1, typename T2>
    inline T1 max2(T1 x, T2 y) { return x > y ? x : (T1)y; }
}

// src: PC_PDB_2019 (hkbGeneratorTransitionEffect, fields this function uses)
class hkbGeneratorTransitionEffect
{
public:
    enum Stage
    {
        STAGE_BLENDING_IN = 0,
        STAGE_PLAYING_TRANSITION_GENERATOR = 1,
        STAGE_BLENDING_OUT = 2
    };

    void SetTimeInTransition(float afTimeInTransition);

    char m_transitionEffectData[0xbc];              // 00 hkbTransitionEffect and the fields before, not used here
    float m_timeInTransition;                       // bc
    float m_duration;                               // c0
    float m_effectiveBlendInDuration;               // c4
    float m_effectiveBlendOutDuration;              // c8
    char m_flags[5];                                // cc
    hkEnum<Stage, signed char> m_stage;             // d1
};

// src: PC_PDB_2019 0x1418d3bb0
void hkbGeneratorTransitionEffect::SetTimeInTransition(float afTimeInTransition)
{
    m_timeInTransition = afTimeInTransition;

    if (m_duration == 0.0f) {
        if (m_effectiveBlendInDuration == 0.0f)
            m_stage = STAGE_PLAYING_TRANSITION_GENERATOR;
        else
            m_stage = STAGE_BLENDING_IN;
        return;
    }

    float blendInDuration;
    float blendOutDuration;
    hkbGeneratorTransitionEffectUtils::getCappedBlendInAndBlendOutDuration(*this, blendInDuration, blendOutDuration);

    hkEnum<Stage, signed char> newStage;
    if (m_timeInTransition < blendInDuration)
        newStage = STAGE_BLENDING_IN;
    else if (m_duration - m_timeInTransition < blendOutDuration)
        newStage = STAGE_BLENDING_OUT;
    else
        newStage = STAGE_PLAYING_TRANSITION_GENERATOR;

    m_stage = hkMath::max2(m_stage, newStage);
}
}   // namespace f4m_1418d3bb0
