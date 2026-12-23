// src/f4staging/f4blk_142820000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x14282e190
namespace f4m_14282e190 {
namespace BSGraphics
{
    // src: PC_PDB_2019, DepthStencilStateSetDepthMode and AlphaBlendStateSetMode
    enum DepthStencilDepthMode
    {
        kDepthTestAndWrite = 3 // src: reasoned from the opaque decal depth state
    };

    enum AlphaBlendMode
    {
        kBlendDisabled = 0,
        kBlendDecals = 1,
        kBlendOpaqueDecals = 2
    }; // src: reasoned from the opaque decal passes

    struct RendererShadowState // src: PC_PDB_2019, RendererShadowState
    {
        uint32_t stateUpdateFlags; // src: reasoned from the state update bits
        std::aligned_storage<0xa4, 4>::type otherStateBeforeDepthMode;
        DepthStencilDepthMode depthMode;
        std::aligned_storage<0x14, 4>::type otherStateBeforeBlendMode;
        AlphaBlendMode blendMode;
    }; // src: reasoned layout from the state changes

    class Renderer // src: PC_PDB_2019, DepthStencilStateSetDepthMode
    {
    public:
        RendererShadowState& GetShadowState();
        void DepthStencilStateSetDepthMode(DepthStencilDepthMode mode);
        void AlphaBlendStateSetMode(AlphaBlendMode mode);

    private:
        std::aligned_storage<0x1b70, 8>::type rendererData; // src: reasoned from the shadow state placement
        RendererShadowState shadowState;
    };
}

extern BSGraphics::Renderer* DAT_1461ddc68;
extern __declspec(thread) BSGraphics::Renderer* DAT_146a8cb20;
extern uint8_t DAT_1438c50a7;

inline BSGraphics::RendererShadowState& BSGraphics::Renderer::GetShadowState() // src: reasoned name
{
    return DAT_146a8cb20 ? DAT_146a8cb20->shadowState : DAT_1461ddc68->shadowState;
}

inline void BSGraphics::Renderer::DepthStencilStateSetDepthMode(DepthStencilDepthMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.depthMode != mode)
    {
        state.stateUpdateFlags |= 4;
        state.depthMode = mode;
    }
}

inline void BSGraphics::Renderer::AlphaBlendStateSetMode(AlphaBlendMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.blendMode != mode)
    {
        state.stateUpdateFlags |= 8;
        state.blendMode = mode;
    }
}

// src: PC_PDB_2019, BSShaderAccumulator layout
class BSShaderAccumulator
{
public:
    void RenderOpaqueDecals();
    void RenderGeometryGroup(unsigned int group, bool active); // src: PC_PDB_2019 0x14282f110

private:
    std::aligned_storage<0x58, 8>::type alphaAccumulator;
    unsigned int uiSunPixelCount;
    bool bWaitingForSunQueury;
    float fPercentSunOccludedStored;
    std::aligned_storage<24, 8>::type pSunTests[3];
    bool b1stPerson;
    bool bZPrePass;
    struct NiColorA
    {
        float red, green, blue, alpha;
    } kSilhouetteColor;
    bool bRenderDecals;
};

extern BSGraphics::Renderer* DAT_1461ddc68;

// src: PC_PDB_2019 0x14282e190
void BSShaderAccumulator::RenderOpaqueDecals()
{
    using namespace BSGraphics;

    if (bRenderDecals)
    {
        DAT_1461ddc68->DepthStencilStateSetDepthMode(kDepthTestAndWrite);
        DAT_1461ddc68->AlphaBlendStateSetMode(DAT_1438c50a7 ? kBlendOpaqueDecals : kBlendDisabled);
        RenderGeometryGroup(2, false);

        DAT_1461ddc68->AlphaBlendStateSetMode(DAT_1438c50a7 ? kBlendDecals : kBlendDisabled);
        RenderGeometryGroup(3, false);

        DAT_1461ddc68->DepthStencilStateSetDepthMode(kDepthTestAndWrite);
        DAT_1461ddc68->AlphaBlendStateSetMode(kBlendDisabled);
    }
}
}   // namespace f4m_14282e190

