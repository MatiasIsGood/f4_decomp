// src/f4staging/f4blk_1400f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1400fc030
namespace f4m_1400fc030 {
struct SlotObject;

// Owner of two fixed-size pointer tables whose lengths are global counts.
struct SlotTables
{
    uint8_t headerData[0x60];
    SlotObject** secondTable;  // 0x60
    SlotObject** firstTable;   // 0x68
};

extern uint32_t DAT_1436d4888;
extern uint32_t DAT_1436d4870;

void FUN_1403c0dd0(SlotObject* object);

// Runs the per-object update over every filled slot of both tables.
void FUN_1400fc030(SlotTables* tables)
{
    for (uint32_t i = 0; i < DAT_1436d4888; ++i)
    {
        if (tables->firstTable[i])
            FUN_1403c0dd0(tables->firstTable[i]);
    }
    for (uint32_t i = 0; i < DAT_1436d4870; ++i)
    {
        if (tables->secondTable[i])
            FUN_1403c0dd0(tables->secondTable[i]);
    }
}
}   // namespace f4m_1400fc030

// @f4 0x1400fc0d0
namespace f4m_1400fc0d0 {
class BGSTerrainManager;
class GridDistantArray;
class ImageSpaceModifierInstance;
class NiDirectionalLight;
class NiFogProperty;
class NiNode;
class Sky;
class TESClimate;
class TESObjectCELL;
class TESRegion;
struct PositionPlayerEvent;

namespace BSResource {
namespace Archive2 {
struct StreamOpenedEvent;
}
}

// src: reasoned declarations for the event bases recorded in the TES layout
enum BSEventNotifyControl : int;
template <class T>
class BSTEventSource;
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};

template <class T>
class NiPointer {
    T* pointer;
};

// src: PC_PDB_2019 (form component names and world-space base classes)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
    struct SourceFiles;

    SourceFiles* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESFullName : public BaseFormComponent {
    const char* fullName;
};

class TESTexture : public BaseFormComponent {
    const char* textureName;
};

// src: reasoned scatter table layout for the world-space cell map
struct BSTDefaultScatterTable;
template <class Key, class Value, class Table>
class BSTHashMap {
    struct Entry;
    struct EntryStorage {
        void* allocationContext;
        Entry* entries;
    };

    void* tableContext;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    EntryStorage allocator;
};

// src: PC_PDB_2019 (world-space layout and member declarations)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    void ClearPortalGraph();
    TESObjectCELL* GetSkyCell();

    enum : unsigned char { kFixedCenter = 0x40 }; // src: reasoned name for the fixed center flag
    struct ShortPoint {
        short x;
        short y;
    };

    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
    TESObjectCELL* pPersistentCell;
    BGSTerrainManager* pTerrainManager;
    TESClimate* pClimate;
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    unsigned char cWorldFlags;
    ShortPoint FixedCenter;
};

// src: PC_PDB_2019 (virtual method names and grid interface)
class GridArray {
public:
    virtual ~GridArray();
    virtual void KillAll();
    virtual void Detach(unsigned int x, unsigned int y);
    virtual bool SetCenter(int x, int y);

    int centerX; // src: reasoned name for the grid center coordinate
    int centerY; // src: reasoned name for the grid center coordinate
};

class GridCellArray : public GridArray {
public:
    bool HasAllCellsLoaded() const;
    void EnableQueuedCellAttachDetach(bool enable);
};

// src: PC_PDB_2019 (member declarations)
class TESObjectCELL {
public:
    bool IsRefListLocked();
    void QueueReferences(bool immediate);
};

class TESDataHandler {
public:
    void UnloadCell(TESObjectCELL* cell);
};

// src: reasoned name for the task priority used when preloading cells
enum IO_TASK_PRIORITY { kCellPreloadPriority = 5 };

// src: PC_PDB_2019 (member declaration)
class ExteriorCellLoader {
public:
    void QueueCellLoad(TESObjectCELL* cell, TESWorldSpace* world, short x, short y,
        bool preload, IO_TASK_PRIORITY priority, bool singleCell);
};

// src: PC_PDB_2019 (TES layout and member declarations)
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    void PreloadWorld(TESWorldSpace* apWorld, int aiCellX, int aiCellY, bool abBufferSingleCell);

protected:
    unsigned int FreeExteriorBuffer(bool freeAll, TESWorldSpace* world);

private:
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
    void (*pfnTACCallbackFunc)();
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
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
};

