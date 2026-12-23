// src/f4staging/f4blk_142880000_c_o2_mnipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3A.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x14288c020
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14288c020 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern "C" float __cdecl powf(float, float);

struct NiColor {
    float r, g, b;
    NiColor Linearize() const {
        NiColor result;
        result.r = powf(r, 2.2f);
        result.g = powf(g, 2.2f);
        result.b = powf(b, 2.2f);
        return result;
    }
    NiColor operator*(float scale) const {
        NiColor result = *this;
        result *= scale;
        return result;
    }
    NiColor &operator*=(float scale) {
        r *= scale;
        g *= scale;
        b *= scale;
        return *this;
    }
};

struct NiColorA {
    float r, g, b, a;
};

struct ClipVolume {
    NiPoint3 kMin;
    NiPoint3 kMax;
};

struct WaterRenderState {
    unsigned dirty, stageMasks[4], vertexViewsDirty;
    char pipelineData[0xa8 - 0x18];
    unsigned depthMode, stencilMode, stencilState, stencilReference;
    unsigned rasterState, cullMode, depthBias, rasterOptions;
    unsigned blendMode, blendOptions, writeMode;
    char textureState[0x620 - 0xd4];
    void *vertexConstants;
    void *otherVertexConstants[2];
    void *pixelConstants;
    char bufferState[0x6b0 - 0x640];
    NiPoint3 posAdjust;
    char cameraState[0x720 - 0x6bc];
    __m128 viewMat[3];
};
struct WaterRenderContext {
    char rendererData[0x1b70];
    WaterRenderState state;
};

struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
    void *baseMethods[7];
    BindBuffers VSSetConstantBuffers;
    void *drawMethods[7];
    void (*Unmap)(DeviceContext *, void *, unsigned);
    BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
    DeviceMethods *methods;
};

struct WaterLayout {
    unsigned char shaderData[0x58];
    unsigned char offsets[0x20];
};
namespace BSGraphics {
class ConstantGroup {
  public:
    void *buffer;
    float *data;
};

class PixelShader : public WaterLayout {};
class VertexShader : public WaterLayout {};
enum ConstantGroupLevel { Technique = 0 };
class Renderer {
  public:
    void ClearPixelShader();
    ConstantGroup *GetShaderConstantGroup(PixelShader *apShader, ConstantGroupLevel aeLevel);
    ConstantGroup *GetShaderConstantGroup(VertexShader *apShader, ConstantGroupLevel aeLevel);
};
}
using BSGraphics::ConstantGroup;

struct SunLight {
    char lightData[0x12c];
    NiColor diffuse;
    char fadeData[0x144 - 0x138];
    float fade;
    char shadowData[0x170 - 0x148];
    NiPoint3 direction;
};
struct SunHolder {
    char holderData[0xb8];
    SunLight *light;
};
struct ShadowSceneState {
    char sceneData[0x1f8];
    SunHolder *sun;
};

namespace BSGraphics {
class RenderTargetManager {
  public:
    unsigned int QCurrentRenderTargetWidth() const;
    unsigned int QCurrentRenderTargetHeight() const;
};
void CheckCurrentThread();
}
using BSGraphics::Renderer;
using BSGraphics::RenderTargetManager;
extern Renderer DAT_1461e0900;
extern RenderTargetManager DAT_14384fd30;
extern WaterRenderContext *DAT_1461ddc68;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern __declspec(thread) WaterRenderContext *DAT_146a8cb20;
extern BSGraphics::VertexShader *DAT_146732e10;
extern BSGraphics::PixelShader *DAT_146732e28;
extern ShadowSceneState *DAT_146721b70;
extern float DAT_143850cb8, DAT_143850cbc;
extern float DAT_146722d2c;
extern float DAT_1438ca220, DAT_1438ca230, DAT_1438c9db8;
extern NiColorA DAT_146722240;
extern float DAT_146722200[];
extern NiPoint3 DAT_146721d0c, DAT_146721d18;

