// src/f4staging/f4blk_140180000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x14018a600
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14018a600 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSTempEffect;

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: Gamebryo (NiObjectNET: SetName)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    void FUN_141b97810(const BSFixedString& arName) throw();   // NiObjectNET::SetName
};

// src: Gamebryo (NiNode, 0x140 bytes)
class NiNode : public NiObjectNET
{
public:
    explicit NiNode(unsigned int auiChildren) throw();

    char cNodeData[0x140 - 0x08];
};

extern const BSFixedString DAT_1458d4e78;   // the skinned decal node's name
extern const BSFixedString DAT_1458d4e80;   // the decal node's name

// src: PC_PDB_2019 (BGSDecalNode, 384 bytes)
class BGSDecalNode : public NiNode
{
public:
    BGSDecalNode();

    BSTArray<NiPointer<BSTempEffect> > DecalA;          // 0x140
    BSTArray<unsigned int> DecalCreationFrameA;         // 0x158
    bool bSkinnedNode;                                  // 0x170
    char cPad171[0x180 - 0x171];
};

// A node holding decals, named for the kind of decals it holds (the skinned flag is read as it stands).
// src: PC_PDB_2019 0x14018a600
BGSDecalNode::BGSDecalNode() : NiNode(0)
{
    if (bSkinnedNode)
        FUN_141b97810(DAT_1458d4e78);
    else
        FUN_141b97810(DAT_1458d4e80);
}
}   // namespace f4m_14018a600
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
