// src/f4staging/f4blk_141700000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141707050
namespace f4m_141707050 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class K>
struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V value) throw();
};

class hkbNode
{
public:
    char pad00[0x40];
    uint16_t m_id;          // 0x40
    char pad42;
    uint8_t m_type;         // 0x43
};

class hkbGenerator : public hkbNode {};

struct GlobalTransitionData_stub
{
    char pad00[0x50];
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;    // 0x50
};

struct BSTObjectArenaScrapAlloc {};

template <class T>
struct BSTScrapSet
{
    struct Entry {};
};

template <class T, class A, int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena() throw();
    char pad[0x40];
};

template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy
{
public:
    ~BSTBTreePolicy() throw();
    char pad[0x30];
};

namespace BShkbUtils {

class GraphTraverser
{
public:
    GraphTraverser(int flags, hkbNode* root) throw();
    hkbNode* Next() throw();

    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> Arena;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;
};

}

class hkbBehaviorGraph : public hkbGenerator
{
public:
    char pad44[0xc0 - 0x44];
    hkbGenerator* m_rootGenerator;                  // 0xc0
    char padc8[0xe8 - 0xc8];
    GlobalTransitionData_stub* m_globalTransitionData;  // 0xe8
};

namespace {

// src: PC_PDB_2019 0x141707050
void SetupIDToStateMachineTemplateMap(hkbBehaviorGraph& arRootGraph)
{
    BShkbUtils::GraphTraverser traverser(0, arRootGraph.m_rootGenerator);
    GlobalTransitionData_stub* pData = arRootGraph.m_globalTransitionData;
    if (pData)
    {
        bool done = false;
        while (!done)
        {
            hkbNode* pNode = traverser.Next();
            if (!pNode)
                done = true;
            else if (pNode->m_type == 8)
                pData->m_map.insert(hkContainerHeapAllocator::get(), pNode->m_id, (unsigned __int64)pNode);
        }
    }
}

}
}   // namespace f4m_141707050

// @f4 0x1417070e0
namespace f4m_1417070e0 {
struct Object;
struct Localm18;
struct Local8;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
};

#pragma pack(push, 1)
struct Localm18
{
	float f0;
	unsigned int u4;
	unsigned char u8;
	unsigned int u9;
};
#pragma pack(pop)

struct Local8
{
	void** pVtable;
};

extern void* DAT_142dc1d70[];
void FUN_14172aff0(void*, Object*, void*);

void FUN_1417070e0(Object* apThis)
{
	Localm18 kLocalm18;
	Local8 kLocal8;
	if (apThis->u80)
	{
	kLocalm18.u4 = 0x1010100;
	kLocalm18.f0 = 0.0f;
	kLocal8.pVtable = DAT_142dc1d70;
	kLocalm18.u9 = 0x101;
	kLocalm18.u8 = 1;
	FUN_14172aff0(&kLocalm18, apThis, &kLocal8);
	}
}
}   // namespace f4m_1417070e0

// @f4 0x1417073d0
namespace f4m_1417073d0 {
class hkaSkeleton;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbGeneratorOutput;
class hkRootLevelContainer;

class hkClass
{
public:
    const char* getName() const;
};

class hkRootLevelContainer
{
public:
    void* findObjectByType(const char* typeName, const void* objectToStartAfter) const;
};

class hkaAnimationContainer : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkaSkeleton> > m_skeletons;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbAssetLoader : public hkReferencedObject
{
public:
    virtual hkRootLevelContainer* loadAsset(const char* rootPath, const char* filename, const hkClass* expectedClass);
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
};

extern "C" {
    extern const hkClass DAT_145b06ab0;
    extern const hkClass DAT_145b07370;
    void FUN_141707610(hkbCharacter& arhkbCharacter, hkRootLevelContainer* apContainer);
}

namespace {
// src: PC_PDB_2019 0x1417073d0
hkaSkeleton const* LoadRigHelper(char const* apRootPath, char const* apRigFilename, hkbAssetLoader& arhkbAssetLoader, hkbCharacter& arhkbCharacter)
{
    hkaSkeleton const* pSkeleton = 0;
    hkRootLevelContainer* pContainer = arhkbAssetLoader.loadAsset(apRootPath, apRigFilename, &DAT_145b06ab0);
    if (pContainer)
    {
        hkaAnimationContainer* pAnimContainer = static_cast<hkaAnimationContainer*>(
            pContainer->findObjectByType(DAT_145b07370.getName(), 0));
        FUN_141707610(arhkbCharacter, pContainer);
        if (pAnimContainer && pAnimContainer->m_skeletons.getSize() > 0)
        {
            const hkaSkeleton* pRagdollSkeleton = arhkbCharacter.m_ragdollInterface
                ? arhkbCharacter.m_ragdollInterface->getSkeleton()
                : 0;
            for (int i = 0; i < pAnimContainer->m_skeletons.getSize() && !pSkeleton; ++i)
            {
                if (pRagdollSkeleton != pAnimContainer->m_skeletons[i])
                {
                    pSkeleton = pAnimContainer->m_skeletons[i];
                }
            }
        }
    }
    return pSkeleton;
}
}
}   // namespace f4m_1417073d0

