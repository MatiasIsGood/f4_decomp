// src/f4staging/f4blk_142880000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14288e5e0
namespace f4m_14288e5e0 {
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

    void SetBlendMode(uint32_t mode)
    {
        if (BlendMode() != mode) {
            Dirty() |= 4;
            BlendMode() = mode;
        }
    }

    void ClearViewAndSlot(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            Dirty() |= 1;
            View(slot) = 0;
            ViewSlotSet() = 0;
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

struct WaterPassData {
    uint32_t& Flags() { return RenderField<uint32_t>(this, 0x48); }
};

struct BSWaterShader {
    uint32_t& Options() { return RenderField<uint32_t>(this, 0x11c); }
    void FUN_14288e5e0(WaterPassData* pass);
};

void BSWaterShader::FUN_14288e5e0(WaterPassData* pass)
{
    uint32_t flags = pass->Flags();
    uint32_t options = Options();
    uint32_t mode = (flags >> 13) & 0xf;
    if ((flags & 0x40) && mode == 9)
        StateOf(DAT_146a8cb20).SetBlendMode(3);
    if ((options & 0x90) || (mode - 9) <= 1)
        StateOf(DAT_146a8cb20).ClearViewAndSlot(7);
    if ((options >> 9) & 1)
        StateOf(DAT_146a8cb20).ClearViewAndSlot(8);
}
}   // namespace f4m_14288e5e0

// @f4 0x14288e6f0
namespace f4m_14288e6f0 {
// src: PC_PDB_2019 0x14288e6f0

class BSWaterShader {
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

void BSWaterShader::GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize)
{
    FormatTextBuffer(apBuffer, auiBufferSize, "BSWater");

    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 0x2)
        strcat_s(apBuffer, auiBufferSize, "NTex");
    if (auiTechniqueID & 0x80)
        strcat_s(apBuffer, auiBufferSize, "Va");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Int");
    if (auiTechniqueID & 0x40)
        strcat_s(apBuffer, auiBufferSize, "Disp");
    if (auiTechniqueID & 0x4) {
        if (auiTechniqueID & 0x100)
            strcat_s(apBuffer, auiBufferSize, "Cube");
        else
            strcat_s(apBuffer, auiBufferSize, "Refl");
        if (auiTechniqueID & 0x200)
            strcat_s(apBuffer, auiBufferSize, "SSLR");
    }
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Refr");
    if (auiTechniqueID & 0x10)
        strcat_s(apBuffer, auiBufferSize, "Dpth");
    if (auiTechniqueID & 0x1000)
        strcat_s(apBuffer, auiBufferSize, "Underwater");

    unsigned int uiSpecular = (auiTechniqueID >> 13) & 0xF;
    unsigned int uiSpec = uiSpecular < 8 ? uiSpecular : 0;
    if (uiSpec) {
        strcat_s(apBuffer, auiBufferSize, "Specular");
    } else {
        switch (uiSpecular) {
        case 8: strcat_s(apBuffer, auiBufferSize, "LOD"); break;
        case 9: strcat_s(apBuffer, auiBufferSize, "Stencil"); break;
        case 10: strcat_s(apBuffer, auiBufferSize, "StencilDisp"); break;
        case 11: strcat_s(apBuffer, auiBufferSize, "Simple"); break;
        }
    }
}
}   // namespace f4m_14288e6f0

