// src/f4staging/f4blk_140e30000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e38380
namespace f4m_140e38380 {
class Actor;

class TESForm
{
public:
    virtual ~TESForm();
    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t cPad1B;
    uint32_t iPad1C;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long iRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <typename T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.pObject->iRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

struct SubgraphIdentifier
{
    uint64_t uiID;
};

struct SubgraphHandle;

// A small array of subgraph handles (two kept in place).
struct SubgraphHandleArray
{
    uint64_t uiAllocator[3];
    uint32_t uiSize;
    uint32_t uiPad;

    bool FUN_140e665d0(SubgraphHandleArray& arDest) const;
};

// A small array of subgraph identifiers (two kept in place).
struct SubgraphIdentifierArray
{
    uint32_t uiCapacityAndLocal;
    uint32_t uiPad;
    union
    {
        SubgraphIdentifier* pHeap;
        SubgraphIdentifier kLocal[2];
    };
    uint32_t uiSize;
    uint32_t uiPad1c;

    SubgraphIdentifier& operator[](uint32_t auiIndex)
    {
        SubgraphIdentifier* pData = (uiCapacityAndLocal & 0x80000000) ? kLocal : pHeap;
        return pData[auiIndex];
    }
};

struct IdleManagerRootArena
{
    uint8_t pad00[0x38];
};

enum
{
    SUBGRAPH_FURNITURE = 5
};

class ExtraAnimGraphPreload
{
public:
    uint8_t pad00[0x30];
    SubgraphHandleArray* pSubGraphHandles;
    uint64_t uiSubGraphHandleCapacity;
    uint32_t uiSubGraphHandleCount;
    uint8_t pad44[0xb8 - 0x44];
    IdleManagerRootArena FurnitureIdleManagerRootsA;
    uint8_t padf0[0x130 - 0xf0];
    SubgraphIdentifierArray FurnitureSubGraphID;
    BSPointerHandle<TESObjectREFR> hFurniture;
    bool bInitialGraphsSet;
    bool bFurnitureGraphSet;
};

class MiddleHighProcessData
{
public:
    uint8_t pad000[0x2b8];
    SubgraphHandleArray* pSubGraphHandles;
};

class AIProcess
{
public:
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;

    void SetPreloadedFurnitureSubgraph(const Actor& arActorC, ExtraAnimGraphPreload& arPreloadExtra);
    void FUN_140e75730(const SubgraphIdentifier& arID);
};

bool FUN_1403152e0(TESObjectREFR* apFurnitureRef);
void FUN_140f91ee0(const Actor& arActor, SubgraphHandleArray& arHandles, bool abRelease);
void FUN_140f95010(IdleManagerRootArena& arRoots, AIProcess& arProcess);

// src: PC_PDB_2019 0x140e38380
void AIProcess::SetPreloadedFurnitureSubgraph(const Actor& arActorC, ExtraAnimGraphPreload& arPreloadExtra)
{
    NiPointer<TESObjectREFR> spfurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arPreloadExtra.hFurniture, spfurniture);
    if (spfurniture)
    {
        if (arPreloadExtra.FurnitureSubGraphID.uiSize > 0)
        {
            SubgraphHandleArray& rPreloadedHandles = arPreloadExtra.pSubGraphHandles[SUBGRAPH_FURNITURE];
            if (pMiddleHigh)
            {
                if (pMiddleHigh->pSubGraphHandles[SUBGRAPH_FURNITURE].uiSize != 0)
                {
                    FUN_140f91ee0(arActorC, pMiddleHigh->pSubGraphHandles[SUBGRAPH_FURNITURE], true);
                }
                rPreloadedHandles.FUN_140e665d0(pMiddleHigh->pSubGraphHandles[SUBGRAPH_FURNITURE]);
            }
            FUN_140f95010(arPreloadExtra.FurnitureIdleManagerRootsA, *this);
            uint32_t uiCount = arPreloadExtra.FurnitureSubGraphID.uiSize;
            if (uiCount != 0)
            {
                uint32_t uiIndex = 0;
                if (uiCount > 1)
                {
                    uiIndex = FUN_1403152e0(spfurniture) ? 1 : 0;
                }
                FUN_140e75730(arPreloadExtra.FurnitureSubGraphID[uiIndex]);
            }
            arPreloadExtra.bFurnitureGraphSet = true;
        }
    }
}
}   // namespace f4m_140e38380