extern SettingT<INISettingCollection> iInteriorBufferSize; // src: PC_PDB_2019
extern SettingT<INIPrefSettingCollection> uGridsToLoad; // src: PC_PDB_2019
extern TESDataHandler* DAT_1458cf080;
extern ExteriorCellLoader* DAT_1459d66b0;
void FUN_1400f7a90(TES* tes, TESWorldSpace* world, bool clear);
void FUN_1403a8010();

// src: PC_PDB_2019 0x1400fc0d0
void TES::PreloadWorld(TESWorldSpace* apWorld, int aiCellX, int aiCellY, bool abBufferSingleCell)
{
    if (!apWorld)
        return;

    if (abBufferSingleCell) {
        DAT_1459d66b0->QueueCellLoad(nullptr, apWorld, static_cast<short>(aiCellX),
            static_cast<short>(aiCellY), true, kCellPreloadPriority, true);
        return;
    }

    if (!pInteriorCell)
        return;

    bool changedWorld = false;
    if (pWorldSpace != apWorld) {
        if (pWorldSpace) {
            pWorldSpace->ClearPortalGraph();
            if (pInteriorCell && DAT_1458cf080) {
                GridCellArray* grid = pGridCellA;
                grid->EnableQueuedCellAttachDetach(false);
                pGridCellA->KillAll();
                FUN_1403a8010();
                grid->EnableQueuedCellAttachDetach(true);
            }
            FreeExteriorBuffer(true, nullptr);
            for (unsigned int index = 0; index < iInteriorBufferSize.uValue.u; ++index) {
                TESObjectCELL* cell = pInteriorBuffer[index];
                if (cell && (!pInteriorCell || cell != pInteriorCell) && !cell->IsRefListLocked()) {
                    DAT_1458cf080->UnloadCell(pInteriorBuffer[index]);
                    pInteriorBuffer[index] = nullptr;
                }
            }
            bFadeWhenLoading = true;
        }

        FUN_1400f7a90(this, apWorld, false);
        changedWorld = true;
        TESObjectCELL* skyCell = apWorld->GetSkyCell();
        if (skyCell)
            skyCell->QueueReferences(false);
    }

    if (apWorld->cFlags & TESWorldSpace::kFixedCenter) {
        aiCellX = apWorld->FixedCenter.x;
        aiCellY = apWorld->FixedCenter.y;
    }

    if (changedWorld || pGridCellA->centerX != aiCellX || pGridCellA->centerY != aiCellY ||
        !pGridCellA->HasAllCellsLoaded()) {
        pGridCellA->SetCenter(aiCellX, aiCellY);
        iSaveGridX = aiCellX;
        iSaveGridY = aiCellY;
        iCurrentQueuedX = aiCellX;
        iCurrentQueuedY = aiCellY;

        short radius = static_cast<short>(uGridsToLoad.uValue.u / 2);
        for (short x = static_cast<short>(-radius); x <= radius; ++x) {
            for (short y = static_cast<short>(-radius); y <= radius; ++y) {
                DAT_1459d66b0->QueueCellLoad(nullptr, apWorld, static_cast<short>(aiCellX + x),
                    static_cast<short>(aiCellY + y), true, kCellPreloadPriority, false);
            }
        }
    }
}
}   // namespace f4m_1400fc0d0

// @f4 0x1400fc340
namespace f4m_1400fc340 {
uint64_t FUN_140391db0(uint64_t, uint64_t, uint32_t, uint32_t, uint16_t, uint8_t, uint32_t, uint8_t);

extern uint64_t DAT_1459d66b0;

void FUN_1400fc340(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return;
    }
    const uint64_t value1 = DAT_1459d66b0;
    FUN_140391db0(value1, arg2, 0, 0, static_cast<uint16_t>(0), 1, 5, static_cast<uint8_t>(0));
    return;
}
}   // namespace f4m_1400fc340

