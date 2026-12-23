// src/f4staging/f4blk_142880000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14288c850
namespace f4m_14288c850 {
struct WaterColor {
    float r, g, b, a;

    WaterColor operator*(const WaterColor &other) const {
        WaterColor result = *this;
        result.r *= other.r;
        result.g *= other.g;
        result.b *= other.b;
        result.a *= other.a;
        return result;
    }
};

struct BSShaderMaterial {
    char materialState[0x58];
};
struct BSWaterShaderMaterial : BSShaderMaterial {
    WaterColor shallow, deep, reflection, alternateShallow, refraction, specular;
    WaterColor surface, waveParameters[4], textureParameters[3], depthParameters;
};
struct BSWaterShader {
    char shaderState[0x11c];
    unsigned technique;
    void SetupMaterial(const BSShaderMaterial *material);
};
struct WaterLayout {
    unsigned char shaderData[0x58];
    unsigned char offsets[0x18];
};
struct ConstantGroup {
    void *buffer;
    float *data;
    WaterColor &at(unsigned char offset) {
        return *reinterpret_cast<WaterColor *>(data + offset);
    }
};
struct MappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
    void *baseMethods[7];
    BindBuffers VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(DeviceContext *, void *, unsigned);
    BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
    DeviceMethods *methods;
};
struct WaterBindings {
    char pipelineState[0x628];
    void *vertex;
    void *otherVertexBuffers[2];
    void *pixel;
};
struct WaterRenderer {
    char rendererData[0x1b70];
    WaterBindings bindings;
};
struct ShaderManager;
extern ShaderManager DAT_1461e0900;
extern WaterRenderer *DAT_1461ddc68;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern __declspec(thread) WaterRenderer *DAT_146a8cb20;
extern WaterLayout *DAT_146732e10, *DAT_146732e28;
extern WaterColor DAT_146722240, DAT_146723070;
extern WaterColor DAT_146732d00, DAT_146732d10, DAT_146732d20, DAT_146732d30;
extern bool DAT_146732cf8;
extern void FUN_141d1ebb0();
extern ConstantGroup *FUN_141d099e0(WaterRenderer *, WaterLayout *, unsigned);
extern ConstantGroup *FUN_142803c80(ShaderManager *, WaterLayout *, unsigned);
extern void FUN_142801e40(ShaderManager *, ConstantGroup *, ConstantGroup *);

static inline WaterBindings &currentBindings() {
    return DAT_146a8cb20 ? DAT_146a8cb20->bindings : DAT_1461ddc68->bindings;
}
static inline void copyConstant(ConstantGroup &group, unsigned char slot, const WaterColor &value) {
    if (slot != 255)
        group.at(slot) = value;
}

// src: RTTI BSWaterShader, slot 4 of BSShader
void BSWaterShader::SetupMaterial(const BSShaderMaterial *material) {
    const BSWaterShaderMaterial &water = *static_cast<const BSWaterShaderMaterial *>(material);
    unsigned mode = (technique >> 13) & 15;
    bool vertexOnly = false;
    bool usePixel = true;
    if ((technique & (1u << 11)) && !(technique & (1u << 12)))
        usePixel = false;
    if (mode == 9 || mode == 10)
        vertexOnly = true;
    WaterLayout *layout = DAT_146732e10;
    FUN_141d1ebb0();
    ConstantGroup &vertex = *FUN_141d099e0(DAT_146a8cb20, layout, 1);
    if (vertex.buffer) {
        MappedResource mapped;
        DAT_146a8cb18->methods->Map(DAT_146a8cb18, vertex.buffer, 0, 4, 0, &mapped);
        vertex.data = static_cast<float *>(mapped.data);
    }
    ConstantGroup *pixel = 0;
    if (usePixel)
        pixel = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 1);
    if (!vertexOnly) {
        if (mode != 12) {
            copyConstant(vertex, DAT_146732e10->offsets[20], water.textureParameters[0]);
            copyConstant(vertex, DAT_146732e10->offsets[21], water.textureParameters[1]);
            copyConstant(vertex, DAT_146732e10->offsets[22], water.textureParameters[2]);
            if (DAT_146732e28->offsets[5] != 255 && DAT_146732e28->offsets[6] != 255 && usePixel) {
                unsigned char second = DAT_146732e28->offsets[5];
                unsigned char third = DAT_146732e28->offsets[6];
                unsigned char first = DAT_146732e28->offsets[4];
                WaterColor &lo = first != 255 ? pixel->at(first) : DAT_146722240;
                WaterColor &mid = pixel->at(second);
                WaterColor &hi = pixel->at(third);
                if (technique & 32) {
                    lo = water.reflection * DAT_146723070;
                    mid = water.reflection * DAT_146723070;
                    hi = water.reflection * DAT_146723070;
                } else {
                    lo = DAT_146732d00;
                    mid = DAT_146732d10;
                    hi = DAT_146732d20;
                }
            }
            unsigned char slot = DAT_146732e28->offsets[12];
            if (slot != 255 && usePixel)
                pixel->at(slot) = water.surface;
            slot = DAT_146732e28->offsets[22];
            if (slot != 255 && usePixel)
                pixel->at(slot) = water.depthParameters;
        }
        if (usePixel) {
            copyConstant(*pixel, DAT_146732e28->offsets[18], water.waveParameters[0]);
            copyConstant(*pixel, DAT_146732e28->offsets[19], water.waveParameters[1]);
            copyConstant(*pixel, DAT_146732e28->offsets[20], water.waveParameters[2]);
            copyConstant(*pixel, DAT_146732e28->offsets[21], water.waveParameters[3]);
            unsigned char slot = DAT_146732e28->offsets[1];
            if (slot != 255) {
                WaterColor &color = pixel->at(slot);
                if (DAT_146732cf8)
                    color = water.alternateShallow * DAT_146723070;
                else
                    color = water.shallow * DAT_146723070;
            }
            slot = DAT_146732e28->offsets[2];
            if (slot != 255)
                pixel->at(slot) = water.deep * DAT_146723070;
            slot = DAT_146732e28->offsets[3];
            if (slot != 255)
                pixel->at(slot) = DAT_146732d30 * DAT_146723070;
            slot = DAT_146732e28->offsets[7];
            if (slot != 255)
                pixel->at(slot) = water.refraction * DAT_146723070;
            slot = DAT_146732e28->offsets[8];
            if (slot != 255)
                pixel->at(slot) = water.specular * DAT_146723070;
        }
    }
    if (usePixel && !vertexOnly) {
        FUN_142801e40(&DAT_1461e0900, &vertex, pixel);
        FUN_141d1ebb0();
        WaterBindings &state = currentBindings();
        if (vertex.buffer != state.vertex) {
            DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 1, 1, &vertex.buffer);
            state.vertex = vertex.buffer;
        }
        if (pixel->buffer != state.pixel) {
            DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 1, 1, &pixel->buffer);
            state.pixel = pixel->buffer;
        }
    } else {
        FUN_141d1ebb0();
        if (vertex.buffer)
            DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, vertex.buffer, 0);
        FUN_141d1ebb0();
        WaterBindings &state = currentBindings();
        if (vertex.buffer != state.vertex) {
            DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 1, 1, &vertex.buffer);
            state.vertex = vertex.buffer;
        }
    }
}
}   // namespace f4m_14288c850
