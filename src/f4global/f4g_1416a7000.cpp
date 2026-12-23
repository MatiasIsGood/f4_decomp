#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "hkbContext.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <stdlib.h>

class hkaAnimationBinding : public hkReferencedObject
{
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
  public:
    hkbAnimationBindingWithTriggers();
    class Trigger;
    hkRefPtr<hkaAnimationBinding> m_binding;
    hkArray<Trigger> m_triggers;
    hkDebugOnlyMember<hkStringPtr> m_name;
};

class hkbNode : public hkReferencedObject
{
  public:
    char bindingState[0x20];
    hkUlong m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    unsigned char m_cloneState, m_type;
    void* m_nodeInfo;
};

class hkbBehaviorGraph : public hkbNode
{
  public:
    hkbNode* getNodeTemplate(const hkbNode* nodeClone) const;
};

class hkbClipGenerator : public hkbNode
{
  public:
    char m_partitionInfo[0x28];
    void* m_syncInfo;
    char m_pad[4];
    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
};

class hkbCharacter : public hkReferencedObject
{
  public:
    char characterSetup[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    char projectAndWorld[0x50];
};

class BSAnimationDBData
{
  public:
    virtual ~BSAnimationDBData();
};

class hkRootLevelContainer;
class hkResource;
class hkLoader : public hkReferencedObject
{
    hkArray<hkResource*> m_loadedData;
};

struct EventIdMap
{
    uint64_t table[6];
};
namespace BShkbHkxDB
{
class hkxDBData : public hkLoader, public BSAnimationDBData
{
  public:
    hkRootLevelContainer* pContainer;
    hkRootLevelContainer* QContainer() const { return pContainer; }
};

class ProjectDBData : public hkxDBData
{
  public:
    uint64_t StateMachineTemplateMap[6];
    BSTArray<void*, BSTArrayHeapAllocator> HandleA;
    EventIdMap mNameToVariableID;
    EventIdMap mNameToEventID;
};
}

class BShkbAnimationGraph
{
  public:
    char graphEventSources[0x1c8];
    hkbCharacter CharacterInstance;
    char boneAndEventData[0xc0];
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    char graphAndOutputState[0x48];
    unsigned short usNumBones;
    bool bDirtyNonTransTargets;
    bool bIsInLoad;

    EventIdMap* GetEventMap() const { return pProjectDBData ? &pProjectDBData->mNameToEventID : 0; }
};

extern bool FUN_1414a5c90(BSAnimationDBData& arDBData);
namespace BSResource
{
struct ID
{
    unsigned uiFile, uiExt, uiDir;
};

struct EntryBase
{
    ID NameID;
    volatile unsigned Ctrl;
    void* pStream;
};

struct AnimationEntry : EntryBase
{
    AnimationEntry* pNext;
    BSAnimationDBData* Data;
    unsigned UserFlags;
};
}
struct IdleHandle
{
    BSResource::AnimationEntry* pEntry;
    bool IsReady() const
    {
        if (!pEntry)
            return false;
        unsigned state = pEntry->Ctrl & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }

    bool GetReadyEntry(BSResource::AnimationEntry*& entry) const
    {
        if (!IsReady() || !pEntry->Data)
            return false;
        entry = pEntry;
        return true;
    }

    __forceinline BShkbHkxDB::hkxDBData* GetData() const
    {
        BSResource::AnimationEntry* entry;
        if (GetReadyEntry(entry) && FUN_1414a5c90(*entry->Data))
            return static_cast<BShkbHkxDB::hkxDBData*>(pEntry->Data);
        return nullptr;
    }
};

struct LoadedIdleAnimData
{
    BSFixedString AnimationFilename;
    ::IdleHandle IdleHandle;
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;
    uint64_t uiTemplate;
    const uint64_t uiAnimationGraph;
};

namespace BShkbAnimationGraphHelpers
{
BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext);
}
extern unsigned FUN_1416a76a0(uint64_t auiAnimationGraph, const char* apFilename);
namespace BShkbUtils
{
unsigned RetrieveBindingFromContainer(hkRootLevelContainer& arContainer, hkaAnimationBinding*& arpAnimBinding,
                                      const char* apFilename);
}
// The call passes the inline 48-byte name table by reference. Only its address is used.
extern void FUN_141705430(const EventIdMap& arAnnotationToEventIdMapC,
                          hkbAnimationBindingWithTriggers& arBindingWithTriggers,
                          const char* apAnimationNameToWarnForC, const char* apBehaviorGraphToWarnForC);
