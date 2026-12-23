// src/f4staging/f4blk_142840000_d_f4_mbstalignedheaparrayallocator-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"

// @f4 0x14284df50
#pragma push_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14284df50 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS

class NiRTTI;
class NiCamera;
class NiNode;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSCompoundFrustum;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
class BSCuller;
namespace CullingJob { struct SubGroup; }

// The thread saves its current memory context while it builds the scene lists.
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
    unsigned previous;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// Overloaded virtuals appear in reverse order here. The non-const IsNode is slot 4 (+0x20).
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;      // +0x10
    virtual NiNode* IsNode();                   // +0x20
    virtual const NiNode* IsNode() const;       // +0x18
    virtual void* IsSwitchNode();               // +0x28
    virtual void* IsFadeNode();                 // +0x30
    virtual BSMultiBoundNode* IsMultiBoundNode();   // +0x38
};

class NiAVObject : public NiObject {
public:
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
    char sceneTransforms[0xb0 - 0x10];
    NiBound m_kWorldBound;   // 0xb0
    char previousTransformAndCollision[0x108 - 0xc0];
    unsigned __int64 m_uFlags;   // 0x108
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned i) const { return m_pBase[i]; }
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    unsigned GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned i) const {
        if (m_kChildren.GetSize() <= i)
            return 0;
        return m_kChildren.GetAt(i);
    }
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int m_uiAccumulatedNodeCount;
    char pad13c[4];
};

// GetMultiBoundRoom occupies slot 67 after the unused virtuals.
class BSMultiBoundNode : public NiNode {
public:
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61();
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual BSMultiBoundRoom* GetMultiBoundRoom();   // +0x218
    char pad140[0x10];
};

template <class T> class NiTListItem {
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};
template <class T> class NiTPointerList {
public:
    bool IsEmpty() const { return m_uiCount == 0; }
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& kPos) const {
        T& element = kPos->m_element;
        kPos = kPos->m_pkNext;
        return element;
    }
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

class BSMultiBoundRoom : public BSMultiBoundNode {
public:
    NiTPointerList<BSPortal*> kPortalList;   // 0x150
};

class BSPortalSharedNode : public NiNode {};

class BSPortal {
public:
    char occlusionPlane[0x130];
    BSMultiBoundRoom* pMultiBoundRoom[2];          // 0x130
    NiPointer<BSPortalSharedNode> spSharedGeometry;   // 0x140
};

class BSPortalGraph : public NiRefObject {
public:
    bool IsCompatibleEntry(BSPortalGraphEntry* apEntry);
    NiTPointerList<void*> lOccluderList;   // 0x10
    NiTPointerList<BSPortal*> lPortalList;   // 0x28
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> lMultiBoundRoomList;   // 0x40
    char pad58[0xc0 - 0x58];
    unsigned int uiWorldID;   // 0xc0
};

struct RoomArray : BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> {
    typedef NiPointer<BSMultiBoundRoom> Item;
    struct iterator {
        Item* pItem;
        iterator(Item* apItem) : pItem(apItem) {}
        Item& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& rhs) const { return pItem != rhs.pItem; }
    };
    bool empty() const { return !size; }
    iterator begin() { return empty() ? 0 : static_cast<Item*>(data); }
    iterator end() { return empty() ? 0 : static_cast<Item*>(data) + size; }
};

typedef NiPointer<BSMultiBoundRoom> RoomPtr;
class BSCullingGroup;
class BSCullingProcess;
// The array uses the 16-byte aligned allocator. Its shared nested type has a longer name.
typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator GroupAllocator;
typedef BSTArray<BSCullingGroup, GroupAllocator> GroupArray;

namespace DrawWorld {
void LightUpdate();
void BuildSceneLists(BSCullingProcess* apCullingProcess, BSCullingGroup& aCullingGroup, BSCullingGroup& aNonShadowCullingGroup,
                     BSCullingGroup& aUmbraCullingGroup, GroupArray& aRoomAndPortalGroups, bool abExcludeRoomsAndPortals);
}

