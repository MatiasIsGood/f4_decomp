// src/f4staging/f4blk_142880000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142883210
namespace f4m_142883210 {
class IndexedHashEntries;

struct IndexHashTable142883210 {
    void* unknown00;
    int32_t* buckets;
    uint32_t size;
    uint32_t mask;
    uint32_t capacity;
};

extern int32_t DAT_143845978[];

int32_t* FUN_141b16ab0(uint32_t capacity);
bool FUN_142882c60(IndexHashTable142883210* table, uint32_t index, const IndexedHashEntries* entries);
void FUN_1428834d0(IndexHashTable142883210* table, const IndexedHashEntries* entries);

// src: reasoned name from initializing empty buckets and retrying insertion after a grow.
bool InsertHashIndexWithGrowth_142883210(IndexHashTable142883210* table, uint32_t index, const IndexedHashEntries* entries)
{
    if (table->buckets == DAT_143845978) {
        int32_t* buckets = FUN_141b16ab0(2);
        table->capacity = 2;
        table->buckets = buckets;
    } else {
        const bool inserted = FUN_142882c60(table, index, entries);
        if (inserted) {
            return inserted;
        }
        FUN_1428834d0(table, entries);
    }

    return FUN_142882c60(table, index, entries);
}
}   // namespace f4m_142883210

// @f4 0x142883280
namespace f4m_142883280 {
class IndexedHashEntries;

struct IndexHashTable142883280 {
    void* unknown00;
    int32_t* buckets;
    uint32_t size;
    uint32_t mask;
    uint32_t capacity;
};

extern int32_t DAT_143845978[];

int32_t* FUN_141b16ab0(uint32_t capacity);
bool FUN_142882db0(IndexHashTable142883280* table, uint32_t index, const IndexedHashEntries* entries);
void FUN_142883680(IndexHashTable142883280* table, const IndexedHashEntries* entries);

// src: reasoned name from initializing empty buckets and retrying insertion after a grow.
bool InsertHashIndexWithGrowth_142883280(IndexHashTable142883280* table, uint32_t index, const IndexedHashEntries* entries)
{
    if (table->buckets == DAT_143845978) {
        int32_t* buckets = FUN_141b16ab0(2);
        table->capacity = 2;
        table->buckets = buckets;
    } else {
        const bool inserted = FUN_142882db0(table, index, entries);
        if (inserted) {
            return inserted;
        }
        FUN_142883680(table, entries);
    }

    return FUN_142882db0(table, index, entries);
}
}   // namespace f4m_142883280

// @f4 0x1428833d0
namespace f4m_1428833d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);

struct Node_1428833d0;
typedef void (*NodeCallback_1428833d0)(Node_1428833d0* node, void* arg);

struct Node_1428833d0
{
    uint32_t count;             // 0x00
    uint32_t pad04;
    Node_1428833d0* head;       // 0x08

    void FUN_1428833d0(NodeCallback_1428833d0 callback, void* arg);
};

void Node_1428833d0::FUN_1428833d0(NodeCallback_1428833d0 callback, void* arg)
{
    while (head)
    {
        Node_1428833d0* next = head->head;
        head->head = 0;
        if (callback)
            callback(head, arg);
        else if (head)
        {
            Node_1428833d0* node = head;
            node->FUN_1428833d0(0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(node, false);
        }
        head = next;
    }
    count = 0;
}
}   // namespace f4m_1428833d0

// @f4 0x1428834d0
namespace f4m_1428834d0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t i) const
    {
        return static_cast<const T*>(this->data)[i];
    }
};

class BSBatchRenderer
{
public:
    struct CommandBufferPassesDataEntry
    {
        uint64_t pData;
        uint64_t uiKey;
    };

    struct CommandBufferPassesMapAccess
    {
        static uint32_t Hash(uint64_t auiKey)
        {
            return static_cast<uint32_t>(auiKey >> 32) + static_cast<uint32_t>(auiKey);
        }
    };
};

