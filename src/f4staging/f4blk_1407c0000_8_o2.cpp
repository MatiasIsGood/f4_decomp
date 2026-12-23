// src/f4staging/f4blk_1407c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1407c8040
namespace f4m_1407c8040 {
float FUN_1407c8090(void* a, void* b);

bool FUN_1407c8040(void* a, void* b, float limit)
{
    return limit > FUN_1407c8090(a, b);
}
}   // namespace f4m_1407c8040

// @f4 0x1407c8090
namespace f4m_1407c8090 {
// src: PC_PDB_2019 0x1407c8090
// BGSTerrainNode::GetRangeSq: squared 2D distance from the view position to the node's square footprint.

class BGSTerrainManager;

// src: PC_PDB_2019 (NiPoint2, 8 bytes)
class NiPoint2
{
public:
    float x;
    float y;
};

// The world size of one cell (a runtime-initialised float in .data).
extern float DAT_145a54574;

// src: PC_PDB_2019 (BGSTerrainNode, 0x50 bytes; the resource handles are opaque here)
class BGSTerrainNode
{
public:
    float GetRangeSq(const NiPoint3& aViewPosition);

    unsigned int GetLODLevel() const { return (uiNodeState >> 23) & 0xff; }
    unsigned int GetCellCount() const { return GetLODLevel() << 2; }

    NiPoint2 GetOrigin2D() const
    {
        NiPoint2 kOrigin;
        kOrigin.x = (float)sBaseCellX * DAT_145a54574;
        kOrigin.y = (float)sBaseCellY * DAT_145a54574;
        return kOrigin;
    }

    NiPoint2 GetCenter2D(__int64 auiCells) const
    {
        const float fHalfSize = (float)auiCells * DAT_145a54574 * 0.5f;
        const NiPoint2 kOrigin = GetOrigin2D();
        NiPoint2 kCenter;
        kCenter.x = kOrigin.x + fHalfSize;
        kCenter.y = kOrigin.y + fHalfSize;
        return kCenter;
    }

    BGSTerrainManager* pManager;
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
    float fFade;
};

float BGSTerrainNode::GetRangeSq(const NiPoint3& aViewPosition)
{
    NiPoint2 center2D;
    center2D = GetCenter2D(GetCellCount());
    const float fSize = (float)((int)GetCellCount() << 12);
    const float fViewX = aViewPosition.x;
    const float fViewY = aViewPosition.y;

    float fMinX = center2D.x - fSize * 0.5f;
    float fMinY = center2D.y - fSize * 0.5f;

    float fDX = 0.0f;
    if (fViewX > fMinX)
    {
        const float fMaxX = fMinX + fSize;
        if (fViewX > fMaxX)
            fDX = fViewX - fMaxX;
    }
    else
    {
        fDX = fMinX - fViewX;
    }

    float fDY = 0.0f;
    if (fViewY > fMinY)
    {
        const float fMaxY = fMinY + fSize;
        if (fViewY > fMaxY)
            fDY = fViewY - fMaxY;
    }
    else
    {
        fDY = fMinY - fViewY;
    }

    return fDX * fDX + fDY * fDY;
}
}   // namespace f4m_1407c8090

// @f4 0x1407c8530
namespace f4m_1407c8530 {
// addr: 0x1407c8530
// src: reasoned name, PC_PDB_2019 0x1407c8530, terrain upgrade request constructor

struct TerrainNode_1407c8530
{
    uint8_t pad00[0x30];
    TerrainNode_1407c8530* pChildren;
    uint8_t pad38[8];
    uint32_t uiNodeState;
    uint8_t pad44[4];
    int16_t sBaseCellX;
    int16_t sBaseCellY;
    uint8_t pad4c[4];
};

struct ChunkHandle_1407c8530
{
    void* pEntry;
};

extern void* DAT_142d01e20[];

int FUN_1407b8e10(ChunkHandle_1407c8530* apHandle, TerrainNode_1407c8530* apNode, int aiFlags, int16_t asX, int16_t asY);

struct QueuedTerrainUpgrade_1407c8530
{
    void** pVTable;
    TerrainNode_1407c8530* pNode;
    uint32_t uiState;
    uint8_t ucFlag;
    ChunkHandle_1407c8530 aChunks[4];

