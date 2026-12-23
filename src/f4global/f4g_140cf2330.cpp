#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

class BGSLocation;
class TESWorldSpace;
class TESQuest;
class BSCullingProcess;

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

struct Block40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Block200 {
    Block40 unk000;
    Block40 unk040;
    Block40 unk080;
    Block40 unk0c0;
    Block40 unk100;
    Block40 unk140;
    Block40 unk180;
    Block40 unk1c0;
};

struct Block1000 {
    Block200 unk000;
    Block200 unk200;
    Block200 unk400;
    Block200 unk600;
    Block200 unk800;
    Block200 unka00;
    Block200 unkc00;
    Block200 unke00;
};

class PlayerCharacter : public Actor {
};

class ExtraDataList {
public:
    unsigned int GetTransCellCount() const;
};

class bhkWorld;

class TESObjectCELL {
public:
    static void PerformQueuedChildAttaches();
    static void SkipVisibleDistantFadeForLoadedCells();
    bhkWorld* GetHavokWorld();

    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    bool IsAttached() const { return cCellState == 8; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t cCellFlags;          // 0x40
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t cCellState;          // 0x44
    uint8_t unk45;
    uint8_t unk46;
    uint8_t unk47;
    ExtraDataList* pExtraList;   // 0x48
};

struct GridCell {
    TESObjectCELL* pCell;
};

class GridCellArray {
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachCell(F& arFunctor) {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (uint32_t x = 0; x < uiLength && eResult == BSContainer::Continue; ++x) {
            for (uint32_t y = 0; y < uiLength && eResult == BSContainer::Continue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->IsAttached())
                    eResult = arFunctor(pCell);
            }
        }
        return eResult;
    }
    void UpdateDistantLandBlending();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiLength;           // 0x10
};

class TES {
public:
    void ResumeMasterFileLoads();
    void UpdateFadeNodesForAttachedCells();
    TESObjectCELL* GetSkyCell() const;
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abForce, TESObjectCELL* apCell);
    void HideLoadingMenu(BGSLocation* apLocation, bool abUnk, float afUnk, bool abUnk2);
    void RemoveCellFromInteriorBuffer(TESObjectCELL* apCell);

    template <class F>
    BSContainer::ForEachResult ForEachCell(F& arFunctor) {
        if (pInteriorCell)
            return arFunctor(pInteriorCell);
        BSContainer::ForEachResult eResult = pGridCells->ForEachCell(arFunctor);
        if (eResult == BSContainer::Continue) {
            TESObjectCELL* pSky = GetSkyCell();
            if (pSky && pSky->IsAttached())
                eResult = arFunctor(pSky);
        }
        return eResult;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    GridCellArray* pGridCells;       // 0x18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TESObjectCELL* pInteriorCell;    // 0x58
};

namespace JobListManager { void Reset(); }
namespace SendHUDMessage { void ShowHUD(); }
namespace DeferredDeleter { void DeleteAll(); }
namespace TESObjectREFR_Events { void SendLoadGame(); }
namespace nsPipboyMenu { void ResetPipboyState(bool abUnk); }

class TESQuest {
public:
    static void PostLoadGame();
    void CalcKeepInstance();
};

class Main {
public:
    static void ForceUpdateTextures();
};

class ModelLoader {
public:
    void ClearUnusedModels(bool abUnk);
};

class BGSGrassManager {
public:
    void ProcessAttachQueue();
};

class VATS {
public:
    void ClearCommandList();
};

class BGSLocation {
public:
    void HandleLocationLoad();
};

class BGSTerrainManager {
public:
    enum UPDATE_TYPE {
        UPDATE_LOAD = 2
    };
    void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abUnk);
};

class TESWorldSpace {
public:
    BGSTerrainManager* GetTerrainManager(bool abUnk);
};

class NiAVObject : public NiRefObject {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiTransform m_kLocal;    // 0x30
    NiTransform m_kWorld;    // 0x70
};

struct CameraHolder {
    Block40 unk000;
    Block40 unk040;
    Block40 unk080;
    Block40 unk0c0;
    Block40 unk100;
    NiAVObject* pCameraRoot;     // 0x140
};

enum IO_TASK_PRIORITY {
    IO_PRIORITY_LOADGAME = 5
};

