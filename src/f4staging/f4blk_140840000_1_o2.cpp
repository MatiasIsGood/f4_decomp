// src/f4staging/f4blk_140840000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1408410f0
namespace f4m_1408410f0 {
// Reads the high-resolution performance counter.  src: reasoned name
extern "C" uint64_t FUN_141b1a1a0(void* timer);

// Updates the frame timer with the elapsed time.  src: reasoned name
extern "C" void FUN_141b138d0(void* timer, uint64_t elapsed);

// The per-frame parameters handed to the renderer.  src: reasoned name
struct FrameParams {
    float value;         // 0x00
    uint64_t unknown08;  // 0x08
    uint64_t unknown10;  // 0x10
    uint32_t unknown18;  // 0x18
};

// Submits the frame parameters to the renderer object.  src: reasoned name
extern "C" void FUN_141ba3be0(void* renderer, FrameParams* params);

// The timer baseline and its frequency.  src: reasoned name
extern "C" uint64_t DAT_145a592f0;
extern "C" uint64_t DAT_145b5b6b0;

// The renderer object and its frame-state gate.  src: reasoned name
extern "C" uint8_t* DAT_145a592e8;
extern "C" uint32_t DAT_145a59328;

// The frame counter and its scaling constants.  src: reasoned name
extern "C" uint64_t DAT_145a59308;
extern "C" float DAT_142c4b1ec;
extern "C" float DAT_142c4b194;

// The toggled frame-state flag.  src: reasoned name
extern "C" uint32_t DAT_146721cc4;

// Advances the frame timer and submits a frame to the renderer when its state allows it.  src: reasoned name
void UpdateFrameTimer()
{
    uint64_t now = FUN_141b1a1a0(&DAT_145a592f0);
    uint64_t elapsed = (now - DAT_145a592f0) * 1000 / DAT_145b5b6b0;
    FUN_141b138d0(&DAT_145a592f0, elapsed);

    if (DAT_145a592e8 != NULL && DAT_145a59328 == 0)
    {
        float value = (float)DAT_145a59308;
        value *= DAT_142c4b194;

        FrameParams params = { value, 0, 1, 0 };
        FUN_141ba3be0(DAT_145a592e8, &params);

        DAT_146721cc4 ^= 1;
    }
}
}   // namespace f4m_1408410f0

// @f4 0x1408411a0
namespace f4m_1408411a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* DAT_145a592e8;