    QueuedTerrainUpgrade_1407c8530(TerrainNode_1407c8530* apNode);
};

QueuedTerrainUpgrade_1407c8530::QueuedTerrainUpgrade_1407c8530(TerrainNode_1407c8530* apNode)
{
    ChunkHandle_1407c8530* pHandle = aChunks;
    ucFlag = 0;
    pVTable = DAT_142d01e20;
    pHandle[0].pEntry = 0;
    pHandle[1].pEntry = 0;
    pHandle[2].pEntry = 0;
    pHandle[3].pEntry = 0;
    uiState = 1;
    pNode = apNode;
    for (int i = 0; i < 4; i++)
    {
        TerrainNode_1407c8530* pChild = apNode->pChildren ? &apNode->pChildren[i] : 0;
        FUN_1407b8e10(&aChunks[i], pChild, (pChild->uiNodeState >> 21) & 0x3fc, pChild->sBaseCellX, pChild->sBaseCellY);
    }
}
}   // namespace f4m_1407c8530

// @f4 0x1407c8600
namespace f4m_1407c8600 {
// src: PC_PDB_2019 0x1407c8600

struct TESForm
{
    char cPad0[0xC];
    unsigned int uiFormFlags;    // 0xC
};

static bool IsReferenceForm(const TESForm* pForm)
{
    if (!pForm)
        return false;

    unsigned int uiType = pForm->uiFormFlags & 0x70000000;

    if (uiType != 0x30000000 && uiType != 0x40000000)
        return false;

    return true;
}

class FormList
{
public:
    char cPad0[0x18];
    TESForm* pForm18;    // 0x18
    TESForm* pForm20;    // 0x20
    TESForm* pForm28;    // 0x28
    TESForm* pForm30;    // 0x30

    bool AreAllReferences() const;
};

bool FormList::AreAllReferences() const
{
    if (!IsReferenceForm(this->pForm18))
        return false;

    if (!IsReferenceForm(this->pForm20))
        return false;

    if (!IsReferenceForm(this->pForm28))
        return false;

    if (!IsReferenceForm(this->pForm30))
        return false;

    return true;
}
}   // namespace f4m_1407c8600

// @f4 0x1407c8680
namespace f4m_1407c8680 {
class BGSTerrainChunk {
public:
    void Attach();
};

namespace BGSBtrDB {
struct DBTraits;
}

namespace BSResource {
struct EntryBase {
    char opaque[0x20];
};

class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase*);
};

template <class Traits> class EntryDB;
template <class Traits, class Database> struct EntryDBTraits {
    struct CArgs;
};
template <class T, class Args> class Entry : public EntryBase {
public:
    T data;
};
template <class T> class EntryQueue {
public:
    void Push(T*);
    uint32_t lock;
    T* head;
    T** tail;
};
}

typedef BSResource::EntryDB<BGSBtrDB::DBTraits> TerrainDB;
typedef BSResource::Entry<BGSTerrainChunk*, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, TerrainDB>::CArgs> TerrainEntry;

namespace BSResource {
template <> class EntryDB<BGSBtrDB::DBTraits> {
public:
    char prefix[0x13700];
    EntryQueue<TerrainEntry> releaseQueues[128];
    volatile unsigned int releaseIndex;

    EntryQueue<TerrainEntry>& GetQueue(unsigned int index)
    {
        return releaseQueues[index & 127];
    }

    void Release(TerrainEntry* entry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            GetQueue(releaseIndex + 127).Push(entry);
    }
};
}

extern TerrainDB* DAT_145a40070;

namespace BSResource {
template <class T, class Database> class RHandleType {
public:
    T* entry;

    void Take(RHandleType& other)
    {
        T* incoming = other.entry;
        T* old = entry;
        if (incoming != old) {
            other.entry = 0;
            entry = incoming;
            if (old)
                DAT_145a40070->Release(old);
        }
    }
};
}

typedef BSResource::RHandleType<TerrainEntry, TerrainDB> TerrainHandle;