class IOManager {
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

class ProcessLists {
public:
    void RebuildActorsCloseToPlayer();
    void FixupCollisionForLandedFlyingActors();
};

struct LoadFlagsHolder {
    Block40 unk000;
    Block40 unk040;
    Block40 unk080;
    Block40 unk0c0;
    Block40 unk100;
    Block40 unk140;
    Block40 unk180;
    Block40 unk1c0;
    Block40 unk200;
    Block40 unk240;
    Block40 unk280;
    Block40 unk2c0;
    Block40 unk300;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t uiFlags;            // 0x360
};

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct WriteAccessScope {
    explicit WriteAccessScope(hknpThreadSafetyCheck* apCheck) : pCheck(apCheck) { pCheck->acquireWriteAccess(); }
    ~WriteAccessScope() { pCheck->releaseWriteAccess(); }
    hknpThreadSafetyCheck* pCheck;
};

class hknpBodyManager {
public:
    const hkArray<hknpBodyId, hkContainerHeapAllocator>& getActiveBodies();

    Block200 unk000;
    Block200 unk200;
    Block200 unk400;
    Block40 unk600;
    Block40 unk640;
};

class hknpWorld {
public:
    void commitAddBodies();

    uint64_t unk00;
    uint64_t unk08;
    hknpBodyManager m_bodyManager;               // 0x10
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class hknpBSWorld : public hknpWorld {
};

struct hknpEventHandlerInput {
    hknpWorld* m_world;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct hkCommand {
    enum PrimaryType {
        TYPE_PHYSICS_EVENTS = 3
    };
    hkCommand(PrimaryType aType, hkUint16 aSubType, int aiSizeInBytes) {
        m_sizeInBytes = hkUint16(aiSizeInBytes);
        m_filterBits = 0;
        m_primaryType = hkUint8(aType);
        m_secondaryType = aSubType;
    }
    hkUint16 m_sizeInBytes;      // 0x0
    hkUint8 m_filterBits;        // 0x2
    hkUint8 m_primaryType;       // 0x3
    hkUint16 m_secondaryType;    // 0x4
};

struct hknpEvent : public hkCommand {
    enum Type {
        BODY_ACTIVATION = 0xb
    };
    hknpEvent(Type aType, int aiSizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, hkUint16(aType), aiSizeInBytes) {}
};

struct hknpBodyActivationEvent : public hknpEvent {
    hknpBodyActivationEvent(hknpBodyId aId, bool abActivated) : hknpEvent(BODY_ACTIVATION, sizeof(hknpBodyActivationEvent)) {
        m_bodyId = aId;
        m_activated = abActivated;
    }
    hknpBodyId m_bodyId;     // 0x8
    hkBool m_activated;      // 0xc
};

namespace FOIslandActivationListener {
    void onBodyActivationEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
}

class bhkWorld {
public:
    virtual ~bhkWorld();
    virtual void Unk08(); virtual void Unk10(); virtual void Unk18(); virtual void Unk20(); virtual void Unk28();
    virtual void Unk30(); virtual void Unk38(); virtual void Unk40(); virtual void Unk48(); virtual void Unk50();
    virtual void Unk58(); virtual void Unk60(); virtual void Unk68(); virtual void Unk70(); virtual void Unk78();
    virtual void Unk80(); virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0(); virtual void UnkC8();
    virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0(); virtual void UnkE8(); virtual void UnkF0();
    virtual void UnkF8(); virtual void Unk100(); virtual void Unk108(); virtual void Unk110(); virtual void Unk118();
    virtual void Unk120(); virtual void Unk128(); virtual void Unk130(); virtual void Unk138();
    virtual void Unk140(bool abUnk);

    static void SetDeltaTime(float afDelta, bool abUnk, bool abUnk2);