// @f4 0x14282e300
namespace f4m_14282e300 {
class BSDFPrePassShader;
class BSShaderAccumulator;
namespace BSGraphics {
enum DepthStencilDepthMode {};
}
class BSDFPrePassShader {
public:
    static void SetDefaultZMode(BSGraphics::DepthStencilDepthMode);
};
class BSShaderAccumulator {
public:
    void RenderBlendedDecals();
    void RenderGeometryGroup(unsigned int, bool);
};

extern char DAT_1438c50a7;
extern int64_t DAT_1461ddc68;
extern __declspec(thread) int64_t DAT_146a8cb20;

// src: PC_PDB_2019 0x14282e300
void BSShaderAccumulator::RenderBlendedDecals()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    int v3;

    if (self[0xc4] != (uint8_t)0x0) {
        v1 = (DAT_146a8cb20 != 0) ? DAT_146a8cb20 + 0x1b70 : DAT_1461ddc68 + 0x1b70;
        if (*(int *)(v1 + 0xa8) != 1) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 4;
            *(uint32_t *)(v1 + 0xa8) = 1;
        }
        BSDFPrePassShader::SetDefaultZMode((BSGraphics::DepthStencilDepthMode)(1));
        v3 = DAT_1438c50a7 != '\0';
        v1 = (DAT_146a8cb20 != 0) ? DAT_146a8cb20 + 0x1b70 : DAT_1461ddc68 + 0x1b70;
        if (*(uint32_t *)(v1 + 0xc0) != (uint32_t)v3) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 8;
            *(uint32_t *)(v1 + 0xc0) = (uint32_t)v3;
        }
        ((BSShaderAccumulator *)(self))->RenderGeometryGroup(4, true);
        v1 = (DAT_146a8cb20 != 0) ? DAT_146a8cb20 + 0x1b70 : DAT_1461ddc68 + 0x1b70;
        if (*(int *)(v1 + 0xa8) != 3) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 4;
            *(uint32_t *)(v1 + 0xa8) = 3;
        }
        BSDFPrePassShader::SetDefaultZMode((BSGraphics::DepthStencilDepthMode)(3));
        v1 = (DAT_146a8cb20 != 0) ? DAT_146a8cb20 + 0x1b70 : DAT_1461ddc68 + 0x1b70;
        if (*(int *)(v1 + 0xc0) != 0) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 8;
            *(uint32_t *)(v1 + 0xc0) = 0;
        }
        v1 = (DAT_146a8cb20 != 0) ? DAT_146a8cb20 + 0x1b70 : DAT_1461ddc68 + 0x1b70;
        if (*(int *)(v1 + 0xc8) != 0) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 0x10;
            *(uint32_t *)(v1 + 0xc8) = 0;
        }
    }
    return;
}
}   // namespace f4m_14282e300

// @f4 0x14282e460
namespace f4m_14282e460 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14282eef0();

void FUN_14282e460(void)
{
    FUN_14282eef0();
    return;
}
}   // namespace f4m_14282e460

// @f4 0x14282e470
namespace f4m_14282e470 {
// BSShaderAccumulator::FinishAccumulating_ShadowMapOrMask
// src: PDB 1.10.155 0x14282e470

struct BSBatchRenderer {
    void RenderBatches(int a1, bool a2, unsigned int a3);
    static void EndPass();

    unsigned char pad00[0x2E8];
    unsigned int unk_2E8;
};

struct BSShaderAccumulator;

extern void FUN_1427d7000(BSShaderAccumulator* accumulator);

struct BSShaderAccumulator {
    void RenderGeometryGroup(unsigned int group, bool flag);

    unsigned char pad00[0x10];
    void* unk_10;
    unsigned char pad18[0xB0];
    BSBatchRenderer renderer;
};

void FUN_14282e470(BSShaderAccumulator* self)
{
    if (!self->unk_10)
        return;

    FUN_1427d7000(self);

    BSBatchRenderer* renderer = &self->renderer;
    if (renderer) {
        if (renderer->unk_2E8 != 0xFFFF)
            renderer->RenderBatches(1, false, 0xFFFFFFFF);
    }

    BSBatchRenderer::EndPass();
    self->RenderGeometryGroup(9, false);
}
}   // namespace f4m_14282e470

