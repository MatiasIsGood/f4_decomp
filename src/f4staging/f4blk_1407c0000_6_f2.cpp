// src/f4staging/f4blk_1407c0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1407c6070
namespace f4m_1407c6070 {
class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;

namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }
namespace BSResource
{
    template<class Traits> class EntryDB;
    template<class Traits, class Database> struct EntryDBTraits { struct CArgs; };
    template<class Resource, class Args> struct Entry;
    template<class EntryType, class Database> class RHandleType { EntryType* entry; };
    template<class Resource, class Traits> struct TerrainHandleTypes
    {
        typedef EntryDB<Traits> Database;
        typedef typename EntryDBTraits<Traits, Database>::CArgs Args;
        typedef RHandleType<Entry<Resource*, Args>, Database> Handle;
    };
}

extern float DAT_145a54574;

class BGSTerrainNode
{
public:
    BGSTerrainManager* pManager;
    BSResource::TerrainHandleTypes<BGSTerrainChunk,BGSBtrDB::DBTraits>::Handle ChunkHandle;
    BSResource::TerrainHandleTypes<BGSDistantObjectBlock,BGSBtoDB::DBTraits>::Handle BlockHandle;
    BSResource::TerrainHandleTypes<BGSDistantTreeBlock,BGSBttDB::DBTraits>::Handle TreeHandle;
    BSResource::TerrainHandleTypes<BGSTerrainChunk,BGSBtrDB::DBTraits>::Handle MapChunkHandle;
    BSResource::TerrainHandleTypes<BGSDistantObjectBlock,BGSBtoDB::DBTraits>::Handle MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned uiNodeState, uiNodeNumber;
    short sBaseCellX, sBaseCellY;
    float fFade;
    bool GetPointIsInNode(const NiPoint3& aPoint);
};

// src: PC_PDB_2019 0x1407c6070
bool BGSTerrainNode::GetPointIsInNode(const NiPoint3& aPoint)
{
    const unsigned cells = (uiNodeState >> 21) & 0x3fcu;
    const float cellSize = DAT_145a54574;
    const float halfSize = (cellSize * 0.5f) * cells;
    const float centerOffset = cells * cellSize * 0.5f;
    const NiPoint3 center = {sBaseCellX * cellSize + centerOffset, sBaseCellY * cellSize + centerOffset, 0.0f};

    if (fabsf(aPoint.y - center.y) > halfSize)
        return false;
    if (fabsf(aPoint.x - center.x) > halfSize)
        return false;
    return true;
}
}   // namespace f4m_1407c6070
