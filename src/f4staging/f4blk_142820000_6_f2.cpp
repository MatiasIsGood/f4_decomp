// src/f4staging/f4blk_142820000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x142826a20
namespace f4m_142826a20 {
struct BinaryInput {
    struct Methods {
        void* unknown[5];
        size_t (*read)(BinaryInput*, void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Read(T& value) {
        position += methods->read(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t unknown00[8];
    uint32_t version;
    uint8_t unknown0C[0x38c];
    BinaryInput* input;
};

void FUN_141ba9980(float components[3], NiStream& stream);

struct BSLightingShaderMaterial {
    uint8_t unknown00[0x38];
    float specularColor[3];
    uint8_t unknown44[0x2c];
    uint32_t textureClampMode;
    uint8_t unknown74[0xc];
    float materialAlpha;
    float refractionPower;
    float smoothness;
    float specularColorScale;
    float fresnelPower;
    float wetSpecularScale;
    float wetSpecularPowerScale;
    float wetSpecularMinimum;
    float wetEnvironmentMapScale;
    float wetFresnelPower;
    float wetMetalness;
    float subSurfaceLightRolloff;
    float rimLightPower;
    float backLightPower;
    float lookupScale;

    void LoadBinary(NiStream* stream);
};

// src: BSLightingShaderMaterial RTTI for the owner, CommonLibF4 BSShaderMaterial.h for the method and material field order.
void BSLightingShaderMaterial::LoadBinary(NiStream* stream) {
    stream->input->Read(textureClampMode);
    stream->input->Read(materialAlpha);
    stream->input->Read(refractionPower);
    stream->input->Read(smoothness);
    FUN_141ba9980(specularColor, *stream);
    stream->input->Read(specularColorScale);
    stream->input->Read(subSurfaceLightRolloff);
    stream->input->Read(rimLightPower);
    if (rimLightPower == FLT_MAX)
        stream->input->Read(backLightPower);
    if (stream->version >= 122)
        stream->input->Read(lookupScale);
    if (stream->version >= 124) {
        stream->input->Read(fresnelPower);
        stream->input->Read(wetSpecularScale);
        stream->input->Read(wetSpecularPowerScale);
        stream->input->Read(wetSpecularMinimum);
        stream->input->Read(wetEnvironmentMapScale);
        stream->input->Read(wetFresnelPower);
        stream->input->Read(wetMetalness);
    }
}


}   // namespace f4m_142826a20
