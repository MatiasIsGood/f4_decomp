// src/f4staging/f4blk_1403b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Setting.h"

// @f4 0x1403b15f0
namespace f4m_1403b15f0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1403b15f0
{
    uint32_t saved;
    ScopedMemoryContext_1403b15f0(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~ScopedMemoryContext_1403b15f0() throw() { DAT_146a8c9c0 = saved; }
};

class TESObjectLAND
{
public:
    virtual ~TESObjectLAND();
};

class TESObjectCELL
{
public:
    void SetLand(TESObjectLAND* apLand);

    char pad00[0x40];
    unsigned short sCellFlags;      // 0x40
    char pad42[0x16];
    TESObjectLAND* pCellLand;       // 0x58
};

// src: PC_PDB_2019 0x1403b15f0
void TESObjectCELL::SetLand(TESObjectLAND* apLand)
{
    if (!(sCellFlags & 1) && pCellLand != apLand)
    {
        ScopedMemoryContext_1403b15f0 scope(0x69);
        delete pCellLand;
        pCellLand = apLand;
    }
}
}   // namespace f4m_1403b15f0

// @f4 0x1403b17d0
namespace f4m_1403b17d0 {
class TESFile;
class NavMesh;
// Holds one reference taken by the constructor; the receiving array owns it.
struct PtrHolder {
    NavMesh* pPtr;
    PtrHolder(NavMesh* p);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

extern "C" void FUN_1403c4720(void* self);
extern "C" uint32_t FUN_140126bf0(void* self, PtrHolder* h, bool flag);

extern BSReadWriteLock DAT_145a05fd0;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    BSTSmartPointer& operator=(T* pNew) {
        if (pPtr != pNew) {
            if (pNew) _InterlockedIncrement(&pNew->refCount);
            T* pOld = pPtr;
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->refCount) == 0) pOld->DeleteThis(1);
        }
        return *this;
    }
    ~BSTSmartPointer() {
        if (pPtr && _InterlockedDecrement(&pPtr->refCount) == 0)
            pPtr->DeleteThis(1);
    }
    T* pPtr;
};

class TESFile {
public:
    uint8_t unk[0x338];
};
extern uint32_t MaskDwordAt334By1(const uint32_t* file);

class TESForm {
public:
    virtual void DeleteThis(unsigned flags);
    TESFile* GetFile(int idx);
    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
};

class NavMesh : public TESForm {
public:
    uint8_t unk18[0x18];
    volatile long refCount;
};

typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> NavMeshPtr;

inline PtrHolder::PtrHolder(NavMesh* p) : pPtr(p) { if (p) _InterlockedIncrement(&p->refCount); }

class ObjArray {
public:
    uint32_t Add(PtrHolder* h, bool flag);
};

class NavMeshArray : public ObjArray {
public:
    NavMesh** data;
    uint8_t unk08[8];
    uint32_t count;
    void RemoveNavMesh(NavMeshPtr mesh);
    NavMesh* FindByID(uint32_t id) {
        for (uint32_t i = 0; i < count; ++i) {
            if (data[i]->iFormID == id)
                return data[i];
        }
        return 0;
    }
};

class TESObjectCELL {
public:
    void CellRefLockEnter();
    bool ReplaceNavmeshByID(unsigned int auiOldNavmeshID, const NavMeshPtr& arspNewMesh);

    uint8_t unk00[0x40];
    uint16_t sCellFlags;
    uint8_t unk42[0x26];
    NavMeshArray* pNavMeshes;
    uint8_t unk70[0x50];
    BSSpinLock kSpinLock;
};

// src: PC_PDB_2019 0x1403b17d0
bool TESObjectCELL::ReplaceNavmeshByID(unsigned int auiOldNavmeshID, const NavMeshPtr& arspNewMesh) {
    bool replaced = false;
    FUN_1403c4720(this);
    NavMeshArray* pArray = pNavMeshes;
    if (pArray) {
        DAT_145a05fd0.LockForRead();
        NavMeshPtr spOld(pArray->FindByID(auiOldNavmeshID));
        DAT_145a05fd0.UnlockRead();
        NavMesh* old = spOld.pPtr;
        if ((old->GetFile(-1) && !static_cast<uint8_t>(MaskDwordAt334By1(reinterpret_cast<const uint32_t*>(old->GetFile(-1))))) || (sCellFlags & 0x10)) {
            PtrHolder holder(arspNewMesh.pPtr);
            FUN_140126bf0(pNavMeshes, &holder, true);
            pNavMeshes->RemoveNavMesh(spOld);
            replaced = true;
        }
    }
    kSpinLock.Unlock();
    return replaced;
}
}   // namespace f4m_1403b17d0

