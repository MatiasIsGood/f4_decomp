// src/f4staging/f4blk_142880000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1428810c0
namespace f4m_1428810c0 {
extern __declspec(thread) int32_t DAT_146a8d564;
extern __declspec(thread) void* DAT_146a8d568;

struct Argument {
    uint8_t pad0[8];
    void* first;
    uint8_t pad1[8];
    void* second;
};

struct Handler {
    uint8_t pad[0x410];
    void* fallback;
};

void FUN_142890f10(void* first, void* second, uint32_t a, uint32_t b, uint32_t c);
void FUN_142881940(Handler* handler, Argument* argument, int32_t index, void* context, uint8_t flag);

void FUN_1428810c0(Handler* handler, Argument* argument)
{
    FUN_142890f10(argument->first, argument->second, 0, 0, 0);
    if (DAT_146a8d564 > 0)
        FUN_142881940(handler, argument, -1, DAT_146a8d568, 0);
    else
        FUN_142881940(handler, argument, -1, handler->fallback, 0);
}
}   // namespace f4m_1428810c0

// @f4 0x142881340
namespace f4m_142881340 {
void FUN_142881340(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0x418) = 0;
}
}   // namespace f4m_142881340

// @f4 0x142881360
namespace f4m_142881360 {
struct Object_142881360 {
    char pad00[0x418];
    uint32_t count;   // 418
    char pad41c[4];
    void* entries;    // 420
};
int FUN_142882280(const void* a, const void* b);

// Sorts the 0x28-byte entries with the comparison at 0x142882280.
void FUN_142881360(Object_142881360* object)
{
    qsort(object->entries, object->count, 0x28, FUN_142882280);
}
}   // namespace f4m_142881360

// @f4 0x142881390
namespace f4m_142881390 {
struct Entry_142881390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Container_142881390
{
    uint8_t unk000[0x418];
    uint32_t count;                 
    Entry_142881390* entries;       
};

Entry_142881390* FUN_142881390(Container_142881390* self)
{
    uint32_t index = self->count;
    if (index < 0x1ff)
    {
        uint32_t next = index + 1;
        uint32_t limit = 0x1ff;
        self->count = next;
        if (next < limit)
            limit = next;
        index = limit;
    }
    return &self->entries[index - 1];
}
}   // namespace f4m_142881390

// @f4 0x1428813d0
namespace f4m_1428813d0 {
struct Arr {
    char m_arr[0x9];
};
struct Obj {
    char m_pad_0[0x410];
    Arr* m_p;
};

extern "C" void FUN_14287d8f0(void*);
void FUN_1428813d0(Obj* self) { FUN_14287d8f0(&self->m_p->m_arr[0x8]); }
}   // namespace f4m_1428813d0

// @f4 0x1428813f0
namespace f4m_1428813f0 {
// src: PC_PDB_2019 0x1428813f0

// The world bound of a geometry: its center and its radius.  src: PC_PDB_2019 layout (BSGeometry + 0xb0)
class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class BSGeometry {
public:
    char unk00[0xb0];
    NiBound kWorldBound;
};

class BSRenderPass {
public:
    char unk00[0x18];
    BSGeometry* pGeometry;
};

class BSBatchRenderer {
public:
    // One entry of the alpha pass list: the passes of a group and the depth it was sorted to
    class GeometryGroup {
    public:
        BSBatchRenderer* pBatchRenderer;
        BSRenderPass* pPassListHead;
        BSRenderPass* pPassListTail;
        float fDepth;
        unsigned int uiCount;
        unsigned char ucFlags;
        unsigned char ucGroup;
    };

    float GetNextAlphaDepth(const NiPoint3& arViewDir, float afRadiusMultiplier);

