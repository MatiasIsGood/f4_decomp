// src/f4staging/f4blk_1418c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1418c2ba0
namespace f4m_1418c2ba0 {
// src: PC_PDB_2019 0x1418c2ba0

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkStringMap {
public:
    uint8_t m_unk00[0x18];
};

class hkbSymbolLinker {};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbAnimationBindingSet;

class hkbBehaviorGraph {
public:
    class GlobalTransitionData {};

    uint8_t m_unk00[0x1ab];
    bool m_isLinked;

    void setGlobalTransitionData(GlobalTransitionData* data);
    void initializeGlobalTransitionData();
    void computeUniqueNodeIds(int& startId);
};

class hkbCharacterSetup {
public:
    uint8_t m_unk00[0x38];
    void* m_animationBindingSet;
};

class hkbCharacter {
public:
    uint8_t m_unk00[0x78];
    hkbCharacterSetup* m_setup;
    uint8_t m_unk80[0x10];
    void* m_animationBindingSet;

    hkbAnimationBindingSet* accessAnimationBindingSet();
    const void* getAnimationBindingSet() const {
        return m_animationBindingSet ? m_animationBindingSet : (m_setup ? m_setup->m_animationBindingSet : 0);
    }
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behaviorGraph;
    uint8_t m_unk10[0x50];

    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();
};

class hkbBehaviorLinkingUtils {
public:
    static void unlinkCharacterAndBehaviors(hkbCharacter& character, hkbBehaviorGraph* behavior);
    static void linkCharacterAndBehaviors(hkbCharacter& character, hkbBehaviorGraph* behavior, hkbSymbolLinker* l1, hkbSymbolLinker* l2, hkbSymbolLinker* l3, hkbSymbolLinker* l4);
    static void precomputeNodeTemplates(hkbContext& context, hkbBehaviorGraph* behavior);
    static void convertAnnotationsToTriggers(hkbAnimationBindingSet* bindingSet, const hkStringMap<int>& eventMap);
    static void convertAnnotationsToTriggers(hkbBehaviorGraph& behavior, const hkStringMap<int>& eventMap);
};

class hkbWorldListener {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void behaviorLinkedCallback(hkbCharacter* character, hkbBehaviorGraph* behavior) = 0;
};

class hkbWorld {
public:
    uint8_t m_unk00[0x30];
    hkArray<hkbWorldListener*> m_listeners;
    hkbSymbolLinker m_eventLinker;
    uint8_t m_unk41[0x0f];
    hkStringMap<int> m_eventMap;
    hkbSymbolLinker m_variableLinker;
    uint8_t m_unk69[0x27];
    hkbSymbolLinker m_attributeLinker;
    uint8_t m_unk91[0x27];
    hkbSymbolLinker m_characterPropertyLinker;

    void link(hkbCharacter* character, hkbBehaviorGraph* behavior);
};

void hkbWorld::link(hkbCharacter* character, hkbBehaviorGraph* behavior) {
    if (!behavior) {
        return;
    }
    if (behavior->m_isLinked) {
        hkbBehaviorLinkingUtils::unlinkCharacterAndBehaviors(*character, behavior);
    }
    hkbBehaviorLinkingUtils::linkCharacterAndBehaviors(*character, behavior, &m_attributeLinker, &m_variableLinker, &m_eventLinker, &m_characterPropertyLinker);
    behavior->setGlobalTransitionData(0);
    behavior->initializeGlobalTransitionData();
    int uniqueId = 0;
    behavior->computeUniqueNodeIds(uniqueId);
    {
        hkbContext context(character, 0, 0);
        context.m_behaviorGraph = behavior;
        hkbBehaviorLinkingUtils::precomputeNodeTemplates(context, behavior);
        if (character->getAnimationBindingSet()) {
            hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(character->accessAnimationBindingSet(), m_eventMap);
        }
        hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(*behavior, m_eventMap);
    }
    for (int i = 0; i < m_listeners.getSize(); ++i) {
        m_listeners[i]->behaviorLinkedCallback(character, behavior);
    }
}
}   // namespace f4m_1418c2ba0