class BGSTerrainNode {
public:
    enum CONTENT_TYPE { kTerrain = 1 };
    void UnloadData(CONTENT_TYPE);
    char prefix[8];
    TerrainHandle chunk;
    char middle[0x20];
    BGSTerrainNode* children;
    char beforeFlags[8];
    unsigned int flags;
    char suffix[12];
};

class BGSQueuedTerrainUpdate {
public:
    virtual void Perform() = 0;
    BGSTerrainNode* node;
    char tail[8];
};

class BGSQueuedTerrainUpgrade : public BGSQueuedTerrainUpdate {
public:
    virtual void Perform();
    TerrainHandle NewChunks[4];
};

// src: PC_PDB_2019 0x1407c8680
void BGSQueuedTerrainUpgrade::Perform()
{
    for (unsigned int i = 0; i < 4; ++i) {
        BGSTerrainNode* child = node->children ? &node->children[i] : 0;
        NewChunks[i].entry->data->Attach();
        child->chunk.Take(NewChunks[i]);
        child->flags &= ~0x1Au;
        child->flags |= 4;
    }
    node->UnloadData(BGSTerrainNode::kTerrain);
    BGSTerrainNode* parent = node;
    parent->flags &= ~0x16u;
    parent->flags |= 8;
}
}   // namespace f4m_1407c8680

// @f4 0x1407c8780
namespace f4m_1407c8780 {
struct DeferredResource;
struct RetirementList
{
    void* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

struct RetirementBuckets
{
    RetirementList buckets[128];
    volatile uint32_t currentBucket;
};

struct ResourceRetirementManager
{
    uint8_t managerState[0x13700];
    RetirementBuckets retirement;

    RetirementBuckets& Releases() { return retirement; }
};

extern ResourceRetirementManager* DAT_145a40070;

bool FUN_141b6e100(DeferredResource* resource);
void FUN_14010b510(RetirementList* bucket, DeferredResource* resource);

struct ResourceSet
{
    void* dispatch;
    void* owner;
    uint32_t state;
    bool released;
    DeferredResource* resources[4];

    void FUN_1407c8780();
};

void ResourceSet::FUN_1407c8780()
{
    DeferredResource** slot = resources;
    size_t remaining = 4;
    do
    {
        DeferredResource* resource = *slot;
        if (resource)
        {
            *slot = 0;
            ResourceRetirementManager* manager = DAT_145a40070;
            if (FUN_141b6e100(resource))
            {
                RetirementBuckets& releases = manager->Releases();
                uint32_t previous = releases.currentBucket + 127;
                previous &= 127;
                FUN_14010b510(&releases.buckets[previous], resource);
            }
        }
        ++slot;
    } while (--remaining);
    released = true;
}
}   // namespace f4m_1407c8780

// @f4 0x1407c8870
namespace f4m_1407c8870 {
extern "C" uint8_t DAT_142d01e58[];
void FUN_1407b8e10(uint64_t, uint64_t, uint32_t, uint64_t, uint16_t);

uint64_t * FUN_1407c8870(uint64_t *arg1, int64_t arg2)
{
  *(uint8_t *)((int64_t)arg1 + 0x14) = 0;
  *arg1 = (uint64_t)DAT_142d01e58;
  arg1[3] = 0;
  *(uint32_t *)(arg1 + 2) = 1;
  arg1[1] = arg2;
  FUN_1407b8e10((uint64_t)(arg1 + 3), (uint64_t)(arg2), (uint32_t)(*(uint32_t *)(arg2 + 0x40) >> 0x15 & 0x3fc), (uint64_t)(*(uint16_t *)(arg2 + 0x48)), (uint64_t)(*(uint16_t *)(arg2 + 0x4a)));
  return arg1;
}
}   // namespace f4m_1407c8870

// @f4 0x1407c88d0
namespace f4m_1407c88d0 {
// Tests whether the queued task is in either of its two downgrade states (bits 28-30 of its state word).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; field names are our own words.
struct QueuedTask
{
    uint8_t unknown000[0xC];
    uint32_t state;
};

// src: RTTI (BGSQueuedTerrainDowngrade)
class BGSQueuedTerrainDowngrade
{
public:
    bool FUN_1407c88d0() const;