    char unk00[0x410];
    GeometryGroup* pAlphaGroup;
    unsigned int uiGroupingAlphasGroupCount;
    GeometryGroup* pGroupingAlphasGroup;
};

float BSBatchRenderer::GetNextAlphaDepth(const NiPoint3& arViewDir, float afRadiusMultiplier) {
    float fDepth = -3.402823466e+38f;
    // Q14: the view direction is taken apart before the alpha group is checked; read inside the branch it
    // compiles to the other operand order of the x product
    const float fViewX = arViewDir.x;
    const float fViewY = arViewDir.y;
    const float fViewZ = arViewDir.z;
    BSRenderPass* pPass = pAlphaGroup->pPassListHead;
    if (pPass && pPass->pGeometry) {
        // depth of the bound's nearest point along the view direction
        const NiBound& kBound = pPass->pGeometry->kWorldBound;
        fDepth = fViewX * kBound.m_kCenter.x + fViewY * kBound.m_kCenter.y + fViewZ * kBound.m_kCenter.z - afRadiusMultiplier * kBound.m_fRadius;
        if (uiGroupingAlphasGroupCount) {
            float fLastDepth = pGroupingAlphasGroup[uiGroupingAlphasGroupCount - 1].fDepth;
            if (fLastDepth > fDepth)
                fDepth = fLastDepth;
        }
    } else if (uiGroupingAlphasGroupCount)
        fDepth = pGroupingAlphasGroup[uiGroupingAlphasGroupCount - 1].fDepth;
    return fDepth;
}
}   // namespace f4m_1428813f0

// @f4 0x1428814a0
namespace f4m_1428814a0 {
// The renderer's cached pipeline state: what is bound, and which parts changed.
struct ShadowState_1428814a0
{
    uint32_t dirtyFlags;           // 0x00
    uint8_t unk04[0xa8 - 0x04];
    uint32_t unka8;                      // 0xa8 (flag 4)
    uint8_t unkac[0xbc - 0xac];
    uint32_t unkbc;                      // 0xbc (flag 8)
    uint32_t unkc0;                      // 0xc0 (flag 8)
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct RenderContext_1428814a0
{
    uint8_t unk0000[0x1b70];
    ShadowState_1428814a0 stateBlock;     // 0x1b70
};

struct Point3
{
    float x;
    float y;
    float z;

    float Dot(const Point3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
};

// A plane: its normal and its distance along it.
struct Plane
{
    Point3 planeNormal;
    float planeOffset;
};

// An object the pass draws; its type and draw flags.
class DrawableObject
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual const void* vfn02();

    uint8_t unk08[0x30 - 0x08];
    uint64_t flags;                      // 0x30
};

// The geometry of a queued draw: its plane and the object it draws.
struct QueuedGeometry
{
    uint8_t unk000[0xb0];
    Plane plane;                         // 0xb0
    uint8_t unkc0[0x138 - 0xc0];
    DrawableObject* object;              // 0x138
};

// One queued draw.
struct QueuedDraw
{
    uint8_t unk00[0x18];
    QueuedGeometry* geometry;            // 0x18
    uint8_t unk20[0x40 - 0x20];
    QueuedDraw* next;                    // 0x40
    uint32_t unk48;                      // 0x48
};

// A singly linked queue of draws.
struct DrawQueue
{
    uint8_t unk00[0x08];
    QueuedDraw* head;                    // 0x08
    QueuedDraw* tail;                    // 0x10
    uint8_t unk18[0x1c - 0x18];
    uint32_t count;                      // 0x1c

    QueuedGeometry* FrontGeometry() const
    {
        return head != NULL ? head->geometry : NULL;
    }