// @f4 0x14282e4e0
namespace f4m_14282e4e0 {
extern bool DAT_1438c50a6;
struct Object_14282e6b0 {
    char pad00[0x4a0];
    void* child;  // 4A0
};
void FUN_14282f110(Object_14282e6b0* object, uint32_t a, uint32_t b);

// When the object has its +0x10 data, runs FUN_14282f110 for 0 and 1 with the flag at 0x1438c50a6 cleared.
void FUN_14282e4e0(Object_14282e6b0* object)
{
    if (*reinterpret_cast<void**>(object->pad00 + 0x10)) {
        DAT_1438c50a6 = false;
        FUN_14282f110(object, 0, 0);
        FUN_14282f110(object, 1, 0);
        DAT_1438c50a6 = true;
    }
}
}   // namespace f4m_14282e4e0

// @f4 0x14282e530
namespace f4m_14282e530 {
struct FlagObject_14282e5f0;
struct Manager_14282e5f0;

struct Object_14282e530
{
    uint8_t unk00[0x4a0];
    void* unk4a0;                 
    void* unk4a8;                 
};
void FUN_1427d63c0(uint32_t);
void FUN_14282f110(Manager_14282e5f0*,uint32_t,uint32_t);
void FUN_142880830(void*,uint32_t);
void FUN_1428808f0(FlagObject_14282e5f0*,uint32_t);
void FUN_14282ef70(Manager_14282e5f0*,uint32_t,uint32_t,uint32_t);

void FUN_14282e530(Object_14282e530* self)
{
    FUN_1427d63c0(0x23);
    FUN_14282f110((Manager_14282e5f0*)self, 0x10, 0);

    if (self->unk4a0)
        FUN_142880830(self->unk4a0, 0xd);

    FUN_1427d63c0(0x21);

    void* obj = self->unk4a8;
    if (obj)
    {
        if ((*(uint8_t*)((uint8_t*)obj + 0x20) & 1) > 0u)
        {
            FUN_1428808f0((FlagObject_14282e5f0*)obj, 0);
        }
        else
        {
            for (uint32_t i = 0; i < 0xd; ++i)
                FUN_14282ef70((Manager_14282e5f0*)self, i, 0, 0x11);
        }
    }

    void* obj2 = self->unk4a8;
    if (obj2)
        FUN_142880830(obj2, 0xd);
}
}   // namespace f4m_14282e530

// @f4 0x14282e5f0
namespace f4m_14282e5f0 {
struct Manager_14282e5f0 {
    uint8_t unk00[0x4a0];
    void* unk4a0;
    void* unk4a8;
};

struct FlagObject_14282e5f0 {
    uint8_t unk00[0x20];
    uint32_t flags;
};

void FUN_1427d63c0(uint32_t index);
void FUN_14282f110(Manager_14282e5f0* manager, uint32_t count, uint32_t flags);
void FUN_142880830(void* object, uint32_t value);
void FUN_1428808f0(FlagObject_14282e5f0* object, uint32_t value);
void FUN_14282ef70(Manager_14282e5f0* manager, uint32_t index, uint32_t flags, uint32_t count);

void FUN_14282e5f0(Manager_14282e5f0* manager)
{
    FUN_1427d63c0(0x23);
    FUN_14282f110(manager, 0x10, 0);

    if (manager->unk4a0)
        FUN_142880830(manager->unk4a0, 0xd);

    FUN_1427d63c0(0x22);

    FlagObject_14282e5f0* flagObject = (FlagObject_14282e5f0*)manager->unk4a8;
    if (flagObject)
    {
        if ((flagObject->flags & 1) > 0)
            FUN_1428808f0(flagObject, 0);
        else
        {
            for (uint32_t index = 0; index < 0xd; ++index)
                FUN_14282ef70(manager, index, 0, 0x11);
        }
    }

    if (manager->unk4a8)
        FUN_142880830(manager->unk4a8, 0xd);
}
}   // namespace f4m_14282e5f0