// @f4 0x14288e8a0
namespace f4m_14288e8a0 {
namespace DirectX {
struct XMMATRIX {
    __m128 r[4];
    XMMATRIX() {}
    XMMATRIX& operator=(const XMMATRIX& M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixMultiplyTranspose(XMMATRIX const& M1, XMMATRIX const& M2);
}

class NiTransform {
public:
    __m128 m_Rotate[3];
    __m128 m_TranslateAndScale;
};

namespace BSGraphics {
class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

struct ShaderConstantOffsets {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t worldViewProjOffset;
};

struct RenderState {
    uint8_t unk00[0x6b0];
    __m128 cameraPos;
    uint8_t unk6c0[0xe0];
    DirectX::XMMATRIX viewProj;
};

struct GraphicsContext {
    uint8_t unk00[0x1b70];
    RenderState state;
};

extern ShaderConstantOffsets* DAT_146732e10;
extern DirectX::XMMATRIX DAT_146722200;
extern GraphicsContext* DAT_1461ddc68;
extern __declspec(thread) GraphicsContext* DAT_146a8cb20;

inline RenderState& GetRenderState() {
    GraphicsContext* pCtx = DAT_146a8cb20;
    return pCtx ? pCtx->state : DAT_1461ddc68->state;
}

class BSWaterShader {
protected:
    void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld);
};

// src: PC_PDB_2019 0x14288e8a0
void BSWaterShader::GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld) {
    uint8_t offset = DAT_146732e10->worldViewProjOffset;
    DirectX::XMMATRIX* pDest;
    if (offset != 0xFF) {
        pDest = reinterpret_cast<DirectX::XMMATRIX*>(apPerGeometryVS->pData + offset);
    } else {
        pDest = &DAT_146722200;
    }

    __m128 transAndScale = aWorld.m_TranslateAndScale;
    const __m128& camPos = GetRenderState().cameraPos;
    __m128 scale = _mm_shuffle_ps(transAndScale, transAndScale, 0xFF);
    __m128 relPos = _mm_sub_ps(transAndScale, camPos);
    __m128 one = _mm_set1_ps(1.0f);
    relPos = _mm_shuffle_ps(relPos, relPos, 0x27);
    relPos = _mm_move_ss(relPos, one);
    relPos = _mm_shuffle_ps(relPos, relPos, 0x27);

    DirectX::XMMATRIX world;
    world.r[1] = _mm_mul_ps(aWorld.m_Rotate[1], scale);
    world.r[0] = _mm_mul_ps(aWorld.m_Rotate[0], scale);
    world.r[3] = relPos;
    world.r[2] = _mm_mul_ps(aWorld.m_Rotate[2], scale);

    *pDest = DirectX::XMMatrixMultiplyTranspose(world, GetRenderState().viewProj);
}
}   // namespace f4m_14288e8a0

// @f4 0x14288e9b0
namespace f4m_14288e9b0 {
struct ID3D11Buffer;

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    __m128 r[4];

    XMMATRIX() {}

    XMMATRIX(__m128 row0, __m128 row1, __m128 row2, const __m128& row3) {
        r[0] = row0;
        r[1] = row1;
        r[2] = row2;
        r[3] = row3;
    }

    XMMATRIX& operator=(const XMMATRIX& matrix) {
        r[0] = matrix.r[0];
        r[1] = matrix.r[1];
        r[2] = matrix.r[2];
        r[3] = matrix.r[3];
        return *this;
    }
};

XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& left, const XMMATRIX& right);
}

class NiTransform {
public:
    __m128 rotation[3];
    __m128 translationAndScale;
};

namespace BSGraphics {
class ConstantGroup {
public:
    float* GetConstant(unsigned char offset) const { return data + offset; }

private:
    ID3D11Buffer* buffer;
    float* data;
};

struct PixelShader {
    unsigned char stateBeforeConstantOffsets[0x58];
    unsigned char textureProjectionOffset;
};

struct RendererShadowState {
    unsigned char stateBeforePositionAdjust[0x6b0];
    __m128 positionAdjust;
    unsigned char stateBeforeTextureProjection[0xe0];
    DirectX::XMMATRIX textureProjection;
};

struct RendererContext {
    unsigned char stateBeforeShadowState[0x1b70];
    RendererShadowState shadowState;
};
}

extern "C" {
extern BSGraphics::PixelShader* DAT_146732e28;
extern BSGraphics::RendererContext* DAT_1461ddc68;
extern __declspec(thread) BSGraphics::RendererContext* DAT_146a8cb20;
extern DirectX::XMMATRIX DAT_146722240;
extern const __m128 DAT_142c48f60;
}

class BSWaterShader {
protected:
    void GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup* constants, const NiTransform& world);
};

static inline BSGraphics::RendererShadowState& GetShadowState()
{
    BSGraphics::RendererContext* context = DAT_146a8cb20;
    return context ? context->shadowState : DAT_1461ddc68->shadowState;
}

// src: PC_PDB_2019 0x14288e9b0
void BSWaterShader::GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup* constants,
                                                      const NiTransform& world)
{
    const unsigned char offset = DAT_146732e28->textureProjectionOffset;
    DirectX::XMMATRIX* destination = offset != 0xff
        ? reinterpret_cast<DirectX::XMMATRIX*>(constants->GetConstant(offset)) : &DAT_146722240;

    const __m128 translation = world.translationAndScale;
    const __m128& positionAdjust = GetShadowState().positionAdjust;
    const __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    __m128 relativeTranslation = _mm_sub_ps(translation, positionAdjust);
    relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
    relativeTranslation = _mm_move_ss(relativeTranslation, DAT_142c48f60);
    relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
    DirectX::XMMATRIX worldMatrix;
    worldMatrix.r[1] = _mm_mul_ps(world.rotation[1], scale);
    worldMatrix.r[0] = _mm_mul_ps(world.rotation[0], scale);
    worldMatrix.r[3] = relativeTranslation;
    worldMatrix.r[2] = _mm_mul_ps(world.rotation[2], scale);
    *destination = DirectX::XMMatrixMultiplyTranspose(worldMatrix, GetShadowState().textureProjection);
}
}   // namespace f4m_14288e9b0