    void PopFront()
    {
        if (head != NULL)
        {
            QueuedDraw* front = head;
            --count;
            head = front->next;
            if (head == NULL)
                tail = NULL;
        }
    }
};

// A pending layer's slot pair.
struct LayerSlot
{
    uint32_t first;                      // 0x00
    uint32_t second;                     // 0x04
};

// The owner of a pending layer.
struct LayerOwner
{
    uint8_t unk000[0x2e0];
    LayerSlot slots[13];                 // 0x2e0
    uint8_t unk348[0x350 - 0x348];
    bool unk350;                         // 0x350
};

struct LayerHandle
{
    void* object;                        // 0x00
};

// A pending layer, sorted by distance.
struct PendingLayer
{
    LayerOwner* owner;                   // 0x00
    LayerHandle handle;                  // 0x08
    uint8_t unk10[0x18 - 0x10];
    float distance;                      // 0x18
    uint32_t unk1c;                      // 0x1c
    uint8_t flags;                       // 0x20
    uint8_t mode;                        // 0x21
    uint8_t unk22[0x28 - 0x22];
};

// The pass that interleaves queued draws with pending layers.
struct LayeredDrawPass
{
    uint8_t unk000[0x410];
    DrawQueue* queue;                    // 0x410
    uint32_t pendingCount;               // 0x418
    PendingLayer* pending;               // 0x420
};

extern __declspec(thread) RenderContext_1428814a0* DAT_146a8cb20;
extern RenderContext_1428814a0* DAT_1461ddc68;

extern const float DAT_142d41390;
extern uint8_t DAT_1467218f8;
extern int32_t DAT_146721ab8;
extern const bool DAT_1438c50a7;

void FUN_1428801f0(LayerHandle* handle, bool release);
void FUN_14287f380(LayerOwner* owner, uint32_t slot, int flags, uint8_t mode);
void FUN_14287f770(QueuedDraw* draw, uint32_t pass, bool apply);

static inline ShadowState_1428814a0* GetShadowState()
{
    RenderContext_1428814a0* context = DAT_146a8cb20;
    return context != NULL ? &context->stateBlock : &DAT_1461ddc68->stateBlock;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState_1428814a0* state = GetShadowState();
    if (state->unka8 != value)
    {
        state->dirtyFlags |= 4;
        state->unka8 = value;
    }
}

static inline void SetShadowStateBC(uint32_t value)
{
    ShadowState_1428814a0* state = GetShadowState();
    if (state->unkbc != value)
    {
        state->dirtyFlags |= 8;
        state->unkbc = value;
    }
}

static inline void SetShadowStateC0(uint32_t value)
{
    ShadowState_1428814a0* state = GetShadowState();
    if (state->unkc0 != value)
    {
        state->dirtyFlags |= 8;
        state->unkc0 = value;
    }
}

// Draws the queued geometry in front-to-back order, finishing every pending
// layer that lies in front of the next draw first.
void FUN_1428814a0(LayeredDrawPass* pass, const Point3& position, float radius, float limit)
{
    float distance = 0.0f;
    bool drewAny = true;
    limit += DAT_142d41390;
    QueuedGeometry* front = pass->queue->FrontGeometry();

    while ((front != NULL || pass->pendingCount > 0) && drewAny)
    {
        drewAny = false;
        DrawQueue* queue = pass->queue;
        QueuedDraw* draw = queue->count > 0 ? queue->head : NULL;
        if (draw != NULL)
        {
            const QueuedGeometry* geometry = draw->geometry;
            distance = position.Dot(geometry->plane.planeNormal) - radius * geometry->plane.planeOffset;
        }

        for (; pass->pendingCount > 0; --pass->pendingCount)
        {
            PendingLayer& layer = pass->pending[pass->pendingCount - 1];
            if (!(layer.distance > distance) && draw != NULL)
                break;
            if (!(layer.distance >= limit))
                break;

            if ((layer.flags & 1) > 0)
            {
                if (layer.handle.object != NULL)
                    FUN_1428801f0(&layer.handle, true);
            }
            else if (layer.owner != NULL)
            {
                for (uint32_t slot = 0; slot < 13; ++slot)
                    FUN_14287f380(layer.owner, slot, 0, layer.mode);
            }

            if (layer.owner != NULL)
            {
                if (!layer.owner->unk350)
                    continue;
                for (uint32_t slot = 0; slot < 13; ++slot)
                {
                    LayerOwner* owner = layer.owner;
                    owner->slots[slot].second = 0xffff;
                    owner->slots[slot].first = 0xffff;
                }
            }
            layer.unk1c = 0;
        }

        if (draw == NULL || !(distance >= limit))
            continue;

        DrawableObject* object = draw->geometry->object;
        if (object != NULL
            && (object->vfn02() != &DAT_1467218f8 || (DAT_146721ab8 != 0x12 && DAT_146721ab8 != 0x25)))
        {
            bool restoreBlend;
            if ((object->flags & 0x4000000) > 0 || (object->flags & 0x8000000) > 0)
            {
                restoreBlend = true;
                SetShadowStateA8(1);
                SetShadowStateC0(DAT_1438c50a7 != 0);
            }
            else
            {
                restoreBlend = false;
            }

            if ((object->flags & 0x1000000000) > 0)
                SetShadowStateBC(0);
            FUN_14287f770(draw, draw->unk48, true);
            if ((object->flags & 0x1000000000) > 0)
                SetShadowStateBC(1);

            if (restoreBlend)
            {
                SetShadowStateA8(3);
                SetShadowStateC0(0);
            }
        }

        drewAny = true;
        pass->queue->PopFront();
        front = pass->queue->FrontGeometry();
    }
}
}   // namespace f4m_1428814a0

// @f4 0x1428818e0
namespace f4m_1428818e0 {
bool FUN_142860580();
bool FUN_1428605b0();
void FUN_142860b80(void* first, void* second);
void FUN_142881a00(void* first, void* second);

// Queues a pair when the dispatcher is enabled and idle; otherwise handles it directly.
void FUN_1428818e0(void* first, void* second)
{
    if (FUN_142860580() && FUN_1428605b0())
        FUN_142860b80(first, second);
    else
        FUN_142881a00(first, second);
}
}   // namespace f4m_1428818e0

// @f4 0x142881940
namespace f4m_142881940 {
struct Object
{
    void* m0;
    uint8_t pad8[0x40];
    int m48;
};

extern unsigned char DAT_1438ca078;

bool FUN_142860580(void* a) throw();
bool FUN_1428605b0() throw();
void FUN_142860c10(void* a, void* b, int c, void* d, unsigned char e) throw();
void FUN_1428805c0(void* a, void* b, unsigned char c, unsigned char d) throw();
void FUN_142881b10(void* a, int b, int c, void* d, int64_t e) throw();

void FUN_142881940(void* apThis, Object* apRenderPass, int aGroup, void* apGeometryGroup, unsigned char aAddToFront)
{
    if (FUN_142860580(apThis) && FUN_1428605b0())
    {
        FUN_142860c10(apThis, apRenderPass, aGroup, apGeometryGroup, aAddToFront);
    }
    else
    {
        if (apRenderPass->m0 != 0 && DAT_1438ca078 != 0)
        {
            void* group = ((void**)((uint8_t*)apThis + 0x358))[aGroup];
            int lastPass = apRenderPass->m48;
            void* passes = 0;
            void* vtbl = *(void**)group;
            int groupIdx = aGroup;
            if (vtbl != 0)
            {
                apThis = vtbl;
            }
            FUN_142881b10(apThis, groupIdx, lastPass, apRenderPass->m0, (int64_t)passes);
        }
        FUN_1428805c0(apGeometryGroup, apRenderPass, aAddToFront, 1);
    }
}
}   // namespace f4m_142881940

// @f4 0x142881a00
namespace f4m_142881a00 {
struct HashOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    int tableIndex;
};

struct HashItem
{
    void* data;
    HashOwner* owner;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    HashItem* next;
    unsigned int key;
};

struct HashBucket
{
    HashItem* head;
    void* unk08;
};

struct HashTable
{
    HashBucket* buckets;
    void* unk08;
    void* unk10;
};

extern bool DAT_1438ca078;

struct HashTableSet
{
    void* unk00;
    HashTable tables[1];

