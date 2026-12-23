// src/f4staging/f4blk_1400f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdlib.h>

// @f4 0x1400f52e0
namespace f4m_1400f52e0 {
struct Bounds
{
	char pad00[0x48];
	int i48;
	int i4c;
	int i50;
	int i54;
	char pad58[0x20];
	int i78;
	int i7c;
};

void FUN_1400f52e0(Bounds* apThis)
{
	apThis->i48 = 0x7fffffff;
	apThis->i4c = 0x7fffffff;
	apThis->i50 = 0x7fffffff;
	apThis->i54 = 0x7fffffff;
	apThis->i78 = 0x7fffffff;
	apThis->i7c = 0x7fffffff;
}
}   // namespace f4m_1400f52e0

// @f4 0x1400f5320
namespace f4m_1400f5320 {
struct Object1400f5320 {
    char pad00[0x48];
    int32_t x;         // 48
    int32_t y;         // 4c
    char pad50[8];
    void* cached;      // 58
    void* FUN_1400f5320();
};

void* FUN_1400f89c0(Object1400f5320* self, int32_t x, int32_t y);

void* Object1400f5320::FUN_1400f5320()
{
    void* c = cached;
    if (c)
        return c;
    if (x != 0x7fffffff && y != 0x7fffffff)
        return FUN_1400f89c0(this, x, y);
    return 0;
}
}   // namespace f4m_1400f5320

// @f4 0x1400f5350
namespace f4m_1400f5350 {
struct Part;
int FUN_1404968a0(Part* part);

// An object with an optional part at +0xd8.  src: reasoned name
struct Owner {
    char unknown000[0xd8];
    Part* part;

    int FUN_1400f5350();
};

// Hands the part on when there is one.
int Owner::FUN_1400f5350()
{
    if (part)
        return FUN_1404968a0(part);
    return 0;
}
}   // namespace f4m_1400f5350