    uint8_t unknown000[0x18];
    QueuedTask* task;
};

bool BGSQueuedTerrainDowngrade::FUN_1407c88d0() const
{
    bool result = false;
    if (task) {
        const uint32_t step = task->state & 0x70000000;
        result = step == 0x30000000 || step == 0x40000000;
    }
    return result;
}
}   // namespace f4m_1407c88d0

// @f4 0x1407c8900
namespace f4m_1407c8900 {
struct Cell
{
    uint8_t data[0x50];
};

struct Terrain
{
    uint8_t pad[8];
    uint8_t part[0x38];     // 0x8
    uint32_t flags;         // 0x40
    uint8_t pad2[0xc];
    Cell* cells;            // 0x30 overlaps? see below
};

struct Inner
{
    uint8_t pad[0x30];
    Cell* cells;            // 0x30
    uint8_t pad2[8];
    uint32_t flags;         // 0x40
};

struct Owner
{
    uint8_t pad[0x20];
    void* handle;           // 0x20
};

struct Downgrade
{
    uint8_t pad[8];
    Inner* inner;           // 0x8
    uint8_t pad2[8];
    Owner* owner;           // 0x18
};

void FUN_1407b9510(void* handle);
void FUN_1407ca320(void* inner, void* owner);
void FUN_1407c5f20(Cell* cell, int arg);

void FUN_1407c8900(Downgrade* self)
{
    FUN_1407b9510(self->owner->handle);
    FUN_1407ca320((uint8_t*)self->inner + 8, &self->owner);
    Inner* inner = self->inner;
    inner->flags &= 0xffffffe5;
    inner->flags |= 4;
    for (uint32_t i = 0; i < 4; ++i)
    {
        Cell* cells = self->inner->cells;
        FUN_1407c5f20(cells ? &cells[i] : 0, 1);
    }
}
}   // namespace f4m_1407c8900

// @f4 0x1407c8980
namespace f4m_1407c8980 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x14];
	unsigned char u14;
	char pad15[0x3];
	Member18_Object k18;
};

unsigned __int64 FUN_1407bcdb0(void*, unsigned int);

void FUN_1407c8980(Object* apThis)
{
	unsigned __int64 r0 = FUN_1407bcdb0(&apThis->k18, 0);
	unsigned __int64 v0 = r0;
	apThis->u14 = 1;
}
}   // namespace f4m_1407c8980

// @f4 0x1407c8a00
namespace f4m_1407c8a00 {
// The object whose state is tested.  src: reasoned name
struct QueuedObject {
    uint8_t m_pad00[0x0c];
    uint32_t m_uFlags0c;   // +0x0c
};

// The load task holding the object.  src: RTTI (BGSQueuedTerrainInitialLoad)
struct QueuedTerrainInitialLoad {
    uint8_t m_pad00[0x18];
    QueuedObject* m_pObject18;   // +0x18
};

// Tells whether the held object is in one of the two ready states.
// src: RTTI (BGSQueuedTerrainInitialLoad, virtual function slot 1)
char FUN_1407c8a00(QueuedTerrainInitialLoad* self)
{
    QueuedObject* pObject = self->m_pObject18;
    if (pObject != NULL)
    {
        uint32_t uState = pObject->m_uFlags0c & 0x70000000;
        return (char)(uState == 0x30000000 || uState == 0x40000000);
    }

    return (char)(uintptr_t)pObject;
}
}   // namespace f4m_1407c8a00

