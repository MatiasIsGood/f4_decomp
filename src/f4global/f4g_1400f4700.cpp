#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>
#include <limits.h>

class NiNode;
class TESObjectCELL;
class NiDirectionalLight : public NiRefObject { };
class NiFogProperty;
class NiTexture : public NiRefObject { };
class QueuedFile : public NiRefObject { };
class ImageSpaceModifierInstance : public NiRefObject { };
class TESActorBase;
class TESWorldSpace;
class TESRegion;
class NavMeshInfoMap;
class GridDistantArray;
class GridCellArray;
class bhkNPCollisionObject;
class bhkNPCollisionObjectBase;
namespace bhkWorldNS {
struct ObjectRecData;
}
// The callback slots hold TESObjectREFR::TransChangeCallback and TESObjectREFR::FilteredAddObject.
extern void FUN_14040f9c0(bhkNPCollisionObjectBase*, unsigned);
extern void FUN_1404023f0(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&);
namespace BSResource {
namespace Archive2 {
    class StreamOpenedEvent;
}
}
struct PositionPlayerEvent;
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p = 0)
    {
        if (p)
            p->IncRefCount();
        m_pObject = p;
    }
    NiPointer(const NiPointer& rhs)
        : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    NiPointer& operator=(T* p)
    {
        T* old = m_pObject;
        if (old != p) {
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
class Sun {
public:
    char skyObject[0x38];
    NiDirectionalLight* spLight;
};
class Sky {
public:
    char skyState[0x80];
    Sun* pSun;
    NiFogProperty* GetFog() const;
};
class LoadedAreaBound : public NiRefObject {
public:
    char bounds[0x40];
    LoadedAreaBound();
    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }
};
class IOManager {
public:
    char ioState[0x1480];
    IOManager();
    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};
class ModelLoader {
public:
    ModelLoader();
};
class TESDataHandler {
public:
    TESDataHandler();
    bool BuildFileList(const char*);
};
class BGSSaveLoadGame {
public:
    static void Create();
};
class ExteriorCellLoader {
public:
    static void Initialize();
};
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<GameSettingCollection> fDebrisMaxVelocity;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<INISettingCollection> fMaxPickTime;
extern SettingT<INISettingCollection> fMaxPickTimeVATS;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<GameSettingCollection> fPhysicsDamage1Mass;
extern SettingT<INISettingCollection> fFadeInThreshold;
extern SettingT<INISettingCollection> fFadeOutThreshold;
extern SettingT<INISettingCollection> fFadeInTime;
extern SettingT<INISettingCollection> fFadeOutTime;
extern SettingT<INISettingCollection> fDistanceMultiplier;
extern IOManager* DAT_145fff088;
extern ModelLoader* DAT_1458cee90;
extern TESDataHandler* DAT_1458cf080;
extern char DAT_1458d1b20[], DAT_1458d0b00[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
public:
    unsigned previous;
    MemoryContext(unsigned context)
        : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <class A, class B> struct BSTTuple {
    A first;
    B second;
};
class ActiveModifierList : public BSSimpleList<NiPointer<ImageSpaceModifierInstance>> {
public:
    ActiveModifierList() { m_pkNext = 0; }
};
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~TES();
    struct ParticleObjectCache;
    TES(const char* apPathname, NiNode* apRoot, NiNode* apLODLandRoot, Sky* apSky,
        NiNode* apLODWaterRoot);
    static void InitFadeOutMultipliers();
    static void RangedNodeVisibilityChangedCB(NiNode*, bool);
    void InitGridCellArray(bool);
    void InitExteriorBuffer();
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    ActiveModifierList listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    BSTArray<BSTTuple<TESActorBase*, unsigned short>, BSTArrayHeapAllocator> DeadCount;
    NiPointer<QueuedFile> spPreloadedAddonNodes;
    NiPointer<NiTexture> BloodDecalPreload1;
    NiPointer<QueuedFile> spPreloadedForms;
    NiPointer<QueuedFile> spPreloadedDefaultModels;
    TES::ParticleObjectCache* pParticleCacheHead;
    unsigned int iPlaceableWaterCount;
    NavMeshInfoMap* pNavMeshInfoMap;
    NiPointer<LoadedAreaBound> spLoadedAreaBound;
};
extern void FUN_141b71500(BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*);
extern unsigned DAT_145c08ea0;
static unsigned DAT_1458d08ec;  // preloadCells
extern void (*DAT_143851e90)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&);
extern void (*DAT_146543d00)(bhkNPCollisionObjectBase*, unsigned);
extern void (*DAT_146098c90)(NiNode*, bool);
extern bool DAT_143851ef5;
extern float DAT_146542c3c, DAT_143851ee8, DAT_143851eec, DAT_143851ef0;
extern float DAT_1438532a8, DAT_1438532bc, DAT_146543df0;
extern const float DAT_142c4b1f0;

extern float DAT_1438c4e30, DAT_1438c4e34, DAT_1438c4e50, DAT_1438c4e54, DAT_1438c4e48, DAT_1438c4e4c,
    DAT_1438c4e64;