// @f4 0x1400f53f0
namespace f4m_1400f53f0 {
// Releases the two global managers (DAT_1458d0ab0 via FUN_1407dd080, DAT_1458d0ab8 via FUN_1407d1250) inside the
// thread's memory context 0x22, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct FirstManager1400f53f0;
struct SecondManager1400f53f0;
extern FirstManager1400f53f0* DAT_1458d0ab0;
extern SecondManager1400f53f0* DAT_1458d0ab8;
void FUN_1407dd080(FirstManager1400f53f0* manager) throw();
void FUN_1407d1250(SecondManager1400f53f0* manager) throw();

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope1400f53f0
{
    MemoryContextScope1400f53f0(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope1400f53f0() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void ReleaseManagers1400f53f0()
{
    MemoryContextScope1400f53f0 scope(0x22);
    if (DAT_1458d0ab0) {
        FUN_1407dd080(DAT_1458d0ab0);
        DAT_1458d0ab0 = 0;
    }
    if (DAT_1458d0ab8) {
        FUN_1407d1250(DAT_1458d0ab8);
        DAT_1458d0ab8 = 0;
    }
}
}   // namespace f4m_1400f53f0

// @f4 0x1400f5470
namespace f4m_1400f5470 {
struct CellManager;
struct WorldSpace;
struct CellLandscape;

struct HeightRange
{
    float minimum;
    float maximum;
};

struct Cell
{
    uint16_t& Flags()
    {
        return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x40);
    }

    uint8_t& LoadState()
    {
        return reinterpret_cast<uint8_t*>(this)[0x44];
    }

    void UpdateChanges(uint32_t changes, bool enabled)
    {
        typedef void (*SetChanges)(Cell*, uint32_t, bool);
        SetChanges** table = reinterpret_cast<SetChanges**>(this);
        (*table)[0x208 / sizeof(SetChanges)](this, changes, enabled);
    }
};

Cell* FUN_140492560(WorldSpace* world, int16_t x, int16_t y);
void FUN_1403b99d0(Cell* cell, bool load);
CellLandscape* FUN_1403b1530(Cell* cell);
bool FUN_1403a08f0(CellLandscape* landscape, bool load, bool refresh);
HeightRange* FUN_1403a3b70(CellLandscape* landscape, HeightRange* range);
float FUN_1403b4d40(Cell* cell);
void FUN_140100520(CellManager* manager, Cell* cell);
void FUN_1401007a0(CellManager* manager, Cell* cell);

bool FUN_1400f5470(CellManager* manager, int16_t x, int16_t y, WorldSpace* world, uint32_t changes)
{
    if (world)
    {
        Cell* cell = FUN_140492560(world, x, y);
        if (!cell)
            return false;
        const uint8_t state = cell->LoadState();
        if (state == 4 || state == 8)
            return false;

        if (changes)
            cell->UpdateChanges(changes, true);

        bool loaded = true;
        FUN_1403b99d0(cell, loaded);
        if (!FUN_1403a08f0(FUN_1403b1530(cell), loaded, loaded))
            loaded = false;

        HeightRange range;
        FUN_1403a3b70(FUN_1403b1530(cell), &range);
        if (!(range.minimum >= FUN_1403b4d40(cell)))
        {
            cell->Flags() |= 2;
        }
        else
        {
            cell->Flags() &= static_cast<uint16_t>(~2);
        }

        if (cell->Flags() & 1)
            FUN_140100520(manager, cell);
        else
            FUN_1401007a0(manager, cell);
        cell->LoadState() = 4;
        return loaded;
    }
    return false;
}
}   // namespace f4m_1400f5470

// @f4 0x1400f5580
namespace f4m_1400f5580 {
extern "C" {
bool FUN_1403bd6a0(void* entry);
void FUN_1403b99d0(void* entry, bool enabled);
void FUN_140100520(void* owner, void* entry);
void FUN_1401007a0(void* owner, void* entry);
}

// src: reasoned name
bool TrySetEntryStateFour(void* owner, uint8_t* entry)
{
    if (!entry || (static_cast<uint8_t>(entry[0x44] - 4) & 0xFB) == 0 ||
        !FUN_1403bd6a0(entry))
    {
        return false;
    }

    FUN_1403b99d0(entry, true);
    if (entry[0x40] & 1)
    {
        FUN_140100520(owner, entry);
        entry[0x44] = 4;
        return true;
    }

    FUN_1401007a0(owner, entry);
    entry[0x44] = 4;
    return true;
}
}   // namespace f4m_1400f5580

// @f4 0x1400f5600
namespace f4m_1400f5600 {
// src: PC_PDB_2019 0x1400f5600

class TESDataHandler;
class TESForm;
class TESWorldSpace;
class TESObjectCELL;
class NiNode;

extern TESDataHandler* DAT_1458cf080;
extern __declspec(thread) bool DAT_146a8c6f9;
extern const float DAT_142c48d60;
extern const float DAT_142c4b1a0;
extern const float DAT_142c86928;
extern float DAT_146721bac;
extern unsigned long long DAT_146721c04;
extern unsigned long long DAT_146721c0c;
extern float DAT_146721c14;

TESForm* FUN_140112760(void* handler, unsigned char index, unsigned int type);
void FUN_1400f7a90(void* self, TESForm* form, bool full);
void FUN_1400ff970(void* self, bool full);
TESObjectCELL* FUN_1404968a0(TESWorldSpace* self);
void FUN_1403b1af0(TESObjectCELL* self, NiNode* node);
void FUN_1403b99d0(TESObjectCELL* self, bool full);

class TES
{
public:
    void InitGridCells(const NiPoint3& arPos, bool abFullreload);