// @f4 0x14282e6b0
namespace f4m_14282e6b0 {
struct Object_14282e6b0 {
    char pad00[0x4a0];
    void* child;  // 4A0
};
void FUN_14282f110(Object_14282e6b0* object, uint32_t a, uint32_t b);
void FUN_142880830(void* child, uint32_t code);

// Runs FUN_14282f110(16, 0), then FUN_142880830(13) on the child at +0x4a0.
void FUN_14282e6b0(Object_14282e6b0* object)
{
    FUN_14282f110(object, 0x10, 0);
    if (object->child) {
        FUN_142880830(object->child, 0xD);
    }
}
}   // namespace f4m_14282e6b0

// @f4 0x14282e6f0
namespace f4m_14282e6f0 {
struct Sub_14282e6f0
{
    uint8_t pad000[0x2e8];
    uint32_t idA;               // 0x2e8
    uint8_t pad2ec[0x330 - 0x2ec];
    uint32_t idB;               // 0x330
};

struct Owner_14282e6f0
{
    uint8_t pad00[0x10];
    void* active;               // 0x10
    uint8_t pad18[0xc8 - 0x18];
    Sub_14282e6f0 sub;          // 0xc8

    void FUN_14282e6f0();
};

void FUN_1427d7000(Owner_14282e6f0* self);
void FUN_14287f380(Sub_14282e6f0* sub, uint32_t a, uint32_t b, uint32_t c);
void FUN_14287fbb0();
void FUN_14282f110(Owner_14282e6f0* self, uint32_t a, uint32_t b);

void Owner_14282e6f0::FUN_14282e6f0()
{
    if (active)
    {
        FUN_1427d7000(this);
        Sub_14282e6f0* p = &sub;
        if (p && p->idA != 0xffff)
            FUN_14287f380(p, 1, 0, 0xffffffffu);
        FUN_14287fbb0();
        FUN_1427d7000(this);
        if (p && p->idB != 0xffff)
            FUN_14287f380(p, 10, 0, 0xffffffffu);
        FUN_14287fbb0();
        FUN_14282f110(this, 9, 0);
    }
}
}   // namespace f4m_14282e6f0

// @f4 0x14282e790
namespace f4m_14282e790 {
// Does nothing (an empty override or callback).
void FUN_14282e790()
{
}
}   // namespace f4m_14282e790

// @f4 0x14282e7a0
namespace f4m_14282e7a0 {
struct Node_14282e7a0 {
    Node_14282e7a0* next;    
    uint64_t unk08;          
    void* unk10;             
};

struct Owner_14282e7a0 {
    uint8_t unk00[0x18];     
    Node_14282e7a0* head;    
    void* unk20;             
    uint32_t count;          
};

extern "C" void FUN_141bb7480(void* container, void* node);

void FUN_14282e7a0(Owner_14282e7a0* owner)
{
    Node_14282e7a0* next = owner->head;
    while (next)
    {
        Node_14282e7a0* node = next;
        next = next->next;
        node->unk10 = 0;
        FUN_141bb7480(&owner->count, node);
    }
    owner->count = 0;
    owner->head = 0;
    owner->unk20 = 0;
}
}   // namespace f4m_14282e7a0

// @f4 0x14282e800
namespace f4m_14282e800 {
struct Inner_14282e800 {
    char pad00[0x1c];
    uint32_t value;  // 1C
};
struct Object_14282e800 {
    char pad00[0x448];
    Inner_14282e800* inner;  // 448
};

// Returns the value at +0x1c of the object at +0x448.
uint32_t FUN_14282e800(Object_14282e800* object)
{
    return object->inner->value;
}
}   // namespace f4m_14282e800

