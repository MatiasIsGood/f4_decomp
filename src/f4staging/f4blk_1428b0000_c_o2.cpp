// src/f4staging/f4blk_1428b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <string.h>

// @f4 0x1428bc260
namespace f4m_1428bc260 {
namespace BSGraphics
{
class RenderTargetManager
{
 public:
    void SetTextureRenderTarget(unsigned int a, int b, bool c);
};
}

extern BSGraphics::RenderTargetManager DAT_14384fd30;


struct StateBlock
{
    char pad0[0x18];
    unsigned int dirty;
    char pad1[0x36c - 0x1c];
    int a;
    char pad2[0x3ac - 0x370];
    int b;
};

struct Context
{
    char pad[0x1b70];
    StateBlock state;
};

extern Context* DAT_1461ddc68;
extern __declspec(thread) Context* DAT_146a8cb20;

struct Inner
{
    char pad[0x54];
    int target;
};

struct Item
{
    char pad[0x198];
    Inner* inner;
};

struct Owner
{
    char pad[0x30];
    Item** items;
};

void FUN_1428bc260(Owner* self, unsigned int index)
{
    DAT_14384fd30.SetTextureRenderTarget(3, self->items[index]->inner->target, false);
    Context* ctx = DAT_146a8cb20;
    StateBlock* s = ctx ? &ctx->state : &DAT_1461ddc68->state;
    if (s->a != 0)
    {
        s->dirty |= 8;
        s->a = 0;
    }
    if (s->b != 0)
    {
        s->dirty |= 8;
        s->b = 0;
    }
}
}   // namespace f4m_1428bc260

// @f4 0x1428bc2f0
namespace f4m_1428bc2f0 {
using namespace DirectX;

extern const float DAT_142cbb41c;
extern const float DAT_14309abd8;
extern float DAT_1438cb3ec;
extern float DAT_1467333e0;
extern float DAT_146722240[];

class NiSkinInstance;

// src: reasoned
class BSGeometry
{
public:
    unsigned char unk000[0x140];
    NiSkinInstance* spSkinInstance;
};

// src: reasoned
class BSLight
{
public:
    virtual ~BSLight();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void GetProjection(unsigned int auiIndex, XMFLOAT4X4A& arMatrix);
    virtual bool IsFrustumLight() const;
    virtual void unk30();
    virtual bool IsParabolicLight() const;
};

// src: reasoned
class BSShadowLight : public BSLight
{
public:
    unsigned char unk008[0x188];
    unsigned int uiNumProjections;
    unsigned char unk194[0x3C];
    float fShadowBias;
};

// src: PDB 1.10.155
class BSRenderPass
{
public:
    char* pCommandBuffer;
    void* pShader;
    void* pShaderProperty;
    BSGeometry* pGeometry;
    void* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};

namespace BSGraphics
{
class ConstantGroup
{
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

class PixelShader
{
public:
    unsigned char unk00[0x58];
    unsigned char ConstantTable[4];
};

class RendererShadowState
{
public:
    unsigned char unk000[0x6B0];
    XMVECTOR PosAdjust;
};

class Context
{
public:
    unsigned char unk0000[0x1B70];
    RendererShadowState kShadowState;
};

extern __declspec(thread) Context* DAT_146a8cb20;
extern Context* DAT_1461ddc68;
extern PixelShader* DAT_146732e28;

inline RendererShadowState* GetShadowState()
{
    Context* pContext = DAT_146a8cb20;
    return pContext ? &pContext->kShadowState : &DAT_1461ddc68->kShadowState;
}
}

class BSShader
{
public:
    unsigned char unk000[280];
};

class BSUtilityShader : public BSShader
{
public:
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;

    static void GeometrySetupConstantShadowMap(BSRenderPass* apPass, unsigned int auiLightIndex, BSGraphics::ConstantGroup* apPixelGroup);
};

inline float* GetPSConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiIndex)
{
    unsigned char ucOffset = BSGraphics::DAT_146732e28->ConstantTable[auiIndex];
    if (ucOffset != 0xFF)
        return apGroup->pData + ucOffset;
    return DAT_146722240;
}

__forceinline XMVECTOR TransformPos(FXMVECTOR P, const XMMATRIX& M)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(P), M.r[1]), _mm_mul_ps(XMVectorSplatX(P), M.r[0])), _mm_add_ps(_mm_mul_ps(XMVectorSplatZ(P), M.r[2]), M.r[3]));
}

__forceinline XMMATRIX LoadXfer(const XMFLOAT4X4A& m)
{
    XMMATRIX M;
    M.r[0] = _mm_load_ps(&m._11);
    M.r[1] = _mm_load_ps(&m._21);
    M.r[2] = _mm_load_ps(&m._31);
    M.r[3] = _mm_load_ps(&m._41);
    return M;
}

