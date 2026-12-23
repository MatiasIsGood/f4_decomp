// src/f4staging/f4blk_141730000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14173c040
namespace f4m_14173c040 {
class hkbBehaviorGraphData;
class hkbSymbolIdMap;
class hkbVariableValueSet;


class hkbGenerator : public hkReferencedObject
{
protected:
    unsigned char m_nodeData[0x28];
    hkStringPtr m_name;
    unsigned char m_generatorData[0x38];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GlobalTransitionData;

    hkbBehaviorGraph* cloneShallow(hkbGenerator* rootGenerator);
    void setEventIdMap(hkbSymbolIdMap* map);
    void setAttributeIdMap(hkbSymbolIdMap* map);
    void setVariableIdMap(hkbSymbolIdMap* map);
    void setCharacterPropertyIdMap(hkbSymbolIdMap* map);
    void setGlobalTransitionData(GlobalTransitionData* data);

private:
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool cloning);

    typedef hkPointerMap<hkbGenerator*, hkbGenerator*> NodeCloneMap;

    unsigned char m_graphProperties[0x10];
    hkUint8 m_variableMode;
    unsigned char m_graphEvents[0x17];
    const void* m_sharedNodeData;
    unsigned char m_graphVariables[0x18];
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    unsigned char m_activeNodeData[0x10];
    GlobalTransitionData* m_globalTransitionData;
    hkbSymbolIdMap* m_eventIdMap;
    hkbSymbolIdMap* m_attributeIdMap;
    hkbSymbolIdMap* m_variableIdMap;
    hkbSymbolIdMap* m_characterPropertyIdMap;
    hkbVariableValueSet* m_variableValueSet;
    NodeCloneMap* m_nodeTemplateToClone;
    unsigned char m_runtimeData[0x88];
    hkUint16 m_nextUniqueIdForTransitionEffect;
};

// src: shared Havok symbol name
hkbBehaviorGraph* hkbBehaviorGraph::cloneShallow(hkbGenerator* rootGenerator)
{
    hkbBehaviorGraph* clone = new hkbBehaviorGraph(rootGenerator ? rootGenerator : m_rootGenerator.val(), m_data.val(), true);
    clone->m_name.setPointerAligned(m_name.cString());
    clone->m_variableMode = m_variableMode;
    clone->setEventIdMap(m_eventIdMap);
    clone->setAttributeIdMap(m_attributeIdMap);
    clone->setVariableIdMap(m_variableIdMap);
    clone->setCharacterPropertyIdMap(m_characterPropertyIdMap);
    clone->setGlobalTransitionData(m_globalTransitionData);
    clone->m_nextUniqueIdForTransitionEffect = m_nextUniqueIdForTransitionEffect ? 0xfc00 : 0;
    clone->m_sharedNodeData = m_sharedNodeData;
    clone->m_template = this;
    clone->m_nodeTemplateToClone = new NodeCloneMap;
    return clone;
}
}   // namespace f4m_14173c040

// @f4 0x14173c200
namespace f4m_14173c200 {
// hkbBehaviorGraph::cloneDeep, written after the Havok 2014.1.0 SDK headers; private
// stand-ins until the shared headers have these Behavior classes.

class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbSymbolIdMap;
class hkTypeInfoRegistry;
class hkaAnimationBinding;

// src: Havok 2014.1.0 SDK, Common/Base/Reflection/hkClass.h
class hkClass
{
public:
    hkBool isSuperClass(const hkClass& cls) const;
};

extern const hkClass DAT_145b077a0;
extern const hkClass DAT_145b078c0;
extern const hkClass DAT_145b077f0;
extern const hkClass DAT_145b07470;
extern const hkClass DAT_145b07a10;

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkVtableClassRegistry.h
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
    virtual void unknown028() = 0;
    virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
};

extern hkBuiltinTypeRegistry* DAT_145b02b90;

