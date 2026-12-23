// src/f4staging/f4blk_141740000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417415d0
namespace f4m_1417415d0 {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacterSetup;
class hkbVariableInfo;
class hkbVariableValueSet;

struct hkbSyncVariableSetup
{
    void setRootBehavior(hkbBehaviorGraph& behavior);
    void setCurrentBehavior(hkbBehaviorGraph& behavior);
    void setCharacterSetup(const hkbCharacterSetup& setup);

    hkbVariableValueSet* m_rootVariableValueSet;
    hkbVariableValueSet* m_characterPropertyValueSet;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    const hkbVariableInfo* m_variableInfos;
    const hkbVariableInfo* m_characterPropertyInfos;
    const hkbVariableInfo* m_rootVariableInfos;
    int m_numVariables;
    int m_numCharacterProperties;
    int m_numRootVariables;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& rootBehavior,
                                                bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& rootBehavior);
};

struct hkbNodeInfo
{
    void* m_nodeTemplate;
    hkbBindable* m_node;
    hkbBehaviorGraph* m_behavior;
};

class hkbCharacter : public hkReferencedObject
{
public:
    unsigned char m_characterData[0x68];
    const hkbCharacterSetup* m_setup;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    mutable hkbBehaviorGraph* m_behavior;
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstancePtr();

    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
};

extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

inline hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return DAT_145b02f18.getData();
}

class hkbBehaviorGraph : public hkbBindable
{
private:
    void copyVariablesToMembersRoot(const hkbContext& context, bool reverse, bool enableOnly);

    unsigned char m_graphData[0xd0];
    const hkArray<hkbNodeInfo*>* m_activeNodes;
    unsigned char m_symbolMaps[0x28];
    hkbVariableValueSet* m_variableValueSet;
};

// src: STRING "TthkbBehaviorGraph::copyVariablesToMembersRoot"
void hkbBehaviorGraph::copyVariablesToMembersRoot(const hkbContext& context, bool reverse, bool enableOnly)
{
    hkMonitorStream* stream = hkMonitorStream::getInstancePtr();
    hkMonitorStream::TimerCommand* command = stream->m_end;
    if (command < stream->m_capacityMinus16) {
        command->m_command = "TthkbBehaviorGraph::copyVariablesToMembersRoot";
        command->m_time0 = static_cast<hkUint32>(__rdtsc());
        stream->m_end = command + 1;
    }

    hkbBehaviorGraph* previousBehavior = context.m_behavior;
    if (m_variableValueSet) {
        hkbSyncVariableSetup setup;
        setup.setRootBehavior(*this);
        setup.setCharacterSetup(*context.m_character->m_setup);
        hkbBehaviorGraph* currentBehavior = 0;
        const int numActiveNodes = m_activeNodes->getSize();
        for (int i = 0; i < numActiveNodes; ++i) {
            const hkbNodeInfo& info = *(*m_activeNodes)[i];
            hkbBindable* node = info.m_node;
            context.m_behavior = info.m_behavior;
            if (info.m_behavior != currentBehavior) {
                currentBehavior = info.m_behavior;
                setup.setCurrentBehavior(*currentBehavior);
            }
            if (enableOnly) {
                node->copyVariableToEnable(setup, *this);
            } else {
                node->copyVariablesToMembers(setup, *this, reverse);
            }
        }
    }
    context.m_behavior = previousBehavior;

    stream = hkMonitorStream::getInstancePtr();
    command = stream->m_end;
    if (command < stream->m_capacityMinus16) {
        command->m_command = "Et";
        command->m_time0 = static_cast<hkUint32>(__rdtsc());
        stream->m_end = command + 1;
    }
}
}   // namespace f4m_1417415d0

// @f4 0x141741b50
namespace f4m_141741b50 {
class hkbNode;

struct hkbNodeInfo140741b50
{
    hkbNode* node;
    char pad08[0x32];
    uint8_t flag;
};

struct hkbActiveNode140741b50
{
    char pad00[0x48];
    hkbNodeInfo140741b50* info;
};

class hkbBehaviorGraph
{
public:
    void deleteNodeClone(hkbNode* node) const;
    void cleanupOrphanedNodes();

private:
    char pad00[0x128];
    hkbActiveNode140741b50** m_nodes;
    int m_numNodes;
};

// src: PC_PDB_2019 0x141741b50
void hkbBehaviorGraph::cleanupOrphanedNodes()
{
    int count = m_numNodes;
    int index = 0;
    if (count > 0)
    {
        do
        {
            hkbNodeInfo140741b50* info = m_nodes[index]->info;
            if (info->flag == 0)
                deleteNodeClone(info->node);
            ++index;
        } while (index < count);
        m_numNodes = 0;
    }
    else
    {
        m_numNodes = index;
    }
}
}   // namespace f4m_141741b50

