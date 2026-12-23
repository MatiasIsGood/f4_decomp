// src/f4staging/f4blk_1427c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427cf290
namespace f4m_1427cf290 {
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;

extern const float DAT_142c48d60;
extern uint8_t DAT_1461e0900;
extern void* DAT_1467331b0;

// Switches the thread's allocation context for one scope.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    int32_t saved;
};

// A property attached to the geometry.
struct GeometryProperty {
    bool GetFlag(uint32_t bit) const { return (flags >> bit) & 1; }

    uint8_t unknown00[0x28];
    uint16_t flags;
};

// The geometry being drawn.
struct Geometry {
    uint8_t unknown000[0x130];
    GeometryProperty* property;
};

// The node that fades the object in and out.
struct FadeNode {
    uint8_t unknown000[0x1a0];
    float currentFade;
};

// The material of the shader property.
struct LightingMaterial {
    uint8_t unknown00[0x80];
    float alpha;
};

// One render pass.
struct RenderPass {
    void* commands;
    uint8_t unknown08[0x44];
    uint8_t accumulationHint;
};

// The list of render passes a property builds.
struct RenderPassList {
    void* head;
};

void FUN_1427bba60(RenderPassList* passes);
RenderPass* FUN_1427bbb70(RenderPassList* passes, void* shader, void* property, Geometry* geometry, uint32_t technique,
                          uint8_t hint, void* light0, void* light1, void* light2, void* light3);
void FUN_141d14910(void* renderer, void* commands);
void FUN_140021bd0(void* commands);
void* FUN_1428bbb10(void* shader, RenderPass* pass);

typedef uint32_t (*GetTechniqueCall)(void* property);

// A lighting shader property.  src: RTTI (BSLightingShaderProperty)
struct BSLightingShaderProperty {
    RenderPassList* FUN_1427cf290(Geometry* geometry, uint32_t renderMode, void* accumulator);

    void** vtable;
    uint8_t unknown08[0x24];
    uint32_t lastRenderState;
    uint64_t flags;
    RenderPassList passes;
    uint64_t unknown40;
    FadeNode* fadeNode;
    uint64_t unknown50;
    LightingMaterial* material;
};

// Builds the property's render pass for one render mode, or returns none when the object is hidden.
RenderPassList* BSLightingShaderProperty::FUN_1427cf290(Geometry* geometry, uint32_t renderMode, void* accumulator)
{
    MemoryContextScope context(28);
    RenderPassList* result = 0;
    GeometryProperty* property = geometry->property;
    float fade = fadeNode->currentFade * material->alpha;
    if (!(flags & 0x8002) && !(property && (property->flags & 1)) && fade >= DAT_142c48d60) {
        uint32_t state = renderMode << 8;
        if (lastRenderState != state) {
            lastRenderState = state;
            FUN_1427bba60(&passes);
            uint32_t technique = reinterpret_cast<GetTechniqueCall>(vtable[0x1e8 / 8])(this);
            if (property && property->GetFlag(9)) {
                technique |= 0x80;
            }
            if (renderMode != 0x25 && (flags & 0x4000)) {
                technique |= 0x80000;
            } else {
                technique |= 0x2000000;
            }
            RenderPass* pass = FUN_1427bbb70(&passes, DAT_1467331b0, this, geometry, technique, 0, 0, 0, 0, 0);
            pass->accumulationHint = 0;
            if (pass->commands) {
                FUN_141d14910(&DAT_1461e0900, pass->commands);
                FUN_140021bd0(pass->commands);
            }
            pass->commands = FUN_1428bbb10(DAT_1467331b0, pass);
        }
        result = &passes;
    }
    return result;
}
}   // namespace f4m_1427cf290

