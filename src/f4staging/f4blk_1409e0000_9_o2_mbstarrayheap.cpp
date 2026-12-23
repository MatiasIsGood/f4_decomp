// src/f4staging/f4blk_1409e0000_9_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"

// @f4 0x1409e9410
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1409e9410 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSKeyword;   // src: PC_PDB_2019 BGSKeyword
namespace BGSMod { namespace Attachment { class Mod; } }   // src: PC_PDB_2019 BGSMod::Attachment::Mod

namespace BuildABot {

// src: PC_PDB_2019 BuildABot::ModTreeNode (PDB class layout, 80 bytes)
class ModTreeNode {
public:
    BSFixedString Name;                                                         // 0x00
    BSTArray<ModTreeNode*, BSTArrayHeapAllocator> ChildrenA;                    // 0x08
    BSTArray<const BGSMod::Attachment::Mod*, BSTArrayHeapAllocator> AvailableModA;   // 0x20
    ModTreeNode* pParent;                                                       // 0x38
    const BGSKeyword* pKeyword;                                                 // 0x40
    unsigned int SelectedModIdx;                                                // 0x48
    unsigned char ucIndex;                                                      // 0x4c
};

// Depth-first search of the mod tree for the node with this keyword (and index, 0xFF = any index).
// src: PC_PDB_2019 0x1409e9410
ModTreeNode* FindModTreeNode(ModTreeNode& arNode, const BGSKeyword* apKeyword, unsigned char ucIdx)
{
    ModTreeNode* pResult = nullptr;   // src: reasoned (the node found below this one)
    if ((arNode.ucIndex == ucIdx || ucIdx == 0xFF) && arNode.pKeyword == apKeyword) {
        return &arNode;
    }
    for (uint32_t i = 0; i < arNode.ChildrenA.size && !pResult; ++i) {   // src: reasoned (child index)
        if (static_cast<ModTreeNode**>(arNode.ChildrenA.QBuffer())[i]) {   // Q14: the child is read through the buffer twice, as the game reloads it
            pResult = FindModTreeNode(*static_cast<ModTreeNode**>(arNode.ChildrenA.QBuffer())[i], apKeyword, ucIdx);
        }
    }
    return pResult;
}

}
}   // namespace f4m_1409e9410
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
