// src/f4staging/f4blk_142880000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x14288b7c0
namespace f4m_14288b7c0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_14288bba0(Object* object, uint32_t count, uint32_t flags);

Object* FUN_14288b7c0(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_14288bba0(object, count, flags);
    return object;
}
}   // namespace f4m_14288b7c0

// @f4 0x14288b810
namespace f4m_14288b810 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_14288bba0(Object* object, uint32_t count, uint32_t flags);

Object* FUN_14288b810(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_14288bba0(object, count, flags);
    return object;
}
}   // namespace f4m_14288b810

// @f4 0x14288b860
namespace f4m_14288b860 {
void FUN_14288b910(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_14288b860(void* apArg1)
{
    FUN_14288b910(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14288b860

// @f4 0x14288b880
namespace f4m_14288b880 {
void FUN_14288b910(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_14288b880(void* apArg1)
{
    FUN_14288b910(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14288b880

// @f4 0x14288b8b0
namespace f4m_14288b8b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_14288ae20(void*, int);

void* FUN_14288b8b0(void* apArg1, int apArg2)
{
    FUN_14288ae20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_14288b8b0

// @f4 0x14288b910
namespace f4m_14288b910 {
// src: PDB 1.10.155  --  BSTArray<BSCullingGroup,BSScrapArrayAllocator>::Clear

class BSCuller {};
struct CullingJob { struct SubGroup {}; };

struct BSCullingGroup {
    struct CullerArenaAlloc {};
    void Cleanup(bool first, bool second);
};

template <class T, class Alloc, int Index>
struct BSTObjectArena {
    ~BSTObjectArena();
};

struct BSScrapArrayAllocator {
    void Deallocate();
    void* heap;
};

struct CullingArray : BSScrapArrayAllocator {
    BSCullingGroup* data;
    unsigned int capacity;
    unsigned int reserved;
    unsigned int size;
};

void FUN_14288b910(CullingArray* self, bool release)
{
    if (self->data) {
        BSCullingGroup* elem = self->data;
        unsigned int n = self->size;
        if (n) {
            unsigned __int64 count = n;
            do {
                elem->Cleanup(true, true);
                ((BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>*)((char*)elem + 0x118))->~BSTObjectArena();
                ((BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>*)((char*)elem + 0xd8))->~BSTObjectArena();
                ((BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>*)((char*)elem + 0x98))->~BSTObjectArena();
                ((BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>*)((char*)elem + 0x60))->~BSTObjectArena();
                elem = (BSCullingGroup*)((char*)elem + 0x170);
            } while (--count);
        }
        if (release)
            self->Deallocate();
        self->size = 0;
    }
}
}   // namespace f4m_14288b910

// @f4 0x14288b9c0
namespace f4m_14288b9c0 {
struct Sub_14288b9c0 {
    uint64_t f00;
    uint64_t* f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    uint32_t unk34;

    Sub_14288b9c0() : f00(0), f08(&f00), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};

struct Elem_14288b9c0 {
    uint64_t unk00[12];
    Sub_14288b9c0 s0;
    Sub_14288b9c0 s1;
    uint64_t fd0;
    Sub_14288b9c0 s2;
    uint64_t f110;
    Sub_14288b9c0 s3;
    uint64_t f150;
    uint64_t f158;
    uint64_t f160;
    uint16_t f168;
    uint8_t f16a;
    uint8_t unk16b[5];

    Elem_14288b9c0() : fd0(0), f110(0), f150(0), f158(0), f160(0), f168(0), f16a(0) {}
};

struct Arr_14288b9c0 {
    uint64_t unk0;
    Elem_14288b9c0* data;
};

void FUN_14288b9c0(Arr_14288b9c0* arr, uint32_t start, uint32_t count) {
    Elem_14288b9c0* p = arr->data + start;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            new (p) Elem_14288b9c0();
        }
    }
}
}   // namespace f4m_14288b9c0

// @f4 0x14288bad0
namespace f4m_14288bad0 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

struct CullingQueueState {
    void* firstBlock;
    void** nextBlockLink;
    void* lastBlock;
    void* writeCursor;
    void* writeEnd;
    void* readCursor;
    unsigned count;
};

struct SmallRecordQueue : CullingQueueState {
    void FUN_14064ac70() throw();
    ~SmallRecordQueue() { FUN_14064ac70(); }
};

struct LargeRecordQueue : CullingQueueState {
    void FUN_14064ad60() throw();
    ~LargeRecordQueue() { FUN_14064ad60(); }
};

struct CullingBatch {
    LargeRecordQueue queue;
    void* current;
};

class BSCullingGroup {
    unsigned char cullingData[0x60];
    SmallRecordQueue smallRecords;
    CullingBatch firstPrimary;
    CullingBatch secondPrimary;
    CullingBatch secondary;
    void* firstPending;
    void* lastPending;
    unsigned short state;
    bool active;
    void FUN_141ccd6b0(bool clearPrimary, bool clearSecondary) throw();
public:
    ~BSCullingGroup() { FUN_141ccd6b0(true, true); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14288bad0
void BSTArray<BSCullingGroup, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSCullingGroup* next = static_cast<BSCullingGroup*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BSCullingGroup();
}
}   // namespace f4m_14288bad0

// @f4 0x14288bb50
namespace f4m_14288bb50 {
class NiRTTI;
class BSCubeMapCamera;
extern const NiRTTI DAT_146732ce0;

// src: RTTI identifies the receiver of FUN_14288bb50. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSCubeMapCamera_GetRTTI(const BSCubeMapCamera*)
{
    return &DAT_146732ce0;
}
}   // namespace f4m_14288bb50

// @f4 0x14288bb60
namespace f4m_14288bb60 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14288bb60(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14288bb60(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 368);
}
}   // namespace f4m_14288bb60

// @f4 0x14288bba0
namespace f4m_14288bba0 {
class ScrapArray_14288bba0 : public BSScrapArrayAllocator
{
public:
    bool FUN_14288bba0(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void FUN_14288b9c0(ScrapArray_14288bba0* self, uint32_t first, uint32_t count);

bool ScrapArray_14288bba0::FUN_14288bba0(uint32_t minCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = FUN_141b10d50(&base, functor, minCount > count ? minCount : count, 0x170);
    if (ok && count) {
        FUN_14288b9c0(this, 0, count);
        base.size = count;
    }
    return ok;
}
}   // namespace f4m_14288bba0

// @f4 0x14288bc50
namespace f4m_14288bc50 {
extern "C" void FUN_142890c10(void* self, const char* name);
extern "C" void* DAT_143099dd8;
extern "C" void* DAT_143099e48;
extern "C" void* DAT_146732cf0;

struct BSWaterShader_14288bc50 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    uint32_t unk18;
};

extern "C" BSWaterShader_14288bc50* FUN_14288bc50(BSWaterShader_14288bc50* self)
{
    FUN_142890c10(self, "Water");
    self->vtable = &DAT_143099dd8;
    self->unk18 = 0xA;
    self->vtable10 = &DAT_143099e48;
    DAT_146732cf0 = self;
    return self;
}
}   // namespace f4m_14288bc50

// @f4 0x14288bcd0
namespace f4m_14288bcd0 {
struct WaterRenderState {
    unsigned dirty, stageMasks[4], vertexViewsDirty;
    char pipelineData[0xa8 - 0x18];
    unsigned depthMode, stencilMode, stencilState, stencilReference;
    unsigned rasterState, cullMode, depthBias, rasterOptions;
    unsigned blendMode, blendOptions, writeMode;
    char textureState[0x3e0 - 0xd4];
    void *vertexViews[16];
};
struct WaterRenderContext {
    char rendererData[0x1b70];
    WaterRenderState state;
};
extern __declspec(thread) WaterRenderContext *DAT_146a8cb20;
extern WaterRenderContext *DAT_1461ddc68;

static inline WaterRenderState &currentState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
static inline void clearTexture(unsigned slot) {
    WaterRenderState &state = currentState();
    if (state.vertexViews[slot]) {
        state.vertexViewsDirty |= 1u << slot;
        state.vertexViews[slot] = 0;
    }
}
static inline void resetBlend() {
    WaterRenderState &state = currentState();
    if (state.blendMode != 0) {
        state.dirty |= 16;
        state.blendMode = 0;
    }
}
static inline void resetWriteMode() {
    WaterRenderState &state = currentState();
    if (state.writeMode != 1) {
        state.dirty |= 16;
        state.writeMode = 1;
    }
}
static inline unsigned specularLights(unsigned pass) {
    unsigned mode = (pass >> 13) & 15;
    return mode < 8 ? mode : 0;
}
enum WaterPassFlags {
    Reflection = 4, Depth = 16, Va = 128, ScreenSpaceReflection = 512
};

struct BSWaterShader {
    char shaderState[0x114];
    unsigned technique;
    virtual void RestoreTechnique(unsigned pass);
};
extern void FUN_142892020(BSWaterShader *);

// src: RTTI BSWaterShader, slot 3 of BSShader
void BSWaterShader::RestoreTechnique(unsigned pass) {
    unsigned techniqueMode = (pass >> 13) & 15;
    WaterRenderState &raster = currentState();
    if (raster.cullMode != 1) {
        raster.dirty |= 8;
        raster.cullMode = 1;
    }
    WaterRenderState &stencil = currentState();
    if (stencil.stencilMode != 0 || stencil.stencilReference != 255) {
        stencil.dirty |= 4;
        stencil.stencilMode = 0;
        stencil.stencilReference = 255;
    }
    unsigned specular = specularLights(pass);
    if (specular != 0)
        resetBlend();
    if (techniqueMode == 12) {
        resetWriteMode();
        resetBlend();
    } else if (techniqueMode == 9 || techniqueMode == 10) {
        WaterRenderState &depth = currentState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if (technique & Reflection) {
        clearTexture(0);
        clearTexture(3);
        clearTexture(9);
        clearTexture(10);
    } else if (technique & ScreenSpaceReflection) {
        resetBlend();
        resetWriteMode();
    }
    bool clearDepthTexture = !(pass & Reflection) && (pass & ScreenSpaceReflection);
    if (((technique & Depth) && (technique & ~static_cast<unsigned>(Va))) || clearDepthTexture)
        clearTexture(7);
    FUN_142892020(this);
}
}   // namespace f4m_14288bcd0