    hknpBSWorld* GetWorld() const { return pWorld; }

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
    hknpBSWorld* pWorld;     // 0x60
};

struct ExteriorCellSingleton {
    bhkWorld* pHavokWorld;
};

void FUN_141d6d890(hknpBSWorld* apWorld);
void FUN_141d6d8f0(hknpBSWorld* apWorld);
void FUN_141d6d8b0(hknpBSWorld* apWorld);

extern __declspec(thread) bool DAT_146a8d539;   // the thread's Havok locking-disabled flag
extern __declspec(thread) void* DAT_146a8c8e8;

struct WorldWriteLocker {
    WorldWriteLocker(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(1) {
        if (!DAT_146a8d539) {
            FUN_141d6d890(pWorld);
        } else {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~WorldWriteLocker() {
        if (pWorld) {
            if (!iMode)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }
    hknpBSWorld* pWorld;
    int iMode;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        T* p = static_cast<T*>(QBuffer());
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    struct iterator : public BSTArrayIteratorBase {
        T* pCur;
        explicit iterator(T* ap) : pCur(ap) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(QBuffer())); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(QBuffer()) + size); }
};

class bhkCharProxyListener {
public:
    virtual ~bhkCharProxyListener();
    uint64_t unk08;
};

class bhkCharacterController : public NiRefObject {
public:
    void ClearPreviousStepCachedData();
};

class bhkCharProxyController : public bhkCharProxyListener, public bhkCharacterController {
public:
    void ClearOverlappingTriggers();
    static void GetProxies(BSScrapArray<NiPointer<bhkCharProxyController> >& arProxies);
};

class DynamicNavmesh {
public:
    void ForceUpdate();
};

class NavMeshObstacleManager {
public:
    void ForceUpdateAllObstacles();
};

class BSPathManager;
extern uint32_t DAT_1458cd0c8;
extern BSPathManager DAT_1458cd0a8;
extern char DAT_142b51850[];
void FUN_1424a4830(BSPathManager* apThis);
void FUN_142936bcc(void* apFunc);

class BSPathManager {
public:
    BSPathManager();
    ~BSPathManager();
    void Resume();

    static BSPathManager* QInstance()
    {
        if ((DAT_1458cd0c8 & 1) == 0) {
            DAT_1458cd0c8 |= 1;
            FUN_1424a4830(&DAT_1458cd0a8);
            FUN_142936bcc(DAT_142b51850);
        }
        return &DAT_1458cd0a8;
    }

    uint64_t unk00;
};

class CombatManager {
public:
    void EndLoadGame();
};

class ShadowSceneNode {
public:
    void ProcessQueuedLights(BSCullingProcess* apCuller);
};

class NiObjectGarbage {
public:
    static void ClearAll(bool abUnk);
};

class TrapListenerBase {
public:
    virtual ~TrapListenerBase();
    uint64_t unk08;
};

class TrapListenerUpdater {
public:
    virtual void Update(float afDelta);
    uint64_t unk18;
};

class TESTrapListener : public TrapListenerBase, public TrapListenerUpdater {
public:
    static TESTrapListener* GetListener(TESObjectREFR* apRef);
    bool bUnk20;     // 0x20
};

class BGSStoryTeller {
public:
    void MakeSureStartUpQuestsRunning();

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
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QuestsA;    // 0x58
};

class GameVM {
public:
    void EndSaveLoad();
};

class BSInputEnableManager {
public:
    void EndSaveLoad();
};

namespace BGSWaterCollisionManager {
    class BGSWaterUpdateI {
    public:
        static void UpdateCameraInWater();
    };
}

struct BSTScatterTableDefaultKVStorage {};
struct BSTSetKeyValuePolicy {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {};

struct BSTSetEntry {
    BGSLocation* value;
    BSTSetEntry* next;
};

extern BSTSetEntry DAT_143789d20;   // the scatter tables' end-of-chain sentinel

template <class Traits>
class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
public:
    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    BSTSetEntry* pSentinel;
    uint64_t unk18;
    BSTSetEntry* pEntries;
};

struct BSTScatterTableHead {
    uint64_t unk00;
};

typedef BSTScatterTableTraits<BGSLocation*, BGSLocation*, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation*, BGSLocation*, BSTSetKeyValuePolicy> >, 8> LocationSetTraits;

class LocationSet : public BSTScatterTableHead, public BSTScatterTableBase<LocationSetTraits> {
public:
    LocationSet() {
        uiCapacity = 0;
        uiFree = 0;
        uiGood = 0;
        pSentinel = &DAT_143789d20;
        pEntries = 0;
    }

    static bool IsEmpty(const BSTSetEntry* apCur, const BSTSetEntry* apBound) {
        return apCur < apBound && apCur->next == 0;
    }

    struct iterator {
        BSTSetEntry* pCur;
        BSTSetEntry* pBound;
        iterator() : pCur(0), pBound(0) {}
        iterator(BSTSetEntry* apFirst, BSTSetEntry* apLast) : pCur(apFirst), pBound(apLast) {}
        void SkipEmpty() {
            while (IsEmpty(pCur, pBound)) {
                ++pCur;
            }
        }
        BGSLocation* operator*() const { return pCur->value; }
        iterator& operator++() {
            do {
                ++pCur;
            } while (IsEmpty(pCur, pBound));
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() {
        iterator it;
        if (pEntries) {
            it.pCur = pEntries;
            it.pBound = pEntries + uiCapacity;
            it.SkipEmpty();
        }
        return it;
    }

    iterator end() {
        iterator it;
        if (pEntries) {
            it.pCur = pEntries + uiCapacity;
            it.pBound = it.pCur;
        }
        if (!pEntries) {
            it.pCur = 0;
        }
        return it;
    }
};

class CombatObjectBase;

typedef BSTScatterTableTraits<uint64_t, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint64_t>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> >, 8> CombatObjectMapTraits;

class CombatObjectMap : public BSTScatterTableHead, public BSTScatterTableBase<CombatObjectMapTraits> {
};

class CombatObjectSharedSaveLoadManager {
public:
    ~CombatObjectSharedSaveLoadManager() { DAT_146a8c8e8 = 0; }

    uint64_t unk00;
    CombatObjectMap ObjectMap;   // 0x8
};

class BGSDismembermentManager {
public:
    void ProcessQueuedPostDismemberments();
    void ProcessQueuedDismemberments();
    bool HasQueuedDismemberments() const {
        const BGSDismembermentManager* pThis = this;
        return pThis->uiProcessedCount != pThis->uiQueuedCount;
    }

    Block1000 unk0000;
    Block1000 unk1000;
    Block1000 unk2000;
    Block1000 unk3000;
    Block1000 unk4000;
    Block1000 unk5000;
    Block1000 unk6000;
    Block1000 unk7000;
    Block200 unk8000;
    Block40 unk8200;
    Block40 unk8240;
    Block40 unk8280;
    volatile uint64_t uiQueuedCount;      // 0x82c0
    uint64_t unk82c8;
    uint64_t unk82d0;
    uint64_t unk82d8;
    uint64_t unk82e0;
    uint64_t unk82e8;
    uint64_t unk82f0;
    uint64_t unk82f8;
    uint64_t unk8300;
    uint64_t unk8308;
    uint64_t unk8310;
    uint64_t unk8318;
    uint64_t unk8320;
    uint64_t unk8328;
    uint64_t unk8330;
    uint64_t unk8338;
    volatile uint64_t uiProcessedCount;   // 0x8340
};

namespace BSGraphics {
    class Renderer {
    public:
        void UpdatePendingBufferStatus();
    };
    extern Renderer gRenderer;
}

void FUN_141d0b390(BSGraphics::Renderer* apRenderer);
void FUN_141d0b3b0(BSGraphics::Renderer* apRenderer);

template <class T>
class BSTEventSource;

struct EndLoadGameEvent {
};

class SaveLoadMessageTypeEvent {
public:
    SaveLoadMessageTypeEvent(int aiType, bool abUnk) : iType(aiType), bUnk04(abUnk) {}
    int iType;
    bool bUnk04;
};

template <>
class BSTEventSource<EndLoadGameEvent> {
public:
    void Notify(const EndLoadGameEvent& arEvent);
    uint64_t unk00;
};

template <>
class BSTEventSource<SaveLoadMessageTypeEvent> {
public:
    void Notify(const SaveLoadMessageTypeEvent& arEvent);
    uint64_t unk00;
};

class BSTGlobalEvent {
public:
    template <class T>
    class EventSource {
    public:
        EventSource(void* apGlobalEvent);
        virtual ~EventSource();
        uint64_t unk08;
        BSTEventSource<T> Source;    // 0x10
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t EventSources;       // 0x10
};

extern TES* tes;
extern NiPointer<PlayerCharacter> pPlayer;

extern ModelLoader* DAT_1458cee90;
extern BGSGrassManager* DAT_1458d0a98;
extern VATS* DAT_1458e2a30;
extern CameraHolder* DAT_145aa4358;
extern IOManager* DAT_145fff088;
extern ProcessLists* DAT_1458cee98;
extern LoadFlagsHolder* DAT_145a73360;
extern ExteriorCellSingleton* DAT_1458d0a90;
extern DynamicNavmesh* DAT_1458e0ae8;
extern NavMeshObstacleManager* DAT_1458d0af8;
extern CombatManager* DAT_1459d9dc8;
extern ShadowSceneNode* DAT_146721b70;
extern BGSStoryTeller* DAT_1458d0778;
extern GameVM* DAT_1458d3308;
extern BSInputEnableManager* DAT_1458d0780;
extern CombatObjectSharedSaveLoadManager* DAT_145a73640;
extern bool DAT_1437905d8;
extern BGSDismembermentManager* DAT_1458d4bd0;
extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<EndLoadGameEvent>* DAT_145a60490;
extern char DAT_145a604a0[];
extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* DAT_145a642f0;
extern char DAT_145a64390[];

void FUN_140eb0800(PlayerCharacter* apPlayer);
TESWorldSpace* FUN_14040f290(TESObjectREFR* apRef);
BGSLocation* FUN_14040eff0(const TESObjectREFR* apRef);
void FUN_140cf3b20();
BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>* FUN_1400fcf20();

struct CollectLocationsFunctor;
BSContainer::ForEachResult FUN_140cf4260(const CollectLocationsFunctor* apFunctor, TESObjectCELL* apCell);

struct CollectLocationsFunctor {
    LocationSet* pLocations;
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return FUN_140cf4260(this, apCell); }
};

struct ReferenceVisitor {
};

BSContainer::ForEachResult FUN_140cf5880(TESObjectCELL* apCell, const ReferenceVisitor& arVisitor);

struct VisitCellReferences {
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return FUN_140cf5880(apCell, kVisitor); }
    ReferenceVisitor kVisitor;
};

inline BSTGlobalEvent::EventSource<EndLoadGameEvent>* GetEndLoadGameEventSource() {
    if (!DAT_145a60490)
        DAT_145a60490 = new (DAT_145a604a0) BSTGlobalEvent::EventSource<EndLoadGameEvent>(&DAT_1458cec18->EventSources);
    return DAT_145a60490;
}

inline BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* GetSaveLoadMessageTypeEventSource() {
    if (!DAT_145a642f0)
        DAT_145a642f0 = new (DAT_145a64390) BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>(&DAT_1458cec18->EventSources);
    return DAT_145a642f0;
}

class BGSSaveLoadManager {
protected:
    void EndLoadGame();
};

// src: PC_PDB_2019 0x140cf2330
void BGSSaveLoadManager::EndLoadGame()
{
    FUN_140eb0800(pPlayer);
    JobListManager::Reset();
    SendHUDMessage::ShowHUD();
    TESQuest::PostLoadGame();
    tes->ResumeMasterFileLoads();
    DAT_1458cee90->ClearUnusedModels(true);
    DAT_1458d0a98->ProcessAttachQueue();
    TESObjectCELL::PerformQueuedChildAttaches();
    tes->UpdateFadeNodesForAttachedCells();
    Main::ForceUpdateTextures();
    tes->pGridCells->UpdateDistantLandBlending();
    DAT_1458e2a30->ClearCommandList();

    LocationSet loadlocations;
    TES* pTES = tes;
    TESObjectCELL* pInterior = pTES->pInteriorCell;
    CollectLocationsFunctor collect = { &loadlocations };
    if (pInterior) {
        collect(pInterior);
    } else if (pTES->pGridCells->ForEachCell(collect) == BSContainer::Continue) {
        TESObjectCELL* pSky = pTES->GetSkyCell();
        if (pSky && pSky->IsAttached())
            collect(pSky);
    }
    for (BGSLocation* pLocation : loadlocations) {
        pLocation->HandleLocationLoad();
    }

    TESWorldSpace* pWorldSpace = FUN_14040f290(pPlayer);
    if (pWorldSpace) {
        TESObjectCELL::SkipVisibleDistantFadeForLoadedCells();
        pWorldSpace->GetTerrainManager(false)->Update(DAT_145aa4358->pCameraRoot->m_kWorld.m_Translate, BGSTerrainManager::UPDATE_LOAD, false);
        tes->UpdateCurrentGridCell(pPlayer->data.Location, true, 0);
    }
    DAT_145fff088->LoadQueuedPriority(IO_PRIORITY_LOADGAME);
    tes->HideLoadingMenu(FUN_14040eff0(pPlayer), false, -1.0f, false);
    DAT_1458cee98->RebuildActorsCloseToPlayer();
    DAT_145a73360->uiFlags &= ~0x40u;

    bhkWorld* pHavokWorld;
    TESObjectCELL* pParentCell = pPlayer->pParentCell;
    if (pParentCell && pParentCell->IsInterior())
        pHavokWorld = pParentCell->GetHavokWorld();
    else
        pHavokWorld = DAT_1458d0a90->pHavokWorld;

    if (pHavokWorld) {
        if (pHavokWorld->GetWorld()) {
            WorldWriteLocker lock(pHavokWorld->GetWorld());
            VisitCellReferences visit;
            // the same cell walk with the reference visitor
            tes->ForEachCell(visit);

            {
                BSScrapArray<NiPointer<bhkCharProxyController> > proxyA;
                bhkCharProxyController::GetProxies(proxyA);
                for (NiPointer<bhkCharProxyController> spProxy : proxyA) {
                    if (spProxy) {
                        spProxy->ClearOverlappingTriggers();
                        spProxy->ClearPreviousStepCachedData();
                    }
                }
            }

            pHavokWorld->GetWorld()->commitAddBodies();
        }

        bhkWorld::SetDeltaTime(1.0f / 30.0f, false, false);
        pHavokWorld->Unk140(false);

        hknpWorld* pWorld = pHavokWorld->GetWorld();
        hknpEventHandlerInput eventInput;
        eventInput.m_world = pWorld;
        const hkArray<hknpBodyId, hkContainerHeapAllocator>* pActiveBodies;
        {
            WriteAccessScope access(&pWorld->m_threadSafetyCheck);
            pActiveBodies = &pWorld->m_bodyManager.getActiveBodies();
        }
        const hkArray<hknpBodyId, hkContainerHeapAllocator>& activeBodies = *pActiveBodies;
        for (const hknpBodyId& bodyId : activeBodies) {
            hknpBodyActivationEvent activationEvent(bodyId, true);
            FOIslandActivationListener::onBodyActivationEvent(eventInput, activationEvent);
        }
    }

    DAT_1458e0ae8->ForceUpdate();
    DAT_1458d0af8->ForceUpdateAllObstacles();
    BSPathManager::QInstance()->Resume();
    DAT_1459d9dc8->EndLoadGame();
    DeferredDeleter::DeleteAll();
    DAT_146721b70->ProcessQueuedLights(0);
    NiObjectGarbage::ClearAll(false);
    DAT_1458cee98->FixupCollisionForLandedFlyingActors();

    TESTrapListener* pTrapListener = TESTrapListener::GetListener(pPlayer);
    if (pTrapListener) {
        pTrapListener->bUnk20 = true;
        pTrapListener->Update(0.0f);
    }

    DAT_1458d0778->MakeSureStartUpQuestsRunning();
    DAT_1458d3308->EndSaveLoad();
    DAT_1458d0780->EndSaveLoad();
    FUN_140cf3b20();
    TESObjectREFR_Events::SendLoadGame();

    BGSStoryTeller* pStoryTeller = DAT_1458d0778;
    for (uint32_t i = 0; i < pStoryTeller->QuestsA.size; ++i) {
        static_cast<TESQuest**>(pStoryTeller->QuestsA.data)[i]->CalcKeepInstance();
    }

    BGSWaterCollisionManager::BGSWaterUpdateI::UpdateCameraInWater();

    if (DAT_145a73640) {
        DAT_145a73640->~CombatObjectSharedSaveLoadManager();
        DAT_145a73640 = 0;
    }

    BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>* pPreloaded = FUN_1400fcf20();
    for (uint32_t i = 0; i < pPreloaded->size; ++i) {
        TESObjectCELL* pCell = static_cast<TESObjectCELL**>(pPreloaded->data)[i];
        if (pCell && !pCell->pExtraList->GetTransCellCount()) {
            tes->RemoveCellFromInteriorBuffer(static_cast<TESObjectCELL**>(pPreloaded->data)[i]);
            --i;
        }
    }

    DAT_1437905d8 = true;
    nsPipboyMenu::ResetPipboyState(false);
    while (DAT_1458d4bd0->HasQueuedDismemberments()) {
        FUN_141d0b390(&BSGraphics::gRenderer);
        BSGraphics::gRenderer.UpdatePendingBufferStatus();
        FUN_141d0b3b0(&BSGraphics::gRenderer);
        DAT_1458d4bd0->ProcessQueuedPostDismemberments();
        DAT_1458d4bd0->ProcessQueuedDismemberments();
    }

    GetEndLoadGameEventSource()->Source.Notify(EndLoadGameEvent());
    GetSaveLoadMessageTypeEventSource()->Source.Notify(SaveLoadMessageTypeEvent(4, true));
}