// @f4 0x1407c8a30
namespace f4m_1407c8a30 {
uint64_t FUN_1407b9510(uint64_t);
uint64_t FUN_1407ca320(uint64_t, uint64_t);

void FUN_1407c8a30(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value131 + 0x20);
    FUN_1407b9510(value171);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_1407ca320((value261 + 8), arg1 + 0x18);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value431 + 0x40) = (*reinterpret_cast<const uint32_t*>(value431 + 0x40) & 0xffffffe5u);
    *reinterpret_cast<uint32_t*>(value431 + 0x40) = (*reinterpret_cast<const uint32_t*>(value431 + 0x40) | 4);
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value551 + 0x38);
    if (value591 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value591;
        for (;;) {
            const uint32_t value681 = *reinterpret_cast<const uint32_t*>(loopValue1 + 0x40);
            if ((static_cast<uint8_t>((value681 >> 1)) & 1) == 0) {
                return;
            } else {
                *reinterpret_cast<uint32_t*>(loopValue1 + 0x40) = ((value681 & 0xffffffe9u) | 8);
                const uint64_t value891 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x38);
                loopValue1 = value891;
                if (loopValue1 != 0) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_1407c8a30

// @f4 0x1407c8b00
namespace f4m_1407c8b00 {
// src: PC_PDB_2019 0x1407c8b00
// Stand-ins for the resource handles and node types used by the upgrade queue.

class BGSDistantObjectBlock;
class BGSTerrainNode;

namespace BSResource {
    enum ErrorCode {
        kError_Success = 1
    };

    template<class Traits> class EntryDB {};
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs {}; };
    template<class T, class Args> class Entry {};

    template<class E, class DB> class RHandleType {
    public:
        RHandleType() : handle(nullptr) {}
        void* handle;
    };
}

namespace BGSBtoDB {
    struct DBTraits {};
}

typedef BSResource::RHandleType<
    BSResource::Entry<BGSDistantObjectBlock*, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BGSBtoDB::DBTraits> > ObjectBlockHandle;

namespace BGSBtoDB {
    BSResource::ErrorCode Request(ObjectBlockHandle& aResult, BGSTerrainNode* apNode, int aCell, short aX, short aY);
}

class BGSTerrainNode {
public:
    union NodeState {
        uint32_t uiValue;
        struct {
            uint32_t uiUnused0 : 5;
            uint32_t uiContent : 3;
            uint32_t bObjectRequested : 1;
            uint32_t uiUnused9 : 23;
        };
    };

    void* pManager;
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    NodeState uiNodeState;
    uint32_t uiNodeNumber;
    uint16_t sBaseCellX;
    uint16_t sBaseCellY;
    float fFade;
};

class BGSQueuedObjectUpgrade {
public:
    BGSQueuedObjectUpgrade(BGSTerrainNode* apNode);
    virtual bool CheckValid() = 0;
    virtual void Perform() = 0;
    virtual void Cancel() = 0;

protected:
    BGSTerrainNode* pNode;
    uint32_t uiType;
    bool bInvalid;
    ObjectBlockHandle NewBlocks[4];
    bool bBlockExists[4];
};

// src: PC_PDB_2019 0x1407c8b00
BGSQueuedObjectUpgrade::BGSQueuedObjectUpgrade(BGSTerrainNode* apNode) : bInvalid(false), NewBlocks()
{
    uiType = 2;
    pNode = apNode;

    for (uint32_t i = 0; i < 4; ++i) {
        BGSTerrainNode* child = apNode->pChildren ? apNode->pChildren + i : nullptr;
        uint32_t state = child->uiNodeState.uiValue;
        bool requested = child->uiNodeState.bObjectRequested != 0;
        if (requested)
            continue;
        uint16_t cellX = child->sBaseCellX;
        uint16_t cellY = child->sBaseCellY;
        BSResource::ErrorCode result = BGSBtoDB::Request(NewBlocks[i], child,
                                                         static_cast<int>((state >> 21) & 0x3fc),
                                                         static_cast<short>(cellX),
                                                         static_cast<short>(cellY));
        bool failed = result != BSResource::kError_Success;
        bBlockExists[i] = failed;
        if (failed)
            continue;
        child->uiNodeState.uiContent = 0;
        child->uiNodeState.bObjectRequested = 1;
    }

    if (!bBlockExists[0] && !bBlockExists[1] && !bBlockExists[2] && !bBlockExists[3])
        bInvalid = true;
}
}   // namespace f4m_1407c8b00

// @f4 0x1407c8c10
namespace f4m_1407c8c10 {
struct Entry {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t flags;

    bool IsReady() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

struct Stand {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Entry* entries[4];
    bool used[4];

    bool IsSlotReady(int slot) const { return !used[slot] || (entries[slot] && entries[slot]->IsReady()); }
    bool FUN_1407c8c10() const;
};

// True when every used slot holds an entry in a ready state.
bool Stand::FUN_1407c8c10() const
{
    return IsSlotReady(0) && IsSlotReady(1) && IsSlotReady(2) && IsSlotReady(3);
}
}   // namespace f4m_1407c8c10

// @f4 0x1407c8cb0
namespace f4m_1407c8cb0 {
// src: PC_PDB_2019 0x1407c8cb0
// BGSQueuedObjectUpgrade::Perform (Shared/DistantTerrain/BGSTerrainUpdateManager.cpp)
//
// For each of the four new object blocks that has finished loading: attach the
// block, hand its handle over to the matching child terrain node, update that
// child's flags and start its fade. Then start the fade of the node itself.

class BGSDistantObjectBlock
{
public:
    void Attach();
};

namespace BSResource
{
    struct EntryBase
    {
        enum
        {
            STATE_MASK   = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY  = 0x40000000
        };

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a
        // volatile; with a plain member the handle is not read again after the
        // state test.
        volatile unsigned int uiCtrl;   // 0x0c
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// BSResource::Entry<BGSDistantObjectBlock*, ...>: a database entry and its block.
struct BtoEntry : BSResource::EntryBase
{
    unsigned char          pad_10[0x10];
    BGSDistantObjectBlock* pData;      // 0x20
};

// One of the queues the object block database parks released entries in.
struct BtoEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void FUN_14010b3d0(BtoEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct BtoEntryQueueRing
{
    enum { QUEUE_COUNT = 128 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        FUN_14010b3d0(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    BtoEntryQueue aQueues[QUEUE_COUNT];   // 0x000
    unsigned int  uiCurrentQueue;         // 0xc00
};

// BSResource::EntryDB<BGSBtoDB::DBTraits>, as far as this function uses it.
struct BtoEntryDB
{
    unsigned char     pad_00000[0x14700];
    BtoEntryQueueRing kReleaseQueues;     // 0x14700
};

extern BtoEntryDB* DAT_145a077c8;   // BSResource::EntryDB<BGSBtoDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<BGSDistantObjectBlock*>, EntryDB<BGSBtoDB::DBTraits>>:
// a counted reference to an object block database entry.
class BtoHandle
{
public:
    static void Release(BSResource::EntryBase* apEntry)
    {
        BtoEntryDB* pDB = DAT_145a077c8;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    // Hands this handle's entry over to arTarget and leaves this one empty.
    void MoveTo(BtoHandle& arTarget)
    {
        BtoEntry* pNew = pEntry;
        BtoEntry* pOld = arTarget.pEntry;
        if (pNew != pOld)
        {
            pEntry = 0;
            arTarget.pEntry = pNew;
            if (pOld)
                Release(pOld);
        }
    }

    bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
    BtoEntry* QEntry() const { return pEntry; }

    BtoEntry* pEntry;   // 0x0
};

class BGSTerrainNode
{
public:
    enum NodeState
    {
        NODE_STATE_8000  = 0x8000,
        NODE_STATE_20000 = 0x20000
    };

    void StartFade(NodeState aeState);

    BGSTerrainNode* GetChild(unsigned int auiIndex) { return pChildren ? &pChildren[auiIndex] : 0; }

    unsigned char   pad_00[0x10];
    BtoHandle       hObjects;      // 0x10
    unsigned char   pad_18[0x18];
    BGSTerrainNode* pChildren;     // 0x30
    unsigned char   pad_38[0x8];
    unsigned int    uiFlags;       // 0x40
    unsigned char   pad_44[0xc];
};

class BGSQueuedTerrainUpdate
{
public:
    virtual void Perform() = 0;

    BGSTerrainNode* pNode;        // 0x08
    void*           pUnknown10;   // 0x10
};

class BGSQueuedObjectUpgrade : public BGSQueuedTerrainUpdate
{
public:
    virtual void Perform();

    BtoHandle NewBlocks[4];      // 0x18
    bool      bBlockExists[4];   // 0x38
};

void BGSQueuedObjectUpgrade::Perform()
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (NewBlocks[i].IsLoaded())
        {
            BGSTerrainNode* pChild = pNode->GetChild(i);
            NewBlocks[i].QEntry()->pData->Attach();
            NewBlocks[i].MoveTo(pChild->hObjects);
            pChild->uiFlags &= ~0x160;
            pChild->uiFlags |= 0x80;
            pChild->StartFade(BGSTerrainNode::NODE_STATE_8000);
        }
    }
    pNode->StartFade(BGSTerrainNode::NODE_STATE_20000);
}
}   // namespace f4m_1407c8cb0

// @f4 0x1407c8de0
namespace f4m_1407c8de0 {
class BGSDistantObjectBlock;

namespace BGSBtoDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BGSBtoDB::DBTraits> BtoDB;
typedef BSResource::Entry<BGSDistantObjectBlock*, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BtoDB>::CArgs> BtoEntry;

namespace BSResource {
    template <> class EntryDB<BGSBtoDB::DBTraits> {
    public:
        uint8_t unk000[0x14700];
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;
    };
}

extern "C" BtoDB* DAT_145a077c8;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;

        void Release() {
            T* pOld = pEntry;
            if (pOld) {
                pEntry = 0;
                DB* pDB = DAT_145a077c8;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pOld))
                    pDB->ReleaseQueue.Push(pOld);
            }
        }
    };
}

class BGSQueuedTerrainUpdate {
public:
    virtual ~BGSQueuedTerrainUpdate();
    virtual void Cancel();
    uint64_t unk8;
    uint32_t unk10;
    bool unk14;
};

class BGSQueuedObjectUpgrade : public BGSQueuedTerrainUpdate {
public:
    BSResource::RHandleType<BtoEntry, BtoDB> NewBlocks[4];
    bool bBlockExists[4];

    virtual void Cancel();
};

// src: PC_PDB_2019 0x1407c8de0
void BGSQueuedObjectUpgrade::Cancel() {
    for (int i = 0; i < 4; ++i)
        NewBlocks[i].Release();
    unk14 = true;
}
}   // namespace f4m_1407c8de0

// @f4 0x1407c8f40
namespace f4m_1407c8f40 {
// The object whose state is tested.  src: reasoned name
struct QueuedObject {
    uint8_t m_pad00[0x0c];
    uint32_t m_uFlags0c;   // +0x0c
};

// The downgrade task holding the object.  src: RTTI (BGSQueuedObjectDowngrade)
struct QueuedObjectDowngrade {
    uint8_t m_pad00[0x18];
    QueuedObject* m_pObject18;   // +0x18
};

// Tells whether the held object is in one of the two ready states.
// src: RTTI (BGSQueuedObjectDowngrade, virtual function slot 1)
char FUN_1407c8f40(QueuedObjectDowngrade* self)
{
    QueuedObject* pObject = self->m_pObject18;
    if (pObject != NULL)
    {
        uint32_t uState = pObject->m_uFlags0c & 0x70000000;
        return (char)(uState == 0x30000000 || uState == 0x40000000);
    }

    return (char)(uintptr_t)pObject;
}
}   // namespace f4m_1407c8f40

// @f4 0x1407c8f70
namespace f4m_1407c8f70 {
struct Elem_1407c8f70 { char pad[0x50]; };

struct Target_1407c8f70
{
    char pad00[0x10];
    char sub10[0x20];
    Elem_1407c8f70* elems;   // 0x30
    char pad38[8];
    uint32_t flags;          // 0x40
};

struct Holder_1407c8f70
{
    char pad00[0x20];
    void* handle;            // 0x20
};

void FUN_1407a7ae0(void* p);
void FUN_1407ca290(void* a, void* b);
void FUN_1407c5ad0(void* a, uint32_t b);
void FUN_1407c5bc0(void* a, uint32_t b);

class BGSQueuedObjectDowngrade
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void FUN_1407c8f70();

    Target_1407c8f70* target;    // 0x08
    char pad10[8];
    Holder_1407c8f70* holder;    // 0x18
};

void BGSQueuedObjectDowngrade::FUN_1407c8f70()
{
    FUN_1407a7ae0(holder->handle);
    FUN_1407ca290(&target->sub10, &holder);
    Target_1407c8f70* t = target;
    t->flags &= 0xfffffe9f;
    t->flags |= 0x80;
    FUN_1407c5ad0(target, 0x8000);
    for (uint32_t i = 0; i < 4; ++i) {
        Elem_1407c8f70* e = target->elems;
        FUN_1407c5bc0(e ? &e[i] : 0, 0x10000);
    }
}
}   // namespace f4m_1407c8f70