// @f4 0x14282e820
namespace f4m_14282e820 {
struct RenderPassState {
    unsigned int dirty;
    unsigned char renderBindings[0xa4];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned int rasterState;
    unsigned int cullMode;
    unsigned int depthBias;
    unsigned int rasterOptions;
    unsigned int blendMode;
    unsigned int blendOptions;
    unsigned int writeMode;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* DAT_146a8cb20;
extern RenderPassContext* DAT_1461ddc68;

inline RenderPassState& CurrentPassState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
extern RenderTargetManager DAT_14384fd30;
extern char DAT_146541ef0;
extern char DAT_1461e0900;
extern bool DAT_146733408;
extern bool DAT_146733409;

class NiCamera;
class BSShaderAccumulator;

struct NiColorA {
    float r, g, b, a;
};
extern NiColorA DAT_146723050;
extern unsigned int DAT_146723060;

struct GeometryGroupList {
    unsigned char listData[0x1c];
    int count;
};

struct GeometryGroupSet {
    unsigned char setData[0x1c];
    unsigned int count;
};

extern void FUN_141d318b0(void *self, int aIndex, int aRenderTarget, int aMode);
extern void FUN_141d31ac0(void *self);
extern void FUN_141d215c0(void *self, class NiCamera const * apCamera, bool aAddJitter, float aDepthNear, float aDepthFar);
extern void FUN_14282f110(BSShaderAccumulator *self, unsigned int auiGeometryGroup, bool abAlphaPass);
extern void FUN_1428806f0(void *self, int aiShader);
extern void FUN_141d0b770(void *self, float r, float g, float b, float a);
extern void FUN_141d0b760(void *self);
extern void FUN_1427d7000(class BSShaderAccumulator * apAccum);
extern void FUN_141d0b800(void *self);

class BSShaderAccumulator {
public:
    unsigned char accumulatorHeader[0x10];
    NiCamera* camera;
    unsigned char accumulatorData[0x448 - 0x18];
    GeometryGroupSet* pGeometryGroups;
    GeometryGroupList* pBatchRenderer;

    bool RenderNormals(NiCamera* ap1stPersonCamera, float af1stPersonNear, float af1stPersonFar, float afNear, float afFar);
};

// src: PC_PDB_2019 0x14282e820
bool BSShaderAccumulator::RenderNormals(NiCamera* ap1stPersonCamera, float af1stPersonNear, float af1stPersonFar, float afNear, float afFar)
{
    if ((DAT_146723060 & 1) == 0) {
        DAT_146723060 |= 1;
        DAT_146723050.r = 0.5f;
        DAT_146723050.g = 0.5f;
        DAT_146723050.b = 0.0f;
        DAT_146723050.a = 0.0f;
    }
    bool bSetClearColor = false;
    bool bRenderedFirstPerson = false;
    {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 2) {
            state.dirty |= 16;
            state.writeMode = 2;
        }
    }
    if (DAT_146733408 && pBatchRenderer->count > 0) {
        FUN_141d318b0(&DAT_14384fd30, 0, 14, 3);
        FUN_141d31ac0(&DAT_14384fd30);
        FUN_141d215c0(&DAT_146541ef0, ap1stPersonCamera, false, af1stPersonNear, af1stPersonFar);
        FUN_14282f110(this, 6, false);
        bRenderedFirstPerson = true;
    }
    FUN_1428806f0(pBatchRenderer, 13);
    if (pGeometryGroups->count > 0) {
        DAT_146733409 = true;
        if (!bRenderedFirstPerson) {
            if (!DAT_146733408) {
                FUN_141d0b770(&DAT_1461e0900, 0.5f, 0.5f, 0.0f, 0.0f);
                bSetClearColor = true;
            }
            FUN_141d318b0(&DAT_14384fd30, 0, 14, DAT_146733408 ? 3 : 0);
            FUN_141d31ac0(&DAT_14384fd30);
            FUN_141d0b760(&DAT_1461e0900);
            DAT_146733408 = true;
            FUN_141d215c0(&DAT_146541ef0, camera, false, afNear, afFar);
        }
        FUN_1427d7000(this);
        FUN_14282f110(this, 5, false);
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 1) {
            state.dirty |= 16;
            state.writeMode = 1;
        }
    }
    if (bSetClearColor)
        FUN_141d0b800(&DAT_1461e0900);
    return false;
}
}   // namespace f4m_14282e820

// @f4 0x14282ead0
namespace f4m_14282ead0 {
struct Object14282ead0 {
    char pad000[0x420];
    void* slots[1];    // 420
    void FUN_14282ead0(int32_t index, bool on);
};

void FUN_142880830(void* slot, uint32_t id);
void FUN_1428806f0(void* slot, uint32_t id);

void Object14282ead0::FUN_14282ead0(int32_t index, bool on)
{
    void* s = slots[index];
    if (s) {
        if (on)
            FUN_142880830(s, 0xd);
        else
            FUN_1428806f0(s, 0xd);
    }
}
}   // namespace f4m_14282ead0