struct BSTSmallIndexScatterTableUtil
{
    static unsigned int* NewTable(unsigned int auiSize);
    static void DeleteTable(unsigned int* apTable);
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
    : public BSTSmallIndexScatterTableUtil
    , public Traits::AccessType
{
public:
    typedef typename Traits::ContainerType ContainerType;

private:
    void Resize(const ContainerType& arContainer);

    unsigned int* pTableA;
    unsigned int uiSize;
    unsigned int uiMask;
    unsigned int uiAvail;
    unsigned int uiLastFree;
};

// src: PC_PDB_2019 0x1428834d0
template <>
void BSTSmallIndexScatterTable<
    BSTSmallIndexScatterTableTraits<
        BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>,
        BSBatchRenderer::CommandBufferPassesMapAccess> >::Resize(
    const BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>& arContainer)
{
    unsigned int uiOldSize = uiSize;
    unsigned int* pOldTable = pTableA;
    unsigned int uiNewSize = 2;
    if (uiOldSize * 2 > uiNewSize)
        uiNewSize = uiOldSize * 2;

    pTableA = NewTable(uiNewSize);
    uiAvail = uiNewSize;
    uiSize = uiNewSize;
    uiMask = uiNewSize - 1;
    uiLastFree = uiNewSize - 1;

    for (unsigned int i = 0; i < uiOldSize; ++i) {
        unsigned int uiEntryIdx = pOldTable[i] >> 16;
        if (uiEntryIdx != 0xFFFFu) {
            unsigned int mask = uiMask;
            unsigned int bucket = Hash(arContainer[uiEntryIdx].uiKey) & mask;
            unsigned int* table = pTableA;
            if (table[bucket] == 0xFFFFFFFFu) {
                table[bucket] = (uiEntryIdx << 16) | 0xFFFFu;
                --uiAvail;
            } else if (uiAvail != 0) {
                do {
                    uiLastFree = (uiLastFree - 1) & mask;
                } while (table[uiLastFree] != 0xFFFFFFFFu);
                unsigned int freeIdx = uiLastFree;

                unsigned int existing = table[bucket];
                unsigned int existingBucket = Hash(arContainer[existing >> 16].uiKey) & mask;
                if (existingBucket == bucket) {
                    table[freeIdx] = (uiEntryIdx << 16) | (existing & 0xFFFFu);
                    pTableA[bucket] = (pTableA[bucket] & 0xFFFF0000u) | freeIdx;
                } else {
                    unsigned int prev = existingBucket;
                    unsigned int cur = table[prev] & 0xFFFFu;
                    while (cur != bucket) {
                        prev = cur;
                        cur = table[cur] & 0xFFFFu;
                    }
                    table[freeIdx] = existing;
                    pTableA[prev] = (pTableA[prev] & 0xFFFF0000u) | freeIdx;
                    pTableA[bucket] = (uiEntryIdx << 16) | 0xFFFFu;
                }
                --uiAvail;
            }
        }
    }

    DeleteTable(pOldTable);
}
}   // namespace f4m_1428834d0

// @f4 0x142883680
namespace f4m_142883680 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t i) const
    {
        return static_cast<const T*>(this->data)[i];
    }
};

class BSBatchRenderer
{
public:
    class PassGroup
    {
    public:
        uint64_t pData;
        uint32_t uiKey;
        uint32_t uiFlags;
    };

    struct RenderPassMapAccess
    {
        static uint32_t Hash(uint32_t auiKey)
        {
            return auiKey;
        }
    };
};