// @f4 0x1403b1af0
namespace f4m_1403b1af0 {
// Switches the thread's memory context; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiAVObject;

// src: RTTI. Only the slots this unit calls are named; the rest keep their vtable index.
class NiNode {
public:
    virtual ~NiNode();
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
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);   // slot 58, src: modding community
};

// Intrusive reference-counted pointer.  src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        T* object = other.m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectCELL;
class BSPortalGraph;
class bhkWorld;
class TESObjectLAND;

// src: PC_PDB_2019 (class name)
struct CellAttachDetachEvent {
    TESObjectCELL* pCell;
    int iType;
};

namespace CellAttachDetachEventSource {
    void NotifyCellAttachDetach(const CellAttachDetachEvent& event);
}

// src: PC_PDB_2019 (class name)
class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool ignoreBuffered);

    struct LoadedArea {
        uint8_t unk00[0x40];
        bool bDirty;
    };

    uint8_t unk000[0x58];
    TESObjectCELL* pInteriorCell;
    uint8_t unk060[0x130 - 0x60];
    LoadedArea* pLoadedArea;
};

// src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    bhkWorld* GetbhkWorld() const;
};

// src: PC_PDB_2019 (class name)
class bhkWorld {
public:
    uint8_t unk000[0x172];
    bool bWaitForCollision;
};

// src: PC_PDB_2019 (class name)
class ExteriorCellSingleton {
public:
    bhkWorld* pWorld;
};

// src: PC_PDB_2019 (class name)
class BGSLargeRefData {
public:
    void HandleCellAttachDetach(TESObjectCELL* cell, bool attach);
};

// src: PC_PDB_2019 (class name)
class TESWorldSpace {
public:
    BSPortalGraph* GetPortalGraph();

    uint8_t unk000[0x258];
    BGSLargeRefData kLargeRefData;
};

// src: PC_PDB_2019 (class name)
class ShadowSceneNode {
public:
    void SetPortalGraph(BSPortalGraph* graph);
};

// src: PC_PDB_2019 (class name)
class NavMeshObstacleManager {
public:
    void QueueUpdateAllObstacle();
};

// src: PC_PDB_2019 (class name)
class BGSGrassManager {
public:
    void AddCellGrass(TESObjectCELL& cell, volatile bool* cancel);

    bool unk00;
    bool bUseTasks;
};

// src: PC_PDB_2019 (class name)
class AddCellGrassTask {
public:
    static void CreateGrassLoadTaskForCell(TESObjectCELL& cell);
};

// src: PC_PDB_2019 (class name)
struct LOADED_CELL_DATA {
    uint8_t unk000[0x1b8];
    BSPortalGraph* pPortalGraph;
    uint8_t unk1C0[0x1f8 - 0x1c0];
    uint64_t uiGrassTime;
    uint8_t unk200[0x208 - 0x200];
    int iGrassState;
    int iVisState;
};

struct GameSettingsFlags {
    uint8_t unk000[0xe00];
    uint8_t ucFlags;
};

extern TES* DAT_145aa4288;
extern ExteriorCellSingleton* DAT_1458d0a90;
extern bool DAT_1458d08b0;
extern ShadowSceneNode* DAT_146721b70;
extern NavMeshObstacleManager* DAT_1458d0af8;
extern float DAT_1438c4e48;
extern const float DAT_142c54438;
extern uint64_t DAT_145b5b6d8;
extern uint32_t DAT_1436e9ca8;
extern GameSettingsFlags* DAT_145aa4388;
extern BGSGrassManager* DAT_1458d0a98;