// src: Havok 2014.1.0 SDK, Common/Serialize/Copier/hkObjectCopier.h
class hkObjectCopier
{
public:
    enum ObjectCopierFlagBits
    {
        FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
    };
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Copier/hkDeepCopier.h
namespace hkDeepCopier
{
    void* deepCopy(const void* source, const hkClass& klass,
                          hkPointerMap<const void*, void*, hkContainerHeapAllocator>* copyFromOriginal,
                          hkVtableClassRegistry* vtableClassRegistry, hkTypeInfoRegistry* loadedObjectRegistry,
                          hkFlags<hkObjectCopier::ObjectCopierFlagBits, hkUint32> flags);
}

class hkbNode : public hkReferencedObject
{
public:
    uint64_t unk0x10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    hkStringPtr m_name;
    uint64_t unk0x40;
    uint64_t unk48;
};

class hkbGenerator : public hkbNode
{
public:
    uint64_t unk0x50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    char m_pad[4];
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    hkaDefaultAnimationControl(const hkaAnimationBinding* binding, hkBool startEasedIn, int maxCycles);

    uint64_t unk0x10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    const hkaAnimationBinding* m_binding;
    uint64_t unk0x40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    void setAnimationControl(hkaDefaultAnimationControl* control);

    uint64_t unk0x88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    void setBehavior(hkbBehaviorGraph* behavior);