    unsigned char pad00[0x20];
    NiNode* pObjRoot;                 // 0x20
    unsigned char pad28[0x20];
    volatile int iCurrentGridX;                // 0x48
    volatile int iCurrentGridY;                // 0x4c
    int iCurrentQueuedX;              // 0x50
    int iCurrentQueuedY;              // 0x54
    TESObjectCELL* pInteriorCell;     // 0x58
    unsigned char pad60[0x78];
    TESWorldSpace* pWorldSpace;       // 0xd8
};

void TES::InitGridCells(const NiPoint3& arPos, bool abFullreload)
{
    if (!DAT_1458cf080)
        return;
    if (pInteriorCell)
        return;
    if (DAT_146a8c6f9)
        return;

    if (!pWorldSpace)
    {
        TESForm* form = FUN_140112760(DAT_1458cf080, 0x4a, 0);
        FUN_1400f7a90(this, form, true);
    }

    int gridY;
    TESWorldSpace* ws = pWorldSpace;
    if (ws && ((unsigned char*)ws)[0x88] & 0x40)
    {
        iCurrentGridX = *(short*)((char*)ws + 0x8e);
        gridY = *(short*)((char*)ws + 0x90);
    }
    else
    {
        const float one = DAT_142c48d60;
        const float zero = 0.0f;
        float fx = arPos.x;
        float integral = (float)(int)fx;
        float frac = fx - integral;
        if (frac >= zero)
            goto keepX;
        integral -= one;
    keepX:
        iCurrentGridX = (int)integral >> 12;

        float fy = arPos.y;
        float integralY = (float)(int)fy;
        float fracY = fy - integralY;
        if (fracY >= zero)
            goto keepY;
        integralY -= one;
    keepY:
        gridY = (int)integralY >> 12;
    }

    iCurrentGridY = gridY;
    int queuedX = iCurrentGridX;
    int queuedY = iCurrentGridY;
    iCurrentQueuedX = queuedX;
    iCurrentQueuedY = queuedY;

    float coords[2];
    coords[0] = ((float)queuedX + DAT_142c4b1a0) * DAT_142c86928;
    coords[1] = ((float)queuedY + DAT_142c4b1a0) * DAT_142c86928;
    unsigned long long both = *(unsigned long long*)coords;
    DAT_146721c0c = both;
    DAT_146721c04 = both;
    DAT_146721c14 = DAT_146721bac;

    FUN_1400ff970(this, abFullreload);

    if (pWorldSpace)
    {
        TESObjectCELL* sky = FUN_1404968a0(pWorldSpace);
        if (sky)
        {
            if (((unsigned char*)sky)[0x44] != 8)
            {
                FUN_1403b1af0(sky, pObjRoot);
                FUN_1403b99d0(sky, false);
            }
        }
    }
}
}   // namespace f4m_1400f5600

// @f4 0x1400f57c0
namespace f4m_1400f57c0 {
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class GridCellArray;
class TESObjectCELL
{
  public:
    void GetDataXandY(int&, int&) const;
    bool IsRefListLocked();
};
class LoadedAreaBound
{
  public:
    void Clear();
    void Update(TESObjectCELL*, GridCellArray*);
};
class TESDataHandler
{
  public:
    void UnloadCell(TESObjectCELL*);
};
class TESWorldSpace;
class ExteriorCellLoader
{
  public:
    void QueueCellLoad(TESWorldSpace*, short, short, bool);
    unsigned QueuedCellCount() const;
};
class TESWorldSpace
{
  public:
    char worldData[0x88];
    unsigned char cFlags;
};
class BGSSaveLoadGame
{
  public:
    char saveData[0x360];
    unsigned int iGlobalFlags;
    bool IsLoading() const { return (iGlobalFlags >> 1) & 1; }
};
class PlayerCharacter
{
  public:
    char playerData[0xe00];
    bool bStaminaTutorialShown : 1, bGoToJailQueued : 1, bDoorAutosaveQueued : 1, bSprintToggled : 1,
        bUseHighSpeedLoading : 1;
};
class TES
{
  public:
    void *streamOpenedSink, *positionPlayerSink;
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    char cellData[0xca - 0x68];
    bool bAllowUnusedPurge;
    float fCell_delta_x, fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    char loadedAreaData[0x130 - 0xe0];
    LoadedAreaBound* spLoadedAreaBound;
    TESObjectCELL* GetGridCellCell(int, int);

  protected:
    void HideUnneededLandPasses();

