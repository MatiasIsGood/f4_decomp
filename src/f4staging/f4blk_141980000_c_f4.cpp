// src/f4staging/f4blk_141980000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14198c940
namespace f4m_14198c940 {
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct NodeInfoAllocator {
    hkMemoryAllocator& get(const void*) const { return DAT_14382a4c8; }
};
class hkbCondition : public hkReferencedObject {
public:
    virtual bool isTrue() const;
    virtual bool requiresLua() const;
};
struct TransitionInfo {
    char intervalsAndEffect[40];
    hkbCondition* m_condition;
    char eventsAndFlags[24];
};
struct TransitionInfoArray : hkReferencedObject {
    hkArray<TransitionInfo> m_transitions;
};
struct StateInfo {
    char eventProperties[80];
    TransitionInfoArray* m_transitions;
};
struct hkbNode {
    char attributes[67];
    unsigned char m_type;
};
struct hkbStateMachine : hkbNode {
    char machineProperties[140];
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
};
struct NodeBehaviorPair {
    hkbNode* m_node;
    void* m_behavior;
};
struct CharacterStringData {
    char characterNames[208];
    hkArray<hkStringPtr> m_luaFiles;
};
struct CharacterData {
    char characterInfo[176];
    CharacterStringData* m_stringData;
};
struct CharacterSetup {
    char skeletonAndAnimation[64];
    CharacterData* m_data;
};
struct hkbBehaviorGraph : hkbNode {};
extern void FUN_1418821c0(hkbNode*, const hkbBehaviorGraph*, int, void*);
extern void* FUN_1419f7c70();
class hkbCharacter {
    char drivers[120];
    CharacterSetup* m_setup;
    hkbBehaviorGraph* m_behaviorGraph;
    char worldAndAssets[56];
    void* m_characterLuaState;
    void initScriptFiles();
public:
    void initializeLua();
};
static __forceinline bool hkbCharacter_hasScriptConditional(const hkArray<TransitionInfo>* transitionInfos) {
    if (transitionInfos) {
        for (int i = 0; i < transitionInfos->getSize(); ++i) {
            hkbCondition* condition = (*transitionInfos)[i].m_condition;
            if (condition && condition->requiresLua()) return true;
        }
    }
    return false;
}
// src: PC_PDB_2019 0x14198c940
void hkbCharacter::initializeLua() {
    if (m_characterLuaState) return;
    hkBool hasFiles = m_setup && m_setup->m_data && m_setup->m_data->m_stringData &&
        m_setup->m_data->m_stringData->m_luaFiles.getSize() > 0;
    hkBool needsLua = hasFiles;
    if (!needsLua && m_behaviorGraph) {
        hkArray<NodeBehaviorPair, NodeInfoAllocator> nodeInfos;
        FUN_1418821c0(m_behaviorGraph, m_behaviorGraph, 4, &nodeInfos);
        for (int i = 0; i < nodeInfos.getSize() && !needsLua; ++i) {
            hkbNode* node = nodeInfos[i].m_node;
            if (node->m_type == 9) needsLua = true;
            else if (node->m_type == 8) {
                hkbStateMachine* machine = static_cast<hkbStateMachine*>(node);
                needsLua = machine->m_wildcardTransitions &&
                    hkbCharacter_hasScriptConditional(&machine->m_wildcardTransitions->m_transitions);
                for (int j = 0; j < machine->m_states.getSize() && !needsLua; ++j) {
                    TransitionInfoArray* transitions = machine->m_states[j]->m_transitions;
                    if (transitions)
                        needsLua = hkbCharacter_hasScriptConditional(&transitions->m_transitions);
                }
            }
        }
    }
    if (needsLua) m_characterLuaState = FUN_1419f7c70();
    if (m_characterLuaState && hasFiles) initScriptFiles();
}
}   // namespace f4m_14198c940

// @f4 0x14198ce50
namespace f4m_14198ce50 {
class Dummy;
struct hkStringMapOperations {};
class hkbEvent;
class hkbGeneratorOutput;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbCharacter;

extern hkContainerHeapAllocator::Allocator DAT_14382a4c8;

class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface = 0, hkbAttachmentManager* attachmentManager = 0);
    ~hkbContext();

private:
    char m_data[0x58];
};

class hkbLuaBase
{
public:
    class LuaOptions
    {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        const hkbEvent* m_event;
        void* m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char* m_callerName;
        LuaOptions(const hkbContext*);
    };
};

