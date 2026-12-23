// src/f4staging/f4blk_140bf0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140bf5d80
namespace f4m_140bf5d80 {
namespace Workshop
{
	class WorkshopMenuNode;
	WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& auiIndex);
}

extern unsigned short DAT_1458df5dc;

class GetCurrentPositionFunctor;
class EaseOutInterpolator;

template <class T, class Interp, class Functor> class BSTInterpolator
{
public:
	T Start;
	T End;
	T Current;
	T Elapsed;
	T Duration;
	T Delay;
};

class WorkshopMenu
{
public:
	void ConvertToPlacedRowColumn(unsigned short auiRow, unsigned short auiCurrentColum, unsigned short& auiPlacedRow, unsigned short& auiPlacedColumn);

	char unk000[0x308];   // GameMenuBase and event sink bases, Item3DPositions .. spLoadTaskA
	BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> UpDownGlassAnimationInterpolator;     // 308
	BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> LeftRightGlassAnimationInterpolator[4];  // 320
};

// src: PC_PDB_2019 0x140bf5d80
void WorkshopMenu::ConvertToPlacedRowColumn(unsigned short auiRow, unsigned short auiCurrentColum, unsigned short& auiPlacedRow, unsigned short& auiPlacedColumn)
{
	auiPlacedRow = (fabsf(UpDownGlassAnimationInterpolator.Current - 1.0f) <= 0.01f ? 2 : 1) - DAT_1458df5dc + auiRow;
	unsigned int uiIndex = 0;
	Workshop::GetSelectedWorkshopMenuNode(auiRow, uiIndex);
	unsigned short uiColumns = (auiRow == DAT_1458df5dc && LeftRightGlassAnimationInterpolator[auiPlacedRow].Duration != 0.0f && fabsf(LeftRightGlassAnimationInterpolator[auiPlacedRow].Current) > 0.01f) ? 6 : 5;
	auiPlacedColumn = uiColumns - uiIndex + auiCurrentColum;
}
}   // namespace f4m_140bf5d80