namespace BSWaterShaderMacros {
unsigned int GetVertexShaderID(unsigned int auiID);
unsigned int GetPixelShaderID(unsigned int auiID);
}

static __forceinline WaterRenderState &currentState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
static __forceinline void setCullMode(unsigned mode) {
    WaterRenderState &state = currentState();
    if (state.cullMode != mode) {
        state.dirty |= 8;
        state.cullMode = mode;
    }
}
static __forceinline void setBlendMode(unsigned mode) {
    WaterRenderState &state = currentState();
    if (state.blendMode != mode) {
        state.dirty |= 16;
        state.blendMode = mode;
    }
}
static __forceinline void setWriteMode(unsigned mode) {
    WaterRenderState &state = currentState();
    if (state.writeMode != mode) {
        state.dirty |= 16;
        state.writeMode = mode;
    }
}
static __forceinline void setDepthMode(unsigned mode) {
    WaterRenderState &state = currentState();
    if (state.depthMode != mode) {
        state.dirty |= 4;
        state.depthMode = mode;
    }
}
static __forceinline void setStencil(unsigned mode, unsigned reference) {
    WaterRenderState &state = currentState();
    if (state.stencilMode != mode || state.stencilReference != reference) {
        state.dirty |= 4;
        state.stencilMode = mode;
        state.stencilReference = reference;
    }
}
static __forceinline unsigned specularLights(unsigned pass) {
    unsigned mode = (pass >> 13) & 15;
    return mode < 8 ? mode : 0;
}
static __forceinline void flushVertexConstants(ConstantGroup *group) {
    BSGraphics::CheckCurrentThread();
    if (group->buffer)
        DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group->buffer, 0);
    BSGraphics::CheckCurrentThread();
    WaterRenderState &state = currentState();
    if (group->buffer != state.vertexConstants) {
        DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 0, 1, &group->buffer);
        state.vertexConstants = group->buffer;
    }
}
static __forceinline void flushPixelConstants(ConstantGroup *group) {
    BSGraphics::CheckCurrentThread();
    if (group->buffer)
        DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group->buffer, 0);
    BSGraphics::CheckCurrentThread();
    WaterRenderState &state = currentState();
    if (group->buffer != state.pixelConstants) {
        DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 0, 1, &group->buffer);
        state.pixelConstants = group->buffer;
    }
}

enum WaterPassFlags {
    Reflection = 4,
    ScreenSpaceReflection = 0x200,
    Vertices = 0x400,
    DepthOnly = 0x800,
    DepthPixel = 0x1000
};

class BSShader {
  public:
    virtual bool SetupTechnique(unsigned int auiCurrentPass);