// src: PC_PDB_2019 (class name)
class TESObjectCELL : public TESForm {
public:
    void AttachToWorld(NiNode* apRoot);
    void AttachCombinedObjectArt();
    NiNode* Load3D();
    void SetupCellHfCollision();
    void AttachToPortalGraph();
    void SetWaterObjectsDisabled(bool disabled);
    void LoadAndAttachVisibilityData();

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool IsDestroyed() const { return (iFormFlags >> 13) & 1; }
    BSPortalGraph* GetPortalGraph() const
    {
        if (pLoadedData && pLoadedData->pPortalGraph) {
            return pLoadedData->pPortalGraph;
        }
        if (!IsInterior() && pWorldSpace) {
            return pWorldSpace->GetPortalGraph();
        }
        return nullptr;
    }

private:
    void CellRefLockEnter();
    void AttachToWorldRefHelper(const NiPointer<TESObjectREFR>& ref, bool notCurrent) const;

public:
    uint8_t unk020[0x40 - 0x20];
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    NiPointer<TESObjectREFR>* pReferences;   // ReferencesA (BSTArray data)
    uint32_t uiReferenceCapacity;
    uint32_t pad7C;
    uint32_t uiReferenceCount;
    uint32_t pad84;
    uint8_t unk088[0xc0 - 0x88];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

// src: PC_PDB_2019 0x1403b1af0
void TESObjectCELL::AttachToWorld(NiNode* apRoot)
{
    MemoryContextScope context(103);
    CellAttachDetachEvent preAttach = { this, 0 };
    CellAttachDetachEventSource::NotifyCellAttachDetach(preAttach);
    if (DAT_145aa4288->IsCellLoaded(this, false)) {
        AttachCombinedObjectArt();
    }
    NiNode* node = Load3D();
    cCellState = 7;
    apRoot->AttachChild(reinterpret_cast<NiAVObject*>(node), true);
    bhkWorld* world = IsInterior() ? spExtraList->GetbhkWorld() : DAT_1458d0a90->pWorld;
    if (world) {
        if (!IsInterior()) {
            SetupCellHfCollision();
        }
        world->bWaitForCollision = !DAT_1458d08b0;
    }
    if (!IsInterior() && pWorldSpace) {
        pWorldSpace->kLargeRefData.HandleCellAttachDetach(this, true);
    }
    BSPortalGraph* graph = GetPortalGraph();
    if (!IsDestroyed()) {
        DAT_146721b70->SetPortalGraph(graph);
    }
    AttachToPortalGraph();
    TES* tes = DAT_145aa4288;
    const bool notCurrent = IsInterior() ? tes->pInteriorCell != this : tes->pInteriorCell != nullptr;
    CellRefLockEnter();
    for (int64_t i = static_cast<int>(uiReferenceCount - 1); i >= 0; --i) {
        NiPointer<TESObjectREFR> spref(pReferences[i]);
        if (spref) {
            AttachToWorldRefHelper(spref, notCurrent);
        }
    }
    kSpinLock.Unlock();
    DAT_1458d0af8->QueueUpdateAllObstacle();
    SetWaterObjectsDisabled(false);
    bCellDetached = false;
    CellAttachDetachEvent attached = { this, 1 };
    CellAttachDetachEventSource::NotifyCellAttachDetach(attached);
    if (!IsInterior() && pLoadedData) {
        if (pLoadedData->iGrassState == 0) {
            pLoadedData->uiGrassTime = static_cast<uint64_t>(DAT_142c54438 * DAT_1438c4e48) + DAT_145b5b6d8 + DAT_1436e9ca8;
        } else {
            pLoadedData->uiGrassTime = static_cast<uint64_t>(-1);
        }
        if (!(DAT_145aa4388->ucFlags & 0x10) && pCellLand && pLoadedData) {
            if (DAT_1458d0a98->bUseTasks) {
                bool cancel = false;
                DAT_1458d0a98->AddCellGrass(*this, &cancel);
            } else {
                AddCellGrassTask::CreateGrassLoadTaskForCell(*this);
            }
        }
    }
    LoadAndAttachVisibilityData();
    if (DAT_145aa4288 && DAT_145aa4288->pLoadedArea) {
        DAT_145aa4288->pLoadedArea->bDirty = true;
    }
    if (pLoadedData && !notCurrent) {
        pLoadedData->iVisState = 3;
    }
    context.Restore();
}
}   // namespace f4m_1403b1af0