class BSPortalGraphEntry : public NiRefObject {
    friend void DrawWorld::BuildSceneLists(BSCullingProcess*, BSCullingGroup&, BSCullingGroup&, BSCullingGroup&, GroupArray&, bool);
public:
    void SetPortalGraph(BSPortalGraph* apPortalGraph);
    void ClearVisibility();
protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apSpace) const;
    void AddVisibilityToMap(void* apSpace, BSCompoundFrustum* apCompoundFrustum);
public:
    BSPortalGraph* pPortalGraph;   // 0x10
    RoomArray lMultiBoundRoomAccumList;   // 0x18
    char pad30[0x138 - 0x30];
    bool bVisibleUnboundSpace;   // 0x138
    bool bEnableAccumulation;    // 0x139
    int kRootVisibilityType;     // 0x13c
    unsigned int uiWorldID;      // 0x140
};

class BSCullingProcess {
public:
    bool AddShared(NiAVObject* apObject);
    char pad0[0x18];
    const NiCamera* m_pkCamera;   // 0x18
    char pad20[0x150 - 0x20];
    BSPortalGraphEntry* pPortalGraphEntry;   // 0x150
};

template <class T, class A, int N> class BSTObjectArena {
public:
    ~BSTObjectArena();
    char data[0x38];
};

class BSCullingGroup {
public:
    struct CullerArenaAlloc {};
    ~BSCullingGroup() { Cleanup(true, true); }
    void Cleanup(bool abCleanP1, bool abCleanP2);
    void StartAdding(const NiCamera* apCamera);
    void Add(NiAVObject* apObj, const NiBound& aBound, unsigned int aFlags);
    void SetCompoundFrustum(BSCompoundFrustum* apCompoundFrustum);
    float pCullingPlanes[24];   // 0x0
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;   // 0x60
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;   // 0x98
    BSCuller* pCurN;   // 0xd0
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;   // 0xd8
    BSCuller* pCurP1;   // 0x110
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;   // 0x118
    BSCuller* pCurP2;   // 0x150
    BSCompoundFrustum* pCompoundFrustum;   // 0x158
    const NiCamera* pCamera;   // 0x160
    bool bUseExistingVis;   // 0x168
    bool bCallFadeNodeOnVisible;   // 0x169
    bool bIgnorePrecull;   // 0x16a
};

// The aligned array appends a default group and returns its index.
extern unsigned int FUN_1428590d0(GroupArray* self);

inline bool SetGroupsAllocSize(GroupArray& arr, unsigned n) {
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&arr);
    return arr.SetAllocSize(functor, arr.iAllocSize, n, sizeof(BSCullingGroup));
}

class ShadowSceneNode : public NiNode {
public:
    class BSCompoundFrustum* BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal);
    char pad140[0x14c - 0x140];
    unsigned int uiVisibleShadowLights;   // 0x14c
    char pad150[0x238 - 0x150];
    BSPortalGraph* pBSPortalGraph;   // 0x238
};

namespace BSPreCulledObjects {
bool QEnabled();
void AddToCullingGroup(BSCullingGroup& arCullingGroup, BSCullingGroup& arNonShadowCullingGroup);
}

extern ShadowSceneNode* DAT_146721b70;
extern NiAVObject* DAT_146723208;
extern NiAVObject* DAT_146723210;
extern NiAVObject* DAT_14609a030;
extern bool DAT_14672327a;
extern const NiRTTI DAT_145c08ec0;

static inline void AddVisibleChild(NiNode* apNode, unsigned i, BSCullingGroup& arGroup) {
    NiAVObject* pChild = apNode->GetAt(i);
    if (pChild && !pChild->GetAppCulled())
        arGroup.Add(pChild, pChild->m_kWorldBound, 0);
}

static __forceinline void AddChildren(NiNode* node, BSCullingGroup& group) {
    for (unsigned i = 0; node && i < node->GetArrayCount(); ++i) {
        NiAVObject* child = node->m_kChildren.GetAt(i);
        if (child)
            group.Add(child, child->m_kWorldBound, 0);
    }
}

static __forceinline BSCullingGroup& AddGroup(GroupArray& groups) {
    unsigned index = FUN_1428590d0(&groups);
    return static_cast<BSCullingGroup*>(groups.pBuffer)[index];
}

