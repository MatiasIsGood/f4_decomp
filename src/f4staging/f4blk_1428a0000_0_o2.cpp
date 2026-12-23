// src/f4staging/f4blk_1428a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1428a0040
namespace f4m_1428a0040 {
struct ID3D11Buffer;

class NiPoint4 {
public:
    float x, y, z, w;
};

class NiColorA {
public:
    float r, g, b, a;

    void Set(float red, float green, float blue, float alpha)
    {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    void SetLinear(const NiColorA& gamma)
    {
        const float red = powf(gamma.r, 2.2f);
        const float green = powf(gamma.g, 2.2f);
        const float blue = powf(gamma.b, 2.2f);
        Set(red, green, blue, gamma.a);
    }
};

extern "C" float DAT_146722240[16];

namespace BSGraphics {
struct PixelShader {
    unsigned char stateBeforeProjectedUV[0x62];
    enum Constant { ProjectedUVParams, ProjectedUVColor };
    unsigned char projectedUVOffsets[2];
};
}

extern "C" BSGraphics::PixelShader* DAT_146732e28;

namespace BSGraphics {
class ConstantGroup {
public:
    float* GetPixelConstant(PixelShader::Constant index) const
    {
        const unsigned char offset = DAT_146732e28->projectedUVOffsets[index];
        return offset != 0xff ? data + offset : DAT_146722240;
    }

private:
    ID3D11Buffer* buffer;
    float* data;
};
}

class BSMultiIndexTriShape {
    friend class BSLightingShader;

    unsigned char geometryState[0x1cc];
    NiPoint4 projectedUVParams;
    float projectedUVColorParameters[2];
};

class BSLightingShaderProperty {
    friend class BSLightingShader;

    unsigned char propertyState[0x70];
    NiPoint4 projectedUVParams;
    NiColorA projectedUVColor;
};

class BSLightingShader {
protected:
    static void GeometrySetupConstantProjectedUVData(BSGraphics::ConstantGroup* constants, BSMultiIndexTriShape* geometry,
                                                     BSLightingShaderProperty* property);
};

// src: PC_PDB_2019 0x1428a0040
void BSLightingShader::GeometrySetupConstantProjectedUVData(BSGraphics::ConstantGroup* constants,
                                                           BSMultiIndexTriShape* geometry,
                                                           BSLightingShaderProperty* property)
{
    using BSGraphics::PixelShader;
    float* params = constants->GetPixelConstant(PixelShader::ProjectedUVParams);
    const NiPoint4& point = geometry ? geometry->projectedUVParams : property->projectedUVParams;
    const float scale = 1.0f - point.w;
    params[0] = scale * point.x;
    params[2] = point.z;
    params[3] = scale * point.y + point.w;

    float* color = constants->GetPixelConstant(PixelShader::ProjectedUVColor);
    if (geometry) {
        color[0] = geometry->projectedUVColorParameters[1];
        color[1] = geometry->projectedUVColorParameters[0];
    } else {
        NiColorA converted;
        converted.SetLinear(property->projectedUVColor);
        color[0] = converted.r;
        color[1] = converted.g;
        color[2] = converted.b;
        color[3] = converted.a;
    }
}
}   // namespace f4m_1428a0040

// @f4 0x1428a0430
namespace f4m_1428a0430 {
// src: PC_PDB_2019 0x1428a0430

namespace BSGraphics {
class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

// Owner of the per-constant slot table; the byte array sits at offset 0x68.
struct ConstantSlotMap {
    unsigned char pad_00[0x68];
    unsigned char slots[256];
};

extern ConstantSlotMap* DAT_146732e10;
// Fallback write target used when a constant has no slot.
extern NiPoint3 DAT_146722200;

class BSLightingShader {
public:
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int uiConstant, NiPoint3 const& xyz);
};

void BSLightingShader::MaterialSetupVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int uiConstant, NiPoint3 const& xyz)
{
    float z = xyz.z;
    float y = xyz.y;
    float x = xyz.x;
    unsigned char slot = DAT_146732e10->slots[uiConstant];
    float* dst;
    if (slot != 0xff) {
        dst = apGroup->pData + slot;
    } else {
        dst = &DAT_146722200.x;
    }
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}
}   // namespace f4m_1428a0430