// @f4 0x141741bd0
namespace f4m_141741bd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
void FUN_141741b50(void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void FUN_141741bd0(Object* apArg1)
{
    FUN_141741b50(apArg1);
    void* value7 = apArg1->me0;
    if (apArg1->me0 != 0)
    {
        Object2* value2 = apArg1->me0;
        int value3 = apArg1->me0->mc;
        apArg1->me0->m8 = 0;
        if (value3 >= 0)
        {
            ((Object3*)DAT_14382a4d0)->vf4(value2->m0, (value3 & 0x3fffffff) * 8);
        }
        value2->m0 = 0;
        value2->mc = 0x80000000;
        Object4* result3 = TlsGetValue(DAT_145b02960);
        result3->m58->vf2(value2, 0x10);
        value7 = value2;
    }
    apArg1->me0 = 0;
}
}   // namespace f4m_141741bd0

// @f4 0x141741fb0
namespace f4m_141741fb0 {
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;

    static inline int convertId(const hkbSymbolIdMap* sourceMap, int id, const hkbSymbolIdMap* targetMap)
    {
        if (sourceMap == targetMap) {
            return id;
        }
        if (sourceMap) {
            id = sourceMap->getExternal(id);
        }
        int mappedId = id;
        if (targetMap) {
            mappedId = targetMap->getInternal(id);
        }
        return mappedId;
    }
};

class hkbVariableInfo;

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
};

class hkbCharacterSetup;

class hkbCharacter : public hkReferencedObject
{
    unsigned char m_unrecoveredCharacterFields[0x68];

public:
    hkRefPtr<hkbCharacterSetup> m_setup;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    const hkbSymbolIdMap* getCharacterPropertyIdMap() const;
};

class hkbBehaviorGraph : public hkReferencedObject
{
    unsigned char m_unrecoveredGraphFields[0xb8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    unsigned char m_unrecoveredLinkFields[0x28];
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    unsigned char m_unrecoveredRuntimeFields[0x68];
    hkArray<int> m_cachedVariableIdMap;
    hkArray<int> m_cachedCharacterPropertyIdMap;
    hkArray<int> m_cachedAttributeIdMap;

    void initCachedIdMaps(hkbCharacter& character, hkbBehaviorGraph& rootBehavior);
};

// src: PC_PDB_2019 0x141741fb0
void hkbBehaviorGraph::initCachedIdMaps(hkbCharacter& character, hkbBehaviorGraph& rootBehavior)
{
    if (!m_data) {
        return;
    }

    const int numVariables = m_data->m_variableInfos.getSize();
    if (numVariables != 0) {
        m_cachedVariableIdMap.reserveExactly((numVariables + 3) & ~3);
        m_cachedVariableIdMap.setSize(numVariables);
        for (int id = 0; id < numVariables; ++id) {
            const int mappedId = hkbSymbolIdMap::convertId(m_variableIdMap, id, rootBehavior.m_variableIdMap);
            m_cachedVariableIdMap[id] = mappedId;
        }
    }

    const int numCharacterProperties = m_data->m_characterPropertyInfos.getSize();
    if (numCharacterProperties != 0) {
        m_cachedCharacterPropertyIdMap.reserveExactly((numCharacterProperties + 3) & ~3);
        m_cachedCharacterPropertyIdMap.setSize(numCharacterProperties);
        for (int id = 0; id < numCharacterProperties; ++id) {
            const int mappedId =
                hkbSymbolIdMap::convertId(m_characterPropertyIdMap, id, character.m_setup->getCharacterPropertyIdMap());
            m_cachedCharacterPropertyIdMap[id] = mappedId;
        }
    }

    const int numAttributes = m_data->m_attributeDefaults.getSize();
    if (numAttributes != 0) {
        m_cachedAttributeIdMap.reserveExactly((numAttributes + 3) & ~3);
        m_cachedAttributeIdMap.setSize(numAttributes);
        for (int id = 0; id < numAttributes; ++id) {
            const int mappedId = hkbSymbolIdMap::convertId(m_attributeIdMap, id, rootBehavior.m_attributeIdMap);
            m_cachedAttributeIdMap[id] = mappedId;
        }
    }
}
}   // namespace f4m_141741fb0