// src: PC_PDB_2019 0x14284df50
void DrawWorld::BuildSceneLists(BSCullingProcess* apCullingProcess, BSCullingGroup& aCullingGroup, BSCullingGroup& aNonShadowCullingGroup,
                                BSCullingGroup& aUmbraCullingGroup, GroupArray& aRoomAndPortalGroups, bool abExcludeRoomsAndPortals) {
    MemoryContext context(0x19);
    ShadowSceneNode* pShadowSceneNode = DAT_146721b70;
    BSPortalGraphEntry* pEntry = apCullingProcess->pPortalGraphEntry;
    BSCullingGroup* pGroups = static_cast<BSCullingGroup*>(aRoomAndPortalGroups.pBuffer);
    if (pGroups) {
        unsigned uiGroups = aRoomAndPortalGroups.size;
        for (unsigned i = 0; i < uiGroups; ++i, ++pGroups)
            pGroups->~BSCullingGroup();
        aRoomAndPortalGroups.size = 0;
    }
    AddVisibleChild(pShadowSceneNode, 0, aNonShadowCullingGroup);
    AddVisibleChild(pShadowSceneNode, 1, aNonShadowCullingGroup);
    if (BSPreCulledObjects::QEnabled()) {
        BSPreCulledObjects::AddToCullingGroup(aUmbraCullingGroup, aNonShadowCullingGroup);
        DrawWorld::LightUpdate();
        aUmbraCullingGroup.Add(DAT_14609a030, DAT_14609a030->m_kWorldBound, 0);
    }
    bool bShadowsOnly = BSPreCulledObjects::QEnabled() && DAT_146721b70->uiVisibleShadowLights > 0;
    if (!BSPreCulledObjects::QEnabled() || bShadowsOnly) {
        if (!bShadowsOnly) {
            NiAVObject* pChild2 = pShadowSceneNode->GetAt(2);
            if (pChild2 && !pChild2->GetAppCulled()) {
                NiNode* pNode2 = pChild2->IsNode();
                if (pNode2) {
                    NiAVObject* pSub = pNode2->GetAt(0);
                    if (pSub && !pSub->GetAppCulled()) {
                        NiNode* pSubNode = pSub->IsNode();
                        if (pSubNode) {
                            AddVisibleChild(pSubNode, 0, aNonShadowCullingGroup);
                            AddVisibleChild(pSubNode, 1, aNonShadowCullingGroup);
                            AddVisibleChild(pSubNode, 2, aCullingGroup);
                        }
                    }
                    AddVisibleChild(pNode2, 1, aNonShadowCullingGroup);
                    AddVisibleChild(pNode2, 2, aNonShadowCullingGroup);
                }
            }
        }
        bool bVisibleUnboundSpace = pEntry->bVisibleUnboundSpace;
        NiNode* pRoot = pShadowSceneNode->GetAt(3)->IsNode();
        BSPortalGraph* pPortalGraph = pEntry->pPortalGraph;
        SetGroupsAllocSize(aRoomAndPortalGroups, pPortalGraph->lMultiBoundRoomList.size * 10);
        if (bVisibleUnboundSpace) {
            if (!DAT_146723208) {
                if (pRoot && !pRoot->GetAppCulled()) {
                    for (unsigned i = 0; i < pRoot->GetArrayCount(); ++i) {
                        NiAVObject* pChild = pRoot->m_kChildren.GetAt(i);
                        if (!pChild)
                            continue;
                        NiNode* pNode = pChild->IsNode();
                        if (!pNode || pNode->GetAppCulled())
                            continue;
                        pNode->m_uFlags |= 0x40000000000ull;
                        if (i < 1) {
                            if (!bShadowsOnly)
                                aNonShadowCullingGroup.Add(pChild, pChild->m_kWorldBound, 0);
                            continue;
                        }
                        for (unsigned j = 0; j < pNode->GetArrayCount(); ++j) {
                            NiAVObject* pSub = pNode->m_kChildren.GetAt(j);
                            if (!pSub)
                                continue;
                            if (j == 0 || j == 1 || j == 4)
                                continue;
                            if (DAT_14672327a && j == 2)
                                continue;
                            NiNode* pSubNode = pSub->IsNode();
                            if (pSubNode) {
                                if (pSubNode->GetAppCulled())
                                    continue;
                                unsigned k = 0;
                                if (j == 3 || j == 9) {
                                    for (; k < pSubNode->GetArrayCount(); ++k) {
                                        NiAVObject* pObj = pSubNode->m_kChildren.GetAt(k);
                                        if (!pObj || pObj->GetAppCulled())
                                            continue;
                                        if (j == 3 && pObj->GetRTTI() == &DAT_145c08ec0) {
                                            AddChildren(static_cast<NiNode*>(pObj), aCullingGroup);
                                        } else
                                            aCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                                    }
                                } else if (j == 2) {
                                    if (!bShadowsOnly) {
                                        for (; k < pSubNode->GetArrayCount(); ++k) {
                                            NiAVObject* pObj = pSubNode->m_kChildren.GetAt(k);
                                            if (pObj && !pObj->GetAppCulled())
                                                aNonShadowCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                                        }
                                    }
                                }
                            } else if (!pSub->GetAppCulled())
                                aCullingGroup.Add(pSub, pSub->m_kWorldBound, 0);
                        }
                    }
                }
            } else {
                if (!bShadowsOnly)
                    AddVisibleChild(pRoot, 0, aNonShadowCullingGroup);
                NiNode* pLODRoot = DAT_146723208 ? DAT_146723208->IsNode() : 0;
                if (pLODRoot && !pLODRoot->GetAppCulled()) {
                    pLODRoot->m_uFlags |= 0x40000000000ull;
                    for (unsigned i = 0; i < pLODRoot->GetArrayCount(); ++i) {
                        NiAVObject* pChild = pLODRoot->m_kChildren.GetAt(i);
                        if (!pChild)
                            continue;
                        if (i == 0 || i == 1 || i == 4)
                            continue;
                        NiNode* pNode = pChild->IsNode();
                        if (!pNode || pNode->GetAppCulled())
                            continue;
                        unsigned k = 0;
                        if (i == 3 || i == 9) {
                            for (; k < pNode->GetArrayCount(); ++k) {
                                NiAVObject* pObj = pNode->m_kChildren.GetAt(k);
                                if (!pObj || pObj->GetAppCulled())
                                    continue;
                                if (i == 3 && pObj->GetRTTI() == &DAT_145c08ec0) {
                                    AddChildren(static_cast<NiNode*>(pObj), aCullingGroup);
                                } else
                                    aCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                            }
                        } else if (i != 2) {
                            // Only the room branch remains once we set aside the non-shadow children.
                            if (i != 7)
                                continue;
                            for (; k < pNode->GetArrayCount(); ++k) {
                                NiAVObject* pObj = pNode->m_kChildren.GetAt(k);
                                BSMultiBoundNode* pMultiBound = pObj->IsMultiBoundNode();
                                if (pMultiBound && pMultiBound->GetMultiBoundRoom()) {
                                    if (!abExcludeRoomsAndPortals) {
                                        BSMultiBoundRoom* pRoom = pMultiBound->GetMultiBoundRoom();
                                        BSCullingGroup& group = AddGroup(aRoomAndPortalGroups);
                                        group.StartAdding(apCullingProcess->m_pkCamera);
                                        group.bCallFadeNodeOnVisible = true;
                                        group.SetCompoundFrustum(pEntry->GetVisibilityFromMap(pRoom));
                                        for (unsigned m = 0; m < pRoom->GetArrayCount(); ++m) {
                                            NiAVObject* pLeaf = pRoom->m_kChildren.GetAt(m);
                                            if (pLeaf && !pLeaf->GetAppCulled())
                                                group.Add(pLeaf, pLeaf->m_kWorldBound, 0);
                                        }
                                    }
                                } else if (!pObj->GetAppCulled())
                                    aCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                            }
                        } else {
                            if (!bShadowsOnly) {
                                for (; k < pNode->GetArrayCount(); ++k) {
                                    NiAVObject* pObj = pNode->m_kChildren.GetAt(k);
                                    if (pObj && !pObj->GetAppCulled())
                                        aNonShadowCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                                }
                            }
                        }
                    }
                }
            }
        } else if (!bShadowsOnly)
            aNonShadowCullingGroup.Add(DAT_146723210, DAT_146723210->m_kWorldBound, 0);

        if (!DAT_146721b70->pBSPortalGraph || !DAT_146721b70->pBSPortalGraph->IsCompatibleEntry(pEntry)) {
            pPortalGraph = DAT_146721b70->pBSPortalGraph;
            pEntry->SetPortalGraph(pPortalGraph);
            pEntry->uiWorldID = pPortalGraph ? pPortalGraph->uiWorldID : 0;
            pEntry->ClearVisibility();
        }
        if (pEntry->bEnableAccumulation && !BSPreCulledObjects::QEnabled()) {
            RoomArray* pRooms;
            if (pPortalGraph && (pRooms = &pEntry->lMultiBoundRoomAccumList)) {
                RoomArray::iterator it = pRooms->begin(), last = pRooms->end();
                for (; it != last; ++it) {
                    RoomPtr spRoom(*it);
                    if (!spRoom)
                        continue;
                    if (!bVisibleUnboundSpace || !DAT_146723208) {
                        BSCullingGroup& group = AddGroup(aRoomAndPortalGroups);
                        group.StartAdding(apCullingProcess->m_pkCamera);
                        group.bCallFadeNodeOnVisible = true;
                        group.SetCompoundFrustum(pEntry->GetVisibilityFromMap(spRoom));
                        for (unsigned m = 0; m < spRoom->GetArrayCount(); ++m) {
                            NiAVObject* pLeaf = spRoom->m_kChildren.GetAt(m);
                            if (pLeaf && !pLeaf->GetAppCulled())
                                group.Add(pLeaf, pLeaf->m_kWorldBound, 0);
                        }
                    }
                    if (!spRoom->kPortalList.IsEmpty()) {
                        NiTListItem<BSPortal*>* pos = spRoom->kPortalList.GetHeadPos();
                        while (pos) {
                            BSPortal* pPortal = spRoom->kPortalList.GetNext(pos);
                            if (pPortal && apCullingProcess->AddShared(pPortal->spSharedGeometry)) {
                                BSPortalSharedNode* pShared = pPortal->spSharedGeometry;
                                if (pShared) {
                                    BSCompoundFrustum* pFrustum = DAT_146721b70->BuildSharedCompoundFrustum(apCullingProcess, pPortal);
                                    if (pFrustum) {
                                        BSCullingGroup& group = AddGroup(aRoomAndPortalGroups);
                                        group.StartAdding(apCullingProcess->m_pkCamera);
                                        group.bCallFadeNodeOnVisible = true;
                                        group.SetCompoundFrustum(pFrustum);
                                        pEntry->AddVisibilityToMap(pPortal->spSharedGeometry, pFrustum);
                                        for (unsigned m = 0; m < pShared->GetArrayCount(); ++m) {
                                            NiAVObject* pLeaf = pShared->m_kChildren.GetAt(m);
                                            if (pLeaf && !pLeaf->GetAppCulled())
                                                group.Add(pLeaf, pLeaf->m_kWorldBound, 0);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (bVisibleUnboundSpace && pPortalGraph) {
                NiTListItem<BSPortal*>* pos = pPortalGraph->lPortalList.GetHeadPos();
                while (pos) {
                    BSPortal* pPortal = pPortalGraph->lPortalList.GetNext(pos);
                    if (pPortal && apCullingProcess->AddShared(pPortal->spSharedGeometry)) {
                        BSPortalSharedNode* pShared = pPortal->spSharedGeometry;
                        if (pShared) {
                            BSCullingGroup& group = AddGroup(aRoomAndPortalGroups);
                            group.StartAdding(apCullingProcess->m_pkCamera);
                            group.bCallFadeNodeOnVisible = true;
                            group.SetCompoundFrustum(pEntry->GetVisibilityFromMap(pShared));
                            for (unsigned m = 0; m < pShared->GetArrayCount(); ++m) {
                                NiAVObject* pLeaf = pShared->m_kChildren.GetAt(m);
                                if (pLeaf && !pLeaf->GetAppCulled())
                                    group.Add(pLeaf, pLeaf->m_kWorldBound, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    AddVisibleChild(pShadowSceneNode, 6, aNonShadowCullingGroup);
    AddVisibleChild(pShadowSceneNode, 7, aNonShadowCullingGroup);
    AddVisibleChild(pShadowSceneNode, 10, aNonShadowCullingGroup);
}
}   // namespace f4m_14284df50
#pragma pop_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