// @f4 0x140e38540
namespace f4m_140e38540 {
class Actor;
class BSAnimationGraphManager;
class HandleManager;
struct SubgraphHandle;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    bool operator!=(const BSPointerHandle& arHandle) const { return handle.iHandle != arHandle.handle.iHandle; }

    Handle handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // Drops one reference; the low 10 bits of the count are the reference count.
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: RTTI (TESForm: virtual table at 0)
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, IKeywordFormBase at 50)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const IKeywordFormBase& AsKeywordFormBase() const { return keywordFormBase; }

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    IKeywordFormBase keywordFormBase;       // 50
};

// src: Gamebryo NiPointer<T> (holds the pointer only; the reference it stands for is dropped by its owner)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    // Takes over the reference held by another pointer.
    NiPointer& operator=(NiPointer&& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        arPointer.m_pObject = 0;
        m_pObject = pObject;
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the reference a stored handle stands for, held while it is in scope and dropped at its end)
struct REFRLock
{
    explicit REFRLock(BSPointerHandle<TESObjectREFR>& arHandle)
    {
        NiPointer<TESObjectREFR> spLookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spLookup);
        spRef = static_cast<NiPointer<TESObjectREFR>&&>(spLookup);
    }
    ~REFRLock()
    {
        if (spRef.m_pObject)
            spRef.m_pObject->DecRefCount();
    }

    NiPointer<TESObjectREFR> spRef;
};

// src: PC_PDB_2019 (BSTSmallArray<SubgraphHandle,2>; nothing of it is read here)
template <class T, unsigned int N>
class BSTSmallArray
{
};

// src: PC_PDB_2019 (BGSAnimationSubGraphDataSingleton::Role)
class BGSAnimationSubGraphDataSingleton
{
public:
    // src: reasoned name (the role the furniture subgraph is requested for)
    enum Role
    {
        kFurniture = 2
    };
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
// src: reasoned name (the first, most urgent priority)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0
};

// src: PC_PDB_2019 (BGSAnimationSystemUtils)
namespace BGSAnimationSystemUtils
{
    // src: PC_PDB_2019 0x140f91980
    bool RequestAnimationSubGraph(const Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC,
                                  const BGSAnimationSubGraphDataSingleton::Role& areRole,
                                  const IKeywordFormBase& arKeywords, const IO_TASK_PRIORITY& arePriority,
                                  BSTSmallArray<SubgraphHandle, 2>& arSubgraphs);
    // src: PC_PDB_2019 0x140f90ab0
    void ApplyActiveDynamicIdlesForLoadedActor(Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC);
    // src: PC_PDB_2019 0x140f91420
    void ApplyUnrecoverableSubgraphsForLoadedActor(Actor& arActor,
                                                   const BSAnimationGraphManager& arAnimationGraphManagerC);
}

// src: reasoned name (the animation data of the middle-high process; holds the furniture subgraph handles)
struct ProcessAnimationData
{
    uint64_t unk00;                            // 00
    uint64_t unk08;                            // 08
    uint64_t unk10;                            // 10
    uint64_t unk18;                            // 18
    uint64_t unk20;                            // 20
    uint64_t unk28;                            // 28
    uint64_t unk30;                            // 30
    uint64_t unk38;                            // 38
    uint64_t unk40;                            // 40
    uint64_t unk48;                            // 48
    uint64_t unk50;                            // 50
    uint64_t unk58;                            // 58
    uint64_t unk60;                            // 60
    uint64_t unk68;                            // 68
    uint64_t unk70;                            // 70
    uint64_t unk78;                            // 78
    uint64_t unk80;                            // 80
    uint64_t unk88;                            // 88
    uint64_t unk90;                            // 90
    uint64_t unk98;                            // 98
    uint64_t unka0;                            // a0
    uint64_t unka8;                            // a8
    uint64_t unkb0;                            // b0
    uint64_t unkb8;                            // b8
    BSTSmallArray<SubgraphHandle, 2> FurnitureSubgraphs;   // c0
};

