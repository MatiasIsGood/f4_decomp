// src/f4staging/f4blk_142870000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142878120
namespace f4m_142878120 {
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

struct BSDFCompositeShader {
    void FUN_142878120();
};

void BSDFCompositeShader::FUN_142878120()
{
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.ModeC0() != 0) {
            state.Dirty() |= 8;
            state.ModeC0() = 0;
        }
    }
    StateOf(DAT_146a8cb20).SetBlendMode(3);
}
}   // namespace f4m_142878120

// @f4 0x1428781b0
namespace f4m_1428781b0 {
unsigned int FUN_1428781b0(const void* context, unsigned int value)
{
    return value & 0x7u;
}
}   // namespace f4m_1428781b0

// @f4 0x1428781c0
namespace f4m_1428781c0 {
int __cdecl FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class BSShader {
public:
    virtual ~BSShader();
};

class BSDFCompositeShader : public BSShader {
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize);
};

// src: PC_PDB_2019 0x1428781c0
void BSDFCompositeShader::GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize)
{
    FormatTextBuffer(apBuffer, auiBufferSize, "BSDFComposite");
    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Tx");
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Base");
    if (auiTechniqueID & 0x10)
        strcat_s(apBuffer, auiBufferSize, "Geom");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Envmap");
    if (auiTechniqueID & (1u << 0xb))
        strcat_s(apBuffer, auiBufferSize, "Sslr");
    if (auiTechniqueID & (1u << 0xc))
        strcat_s(apBuffer, auiBufferSize, "Decal");
    if (auiTechniqueID & (1u << 0x10))
        strcat_s(apBuffer, auiBufferSize, "Tilelight");
    if (auiTechniqueID & (1u << 0x11))
        strcat_s(apBuffer, auiBufferSize, "Wetness");
    if (auiTechniqueID & (1u << 0x9))
        strcat_s(apBuffer, auiBufferSize, "ApplyAO");
}
}   // namespace f4m_1428781c0

// @f4 0x1428782f0
namespace f4m_1428782f0 {
class BSDFCompositeShader;

unsigned int FUN_1428782f0(const BSDFCompositeShader*)
{
    return 3u;
}
}   // namespace f4m_1428782f0

