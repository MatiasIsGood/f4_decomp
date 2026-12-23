// src/f4staging/f4blk_140590000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140597dd0
namespace f4m_140597dd0 {
// src: PC_PDB_2019 0x140597dd0
// BGSSceneActionPackage::BGSSceneActionPackage() (Shared/TESForms/Character/BGSSceneAction.cpp).

// BSTArrayHeapAllocator / BSTArrayBase constructors (not declared by the shared header yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

class TESPackage;

// BSTArray<TESPackage*, BSTArrayHeapAllocator> (reduced: the allocator part, then the size part).
struct PackageArray140597dd0
{
    PackageArray140597dd0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: PC_PDB_2019 (BGSSceneAction, layout reduced to what its constructor sets)
class BGSSceneAction
{
public:
    BGSSceneAction() : uiActorID(0xffffffff), uiStartPhase(0), uiEndPhase(0)
    {
        bFlagA = 0;
        bFlagB = 0;
        uiIndex = 0;
    }
    virtual ~BGSSceneAction();

    uint32_t uiActorID;      // 08
    uint32_t uiStartPhase;   // 0c
    uint32_t uiEndPhase;     // 10
    uint8_t bFlagA : 1;      // 14
    uint8_t bFlagB : 1;
    uint32_t uiIndex : 30;   // 18
};

// src: PC_PDB_2019 (BGSSceneActionPackage)
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    BGSSceneActionPackage();

    unsigned int iCurrentPackIndex;     // 20
    PackageArray140597dd0 PackagesA;    // 28
};

BGSSceneActionPackage::BGSSceneActionPackage() : iCurrentPackIndex(0)
{
}
}   // namespace f4m_140597dd0
