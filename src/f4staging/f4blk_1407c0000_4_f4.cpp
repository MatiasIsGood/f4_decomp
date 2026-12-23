// src/f4staging/f4blk_1407c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1407c4e50
namespace f4m_1407c4e50 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

class BGSTerrainNode;
// The distant terrain's node tree.  src: PC_PDB_2019 (class name, field names)
class BGSTerrainManager {
public:
    bool bMapMode;
    class TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    // The fields from iRootLevel to bStaticDataLoaded.  src: reasoned
    char iRootLevel[0x44];
    PointerArray<BGSTerrainNode*> UpdateNodes;
    // The fields from uiNextUpdateNode to pChildNodeBufferEnd.  src: reasoned
    char uiNextUpdateNode[0x50];
    unsigned int uiNodeCount;
};

// One node of the distant terrain tree.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSTerrainNode {
public:
    // src: PC_PDB_2019 (bound name)
    BGSTerrainNode(BGSTerrainManager* apManager, BGSTerrainNode* apParent, short asBaseCellX, short asBaseCellY, unsigned int aiLevel);
    // The flag of a level of detail.  src: reasoned
    static __forceinline uint32_t GetLODFlag(unsigned int aiLevel)
    {
        switch (aiLevel) {
        case 4: return 0x800000;
        case 8: return 0x1000000;
        case 0x10: return 0x2000000;
        case 0x20: return 0x4000000;
        case 0x40: return 0x8000000;
        case 0x80: return 0x10000000;
        case 0x100: return 0x20000000;
        case 0x200: return 0x40000000;
        default: return 0;
        }
    }
    BGSTerrainManager* pManager;
    // Resource handles (BSResource::RHandleType) of the node's chunk, objects and trees.  src: PC_PDB_2019 (field names)
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    // The fade value, 1 when built.  src: PC_PDB_2019 (field name); type src: reasoned (a float with a constructor)
    struct Fade { Fade() : f(1.0f) {} float f; } fFade;
private:
    // src: PC_PDB_2019 (bound name)
    void CreateChildren(unsigned int aiLevel);
};

BGSTerrainNode::BGSTerrainNode(BGSTerrainManager* apManager, BGSTerrainNode* apParent, short asBaseCellX, short asBaseCellY,
                               unsigned int aiLevel)
    : pManager(apManager), ChunkHandle(0), BlockHandle(0), TreeHandle(0), MapChunkHandle(0), MapBlockHandle(0), uiNodeState(0)
{
    MemoryContextScope context(0x51);
    uint32_t uiNextID = pManager->uiNodeCount;
    pManager->uiNodeCount = uiNextID + 1;
    uiNodeNumber = uiNextID;
    pParent = apParent;
    sBaseCellX = asBaseCellX;
    sBaseCellY = asBaseCellY;
    pChildren = 0;
    if (aiLevel <= pManager->iMaxLevel)
        uiNodeState = (uiNodeState & 0xfffff223) | 0x222;
    else
        uiNodeState = 1;
    uiNodeState |= GetLODFlag(aiLevel);
    if (aiLevel > pManager->iMinLevel)
        CreateChildren(aiLevel);
    else
        pChildren = 0;
    if (aiLevel == pManager->iMaxLevel)
        pManager->UpdateNodes.Add(this);
}
}   // namespace f4m_1407c4e50
