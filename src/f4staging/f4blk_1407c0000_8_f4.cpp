// src/f4staging/f4blk_1407c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407c8ee0
namespace f4m_1407c8ee0 {
class BGSTerrainNode
{
public:
    char pad00[0x40];
    uint32_t uiNodeState;   // 0x40
    uint32_t uiNodeNumber;  // 0x44
    short sBaseCellX;       // 0x48
    short sBaseCellY;       // 0x4a
    char pad4c[4];
};

struct BlockHandle { BlockHandle() : p(0) {} void* p; };
int FUN_1407a7490(BlockHandle& h, BGSTerrainNode* n, int level, short x, short y);

class BGSQueuedTerrainUpdate
{
public:
    BGSQueuedTerrainUpdate() : bDone(false) {}
    virtual ~BGSQueuedTerrainUpdate();
    virtual void Run();

    BGSTerrainNode* pNode;  // 0x08
    uint32_t eState;        // 0x10
    bool bDone;             // 0x14
};

class BGSQueuedObjectDowngrade : public BGSQueuedTerrainUpdate
{
public:
    BGSQueuedObjectDowngrade(BGSTerrainNode* apNode);
    virtual ~BGSQueuedObjectDowngrade();
    virtual void Run();

    BlockHandle NewBlock;   // 0x18
};

// src: PC_PDB_2019 0x1407c8ee0
BGSQueuedObjectDowngrade::BGSQueuedObjectDowngrade(BGSTerrainNode* apNode)
{
    eState = 2;
    pNode = apNode;
    FUN_1407a7490(NewBlock, apNode, (apNode->uiNodeState >> 21) & 0x3fc, apNode->sBaseCellX, apNode->sBaseCellY);
}
}   // namespace f4m_1407c8ee0
