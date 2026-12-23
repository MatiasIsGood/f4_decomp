// src/f4staging/f4blk_141700000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417040d0
namespace f4m_1417040d0 {
template <class T>
class hkRefPtr
{
public:
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    T* val() const { return m_pntr; }

    T* m_pntr;
};

class hkStringPtr
{
public:
    const char* cString() const { return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~static_cast<uintptr_t>(1)); }

    const char* m_stringAndFlag;
};

template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int index) const { return m_data[index]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbAssetBundleStringData
{
    hkStringPtr m_bundleName;
    hkArray<hkStringPtr> m_assetNames;
};

class hkbCharacterStringData
{
public:
    uint8_t pad00[0x30];
    hkArray<hkbAssetBundleStringData> m_animationNames;
    hkArray<hkbAssetBundleStringData> m_animationBundleFilenameData;
};

class hkbCharacterData
{
public:
    uint8_t pad00[0xB0];
    hkRefPtr<hkbCharacterStringData> m_stringData;
};

class hkbCharacterSetup
{
public:
    uint8_t pad00[0x40];
    hkRefPtr<const hkbCharacterData> m_data;
};

class hkbProjectStringData
{
public:
    uint8_t pad00[0x50];
    hkStringPtr m_animationPath;
};

class hkbProjectData
{
public:
    uint8_t pad00[0x20];
    hkRefPtr<hkbProjectStringData> m_stringData;
};

class hkbCharacter
{
public:
    uint8_t pad00[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;
    uint8_t pad80[0x8];
    hkRefPtr<hkbProjectData> m_projectData;
};

template <uint32_t N>
class BSStaticStringT
{
public:
    BSStaticStringT() : pString(nullptr), usLength(0), usMaxLength(0) {}

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const { return (usLength == 0xFFFF) ? static_cast<uint32_t>(strlen(pString)) : usLength; }
    void SetAt(size_t index, char character)
    {
        if (pString && index < GetLength())
        {
            pString[index] = character;
        }
    }

    char cBuffer[N];
    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

namespace FilePathUtilities
{
bool Join(const char* apFirst, const char* apSecond, BSStaticStringT<260>& arResult);
bool NormPath(const char* apPath, BSStaticStringT<260>& arResult, bool abLowerCase);
}

namespace BSResource
{
struct ID
{
    ID(const char* apName);
    ID& operator=(const ID& arID)
    {
        uiDir = arID.uiDir;
        const uint64_t uiKey = (static_cast<uint64_t>(arID.uiExt) << 32) | arID.uiFile;
        uiFile = static_cast<uint32_t>(uiKey);
        uiExt = static_cast<uint32_t>(uiKey >> 32);
        return *this;
    }

    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
}

namespace BShkbHkxDB
{
struct NameContext
{
    NameContext(const char* apName);

    char cBuffer[0x108];
    const char* pName;
};

struct AnimFileInfo
{
    BSResource::ID id;
    uint8_t pad0C[0x14];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        T* items = static_cast<T*>(this->data);
        return items[index];
    }
};

namespace BShkbUtils
{
void SetResourceIDs(const char* apPath, const hkbCharacter& arCharacter, BSTArray<BShkbHkxDB::AnimFileInfo>& arFiles);
}

// src: PC_PDB_2019 0x1417040d0
void BShkbUtils::SetResourceIDs(const char* apPath, const hkbCharacter& arCharacter, BSTArray<BShkbHkxDB::AnimFileInfo>& arFiles)
{
    const hkbCharacterStringData* pStringData = (arCharacter.m_setup && arCharacter.m_setup->m_data) ? arCharacter.m_setup->m_data->m_stringData.val() : nullptr;
    const hkbProjectStringData* pProjectData = arCharacter.m_projectData ? arCharacter.m_projectData->m_stringData.val() : nullptr;
    if (pStringData && pProjectData)
    {
        BSStaticStringT<260> basePath;
        FilePathUtilities::Join(apPath, pProjectData->m_animationPath.cString(), basePath);
        const int animationCount = pStringData->m_animationNames.getSize();
        if (animationCount >= 0 && (pStringData->m_animationBundleFilenameData.getSize() == 0 || arFiles.size == static_cast<uint32_t>(pStringData->m_animationBundleFilenameData.getSize())) && arFiles.size == static_cast<uint32_t>(animationCount))
        {
            for (uint32_t i = 0; i < arFiles.size; ++i)
            {
                for (int j = 0; j < pStringData->m_animationNames[i].m_assetNames.getSize(); ++j)
                {
                    BSStaticStringT<260> fileName;
                    if (pStringData->m_animationNames[i].m_assetNames[j].cString())
                    {
                        FilePathUtilities::Join(basePath.c_str(), pStringData->m_animationNames[i].m_assetNames[j].cString(), fileName);
                    }
                    else if (static_cast<int>(i) < pStringData->m_animationBundleFilenameData.getSize() && j < pStringData->m_animationBundleFilenameData[i].m_assetNames.getSize())
                    {
                        FilePathUtilities::Join(basePath.c_str(), pStringData->m_animationBundleFilenameData[i].m_assetNames[j].cString(), fileName);
                    }
                    FilePathUtilities::NormPath(fileName.c_str(), fileName, true);
                    if (fileName.GetLength() != 0)
                    {
                        fileName.SetAt(static_cast<size_t>(fileName.GetLength()) - 1, 'x');
                    }
                    BShkbHkxDB::NameContext context(fileName.c_str());
                    arFiles[i].id = BSResource::ID(context.pName);
                }
            }
        }
    }
}
}   // namespace f4m_1417040d0

// @f4 0x1417043a0
namespace f4m_1417043a0 {
class hkbBehaviorGraphData;
class hkbGeneratorSyncInfo;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
class hkbVariableValueSet;
struct hkbNodeInfo;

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
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

// Member names and extents follow the executable's class reflection.
class hkbBehaviorGraph : public hkbGenerator
{
public:
    void initVariablesBeforeActivate();

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*> m_recentlyCreatedClones;
    void* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<int> m_intermediateOutputSizes;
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

static_assert(sizeof(hkbBehaviorGraph) == 0x1b0, "Behavior graph size");
static_assert(offsetof(hkbBehaviorGraph, m_variableValueSet) == 0x110, "Behavior variable values");
static_assert(offsetof(hkbBehaviorGraph, m_isActive) == 0x1aa, "Behavior graph active flag");

namespace BShkbUtils
{
// src: PC_PDB_2019 0x1417043a0
hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* graph)
{
    hkbVariableValueSet* values = graph ? graph->m_variableValueSet.val() : 0;
    if (!values && graph && !graph->m_isActive)
    {
        graph->initVariablesBeforeActivate();
        values = graph->m_variableValueSet.val();
    }
    return values;
}
}
}   // namespace f4m_1417043a0

// @f4 0x141704c20
namespace f4m_141704c20 {
struct Object
{
    uint64_t unk00;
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
    void* unk80;
};

struct ClipAddingFunctor
{
    void* vftable;
    void* data;
};

struct ClipParams
{
    float value;
    int first;
    int second;
    bool flag;
};

extern void* DAT_142dc1d38[];
extern bool FUN_14172aff0(ClipParams* params, Object* object, ClipAddingFunctor* functor);

bool FUN_141704c20(Object* object, float value, void* data)
{
    if (object->unk80)
    {
        ClipAddingFunctor functor = { DAT_142dc1d38, data };
        ClipParams params;
        params.value = value;
        *reinterpret_cast<uint64_t*>(&params.first) = 0x10001;
        params.flag = false;
        return FUN_14172aff0(&params, object, &functor);
    }
    return false;
}
}   // namespace f4m_141704c20
