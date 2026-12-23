// Workshop_WorkshopMenuNode.h: Workshop::WorkshopMenuNode (shared/misc/workshop.h, class, 0x50)
// Prep wave, 9 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred.
// Methods: the ones the PDB links to a 1.10.163 address, declared out of line (the template VisitSelectedChildren is left
// out). Clear is not bound in the symbol map yet: flag the claim if you need it. The engine deletes a node through its
// scalar deleting destructor at 0x14023e170, which this header does not declare.
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"

class BGSConstructibleObject;
class BGSKeyword;
class BGSListForm;
class TESForm;

namespace Workshop
{
    class WorkshopMenuNode
    {
    public:
        WorkshopMenuNode();   // 0x1402367f0
        ~WorkshopMenuNode();   // 0x14023abc0
        void Clear();   // 0x1401f8940
        void AddFormList(BGSListForm& arList, unsigned short auiRow);   // 0x1401f8970
        void RenumberWorkshopNodes(unsigned short auiRow);   // 0x1401f89e0
        bool CheckForValidChildren(BGSListForm* apList);   // 0x1401f8a70
        bool FindAndSetSelectedNode(unsigned short auiRow, unsigned int auiCRC, unsigned short& auiOUTRow);   // 0x1401f8b50
        bool FindLocation(unsigned int aUniqueID, unsigned short& aOUTRow, unsigned short& aOUTColumn);   // 0x1401f8c20

        BGSKeyword* pFilterKeyword;   // 0x0
        WorkshopMenuNode* pParent;   // 0x8
        BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;   // 0x10
        BGSConstructibleObject* pRecipe;   // 0x28
        BGSConstructibleObject* pSourceFormListRecipe;   // 0x30
        TESForm* pForm;   // 0x38
        unsigned int uiUniqueID;   // 0x40
        unsigned short uiRow;   // 0x44
        unsigned short uiColumn;   // 0x46
        bool bSelected;   // 0x48
    };
}