// @f4 0x1400fc5f0
namespace f4m_1400fc5f0 {
// TES::LoadGame  // src: PDB 1.10.155

extern "C" {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cb328[];
extern unsigned char DAT_1436d1550[];
extern unsigned DAT_1438cce04;
extern unsigned __int64 DAT_1458cf080;
extern unsigned __int64 DAT_1458d0930;
extern unsigned __int64 DAT_145a73360;

unsigned int FUN_14000a8a0(void* result, void* reference);
void FUN_140029ca0(void* array, unsigned int count);
void FUN_14010d6b0(void* array, unsigned int count);
bool FUN_14011b060(unsigned __int64 dataHandler, unsigned int formID);
unsigned __int64 FUN_140152c90(unsigned int formID);
void* FUN_1401d2d00(void* grid, unsigned int x, unsigned int y);
void FUN_140cde0b0(unsigned __int64 saveLoadGame, unsigned int formID);
void FUN_140d06bc0(void* buffer, unsigned int* formID);
unsigned int FUN_140d06dc0(void* buffer);
void FUN_140d06e20(void* buffer, void* data, unsigned int size, unsigned int count);
void FUN_142809410(unsigned int oldID, unsigned int newID);
__int64 FUN_142936c62(__int64 object, int, __int64, __int64, int);
}

// TES object, only the fields LoadGame touches.  src: PDB 1.10.155
struct TESLoad {
    char pad0[0x18];
    void* pGridCellA;           // 0x18
    char pad1[0xC0];
    void* DeadCount;            // 0xe0 (BSTArray data pointer)
};

struct GridCell {
    void* vtable;               // 0x0
    char pad2[0xC];
    unsigned int iFormID;       // 0x14
};

struct GridCellArray {
    char pad3[0x10];
    unsigned int iDimension;    // 0x10
};

void FUN_1400fc5f0(TESLoad* self, void* apLoadGameBuffer)
{
    unsigned int deadCount = FUN_140d06dc0(apLoadGameBuffer);
    FUN_14010d6b0(&self->DeadCount, deadCount);

    if (deadCount != 0)
    {
        __int64 offset = 0;
        __int64 remaining = deadCount;
        do
        {
            char* pBuffer = (char*)self->DeadCount;
            unsigned int cellID = 0;
            FUN_140d06bc0(apLoadGameBuffer, &cellID);
            __int64 form = (__int64)FUN_140152c90(cellID);
            __int64 actorBase = FUN_142936c62(form, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436d1550, 0);
            *(unsigned long long*)(pBuffer + offset) = actorBase;
            FUN_140d06e20(apLoadGameBuffer, pBuffer + offset + 8, 2, 2);
            offset += 16;
        } while (--remaining != 0);
    }

    unsigned int gridSize = 0;
    FUN_140d06e20(apLoadGameBuffer, &gridSize, 4, 4);
    for (unsigned int j = 0; j < gridSize; ++j)
    {
        for (unsigned int k = 0; k < gridSize; ++k)
        {
            unsigned int cellID = 0;
            FUN_140d06bc0(apLoadGameBuffer, &cellID);
            GridCellArray* pGridCellA = (GridCellArray*)self->pGridCellA;
            unsigned int iDimension = pGridCellA->iDimension;
            if (j < iDimension && k < iDimension)
            {
                GridCell* pCell = *(GridCell**)FUN_1401d2d00(pGridCellA, j, k);
                if (pCell != nullptr && cellID != 0 &&
                    FUN_14011b060(DAT_1458cf080, pCell->iFormID))
                {
                    FUN_140cde0b0(DAT_145a73360, cellID);
                    FUN_142809410(pCell->iFormID, cellID);
                    void** vtable = (void**)pCell->vtable;
                    ((void(__fastcall*)(GridCell*, unsigned int, bool))vtable[0x208 / 8])(pCell, cellID, true);
                }
            }
        }
    }

    unsigned int queuedCount = FUN_140d06dc0(apLoadGameBuffer);
    FUN_140029ca0(&DAT_1458d0930, queuedCount);
    if (queuedCount != 0)
    {
        __int64 offset = 0;
        __int64 remaining = queuedCount;
        do
        {
            char* pBuffer = *(char**)&DAT_1458d0930;
            unsigned int cellID = 0;
            FUN_140d06bc0(apLoadGameBuffer, &cellID);
            __int64 form = (__int64)FUN_140152c90(cellID);
            __int64 refr = FUN_142936c62(form, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436cb328, 0);
            unsigned int handleBits;
            if (refr == 0 || (*(unsigned int*)(refr + 0x28) & 0x3FF) != 0)
            {
                FUN_14000a8a0(&handleBits, (void*)refr);
            }
            else
            {
                handleBits = DAT_1438cce04;
            }
            *(unsigned int*)(pBuffer + offset) = handleBits;
            offset += 4;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1400fc5f0

// @f4 0x1400fcd40
namespace f4m_1400fcd40 {
extern uint32_t DAT_1458d0940;
extern uint32_t* DAT_1458d0930;

bool FUN_1400fcd40(void* unused, uint32_t* value)
{
    uint32_t count = DAT_1458d0940;
    uint32_t index = ~0u;
    uint32_t i = 0;

    if (count != 0) {
        uint32_t* entry = DAT_1458d0930;
        do {
            if (index != ~0u)
                break;
            if (*entry == *value)
                index = i;
            ++i;
            ++entry;
        } while (i < count);
    }

    return index != ~0u;
}
}   // namespace f4m_1400fcd40

// @f4 0x1400fcd90
namespace f4m_1400fcd90 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class Controller {
public:
    virtual ~Controller();
};

Controller* FUN_1401d2b20(void* memory);
void FUN_1401d2e60(Controller* controller, bool flag);

struct ControllerOwner {
    void FUN_1400fcd90(bool flag);

    uint8_t unk00[0x18];
    Controller* controller;
};

// Replaces the controller with a fresh one.
void ControllerOwner::FUN_1400fcd90(bool flag) {
    if (controller) {
        delete controller;
    }
    void* memory = GetMemoryManager()->Allocate(0x68, 0, false);
    Controller* created = memory ? FUN_1401d2b20(memory) : 0;
    controller = created;
    FUN_1401d2e60(created, flag);
}
}   // namespace f4m_1400fcd90

// @f4 0x1400fcf00
namespace f4m_1400fcf00 {
extern "C" int DAT_1436d4888;

// src: reasoned - reads a global dword
int FUN_1400fcf00()
{
    return DAT_1436d4888;
}
}   // namespace f4m_1400fcf00

// @f4 0x1400fcf10
namespace f4m_1400fcf10 {
// mov eax, dword ptr [rip -> DAT_1436d4870]. // src: reasoned name

extern "C" { extern int DAT_1436d4870; }

int FUN_1400fcf10(void)
{
    return DAT_1436d4870;
}
}   // namespace f4m_1400fcf10

// @f4 0x1400fcf20
namespace f4m_1400fcf20 {
// src: reasoned name

extern unsigned char DAT_1458d08f0[];

void* FUN_1400fcf20()
{
    return DAT_1458d08f0;
}
}   // namespace f4m_1400fcf20

// @f4 0x1400fcf30
namespace f4m_1400fcf30 {
// src: reasoned name

extern unsigned char DAT_1458d0908[];

void* FUN_1400fcf30()
{
    return DAT_1458d0908;
}
}   // namespace f4m_1400fcf30

// @f4 0x1400fcf40
namespace f4m_1400fcf40 {
struct GridObject
{
    uint8_t unk00[0x44];
    uint8_t kind;  // 44
};

struct ObjectGrid;

extern void* DAT_1458cf080;
extern uint32_t DAT_1436d9b50;

void FUN_1403b5b00(GridObject* object, bool force);
GridObject** FUN_1401d2d00(ObjectGrid* grid, uint32_t x, uint32_t y);
GridObject* FUN_1404968a0(void* owner);

struct GridObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    GridObject** begin() { return size == 0 ? 0 : static_cast<GridObject**>(data); }
    GridObject** end()
    {
        GridObject** last = 0;
        if (size)
            last = static_cast<GridObject**>(data) + size;
        return last;
    }
};

extern GridObjectArray DAT_1458d08f0;

inline void RefreshObject(GridObject* object)
{
    if (object && object->kind == 8)
        FUN_1403b5b00(object, false);
}

struct UpdateOwner
{
    uint8_t unk00[0x18];
    ObjectGrid* grid;          // 18
    uint8_t unk20[0x58 - 0x20];
    GridObject* override;      // 58
    uint8_t unk60[0xd8 - 0x60];
    void* root;                // D8

    void FUN_1400fcf40();
};

void UpdateOwner::FUN_1400fcf40()
{
    if (!DAT_1458cf080)
        return;

    RefreshObject(override);
    for (uint32_t x = 0; x < DAT_1436d9b50; ++x)
    {
        for (uint32_t y = 0; y < DAT_1436d9b50; ++y)
            RefreshObject(*FUN_1401d2d00(grid, x, y));
    }
    if (root)
        RefreshObject(FUN_1404968a0(root));
    for (GridObject* object : DAT_1458d08f0)
        FUN_1403b5b00(object, false);
}
}   // namespace f4m_1400fcf40