// src: PC_PDB_2019 (MiddleHighProcessData)
// src: reasoned names (the two members read here)
struct MiddleHighProcessData
{
    uint64_t unk00;                            // 00
    uint64_t unk08;                            // 08
    uint64_t unk10;                            // 10
    uint64_t unk18;                            // 18
    uint64_t unk20;                            // 20
    uint64_t unk28;                            // 28
    uint64_t unk30;                            // 30
    uint64_t unk38;                            // 38
    uint64_t unk40;                            // 40
    uint64_t unk48;                            // 48
    uint64_t unk50;                            // 50
    uint64_t unk58;                            // 58
    uint64_t unk60;                            // 60
    uint64_t unk68;                            // 68
    uint64_t unk70;                            // 70
    uint64_t unk78;                            // 78
    uint64_t unk80;                            // 80
    uint64_t unk88;                            // 88
    uint64_t unk90;                            // 90
    uint64_t unk98;                            // 98
    uint64_t unka0;                            // a0
    uint64_t unka8;                            // a8
    uint64_t unkb0;                            // b0
    uint64_t unkb8;                            // b8
    uint64_t unkc0;                            // c0
    uint64_t unkc8;                            // c8
    uint64_t unkd0;                            // d0
    uint64_t unkd8;                            // d8
    uint64_t unke0;                            // e0
    uint64_t unke8;                            // e8
    uint64_t unkf0;                            // f0
    uint64_t unkf8;                            // f8
    uint64_t unk100;                           // 100
    uint64_t unk108;                           // 108
    uint64_t unk110;                           // 110
    uint64_t unk118;                           // 118
    uint64_t unk120;                           // 120
    uint64_t unk128;                           // 128
    uint64_t unk130;                           // 130
    uint64_t unk138;                           // 138
    uint64_t unk140;                           // 140
    uint64_t unk148;                           // 148
    uint64_t unk150;                           // 150
    uint64_t unk158;                           // 158
    uint64_t unk160;                           // 160
    uint64_t unk168;                           // 168
    uint64_t unk170;                           // 170
    uint64_t unk178;                           // 178
    uint64_t unk180;                           // 180
    uint64_t unk188;                           // 188
    uint64_t unk190;                           // 190
    uint64_t unk198;                           // 198
    uint64_t unk1a0;                           // 1a0
    uint64_t unk1a8;                           // 1a8
    uint64_t unk1b0;                           // 1b0
    uint64_t unk1b8;                           // 1b8
    uint64_t unk1c0;                           // 1c0
    uint64_t unk1c8;                           // 1c8
    uint64_t unk1d0;                           // 1d0
    uint64_t unk1d8;                           // 1d8
    uint64_t unk1e0;                           // 1e0
    uint64_t unk1e8;                           // 1e8
    uint64_t unk1f0;                           // 1f0
    uint64_t unk1f8;                           // 1f8
    uint64_t unk200;                           // 200
    uint64_t unk208;                           // 208
    uint64_t unk210;                           // 210
    uint64_t unk218;                           // 218
    uint64_t unk220;                           // 220
    uint64_t unk228;                           // 228
    uint64_t unk230;                           // 230
    uint64_t unk238;                           // 238
    uint64_t unk240;                           // 240
    uint64_t unk248;                           // 248
    uint64_t unk250;                           // 250
    uint64_t unk258;                           // 258
    uint64_t unk260;                           // 260
    uint64_t unk268;                           // 268
    uint64_t unk270;                           // 270
    uint64_t unk278;                           // 278
    uint64_t unk280;                           // 280
    uint64_t unk288;                           // 288
    uint64_t unk290;                           // 290
    uint64_t unk298;                           // 298
    uint64_t unk2a0;                           // 2a0
    uint64_t unk2a8;                           // 2a8
    uint64_t unk2b0;                           // 2b0
    ProcessAnimationData* pAnimationData;                  // 2b8
    uint64_t unk2c0;                           // 2c0
    uint64_t unk2c8;                           // 2c8
    uint64_t unk2d0;                           // 2d0
    uint64_t unk2d8;                           // 2d8
    uint64_t unk2e0;                           // 2e0
    uint64_t unk2e8;                           // 2e8
    uint64_t unk2f0;                           // 2f0
    uint64_t unk2f8;                           // 2f8
    uint64_t unk300;                           // 300
    uint64_t unk308;                           // 308
    uint64_t unk310;                           // 310
    uint64_t unk318;                           // 318
    uint64_t unk320;                           // 320
    uint64_t unk328;                           // 328
    uint64_t unk330;                           // 330
    uint64_t unk338;                           // 338
    uint64_t unk340;                           // 340
    uint64_t unk348;                           // 348
    uint64_t unk350;                           // 350
    uint64_t unk358;                           // 358
    uint64_t unk360;                           // 360
    uint64_t unk368;                           // 368
    uint64_t unk370;                           // 370
    uint64_t unk378;                           // 378
    uint64_t unk380;                           // 380
    uint64_t unk388;                           // 388
    uint64_t unk390;                           // 390
    uint64_t unk398;                           // 398
    uint32_t unk3a0;                                       // 3a0
    BSPointerHandle<TESObjectREFR> hCurrentFurniture;      // 3a4
};