// @f4 0x14288eac0
namespace f4m_14288eac0 {
namespace DirectX
{
    struct XMVECTORF32
    {
        union
        {
            float f[4];
            __m128 v;
        };
    };

    struct XMMATRIX
    {
        __m128 r[4];
    };

    inline XMMATRIX XMMatrixTranspose(const XMMATRIX& M)
    {
        __m128 vTemp1 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp3 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(3, 2, 3, 2));
        __m128 vTemp2 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp4 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(3, 2, 3, 2));

        XMMATRIX mResult;
        mResult.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
        mResult.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));
        return mResult;
    }

    extern const XMVECTORF32 g_XMOne;
}

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    struct CameraStateData
    {
        uint8_t m_kData[0x6b0];
        __m128 m_vWorldOffset;
    };

    struct RenderTargetState
    {
        uint8_t m_kData[0x1b70];
        CameraStateData m_kCameraState;
    };
}

struct ShaderTechniqueDesc
{
    uint8_t m_kPad[0x69];
    uint8_t m_ucWorldOffset;
};

extern "C" ShaderTechniqueDesc* DAT_146732e10;
extern "C" __m128 DAT_146722200[3];
extern "C" __declspec(thread) BSGraphics::RenderTargetState* DAT_146a8cb20;
extern "C" BSGraphics::RenderTargetState* DAT_1461ddc68;

class NiTransform
{
public:
    __m128 m_RotateRow0;
    __m128 m_RotateRow1;
    __m128 m_RotateRow2;
    __m128 m_TranslateAndScale;
};

class BSWaterShader
{
protected:
    void GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
};

static inline BSGraphics::CameraStateData* GetCameraState()
{
    BSGraphics::RenderTargetState* pState = DAT_146a8cb20;
    if (pState)
        return &pState->m_kCameraState;
    return &DAT_1461ddc68->m_kCameraState;
}

// src: PC_PDB_2019 0x14288eac0
void BSWaterShader::GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld)
{
    uint8_t ucOffset = DAT_146732e10->m_ucWorldOffset;
    __m128* pDest;
    if (ucOffset != 0xff)
        pDest = reinterpret_cast<__m128*>(apPerGeometryVS->pData + ucOffset);
    else
        pDest = DAT_146722200;

    __m128 vTransScale = aWorld.m_TranslateAndScale;
    BSGraphics::CameraStateData* pCam = GetCameraState();

    __m128 vScale = _mm_shuffle_ps(vTransScale, vTransScale, 0xff);
    __m128 vTrans = _mm_sub_ps(vTransScale, pCam->m_vWorldOffset);
    vTrans = _mm_shuffle_ps(vTrans, vTrans, 0x27);
    vTrans = _mm_move_ss(vTrans, DirectX::g_XMOne.v);
    vTrans = _mm_shuffle_ps(vTrans, vTrans, 0x27);

    DirectX::XMMATRIX mWorld;
    mWorld.r[0] = _mm_mul_ps(aWorld.m_RotateRow0, vScale);
    mWorld.r[1] = _mm_mul_ps(aWorld.m_RotateRow1, vScale);
    mWorld.r[2] = _mm_mul_ps(aWorld.m_RotateRow2, vScale);
    mWorld.r[3] = vTrans;

    DirectX::XMMATRIX mT = DirectX::XMMatrixTranspose(mWorld);
    pDest[0] = mT.r[0];
    pDest[1] = mT.r[1];
    pDest[2] = mT.r[2];
}
}   // namespace f4m_14288eac0

// @f4 0x14288eb90
namespace f4m_14288eb90 {
int FUN_14288eb90(void* self) { return 106496; }
}   // namespace f4m_14288eb90

// @f4 0x14288eba0
namespace f4m_14288eba0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14288eba0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14288eba0

// @f4 0x14288ebb0
namespace f4m_14288ebb0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14288ebb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14288ebb0