// @f4 0x1418c2e00
#pragma push_macro("s_alloc")
#pragma push_macro("s_memoryRouter")
namespace f4m_1418c2e00 {
#define s_memoryRouter DAT_145b02960
#define s_alloc DAT_14382a4d0
#undef s_alloc
#undef s_memoryRouter

// src: PC_PDB_2019 hkLocalArray
template <class T> class hkLocalArray : public hkArray<T>
{
  public:
    T *m_localMemory;
    int m_initialCapacity;
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
// src: PC_PDB_2019 hkBitFieldStorage
template <class Array> struct hkBitFieldStorage
{
    Array m_words;
    int m_numBits;
    __forceinline hkBitFieldStorage() : m_numBits(0)
    {
    }
};
// src: PC_PDB_2019 hkBitFieldBase
template <class Storage> class hkBitFieldBase
{
  public:
    Storage m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int>>>
{
};
class hkbSceneModifier;
class hkbWorldListener;
class hkbUnloadedAnimationListener;
class hkbWorld;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbNode;
enum hkbNodeType : int;
class hkbAttachmentManager;
class hkbPhysicsInterface;
class hkbSharedEventQueue;
class hkbEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbNodeInternalStateInfo;
// src: PC_PDB_2019 hkbContext
class hkbContext
{
  public:
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    hkbBehaviorGraph *m_behavior;
    const hkPointerMap<const hkbNode *, int> *m_nodeToIndexMap;
    hkbEventQueue *m_eventQueue;
    hkbSharedEventQueue *m_sharedEventQueue;
    hkbGeneratorOutputListener *m_generatorOutputListener;
    hkbSyncVariableSetup *m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<short, const hkbNodeInternalStateInfo *> *m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager *m_attachmentManager;
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *);
};
// src: PC_PDB_2019 hkbGeneratorOutput
class hkbGeneratorOutput
{
  public:
    struct Tracks;
    struct OutputSetup
    {
        OutputSetup(const OutputSetup &);
        int m_numBones, m_numRagdollBones, m_numAttributes, m_numHands, m_numFloatSlots, m_numTracks;
        hkBitField m_enabledTracks;
        __forceinline OutputSetup()
            : m_numBones(1), m_numRagdollBones(0), m_numAttributes(0), m_numHands(0), m_numFloatSlots(0),
              m_numTracks(21)
        {
        }
    };
    Tracks *m_tracks;
    bool m_deleteTracks;
    hkbGeneratorOutput(const OutputSetup &);
};
// src: PC_PDB_2019 hkbShapeSetup
struct hkbShapeSetup
{
  public:
    enum Type : int;
    float m_capsuleHeight;
    float m_capsuleRadius;
    hkStringPtr m_fileName;
    hkEnum<Type, hkInt8> m_type;
};
static_assert(sizeof(hkbShapeSetup) == 24, "hkbShapeSetup layout");
// src: PC_PDB_2019 hkbRigidBodySetup
struct hkbRigidBodySetup
{
  public:
    enum Type : int;
    unsigned int m_collisionFilterInfo;
    hkEnum<Type, hkInt8> m_type;
    hkbShapeSetup m_shapeSetup;
};
static_assert(sizeof(hkbRigidBodySetup) == 32, "hkbRigidBodySetup layout");
// src: PC_PDB_2019 hkbCharacterControllerSetup
struct hkbCharacterControllerSetup
{
  public:
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
};
static_assert(sizeof(hkbCharacterControllerSetup) == 40, "hkbCharacterControllerSetup layout");
// src: PC_PDB_2019 hkbAssetBundleStringData
struct hkbAssetBundleStringData
{
  public:
    hkStringPtr m_bundleName;
    hkArray<hkStringPtr> m_assetNames;
};
static_assert(sizeof(hkbAssetBundleStringData) == 24, "hkbAssetBundleStringData layout");
// src: PC_PDB_2019 hkbCharacterStringData
class hkbCharacterStringData : public hkReferencedObject
{
  public:
    struct FileNameMeshNamePair;
    virtual ~hkbCharacterStringData();
    hkArray<FileNameMeshNamePair> m_skinNames;
    hkArray<FileNameMeshNamePair> m_boneAttachmentNames;
    hkArray<hkbAssetBundleStringData> m_animationBundleNameData;
    hkArray<hkbAssetBundleStringData> m_animationBundleFilenameData;
    hkArray<hkStringPtr> m_characterPropertyNames;
    hkArray<hkStringPtr> m_retargetingSkeletonMapperFilenames;
    hkArray<hkStringPtr> m_lodNames;
    hkArray<hkStringPtr> m_mirroredSyncPointSubstringsA;
    hkArray<hkStringPtr> m_mirroredSyncPointSubstringsB;
    hkStringPtr m_name;
    hkStringPtr m_rigName;
    hkStringPtr m_ragdollName;
    hkStringPtr m_behaviorFilename;
    hkStringPtr m_luaScriptOnCharacterActivated;
    hkStringPtr m_luaScriptOnCharacterDeactivated;
    hkArray<hkStringPtr> m_luaFiles;
};
static_assert(sizeof(hkbCharacterStringData) == 224, "hkbCharacterStringData layout");
// src: PC_PDB_2019 hkbCharacterData
class hkbCharacterData : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterData();
    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<struct hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<class hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<class hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<class hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<class hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<short> m_boneAttachmentBoneIndices;
    hkArray<hkMatrix4f> m_boneAttachmentTransforms;
    float m_scale;
    short m_numHands;
    short m_numFloatSlots;
};
static_assert(sizeof(hkbCharacterData) == 240, "hkbCharacterData layout");
// src: PC_PDB_2019 hkbAnimationBindingSet
class hkbAnimationBindingSet : public hkReferencedObject
{
  public:
    virtual ~hkbAnimationBindingSet();
    hkArray<class hkbAnimationBindingWithTriggers *> m_bindings;
    hkArray<hkRefPtr<class hkbAssetBundle>> m_assetBundles;
};
static_assert(sizeof(hkbAnimationBindingSet) == 48, "hkbAnimationBindingSet layout");
// src: PC_PDB_2019 hkbCharacterSetup
class hkbCharacterSetup : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterSetup();
    hkArray<hkRefPtr<const class hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const class hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<class hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<class hkbSymbolIdMap> m_characterPropertyIdMap;
    class hkCriticalSection *m_criticalSection;
};
static_assert(sizeof(hkbCharacterSetup) == 104, "hkbCharacterSetup layout");
// src: PC_PDB_2019 hkbBindable
class hkbBindable : public hkReferencedObject
{
  public:
    virtual ~hkbBindable();
    hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};