__forceinline XMMATRIX ShadowXfer(FXMVECTOR P, CXMMATRIX M)
{
    return XMMatrixTranspose(XMMATRIX(M.r[0], M.r[1], M.r[2], TransformPos(P, M)));
}

// src: PC_PDB_2019 0x1428bc2f0
void BSUtilityShader::GeometrySetupConstantShadowMap(BSRenderPass* apPass, unsigned int auiLightIndex, BSGraphics::ConstantGroup* apPixelGroup)
{
    BSShadowLight* pLight = (BSShadowLight*)apPass->ppSceneLights[auiLightIndex];
    XMVECTOR kPosAdjust = BSGraphics::GetShadowState()->PosAdjust;
    XMFLOAT4X4A kxfer;
    if (!pLight->IsFrustumLight() && !pLight->IsParabolicLight())
    {
        float* pOut = GetPSConstant(apPixelGroup, 3);
        for (unsigned int i = 0; i < pLight->uiNumProjections; ++i)
        {
            unsigned int uiOffset = i * 12;
            if (apPass->ucExtraParam & (1 << i))
            {
                XMVECTOR* pDst = (XMVECTOR*)(pOut + uiOffset);
                pLight->GetProjection(i, kxfer);
XMMATRIX kT;
if (apPass->pGeometry->spSkinInstance) kT = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
else kT = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
pDst[0] = kT.r[0]; pDst[1] = kT.r[1]; pDst[2] = kT.r[2];
            }
        }
    }
    else
    {
        XMMATRIX& kOut = *(XMMATRIX*)GetPSConstant(apPixelGroup, 3);
        pLight->GetProjection(0, kxfer);
if (apPass->pGeometry->spSkinInstance) kOut = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
else kOut = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
    }
    float* pParams = GetPSConstant(apPixelGroup, 0);
    pParams[1] = pLight->fShadowBias * 0.00025f * DAT_1467333e0;
    pParams[2] = pLight->fShadowBias * 0.00025f * 0.33333334f * DAT_1438cb3ec;
}
}   // namespace f4m_1428bc2f0

// @f4 0x1428bc630
namespace f4m_1428bc630 {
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

struct RenderProperty {
    unsigned char propertyData[0x118];
    unsigned int flags;
};

struct PassMaterial {
    unsigned char materialData[0x30];
    unsigned __int64 flags;
};

struct RenderPassInfo {
    unsigned char passData[0x10];
    PassMaterial* material;
    unsigned char geometryData[0x34];
    unsigned char type;
};

void FUN_1428bc630(const RenderProperty* property, const RenderPassInfo* pass)
{
    bool special = (property->flags & (1u << 9)) && (property->flags & (1u << 12));
    if (pass->material && (pass->material->flags & (1ULL << 36)) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.cullMode != 1) {
            state.dirty |= 8;
            state.cullMode = 1;
        }
    }
    if (property->flags & (1u << 9)) {
        RenderPassState& state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    if (property->flags & (1u << 24)) {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 1) {
            state.dirty |= 16;
            state.writeMode = 1;
        }
    }
    if (property->flags & (1u << 20)) {
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& depth = CurrentPassState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
        RenderPassState& blend = CurrentPassState();
        if (blend.writeMode != 1) {
            blend.dirty |= 16;
            blend.writeMode = 1;
        }
    }
    if (!special && pass->type == 10) {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    if (property->flags & (1u << 22)) {
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
    }
}
}   // namespace f4m_1428bc630

// @f4 0x1428bc8d0
namespace f4m_1428bc8d0 {
extern int FUN_1400431d0(char* name, size_t capacity, const char* format, ...);

void FUN_1428bc8d0(const void* shader, unsigned flags, char* name, unsigned capacity)
{
    FUN_1400431d0(name, capacity, "BSUtility");
    if (flags & (1u << 0))
        strcat_s(name, capacity, "Vc");
    if (flags & (1u << 1))
        strcat_s(name, capacity, "T");
    if (flags & (1u << 2))
        strcat_s(name, capacity, "Sk");
    if (flags & (1u << 3))
        strcat_s(name, capacity, "N");
    if (flags & (1u << 4))
        strcat_s(name, capacity, "BT");
    if (flags & (1u << 5))
        strcat_s(name, capacity, "L");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "At");
    if ((flags & (1u << 9)) && !(flags & (1u << 12)))
        strcat_s(name, capacity, "Norm");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "NFall");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "NClamp");
    if ((flags & (1u << 12)) && !(flags & (1u << 9)))
        strcat_s(name, capacity, "NClear");
    if (flags & (1u << 13))
        strcat_s(name, capacity, "Depth");
    if (flags & (1u << 14))
        strcat_s(name, capacity, "Sm");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Smclamp");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Smpb");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "DbgCol");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Tint");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "Pssm");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "SilCol");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "GryMsk");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "BaseTex");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "AdditionalAlphaMask");
    if ((flags & (1u << 9)) && (flags & (1u << 12)))
        strcat_s(name, capacity, "Stencil");
    if (flags & (1u << 31))
        strcat_s(name, capacity, "Tess");
}
}   // namespace f4m_1428bc8d0