    void FUN_14287fe20(unsigned int* slot, int tableIndex, unsigned int key);
    void FUN_142881b10(int index, unsigned int key, void* data, HashBucket* bucket);
    void FUN_142881a00(HashItem* item);
};

// Finds the bucket for the item's key and pushes the item onto the front of that bucket's list.
void HashTableSet::FUN_142881a00(HashItem* item)
{
    unsigned int key = item->key;
    int tableIndex = item->owner->tableIndex;
    unsigned int slot = 0;
    FUN_14287fe20(&slot, tableIndex, key);
    if (item->data && DAT_1438ca078)
    {
        FUN_142881b10(-1, item->key, item->data, &tables[item->owner->tableIndex].buckets[slot]);
    }
    HashBucket* bucket = &tables[item->owner->tableIndex].buckets[slot];
    item->next = bucket->head;
    bucket->head = item;
}
}   // namespace f4m_142881a00

// @f4 0x142881aa0
namespace f4m_142881aa0 {
extern uint8_t DAT_1438ca078;

struct Holder_142881aa0
{
    void* target;
};

struct Item_142881aa0
{
    void* first;            // 0x00
    char pad08[0x48 - 0x8];
    uint32_t value;         // 0x48
};

struct Owner_142881aa0
{
    char pad000[0x358];
    Holder_142881aa0* holders[1];   // 0x358