// @f4 0x14282eb00
namespace f4m_14282eb00 {
struct Object_14282eb00 {
    char pad00[0x10];
    void* source;   // 10
    char pad18[0x39];
    bool flag;      // 51
    char pad52[0x76];
    char member[1]; // C8
};
void* FUN_142881150(void* member, void* a, void* b, void* source, bool flag);

// Calls FUN_142881150 on the member at +0xc8 with the source (+0x10) and flag (+0x51).
void* FUN_14282eb00(Object_14282eb00* object, void* a, void* b)
{
    return FUN_142881150(object->member, a, b, object->source, object->flag);
}
}   // namespace f4m_14282eb00

// @f4 0x14282eb30
namespace f4m_14282eb30 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void FUN_142881290(void*);

void FUN_14282eb30(Object* apArg1)
{
    FUN_142881290(&apArg1->mc8);
}
}   // namespace f4m_14282eb30

// @f4 0x14282eb50
namespace f4m_14282eb50 {
extern __declspec(thread) int DAT_146a8d564;

bool FUN_14282eb50()
{
    return DAT_146a8d564 > 0;
}
}   // namespace f4m_14282eb50

// @f4 0x14282eb80
namespace f4m_14282eb80 {
extern __declspec(thread) bool DAT_146a8d560;  // a per-thread flag in .tls (offset 0x1560)

// Returns this thread's flag at .tls offset 0x1560.
bool FUN_14282eb80()
{
    return DAT_146a8d560;
}
}   // namespace f4m_14282eb80

// @f4 0x14282ed50
namespace f4m_14282ed50 {
// One tracked metric source.  src: reasoned from the field layout and the writer at 0x14282f240.
struct MetricSlot {
    void* source;     // +0x00: object the value is sampled from
    float value;      // +0x08: last sampled value
    uint32_t count;   // +0x0c: sample count
    uint32_t retries; // +0x10: number of failed refreshes
    uint8_t pending;  // +0x14: needs a refresh
};

// Aggregates the per-source metrics into the object's summary fields.
struct MetricTracker {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    uint32_t minCount;    // +0x58
    uint8_t dirty;        // +0x5c
    float maxValue;       // +0x60
    MetricSlot slots[3];  // +0x68
};

void FUN_14282f240(MetricTracker* self, uint32_t index);

void FUN_14282ed50(MetricTracker* self)
{
    uint32_t minCount = 0x7fffffff;
    float maxValue = 0.0f;
    bool allClear = true;

    for (int i = 0; i < 3; ++i) {
        MetricSlot& slot = self->slots[i];
        if (slot.pending) {
            FUN_14282f240(self, i);
            if (slot.pending) {
                ++slot.retries;
                self->dirty = 1;
                allClear = false;
            }
        }
        float value = slot.value;
        if (value > 0.0f || slot.count > 0u) {
            if (slot.count < minCount) {
                minCount = slot.count;
            }
            if (value > maxValue) {
                maxValue = value;
            }
        }
    }

    if (allClear) {
        self->maxValue = maxValue;
        self->dirty = 0;
        if (minCount < 10u) {
            self->maxValue = 1.0f;
        }
        self->minCount = minCount;
        for (int i = 0; i < 3; ++i) {
            self->slots[i].value = 0.0f;
            self->slots[i].count = 0;
        }
    }
}
}   // namespace f4m_14282ed50

// @f4 0x14282ee40
namespace f4m_14282ee40 {
extern int DAT_1461e0900;

void FUN_141d11c50(void* manager, void* handle);

struct HandleSlot_14282ee40 {
    void* handle;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t flag;
    uint8_t unk15;
    uint16_t unk16;
};

struct HandleOwner_14282ee40 {
    uint8_t unk00[0x68];
    HandleSlot_14282ee40 slots[3];
};

void FUN_14282ee40(HandleOwner_14282ee40* owner)
{
    for (int i = 0; i < 3; ++i)
    {
        HandleSlot_14282ee40* slot = &owner->slots[i];
        if (slot->handle != 0)
        {
            FUN_141d11c50(&DAT_1461e0900, slot->handle);
            slot->handle = 0;
            slot->flag = 0;
        }
    }
    owner->unk00[0x5c] = 0;
}
}   // namespace f4m_14282ee40