// @f4 0x1428a0490
namespace f4m_1428a0490 {
struct NiColorA {
    __forceinline NiColorA& operator=(const NiColorA& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }

    float r;
    float g;
    float b;
    float a;
};

struct SlotMap {
    uint8_t unk00[0x68];
    uint8_t slots[0x100];
};

extern SlotMap* DAT_146732e10;
extern NiColorA DAT_146722200;

struct ColorTable {
    void FUN_1428a0490(uint32_t slot, const NiColorA& color);

    uint64_t unk00;
    float* colors;
};

// Stores color in the table entry mapped to slot.
void ColorTable::FUN_1428a0490(uint32_t slot, const NiColorA& color) {
    float a = color.a;
    float b = color.b;
    float g = color.g;
    float r = color.r;
    uint8_t index = DAT_146732e10->slots[slot];
    NiColorA* target = index != 0xff ? reinterpret_cast<NiColorA*>(&colors[index]) : &DAT_146722200;
    target->r = r;
    target->g = g;
    target->b = b;
    target->a = a;
}
}   // namespace f4m_1428a0490

// @f4 0x1428a0500
namespace f4m_1428a0500 {
struct Source_1428a0500 {
    char pad00[0x3c];
    uint8_t slot;               // 0x3c
};

struct Holder_1428a0500 {
    char pad00[0x38];
    Source_1428a0500* source;   // 0x38
};

struct Params_1428a0500 {
    char pad00[0x70];
    uint32_t value;             // 0x70
};

struct RenderState_1428a0500 {
    char pad00[0x14];
    uint32_t dirtyA;            // 0x14
    uint32_t dirtyB;            // 0x18
    char pad1c[0x360 - 0x1c];
    uint32_t values[32];        // 0x360
    void* pointers[16];         // 0x3e0
    uint32_t slots[16];         // 0x460
};

struct Context_1428a0500 {
    char pad[0x1b70];
    RenderState_1428a0500 state;
};

extern __declspec(thread) Context_1428a0500* DAT_146a8cb20;
extern Context_1428a0500* DAT_1461ddc68;

void FUN_1428a0500(uint32_t index, Holder_1428a0500* holder, Params_1428a0500* params, bool flag)
{
    uint32_t value = flag ? 0 : params->value;
    Source_1428a0500* source = holder ? holder->source : 0;
    void* pointer = source ? *(void**)source : 0;
    {
        RenderState_1428a0500& s = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
        if (s.pointers[index] != pointer)
        {
            s.pointers[index] = pointer;
            s.dirtyA |= 1 << index;
            if (source && s.slots[index] != source->slot)
            {
                s.slots[index] = source->slot;
                s.dirtyB |= 1 << index;
            }
        }
    }
    {
        RenderState_1428a0500& s = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
        if (s.values[index] != value)
        {
            s.values[index] = value;
            s.dirtyB |= 1 << index;
        }
    }
}
}   // namespace f4m_1428a0500

// @f4 0x1428a05f0
namespace f4m_1428a05f0 {
struct RenderState_1428a05f0 {
    char pad00[0x18];
    uint32_t dirty;             // 0x18
    char pad1c[0x3a0 - 0x1c];
    uint32_t values[32];        // 0x3a0
};

struct Context_1428a05f0 {
    char pad[0x1b70];
    RenderState_1428a05f0 state;
};

extern __declspec(thread) Context_1428a05f0* DAT_146a8cb20;
extern Context_1428a05f0* DAT_1461ddc68;

void FUN_1428a05f0(uint32_t index)
{
    RenderState_1428a05f0& s = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
    if (s.values[index] != 3) {
        s.values[index] = 3;
        s.dirty |= 1 << index;
    }
}
}   // namespace f4m_1428a05f0