// @f4 0x1428bcba0
namespace f4m_1428bcba0 {
class BSUtilityShader;

unsigned int FUN_1428bcba0(const BSUtilityShader*)
{
    return 10u;
}
}   // namespace f4m_1428bcba0

// @f4 0x1428bcbb0
namespace f4m_1428bcbb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1428bcbb0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428bcbb0

// @f4 0x1428bcbc0
namespace f4m_1428bcbc0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428bcbc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428bcbc0

// @f4 0x1428bcc50
namespace f4m_1428bcc50 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428bcc50(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428bcc50

// @f4 0x1428bcc70
namespace f4m_1428bcc70 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428bcc70(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428bcc70

// @f4 0x1428bcca0
namespace f4m_1428bcca0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSUtilityShader (src: RTTI)
struct BSUtilityShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSUtilityShader@@6B@
extern const void* const DAT_14309ba48[];
// src: RTTI vtable ??_7BSUtilityShader@@6BBSReloadShaderI@@@
extern const void* const DAT_14309bab8[];
extern void* DAT_1467331b0;
void FUN_142890d10(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSUtilityShader vtable)
BSUtilityShader* BSUtilityShader_ScalarDeletingDestructor(BSUtilityShader* object, uint32_t flags)
{
    object->vtable = DAT_14309ba48;
    object->vtableBSReloadShaderI = DAT_14309bab8;
    DAT_1467331b0 = 0;
    FUN_142890d10(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1428bcca0

// @f4 0x1428bcf10
namespace f4m_1428bcf10 {
// src: reasoned
struct Object_1428bcf10
{
    void FUN_1428bcf10(Object_1428bcf10* clone);

    uint8_t  unk000[0x170];
    uint32_t values[3]; // 0x170
};

void FUN_141bb6090(Object_1428bcf10* object, Object_1428bcf10* clone); // the base class's CopyMembers

// CopyMembers: the base part, then the three values.
void Object_1428bcf10::FUN_1428bcf10(Object_1428bcf10* clone)
{
    FUN_141bb6090(this, clone);
    clone->values[0] = values[0];
    clone->values[1] = values[1];
    clone->values[2] = values[2];
}
}   // namespace f4m_1428bcf10

// @f4 0x1428bcf60
namespace f4m_1428bcf60 {
class Stream_1428bcf60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t Read(void* buffer, size_t size);  // slot 5
    uint64_t position;  // 08
};
struct Source_1428bcf60 {
    char pad00[0x398];
    Stream_1428bcf60* stream;  // 398
};
struct Object_1428bcf60 {
    char pad00[0x170];
    char header[0xc];  // 170
};
void FUN_141bb6120(Object_1428bcf60* object, Source_1428bcf60* source);

// Loads the base (FUN_141bb6120), then reads the 12-byte header at +0x170 from the source's stream.
void FUN_1428bcf60(Object_1428bcf60* object, Source_1428bcf60* source)
{
    FUN_141bb6120(object, source);
    Stream_1428bcf60* stream = source->stream;
    stream->position += stream->Read(object->header, 0xC);
}
}   // namespace f4m_1428bcf60

// @f4 0x1428bcfb0
namespace f4m_1428bcfb0 {
void FUN_141bb6340();

void FUN_1428bcfb0(void)
{
    FUN_141bb6340();
    return;
}
}   // namespace f4m_1428bcfb0

// @f4 0x1428bcfc0
namespace f4m_1428bcfc0 {
void FUN_141bb6350();

void FUN_1428bcfc0(void)
{
    FUN_141bb6350();
    return;
}
}   // namespace f4m_1428bcfc0

// @f4 0x1428bcfd0
namespace f4m_1428bcfd0 {
struct SaveStream
{
    virtual void Open();
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void GetPosition();
    virtual void Read();
    virtual size_t Write(const void* source, size_t size);

    size_t bytesWritten;

    void WriteField(const void* source, size_t size)
    {
        bytesWritten += Write(source, size);
    }
};

struct SaveContext
{
    uint8_t serializationState[0x3a0];
    SaveStream* stream;
};

struct Position
{
    float x, y, z;
};

struct SpatialRecord
{
    uint8_t baseRecord[0x170];
    Position position;
};

void FUN_141bb6360(SpatialRecord* record, SaveContext* context);

void FUN_1428bcfd0(SpatialRecord* record, SaveContext* context)
{
    FUN_141bb6360(record, context);
    context->stream->WriteField(&record->position, sizeof(record->position));
}
}   // namespace f4m_1428bcfd0