inline void* operator new[](size_t size) throw()
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x1400f4700
TES::TES(
    const char* apPathname, NiNode* apRoot, NiNode* apLODLandRoot, Sky* apSky, NiNode* apLODWaterRoot)
    : pGridDistantA()
    , pGridCellA()
    , pObjRoot()
    , pLODLandRoot()
    , pObjLODWaterRoot()
    , pObjLight()
    , pObjFog()
    , iCurrentGridX()
    , iCurrentGridY()
    , iCurrentQueuedX()
    , iCurrentQueuedY()
    , pInteriorCell()
    , pInteriorBuffer()
    , pExteriorBuffer()
    , iTempInteriorBufferSize()
    , iTempExteriorBufferSize()
    , iSaveGridX()
    , iSaveGridY()
    , pfnTACCallbackFunc()
    , pTACCallbackData()
    , pTACRegionFilter()
    , pSky()
    , listActiveImageSpaceModifiers()
    , iTotalToLoad()
    , iLoaded()
    , CellCaptureStartTime()
    , bDisablePercentageUpdate()
    , bShowLANDborders()
    , bFadeWhenLoading()
    , bForceUpdateMultiBoundExterior()
    , bCollisionBoxes()
    , bRunningCellTests()
    , bRunningCellTests2()
    , bRunningGraphicsTests()
    , bRunningCellListGraphicsTests()
    , bRunningSubmergedObjectTest()
    , bAllowUnusedPurge()
    , fCell_delta_x()
    , fCell_delta_y()
    , pWorldSpace()
    , DeadCount()
    , spPreloadedAddonNodes()
    , BloodDecalPreload1()
    , spPreloadedForms()
    , spPreloadedDefaultModels()
    , pParticleCacheHead()
    , iPlaceableWaterCount()
    , pNavMeshInfoMap()
    , spLoadedAreaBound()
{
    MemoryContext worldContext(0x56);
    FUN_141b71500(this);
    DAT_143851e90 = &FUN_1404023f0;
    DAT_145c08ea0 = 1;
    DAT_146542c3c = fDebrisMaxVelocity.uValue.f;
    DAT_143851ee8 = fDebrisMinExtent.uValue.f;
    DAT_143851eec = fMaxPickTime.uValue.f;
    DAT_143851ef0 = fMaxPickTimeVATS.uValue.f;
    DAT_143851ef5 = bAddBipedWhenKeyframed.uValue.b;
    DAT_1438532a8 = fHavokMoveLimitMass.uValue.f;
    DAT_1438532bc = fCharacterControllerMultipleStepSpeed.uValue.f
        * fCharacterControllerMultipleStepSpeed.uValue.f;
    DAT_146543df0 = fPhysicsDamage1Mass.uValue.f;
    InitFadeOutMultipliers();
    DAT_1438c4e30 = 0.f;
    DAT_1438c4e34 = DAT_142c4b1f0;
    DAT_146543d00 = &FUN_14040f9c0;
    DAT_1438c4e54 = fFadeOutThreshold.uValue.f;
    DAT_1438c4e50 = fFadeInThreshold.uValue.f;
    DAT_1438c4e48 = fFadeInTime.uValue.f;
    DAT_1438c4e4c = fFadeOutTime.uValue.f;
    DAT_1438c4e64 = fDistanceMultiplier.uValue.f;
    InitGridCellArray(true);
    {
        MemoryContext loaderContext(0xe);
        ExteriorCellLoader::Initialize();
        DAT_145fff088 = new IOManager();
        if (!DAT_1458cee90)
            DAT_1458cee90 = new (DAT_1458d1b20) ModelLoader();
    }
    if (!DAT_1458cf080)
        DAT_1458cf080 = new (DAT_1458d0b00) TESDataHandler();
    DAT_1458cf080->BuildFileList(apPathname);
    BGSSaveLoadGame::Create();
    if (iInteriorBufferSize.uValue.i < 1u)
        iInteriorBufferSize.uValue.i = 1;
    if (iInteriorBufferSize.uValue.i) {
        pInteriorBuffer = new TESObjectCELL*[static_cast<unsigned>(iInteriorBufferSize.uValue.i)];
        InitExteriorBuffer();
        for (unsigned i = 0; i < (unsigned)iInteriorBufferSize.uValue.i; ++i)
            pInteriorBuffer[i] = 0;
    }
    iTempInteriorBufferSize = iTempExteriorBufferSize = 0;
    iCurrentGridX = INT_MAX;
    iCurrentGridY = INT_MAX;
    iCurrentQueuedX = INT_MAX;
    iCurrentQueuedY = INT_MAX;
    iSaveGridX = INT_MAX;
    iSaveGridY = INT_MAX;
    pObjRoot = apRoot;
    pLODLandRoot = apLODLandRoot;
    pObjLODWaterRoot = apLODWaterRoot;
    pSky = apSky;
    pObjLight = pSky && pSky->pSun ? NiPointer<NiDirectionalLight>(pSky->pSun->spLight)
                                   : NiPointer<NiDirectionalLight>();
    pObjFog = pSky ? pSky->GetFog() : 0;
    pWorldSpace = 0;
    pParticleCacheHead = 0;
    bFadeWhenLoading = true;
    const unsigned gridCount = uGridsToLoad.uValue.u * uGridsToLoad.uValue.u;
    bShowLANDborders = false;
    bRunningCellTests = bRunningCellTests2 = false;
    bAllowUnusedPurge = true;

    pNavMeshInfoMap = 0;
    DAT_1458d08ec = DAT_1458d08ec < gridCount ? gridCount : DAT_1458d08ec;
    DAT_146098c90 = &TES::RangedNodeVisibilityChangedCB;
    spLoadedAreaBound = new LoadedAreaBound();
    pTACRegionFilter = 0;
}
