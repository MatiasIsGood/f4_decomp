// src/f4staging/f4blk_1407c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1407c6100
namespace f4m_1407c6100 {
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;

namespace BSResource {
    // A database entry: its state in the high bits of +0x0c, the loaded object at +0x20.
    // src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        enum {
            STATE_MASK = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY = 0x40000000
        };

        bool IsLoaded() const
        {
            const unsigned int uiState = uiFlags & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        uint8_t unk00[0x0c];
        volatile unsigned int uiFlags;
        uint8_t unk10[0x20 - 0x10];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
        T* Get() const { return pEntry->pData; }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (class and member names)
class BGSTerrainManager {
public:
    bool bMapMode;
    void* pWorld;
    void* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
    unsigned int iTreeLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    bool GetPointIsInNode(const NiPoint3& aPoint);
    BGSTerrainChunk* GetChunkForPoint(const NiPoint3& aPoint, bool abMapChunk);
    BGSDistantTreeBlock* GetTreeBlockForPoint(const NiPoint3& aPoint);

    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return ((uiNodeState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<BGSDistantTreeBlock> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6100
BGSTerrainChunk* BGSTerrainNode::GetChunkForPoint(const NiPoint3& aPoint, bool abMapChunk)
{
    if (GetPointIsInNode(aPoint)) {
        if (!GetStateBit(3) && ChunkHandle.IsLoaded()) {
            return ChunkHandle.Get();
        }
        if (abMapChunk && MapChunkHandle.IsLoaded()) {
            return MapChunkHandle.Get();
        }
        if (pChildren) {
            for (int i = 0; i < 4; ++i) {
                BGSTerrainChunk* pChunk = GetChild(i)->GetChunkForPoint(aPoint, abMapChunk);
                if (pChunk) {
                    return pChunk;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_1407c6100

// @f4 0x1407c61e0
namespace f4m_1407c61e0 {
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;

namespace BSResource {
    // A database entry: its state in the high bits of +0x0c, the loaded object at +0x20.
    // src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        enum {
            STATE_MASK = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY = 0x40000000
        };

        bool IsLoaded() const
        {
            const unsigned int uiState = uiFlags & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        uint8_t unk00[0x0c];
        volatile unsigned int uiFlags;
        uint8_t unk10[0x20 - 0x10];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
        T* Get() const { return pEntry->pData; }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (class and member names)
class BGSTerrainManager {
public:
    bool bMapMode;
    void* pWorld;
    void* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
    unsigned int iTreeLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    bool GetPointIsInNode(const NiPoint3& aPoint);
    BGSTerrainChunk* GetChunkForPoint(const NiPoint3& aPoint, bool abMapChunk);
    BGSDistantTreeBlock* GetTreeBlockForPoint(const NiPoint3& aPoint);

    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return ((uiNodeState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<BGSDistantTreeBlock> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c61e0
BGSDistantTreeBlock* BGSTerrainNode::GetTreeBlockForPoint(const NiPoint3& aPoint)
{
    if (GetPointIsInNode(aPoint)) {
        if (GetLevel() == pManager->iTreeLevel && TreeHandle.IsLoaded()) {
            return TreeHandle.Get();
        }
        if (GetLevel() > pManager->iTreeLevel && pChildren) {
            BGSDistantTreeBlock* pBlock = nullptr;
            for (int i = 0; i < 4; ++i) {
                pBlock = GetChild(i)->GetTreeBlockForPoint(aPoint);
                if (pBlock) {
                    break;
                }
            }
            return pBlock;
        }
    }
    return nullptr;
}
}   // namespace f4m_1407c61e0

// @f4 0x1407c62c0
namespace f4m_1407c62c0 {
struct Point2
{
    float x;
    float y;
};

struct TerrainNode;
bool FUN_1407c6070(const TerrainNode* node, const Point2& point);

struct TerrainNode
{
    uint8_t nodeData[0x30];
    TerrainNode* children;
    TerrainNode* parent;
    uint32_t packedSize;
    uint32_t nodeFlags;
    int16_t originX;
    int16_t originY;

    TerrainNode* Child(uint32_t index)
    {
        return children ? children + index : 0;
    }

    TerrainNode* FUN_1407c62c0(const Point2& point, uint32_t size);
};

TerrainNode* TerrainNode::FUN_1407c62c0(const Point2& point, uint32_t size)
{
    TerrainNode* found = 0;
    if (FUN_1407c6070(this, point))
    {
        if (size == ((packedSize >> 21) & 0x3fc))
            return this;

        if (children)
        {
            for (int32_t index = 0; index < 4; ++index)
            {
                found = Child(index)->FUN_1407c62c0(point, size);
                if (found)
                    break;
            }
        }
    }
    return found;
}
}   // namespace f4m_1407c62c0

// @f4 0x1407c6860
namespace f4m_1407c6860 {
struct NiPoint2 {
    float x;
    float y;
};

float FUN_1407c6860(NiPoint2 const& aCenter, float afWidth, NiPoint2 const& aPt)
{
    NiPoint2 corner = aCenter;
    float halfWidth = afWidth * 0.5f;
    corner.x -= halfWidth;
    corner.y -= halfWidth;

    float dx = 0.0f;
    if (aPt.x > corner.x) {
        corner.x += afWidth;
        if (aPt.x > corner.x)
            dx = aPt.x - corner.x;
    } else {
        dx = corner.x - aPt.x;
    }

    float dy = 0.0f;
    if (aPt.y > corner.y) {
        corner.y += afWidth;
        if (aPt.y > corner.y)
            dy = aPt.y - corner.y;
    } else {
        dy = corner.y - aPt.y;
    }

    return dy * dy + dx * dx;
}
}   // namespace f4m_1407c6860

// @f4 0x1407c6900
namespace f4m_1407c6900 {
class NiAVObject;

namespace BSResource {
    enum ErrorCode : int;

    // A cache entry: state in bits 28-30 of the flags, the loaded object at +0x20.  Reasoned layout.
    struct EntryBase {
        unsigned int GetState() const { return flags & 0x70000000; }
        bool IsLoaded() const { unsigned int s = GetState(); return s == 0x30000000 || s == 0x40000000; }

        uint8_t unk00[0x0c];
        volatile unsigned int flags;
        uint8_t unk10[0x20 - 0x10];
        void* pData;
    };
}

// src: PC_PDB_2019 (class name)
class BGSTerrainChunk {
public:
    void Attach();
    void Hide();
    void Show();

    uint8_t unk00[0x21];
    bool bAttached;
};

// src: RTTI. Only the slot this unit calls is named.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void SetAppCulled(bool abCulled);   // slot 45, src: modding community
};

// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    void Attach();

    void* unk00;
    NiAVObject* spNode;
    uint8_t unk10[0x29 - 0x10];
    bool bAttached;
};

class BGSTerrainNode;

// BGSBtrDB::Demand / BGSBtoDB::Demand (bound in the shared symbol map)
BSResource::ErrorCode FUN_1407b8f90(BSResource::EntryBase*& arHandle, BGSTerrainNode* apNode, int aiLevel, short aX,
                                    short aY);
BSResource::ErrorCode FUN_1407a75b0(BSResource::EntryBase*& arHandle, BGSTerrainNode* apNode, int aiLevel, short aX,
                                    short aY);

extern unsigned int DAT_145a54568;   // land LOD level shown in map mode
extern unsigned int DAT_145a5456c;   // object LOD level shown in map mode

// src: PC_PDB_2019 (class name)
class BGSTerrainManager {
public:
    uint8_t unk00[0x20];
    unsigned int uiMinLevel;
};

// src: PC_PDB_2019 (layout of the members used here)
class BGSTerrainNode {
public:
    void SetMapMode();

    // LOD level (bits 23-30) times 4: the cell size of this node's level (4, 8, 16 or 32).
    uint32_t GetLODCellSize() const { return (flags >> 21) & 0x3fc; }
    bool IsLandRequested() const { return (flags >> 4) & 1; }
    bool AreObjectsRequested() const { return (flags >> 8) & 1; }

    BGSTerrainManager* pManager;
    BSResource::EntryBase* spPrevLand;
    BSResource::EntryBase* spPrevObjects;
    uint8_t unk18[0x20 - 0x18];
    BSResource::EntryBase* spLand;
    BSResource::EntryBase* spObjects;
    BGSTerrainNode* pChildren;     // four children, 0x50 bytes each
    uint8_t unk38[0x40 - 0x38];
    unsigned int flags;
    uint8_t unk44[0x48 - 0x44];
    short sX;
    short sY;
    uint8_t unk4C[0x50 - 0x4c];
};

// src: PC_PDB_2019 0x1407c6900
void BGSTerrainNode::SetMapMode()
{
    // Land LOD: show this node's chunk when it is at the map-mode level, otherwise hide the previous one.
    if (GetLODCellSize() == DAT_145a54568 && !IsLandRequested()) {
        if (!spLand && FUN_1407b8f90(spLand, this, GetLODCellSize(), sX, sY) == 1) {
            flags = (flags & ~0xeu) | 0x10;
        }
        if (spLand && spLand->IsLoaded()) {
            static_cast<BGSTerrainChunk*>(spLand->pData)->Attach();
            static_cast<BGSTerrainChunk*>(spLand->pData)->Show();
        }
    } else if (spPrevLand && spPrevLand->IsLoaded() && static_cast<BGSTerrainChunk*>(spPrevLand->pData)->bAttached) {
        static_cast<BGSTerrainChunk*>(spPrevLand->pData)->Hide();
    }

    // Object LOD, the same way.
    if (GetLODCellSize() == DAT_145a5456c && !AreObjectsRequested()) {
        if (!spObjects && FUN_1407a75b0(spObjects, this, GetLODCellSize(), sX, sY) == 1) {
            flags = (flags & ~0xe0u) | 0x100;
        }
        if (spObjects && spObjects->IsLoaded()) {
            static_cast<BGSDistantObjectBlock*>(spObjects->pData)->Attach();
            static_cast<BGSDistantObjectBlock*>(spObjects->pData)->spNode->SetAppCulled(false);
        }
    } else if (spPrevObjects && spPrevObjects->IsLoaded() &&
               static_cast<BGSDistantObjectBlock*>(spPrevObjects->pData)->bAttached) {
        static_cast<BGSDistantObjectBlock*>(spPrevObjects->pData)->spNode->SetAppCulled(true);
    }

    if (GetLODCellSize() > pManager->uiMinLevel) {
        for (unsigned int i = 0; i < 4; ++i) {
            if (pChildren && &pChildren[i]) {
                pChildren[i].SetMapMode();
            }
        }
    }
}
}   // namespace f4m_1407c6900

// @f4 0x1407c6ae0
namespace f4m_1407c6ae0 {
class NiAVObject
{
public:
    void SetAppCulled(bool culled) { dispatch->SetAppCulled(this, culled); }

private:
    struct Dispatch
    {
        void (*precedingMethods[45])();
        void (*SetAppCulled)(NiAVObject*, bool);
    };
    const Dispatch* dispatch;
};

class BGSTerrainChunk
{
public:
    void Hide();
    void Detach();
    void Show();

    unsigned char terrainMeshData[0x21];
    bool attached;
};

class BGSDistantObjectBlock
{
public:
    void Detach();

    unsigned char blockData[8];
    NiAVObject* objectRoot;
    unsigned char instanceData[0x19];
    bool attached;
};

namespace BGSBtrDB
{
struct DBTraits;
}
namespace BGSBtoDB
{
struct DBTraits;
}

namespace BSResource
{
template <class Traits>
class EntryDB;
template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs;
};
template <class Resource, class Args>
class Entry
{
public:
    bool IsReady() const
    {
        unsigned int state = status & 0x70000000u;
        return state == 0x30000000u || state == 0x40000000u;
    }

private:
    unsigned char resourceID[0xc];
    volatile unsigned int status;
    unsigned char entryLinks[0x10];

public:
    Resource resource;
};

template <class EntryType, class DB>
class RHandleType
{
public:
    EntryType* entry;

    bool IsReady() const { return entry && entry->IsReady(); }
};
}

namespace BGSBtrDB
{
typedef BSResource::EntryDB<DBTraits> Database;
typedef BSResource::Entry<BGSTerrainChunk*, BSResource::EntryDBTraits<DBTraits, Database>::CArgs> Entry;
typedef BSResource::RHandleType<Entry, Database> Handle;
}
namespace BGSBtoDB
{
typedef BSResource::EntryDB<DBTraits> Database;
typedef BSResource::Entry<BGSDistantObjectBlock*, BSResource::EntryDBTraits<DBTraits, Database>::CArgs> Entry;
typedef BSResource::RHandleType<Entry, Database> Handle;
}

class BGSTerrainManager
{
public:
    unsigned char allocatorData[0x20];
    unsigned int minimumNodeSize;
};

extern unsigned int DAT_145a54568;
extern unsigned int DAT_145a5456c;

class BGSTerrainNode
{
public:
    void LeaveMapMode();

private:
    unsigned int GetNodeSize() const { return (state >> 21) & 0x3fcu; }
    BGSTerrainNode* GetChild(unsigned int index) const { return children ? &children[index] : 0; }

    BGSTerrainManager* manager;
    BGSBtrDB::Handle terrain;
    BGSBtoDB::Handle objects;
    void* trees;
    BGSBtrDB::Handle mapTerrain;
    BGSBtoDB::Handle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    float fade;
    short x;
    short y;
};

// src: PC_PDB_2019 0x1407c6ae0
void BGSTerrainNode::LeaveMapMode()
{
    if (GetNodeSize() == DAT_145a54568) {
        if (mapTerrain.IsReady() && mapTerrain.entry != terrain.entry) {
            mapTerrain.entry->resource->Hide();
            mapTerrain.entry->resource->Detach();
        }
    } else if (terrain.IsReady() && terrain.entry->resource->attached) {
        terrain.entry->resource->Show();
    }

    if (GetNodeSize() == DAT_145a5456c) {
        if (mapObjects.IsReady() && mapObjects.entry != objects.entry) {
            mapObjects.entry->resource->objectRoot->SetAppCulled(true);
            mapObjects.entry->resource->Detach();
        }
    } else if (objects.IsReady()) {
        BGSDistantObjectBlock* block = objects.entry->resource;
        if (block && block->attached) {
            block->objectRoot->SetAppCulled(false);
        }
    }

    if (GetNodeSize() > manager->minimumNodeSize) {
        for (unsigned int index = 0; index < 4; ++index) {
            BGSTerrainNode* child = GetChild(index);
            if (child) {
                child->LeaveMapMode();
            }
        }
    }
}
}   // namespace f4m_1407c6ae0

// @f4 0x1407c6c60
namespace f4m_1407c6c60 {
class NiAVObject;

namespace BSResource {
    enum ErrorCode : int;

    // A cache entry: state in bits 28-30 of the flags, the loaded object at +0x20.  Reasoned layout.
    struct EntryBase {
        unsigned int GetState() const { return flags & 0x70000000; }
        bool IsLoaded() const { unsigned int s = GetState(); return s == 0x30000000 || s == 0x40000000; }

        uint8_t unk00[0x0c];
        volatile unsigned int flags;
        uint8_t unk10[0x20 - 0x10];
        void* pData;
    };
}

// src: PC_PDB_2019 (class name)
class BGSTerrainChunk {
public:
    void Attach();
    void Hide();
    void Show();

    uint8_t unk00[0x21];
    bool bAttached;
};

// src: RTTI. Only the slot this unit calls is named.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void SetAppCulled(bool abCulled);   // slot 45, src: modding community
};

// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    void Attach();

    void* unk00;
    NiAVObject* spNode;
    uint8_t unk10[0x29 - 0x10];
    bool bAttached;
};

class BGSTerrainNode;

// BGSBtrDB::Request / BGSBtoDB::Request (bound in the shared symbol map)
BSResource::ErrorCode FUN_1407b8e10(BSResource::EntryBase*& arHandle, BGSTerrainNode* apNode, int aiLevel, short aX,
                                    short aY);
BSResource::ErrorCode FUN_1407a7490(BSResource::EntryBase*& arHandle, BGSTerrainNode* apNode, int aiLevel, short aX,
                                    short aY);
// BSResource::Replicate for terrain chunks / object blocks (bound in the shared symbol map): share a loaded handle
void FUN_1407c7cc0(BSResource::EntryBase*& arTarget, BSResource::EntryBase* const& arSource);
void FUN_1407c7bd0(BSResource::EntryBase*& arTarget, BSResource::EntryBase* const& arSource);

extern unsigned int DAT_145a54568;   // land LOD level shown in map mode
extern unsigned int DAT_145a5456c;   // object LOD level shown in map mode

// src: PC_PDB_2019 (class name)
class BGSTerrainManager {
public:
    uint8_t unk00[0x20];
    unsigned int uiMinLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    void LoadMapData();

    // LOD level (bits 23-30) times 4: the cell size of this node's level (4, 8, 16 or 32).
    uint32_t GetLODCellSize() const { return (uiNodeState >> 21) & 0x3fc; }
    bool IsLandRequested() const { return (uiNodeState >> 4) & 1; }
    bool AreObjectsRequested() const { return (uiNodeState >> 8) & 1; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::EntryBase* ChunkHandle;
    BSResource::EntryBase* BlockHandle;
    BSResource::EntryBase* TreeHandle;
    BSResource::EntryBase* MapChunkHandle;
    BSResource::EntryBase* MapBlockHandle;
    BGSTerrainNode* pChildren;     // four children, 0x50 bytes each
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6c60
void BGSTerrainNode::LoadMapData()
{
    // Map-mode land: share the normal chunk when there is one, otherwise request it.
    if (GetLODCellSize() == DAT_145a54568 && !IsLandRequested() && !MapChunkHandle) {
        if (ChunkHandle) {
            FUN_1407c7cc0(MapChunkHandle, ChunkHandle);
        } else if (FUN_1407b8e10(MapChunkHandle, this, GetLODCellSize(), sBaseCellX, sBaseCellY) == 1) {
            uiNodeState = (uiNodeState & ~0xeu) | 0x10;
        }
    }

    // Map-mode objects: share the loaded block, otherwise request it.
    if (GetLODCellSize() == DAT_145a5456c && !AreObjectsRequested() && !MapBlockHandle) {
        if (BlockHandle && BlockHandle->IsLoaded()) {
            FUN_1407c7bd0(MapBlockHandle, BlockHandle);
        } else if (FUN_1407a7490(MapBlockHandle, this, GetLODCellSize(), sBaseCellX, sBaseCellY) == 1) {
            uiNodeState = (uiNodeState & ~0xe0u) | 0x100;
        }
    }

    if (GetLODCellSize() > pManager->uiMinLevel) {
        for (unsigned int i = 0; i < 4; ++i) {
            GetChild(i)->LoadMapData();
        }
    }
}
}   // namespace f4m_1407c6c60

// @f4 0x1407c6dd0
namespace f4m_1407c6dd0 {
// src: PC_PDB_2019 (class name).  Reasoned: the culling setter is virtual slot 45; the flags word at +0x108.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45

    bool GetAppCulled() const { return (uiFlags & 1) != 0; }

    uint8_t unk08[0x108 - 0x08];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainChunk {
public:
    void Show();
    void Hide();
    bool IsHidden() const { return !pNode || pNode->GetAppCulled(); }

    void* pUnk00;
    NiAVObject* pNode;
};

// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    void* pUnk00;
    NiAVObject* pNode;
};

// src: PC_PDB_2019 (class and member names)
class BGSDistantTreeBlock {
public:
    void CullTrees(bool abCull);
};

namespace BSResource {
    // A database entry: its state in the high bits of +0x0c, the loaded object at +0x20.
    // src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        enum {
            STATE_MASK = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY = 0x40000000
        };

        bool IsLoaded() const
        {
            const unsigned int uiState = uiFlags & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        uint8_t unk00[0x0c];
        volatile unsigned int uiFlags;
        uint8_t unk10[0x20 - 0x10];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
        T* Get() const { return pEntry->pData; }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (class and member names)
class BGSTerrainManager {
public:
    bool bMapMode;
    void* pWorld;
    void* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    void Show(bool abShow);
    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<BGSDistantTreeBlock> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6dd0
void BGSTerrainNode::Show(bool abShow)
{
    if (GetLevel() <= 32) {
        BGSTerrainChunk* pChunk;
        if (ChunkHandle.pEntry && (pChunk = ChunkHandle.Get()) != nullptr && ChunkHandle.IsLoaded() &&
            abShow == pChunk->IsHidden()) {
            if (abShow) {
                ChunkHandle.Get()->Show();
            } else {
                ChunkHandle.Get()->Hide();
            }
        }
        if (BlockHandle.IsLoaded()) {
            BGSDistantObjectBlock* pBlock = BlockHandle.Get();
            if (pBlock) {
                if (abShow) {
                    pBlock->pNode->SetAppCulled(false);
                } else {
                    pBlock->pNode->SetAppCulled(true);
                }
            }
        }
        if (TreeHandle.IsLoaded()) {
            BGSDistantTreeBlock* pTrees = TreeHandle.Get();
            if (pTrees) {
                pTrees->CullTrees(!abShow);
            }
        }
    }

    if (GetLevel() > pManager->iMinLevel) {
        for (unsigned int i = 0; i < 4; ++i) {
            BGSTerrainNode* pChild = pChildren ? &pChildren[i] : nullptr;
            pChild->Show(abShow);
        }
    }
}
}   // namespace f4m_1407c6dd0

// @f4 0x1407c6f30
namespace f4m_1407c6f30 {
class NiPoint2 {
public:
    NiPoint2() {}
    NiPoint2(float x, float y) : x(x), y(y) {}

    float x, y;
};

class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;

namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};

class BGSTerrainManager {
    friend class BGSTerrainNode;
    unsigned char terrainState[0x40];
    NiPoint2 viewFrustumCorners[4];
};

class BGSTerrainNode {
public:
    bool CheckNodeIntersectsViewFrustum2D();

private:
    bool CheckBoxOnPositiveSideOfLine(const NiPoint2&, const NiPoint2&, const NiPoint2* const);

    BGSTerrainManager* pManager;
    TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle ChunkHandle;
    TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle BlockHandle;
    TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;
    TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle MapChunkHandle;
    TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6f30
bool BGSTerrainNode::CheckNodeIntersectsViewFrustum2D()
{
    const int cellCount = (uiNodeState >> 21) & 0x3FC;
    const float side = static_cast<float>(cellCount * 4096);
    const float x = static_cast<float>(sBaseCellX * 4096);
    const float y = static_cast<float>(sBaseCellY * 4096);
    NiPoint2 corners[4];
    corners[0] = NiPoint2(x, y);
    corners[1] = NiPoint2(x, y + side);
    corners[2] = NiPoint2(x + side, y);
    corners[3] = NiPoint2(x + side, y + side);

    const NiPoint2* view = pManager->viewFrustumCorners;
    if (CheckBoxOnPositiveSideOfLine(view[2], view[0], corners)) {
        return false;
    }
    if (CheckBoxOnPositiveSideOfLine(view[1], view[0], corners)) {
        return false;
    }
    if (CheckBoxOnPositiveSideOfLine(view[3], view[1], corners)) {
        return false;
    }
    return !CheckBoxOnPositiveSideOfLine(view[2], view[3], corners);
}
}   // namespace f4m_1407c6f30