extern void FUN_142bfc610();
extern const char DAT_142c4bb83[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern BSReadWriteLock DAT_145b02f50;
extern BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> DAT_145b02f38;
extern IdleHandle DAT_145b02f88;
extern unsigned DAT_145b02f90;

struct ReadGuard
{
    ReadGuard() { DAT_145b02f50.LockForRead(); }
    ~ReadGuard() { DAT_145b02f50.UnlockRead(); }
};

struct MemoryContext
{
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// @f4-second-body 0x1416a7f00
void FUN_1416a7f00(unsigned auiIndex, hkRefPtr<hkbAnimationBindingWithTriggers>& arOutBindingWithTrigger)
{
    ReadGuard lock;
    arOutBindingWithTrigger =
        auiIndex < DAT_145b02f38.size
            ? static_cast<LoadedIdleAnimData*>(DAT_145b02f38.data)[auiIndex].spBindingWithTriggers
            : hkRefPtr<hkbAnimationBindingWithTriggers>();
}

// @f4-second-body 0x1416a7df0
bool FUN_1416a7df0(unsigned auiIndex,
                   const hkRefPtr<hkbAnimationBindingWithTriggers>& arspBindingWithTriggers,
                   const hkbNode& arTemplate)
{
    bool attached = false;
    ReadGuard lock;
    if (auiIndex < DAT_145b02f38.size)
    {
        static_cast<LoadedIdleAnimData*>(DAT_145b02f38.data)[auiIndex].spBindingWithTriggers =
            arspBindingWithTriggers;
        static_cast<LoadedIdleAnimData*>(DAT_145b02f38.data)[auiIndex].uiTemplate =
            reinterpret_cast<uint64_t>(&arTemplate);
        attached = true;
    }
    return attached;
}

static __forceinline const IdleHandle& GetIdleHandle(unsigned index, BSFixedString& animationFilename)
{
    if (!(DAT_145b02f90 & 1))
    {
        DAT_145b02f90 |= 1;
        DAT_145b02f88.pEntry = 0;
        atexit(FUN_142bfc610);
    }
    ReadGuard lock;
    const bool valid = index < DAT_145b02f38.size;
    if (valid)
        animationFilename = static_cast<LoadedIdleAnimData*>(DAT_145b02f38.data)[index].AnimationFilename;
    return valid ? static_cast<LoadedIdleAnimData*>(DAT_145b02f38.data)[index].IdleHandle : DAT_145b02f88;
}

class AnimationFileManagerSingleton
{
    virtual hkbAnimationBindingWithTriggers* GetBindingForDynamicClipImpl(const hkbContext& arContext,
                                                                          hkbClipGenerator& arClipGen);
};

// src: PC_PDB_2019 0x1416a7000
hkbAnimationBindingWithTriggers* AnimationFileManagerSingleton::GetBindingForDynamicClipImpl(
    const hkbContext& arContext, hkbClipGenerator& arClipGen)
{
    ReadGuard lock;
    MemoryContext memory;
    BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    const unsigned index =
        graph ? FUN_1416a76a0(reinterpret_cast<uint64_t>(graph),
                              graph->bIsInLoad ? arClipGen.m_animationName.cString() : nullptr)
              : ~0u;

    hkRefPtr<hkbAnimationBindingWithTriggers> spbindingWithTrigger;
    if (index != ~0u)
    {
        FUN_1416a7f00(index, spbindingWithTrigger);
        BSFixedString animationFilename;
        const IdleHandle& handle = GetIdleHandle(index, animationFilename);
        if (!spbindingWithTrigger && graph && graph->GetEventMap())
        {
            BShkbHkxDB::hkxDBData* data = handle.GetData();
            hkRootLevelContainer* container = data ? data->QContainer() : nullptr;
            if (container)
            {
                hkaAnimationBinding* pbinding = 0;
                BShkbUtils::RetrieveBindingFromContainer(*container, pbinding, animationFilename.QString());
                if (pbinding)
                {
                    spbindingWithTrigger.setAndDontIncrementRefCount(new hkbAnimationBindingWithTriggers());
                    spbindingWithTrigger->m_binding = pbinding;
                    hkbBehaviorGraph* behavior = graph->CharacterInstance.m_behaviorGraph;
                    const char* graphName = behavior ? behavior->m_name.cString() : DAT_142c4bb83;
                    const char* filename = animationFilename.QString();
                    FUN_141705430(*graph->GetEventMap(), *spbindingWithTrigger, filename, graphName);
                }
            }
        }
        if (spbindingWithTrigger)
        {
            hkbBehaviorGraph* root = arContext.m_rootBehavior ? arContext.m_rootBehavior
                                                              : arContext.m_character->m_behaviorGraph.val();
            hkbNode* node = root->getNodeTemplate(&arClipGen);
            if (node)
            {
                arClipGen.m_animationName = animationFilename.QString();
                FUN_1416a7df0(index, spbindingWithTrigger, *node);
            }
        }
    }
    return spbindingWithTrigger.val();
}