// @f4 0x1428a0650
namespace f4m_1428a0650 {
// src: PC_PDB_2019 0x1428a0650 (function name)
// src: PDB 1.10.155 (class, member, parameter, enumerator and helper names, layouts; the bodies of the renderer's
//      inline helpers as brief 021's verified BSDFPrePassShader::SetupMaterial has them)

// Private stand-ins until include/ has the types.

struct ID3D11ShaderResourceView;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSGraphics
{
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T = 1,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T = 2,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T = 3
    };

    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST = 0
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;  // 00
        uint8_t unknown008[0x34];
        unsigned char uiMinLOD;             // 3C
    };

    struct RendererShadowState
    {
        void SetTextureDirty(int aiIndex) { uiPSTextureDirty |= 1 << aiIndex; }
        void SetTextureStateDirty(int aiIndex) { uiPSTextureStateDirty |= 1 << aiIndex; }

        uint8_t unknown000[0x14];
        int uiPSTextureDirty;                          // 014
        int uiPSTextureStateDirty;                     // 018
        uint8_t unknown01C[0x344];
        TextureAddressMode ePSTextureAddressMode[16];  // 360
        TextureFilterMode ePSTextureFilterMode[16];    // 3A0
        ID3D11ShaderResourceView* pPSTexture[16];      // 3E0
        unsigned int uiPSTextureMinLodMode[16];        // 460
    };

    class Context
    {
    public:
        uint8_t unknown0000[0x1B70];
        RendererShadowState ShadowState;  // 1B70
    };
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* DAT_1461ddc68;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* pcontext = DAT_146a8cb20;
        return pcontext ? pcontext->ShadowState : DAT_1461ddc68->ShadowState;
    }

    class Renderer
    {
    public:
        void SetTexture(unsigned int auiStage, Texture* apTexture)
        {
            ID3D11ShaderResourceView* pview = apTexture ? apTexture->pSRView : 0;
            RendererShadowState& state = GetRendererShadowState();
            if (state.pPSTexture[auiStage] != pview) {
                state.pPSTexture[auiStage] = pview;
                state.SetTextureDirty(auiStage);
                if (apTexture && state.uiPSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
                    state.uiPSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
                    state.SetTextureStateDirty(auiStage);
                }
            }
        }

        void SetTextureAddressMode(unsigned int auiStage, TextureAddressMode aeAddrMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureAddressMode[auiStage] != aeAddrMode) {
                state.ePSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        void SetTexture(unsigned int auiStage, Texture* apTexture, TextureAddressMode aeMode)
        {
            SetTexture(auiStage, apTexture);
            SetTextureAddressMode(auiStage, aeMode);
        }
    };
}

extern BSGraphics::Renderer DAT_1461e0900;  // BSGraphics::gRenderer (src: PDB 1.10.155)

class NiTexture
{
public:
    BSGraphics::Texture* QRendererTexture() const { return pRendererTexture; }

    uint8_t unknown000[0x38];
    BSGraphics::Texture* pRendererTexture;  // 38
};

class BSLightingShaderMaterialBase
{
public:
    NiTexture* QDiffuseTexture() const { return spDiffuseTexture; }
    NiTexture* QNormalTexture() const { return spNormalTexture; }

    uint8_t unknown000[0x48];
    NiPointer<NiTexture> spDiffuseTexture;  // 48
    NiPointer<NiTexture> spNormalTexture;   // 50
    uint8_t unknown058[0x68];
};

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QLandscapeDiffuseTexture(unsigned int auiIndex) const { return spLandscapeDiffuseTexture[auiIndex]; }
    NiTexture* QLandscapeNormalTexture(unsigned int auiIndex) const { return spLandscapeNormalTexture[auiIndex]; }
    NiTexture* QLandscapeLODBlendTexture() const { return spLandscapeLODBlendTexture; }

    uint8_t unknown0C0[0x4C];
    unsigned int uiNumLandscapeTextures;                // 10C
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];  // 110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];   // 128
    uint8_t unknown140[0x18];
    NiPointer<NiTexture> spLandscapeLODBlendTexture;    // 158
};

class BSShader
{
public:
    static BSGraphics::Texture* QBSGraphicsTexture(NiTexture* apTexture)
    {
        return apTexture ? apTexture->QRendererTexture() : 0;
    }
};

class BSLightingShader : public BSShader
{
protected:
    static void MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape* apShaderMat);
};