// @f4 0x14288ec40
namespace f4m_14288ec40 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14288ec40(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14288ec40

// @f4 0x14288ec60
namespace f4m_14288ec60 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14288ec60(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14288ec60

// @f4 0x14288ec90
namespace f4m_14288ec90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSWaterShader (src: RTTI)
struct BSWaterShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSWaterShader@@6B@
extern const void* const DAT_143099dd8[];
// src: RTTI vtable ??_7BSWaterShader@@6BBSReloadShaderI@@@
extern const void* const DAT_143099e48[];
extern void* DAT_146732cf0;
void FUN_142890d10(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSWaterShader vtable)
BSWaterShader* BSWaterShader_ScalarDeletingDestructor(BSWaterShader* object, uint32_t flags)
{
    object->vtable = DAT_143099dd8;
    object->vtableBSReloadShaderI = DAT_143099e48;
    DAT_146732cf0 = 0;
    FUN_142890d10(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14288ec90

// @f4 0x14288ee50
namespace f4m_14288ee50 {
// An effect parameter; its deleting destructor lives in virtual slot 0.
// src: PDB 1.10.155
struct ImageSpaceEffectParam {
    virtual void dtr_ImageSpaceEffectParam(int flags) = 0;
};

// Reference-counted shape; slot 1 releases the object when the count reaches zero.
// src: PDB 1.10.155
struct BSTriShape {
    virtual void dtr_BSTriShape() = 0;
    virtual void DeleteThis() = 0;
    volatile long m_uiRefCount;
};

struct EffectParamArray {
    void* vftable;
    ImageSpaceEffectParam** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

struct ImageSpaceEffectWaterDisplacement {
    void* vftable;
    bool bIsActive;
    bool bParamsChanged;
    char pad0[6];
    EffectParamArray pEffectList;
    EffectParamArray pEffectParamList;
    char pad1[0x70];
    BSTriShape* spPartialScreenTriShape;

    ~ImageSpaceEffectWaterDisplacement();  // src: PDB 1.10.155
};

extern "C" unsigned char DAT_143099ed8[];
extern "C" void FUN_1428ce190(void* thisPtr);

ImageSpaceEffectWaterDisplacement::~ImageSpaceEffectWaterDisplacement()
{
    vftable = DAT_143099ed8;

    for (unsigned int i = 0; i < 9; ++i) {
        ImageSpaceEffectParam* param = pEffectParamList.m_pBase[i];
        if (param != nullptr) {
            param->dtr_ImageSpaceEffectParam(1);
            if (i >= pEffectParamList.m_usSize) {
                pEffectParamList.m_usSize = static_cast<uint16_t>(i + 1);
            } else {
                if (pEffectParamList.m_pBase[i] != nullptr) {
                    --pEffectParamList.m_usESize;
                }
            }
            pEffectParamList.m_pBase[i] = nullptr;
        }
    }

    BSTriShape* shape = spPartialScreenTriShape;
    if (shape != nullptr) {
        uint32_t newRefCount = _InterlockedDecrement(&shape->m_uiRefCount);
        if (newRefCount == 0) {
            shape->DeleteThis();
        }
    }

    FUN_1428ce190(this);
}
}   // namespace f4m_14288ee50

// @f4 0x14288ef10
namespace f4m_14288ef10 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int* state);
void* FUN_141b0efd0(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass { char passState[0xc]; bool useRenderTarget; };
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    char effectState[0xa0];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* FUN_14282c200(void* storage);
void FUN_1401e0c80(ShaderPass*, unsigned textures, unsigned targets);
void FUN_1428ce7e0(ImageEffect*, unsigned passCount);
void FUN_142805d00(RenderTargets*, unsigned count);
void FUN_1428ce830(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, false);
    return storage ? FUN_14282c200(storage) : 0;
}

void FUN_14288ef10(ImageEffect* effect, ImageManager* manager)
{
    FUN_1428ce7e0(effect, 9);
    FUN_142805d00(&effect->targets, 2);
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[141]);
        shader->enabled = false;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(0, pass);
        FUN_1428ce830(effect, 0, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[142]);
        shader->enabled = false;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(1, pass);
        FUN_1428ce830(effect, 1, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[143]);
        shader->enabled = false;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(2, pass);
        FUN_1428ce830(effect, 2, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[144]);
        shader->enabled = false;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(3, pass);
        FUN_1428ce830(effect, 3, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[145]);
        shader->enabled = false;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(4, pass);
        FUN_1428ce830(effect, 4, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[146]);
        shader->enabled = false;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(5, pass);
        FUN_1428ce830(effect, 5, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[147]);
        shader->enabled = false;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(6, pass);
        FUN_1428ce830(effect, 6, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[148]);
        shader->enabled = false;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(7, pass);
        FUN_1428ce830(effect, 7, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[149]);
        shader->enabled = false;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(8, pass);
        FUN_1428ce830(effect, 8, *shader, pass, 0);
    }
}
}   // namespace f4m_14288ef10