// @f4 0x142878300
namespace f4m_142878300 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142878300(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142878300

// @f4 0x142878310
namespace f4m_142878310 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142878310(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142878310

// @f4 0x1428783a0
namespace f4m_1428783a0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428783a0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428783a0

// @f4 0x1428783c0
namespace f4m_1428783c0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428783c0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428783c0

// @f4 0x1428783f0
namespace f4m_1428783f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x108];
    Object2* m120; // +0x120
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_143098da8[];
extern unsigned char DAT_143098e18[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_146732948;
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_142890d10(void*);

void* FUN_1428783f0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_143098da8;
    apArg1->m10 = DAT_143098e18;
    DAT_146732948 = 0;
    if (apArg1->m120 != 0)
    {
        Object2* value = apArg1->m120;
        if (_InterlockedDecrement((long*)&apArg1->m120->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    FUN_142890d10(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428783f0

// @f4 0x142878490
namespace f4m_142878490 {
// NVIDIA GameWorks god rays library (import names from the executable).
struct ID3D11Device;
struct GFSDK_GodraysLib_Ctx;
struct gfsdk_new_delete_t;
enum GFSDK_GodraysLib_Status
{
    GFSDK_GodraysLib_Status_Ok = 0
};

__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_OpenDX(unsigned int version, GFSDK_GodraysLib_Ctx** ctx,
                                                                      ID3D11Device* const device, unsigned int flags,
                                                                      gfsdk_new_delete_t* allocator);

// One quality preset, 16 bytes.
struct GodraysQualityPreset
{
    uint32_t values[4];
};

extern bool DAT_1438c9ef0;                     // god rays enabled
extern int DAT_1438c9f08;                      // god rays quality
extern ID3D11Device* DAT_1461e0958;            // renderer device
extern GFSDK_GodraysLib_Ctx* DAT_146732978;    // library context
extern GodraysQualityPreset DAT_143099000[4];  // presets by quality
extern GodraysQualityPreset* DAT_146732950;    // current preset
extern bool DAT_146732958;
extern bool DAT_146732959;
extern bool DAT_14673295a;
extern uint32_t DAT_14673295c;
extern float DAT_146732964;
extern float DAT_146732968;
extern uint32_t DAT_14673296c;
extern float DAT_146732970;
extern void* DAT_146732980;
extern uint32_t DAT_146732988;
extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
extern const float DAT_142c4b198;

// src: reasoned name (opens the NVIDIA god rays library and resets its settings).
void InitGodrays()
{
    if (DAT_1438c9ef0) {
        GFSDK_GodraysLib_OpenDX(0x10002, &DAT_146732978, DAT_1461e0958, 0, 0);
        DAT_146732958 = false;
        DAT_146732959 = false;
        DAT_14673295c = 0;
        DAT_146732964 = DAT_142c48d60;
        DAT_146732968 = DAT_142c4b1f0;
        DAT_146732970 = DAT_142c4b198;
        DAT_14673295a = false;
        DAT_146732980 = 0;
        DAT_146732988 = 0;
        DAT_14673296c = 0;
        int quality = DAT_1438c9f08;
        if (quality > 3) {
            quality = 3;
        } else if (quality < 0) {
            quality = 0;
        }
        DAT_146732950 = &DAT_143099000[quality];
    }
}
}   // namespace f4m_142878490

// @f4 0x142878560
namespace f4m_142878560 {
extern unsigned char DAT_1438c9ef0;
extern unsigned __int64 DAT_146732978;

struct GFSDK_GodraysLib_Ctx;                 // src: PDB 1.10.155
enum GFSDK_GodraysLib_Status { GFSDK_GodraysLib_OK = 0 }; // src: PDB 1.10.155

__declspec(dllimport) GFSDK_GodraysLib_Status __cdecl GFSDK_GodraysLib_Close(GFSDK_GodraysLib_Ctx* ctx); // src: PDB 1.10.155

// NVGodrays::Shutdown  // src: PDB 1.10.155
void FUN_142878560()
{
    if (DAT_1438c9ef0 == 1)
        GFSDK_GodraysLib_Close((GFSDK_GodraysLib_Ctx*)DAT_146732978);
}
}   // namespace f4m_142878560

// @f4 0x142878580
namespace f4m_142878580 {
extern uint8_t DAT_1438c9ef0;
extern uint8_t DAT_146732958;

bool FUN_142878580()
{
    if (DAT_1438c9ef0 != 0) {
        if (DAT_146732958 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142878580

// @f4 0x1428785a0
namespace f4m_1428785a0 {
extern uint64_t DAT_146732950;

void FUN_1428785a0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        const uint64_t value1 = DAT_146732950;
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
        *reinterpret_cast<uint32_t*>(arg1) = value2;
        if (!(arg2 == 0)) {
            const uint64_t value4 = DAT_146732950;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + 0x4);
            *reinterpret_cast<uint32_t*>(arg2) = value5;
            return;
        }
        return;
    }
    if (!(arg2 == 0)) {
        const uint64_t value1 = DAT_146732950;
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x4);
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        return;
    }
    return;
}
}   // namespace f4m_1428785a0

// @f4 0x142878dc0
namespace f4m_142878dc0 {
struct IUnk {
    virtual long QueryInterface(void *, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11DepthStencilView : IUnk {};
struct GFSDK_GodraysLib_Ctx;
enum GFSDK_GodraysLib_Status { GFSDK_GODRAYS_STATUS_OK = 0 };
__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_GetInternalDepth(
    GFSDK_GodraysLib_Ctx *, ID3D11DepthStencilView **);

struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xc];
    bool useTexture;
    unsigned char renderBindings[0xa8 - 0x29];
    unsigned int depthMode;
};
struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};
extern __declspec(thread) RenderPassContext *DAT_146a8cb20;
extern RenderPassContext *DAT_1461ddc68;
inline RenderPassState &CurrentPassState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
struct DepthEntry {
    IUnk *res;
    IUnk *views[4][4];
    IUnk *a, *b;
};
struct Quality {
    unsigned bufferSize;
};
extern RenderTargetManager DAT_14384fd30;
extern DepthEntry DAT_1461e2658[];
extern unsigned char DAT_1461e0900;
extern GFSDK_GodraysLib_Ctx *DAT_146732978;
extern const Quality *DAT_146732950;
extern unsigned DAT_146541f68, DAT_146541f6c;

extern unsigned int FUN_141d33130(void *self, int aTarget);
extern void FUN_141d31940(void *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void FUN_141d318b0(void *self, int aIndex, int aRenderTarget, int aMode);
extern void FUN_141d0b020(void *self, void *arShadowState, unsigned int aiWidth, unsigned int aiHeight, bool abForceMatchRenderTarget);

static inline void SafeRelease(IUnk *&p) {
    if (p) {
        p->Release();
        p = 0;
    }
}

// src: PC_PDB_2019 0x142878dc0
namespace NVGodrays {
void SetupDepthPass() {
    ID3D11DepthStencilView *pLibDepthTarget;
    GFSDK_GodraysLib_GetInternalDepth(DAT_146732978, &pLibDepthTarget);
    DepthEntry &e = DAT_1461e2658[FUN_141d33130(&DAT_14384fd30, 10)];
    if (e.views[0][0] != pLibDepthTarget) {
        IUnk **p = &e.views[0][0];
        for (int i = 0; i < 4; i++, p++) {
            SafeRelease(p[0]);
            SafeRelease(p[4]);
            SafeRelease(p[8]);
            SafeRelease(p[12]);
        }
        SafeRelease(e.res);
        SafeRelease(e.a);
        SafeRelease(e.b);
        e.views[0][0] = pLibDepthTarget;
        pLibDepthTarget->AddRef();
    }
    {
        RenderPassState &state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    FUN_141d31940(&DAT_14384fd30, 10, 3, 0, false);
    {
        RenderPassState &state = CurrentPassState();
        state.dirty |= 1;
        state.useTexture = false;
    }
    for (unsigned i = 0; i < 8; i++)
        FUN_141d318b0(&DAT_14384fd30, i, -1, 3);
    unsigned shift = DAT_146732950->bufferSize;
    unsigned w = DAT_146541f68 >> shift;
    unsigned h = DAT_146541f6c >> shift;
    FUN_141d0b020(&DAT_1461e0900, &CurrentPassState(), w, h, false);
}
}
}   // namespace f4m_142878dc0