void FUN_1408411a0()
{
	RefCounted* pObject = DAT_145a592e8;
	if (pObject)
	{
		DAT_145a592e8 = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1408411a0

// @f4 0x1408411d0
namespace f4m_1408411d0 {
// src: CommonLibF4, RE/N/NiAVObject.h
class NiAVObject
{
public:
    bool GetAppCulled() const { return (flags & 1) != 0; }

private:
    unsigned char unk00[0x108];
    uint64_t flags;
};

template<class T> class NiPointer
{
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
private:
    T* ptr;
};

extern NiPointer<NiAVObject> DAT_145a592e8;

class WorldCameraMode
{
public:
    static bool QCloudsVisible();
};

// src: PC_PDB_2019 0x1408411d0
bool WorldCameraMode::QCloudsVisible()
{
    return DAT_145a592e8 ? !DAT_145a592e8->GetAppCulled() : false;
}
}   // namespace f4m_1408411d0

// @f4 0x140841200
namespace f4m_140841200 {
// src: reasoned name. The settings object: virtual slot 45 switches it on or off, and its first flag bit at +0x108
// says it is off.
class SettingsSwitch {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void SetEnabled(bool enabled);  // 2D (reasoned name)

    char unk008[0x100];
    uint8_t disabled : 1;  // 108
};

extern SettingsSwitch* DAT_145a592e8;  // the settings object, when it exists

// src: reasoned name. Switches the setting on unless the flag says otherwise.
void FUN_140841200(bool disabled)
{
    if (DAT_145a592e8) {
        DAT_145a592e8->SetEnabled(!disabled);
    }
}
}   // namespace f4m_140841200

// @f4 0x140841230
namespace f4m_140841230 {
// src: PC_PDB_2019 (BGSTerrainManager: whether its map terrain is ready at 0x3d, name assumed)
class BGSTerrainManager
{
public:
    char cData00[0x3d];
    bool bHasMapData;   // 0x3d
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

// src: PC_PDB_2019 (PlayerCharacter: the world the map is forced to at 0x8b0, name assumed)
class PlayerCharacter
{
public:
    char cData00[0x8b0];
    TESWorldSpace* pMapWorldOverride;   // 0x8b0
};

extern PlayerCharacter* DAT_145aa4388;   // the player
extern TES* DAT_145aa4288;               // the world
extern const char* DAT_14374d8c8;        // the editor ID of the default map world

TESWorldSpace* FUN_140152eb0(const char* apEditorID);   // the world space with that editor ID

// src: PC_PDB_2019 (WorldCameraMode)
class WorldCameraMode
{
public:
    static TESWorldSpace* DetermineMapWorld();
};

// The world the map shows: the player's forced map world or the current one, taken up to its root parent; the default
// world when there is none or its terrain has no map data.
// src: PC_PDB_2019 0x140841230
TESWorldSpace* WorldCameraMode::DetermineMapWorld()
{
    TESWorldSpace* pWorld = DAT_145aa4388->pMapWorldOverride;
    if (!pWorld)
        pWorld = DAT_145aa4288->GetWorldSpace();
    while (pWorld && pWorld->GetParentWorldSimple())
        pWorld = pWorld->GetParentWorldSimple();
    if (!pWorld)
        pWorld = FUN_140152eb0(DAT_14374d8c8);
    if (pWorld && !pWorld->GetTerrainManager(false)->bHasMapData)
        pWorld = FUN_140152eb0(DAT_14374d8c8);
    return pWorld;
}
}   // namespace f4m_140841230

// @f4 0x1408412d0
namespace f4m_1408412d0 {
class TESWorldSpace;
class BGSTerrainNode;
class TESObjectCELL;

class BGSTerrainManager
{
public:
    struct CullState
    {
        bool bCullA;
        bool bCullB;
        bool bCullC;
        bool bCullD;
        bool bCullE;

        CullState() { bCullD = false; bCullE = false; bCullA = false; bCullB = false; bCullC = false; }
    };

    void SetMapMode(bool abMapMode);
    void SetCullState(const CullState& arState);

    uint8_t unk00[0x10];
    BGSTerrainNode* pRootNode;
};

class BGSTerrainNode
{
public:
    void Show(bool abShow);
};

class BGSTerrainChunk
{
public:
    static void AttachWater(bool abAttach);
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
    TESWorldSpace* GetParentWorldSimple() const;
};

class NiAVObject
{
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void SetAppCulled(bool abCulled);
};

class NiNode
{
public:
    uint8_t unk000[0x128];
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usSize;
};

class TESObjectCELL
{
public:
    NiNode* Get3D() const;

    uint8_t unk00[0x44];
    uint8_t cCellState;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    uint8_t unk00[0x10];
    uint32_t uiLength;
};

class TES
{
public:
    TESObjectCELL* GetSkyCell() const;

    uint8_t unk00[0x18];
    GridCellArray* pGridCells;
    uint8_t unk20[0x38];
    TESObjectCELL* pInteriorCell;
};

class PlayerCharacter
{
public:
    uint8_t unk000[0x8b0];
    TESWorldSpace* pWorldSpace;
};

struct tagRECT
{
    int left;
    int top;
    int right;
    int bottom;
};

class BSShaderManager
{
public:
    static void SetLoadedRange(tagRECT* apRect);
};

struct CullCellNodeFunctor
{
    bool bCull;
};

struct MoveMapRefFunctor
{
    void* pData;
};

extern PlayerCharacter* DAT_145aa4388;
extern BGSTerrainManager* DAT_145a54488;
extern bool DAT_145a592b0;
extern TES* DAT_145aa4288;
extern uint32_t DAT_142d08400[6];
extern void* DAT_145a544d0;

void FUN_140841d80(CullCellNodeFunctor* apFunctor, TESObjectCELL* apCell);
void FUN_140841c60(TESObjectCELL* apCell, MoveMapRefFunctor* apFunctor);

class WorldCameraMode
{
public:
    static TESWorldSpace* DetermineMapWorld();
    static void SwitchWorldToLOD();
};

inline void CullCellNodes(TESObjectCELL* apCell)
{
    const uint32_t* pindex = DAT_142d08400;
    for (size_t i = 0; i < 6; ++i, ++pindex)
    {
        uint32_t uiIndex = *pindex;
        NiNode* pnode = apCell->Get3D();
        if (pnode && uiIndex < pnode->usSize)
        {
            NiAVObject* pchild = pnode->ppChildren[uiIndex];
            if (pchild)
                pchild->SetAppCulled(true);
        }
    }
}

// src: PC_PDB_2019 0x1408412d0
void WorldCameraMode::SwitchWorldToLOD()
{
    TESWorldSpace* pmapWorld = DetermineMapWorld();
    for (TESWorldSpace* pworld = DAT_145aa4388->pWorldSpace;
         pworld && pworld != pmapWorld && pworld->GetTerrainManager(false);
         pworld = pworld->GetParentWorldSimple())
    {
        BGSTerrainNode* pnode = pworld->GetTerrainManager(false)->pRootNode;
        if (pnode)
            pnode->Show(false);
    }

    BGSTerrainManager* pcurrent = DAT_145a54488;
    if (pcurrent && pmapWorld && pcurrent != pmapWorld->GetTerrainManager(false))
    {
        BGSTerrainNode* pnode = pcurrent->pRootNode;
        if (pnode)
            pnode->Show(false);
    }

    if (pmapWorld && pmapWorld->GetTerrainManager(false))
    {
        BGSTerrainManager* pmanager = pmapWorld->GetTerrainManager(false);
        pmanager->SetMapMode(true);
        BGSTerrainManager::CullState kstate;
        kstate.bCullC = true;
        pmanager->SetCullState(kstate);
    }

    if (DAT_145a592b0)
        BGSTerrainChunk::AttachWater(true);

    TES* ptes = DAT_145aa4288;
    {
    CullCellNodeFunctor kcullFunc;
    kcullFunc.bCull = true;
    TESObjectCELL* pinterior = ptes->pInteriorCell;
    if (pinterior)
    {
        CullCellNodes(pinterior);
    }
    else
    {
        GridCellArray* pgrid = ptes->pGridCells;
        for (uint32_t x = 0; x < pgrid->uiLength; ++x)
        {
            for (uint32_t y = 0; y < pgrid->uiLength; ++y)
            {
                TESObjectCELL* pcell = pgrid->Get(x, y)->pCell;
                if (pcell && pcell->cCellState == 8)
                    CullCellNodes(pcell);
            }
        }

        TESObjectCELL* psky = ptes->GetSkyCell();
        if (psky && psky->cCellState == 8)
            FUN_140841d80(&kcullFunc, psky);
    }
    }

    TESObjectCELL* psky2 = DAT_145aa4288->GetSkyCell();
    if (psky2)
    {
        MoveMapRefFunctor kmoveFunc;
        kmoveFunc.pData = DAT_145a544d0;
        FUN_140841c60(psky2, &kmoveFunc);
    }

    tagRECT kemptyRect;
    kemptyRect.top = 0;
    kemptyRect.right = 0;
    kemptyRect.left = 0;
    kemptyRect.bottom = 0;
    BSShaderManager::SetLoadedRange(&kemptyRect);
}
}   // namespace f4m_1408412d0

// @f4 0x1408415c0
namespace f4m_1408415c0 {
struct TESWorldSpace;
struct BGSTerrainManager;

struct CullCellNodeFunctor
{
    bool bCull;
};

extern void* DAT_145aa4388;
extern void* DAT_145aa4288;
extern void* DAT_145a54488;
extern uint32_t DAT_142d08400;

void* FUN_140841230();
BGSTerrainManager* FUN_140493070(TESWorldSpace*, bool);
TESWorldSpace* FUN_1404935e0(TESWorldSpace*);
void FUN_1407c6dd0(void*, bool);
void** FUN_1401d2d00(void*, uint32_t, uint32_t);
void* FUN_1403b30f0(void*);
void* FUN_1400f5350(void*);
__declspec(noalias) uint32_t FUN_140841d80(const CullCellNodeFunctor&, void*);
void FUN_1407c2970(BGSTerrainManager*, bool);
void FUN_1407c2d80(BGSTerrainManager*);

static inline void CullNode(void* node)
{
    (*(void (__fastcall **)(void*, int))(*(uintptr_t*)node + 0x168))(node, 0);
}

void FUN_1408415c0()
{
    TESWorldSpace* mapWorld = (TESWorldSpace*)FUN_140841230();
    TESWorldSpace* world = *(TESWorldSpace**)((uint8_t*)DAT_145aa4388 + 0x8b0);

    while (world != 0 && world != mapWorld &&
        FUN_140493070(world, false) != 0)
    {
        BGSTerrainManager* terrainManager = FUN_140493070(world, false);
        void* terrainNode = *(void**)((uint8_t*)terrainManager + 0x10);
        if (terrainNode != 0)
        {
            FUN_1407c6dd0(terrainNode, true);
        }
        world = FUN_1404935e0(world);
    }

    BGSTerrainManager* mapTerrainManager = (BGSTerrainManager*)DAT_145a54488;
    if (mapTerrainManager != 0 && mapWorld != 0)
    {
        if (mapTerrainManager != FUN_140493070(mapWorld, false))
        {
            void* terrainNode = *(void**)((uint8_t*)mapTerrainManager + 0x10);
            if (terrainNode != 0)
            {
                FUN_1407c6dd0(terrainNode, true);
            }
        }
    }
    void* tes = DAT_145aa4288;

    CullCellNodeFunctor cullNodeFunc;
    (&cullNodeFunc.bCull)[0] = false;
    void* __restrict cell = *(void**)((uint8_t*)tes + 0x58);

    if (cell != 0)
    {
        uint32_t* indices = &DAT_142d08400;
        uint64_t count = 6;
        do
        {
            uint32_t index = *indices;
            void* node3D = FUN_1403b30f0(cell);
            if (node3D != 0 && index < *(uint16_t*)((uint8_t*)node3D + 0x132))
            {
                void* nodes = *(void**)((uint8_t*)node3D + 0x128);
                void* node = *(void**)((uint8_t*)nodes + (uintptr_t)index * 8);
                if (node != 0)
                {
                    CullNode(node);
                }
            }
            ++indices;
        } while (--count != 0);
    }
    else
    {
        uint32_t row = 0;
        void* grid = *(void**)((uint8_t*)tes + 0x18);
        
        uint64_t cullCount = (uint64_t)row + 6;
        if (*(uint32_t*)((uint8_t*)grid + 0x10) != 0)
        {
            do
            {
                uint32_t column = 0;
                if (*(uint32_t*)((uint8_t*)grid + 0x10) != 0)
                {
                    do
                    {
                        void** entry = FUN_1401d2d00(grid, row, column);
                        void* gridCell = *entry;
                        if (gridCell != 0 && *(uint8_t*)((uint8_t*)gridCell + 0x44) == 8)
                        {
                            uint32_t* indices = &DAT_142d08400;
                            uint64_t count = cullCount;
                            do
                            {
                                uint32_t index = *indices;
                                void* node3D = FUN_1403b30f0(gridCell);
                                if (node3D != 0 && index < *(uint16_t*)((uint8_t*)node3D + 0x132))
                                {
                                    void* nodes = *(void**)((uint8_t*)node3D + 0x128);
                                    void* node = *(void**)((uint8_t*)nodes + (uintptr_t)index * 8);
                                    if (node != 0)
                                    {
                                        CullNode(node);
                                    }
                                }
                                ++indices;
                            } while (--count != 0);
                        }
                        ++column;
                    } while (column < *(uint32_t*)((uint8_t*)grid + 0x10));
                }
                ++row;
            } while (row < *(uint32_t*)((uint8_t*)grid + 0x10));
        }

        void* skyCell = FUN_1400f5350(tes);
        if (skyCell != 0 && *(uint8_t*)((uint8_t*)skyCell + 0x44) == 8)
        {
            FUN_140841d80(cullNodeFunc, skyCell);
        }
    }

    if (mapWorld != 0 && FUN_140493070(mapWorld, false) != 0)
    {
        BGSTerrainManager* terrainManager = FUN_140493070(mapWorld, false);
        FUN_1407c2970(terrainManager, false);
        FUN_1407c2d80(terrainManager);
    }
}
}   // namespace f4m_1408415c0

// @f4 0x140841850
namespace f4m_140841850 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140841850(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140841850

// @f4 0x1408418d0
namespace f4m_1408418d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408418d0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408418d0

// @f4 0x140841960
namespace f4m_140841960 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140841960(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140841960

// @f4 0x140841980
namespace f4m_140841980 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140841980(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140841980

// @f4 0x1408419d0
namespace f4m_1408419d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408419d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408419d0

// @f4 0x140841a20
namespace f4m_140841a20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140841a20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140841a20

// @f4 0x140841b20
namespace f4m_140841b20 {
// FUN_140841b20: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to FUN_140841d80
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** FUN_1401d2d00(Grid* grid, uint32_t column, uint32_t row);
uint32_t FUN_140841d80(Visitor* visitor, Occupant* occupant);

uint32_t FUN_140841b20(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *FUN_1401d2d00(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = FUN_140841d80(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_140841b20

// @f4 0x140841bd0
namespace f4m_140841bd0 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 FUN_140841b20(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 FUN_140841d80(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 FUN_140841bd0(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* DAT_145aa4288;
TESObjectCELL_140cf5760* FUN_1400f5350(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::FUN_140841bd0(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = DAT_145aa4288->pInteriorCell;
    if (cell)
        result = FUN_140841d80(arFunc, cell);
    else
    {
        result = FUN_140841b20(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = FUN_1400f5350(this);
            if (cell && cell->IsAttached())
                result = FUN_140841d80(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_140841bd0

// @f4 0x140841d40
namespace f4m_140841d40 {
void FUN_141b1a0f0(void*, int);

void* FUN_140841d40(void* apArg1)
{
    FUN_141b1a0f0(apArg1, 0);
    return apArg1;
}
}   // namespace f4m_140841d40

// @f4 0x140841d80
namespace f4m_140841d80 {
extern "C" void* FUN_1403b30f0(void* handle);
extern "C" uint32_t DAT_142d08400;

struct Cls_140841d80_ctx {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[2];
    uint16_t unk132;
};

extern "C" int FUN_140841d80(uint8_t* self, void* handle)
{
    uint32_t* table = &DAT_142d08400;
    uint64_t count = 6;
    do {
        uint32_t idx = *table;
        Cls_140841d80_ctx* ctx = static_cast<Cls_140841d80_ctx*>(FUN_1403b30f0(handle));
        if (ctx != nullptr && idx < ctx->unk132) {
            void* obj = ctx->unk128[idx];
            if (obj != nullptr) {
                void** vtbl = *static_cast<void***>(obj);
                reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[0x2d])(obj, *self);
            }
        }
        ++table;
        --count;
    } while (count != 0);
    return static_cast<int>(count + 1);
}
}   // namespace f4m_140841d80

// @f4 0x140841e10
namespace f4m_140841e10 {
struct FlagHolder_140841e10 { uint8_t pad[0x10]; uint32_t flags; bool IsSet() const { return (flags >> 28) & 1; } };
struct Inner_140841e10;
struct Link_140841e10 { virtual void p0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35(); virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39(); virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43(); virtual void a44(); virtual void a45(); virtual void a46(); virtual void a47(); virtual void a48(); virtual void a49(); virtual void a50(); virtual void a51(); virtual void a52(); virtual void a53(); virtual void a54(); virtual void a55(); virtual void a56(); virtual void a57(); virtual void a58(); virtual void a59(); virtual void a60(); virtual void Notify(Inner_140841e10* obj); };
struct Inner_140841e10 { uint8_t pad[0x28]; Link_140841e10* link; };
struct Target_140841e10 {
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    virtual void q45();
    virtual void q46();
    virtual void q47();
    virtual void q48();
    virtual void q49();
    virtual void q50();
    virtual void q51();
    virtual void q52();
    virtual void q53();
    virtual void q54();
    virtual void q55();
    virtual void q56();
    virtual void q57();
    virtual void q58();
    virtual void q59();
    virtual void q60();
    virtual void q61();
    virtual void q62();
    virtual void q63();
    virtual void q64();
    virtual void q65();
    virtual void q66();
    virtual void q67();
    virtual void q68();
    virtual void q69();
    virtual void q70();
    virtual void q71();
    virtual void q72();
    virtual void q73();
    virtual void q74();
    virtual void q75();
    virtual void q76();
    virtual void q77();
    virtual void q78();
    virtual void q79();
    virtual void q80();
    virtual void q81();
    virtual void q82();
    virtual void q83();
    virtual void q84();
    virtual void q85();
    virtual void q86();
    virtual void q87();
    virtual void q88();
    virtual void q89();
    virtual void q90();
    virtual void q91();
    virtual void q92();
    virtual void q93();
    virtual void q94();
    virtual void q95();
    virtual void q96();
    virtual void q97();
    virtual void q98();
    virtual void q99();
    virtual void q100();
    virtual void q101();
    virtual void q102();
    virtual void q103();
    virtual void q104();
    virtual void q105();
    virtual void q106();
    virtual void q107();
    virtual void q108();
    virtual void q109();
    virtual void q110();
    virtual void q111();
    virtual void q112();
    virtual void q113();
    virtual void q114();
    virtual void q115();
    virtual void q116();
    virtual void q117();
    virtual void q118();
    virtual void q119();
    virtual void q120();
    virtual void q121();
    virtual void q122();
    virtual void q123();
    virtual void q124();
    virtual void q125();
    virtual void q126();
    virtual void q127();
    virtual void q128();
    virtual void q129();
    virtual void q130();
    virtual void q131();
    virtual void q132();
    virtual void q133();
    virtual void q134();
    virtual void q135();
    virtual void q136();
    virtual void q137();
    virtual void q138();
    virtual void q139();
    virtual Inner_140841e10* GetInner();
    uint8_t pad[0xe0 - 8];
    FlagHolder_140841e10* holder;
};
struct Owner_140841e10 { virtual void p0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7(); virtual void b8(); virtual void b9(); virtual void b10(); virtual void b11(); virtual void b12(); virtual void b13(); virtual void b14(); virtual void b15(); virtual void b16(); virtual void b17(); virtual void b18(); virtual void b19(); virtual void b20(); virtual void b21(); virtual void b22(); virtual void b23(); virtual void b24(); virtual void b25(); virtual void b26(); virtual void b27(); virtual void b28(); virtual void b29(); virtual void b30(); virtual void b31(); virtual void b32(); virtual void b33(); virtual void b34(); virtual void b35(); virtual void b36(); virtual void b37(); virtual void b38(); virtual void b39(); virtual void b40(); virtual void b41(); virtual void b42(); virtual void b43(); virtual void b44(); virtual void b45(); virtual void b46(); virtual void b47(); virtual void b48(); virtual void b49(); virtual void b50(); virtual void b51(); virtual void b52(); virtual void b53(); virtual void b54(); virtual void b55(); virtual void b56(); virtual void b57(); virtual void Attach(Inner_140841e10* obj, bool flag); };
struct Mgr_140841e10 { Owner_140841e10* owner; };

int FUN_140841e10(Mgr_140841e10* self, Target_140841e10* target)
{
    if (target && target->holder->IsSet())
    {
        Inner_140841e10* inner = target->GetInner();
        inner->link->Notify(inner);
        self->owner->Attach(inner, true);
    }
    return 1;
}
}   // namespace f4m_140841e10

// @f4 0x140841ea0
namespace f4m_140841ea0 {
extern uint64_t DAT_145b5b6b0;  // the tick frequency

// src: reasoned name. A timer holding its 64-bit start tick at +0.
class TickTimer {
public:
    uint64_t FUN_141b1a1a0();  // the current tick
    uint64_t FUN_140841ea0();

    uint64_t start;  // 00
};

// Returns the milliseconds elapsed since the start tick.
uint64_t TickTimer::FUN_140841ea0()
{
    return (FUN_141b1a1a0() - start) * 1000 / DAT_145b5b6b0;
}
}   // namespace f4m_140841ea0

// @f4 0x140841f50
namespace f4m_140841f50 {
extern uint64_t DAT_145b5b6b0; // the timer frequency (ticks per second)

uint64_t FUN_141b1a1a0(); // the current tick count

// src: reasoned
struct Timer_140841f50
{
    void FUN_140841f50();
    void FUN_141b138d0(uint64_t milliseconds);

    uint64_t start; // 0x00
};

// Reports the milliseconds elapsed since the start.
void Timer_140841f50::FUN_140841f50()
{
    FUN_141b138d0((FUN_141b1a1a0() - start) * 1000 / DAT_145b5b6b0);
}
}   // namespace f4m_140841f50