static_assert(sizeof(hkbBindable) == 48, "hkbBindable layout");
// src: PC_PDB_2019 hkbNode
class hkbNode : public hkbBindable
{
  public:
    enum CloneState : int;
    virtual ~hkbNode();
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    class hkbNodeInfo *m_nodeInfo;
};
static_assert(sizeof(hkbNode) == 80, "hkbNode layout");
// src: PC_PDB_2019 hkbGeneratorPartitionInfo
struct hkbGeneratorPartitionInfo
{
  public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask;
    int m_numBones;
};
static_assert(sizeof(hkbGeneratorPartitionInfo) == 40, "hkbGeneratorPartitionInfo layout");
// src: PC_PDB_2019 hkbGenerator
class hkbGenerator : public hkbNode
{
  public:
    virtual ~hkbGenerator();
    hkbGeneratorPartitionInfo m_partitionInfo;
    class hkbGeneratorSyncInfo *m_syncInfo;
    char m_pad[4];
};
static_assert(sizeof(hkbGenerator) == 136, "hkbGenerator layout");
// src: PC_PDB_2019 hkbBehaviorGraph
class hkbBehaviorGraph : public hkbGenerator
{
  public:
    enum VariableMode : int;
    struct GlobalTransitionData;
    struct __declspec(align(16)) GenerateWorkingData
    {
        hkPointerMap<hkbNode *, hkbGeneratorOutput *> m_nodeToOutputMap;
        hkbBehaviorGraph &m_behaviorGraph;
        const hkbContext &m_context;
        hkbGeneratorOutput &m_output;
        hkVector4f *m_outputTracksBuffer;
        unsigned int *m_outputTracksBufferOffset;
        float *m_timeOffsets;
        GenerateWorkingData *m_nextData;
        float m_timeOffset;
        int m_nodeIndex;
        short m_currentSpuPartitionIndex;
        bool m_setCharacterPose;
        bool m_initAtStartUp;
        __forceinline GenerateWorkingData(hkbBehaviorGraph &behaviorGraph, const hkbContext &context,
                                          hkbGeneratorOutput &output)
            : m_behaviorGraph(behaviorGraph), m_context(context), m_output(output), m_outputTracksBuffer(0),
              m_outputTracksBufferOffset(0), m_timeOffsets(0), m_nextData(0), m_timeOffset(0), m_nodeIndex(0),
              m_currentSpuPartitionIndex(-1), m_setCharacterPose(true), m_initAtStartUp(true)
        {
        }
    };
    virtual ~hkbBehaviorGraph();
    hkEnum<VariableMode, hkInt8> m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkUint16, class hkbStateMachine *> *m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    class hkPseudoRandomGenerator *m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<class hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator *m_rootGeneratorClone;
    hkArray<hkbNodeInfo *> *m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap, m_attributeIdMap, m_variableIdMap, m_characterPropertyIdMap;
    hkbVariableValueSet *m_variableValueSet;
    hkPointerMap<hkbNode *, hkbNode *> *m_nodeTemplateToCloneMap;
    hkPointerMap<class hkbStateListener *, hkbStateListener *> *m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode *> m_recentlyCreatedClones;
    class hkbNodePartitionInfo *m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<short> m_intermediateOutputSizes;
    hkArray<class hkbGenerateNodesJob *> m_jobs;
    hkArray<void *> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap, m_internalToCharacterCharacterPropertyIdMap,
        m_internalToRootAttributeIdMap;
    hkUint16 m_nextUniqueId;
    hkBool m_isActive, m_isLinked, m_updateActiveNodes, m_updateActiveNodesForEnable, m_checkNodeValidity,
        m_stateOrTransitionChanged;
};
// src: PC_PDB_2019 hkbCharacter
class hkbCharacter : public hkReferencedObject
{
  public:
    virtual ~hkbCharacter();
    hkArray<hkbCharacter *> m_nearbyCharacters;
    hkUint64 m_userData;
    short m_currentLod, m_numTracksInLod;
    hkbGeneratorOutput *m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<class hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<class hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<class hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<class hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<class hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<class hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<class hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    class hkbSpatialQueryInterface *m_spatialQueryInterface;
    hkbWorld *m_world;
    hkArray<class hkaBoneAttachment *> m_boneAttachments;
    hkbEventQueue *m_eventQueue;
    void *m_characterLuaState;
    class hkbProjectAssetManager *m_assetManager;
    int m_capabilities, m_effectiveCapabilities;
    __forceinline hkbAnimationBindingSet *getAnimationBindingSet() const
    {
        if (m_animationBindingSet)
            return m_animationBindingSet;
        return m_setup ? m_setup->m_animationBindingSet.val() : 0;
    }
    __forceinline hkbGeneratorOutput::OutputSetup getOutputSetup() const
    {
        hkbGeneratorOutput::OutputSetup setup;
        getOutputSetupInternal(setup);
        return setup;
    }