// @f4 0x14282eeb0
namespace f4m_14282eeb0 {
struct Object_14282eeb0 {
    char pad00[0xc8];
    char member[1];  // C8
};
void FUN_14287eb60(void* member, void* a, void* b, void* c);

// Calls FUN_14287eb60 on the member at +0xc8 with kind 9.
void FUN_14282eeb0(Object_14282eeb0* object)
{
    FUN_14287eb60(object->member, reinterpret_cast<void*>(9), 0, 0);
}
}   // namespace f4m_14282eeb0

// @f4 0x14282eed0
namespace f4m_14282eed0 {
struct Object_14282eed0 {
    char pad00[0xc8];
    char member[1];  // C8
};
void FUN_14287eb60(void* member, void* a, void* b, void* c);

// Calls FUN_14287eb60 on the member at +0xc8 with three null arguments.
void FUN_14282eed0(Object_14282eed0* object)
{
    FUN_14287eb60(object->member, 0, 0, 0);
}
}   // namespace f4m_14282eed0

// @f4 0x14282eef0
namespace f4m_14282eef0 {
struct BatchPass_14282eef0
{
    uint32_t firstGroup;
    uint32_t unk04;
};

// src: PC_PDB_2019 0x14287f380
class BSBatchRenderer
{
public:
    void RenderBatches(int pass, bool alphaTest, unsigned int groupMask);  // src: PC_PDB_2019 0x14287f380
    static void EndPass();  // src: PC_PDB_2019 0x14287fbb0

    uint8_t pad000[0x2E0];
    BatchPass_14282eef0 passes[13];
    uint8_t pad348[0x480 - 0x348];
};

// src: RTTI
class BSShaderAccumulator;

void FUN_1427d7000(BSShaderAccumulator* accumulator);

// src: RTTI
class BSShaderAccumulator
{
public:
    void RenderAllBatches();

    uint8_t pad000[0xC8];
    BSBatchRenderer BatchRenderer;
};

// src: PC_PDB_2019 0x14282eef0
void BSShaderAccumulator::RenderAllBatches()
{
    for (unsigned int pass = 0; pass < 13; ++pass)
    {
        FUN_1427d7000(this);
        BSBatchRenderer* renderer = &BatchRenderer;
        if (renderer && renderer->passes[pass].firstGroup != 0xFFFF)
        {
            renderer->RenderBatches(pass, false, 0xFFFFFFFF);
        }
        BSBatchRenderer::EndPass();
    }
}
}   // namespace f4m_14282eef0

// @f4 0x14282ef70
namespace f4m_14282ef70 {
struct PassSlot {
    uint32_t id;
    uint32_t unk04;
};

struct PassData {
    uint8_t unk00[0x2e0];
    PassSlot slots[0xe];
    bool active;
};

struct PassHolder {
    PassData* data;
};

struct Renderer;
void FUN_1427d7000(Renderer* renderer);
void FUN_14287f380(PassData* data, uint32_t index, bool flag, int32_t slot);
void FUN_1428806f0(PassHolder* holder, uint32_t index);
void FUN_14287fbb0();

struct Renderer {
    void FUN_14282ef70(uint32_t index, bool flag, int32_t slot);

    uint8_t unk00[0xc8];
    PassData defaultData;
    uint8_t unk_pad[0x420 - 0xc8 - sizeof(PassData)];
    PassHolder* holders[8];
};

// Runs a render pass on the default or slot data, then flushes.
void Renderer::FUN_14282ef70(uint32_t index, bool flag, int32_t slot) {
    FUN_1427d7000(this);
    PassHolder* holder = 0;
    PassData* data = &defaultData;
    if (slot > -1) {
        holder = holders[slot];
        data = holder->data;
    }
    if (data && data->slots[index].id != 0xffff) {
        FUN_14287f380(data, index, flag, slot);
    }
    if (holder && data && data->active) {
        FUN_1428806f0(holder, index);
    }
    FUN_14287fbb0();
}
}   // namespace f4m_14282ef70