struct BSTSmallIndexScatterTableUtil
{
    static unsigned int* NewTable(unsigned int auiSize);
    static void DeleteTable(unsigned int* apTable);
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
    : public BSTSmallIndexScatterTableUtil
    , public Traits::AccessType
{
public:
    typedef typename Traits::ContainerType ContainerType;

private:
    void Resize(const ContainerType& arContainer);

    unsigned int* pTableA;
    unsigned int uiSize;
    unsigned int uiMask;
    unsigned int uiAvail;
    unsigned int uiLastFree;
};

// src: PC_PDB_2019 0x142883680
template <>
void BSTSmallIndexScatterTable<
    BSTSmallIndexScatterTableTraits<
        BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>,
        BSBatchRenderer::RenderPassMapAccess> >::Resize(
    const BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>& arContainer)
{
    unsigned int uiOldSize = uiSize;
    unsigned int* pOldTable = pTableA;
    unsigned int uiNewSize = 2;
    if (uiOldSize * 2 > uiNewSize)
        uiNewSize = uiOldSize * 2;

    pTableA = NewTable(uiNewSize);
    uiAvail = uiNewSize;
    uiSize = uiNewSize;
    uiMask = uiNewSize - 1;
    uiLastFree = uiNewSize - 1;

    for (unsigned int i = 0; i < uiOldSize; ++i) {
        unsigned int uiEntryIdx = pOldTable[i] >> 16;
        if (uiEntryIdx != 0xFFFFu) {
            unsigned int mask = uiMask;
            unsigned int bucket = Hash(arContainer[uiEntryIdx].uiKey) & mask;
            unsigned int* table = pTableA;
            if (table[bucket] == 0xFFFFFFFFu) {
                table[bucket] = (uiEntryIdx << 16) | 0xFFFFu;
                --uiAvail;
            } else if (uiAvail != 0) {
                do {
                    uiLastFree = (uiLastFree - 1) & mask;
                } while (table[uiLastFree] != 0xFFFFFFFFu);
                unsigned int freeIdx = uiLastFree;

                unsigned int existing = table[bucket];
                unsigned int existingBucket = Hash(arContainer[existing >> 16].uiKey) & mask;
                if (existingBucket == bucket) {
                    table[freeIdx] = (uiEntryIdx << 16) | (existing & 0xFFFFu);
                    pTableA[bucket] = (pTableA[bucket] & 0xFFFF0000u) | freeIdx;
                } else {
                    unsigned int prev = existingBucket;
                    unsigned int cur = table[prev] & 0xFFFFu;
                    while (cur != bucket) {
                        prev = cur;
                        cur = table[cur] & 0xFFFFu;
                    }
                    table[freeIdx] = existing;
                    pTableA[prev] = (pTableA[prev] & 0xFFFF0000u) | freeIdx;
                    pTableA[bucket] = (uiEntryIdx << 16) | 0xFFFFu;
                }
                --uiAvail;
            }
        }
    }

    DeleteTable(pOldTable);
}
}   // namespace f4m_142883680

// @f4 0x142883890
namespace f4m_142883890 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned __int64 V7(Object*);
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 FUN_14287d570(Object*);
void FUN_142890eb0(Arg1*, unsigned __int64, unsigned __int64);

void FUN_142883890(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = apArg1->V7(apThis);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_14287d570(apThis);
	FUN_142890eb0(apArg1, r1, apThis->u10);
}
}   // namespace f4m_142883890

// @f4 0x1428838d0
namespace f4m_1428838d0 {
struct VisitState;
struct VisitInfo;
struct VisitOwner;

// Node visited by the owner; only the virtual this function calls is named.
class VisitedNode
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Accept(VisitOwner* owner);  // slot 7
};

struct VisitOwner
{
    void* vtable;
    uint64_t ownerData;
    VisitState* state;  // 0x10
};

extern VisitedNode* DAT_1467329c0;

VisitInfo* FUN_14287d570(VisitOwner* owner);
void FUN_142890eb0(VisitedNode* node, VisitInfo* info, VisitState* state);

// Records the visit (unless node is the shared placeholder or recording is off), then lets node accept the owner.
void FUN_1428838d0(VisitOwner* owner, VisitedNode* node, bool record)
{
    if (node != DAT_1467329c0 && record)
        FUN_142890eb0(node, FUN_14287d570(owner), owner->state);
    node->Accept(owner);
}
}   // namespace f4m_1428838d0

// @f4 0x142883b20
namespace f4m_142883b20 {
class ShaderResource
{
public:
    virtual ~ShaderResource();
    virtual void DeleteThis();
    volatile long references;
};

struct FaceCustomizationShader
{
    const void* const* shaderDispatch;
    uint32_t references;
    const void* const* secondaryDispatch;
    unsigned char shaderState[0x108];
    ShaderResource* resource;
};

extern const void* const DAT_143099588[];
extern const void* const DAT_1430995f8[];
extern FaceCustomizationShader* DAT_146732c38;

void FUN_142890d10(FaceCustomizationShader* shader);

void FUN_142883b20(FaceCustomizationShader* shader)
{
    shader->shaderDispatch = DAT_143099588;
    shader->secondaryDispatch = DAT_1430995f8;
    DAT_146732c38 = 0;

    ShaderResource* resource = shader->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        resource->DeleteThis();

    FUN_142890d10(shader);
}
}   // namespace f4m_142883b20