  private:
    friend class hkbWorld;
    void getOutputSetupInternal(hkbGeneratorOutput::OutputSetup &) const;
};
struct hkStringMapOperations
{
};
template <class Operations, class Allocator> class hkCachedHashMap
{
  public:
    struct Elem;
    Elem *m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
    hkCachedHashMap(Operations operations = Operations());
    ~hkCachedHashMap();
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Allocator>
{
};

class hkbSymbolLinker
{
  public:
    hkArray<hkStringPtr> m_symbols;
    hkStringMap<int> m_symbolToId;
};
namespace hkbWorldEnums
{
enum SimulationState : int;
enum AccumulateMotionState : int;
}; // namespace hkbWorldEnums
class hkbWorld : public hkReferencedObject
{
  public:
    enum MultithreadingStage : int;
    struct StepWorkingData
    {
        hkbContext *m_contexts;
        hkbGeneratorOutput *m_generatorOutputs;
        hkbBehaviorGraph::GenerateWorkingData *m_generateWorkingData;
        int m_numCharacters;
        float m_deltaTime;
        __forceinline void *operator new(hk_size_t n)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc((int)n);
        }
    };
    virtual ~hkbWorld();
    hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator> m_sceneModifiers;
    hkArray<hkbCharacter *, hkContainerHeapAllocator> m_characters;
    hkArray<hkbWorldListener *, hkContainerHeapAllocator> m_listeners;
    hkbSymbolLinker m_eventLinker;
    hkbSymbolLinker m_variableLinker;
    hkbSymbolLinker m_attributeLinker;
    hkbSymbolLinker m_characterPropertyLinker;
    hkVector4f m_up;
    hkbAttachmentManager *m_attachmentManager;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    StepWorkingData *m_workingData;
    hkCriticalSection *m_notifyListenersCriticalSection;
    hkbSharedEventQueue *m_sharedEventQueue;
    hkBool m_enableMultithreadedUpdate;
    hkEnum<MultithreadingStage, signed char> m_multithreadingStage;
    hkBool m_isMultithreading;
    int m_scriptDebuggerPort;
    hkRefPtr<hkbUnloadedAnimationListener> m_unloadedAnimationListener;
    float m_baseTimestep;
    float m_previousTimestep;
    hkEnum<hkbWorldEnums::SimulationState, unsigned char> m_simulationState;
    hkEnum<hkbWorldEnums::AccumulateMotionState, unsigned char> m_accumulateMotionState;

  protected:
    void allocateWorkingData(float deltaTime);
};
static_assert(sizeof(hkbWorld) == 320, "world layout");
static_assert(sizeof(hkbCharacter) == 216, "character layout");
static_assert(sizeof(hkbBehaviorGraph) == 432, "behavior graph layout");
static_assert(sizeof(hkbBehaviorGraph::GenerateWorkingData) == 96, "graph workspace layout");
static_assert(sizeof(hkbContext) == 96, "context layout");
static_assert(sizeof(hkbGeneratorOutput) == 16, "output layout");
static_assert(sizeof(hkbGeneratorOutput::OutputSetup) == 48, "output setup layout");
static_assert(sizeof(hkbWorld::StepWorkingData) == 32, "step workspace layout");
// src: PC_PDB_2019 0x1418c2e00
void hkbWorld::allocateWorkingData(float deltaTime)
{
    hkLocalArray<hkbCharacter *> activeCharacters(m_characters.getSize());
    if (m_simulationState.val() != 1 && m_simulationState.val() != 3)
    {
        for (int i = 0; i < m_characters.getSize(); ++i)
        {
            hkbCharacter *character = m_characters[i];
            const hkRefPtr<hkbCharacterSetup> &characterSetup = character->m_setup;
            if (character->m_behaviorGraph && characterSetup->m_animationSkeleton &&
                character->m_behaviorGraph->m_isActive)
            {
                const hkbCharacterStringData *strings = characterSetup->m_data->m_stringData;
                if (strings->m_animationBundleNameData.getSize() == 0 ||
                    strings->m_animationBundleNameData[0].m_assetNames.getSize() == 0 ||
                    character->getAnimationBindingSet()->m_bindings.getSize() != 0)
                {
                    activeCharacters.pushBack(m_characters[i]);
                }
            }
        }
    }
    m_workingData = new StepWorkingData;
    m_workingData->m_numCharacters = activeCharacters.getSize();
    m_workingData->m_deltaTime = deltaTime;
    if (m_workingData->m_numCharacters != 0)
    {
        m_workingData->m_contexts = hkAllocateChunk<hkbContext>(activeCharacters.getSize(), HK_MEMORY_CLASS_BEHAVIOR);
        for (int i = 0; i < activeCharacters.getSize(); ++i)
        {
            new (&m_workingData->m_contexts[i])
                hkbContext(activeCharacters[i], m_physicsInterface, m_attachmentManager);
            m_workingData->m_contexts[i].m_sharedEventQueue = m_sharedEventQueue;
        }
        m_workingData->m_generatorOutputs =
            hkAllocateChunk<hkbGeneratorOutput>(activeCharacters.getSize(), HK_MEMORY_CLASS_BEHAVIOR);
        for (int i = 0; i < activeCharacters.getSize(); ++i)
        {
            hkbGeneratorOutput::OutputSetup setup = activeCharacters[i]->getOutputSetup();
            new (&m_workingData->m_generatorOutputs[i]) hkbGeneratorOutput(setup);
        }
        m_workingData->m_generateWorkingData = hkAllocateChunk<hkbBehaviorGraph::GenerateWorkingData>(
            activeCharacters.getSize(), HK_MEMORY_CLASS_BEHAVIOR);
        for (int i = 0; i < activeCharacters.getSize(); ++i)
        {
            new (&m_workingData->m_generateWorkingData[i]) hkbBehaviorGraph::GenerateWorkingData(
                *activeCharacters[i]->m_behaviorGraph, m_workingData->m_contexts[i],
                m_workingData->m_generatorOutputs[i]);
            m_workingData->m_generateWorkingData[i].m_setCharacterPose = false;
        }
    }
}
}   // namespace f4m_1418c2e00
#pragma pop_macro("s_alloc")
#pragma pop_macro("s_memoryRouter")