// @f4 0x1417074b0
namespace f4m_1417074b0 {
class hkaBone;
class hkaSkeleton;
class hkbAnimationBindingSet;
class hkbAssetLoader;
class hkbBehaviorGraph;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbCharacterStringData;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGeneratorOutput;
class hkbHandIkDriver;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbProjectStringData;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSpatialQueryInterface;
class hkbWorld;
struct hkaBoneAttachment;

class hkbCharacterStringData : public hkReferencedObject
{
public:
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
	uint64_t unk88;
	uint64_t unk90;
	uint64_t unk98;
	hkStringPtr m_name;
	hkStringPtr m_rigName;
};

class hkbProjectStringData : public hkReferencedObject
{
public:
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	hkStringPtr m_animationPath;
	hkStringPtr m_behaviorPath;
	hkStringPtr m_characterPath;
};

class hkbCharacterData : public hkReferencedObject
{
public:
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
	uint64_t unk88;
	uint64_t unk90;
	uint64_t unk98;
	uint64_t unkA0;
	uint64_t unkA8;
	hkRefPtr<hkbCharacterStringData> m_stringData;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
	uint64_t unk10;
	uint64_t unk18;
	hkRefPtr<const hkaSkeleton> m_animationSkeleton;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	hkRefPtr<hkbCharacterData> m_data;
};

class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned __int64 m_userData;
	short m_currentLod;
	short m_numTracksInLod;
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
	hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
	hkbSpatialQueryInterface* m_spatialQueryInterface;
	hkbWorld* m_world;
	hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;
	hkbEventQueue* m_eventQueue;
	void* m_characterLuaState;
	hkbProjectAssetManager* m_assetManager;
	int m_capabilities;
	int m_effectiveCapabilities;

	inline hkbCharacterData* getData() const
	{
		if (m_setup)
			return m_setup->m_data;
		return nullptr;
	}
};

class hkbProjectData : public hkReferencedObject
{
public:
	hkVector4f m_worldUpWS;
	hkRefPtr<hkbProjectStringData> m_stringData;
	signed char m_defaultEventMode;
};

class hkbAssetLoader : public hkReferencedObject
{
};

class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkArray<short, hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
	hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
	hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
	hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
};

template<class T0, int I0>
class FixedLengthMemoryManagementPol
{
public:
	FixedLengthMemoryManagementPol() {}

	T0 pMemberString[I0];
};

template<class T0, int I0, template<class, int> class T1>
class BSStringT : private T1<T0, I0>
{
public:
	BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

	~BSStringT() {}

	const char* QString() const { return pString ? pString : ""; }

	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

template<int I0>
class BSStaticStringT : public BSStringT<char, I0, FixedLengthMemoryManagementPol>
{
public:
	BSStaticStringT() {}
};

namespace FilePathUtilities
{
	bool Join(const char* apPath1, const char* apPath2, BSStaticStringT<260>& arOut);
}

namespace
{
const hkaSkeleton* LoadRigHelper(const char* apCharacterPath, const char* apRigName, hkbAssetLoader& arAssetLoader, hkbCharacter& arCharacter);

// src: PC_PDB_2019 0x1417074b0
bool LoadRig(const char* apRootPath, hkbProjectData& arhkbProjectData, hkbCharacter& arhkbCharacter, hkbAssetLoader& arhkbAssetLoader)
{
	bool bSuccess = false;
	hkbProjectStringData* pProjectStringData = arhkbProjectData.m_stringData.val();
	hkbCharacterData* pCharacterData = arhkbCharacter.getData();
	if (pCharacterData)
	{
		hkbCharacterStringData* pStringData = pCharacterData->m_stringData.val();
		if (pStringData)
		{
			const char* pCharacterPath = pProjectStringData->m_characterPath.cString();
			BSStaticStringT<260> scharacterPath;
			FilePathUtilities::Join(apRootPath, pCharacterPath, scharacterPath);
			arhkbCharacter.m_setup->m_animationSkeleton = LoadRigHelper(scharacterPath.QString(), pStringData->m_rigName.cString(), arhkbAssetLoader, arhkbCharacter);
			const hkaSkeleton* pSkeleton = arhkbCharacter.m_setup->m_animationSkeleton;
			bSuccess = pSkeleton && pSkeleton->m_floatSlots.getSize() == pSkeleton->m_referenceFloats.getSize();
		}
	}
	return bSuccess;
}
}
}   // namespace f4m_1417074b0

