#include "f4_common.h"
#include "Setting.h"
#include "TESObjectREFR.h"

namespace BSScript
{
class IVirtualMachine;

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};
}

class DoorTeleportData
{
public:
    TESObjectCELL* GetTeleportCell();
};

class TESObjectCELL
{
public:
    bool HasLoadedCombinedObjects() const;
    void QueueCombinedObjectArt();
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    void* vtbl;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t cellFlags; // 0x40, bit 0 = interior
};

class GridCellArray;

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool ignoreBuffered);

    void* vtbl;
    uint64_t unk08;
    uint64_t unk10;
    GridCellArray* pGridCells; // 0x18
};

class ModelLoader
{
public:
    bool IsFileQueuedForCell(TESObjectCELL* cell, bool highPriorityOnly);
};

namespace GameScript
{
void LogFormError(const TESForm* form, const char* message, BSScript::IVirtualMachine* vm, unsigned int stackID,
                  BSScript::ErrorLogger::Severity severity);
}

// TESObjectREFR::GetTeleport; the shared header does not declare it yet.
DoorTeleportData* FUN_14047fc20(const TESObjectREFR* refr);

// What GridCellArray::ForEachCell is handed here: the two locals its callback updates.
struct LoadedCellCounter
{
    bool* allLoaded;     // cleared when a grid cell is not loaded yet
    unsigned int* count; // raised for every grid cell that is fully loaded
};

void FUN_14141cfe0(GridCellArray* cells, LoadedCellCounter& functor);

// The object behind DAT_145fff088. Only the three members read here are known; they are added up as the amount of
// loading work still outstanding.
struct LoadingWork
{
    uint8_t pad0000[0x135c];
    uint32_t unk135c;
    uint8_t pad1360[0x88];
    uint32_t (*unk13e8)();
    uint8_t pad13f0[0x40];
    uint32_t unk1430;
};

extern TES* DAT_145aa4288;
extern ModelLoader* DAT_1458cee90;
// The game reads this pointer again before every use, so it is declared volatile.
extern LoadingWork* volatile DAT_145fff088;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

__forceinline uint32_t GetOutstandingLoadingWork()
{
    uint32_t first = DAT_145fff088->unk1430;
    uint32_t second = DAT_145fff088->unk135c;
    uint32_t (*query)() = DAT_145fff088->unk13e8;
    uint32_t third = query ? query() : 0;
    return third + second + first;
}

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x141409120
bool mem_ObjectReference_IsTeleportAreaLoaded(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                              TESObjectREFR* apSelf)
{
    bool bretval = false;
    DoorTeleportData* teleport = FUN_14047fc20(apSelf);
    if (teleport)
    {
        TESObjectCELL* cell = teleport->GetTeleportCell();
        if (cell)
        {
            TES* tes = DAT_145aa4288;
            if (cell->IsInterior())
            {
                if (tes->IsCellLoaded(cell, false) && !DAT_1458cee90->IsFileQueuedForCell(cell, true))
                {
                    if (cell->HasLoadedCombinedObjects())
                    {
                        bretval = GetOutstandingLoadingWork() == 0;
                    }
                    else
                    {
                        cell->QueueCombinedObjectArt();
                    }
                }
            }
            else
            {
                // An exterior door: every cell of the loaded grid has to be in.
                bretval = true;
                unsigned int uicount = 0;
                // Q14: the grid is read between the two captures, the order the game stores them in.
                LoadedCellCounter functor;
                functor.allLoaded = &bretval;
                GridCellArray* cells = DAT_145aa4288->pGridCells;
                functor.count = &uicount;
                FUN_14141cfe0(cells, functor);
                bretval = bretval && uicount == uGridsToLoad.uValue.u * uGridsToLoad.uValue.u &&
                          GetOutstandingLoadingWork() == 0;
            }
        }
    }
    else
    {
        LogFormError(apSelf, "is not a teleport door", apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
    return bretval;
}
}
}
