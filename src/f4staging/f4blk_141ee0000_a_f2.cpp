// src/f4staging/f4blk_141ee0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eea3d0
namespace f4m_141eea3d0 {
class hkbContext;
class hkbLayer {
public:
    char generatorState[0x38];
    float m_weight;
    void* m_boneWeights;
    float m_fadeInDuration, m_fadeOutDuration;
    int m_onEventId, m_offEventId;
    hkBool m_onByDefault,m_useMotion;
    float initialWeight() const { if (m_onByDefault) return m_weight; return 0.0f; }
};
class hkbLayerGenerator  {
public:
    struct LayerInternalState {
        float m_weight, m_timeElapsed, m_onFraction;
        signed char m_fadingState;
        hkBool m_useMotion, m_syncNextFrame, m_isActive;
    };
    char generatorState[128];
    hkArray<hkbLayer*> m_layers;
    short m_indexOfSyncMasterChild;
    unsigned short m_flags;
    int m_numActiveLayers;
    hkArray<LayerInternalState> m_layerInternalStates;
    virtual void activate(const hkbContext& context);
};

extern void FUN_1416550c0(void*, int, int);

// src: PC_PDB_2019 0x141eea3d0
void hkbLayerGenerator::activate(const hkbContext& context)
{
    const int numLayers = m_layers.getSize();
    m_layerInternalStates.reserveExactly(numLayers);
    m_layerInternalStates.setSize(numLayers);
    FUN_1416550c0(m_layerInternalStates.begin(), 0, numLayers * sizeof(LayerInternalState));
    m_numActiveLayers = 0;
    for (int i = 0; i < numLayers; ++i) {
        m_layerInternalStates[i].m_weight = m_layers[i]->initialWeight();
        m_layerInternalStates[i].m_onFraction = m_layers[i]->m_onByDefault ? 1.0f : 0.0f;
        m_layerInternalStates[i].m_useMotion = m_layers[i]->m_useMotion;
        if (m_layerInternalStates[i].m_weight > 0.0f || i == m_indexOfSyncMasterChild) {
            ++m_numActiveLayers;
            m_layerInternalStates[i].m_syncNextFrame = true;
            m_layerInternalStates[i].m_isActive = true;
        }
    }
}
}   // namespace f4m_141eea3d0

// @f4 0x141eea7c0
namespace f4m_141eea7c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct TimerRecord {
    const char* name;
    unsigned ticks;
};
struct Monitor {
    void* start;
    char* end;
    void* capacity;
    char* limit;
    void timer(const char* name) { timerAt(name,end,limit); }
    void timerAt(const char* name, char* cursor, char* cap) {
        TimerRecord* command = reinterpret_cast<TimerRecord*>(cursor);
        if (cursor < cap) {
            command->name = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            end = reinterpret_cast<char*>(command + 1);
        }
    }
};

class hkbContext;
class hkbNode { public: virtual void update(const hkbContext&, float); };
class hkbBehaviorGraph {
public:
    void requestUpdateActiveNodes(const hkbContext&,hkbNode*,bool);
};
class hkbCharacter { public: char state[128]; hkbBehaviorGraph* m_behaviorGraph; };
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* getRootBehavior() const {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
    }
};
class hkbLayer {
public:
    char generatorState[0x38];
    float m_weight;
    void* m_boneWeights;
    float m_fadeInDuration, m_fadeOutDuration;
    int m_onEventId, m_offEventId;
    hkBool m_onByDefault,m_useMotion;
};
class hkbLayerGenerator : public hkbNode {
public:
    struct LayerInternalState {
        float m_weight, m_timeElapsed, m_onFraction;
        signed char m_fadingState;
        hkBool m_useMotion, m_syncNextFrame, m_isActive;
    };
    char generatorState[128];
    hkArray<hkbLayer*> m_layers;
    short m_indexOfSyncMasterChild;
    unsigned short m_flags;
    int m_numActiveLayers;
    hkArray<LayerInternalState> m_layerInternalStates;
    virtual void update(const hkbContext&,float);
};

