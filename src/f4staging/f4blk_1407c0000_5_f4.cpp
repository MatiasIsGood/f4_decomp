// src/f4staging/f4blk_1407c0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1407c51b0
namespace f4m_1407c51b0 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class NiNode;
class TESObjectCELL;
class BGSTerrainNode;
class BGSDistantObjectBlock;



// src: PC_PDB_2019 (class name).  Reasoned: the culled flag is bit 0 of the flags word at +0x108.
class NiAVObject {
public:
    bool GetAppCulled() const { return (uiFlags & 1) != 0; }

    uint8_t unk00[0x108];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class name).  Reasoned: the culling setter is virtual slot 45.
class NiAVObjectVirtuals {
public:
    virtual ~NiAVObjectVirtuals();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45
};

// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    void UpdateToggles();
    void* pUnk00;
    NiAVObjectVirtuals* pNode;
    uint8_t pad10[0x19];
    bool bHasToggles;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainChunk {
public:
    void Show();
    void Hide();

    BGSTerrainNode* pNode;
    NiAVObject* spLandMesh;
    NiNode* spWaterNode;
};

namespace BSResource {
    // A database entry; the loaded object is at +0x20.  src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        uint8_t unk00[0x0c];
        volatile unsigned int uiFlags;
        uint8_t unk10[0x10];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        bool IsLoaded() const {
            if (!pEntry) {
                return false;
            }
            unsigned int uiState = pEntry->uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
        T* Get() const { return pEntry->pData; }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (class and member names)
class BGSTerrainManager {
public:
    bool bMapMode;
    void* pWorld;
    void* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
    uint8_t pad2c[0x7c];
    bool bForceVisible;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    enum CONTENT_TYPE {
        CONTENT_TERRAIN = 1,
        CONTENT_OBJECTS = 2
    };

    enum NodeState {
        NODE_FADE_OUT = 0x10000
    };

    void Update(const NiPoint3& aViewPos, TESObjectCELL* apCurrentCell, unsigned int aeUpdateWhat);
    void CheckIntersectsLoadedRange();
    bool UpdateTerrain(const NiPoint3& aViewPosition, bool abNodeVisibleLoose, bool abNodeVisibleStrict);
    bool UpdateBlocks(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose,
                      bool abUpdateObjects, bool abUpdateVisibility);
    bool UpdateTrees(const NiPoint3& aViewPosition, bool abNodeVisibleLoose, bool abNodeVisibleStrict);
    void StartFadeRecurse(NodeState aeState);
    void UpdateBlockVisibility();
    void UnloadData(CONTENT_TYPE aeType);
    void UnloadDataRecurse(CONTENT_TYPE aeType);
    void UpdateWaterVisibility(NiNode* apWaterNode);
    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return TestStateBit(uiNodeState, auiBit); }
    static bool TestStateBit(unsigned int auiState, unsigned int auiBit) { return ((auiState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<void> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<void> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;

private:
    bool CheckNodeVisible(TESObjectCELL* apCurrentCell, bool abLoose);
    bool ShouldSplitObjects(const NiPoint3& aViewPosition);
    float GetRangeSq(const NiPoint3& aViewPosition);
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainUpdateManager {
public:
    bool RequestExistence(BGSTerrainNode* apNode, const BGSTerrainNode::CONTENT_TYPE& aeType);
};

// The terrain update manager and the object LOD range (unnamed data)
extern BGSTerrainUpdateManager* DAT_145a54490;
extern float DAT_145a5455c;


void BGSTerrainNode::Update(const NiPoint3& aViewPos, TESObjectCELL* apCurrentCell, unsigned int aeUpdateWhat) {
    if (pManager->bMapMode) {
        return;
    }

    CheckIntersectsLoadedRange();

    unsigned int uiChildUpdate = 0;
    bool bVisStrict;
    bool bVisLoose;
    if (apCurrentCell) {
        bVisStrict = CheckNodeVisible(apCurrentCell, false);
        bVisLoose = CheckNodeVisible(apCurrentCell, true);
    } else {
        bVisStrict = true;
        bVisLoose = true;
    }

    if (aeUpdateWhat == 0x20) {
        if (GetStateBit(14)) {
            UpdateBlocks(aViewPos, bVisLoose, bVisStrict, false, true);
        }
        return;
    }

    if (aeUpdateWhat == 0x80) {
        if (BlockHandle.IsLoaded()) {
            BGSDistantObjectBlock* pBlock = BlockHandle.Get();
            if (pBlock->bHasToggles) {
                pBlock->UpdateToggles();
            }
        }
        uiChildUpdate = 0x80;
    } else {
        if (pManager->bForceVisible) {
            bVisStrict = true;
            bVisLoose = true;
        }

        unsigned int uiUpdateTerrain = aeUpdateWhat & 1;
        if (uiUpdateTerrain) {
            if (UpdateTerrain(aViewPos, bVisLoose, bVisStrict)) {
                uiChildUpdate = 1;
            }
        }

        bool bUpdateBlocks = (aeUpdateWhat & 2) != 0;
        bool bUpdateVis = (aeUpdateWhat & 0x20) != 0;
        if (bUpdateBlocks || bUpdateVis) {
            if (UpdateBlocks(aViewPos, bVisLoose, bVisStrict, bUpdateBlocks, bUpdateVis)) {
                if (bUpdateBlocks) {
                    uiChildUpdate |= 2;
                }
                if (bUpdateVis) {
                    uiChildUpdate |= 0x20;
                }
            }
        }

        if (aeUpdateWhat & 0x80) {
            if (BlockHandle.IsLoaded()) {
                BGSDistantObjectBlock* pBlock = BlockHandle.Get();
                if (pBlock->bHasToggles) {
                    pBlock->UpdateToggles();
                }
            }
            uiChildUpdate |= 0x80;
        }

        if (aeUpdateWhat & 4) {
            if (UpdateTrees(aViewPos, bVisLoose, bVisStrict)) {
                uiChildUpdate |= 4;
            }
        }

        if ((aeUpdateWhat & 0x40) && !uiUpdateTerrain) {
            uiChildUpdate |= 0x40;
            if (GetStateBit(2) && GetLevel() == pManager->iMinLevel) {
                NiNode* pWater = ChunkHandle.Get()->spWaterNode;
                if (pWater) {
                    UpdateWaterVisibility(pWater);
                }
            }
        }
    }

    if (uiChildUpdate) {
        for (int i = 0; i < 4; ++i) {
            BGSTerrainNode* pChild = GetChild(i);
            if (pChild) {
                pChild->Update(aViewPos, apCurrentCell, uiChildUpdate);
            }
        }
    }
}

// src: PC_PDB_2019 0x1407c5600
bool BGSTerrainNode::UpdateBlocks(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose,
                                  bool abUpdateObjects, bool abUpdateVisibility)
{
    ScopedMemoryContext kContext(0x54);
    bool bSplit = false;
    const unsigned int uiState = uiNodeState;

    if (TestStateBit(uiState, 8)) {
        return false;
    }

    if (abUpdateObjects) {
        if (!abNodeVisibleLoose) {
            if (TestStateBit(uiState, 7) || TestStateBit(uiState, 6)) {
                StartFadeRecurse(NODE_FADE_OUT);
            }
            return false;
        }
        if (GetRangeSq(aViewPosition) >= DAT_145a5455c) {
            if (TestStateBit(uiState, 7) || TestStateBit(uiState, 6)) {
                StartFadeRecurse(NODE_FADE_OUT);
            }
            return false;
        }

        const bool bSplitState = GetStateBit(0);
        const bool bShouldSplit = ShouldSplitObjects(aViewPosition);
        if (bSplitState || bShouldSplit) {
            bSplit = true;
        } else if (GetLevel() <= 32 && !BlockHandle.pEntry) {
            DAT_145a54490->RequestExistence(this, CONTENT_OBJECTS);
        }

        if (GetStateBit(7)) {
            BGSDistantObjectBlock* pBlock = BlockHandle.Get();
            if (pBlock) {
                if (abNodeVisibleStrict) {
                    pBlock->pNode->SetAppCulled(false);
                } else {
                    pBlock->pNode->SetAppCulled(true);
                }
            }
        }
    }

    if (abUpdateVisibility && GetLevel() == pManager->iSegmentedBlockLevel) {
        UpdateBlockVisibility();
    }
    return bSplit;
}
}   // namespace f4m_1407c51b0

// @f4 0x1407c5470
namespace f4m_1407c5470 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class NiNode;
class BGSTerrainNode;

// src: PC_PDB_2019 (class name).  Reasoned: the culled flag is bit 0 of the flags word at +0x108.
class NiAVObject {
public:
    bool GetAppCulled() const { return (uiFlags & 1) != 0; }

    uint8_t unk00[0x108];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainChunk {
public:
    void Show();
    void Hide();

    BGSTerrainNode* pNode;
    NiAVObject* spLandMesh;
    NiNode* spWaterNode;
};

namespace BSResource {
    // A database entry; the loaded object is at +0x20.  src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        uint8_t unk00[0x20];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        T* Get() const { return pEntry->pData; }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (class and member names)
class BGSTerrainManager {
public:
    bool bMapMode;
    void* pWorld;
    void* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    enum CONTENT_TYPE {
        CONTENT_TERRAIN = 1
    };

    bool UpdateTerrain(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose);
    void UnloadData(CONTENT_TYPE aeType);
    void UnloadDataRecurse(CONTENT_TYPE aeType);
    void UpdateWaterVisibility(NiNode* apWaterNode);
    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return ((uiNodeState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<void> BlockHandle;
    BSResource::RHandleType<void> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<void> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;

private:
    bool ShouldSplitTerrain(const NiPoint3& aViewPosition);
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainUpdateManager {
public:
    bool RequestExistence(BGSTerrainNode* apNode, const BGSTerrainNode::CONTENT_TYPE& aeType);
};

// The terrain update manager (unnamed data)
extern BGSTerrainUpdateManager* DAT_145a54490;

// src: PC_PDB_2019 0x1407c5470
bool BGSTerrainNode::UpdateTerrain(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose)
{
    ScopedMemoryContext kContext(0x52);
    bool bSplit = false;
    const unsigned int uiLevel = GetLevel();

    if (GetStateBit(4)) {
        return false;
    }

    if (!abNodeVisibleLoose) {
        if (GetStateBit(2) || GetStateBit(3)) {
            if (!GetStateBit(0)) {
                UnloadData(CONTENT_TERRAIN);
            }
            for (int i = 0; i < 4; ++i) {
                BGSTerrainNode* pChild = GetChild(i);
                if (pChild) {
                    pChild->UnloadDataRecurse(CONTENT_TERRAIN);
                }
            }
        }
        return false;
    }

    if (GetStateBit(0) || ShouldSplitTerrain(aViewPosition)) {
        bSplit = true;
    } else if (uiLevel <= 32 && !ChunkHandle.pEntry) {
        DAT_145a54490->RequestExistence(this, CONTENT_TERRAIN);
    }

    if (GetStateBit(2)) {
        BGSTerrainChunk* pChunk = ChunkHandle.Get();
        NiNode* pWaterNode = pChunk->spWaterNode;
        if (pWaterNode && uiLevel == pManager->iMinLevel) {
            UpdateWaterVisibility(pWaterNode);
        }
        if (abNodeVisibleStrict) {
            if (!pChunk->spLandMesh || pChunk->spLandMesh->GetAppCulled()) {
                pChunk->Show();
            }
        } else {
            if (pChunk->spLandMesh && !pChunk->spLandMesh->GetAppCulled()) {
                pChunk->Hide();
            }
        }
    }
    return bSplit;
}
}   // namespace f4m_1407c5470

// @f4 0x1407c5600
namespace f4m_1407c5600 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class NiNode;
class BGSTerrainNode;
class BGSDistantObjectBlock;

// src: PC_PDB_2019 (class name).  Reasoned: the culled flag is bit 0 of the flags word at +0x108.
class NiAVObject {
public:
    bool GetAppCulled() const { return (uiFlags & 1) != 0; }

    uint8_t unk00[0x108];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class name).  Reasoned: the culling setter is virtual slot 45.
class NiAVObjectVirtuals {
public:
    virtual ~NiAVObjectVirtuals();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45
};

// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    void* pUnk00;
    NiAVObjectVirtuals* pNode;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainChunk {
public:
    void Show();
    void Hide();

    BGSTerrainNode* pNode;
    NiAVObject* spLandMesh;
    NiNode* spWaterNode;
};

namespace BSResource {
    // A database entry; the loaded object is at +0x20.  src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        uint8_t unk00[0x20];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        T* Get() const { return pEntry->pData; }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (class and member names)
class BGSTerrainManager {
public:
    bool bMapMode;
    void* pWorld;
    void* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    enum CONTENT_TYPE {
        CONTENT_TERRAIN = 1,
        CONTENT_OBJECTS = 2
    };

    enum NodeState {
        NODE_FADE_OUT = 0x10000
    };

    bool UpdateBlocks(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose,
                      bool abUpdateObjects, bool abUpdateVisibility);
    void StartFadeRecurse(NodeState aeState);
    void UpdateBlockVisibility();
    void UnloadData(CONTENT_TYPE aeType);
    void UnloadDataRecurse(CONTENT_TYPE aeType);
    void UpdateWaterVisibility(NiNode* apWaterNode);
    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return TestStateBit(uiNodeState, auiBit); }
    static bool TestStateBit(unsigned int auiState, unsigned int auiBit) { return ((auiState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<void> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<void> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;

private:
    bool ShouldSplitObjects(const NiPoint3& aViewPosition);
    float GetRangeSq(const NiPoint3& aViewPosition);
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainUpdateManager {
public:
    bool RequestExistence(BGSTerrainNode* apNode, const BGSTerrainNode::CONTENT_TYPE& aeType);
};

// The terrain update manager and the object LOD range (unnamed data)
extern BGSTerrainUpdateManager* DAT_145a54490;
extern float DAT_145a5455c;

// src: PC_PDB_2019 0x1407c5600
bool BGSTerrainNode::UpdateBlocks(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose,
                                  bool abUpdateObjects, bool abUpdateVisibility)
{
    ScopedMemoryContext kContext(0x54);
    bool bSplit = false;
    const unsigned int uiState = uiNodeState;

    if (TestStateBit(uiState, 8)) {
        return false;
    }

    if (abUpdateObjects) {
        if (!abNodeVisibleLoose) {
            if (TestStateBit(uiState, 7) || TestStateBit(uiState, 6)) {
                StartFadeRecurse(NODE_FADE_OUT);
            }
            return false;
        }
        if (GetRangeSq(aViewPosition) >= DAT_145a5455c) {
            if (TestStateBit(uiState, 7) || TestStateBit(uiState, 6)) {
                StartFadeRecurse(NODE_FADE_OUT);
            }
            return false;
        }

        const bool bSplitState = GetStateBit(0);
        const bool bShouldSplit = ShouldSplitObjects(aViewPosition);
        if (bSplitState || bShouldSplit) {
            bSplit = true;
        } else if (GetLevel() <= 32 && !BlockHandle.pEntry) {
            DAT_145a54490->RequestExistence(this, CONTENT_OBJECTS);
        }

        if (GetStateBit(7)) {
            BGSDistantObjectBlock* pBlock = BlockHandle.Get();
            if (pBlock) {
                if (abNodeVisibleStrict) {
                    pBlock->pNode->SetAppCulled(false);
                } else {
                    pBlock->pNode->SetAppCulled(true);
                }
            }
        }
    }

    if (abUpdateVisibility && GetLevel() == pManager->iSegmentedBlockLevel) {
        UpdateBlockVisibility();
    }
    return bSplit;
}
}   // namespace f4m_1407c5600

// @f4 0x1407c5790
namespace f4m_1407c5790 {
class NiPoint3;
class BGSTerrainNode;
struct BGSTerrainManager {
  char terrainSettings[44];
  int iTreeLevel;
};
struct BGSDistantTreeBlock {
  char groupAndInstanceData[128];
  bool bDoneLoading, bAttached, bAllVisible;
};
struct TreeEntry {
  char links[12];
  volatile unsigned control;
  char resourceData[16];
  BGSDistantTreeBlock *block;
  bool ready() const {
    unsigned state = control & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
extern float FUN_1407c8090(BGSTerrainNode *, const NiPoint3 &);
extern void FUN_1407c5d30(BGSTerrainNode *, int);
extern void FUN_1407c5f20(BGSTerrainNode *, int);
extern int FUN_1407af880(void *, BGSTerrainNode *, int, short, short);
extern void FUN_1407b00b0(BGSDistantTreeBlock *);
extern void FUN_1407b09c0(BGSDistantTreeBlock *);
extern void FUN_1407b0940(BGSDistantTreeBlock *);
extern void FUN_1407b03a0(BGSDistantTreeBlock *);
extern void *FUN_1407b4020(void *, void *);
struct TreeCache {
  char entries[0x22600];
  char queue[1];
};
struct TreeDatabase {
  char resourceBase[256];
  TreeCache cache;
};
extern TreeDatabase *DAT_145a1cc18;
extern void FUN_1407c7a80(void *, TreeCache **);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
extern float DAT_145a54560;
class BGSTerrainNode {
public:
  BGSTerrainManager *pManager;
  void *ChunkHandle, *BlockHandle;
  TreeEntry *TreeHandle;
  void *MapChunkHandle, *MapBlockHandle;
  BGSTerrainNode *pChildren, *pParent;
  unsigned uiNodeState, uiNodeNumber;
  short sBaseCellX, sBaseCellY;
  float fFade;
  static bool flag(unsigned value, unsigned bit) {
    return ((value >> bit) & 1) != 0;
  }
  bool state(unsigned bit) const { return ((uiNodeState >> bit) & 1) != 0; }
  bool UpdateTrees(const NiPoint3 &, bool, bool);
};

// src: PC_PDB_2019 0x1407c5790
bool BGSTerrainNode::UpdateTrees(const NiPoint3 &aViewPosition,
                                 bool abNodeVisibleStrict,
                                 bool abNodeVisibleLoose) {
  MemoryContext context(83);
  unsigned initialState = uiNodeState;
  unsigned level = (initialState >> 21) & 0x3fc;
  bool recurse = false;
  bool inRange = FUN_1407c8090(this, aViewPosition) < DAT_145a54560;
  if (level == (unsigned)pManager->iTreeLevel) {
    if (!abNodeVisibleLoose) {
      if (TreeHandle) {
        if (!(initialState & 1))
          FUN_1407c5d30(this, 4);
        uiNodeState &= ~0xc00;
        uiNodeState |= 0x200;
        for (int i = 0; i < 4; ++i) {
          BGSTerrainNode *child =
              pChildren ? &pChildren[static_cast<unsigned>(i)] : 0;
          if (child)
            FUN_1407c5f20(child, 4);
        }
      }
      return false;
    }
    if (!flag(initialState, 11) && inRange) {
      if (!TreeHandle) {
        if (FUN_1407af880(&TreeHandle, this, level, sBaseCellX, sBaseCellY) !=
            6) {
          uiNodeState &= ~0x600;
          uiNodeState |= 0x800;
        } else {
          for (BGSTerrainNode *node = this; node; node = node->pParent) {
            node->uiNodeState &= ~0xa00;
            node->uiNodeState |= 0x400;
          }
        }
      } else if (TreeHandle->ready()) {
        if (!TreeHandle->block->bAttached) {
          FUN_1407b00b0(TreeHandle->block);
          uiNodeState |= 0x2000;
        }
        if (state(13)) {
          if (state(14))
            FUN_1407b09c0(TreeHandle->block);
          else
            TreeHandle->block->bAllVisible = true;
          FUN_1407b0940(TreeHandle->block);
          uiNodeState &= ~0x2000;
        }
      }
    } else if (!inRange && TreeHandle && TreeHandle->ready() && !state(14)) {
      FUN_1407b03a0(TreeHandle->block);
      FUN_1407b4020(&TreeHandle, 0);
      {
        TreeCache *cache = &DAT_145a1cc18->cache;
        void *queue = cache->queue;
        for (unsigned i = 0; i < 128; ++i)
          FUN_1407c7a80(queue, &cache);
      }
    }
  } else if (level > (unsigned)pManager->iTreeLevel) {
    if (inRange)
      recurse = true;
    else if (flag(initialState, 10)) {
      {
        if (!state(0))
          FUN_1407c5d30(this, 4);
        uiNodeState &= ~0xc00;
        uiNodeState |= 0x200;
        for (int i = 0; i < 4; ++i) {
          BGSTerrainNode *child =
              pChildren ? &pChildren[static_cast<unsigned>(i)] : 0;
          if (child)
            FUN_1407c5f20(child, 4);
        }
      }
      {
        TreeCache *cache = &DAT_145a1cc18->cache;
        void *queue = cache->queue;
        for (unsigned i = 0; i < 128; ++i)
          FUN_1407c7a80(queue, &cache);
      }
    }
  }
  return recurse;
}
}   // namespace f4m_1407c5790

// @f4 0x1407c5d30
namespace f4m_1407c5d30 {
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;

// Switches the thread's allocation context for one scope.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    int32_t saved;
};

// The loaded data behind a resource handle.
struct ResourceData {
    uint8_t unknown00[0x21];
    bool firstReady;
    uint8_t unknown22[7];
    bool secondReady;
};

// A streamed resource entry.
struct ResourceEntry {
    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }

    uint8_t unknown00[0xc];
    volatile uint32_t flags;
    uint8_t unknown10[0x10];
    ResourceData* data;
};

// A handle to a streamed resource.
struct ResourceHandle {
    ResourceEntry* operator->() const { return entry; }

    ResourceEntry* entry;
};

void FUN_1407b9780(ResourceData* data);
void FUN_1407bcdb0(ResourceHandle* handle, void* replacement);
void FUN_1407a79a0(ResourceData* data);
void FUN_1407ab230(ResourceHandle* handle, void* replacement);
void FUN_1407b03a0(ResourceData* data);
void FUN_1407b4020(ResourceHandle* handle, void* replacement);

// An object whose resources stream in and out.
struct StreamedResources {
    void FUN_1407c5d30(uint32_t which);

    uint64_t unknown00;
    ResourceHandle first;
    ResourceHandle second;
    ResourceHandle third;
    ResourceHandle firstAlternate;
    ResourceHandle secondAlternate;
    uint8_t unknown30[0x10];
    uint32_t unknownBit : 1;
    uint32_t firstState : 4;
    uint32_t secondState : 4;
    uint32_t thirdState : 3;
    uint32_t unknownBits : 11;
    uint32_t priority : 8;
};

// Releases the resources selected by which and marks them as unloaded.
void StreamedResources::FUN_1407c5d30(uint32_t which)
{
    MemoryContextScope context(0x51);
    if (which & 1) {
        if (priority <= 8 && first.entry && first->IsLoaded()) {
            FUN_1407b9780(first->data);
        }
        FUN_1407bcdb0(&first, 0);
        firstState = 1;
    }
    if (which & 2) {
        if (second.entry && second->IsLoaded() && second->data) {
            FUN_1407a79a0(second->data);
        }
        FUN_1407ab230(&second, 0);
        secondState = 1;
    }
    if (which & 0x10) {
        if (priority <= 8 && firstAlternate.entry && firstAlternate->IsLoaded() && firstAlternate->data->firstReady) {
            FUN_1407b9780(firstAlternate->data);
        }
        FUN_1407bcdb0(&firstAlternate, 0);
        if (secondAlternate.entry && secondAlternate->IsLoaded() && secondAlternate->data->secondReady) {
            FUN_1407a79a0(secondAlternate->data);
        }
        FUN_1407ab230(&secondAlternate, 0);
    }
    if (which & 4) {
        if (third.entry && third->IsLoaded()) {
            FUN_1407b03a0(third->data);
        }
        thirdState = 1;
        FUN_1407b4020(&third, 0);
    }
}
}   // namespace f4m_1407c5d30
