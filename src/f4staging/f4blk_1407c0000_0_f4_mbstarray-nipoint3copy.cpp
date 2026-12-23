// src/f4staging/f4blk_1407c0000_0_f4_mbstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>

// @f4 0x1407c0ec0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1407c0ec0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAVObject;

class BSFixedString {
public:
    BSFixedString(const char* pcText);
    ~BSFixedString();

    void* pData;
};

class NiAVObject : public NiRefObject {
public:
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();

    static void* operator new(size_t blocksize) {
        return MemoryManager::Instance().Allocate(blocksize, 0x10, true);
    }

    uint8_t unknown010[0x18];
    NiNode* m_pkParent;
    uint8_t unknown030[0x8c];
    float unknown0bc;
    uint8_t unknown0c0[0x48];
    uint64_t m_uFlags;
    uint8_t unknown110[0x10];
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned int auiNumChildren);

    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    uint8_t unknown120[0x20];
};

void FUN_141b97820(NiAVObject* apObject, BSFixedString&& aName); // NiObjectNET::SetName

template <class T>
class NiPointer {
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            T* pOldObject = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& aOther) { return *this = aOther.pObject; }

    T* pObject;
};

class TESWorldSpace : public TESForm {
public:
    virtual const char* GetFormEditorID() const;
};

struct BGSTerrainSettings {
    ~BGSTerrainSettings() {}

    bool bHasLOD;
    uint8_t unknown001;
    short sMinX;
    short sMinY;
    uint8_t unknown006[2];
    unsigned int uiDimension;
    unsigned int uiMinLevelWithData;
    unsigned int uiMaxLevelWithData;
};

class BGSTerrainManager;
class BGSTerrainNode;

class BGSTerrainUtils {
public:
    static BGSTerrainSettings ReadSettingsFile(const char* pcFileName);
};

class BSPrecomputedVisibility {
public:
    class MultiCellVisibilityData {
    public:
        void RegisterDynamicObject(NiAVObject* apObject);
    };
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiReserve) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(static_cast<BSTArrayHeapAllocator*>(this));
        InitialReserve(functor, auiReserve, sizeof(T));
    }
};

enum MEM_CONTEXT {
    MC_51 = 0x51
};

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine) : m_ePreviousContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0)) {
        DAT_146a8c9c0 = memContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = m_ePreviousContext; }

    MEM_CONTEXT m_ePreviousContext;
};

struct TerrainLock {
    TerrainLock() : owningThread(0), lockCount(0) {}

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

class BGSTerrainManager {
public:
    struct CullState {
        CullState()
            : bCullRoot(false), unknown001(false), unknown002(false), bCullObjects(false), unknown004(false) {}

        bool bCullRoot;
        bool unknown001;
        bool unknown002;
        bool bCullObjects;
        bool unknown004;
    };

    struct QuickCullData {
        uint8_t unknown000[0x20];
    };

    BGSTerrainManager(TESWorldSpace* apWorld);

    bool bMapMode;
    uint8_t unknown001[7];
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
    unsigned int iTreeLevel;
    CullState SavedCullState;
    CullState ActiveCullState;
    bool bCullActive;
    bool bNeedsImmediateUpdate;
    bool bInitialUpdateDone;
    bool bHasLOD;
    uint8_t unknown03e[2];
    QuickCullData CullData;
    bool bStaticDataLoaded;
    uint8_t unknown061[7];
    BSTArray<BGSTerrainNode*> UpdateNodes;
    unsigned int uiNextUpdateNode;
    uint8_t unknown084[4];
    BSTArray<BGSTerrainNode*> ImmediateUpdates;
    TerrainLock ImmediateUpdateLock;
    bool bLockedLOD;
    uint8_t unknown0a9[3];
    unsigned int uiLockedTerrainLOD;
    unsigned int uiLockedObjectLOD;
    unsigned int uiTotalChildNodes;
    unsigned char* pChildNodeBufferStart;
    unsigned char* pChildNodeBufferCurr;
    unsigned char* pChildNodeBufferEnd;
    unsigned int uiNodeCount;
    unsigned int LoadedRectUpdateDelay;
    NiPoint3 InteriorAdjustedOffset;
    uint8_t unknown0e4[4];
    BSTArray<BGSTerrainNode*> FadeNodeA;

private:
    unsigned char* InitChildNodeBuffer();
};

class BGSTerrainNode {
public:
    BGSTerrainNode(BGSTerrainManager* apManager, BGSTerrainNode* apParent, short asCellX, short asCellY, unsigned int auiLevel);
    static void RefreshSettings();