inline hkMemoryAllocator& getTempAllocator() { return DAT_14382a4c8; }

class PathBuf
{
public:
    __forceinline PathBuf()
    {
        m_capacityAndFlags = 0x80000080;
        m_data = m_inplace;
        m_size = 1;
        m_inplace[0] = 0;
    }
    __forceinline ~PathBuf()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
        }
    }
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_inplace[128];
};

template <class Ops, class A>
class hkCachedHashMap
{
public:
    Dummy* findKey(hkUlong key) const;
    hkBool isValid(Dummy* it) const;
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

    hkUlong m_mapState[3];
};

extern bool FUN_1419fab40(void* vL, void* outBytecode, const PathBuf& fullPath, void* fileContents);
extern int FUN_1419fa930(void* vL, const hkbLuaBase::LuaOptions* options, void* fileContents, const char* filepath);
extern int FUN_1419fa740(void* vL, const hkbLuaBase::LuaOptions* options, const char* filename);
extern void FUN_1419927b0(const char* rootPath, const char* fileName, PathBuf& fullPath);

struct ScriptEntry
{
    bool m_precompiled;
    hkArray<char> m_content;
};

class hkbScriptAssetLoader
{
public:
    char m_pad[0x10];
    bool m_precompileScripts;
};

extern hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& FUN_141a5dfd0(hkbScriptAssetLoader* self);

class hkbProjectAssetManager
{
public:
    hkbScriptAssetLoader* accessScriptAssetLoader() const;
};

struct hkbCharacterStringData
{
    char m_pad[0xd0];
    hkArray<hkStringPtr> m_luaFiles;
};

struct hkbCharacterData
{
    char m_pad[0xb0];
    hkbCharacterStringData* m_stringData;
};

struct hkbCharacterSetup
{
    char m_pad[0x40];
    hkbCharacterData* m_data;
};

struct hkbBehaviorGraphData
{
    char m_pad[0x68];
    hkStringPtr m_rootPath;
};

struct hkbBehaviorGraph
{
    char m_pad[0x20];
    hkbBehaviorGraphData* m_data;
};

class hkbCharacter
{
public:
    void initScriptFiles();

    char m_pad0[0x78];
    hkbCharacterSetup* m_setup;
    char m_pad1[0x88 - 0x80];
    hkbBehaviorGraph* m_behaviorGraph;
    char m_pad2[0xc0 - 0x90];
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
};

// src: PC_PDB_2019 0x14198ce50
void hkbCharacter::initScriptFiles()
{
    if (m_characterLuaState)
    {
        hkbContext context(this, 0, 0);
        hkbLuaBase::LuaOptions options(&context);
        options.m_script = 0;
        options.m_rootPath = m_behaviorGraph->m_data->m_rootPath.cString();
        options.m_internalData = 0x7344ee80;

        if (m_assetManager)
        {
            hkbScriptAssetLoader* loader = m_assetManager->accessScriptAssetLoader();
            hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& entries = FUN_141a5dfd0(loader);
            hkbCharacterStringData* stringData = m_setup->m_data->m_stringData;
            for (int i = 0; i < stringData->m_luaFiles.getSize(); ++i)
            {
                PathBuf fullPath;
                FUN_1419927b0(options.m_rootPath, stringData->m_luaFiles[i].cString(), fullPath);
                Dummy* it = entries.findKey(reinterpret_cast<hkUlong>(fullPath.m_data));
                hkBool valid = entries.isValid(it);
                if (valid)
                {
                    ScriptEntry* entry = reinterpret_cast<ScriptEntry*>(entries.getWithDefault(reinterpret_cast<hkUlong>(fullPath.m_data), 0));
                    if (loader->m_precompileScripts && !entry->m_precompiled)
                    {
                        entry->m_precompiled = FUN_1419fab40(m_characterLuaState, &entry->m_content, fullPath, &entry->m_content);
                    }
                    FUN_1419fa930(m_characterLuaState, &options, &entry->m_content, stringData->m_luaFiles[i].cString());
                }
                else
                {
                    FUN_1419fa740(m_characterLuaState, &options, stringData->m_luaFiles[i].cString());
                }
            }
        }
        else
        {
            hkbCharacterStringData* stringData = m_setup->m_data->m_stringData;
            for (int i = 0; i < stringData->m_luaFiles.getSize(); ++i)
            {
                FUN_1419fa740(m_characterLuaState, &options, stringData->m_luaFiles[i].cString());
            }
        }
    }
}
}   // namespace f4m_14198ce50