// Binds a landscape material's textures: the base diffuse and normal textures, the diffuse and normal texture of
// each blended layer (wrapping), and the LOD blend texture when there is one (clamped).
void BSLightingShader::MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape* apShaderMat)
{
    DAT_1461e0900.SetTexture(0, QBSGraphicsTexture(apShaderMat->QDiffuseTexture()));
    DAT_1461e0900.SetTexture(7, QBSGraphicsTexture(apShaderMat->QNormalTexture()));
    for (unsigned int layer = 0; layer < apShaderMat->uiNumLandscapeTextures; ++layer) {
        DAT_1461e0900.SetTexture(layer + 1, QBSGraphicsTexture(apShaderMat->QLandscapeDiffuseTexture(layer)),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        DAT_1461e0900.SetTexture(layer + 8, QBSGraphicsTexture(apShaderMat->QLandscapeNormalTexture(layer)),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    }
    if (apShaderMat->QLandscapeLODBlendTexture())
        DAT_1461e0900.SetTexture(13, QBSGraphicsTexture(apShaderMat->QLandscapeLODBlendTexture()),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
}
}   // namespace f4m_1428a0650

// @f4 0x1428a09e0
namespace f4m_1428a09e0 {
class BSLightingShader;

unsigned int FUN_1428a09e0(const BSLightingShader*)
{
    return 2u;
}
}   // namespace f4m_1428a09e0

// @f4 0x1428a0ba0
namespace f4m_1428a0ba0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1428a0ba0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428a0ba0

// @f4 0x1428a0c30
namespace f4m_1428a0c30 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428a0c30(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428a0c30

// @f4 0x1428a0c50
namespace f4m_1428a0c50 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428a0c50(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428a0c50

// @f4 0x1428a0c80
namespace f4m_1428a0c80 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSLightingShader (src: RTTI)
struct BSLightingShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
    char unknown18[0x110];
    char member128[8];
};

// src: RTTI vtable ??_7BSLightingShader@@6B@
extern const void* const DAT_14309aab8[];
// src: RTTI vtable ??_7BSLightingShader@@6BBSReloadShaderI@@@
extern const void* const DAT_14309ab28[];
extern void* DAT_146733100;
void FUN_140034fd0(void* object);
void FUN_142890d10(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSLightingShader vtable)
BSLightingShader* BSLightingShader_ScalarDeletingDestructor(BSLightingShader* object, uint32_t flags)
{
    object->vtable = DAT_14309aab8;
    object->vtableBSReloadShaderI = DAT_14309ab28;
    DAT_146733100 = 0;
    FUN_140034fd0(object->member128);
    FUN_142890d10(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1428a0c80

// @f4 0x1428a0de0
namespace f4m_1428a0de0 {
struct Object
{
	void** pVtable;
	unsigned char uiValue;
};
extern void* DAT_14309abe8[];
void FUN_1428ce0b0(Object* apThis);

Object* FUN_1428a0de0(Object* apThis)
{
	FUN_1428ce0b0(apThis);
	apThis->pVtable = DAT_14309abe8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1428a0de0

// @f4 0x1428a0e10
namespace f4m_1428a0e10 {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectItem {
public:
    virtual ~ImageSpaceEffectItem();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectItem* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectItem** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectFullScreenColor over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectFullScreenColor_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectFullScreenColor (src: RTTI)
extern const void* const DAT_14309abe8[];
// ImageSpaceEffect destructor
void FUN_1428ce190(void* effect);

// src: RTTI (ImageSpaceEffectFullScreenColor vtable): its destructor
void DestroyImageSpaceEffectFullScreenColor(ImageSpaceEffectFullScreenColor_Object* effect)
{
    effect->vtable = DAT_14309abe8;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    FUN_1428ce190(effect);
}
}   // namespace f4m_1428a0e10

// @f4 0x1428a0ff0
namespace f4m_1428a0ff0 {
extern "C" void FUN_1428cdab0(void* self, int flag);
extern "C" void FUN_14282c460(void* self, int a, float b, float c, float d, float e);
extern "C" float DAT_146733108;
extern "C" float DAT_14673310c;
extern "C" float DAT_146733110;
extern "C" float DAT_146733114;

struct Cls_1428a0ff0 {
    uint8_t unk00[0x30];
    void* ptr30;
    uint8_t unk38[0x10];
    void* ptr48;
};

extern "C" bool FUN_1428a0ff0(Cls_1428a0ff0* self)
{
    void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->ptr48) + 8);
    FUN_1428cdab0(p, 1);
    void* q = *reinterpret_cast<void**>(self->ptr30);
    FUN_14282c460(q, 0, DAT_146733108, DAT_14673310c, DAT_146733110, DAT_146733114);
    return true;
}
}   // namespace f4m_1428a0ff0