// @f4 0x1427cf430
namespace f4m_1427cf430 {
class BSGeometry;
class BSLight;
class BSLightingShaderProperty;
class BSRenderPass;
class BSShader;
class BSShaderProperty;
class BSUtilityShader;
namespace BSGraphics {
class Renderer;
}
namespace BSGraphics {
class Renderer {
public:
    void CleanupCommandBuffer(char *);
};
}
class BSLightingShaderProperty {
public:
    virtual BSRenderPass * GetRenderDepthPass(BSGeometry * apGeom);
};
class BSRenderPass {
public:
    void Set(BSShader *, BSShaderProperty *, BSGeometry *, unsigned int, unsigned char, BSLight **);
};
class BSUtilityShader {
public:
    void * CreateCommandBuffer(BSRenderPass *);
};

extern uint8_t DAT_1461e0900;
extern uint8_t * DAT_1467331b0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_140021bd0(uint8_t *);

uint64_t FUN_14287d2e0(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t, uint8_t, uint8_t * *);

uint8_t * FUN_14287d5b0(uint64_t);

inline bool bit_9(uint32_t f) { return (f >> 9) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1427cf430
BSRenderPass * BSLightingShaderProperty::GetRenderDepthPass(BSGeometry * apGeom)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apGeom;
    uint64_t v2;
    uint8_t *this_00;
    uint8_t *v3;
    uint8_t *v4;
    uint32_t v5;

    v3 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x1c);
    v2 = *(uint64_t *)(self + 0x30);
    if ((((v2 & 0x8000) <= 0) && ((v2 & 4) <= 0)) && ((v2 & 0x100000000) > 0)) {
        v5 = 0x2002;
        if ((v2 & 0x1000) <= 0) {
            v5 = 0x201a;
        }
        if ((v2 & 2) > 0) {
            v5 = v5 | 4;
        }
        if ((v2 & 0x2000000000) > 0) {
            v5 = v5 | 1;
        }
        if ((*(int64_t *)(a1 + 0x130) != 0) && (bit_9(*(uint16_t *)(*(int64_t *)(a1 + 0x130) + 0x28)))) {
            v5 = v5 | 0x80;
        }
        if (((v2 & 0x4000) > 0) || ((v2 & 0x400000000000) > 0)) {
            v5 = v5 | 0x20;
        }
        if ((v2 & 0x20000) > 0) {
            v5 = v5 | 0x40;
        }
        if (((v2 & 0x2000000000000000) > 0) && ((v2 & 0x1000000000000000) <= 0)) {
            v5 = v5 | 0x4000000;
        }
        if (((v2 & 0x2000000000000000) != 0) && ((v2 & 0x1000000000000000) > 0)) {
            v5 = v5 | 0x40000000;
        }
        if ((v2 & 0x400000000) > 0) {
            v5 = v5 | 0x8000000;
        }
        if (*(uint8_t **)(self + 0xa8) == (uint8_t *)0x0) {
            this_00 = FUN_14287d5b0(0x58);
            *(uint8_t **)(self + 0xa8) = (this_00 != (uint8_t *)0x0 ? (uint8_t *) FUN_14287d2e0(this_00,DAT_1467331b0,(uint8_t *)self,a1,v5,'\0', (uint8_t **)0x0) : v3);
        }
        else {
            ((BSRenderPass *)(*(uint8_t **)(self + 0xa8)))->Set((BSShader *)(DAT_1467331b0), (BSShaderProperty *)((uint8_t *)self), (BSGeometry *)(a1), v5, '\0', (BSLight **)((uint8_t **)0x0));
        }
        if ((char *)**(uint64_t **)(self + 0xa8) != (char *)0x0) {
            ((BSGraphics::Renderer *)((uint8_t *)&DAT_1461e0900))->CleanupCommandBuffer((char *)**(uint64_t **)(self + 0xa8));
            FUN_140021bd0((uint8_t *)**(uint64_t **)(self + 0xa8));
        }
        v4 = ((uint8_t *)(((BSUtilityShader *)((uint8_t *)DAT_1467331b0))->CreateCommandBuffer((BSRenderPass *)(*(uint8_t **)(self + 0xa8)))));
        **(uint64_t **)(self + 0xa8) = (uint64_t)(v4);
        v3 = *(uint8_t **)(self + 0xa8);
    }
    return (BSRenderPass *)(v3);
}
}   // namespace f4m_1427cf430

// @f4 0x1427cf640
namespace f4m_1427cf640 {
// Thread's memory-context id.
extern __declspec(thread) int32_t DAT_146a8c9c0;

// Sets the thread's memory context for the scope.
struct MemoryContextScope
{
    explicit MemoryContextScope(int32_t aiContext) : iPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iPrevious; }
    int32_t iPrevious;
};

class BSShader;
class BSLight;

class NiAlphaProperty
{
public:
    bool GetAlphaTesting() const { return ((usFlags >> 9) & 1) != 0; }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t usFlags;  // 28
};

class BSGeometry
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    NiAlphaProperty* spProperties[2];  // 130
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t Flags;  // 30
};

class BSRenderPass
{
public:
    static void* operator new(size_t uiSize);
    BSRenderPass(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, uint32_t auiPassEnum,
        uint8_t ausNumLights, BSLight** appSceneLights);

    char* pCommandBuffer;                  // 00
    BSShader* pShader;                     // 08
    BSShaderProperty* pShaderProperty;     // 10
    BSGeometry* pGeometry;                 // 18
    void* pInstanceGroupPass;              // 20
    void* pDebrisInstanceGroupPass;        // 28
    BSLight** ppSceneLights;               // 30
    BSRenderPass* pNext;                   // 38
    BSRenderPass* pPassGroupNext;          // 40
    uint32_t uiPassEnum;                   // 48
    uint8_t eAccumulationHint;             // 4c
    uint8_t ucExtraParam;                  // 4d
    uint8_t ucLODMode;                     // 4e
    bool bFirstPerson;                     // 4f
    uint8_t ucNumLights;                   // 50
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry* apGeom);
};

extern BSShader* DAT_1467331b0;

// src: PC_PDB_2019 0x1427cf640
BSRenderPass* BSLightingShaderProperty::CreateVatsMaskRenderPass(BSGeometry* apGeom)
{
    MemoryContextScope kContext(0x1c);
    uint64_t uiFlags = Flags;
    if ((uiFlags & 0x8000) > 0 || (uiFlags & 4) > 0)
        return 0;
    uint32_t uiPassEnum = (uiFlags & 0x1000) <= 0 ? 0x100001a : 0x1000002;
    if ((uiFlags & 2) > 0)
        uiPassEnum |= 4;
    if ((uiFlags & 0x2000000000ULL) > 0)
        uiPassEnum |= 1;
    NiAlphaProperty* pAlpha = apGeom->spProperties[0];
    if (pAlpha && pAlpha->GetAlphaTesting())
        uiPassEnum |= 0x80;
    if ((uiFlags & 0x4000) > 0 || (uiFlags & 0x400000000000ULL) > 0)
        uiPassEnum |= 0x20;
    if ((uiFlags & 0x20000) > 0)
        uiPassEnum |= 0x40;
    if ((uiFlags & 0x2000000000000000ULL) > 0 && (uiFlags & 0x1000000000000000ULL) <= 0)
        uiPassEnum |= 0x4000000;
    if ((uiFlags & 0x2000000000000000ULL) && (uiFlags & 0x1000000000000000ULL) > 0)
        uiPassEnum |= 0x40000000;
    if ((uiFlags & 0x400000000ULL) > 0)
        uiPassEnum |= 0x8000000;
    return new BSRenderPass(DAT_1467331b0, this, apGeom, uiPassEnum | 8, 0, 0);
}
}   // namespace f4m_1427cf640