    void FUN_142881aa0(Item_142881aa0* item, int slot, void* extra, uint8_t flag);
};

void FUN_142881b10(void* target, int slot, uint32_t value, void* first, void* unused);
void FUN_1428805c0(void* extra, Item_142881aa0* item, uint8_t flag, bool enable);

void Owner_142881aa0::FUN_142881aa0(Item_142881aa0* item, int slot, void* extra, uint8_t flag)
{
    void* first = item->first;
    if (first && DAT_1438ca078) {
        void* target = holders[slot]->target;
        FUN_142881b10(target ? target : this, slot, item->value, first, 0);
    }
    FUN_1428805c0(extra, item, flag, true);
}
}   // namespace f4m_142881aa0

// @f4 0x142881d90
namespace f4m_142881d90 {
// BSBatchRenderer::GetCommandBufferPasses  // src: PDB 1.10.155
// Finds the command-buffer pass data that covers a group / pass pair.

struct CommandBufferPassesData;  // src: PDB 1.10.155

// src: PDB 1.10.155
struct PassGroup {
    void* pPassHead;
    uint32_t uiPassEnum;
    uint16_t usNextPassGroup;
    uint16_t usCommandBufferPasses;
};

// src: PDB 1.10.155
struct PassesDataEntry {
    CommandBufferPassesData* pData;
    unsigned __int64 uiGroupAndPass;
};

// Array objects use the shared allocator and base layouts.
struct PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t reserved;
};

struct PassesDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t reserved;
};

// src: PDB 1.10.155
struct SmallIndexScatterTable {
    uint8_t gap0;
    uint32_t* volatile pTableA;
    uint32_t uiSize;
    uint32_t uiMask;
    uint32_t uiAvail;
    uint32_t uiLastFree;

    uint32_t At(uint32_t index) const { return pTableA[index]; }
};

class GeometryGroup;  // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSBatchRenderer {
    void* vftable;
    PassGroupArray RenderPassA[13];
    SmallIndexScatterTable RenderPassMap[13];
    uint32_t kActivePassIndexListA[13][2];
    uint32_t uiCurrentFirstPass;
    uint32_t uiCurrentLastPass;
    bool bAutoClearPasses;
    GeometryGroup* pGeometryGroupsA[23];
    GeometryGroup* pAlphaGroup;
    uint32_t uiGroupingAlphasGroupCount;
    GeometryGroup* pGroupingAlphasGroup;
    PassesDataArray CommandBufferPassesA;
    SmallIndexScatterTable CommandBufferPasses;
    CommandBufferPassesData* pBufferPassesCurr;
    CommandBufferPassesData* pBufferPassesHead;
    CommandBufferPassesData** ppBufferPassesTail;
    uint32_t BufferPassesCurrAllocFrame;

    // src: PDB 1.10.155
    CommandBufferPassesData* GetCommandBufferPasses(uint32_t group, uint32_t passEnum, PassGroup* passGroup);
};