    uint64_t unk88;
    hkRefPtr<hkbBehaviorGraph> m_behavior;
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbSequence : public hkbGenerator
{
public:
    uint64_t unk0x88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbBehaviorGraph* cloneDeep(bool copyAnimationBindings, bool copyIdMappers, bool copyReferencedBehaviors,
                                hkVtableClassRegistry* vtableClassRegistry, hkTypeInfoRegistry* loadedObjectRegistry,
                                hkbGenerator* replacementRootGenerator,
                                hkPointerMap<hkbBehaviorGraph*, hkbBehaviorGraph*, hkContainerHeapAllocator>*
                                    behaviorToCloneMap);

    void setEventIdMap(hkbSymbolIdMap* map);
    void setAttributeIdMap(hkbSymbolIdMap* map);
    void setVariableIdMap(hkbSymbolIdMap* map);
    void setCharacterPropertyIdMap(hkbSymbolIdMap* map);

private:
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool isTemplate);

public:
    hkEnum<signed char, signed char> m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    hkRefPtr<hkReferencedObject> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    void* m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<void*> m_recentlyCreatedClones;
    void* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<short> m_intermediateOutputSizes;
    hkArray<void*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
    hkArray<int> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int> m_internalToRootAttributeIdMap;
    hkUint16 m_nextUniqueId;
    hkBool m_isActive;
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

// src: PC_PDB_2019 0x14173c200
hkbBehaviorGraph* hkbBehaviorGraph::cloneDeep(
    bool copyAnimationBindings, bool copyIdMappers, bool copyReferencedBehaviors,
    hkVtableClassRegistry* vtableClassRegistry, hkTypeInfoRegistry* loadedObjectRegistry,
    hkbGenerator* replacementRootGenerator,
    hkPointerMap<hkbBehaviorGraph*, hkbBehaviorGraph*, hkContainerHeapAllocator>* behaviorToCloneMap)
{
    if (!vtableClassRegistry)
        vtableClassRegistry = DAT_145b02b90->getVtableClassRegistry();
    if (!loadedObjectRegistry)
        loadedObjectRegistry = DAT_145b02b90->getTypeInfoRegistry();

    if (!replacementRootGenerator)
        replacementRootGenerator = m_rootGenerator;

    hkPointerMap<const void*, void*, hkContainerHeapAllocator> copyFromOriginal;
    hkPointerMap<hkbBehaviorGraph*, hkbBehaviorGraph*, hkContainerHeapAllocator> _behaviorToCloneMap;
    if (!behaviorToCloneMap)
        behaviorToCloneMap = &_behaviorToCloneMap;

    hkbBehaviorGraph* existing = behaviorToCloneMap->getWithDefault(this, 0);
    if (existing)
        return existing;

    hkbGenerator* rootClone = static_cast<hkbGenerator*>(
        hkDeepCopier::deepCopy(replacementRootGenerator, DAT_145b077a0, &copyFromOriginal, vtableClassRegistry,
                               loadedObjectRegistry, hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED));

    typedef hkPointerMap<const void*, void*, hkContainerHeapAllocator> CopyMap;
    for (CopyMap::Iterator it = copyFromOriginal.getIterator(); copyFromOriginal.isValid(it);
         it = copyFromOriginal.getNext(it)) {
        const void* original = copyFromOriginal.getKey(it);
        const hkClass* klass = vtableClassRegistry->getClassFromVirtualInstance(original);
        if (!klass)
            continue;

        if (copyAnimationBindings && DAT_145b078c0.isSuperClass(*klass)) {
            const hkbClipGenerator* originalClip = static_cast<const hkbClipGenerator*>(original);
            const hkaDefaultAnimationControl* originalControl = originalClip->m_animationControl;
            if (originalControl) {
                hkbClipGenerator* clip = static_cast<hkbClipGenerator*>(copyFromOriginal.getValue(it));
                hkaDefaultAnimationControl* control =
                    new hkaDefaultAnimationControl(originalControl->m_binding, true, -1);
                clip->setAnimationControl(control);
                control->removeReference();
            }
        }
        else if (copyReferencedBehaviors && DAT_145b077f0.isSuperClass(*klass)) {
            const hkbBehaviorReferenceGenerator* originalRef =
                static_cast<const hkbBehaviorReferenceGenerator*>(original);
            if (originalRef->m_behavior) {
                hkbBehaviorReferenceGenerator* ref =
                    static_cast<hkbBehaviorReferenceGenerator*>(copyFromOriginal.getValue(it));
                hkbBehaviorGraph* behavior = behaviorToCloneMap->getWithDefault(originalRef->m_behavior, 0);
                if (!behavior) {
                    behavior = originalRef->m_behavior->cloneDeep(copyAnimationBindings, copyIdMappers,
                                                                  copyReferencedBehaviors, vtableClassRegistry,
                                                                  loadedObjectRegistry, 0, behaviorToCloneMap);
                    behaviorToCloneMap->insert(originalRef->m_behavior, behavior);
                    ref->setBehavior(behavior);
                    behavior->removeReference();
                }
                else {
                    ref->setBehavior(behavior);
                }
            }
        }
        else if (copyIdMappers && DAT_145b07470.isSuperClass(*klass)) {
            const hkbBehaviorGraph* originalGraph = static_cast<const hkbBehaviorGraph*>(original);
            if (originalGraph) {
                hkbBehaviorGraph* graph = static_cast<hkbBehaviorGraph*>(copyFromOriginal.getValue(it));
                graph->setEventIdMap(originalGraph->m_eventIdMap);
                graph->setAttributeIdMap(originalGraph->m_attributeIdMap);
                graph->setVariableIdMap(originalGraph->m_variableIdMap);
            }
        }
        else if (DAT_145b07a10.isSuperClass(*klass)) {
            const hkbSequence* originalSequence = static_cast<const hkbSequence*>(original);
            if (originalSequence) {
                hkbSequence* sequence = static_cast<hkbSequence*>(copyFromOriginal.getValue(it));
                sequence->m_eventIdMap = originalSequence->m_eventIdMap.val();
                sequence->m_variableIdMap = originalSequence->m_variableIdMap.val();
            }
        }
    }

    hkbBehaviorGraph* clone = new hkbBehaviorGraph(rootClone, m_data, true);
    clone->m_rootGeneratorClone = rootClone;
    rootClone->removeReference();
    clone->m_name = m_name;
    clone->m_variableMode = m_variableMode;
    if (copyIdMappers) {
        clone->setEventIdMap(m_eventIdMap);
        clone->setAttributeIdMap(m_attributeIdMap);
        clone->setVariableIdMap(m_variableIdMap);
        clone->setCharacterPropertyIdMap(m_characterPropertyIdMap);
    }
    behaviorToCloneMap->insert(this, clone);
    return clone;
}
}   // namespace f4m_14173c200

// @f4 0x14173c880
namespace f4m_14173c880 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142dc3288[];
extern const char DAT_142dc32a0[];
extern const char DAT_142dba830[];

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    void timerBeginList(const char* command, const char* firstTimer)
    {
        TimerBeginListCommand* timer = reinterpret_cast<TimerBeginListCommand*>(m_end);
        if (m_end < m_capacityEnd) {
            timer->m_command = command;
            timer->m_name = firstTimer;
            timer->m_time0 = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

    void addTimerCommand(const char* command)
    {
        TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
        if (m_end < m_capacityEnd) {
            timer->m_command = command;
            timer->m_time0 = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    struct TimerBeginListCommand : TimerCommand
    {
        const char* m_name;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityEnd;
};

class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;
struct hkbNodeInfo;

class hkbBehaviorGraph
{
public:
    class GenerateWorkingData
    {
    public:
        GenerateWorkingData(hkbBehaviorGraph* graph, const hkbContext* context, hkbGeneratorOutput* output)
            : m_behavior(graph), m_context(context), m_output(output), m_activeNodes(0), m_outputBuffer(0),
              m_firstNodeIndex(0), m_lastNodeIndex(-1)
        {
            _mm_store_si128(reinterpret_cast<__m128i*>(&m_temporaryOutputs), _mm_setzero_si128());
        }

    private:
        struct TemporaryOutputs
        {
            hkbGeneratorOutput* m_output;
            float* m_nodeTimesteps;
        };

        hkPointerMap<hkbGenerator*, hkbGeneratorOutput*> m_nodeOutputs;
        hkbBehaviorGraph* m_behavior;
        const hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        hkArray<hkbNodeInfo*>* m_activeNodes;
        __declspec(align(16)) TemporaryOutputs m_temporaryOutputs;
        hkbGeneratorOutput* m_outputBuffer;
    public:
        float m_timeOffset;
    private:
        int m_firstNodeIndex;
        short m_lastNodeIndex;
    public:
        bool m_expandPartialPose;
        bool m_generateOnCpu;
    };

    void generate(const hkbContext& context, hkbGeneratorOutput& output, bool expandPartialPose, float timeOffset,
                  bool updateActiveNodes);
    void preGenerate(GenerateWorkingData& data, bool updateActiveNodes, bool setupCpuGenerate);
    void generateInternal(GenerateWorkingData& data);
    void postGenerate(GenerateWorkingData& data);
};

// src: PC_PDB_2019 0x14173c880
void hkbBehaviorGraph::generate(const hkbContext& context, hkbGeneratorOutput& output, bool expandPartialPose,
                                float timeOffset, bool updateActiveNodes)
{
    hkMonitorStream::getInstance().timerBeginList("LthkbBehaviorGraph::generate", "StpreGenerate");
    GenerateWorkingData data(this, &context, &output);
    data.m_timeOffset = timeOffset;
    data.m_generateOnCpu = true;
    data.m_expandPartialPose = expandPartialPose;
    preGenerate(data, updateActiveNodes, true);
    hkMonitorStream::getInstance().addTimerCommand(DAT_142dc3288);
    generateInternal(data);
    hkMonitorStream::getInstance().addTimerCommand(DAT_142dc32a0);
    postGenerate(data);
    hkMonitorStream::getInstance().addTimerCommand(DAT_142dba830);
}
}   // namespace f4m_14173c880