// src: PC_PDB_2019 0x141eea7c0
void hkbLayerGenerator::update(const hkbContext& context,float timestep)
{
    static_cast<Monitor*>(TlsGetValue(DAT_145b02f18))->timer("TthkbLayerGenerator::update");
    const int numLayers = m_layers.getSize();
    bool changed = false;
    m_numActiveLayers = 0;
    for (int i = 0; i < numLayers; ++i) {
        LayerInternalState& state = m_layerInternalStates[i];
        bool wasActive = state.m_isActive;
        if (state.m_fadingState) {
            state.m_timeElapsed += timestep;
            if (state.m_fadingState == 1) {
                if (state.m_timeElapsed >= m_layers[i]->m_fadeInDuration) {
                    state.m_weight = m_layers[i]->m_weight;
                    state.m_onFraction = 1;
                    state.m_fadingState = 0;
                    state.m_timeElapsed = 0;
                } else {
                    state.m_onFraction = state.m_timeElapsed / m_layers[i]->m_fadeInDuration;
                    state.m_weight = state.m_onFraction * m_layers[i]->m_weight;
                }
            } else if (state.m_timeElapsed >= m_layers[i]->m_fadeOutDuration) {
                state.m_weight = 0;
                state.m_timeElapsed = 0;
                state.m_onFraction = 0;
                state.m_fadingState = 0;
            } else {
                state.m_onFraction = 1 - state.m_timeElapsed / m_layers[i]->m_fadeOutDuration;
                state.m_weight = state.m_onFraction * m_layers[i]->m_weight;
            }
        } else {
            state.m_weight = m_layers[i]->m_weight * state.m_onFraction;
        }
        bool active = state.m_weight > 0;
        if (i == m_indexOfSyncMasterChild) {
            state.m_syncNextFrame = false;
            ++m_numActiveLayers;
        } else {
            state.m_syncNextFrame = !wasActive && active;
            changed |= active != static_cast<bool>(state.m_isActive);
            state.m_isActive = active;
            m_numActiveLayers += active ? 1 : 0;
        }
        state.m_useMotion = m_layers[i]->m_useMotion;
    }
    if (changed) context.getRootBehavior()->requestUpdateActiveNodes(context,this,true);
    static_cast<Monitor*>(TlsGetValue(DAT_145b02f18))->timer(DAT_142c630d0);
}
}   // namespace f4m_141eea7c0

// @f4 0x141eeadd0
namespace f4m_141eeadd0 {
class hkbCharacter;

class hkbLayer {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* m_generator;
    float m_weight;
};

class hkbGenerator {
public:
    virtual ~hkbGenerator();
    virtual bool isValid(hkbCharacter const* character, hkStringPtr& errorString) const;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

class hkbLayerGenerator : public hkbGenerator {
public:
    virtual bool isValid(hkbCharacter const* character, hkStringPtr& errorString) const;
    hkArray<hkbLayer*> m_layers;
};

extern const char DAT_142e9f988[];

// src: PC_PDB_2019 0x141eeadd0
bool hkbLayerGenerator::isValid(hkbCharacter const* character, hkStringPtr& errorString) const {
    (void)character;
    if (m_layers.getSize() == 0) {
        errorString = "A layer generator must have at least one layer.";
        return false;
    }

    bool atLeastOnePositiveWeight = false;
    for (int i = 0; i < m_layers.getSize(); ++i) {
        hkbLayer* layer = m_layers[i];
        if (!layer || !layer->m_generator) {
            errorString = "One of the layer generator is unspecified";
            return false;
        }
        atLeastOnePositiveWeight |= (layer->m_weight > 0.0f);
    }

    if (!atLeastOnePositiveWeight) {
        errorString = DAT_142e9f988;
    }

    return true;
}
}   // namespace f4m_141eeadd0