// @f4 0x141707930
namespace f4m_141707930 {
// Forward declarations (not in shared headers, Q5 flagged)
struct hkReferencedObject { };
struct hkStringPtr { const char *m_stringAndFlag; };

struct hkbProjectStringData : hkReferencedObject
{
    char pad_10[0x50]; // up to m_animationPath at offset 0x50
    hkStringPtr m_animationPath;
};

struct hkbCharacterStringData : hkReferencedObject { };
struct hkbBehaviorGraph : hkReferencedObject { };
struct hkbAssetLoader : hkReferencedObject { };
struct hkbAnimationBindingSet : hkReferencedObject { };
struct hkaSkeleton : hkReferencedObject { };

struct hkbProjectData : hkReferencedObject
{
    char pad_10[0x20]; // up to m_stringData at offset 0x20
    hkbProjectStringData *m_stringData;
};

struct hkbCharacterData : hkReferencedObject
{
    char pad_10[0xB0]; // up to m_stringData at offset 0xB0
    hkbCharacterStringData *m_stringData;
};

struct __declspec(align(8)) BSStaticStringT_260
{
    char pMemberString[260];
    char *pString;
    unsigned __int16 sLen;
    unsigned __int16 sMaxLen;
};

// Callees
void FUN_141b456b0(const char *apRootPath, const char *apPath, BSStaticStringT_260 *apResult); // FilePathUtilities::Join
void FUN_1417079f0( // LoadClipsHelper
    hkbCharacterStringData *m_pntr,
    hkbAnimationBindingSet *arBindingSet,
    hkbAssetLoader *arhkbAssetLoader,
    hkbBehaviorGraph *arhkbBehavior,
    const char *apAnimationPath,
    void *arAnnotationToEventIdMap,
    const hkaSkeleton *apSkeleton,
    bool *arbHasUserControlledGenerators);

// DAT from DECLS.txt
extern const unsigned char DAT_142c4bb83[];

void FUN_141707930(
    const char *apRootPath,
    const hkbProjectData *arhkbProjectData,
    const hkbCharacterData *arhkbCharacterData,
    hkbBehaviorGraph *arhkbBehavior,
    hkbAssetLoader *arhkbAssetLoader,
    void *arAnnotationToEventIdMap,
    hkbAnimationBindingSet *arBindingSet,
    const hkaSkeleton *apSkeleton,
    bool *arbHasUserControlledGenerators)
{
    BSStaticStringT_260 sanimationPath;
    sanimationPath.pString = nullptr;
    sanimationPath.sLen = 0;
    sanimationPath.sMaxLen = 0;

    const char *apAnimationPath = (const char *)((unsigned __int64)
        arhkbProjectData->m_stringData->m_animationPath.m_stringAndFlag
        & 0xFFFFFFFFFFFFFFFEULL);

    FUN_141b456b0(apRootPath, apAnimationPath, &sanimationPath);

    hkbCharacterStringData *m_pntr = arhkbCharacterData->m_stringData;
    if (m_pntr != nullptr)
    {
        if (sanimationPath.pString != nullptr)
            apAnimationPath = sanimationPath.pString;

        const char *pPath = (sanimationPath.pString != nullptr) ? sanimationPath.pString : (const char *)DAT_142c4bb83;

        FUN_1417079f0(
            m_pntr,
            arBindingSet,
            arhkbAssetLoader,
            arhkbBehavior,
            pPath,
            arAnnotationToEventIdMap,
            apSkeleton,
            arbHasUserControlledGenerators);
    }
}
}   // namespace f4m_141707930