    uint8_t unknown000[0x50];
};

struct SceneRootHolder {
    uint8_t unknown000[0x28];
    NiPointer<NiNode> spRootNode;
};

extern NiPointer<NiNode> DAT_145a544c8; // BGSTerrainManager::spLODRoot (src: PC_PDB_2019)
extern NiPointer<NiNode> DAT_145a544d0; // BGSTerrainManager::spLODLandRoot (src: PC_PDB_2019)
extern NiPointer<NiNode> DAT_145a544d8; // BGSTerrainManager::spLODObjectRoot (src: PC_PDB_2019)
extern NiPointer<NiNode> DAT_145a544e0[4]; // BGSTerrainManager::spLODLandRootPerLevel (src: PC_PDB_2019)
extern NiPointer<NiNode> DAT_145a54500[4]; // BGSTerrainManager::spLODObjectRootPerLevel (src: PC_PDB_2019)
extern BSTArray<BGSTerrainNode*>* DAT_145a54490;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern SceneRootHolder* DAT_145aa4288;

// src: PC_PDB_2019 0x1407c0ec0
BGSTerrainManager::BGSTerrainManager(TESWorldSpace* apWorld)
    : bMapMode(false), SavedCullState(), ActiveCullState(), bInitialUpdateDone(false), bStaticDataLoaded(false),
      UpdateNodes(), uiNextUpdateNode(0), ImmediateUpdates(), ImmediateUpdateLock(), uiTotalChildNodes(0),
      pChildNodeBufferStart(0), pChildNodeBufferCurr(0), pChildNodeBufferEnd(0), uiNodeCount(0),
      LoadedRectUpdateDelay(0), InteriorAdjustedOffset(NiPoint3::ZERO), FadeNodeA(16)
{
    AutoMemContext memContext(MC_51, false, 0, 0); // Q14: holds the previous memory context and restores it at exit (the PDB lists no such local); 1912 B with it, 1840 B without
    BGSTerrainNode::RefreshSettings();
    bHasLOD = false;
    bLockedLOD = false;
    bCullActive = false;
    pWorld = apWorld;

    BGSTerrainSettings settings = BGSTerrainUtils::ReadSettingsFile(apWorld->GetFormEditorID());
    iMinLevel = settings.uiMinLevelWithData;
    iSegmentedBlockLevel = 4;
    iMaxLevel = settings.uiMaxLevelWithData;
    iTreeLevel = 4;
    iRootLevel = settings.uiDimension;
    sMinCellX = settings.sMinX;
    sMinCellY = settings.sMinY;

    if (settings.bHasLOD) {
        unsigned char* pNodeMemory = InitChildNodeBuffer(); // Q14: holds the child-buffer memory (or null) for the fallback allocation and construction (the PDB lists no such local); 1912 B with it, 1921 B spelled through the node's allocation operator
        pRootNode = new (pNodeMemory ? pNodeMemory : static_cast<unsigned char*>(MemoryManager::Instance().Allocate(sizeof(BGSTerrainNode), 0, false))) BGSTerrainNode(this, 0, settings.sMinX, settings.sMinY, settings.uiDimension);
        bHasLOD = true;
    } else {
        pRootNode = 0;
    }

    if (!DAT_145a544c8)
        DAT_145a544c8 = DAT_145aa4288->spRootNode;

    if (DAT_145a544c8) {
        NiNode* pLODRoot = DAT_145a544c8; // Q14: holds the LOD root pointer for its two stores (the PDB lists no such local); 1912 B with it, 1921 B without
        pLODRoot->m_uFlags |= 0x800;
        pLODRoot->unknown0bc = 1.0f;
        NiNode* pParent = DAT_145a544c8->m_pkParent; // Q14: holds the parent pointer for its two stores (the PDB lists no such local); 1912 B with it, 1928 B without
        pParent->m_uFlags |= 0x800;
        pParent->unknown0bc = 1.0f;
    }

    bNeedsImmediateUpdate = false;

    if (!DAT_145a544d0 && DAT_145a544c8) {
        DAT_145a544d0 = new NiNode(0);
        FUN_141b97820(DAT_145a544d0, BSFixedString("Land"));
        DAT_145a544c8->AttachChild(DAT_145a544d0, true);

        for (unsigned int i = 0; i < 4; ++i) {
            DAT_145a544e0[i] = new NiNode(0);
            DAT_145a544d0->AttachChild(DAT_145a544e0[i], true);
        }

        FUN_141b97820(DAT_145a544e0[0], BSFixedString("4"));
        FUN_141b97820(DAT_145a544e0[1], BSFixedString("8"));
        FUN_141b97820(DAT_145a544e0[2], BSFixedString("16"));
        FUN_141b97820(DAT_145a544e0[3], BSFixedString("32"));

        DAT_145a544d8 = new NiNode(0);
        FUN_141b97820(DAT_145a544d8, BSFixedString("Objects"));
        DAT_145a544c8->AttachChild(DAT_145a544d8, true);

        for (unsigned int i = 0; i < 4; ++i) {
            DAT_145a54500[i] = new NiNode(0);
            DAT_145a544d8->AttachChild(DAT_145a54500[i], true);
        }

        FUN_141b97820(DAT_145a54500[0], BSFixedString("4"));
        FUN_141b97820(DAT_145a54500[1], BSFixedString("8"));
        FUN_141b97820(DAT_145a54500[2], BSFixedString("16"));
        FUN_141b97820(DAT_145a54500[3], BSFixedString("32"));
    }

    if (DAT_1458d0aa8) {
        DAT_1458d0aa8->RegisterDynamicObject(DAT_145a544d8);
        DAT_1458d0aa8->RegisterDynamicObject(DAT_145a544d0);
    }

    if (!DAT_145a54490) {
        DAT_145a54490 = new (MemoryManager::Instance().Allocate(sizeof(BSTArray<BGSTerrainNode*>), 0, false)) BSTArray<BGSTerrainNode*>();
    }
}
}   // namespace f4m_1407c0ec0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