CommandBufferPassesData* BSBatchRenderer::GetCommandBufferPasses(uint32_t group, uint32_t passEnum, PassGroup* passGroup)
{
    CommandBufferPassesData* found = nullptr;

    if (group == 0xFFFFFFFFu) {
        uint16_t passIndex = passGroup->usCommandBufferPasses;
        if (passIndex != 0xFFFFu)
            return ((PassesDataEntry*)this->CommandBufferPassesA.data)[passIndex].pData;
    } else {
        const SmallIndexScatterTable& map = this->CommandBufferPasses;
        int entry = (int)map.pTableA[(group + passEnum) & map.uiMask];
        if (((uint32_t)entry & 0xFFFF0000u) != 0xFFFF0000u) {
            unsigned __int64 key = ((unsigned __int64)group << 32) | passEnum;
            PassesDataEntry* buffer = (PassesDataEntry*)this->CommandBufferPassesA.data;
            uint32_t bufferIndex = (uint32_t)entry >> 16;
            if (buffer[bufferIndex].uiGroupAndPass != key || (found = buffer[bufferIndex].pData) == nullptr) {
                do {
                    if ((entry & 0xFFFF) == 0xFFFF)
                        break;
                    entry = map.pTableA[(uint16_t)entry];
                    bufferIndex = (uint32_t)entry >> 16;
                    if (buffer[bufferIndex].uiGroupAndPass == key)
                        found = buffer[bufferIndex].pData;
                } while (found == nullptr);
            }
        }
    }
    return found;
}
}   // namespace f4m_142881d90

// @f4 0x142881e70
namespace f4m_142881e70 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned DAT_146541f88;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned* state);
};

class BSBatchRenderer {
    struct CommandBufferPassesData {
        CommandBufferPassesData() : writePosition(commands), next(0), lastFrame(DAT_146541f88) {}

        char commands[0x10000];
        char* writePosition;
        CommandBufferPassesData* next;
        unsigned lastFrame;
        unsigned entryIndex;
    };

    struct CommandBufferPassesDataEntry {
        CommandBufferPassesData* data;
        uint64_t key;
    };

    CommandBufferPassesData* AllocateCommandBufferPassesData(unsigned entryIndex);

    char unknownRendererState[0x428];
    CommandBufferPassesDataEntry* passesByIndex;
    char unknownPassIndexState[0x30];
    CommandBufferPassesData* reuseCursor;
    CommandBufferPassesData* ownedHead;
    CommandBufferPassesData** ownedTailLink;
    unsigned allocationFrame;
};

// src: PC_PDB_2019 0x142881e70
BSBatchRenderer::CommandBufferPassesData* BSBatchRenderer::AllocateCommandBufferPassesData(unsigned entryIndex)
{
    if (allocationFrame != DAT_146541f88) {
        allocationFrame = DAT_146541f88;
        reuseCursor = ownedHead;
    }

    CommandBufferPassesData* data = reuseCursor;
    while (data && data->lastFrame == DAT_146541f88)
        data = data->next;

    if (data) {
        reuseCursor = data->next;
        data->writePosition = data->commands;
        data->lastFrame = DAT_146541f88;
        passesByIndex[data->entryIndex].data = 0;
    } else {
        void* storage = MemoryManager::GetSingleton()->Allocate(sizeof(CommandBufferPassesData), 0, false);
        data = storage ? new (storage) CommandBufferPassesData() : 0;
        *ownedTailLink = data;
        ownedTailLink = &data->next;
    }

    data->entryIndex = entryIndex;
    passesByIndex[entryIndex].data = data;
    return data;
}
}   // namespace f4m_142881e70

