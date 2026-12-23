// src/f4staging/f4blk_140bf0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140bf9460
namespace f4m_140bf9460 {
class TESForm;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace nsInventory3DManager
{
    class NewInventoryMenuItemLoadTask;
}

template <class T> class NiPointer;
template <class T1, class T2> struct BSTTuple;
template <class T, class Allocator> class BSTArray;

typedef BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator> LoadTaskArray;

namespace Workshop
{
    class WorkshopMenuNode;

    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiSelectedIndex);
    bool GetAvailableCount(unsigned int& aruiTotal, unsigned int auiRow, unsigned int auiColumn);
}

struct GlassAnimationInterpolator
{
    char Interpolate;
    char GetCurr;
    float Start;
    float Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;
};

extern float DAT_142c48d60;
extern unsigned short DAT_1458df5dc;

struct lambda_433b68d9b9a2d8f3d384ee7d2f831cca;

class WorkshopMenu
{
    friend struct lambda_433b68d9b9a2d8f3d384ee7d2f831cca;

public:
    char pad000[0x308];
    GlassAnimationInterpolator UpDownGlassAnimationInterpolator;

protected:
    void AddLoadTask(LoadTaskArray& arLoadTaskA, TESForm* apForm, unsigned short auiRow, unsigned int auiPos,
                     unsigned int auiAvailableCount, unsigned int auiUnadjustedColumn, unsigned int auiUniqueIndex);
};

struct lambda_433b68d9b9a2d8f3d384ee7d2f831cca
{
    WorkshopMenu* pThis;
    bool& bFlag;
    LoadTaskArray& arLoadTaskA;

    BSContainer::ForEachResult operator()(TESForm* apForm, unsigned short auiRow, unsigned short auiColumn,
                                          unsigned int auiUniqueIndex, unsigned int) const;
};

// src: PC_PDB_2019 0x140bf9460
BSContainer::ForEachResult lambda_433b68d9b9a2d8f3d384ee7d2f831cca::operator()(
    TESForm* apForm, unsigned short auiRow, unsigned short auiColumn, unsigned int auiUniqueIndex, unsigned int) const
{
    unsigned int uiselectedIndexOffset = 0;
    Workshop::GetSelectedWorkshopMenuNode(auiRow, uiselectedIndexOffset);
    unsigned int uitotal = 0;

    const GlassAnimationInterpolator& rGlass = pThis->UpDownGlassAnimationInterpolator;
    unsigned int uiRowOffset = (rGlass.fStartTime != 0.0f && rGlass.Finish != DAT_142c48d60) ? 1 : 2;
    unsigned short usRow = static_cast<unsigned short>(uiRowOffset - DAT_1458df5dc + auiRow);
    unsigned int uiPos = auiColumn - uiselectedIndexOffset + ((auiRow == DAT_1458df5dc) ? (bFlag ? 5 : 6) : 5);
    pThis->AddLoadTask(arLoadTaskA, apForm, usRow, uiPos,
                       !Workshop::GetAvailableCount(uitotal, auiRow, auiColumn) ? 1 : uitotal, auiColumn, auiUniqueIndex);
    return BSContainer::kContinue;
}
}   // namespace f4m_140bf9460

// @f4 0x140bf9720
namespace f4m_140bf9720 {
class BaseLoadedInventoryModel;
void FUN_141289d20(BaseLoadedInventoryModel* apModel) throw(); // BaseLoadedInventoryModel::~BaseLoadedInventoryModel
// Workshop::GetSelectedWorkshopMenuNode: the selected node of a menu row, and its index in the row.
void* FUN_1401f8cd0(uint32_t auiRow, uint32_t* apIndex) throw();

extern uint16_t DAT_1458df5dc; // the workshop menu row currently selected

// An entry shown in the workshop menu (a loaded inventory model entry).
class BaseLoadedInventoryModel {
public:
    ~BaseLoadedInventoryModel() { FUN_141289d20(this); }

    uint8_t unk00[0x44];
    uint32_t uiFormID; // 44
    uint16_t uiColumn; // 48
    uint16_t unk4A;
    uint16_t uiRow;    // 4C
};

class TESForm {
public:
    uint8_t unk00[0x40];
    uint32_t uiID; // 40
};

// Scroll state of one menu row.
struct WorkshopMenuRow {
    float fScrollSpeed; // 00
    uint32_t unk04;
    float fScrollTarget; // 08
    uint8_t unk0C[0x18 - 0x0C];
};

class WorkshopMenu {
public:
    uint8_t unk000[0x310];
    float fRowScale;            // 310
    uint8_t unk314[0x328 - 0x314];
    WorkshopMenuRow kRows[8];   // 328
};

// The captures of the lambda in WorkshopMenu.cpp that tests whether an entry is the one at a row's selection.
class WorkshopMenuEntryTest {
public:
    bool FUN_140bf9720(BaseLoadedInventoryModel aDisplayItem, uint16_t auiRow) const;

    WorkshopMenu* pMenu;          // this of the enclosing function
    const uint16_t* puiFirstEntry; // captured by reference
    TESForm* const* ppForm;       // captured by reference
};

// src: PC_PDB_2019 0x140bf9720
// True when the entry sits at the selected position of the given row and holds the captured form.
bool WorkshopMenuEntryTest::FUN_140bf9720(BaseLoadedInventoryModel aDisplayItem, uint16_t auiRow) const
{
    WorkshopMenu* pWorkshopMenu = pMenu;
    uint16_t uiFirstEntry = *puiFirstEntry;
    // The menu's first visible row: one, or two at full scale.
    uint16_t uiFirstRow = fabsf(pWorkshopMenu->fRowScale - 1.0f) <= 0.01f ? 2 : 1;
    uint16_t uiMenuRow = uiFirstRow - DAT_1458df5dc + auiRow;
    uint32_t uiSelectedIndex = 0;
    FUN_1401f8cd0(auiRow, &uiSelectedIndex);
    uint16_t uiCenter = auiRow == DAT_1458df5dc && pWorkshopMenu->kRows[uiMenuRow].fScrollTarget != 0.0f
                                && fabsf(pWorkshopMenu->kRows[uiMenuRow].fScrollSpeed) > 0.01f
                            ? 6
                            : 5;
    return aDisplayItem.uiRow == uiMenuRow
        && aDisplayItem.uiColumn == (uint16_t)(uiCenter - uiSelectedIndex + uiFirstEntry)
        && aDisplayItem.uiFormID == (*ppForm)->uiID;
}
}   // namespace f4m_140bf9720