  protected:
    bool BeginTechnique(unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
    char shaderState[0x110];
};
class BSWaterShader : public BSShader {
  public:
    unsigned int uiCurrentDecl;
    unsigned int uiCurrentTechniqueID;
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
};

// src: PC_PDB_2019 0x14288c020
bool BSWaterShader::SetupTechnique(unsigned int auiCurrentPass) {
    unsigned vertexShader = BSWaterShaderMacros::GetVertexShaderID(auiCurrentPass);
    unsigned pixelShader = BSWaterShaderMacros::GetPixelShaderID(auiCurrentPass);
    bool result = BeginTechnique(vertexShader, 0, 0, pixelShader);
    if (result) {
        bool vertexOnly = false;
        bool usePixel = true;
        uiCurrentTechniqueID = auiCurrentPass;
        unsigned mode = (auiCurrentPass >> 13) & 15;
        bool screenSpace;
        setCullMode(0);
        setBlendMode(0);
        if (specularLights(auiCurrentPass) != 0)
            setBlendMode(2);
        if (mode == 12) {
            setWriteMode(1);
            setBlendMode(1);
        }
        if (!(auiCurrentPass & Reflection) && (auiCurrentPass & ScreenSpaceReflection)) {
            screenSpace = true;
            setBlendMode(0);
            setWriteMode(2);
            setStencil(1, 1);
            setDepthMode(1);
        } else {
            screenSpace = false;
        }
        if (auiCurrentPass & DepthOnly) {
            setDepthMode(3);
            if (!(auiCurrentPass & DepthPixel)) {
                DAT_1461e0900.ClearPixelShader();
                usePixel = false;
            }
        } else {
            setDepthMode(1);
            if (!screenSpace)
                setStencil(0, 255);
        }
        if (mode == 9 || mode == 10)
            vertexOnly = true;
        if (usePixel && !vertexOnly) {
            ConstantGroup *pixel = DAT_1461e0900.GetShaderConstantGroup(DAT_146732e28, BSGraphics::Technique);
            unsigned char slot = DAT_146732e28->offsets[23];
            if (slot != 255) {
                // The mapped constant slot is separate from the renderer globals.
                float *__restrict sizes = pixel->data + slot;
                sizes[0] = 1.0f / (float)DAT_14384fd30.QCurrentRenderTargetWidth();
                sizes[1] = 1.0f / (float)DAT_14384fd30.QCurrentRenderTargetHeight();
                sizes[2] = 1.0f / DAT_143850cb8;
                sizes[3] = 1.0f / DAT_143850cbc;
            }
            slot = DAT_146732e28->offsets[13];
            if (slot != 255) {
                SunLight *sun = DAT_146721b70->sun->light;
                __declspec(align(16)) NiPoint3A vect(
                    NiPoint3(-sun->direction.x, -sun->direction.y, -sun->direction.z));
                __m128 v = _mm_load_ps(&vect.x);
                float *direction = pixel->data + slot;
                WaterRenderState &state = currentState();
                __m128 view = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0), state.viewMat[0]),
                                                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), state.viewMat[1])),
                                         _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), state.viewMat[2]));
                _mm_store_ss(&direction[0], view);
                _mm_store_ss(&direction[1], _mm_shuffle_ps(view, view, 0x55));
                _mm_store_ss(&direction[2], _mm_shuffle_ps(view, view, 0xaa));
                direction[3] = DAT_146722d2c;

                slot = DAT_146732e28->offsets[14];
                NiColorA &color = slot != 255 ? *reinterpret_cast<NiColorA *>(pixel->data + slot) : DAT_146722240;
                float dimmer = sun->fade;
                NiColor kcolor = sun->diffuse.Linearize() * dimmer;
                color.r = kcolor.r;
                color.g = kcolor.g;
                color.b = kcolor.b;
                color.a = DAT_1438ca220;
            }
            slot = DAT_146732e28->offsets[24];
            if (slot != 255) {
                NiPoint2 *params = reinterpret_cast<NiPoint2 *>(pixel->data + slot);
                if (params) {
                    params->x = DAT_1438ca230;
                    params->y = DAT_1438c9db8;
                }
            }
            if (auiCurrentPass & Vertices) {
                ConstantGroup *vertex =
                    DAT_1461e0900.GetShaderConstantGroup(DAT_146732e10, BSGraphics::Technique);
                WaterRenderState &state = currentState();
                slot = DAT_146732e10->offsets[23];
                float *volume = slot != 255 ? vertex->data + slot : DAT_146722200;
                ClipVolume adjustedClipVolume;
                adjustedClipVolume.kMin = DAT_146721d0c - state.posAdjust;
                adjustedClipVolume.kMax = DAT_146721d18 * 1.5f;
                memcpy_s(volume, sizeof(NiPoint3), &adjustedClipVolume.kMin, sizeof(NiPoint3));
                memcpy_s(volume + 4, sizeof(NiPoint3), &adjustedClipVolume.kMax, sizeof(NiPoint3));
                flushVertexConstants(vertex);
            }
            flushPixelConstants(pixel);
        }
    }
    return result;
}
}   // namespace f4m_14288c020
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