// @f4 0x142883b80
namespace f4m_142883b80 {
struct TextureResource {
  void *view;
  unsigned char resourceData[0x34];
  unsigned char minimumLod;
};

struct TextureStageState {
  unsigned addressMode[16];
  unsigned filterMode[16];
  void *views[16];
  unsigned minimumLod[16];
};

struct TexturePipelineState {
  unsigned renderFlags[3];
  unsigned pixelViewsDirty, pixelSamplersDirty;
  unsigned vertexViewsDirty, vertexSamplersDirty;
  unsigned char pipelineData[0x220 - 0x1c];
  TextureStageState pixel;
  TextureStageState vertex;
};

struct ShaderContext {
  unsigned char contextData[0x1b70];
  TexturePipelineState state;
};

extern __declspec(thread) ShaderContext *DAT_146a8cb20;
extern ShaderContext *DAT_1461ddc68;

extern TextureResource *DAT_146732c40[5];

inline TexturePipelineState &currentState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
inline void updateVertexView(TexturePipelineState &state, unsigned slot,
                             TextureResource *texture, void *view) {
  if (state.vertex.views[slot] != view) {
    state.vertexViewsDirty |= 1u << slot;
    state.vertex.views[slot] = view;
    if (texture && state.vertex.minimumLod[slot] != texture->minimumLod) {
      state.vertex.minimumLod[slot] = texture->minimumLod;
      state.vertexSamplersDirty |= 1u << slot;
    }
  }
}
inline void setVertexSampler(unsigned slot, unsigned addressMode,
                             unsigned filterMode) {
  TexturePipelineState &state = currentState();
  if (state.vertex.addressMode[slot] != addressMode) {
    state.vertexSamplersDirty |= 1u << slot;
    state.vertex.addressMode[slot] = addressMode;
  }
  if (state.vertex.filterMode[slot] != filterMode) {
    state.vertexSamplersDirty |= 1u << slot;
    state.vertex.filterMode[slot] = filterMode;
  }
}
extern unsigned FUN_1428df0f0(unsigned);
extern unsigned FUN_1428df100(unsigned);
struct BSFaceCustomizationShader {
  unsigned char shaderData[0x118];
  unsigned currentTechnique, currentDecl;
  bool SetupTechnique(unsigned technique);
  bool FUN_142891db0(unsigned vertex, unsigned pixel, unsigned geometry,
                     unsigned flags);
};
// src: RTTI and BSShader virtual slot 2
bool BSFaceCustomizationShader::SetupTechnique(unsigned technique) {
  unsigned vertex = FUN_1428df0f0(technique);
  unsigned flags = FUN_1428df100(technique);
  bool success = FUN_142891db0(vertex, 0, 0, flags);
  if (success) {
    currentTechnique = technique;
    currentDecl = 0;
    {
      TextureResource *texture = DAT_146732c40[0];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 0, texture, view);
    }
    {
      TextureResource *texture = DAT_146732c40[1];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 1, texture, view);
    }
    {
      TextureResource *texture = DAT_146732c40[2];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 2, texture, view);
    }
    {
      TextureResource *texture = DAT_146732c40[3];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 3, texture, view);
    }
    {
      TextureResource *texture = DAT_146732c40[4];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 4, texture, view);
    }
    setVertexSampler(0, 0, 1);
    setVertexSampler(1, 0, 1);
    setVertexSampler(2, 0, 1);
    setVertexSampler(3, 0, 1);
    setVertexSampler(4, 0, 1);
  }
  return success;
}
}   // namespace f4m_142883b80

// @f4 0x142883f20
namespace f4m_142883f20 {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
        }
    }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct BSFaceCustomizationShader {
    void FUN_142883f20(uint32_t technique);
};

void FUN_142892020(BSFaceCustomizationShader* shader);

void BSFaceCustomizationShader::FUN_142883f20(uint32_t technique)
{
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.ModeC8() != 0) {
            state.Dirty() |= 0x10;
            state.ModeC8() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    StateOf(DAT_146a8cb20).ClearView(0);
    StateOf(DAT_146a8cb20).ClearView(1);
    StateOf(DAT_146a8cb20).ClearView(2);
    StateOf(DAT_146a8cb20).ClearView(3);
    FUN_142892020(this);
}
}   // namespace f4m_142883f20