  public:
    void HandleQueuedLoadedAreaShift();
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abAllowQueue,
                               TESObjectCELL* apNextCurrentGridCell);
    void QueueLoadedAreaShift(const NiPoint3& arPos, bool abAllowQueue);
};
extern TESDataHandler* DAT_1458cf080;
extern BGSSaveLoadGame* DAT_145a73360;
extern PlayerCharacter* DAT_145aa4388;
extern ExteriorCellLoader* DAT_1459d66b0;
extern bool DAT_1458d08b2, DAT_146721c18, DAT_1436d4e10, DAT_1436e92e0, DAT_1436d4858, DAT_1458d08b3,
    DAT_1458d08b1;
extern unsigned DAT_1436d4870, DAT_1436d9b50;
extern NiPoint3 DAT_1458d0920;
extern const float DAT_142c86928, DAT_142c56180, DAT_142c48d60;
extern int FUN_1403c2110(TESObjectCELL const* self);

namespace BSTextureDB
{
void PurgeUnusedTextures(bool abFullFlush);
}
inline void TES::QueueLoadedAreaShift(const NiPoint3& arPos, bool abAllowQueue)
{
    DAT_1458d08b1 = true;
    DAT_1458d0920.x = arPos.x;
    DAT_1458d0920.y = arPos.y;
    DAT_1458d0920.z = arPos.z;
    if (!abAllowQueue)
        HandleQueuedLoadedAreaShift();
}
static inline int FloorCoordinate(float position)
{
    float truncated = static_cast<float>(static_cast<int>(position));
    truncated = position - truncated >= 0.0f ? truncated : truncated - DAT_142c48d60;
    return static_cast<int>(truncated);
}
// src: PC_PDB_2019 0x1400f57c0
void TES::UpdateCurrentGridCell(const NiPoint3& arPos, bool abAllowQueue,
                                TESObjectCELL* apNextCurrentGridCell)
{
    if (!DAT_1458cf080)
        return;
    if (DAT_1458d08b2 && !DAT_146721c18 && !pInteriorCell)
    {
        DAT_1458d08b2 = false;
        HideUnneededLandPasses();
    }
    if (DAT_145a73360->IsLoading())
        spLoadedAreaBound->Clear();
    TESObjectCELL* current = pInteriorCell;
    if (!current)
        current = iCurrentGridX != 0x7fffffff && iCurrentGridY != 0x7fffffff
                      ? GetGridCellCell(iCurrentGridX, iCurrentGridY)
                      : 0;
    spLoadedAreaBound->Update(current, pGridCellA);
    if (iCurrentGridX == 0x7fffffff || iCurrentGridY == 0x7fffffff)
    {
        QueueLoadedAreaShift(arPos, abAllowQueue);
        return;
    }
    if (pWorldSpace && (pWorldSpace->cFlags & 64))
        return;
    int inextCellX = FloorCoordinate(arPos.x);
    int inextCellY = FloorCoordinate(arPos.y);
    float cellSize = DAT_142c86928;
    fCell_delta_x = cellSize - abs(inextCellX - iCurrentGridX * 4096 - 2048);
    fCell_delta_y = cellSize - abs(inextCellY - iCurrentGridY * 4096 - 2048);
    if (fCell_delta_x > 0 && fCell_delta_y > 0 && !DAT_145a73360->IsLoading() && abAllowQueue)
    {
        bool allowed = true;
        if (DAT_1436d4e10 && !DAT_145aa4388->bUseHighSpeedLoading)
        {
            int startX = iCurrentGridX - 1, startY = iCurrentGridY - 1;
            for (int x = startX; x < startX + 3 && allowed; ++x)
                for (int y = startY; y < startY + 3 && allowed; ++y)
                    if (TESObjectCELL* cell = GetGridCellCell(x, y))
                        allowed = FUN_1403c2110(cell) == 0;
        }
        if (DAT_1436e92e0 && allowed && !pInteriorCell)
        {
            int nextX = inextCellX >> 12, nextY = inextCellY >> 12;
            if (apNextCurrentGridCell)
            {
                int x, y;
                apNextCurrentGridCell->GetDataXandY(x, y);
                nextX = x;
                if (abs(nextX - iCurrentGridX) > 1 || abs((nextY = y) - iCurrentGridY) > 1)
                {
                    nextX = iCurrentQueuedX;
                    nextY = iCurrentQueuedY;
                }
            }
            if (iCurrentQueuedX != nextX || iCurrentQueuedY != nextY)
            {
                if (DAT_1436d4858)
                {
                    unsigned purged = 0;
                    for (unsigned i = 0; i < DAT_1436d4870; ++i)
                    {
                        TESObjectCELL* cell = pInteriorBuffer[i];
                        if (cell && (!pInteriorCell || cell != pInteriorCell) && !cell->IsRefListLocked())
                        {
                            DAT_1458cf080->UnloadCell(pInteriorBuffer[i]);
                            ++purged;
                            pInteriorBuffer[i] = 0;
                        }
                    }
                    if (purged && bAllowUnusedPurge)
                        BSTextureDB::PurgeUnusedTextures(false);
                }
                short x = short(iCurrentQueuedX), y = short(iCurrentQueuedY);
                const int& queuedY = iCurrentQueuedY;
                short dx = static_cast<short>(nextX) - static_cast<short>(iCurrentQueuedX),
                      dy = static_cast<short>(nextY) - static_cast<short>(iCurrentQueuedY);
                short half = short(DAT_1436d9b50 >> 1);
                if (dx)
                {
                    x += (half + 1) * dx;
                    for (short i = -half; i <= half; ++i)
                        DAT_1459d66b0->QueueCellLoad(pWorldSpace, x, short(queuedY + i), true);
                }
                if (dy)
                {
                    y += (half + 1) * dy;
                    for (short i = -half; i <= half; ++i)
                        DAT_1459d66b0->QueueCellLoad(pWorldSpace, short(iCurrentQueuedX + i), y, true);
                }
                if (dx && dy)
                    DAT_1459d66b0->QueueCellLoad(pWorldSpace, x, y, true);
            }
            iCurrentQueuedX = nextX;
            iCurrentQueuedY = nextY;
        }
    }
    else
    {
        if (pInteriorCell || DAT_1458d08b3 || !DAT_1459d66b0->QueuedCellCount() ||
            DAT_145a73360->IsLoading() || (cellSize *= DAT_142c56180) >= fCell_delta_x ||
            cellSize >= fCell_delta_y)
            QueueLoadedAreaShift(arPos, abAllowQueue);
    }
}
}   // namespace f4m_1400f57c0