// src: PC_PDB_2019 0x140e63820 (`anonymous namespace'::LoadInitialSubgraphsHelper)
bool FUN_140e63820(Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC,
                   IO_TASK_PRIORITY& arePriority, MiddleHighProcessData& arMiddleHigh);

// src: PC_PDB_2019 0x140e75370 (AIProcess::GetOccupiedFurniture, returning the handle through the second argument)
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apHandle);

// The null reference handle.
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// src: PC_PDB_2019 (AIProcess; only the members used here)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e38100
    void ClearSubGraphs(const Actor& arActor, bool abClearAll);
    // src: PC_PDB_2019 0x140e753a0 (AIProcess::GetOccupiedFurniture)
    BSPointerHandle<TESObjectREFR> FUN_140e753a0() const;

    bool LoadSubGraphsForLoadGame(Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC);

    void* pMiddleLow;                      // 00  MiddleLowProcessData*
    MiddleHighProcessData* pMiddleHigh;    // 08
};

// src: PC_PDB_2019 0x140e38540
bool AIProcess::LoadSubGraphsForLoadGame(Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC)
{
    // Q14: the result is declared first, set to false, and returned once at the end; declared where the initial
    // subgraphs are loaded and returned from inside the block, the two handle compares below use other registers.
    bool bResult = false;
    // Start over from no subgraphs at all.
    ClearSubGraphs(arActor, true);
    if (pMiddleHigh)
    {
        // Load the initial subgraphs at the most urgent priority.
        IO_TASK_PRIORITY epriority = IO_TASK_PRIORITY_CRITICAL;
        bResult = FUN_140e63820(arActor, arAnimationGraphManagerC, epriority, *pMiddleHigh);
        // An actor saved while using furniture also needs the furniture subgraph.
        if (pMiddleHigh->hCurrentFurniture != DAT_1438cce04)
        {
            BSPointerHandle<TESObjectREFR> hOccupied;
            // Q14: the handle filled in by the other GetOccupiedFurniture overload is compared in place, as the left
            // side; through an inline wrapper returning a reference that overload is called first.
            if (*reinterpret_cast<BSPointerHandle<TESObjectREFR>*>(
                    AIProcess_GetCurrentFurnitureHandle(this, &hOccupied.handle.iHandle)) != FUN_140e753a0())
            {
                REFRLock spcurrentFurniture(pMiddleHigh->hCurrentFurniture);
                bool bRequested = false;
                if (spcurrentFurniture.spRef)
                {
                    BGSAnimationSubGraphDataSingleton::Role eRole = BGSAnimationSubGraphDataSingleton::kFurniture;
                    bRequested = BGSAnimationSystemUtils::RequestAnimationSubGraph(
                        arActor, arAnimationGraphManagerC, eRole, spcurrentFurniture.spRef->AsKeywordFormBase(),
                        epriority, pMiddleHigh->pAnimationData->FurnitureSubgraphs);
                }
                bResult = bRequested || bResult;
            }
        }
        // Put back the dynamic idles and the subgraphs that cannot be rebuilt later.
        BGSAnimationSystemUtils::ApplyActiveDynamicIdlesForLoadedActor(arActor, arAnimationGraphManagerC);
        BGSAnimationSystemUtils::ApplyUnrecoverableSubgraphsForLoadedActor(arActor, arAnimationGraphManagerC);
    }
    return bResult;
}
}   // namespace f4m_140e38540