// @f4 0x142881fc0
namespace f4m_142881fc0 {
class BSRenderPass;

// src: PC_PDB_2019 (BSGeometrySegmentData; only what is used here)
class BSGeometrySegmentData
{
public:
    // src: reasoned names (one draw: first index and index count)
    struct Segment
    {
        unsigned int uiStartIndex;   // 0x0
        unsigned int uiNumIndices;   // 0x4
    };

    void UpdateDrawData();   // 0x141b9ddb0

    char unk00[0x20];
    Segment* pSegments;              // 0x20
    unsigned int uiNumSegments;      // 0x28
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int uiTotalIndices;     // 0x34
    unsigned int unk38;
    bool unk3c;
    bool bSingleDraw;                // 0x3d
};

// src: reasoned layout (the shader property's 64-bit flags at 0x30)
class BSShaderProperty
{
public:
    char unk00[0x30];
    unsigned __int64 ulFlags;   // 0x30
};

// src: PC_PDB_2019 (BSTriShape : BSGeometry, 0x170)
class BSTriShape
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual BSGeometrySegmentData* GetSegmentData();   // slot 59 (+0x1d8), src: reasoned name

    char unk008[0x138 - 0x8];
    BSShaderProperty* pShaderProperty;   // 0x138
    char unk140[0x160 - 0x140];
    unsigned int TriangleCount;          // 0x160
    unsigned short VertexCount;          // 0x164
};

// src: PC_PDB_2019 (BSRenderPass; only the accumulation hint is read)
class BSRenderPass
{
public:
    char unk00[0x4c];
    unsigned char eAccumulationHint;   // 0x4c
};

extern bool DAT_14609a008;            // src: reasoned name (segmented draws disabled)
extern unsigned int DAT_146721ab8;    // src: reasoned name (the current render mode)

namespace
{
// src: PC_PDB_2019 0x142881fc0
void GetSegmentedShapeParams(BSTriShape* apShape, BSRenderPass* apPass, unsigned char& auiNumDraws, unsigned int* apuiStartIndex, unsigned int* apuiNumIndices)
{
    BSGeometrySegmentData* pSegmentData = apShape->GetSegmentData();
    if (!pSegmentData || DAT_14609a008 || apPass->eAccumulationHint == 0x15
        || ((apShape->pShaderProperty->ulFlags & 0x10000000000000ull) > 0 && DAT_146721ab8 - 0x21 > 3))   // Q14: '> 0' spelling gives the game's jbe
    {
        auiNumDraws = 1;
        *apuiStartIndex = 0;
        *apuiNumIndices = apShape->TriangleCount * 3;
    }
    else
    {
        pSegmentData->UpdateDrawData();
        auiNumDraws = (pSegmentData->bSingleDraw && pSegmentData->uiTotalIndices > 0) ? 1 : pSegmentData->uiNumSegments;
        for (unsigned int i = 0; i < auiNumDraws; ++i)
        {
            // Q14: both output slots taken by reference first (the game zero-extends the index once per draw)
            unsigned int& ruiStart = apuiStartIndex[i];
            unsigned int& ruiCount = apuiNumIndices[i];
            if (pSegmentData->bSingleDraw)
            {
                ruiStart = 0;
                ruiCount = pSegmentData->uiTotalIndices;
            }
            else
            {
                const BSGeometrySegmentData::Segment& kSegment = pSegmentData->pSegments[i];
                ruiStart = kSegment.uiStartIndex;
                ruiCount = kSegment.uiNumIndices;
            }
            ruiCount *= 3;
        }
    }
}
}
}   // namespace f4m_142881fc0
