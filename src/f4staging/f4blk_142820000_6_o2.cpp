// src/f4staging/f4blk_142820000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x142826340
namespace f4m_142826340 {
extern void* DAT_146722da8;

void* FUN_142826340()
{
    return DAT_146722da8;
}
}   // namespace f4m_142826340

// @f4 0x1428266e0
namespace f4m_1428266e0 {
// One reference-counted object: vtable at +0x00 (slot 1 is DeleteThis), refcount at +0x08.
class RefObject {
public:
    virtual ~RefObject() {}
    virtual void DeleteThis() {}

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        long refCount = _InterlockedDecrement(&m_uiRefCount);
        if (refCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;  // +0x08
};

// Owns one reference to a RefObject; assigning null releases the old object.
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* rhs) {
        if (m_pObject != rhs) {
            if (rhs) rhs->IncRefCount();
            T* old = m_pObject;
            m_pObject = rhs;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSLightingShaderMaterial {
public:
    char m_unk00[0x48];
    BSTSmartPointer<RefObject> m_diffuseTexture;      // +0x48
    BSTSmartPointer<RefObject> m_normalTexture;       // +0x50
    BSTSmartPointer<RefObject> m_specularTexture;     // +0x58
    BSTSmartPointer<RefObject> m_environmentTexture;  // +0x60
};

// src: RTTI (BSLightingShaderMaterial, virtual function slot 10)
void FUN_1428266e0(BSLightingShaderMaterial* self) {
    self->m_diffuseTexture = 0;
    self->m_normalTexture = 0;
    self->m_specularTexture = 0;
    self->m_environmentTexture = 0;
}
}   // namespace f4m_1428266e0

// @f4 0x142826770
namespace f4m_142826770 {
struct MaterialTexture_142826770;

struct BSLightingShaderMaterial {
    char unknown[0x48];
    MaterialTexture_142826770* textures[4];

    uint32_t FUN_142826770(MaterialTexture_142826770** output) const;
};

uint32_t BSLightingShaderMaterial::FUN_142826770(MaterialTexture_142826770** output) const
{
    uint32_t count = 0;
    for (unsigned i = 0; i < 4; ++i) {
        if (textures[i]) {
            output[count++] = textures[i];
        }
    }
    return count;
}
}   // namespace f4m_142826770

// @f4 0x1428267d0
namespace f4m_1428267d0 {
struct BinaryOutput {
    struct Methods {
        void* unknown[6];
        size_t (*write)(BinaryOutput*, const void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Write(const T& value) {
        position += methods->write(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};

void FUN_141ba9a10(const float components[3], NiStream& stream);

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

    void SaveBinary(NiStream* stream);
};

// src: BSLightingShaderMaterial RTTI for the owner, CommonLibF4 BSShaderMaterial.h for the method and material field order.
void BSLightingShaderMaterial::SaveBinary(NiStream* stream) {
    stream->output->Write(textureClampMode);
    stream->output->Write(materialAlpha);
    stream->output->Write(refractionPower);
    stream->output->Write(smoothness);
    FUN_141ba9a10(specularColor, *stream);
    stream->output->Write(specularColorScale);
    stream->output->Write(subSurfaceLightRolloff);
    float limit = FLT_MAX;
    stream->output->Write(limit);
    stream->output->Write(backLightPower);
    stream->output->Write(lookupScale);
    stream->output->Write(fresnelPower);
    stream->output->Write(wetSpecularScale);
    stream->output->Write(wetSpecularPowerScale);
    stream->output->Write(wetSpecularMinimum);
    stream->output->Write(wetEnvironmentMapScale);
    stream->output->Write(wetFresnelPower);
    stream->output->Write(wetMetalness);
}
}   // namespace f4m_1428267d0

// @f4 0x142826c90
namespace f4m_142826c90 {
int FUN_142826c90()
{
    return 0;
}
}   // namespace f4m_142826c90

// @f4 0x142826ca0
namespace f4m_142826ca0 {
int FUN_142826ca0(void* self) { return 2; }
}   // namespace f4m_142826ca0
