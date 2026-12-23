// src/f4staging/f4blk_140480000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <math.h>

// @f4 0x14048a400
namespace f4m_14048a400 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cec50[];
extern unsigned char DAT_1436cb140[];

void FUN_14048a400(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    if (value1 == 0) {
        return;
    }
    if (arg1 == 0) {
        return;
    }
    const uint64_t callResult1 = FUN_140153690(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = FUN_140152c90(value5);
    const uint64_t callResult4 = FUN_142936c62(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cec50), 0);
    *reinterpret_cast<uint64_t*>(arg2) = callResult4;
    return;
}
}   // namespace f4m_14048a400

// @f4 0x14048a470
namespace f4m_14048a470 {
struct PluginFile;
struct SoundDescriptor;

class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t formType;
};

class SpellItem : public TESForm {};
class TESImageSpace : public TESForm {};
class BGSMaterialType : public TESForm {};

PluginFile* FUN_140153690(TESForm* form, int index);
void FUN_1401549f0(uint32_t* id, PluginFile* file);
TESForm* FUN_140152c90(uint32_t id);
SoundDescriptor* FUN_14082f6b0(uint32_t id);
void FUN_140153d70(TESForm* form, bool linked);

template <class T>
union FormLink
{
    uint32_t id;
    T* form;

    void Resolve(TESForm* owner, uint32_t& formId)
    {
        formId = id;
        if (formId)
        {
            FUN_1401549f0(&formId, FUN_140153690(owner, -1));
            form = dynamic_cast<T*>(FUN_140152c90(formId));
        }
    }

    void Resolve(TESForm* owner)
    {
        uint32_t formId;
        Resolve(owner, formId);
    }
};

struct WaterTexture
{
    void* textureClass;
    const char* textureName;
};

struct WaterVisuals
{
    float depth;
    uint32_t shallowColor;
    uint32_t deepColor;
    float colorRanges[2];
    float depthAlphas[2];
    float alphaRanges[2];
    uint32_t underwaterColor;
    float underwaterFog[3];
    float normalMagnitudes[3];
    float reflectivity;
    float fresnel;
    float surfaceFalloff;
    float displacement[5];
    uint32_t reflectionColor;
    float sunSpecular[2];
    float sunSparkle[2];
    float interiorSpecular[3];
    float noiseWindDirections[3];
    float noiseWindSpeeds[3];
    float noiseAmplitudes[3];
    float noiseScales[3];
    float noiseFalloffs[3];
    float silt;
    uint32_t lightSilt;
    uint32_t darkSilt;
};

class TESWaterForm : public TESForm
{
public:
    void FUN_14048a470();

    void* fullNameComponent;
    const char* fullName;
    uint64_t waterState30;
    uint64_t waterState38;
    uint64_t waterState40;
    uint64_t waterState48;
    uint64_t waterState50;
    uint64_t waterState58;
    uint64_t waterState60;
    WaterTexture noiseTextures[3];
    uint32_t opacity;
    uint32_t surfaceFlags;
    FormLink<BGSMaterialType> material;
    FormLink<SoundDescriptor> ambientSound;
    WaterVisuals visuals;
    uint64_t waterState178;
    FormLink<TESWaterForm> variations[3];
    uint64_t waterState198;
    uint64_t waterState1A0;
    uint64_t waterState1A8;
    uint64_t waterState1B0;
    uint64_t waterState1B8;
    FormLink<SpellItem> consumeSpell;
    FormLink<SpellItem> contactSpell;
    uint64_t waterState1D0;
    uint64_t waterState1D8;
    uint64_t waterState1E0;
    uint64_t waterState1E8;
    uint64_t waterState1F0;
    uint64_t waterState1F8;
    uint64_t waterState200;
    FormLink<TESImageSpace> imageSpace;
};

// Resolve serialized water-form references after the plugins have loaded.
void TESWaterForm::FUN_14048a470()
{
    const uint8_t linkStatus = static_cast<uint8_t>(flags >> 3);
    if (linkStatus & 1u)
        return;

    uint32_t formId = ambientSound.id;
    if (formId)
    {
        FUN_1401549f0(&formId, FUN_140153690(this, -1));
        ambientSound.form = FUN_14082f6b0(formId);
    }
    consumeSpell.Resolve(this);
    contactSpell.Resolve(this);
    imageSpace.Resolve(this, formId);
    if (!imageSpace.form)
    {
        TESForm* fallback = FUN_140152c90(0x167);
        if (fallback && fallback->formType == 0x5c)
            imageSpace.form = static_cast<TESImageSpace*>(fallback);
    }

    FormLink<TESWaterForm>* variation = variations;
    for (size_t remaining = 3; remaining; --remaining, ++variation)
        variation->Resolve(this, formId);

    material.Resolve(this, formId);
    FUN_140153d70(this, true);
}
}   // namespace f4m_14048a470

// @f4 0x14048a6c0
namespace f4m_14048a6c0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt99By1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[153]) & 0x1;
}
}   // namespace f4m_14048a6c0

// @f4 0x14048a6e0
namespace f4m_14048a6e0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt99Mask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[153] |= 0x1;
    } else {
        fields[153] &= ~0x1;
    }
}
}   // namespace f4m_14048a6e0

// @f4 0x14048a700
namespace f4m_14048a700 {
// An object with packed flags at +0x99.  src: reasoned name
struct Flags {
    char unknown000[0x99];
    uint8_t bits;

    uint32_t FUN_14048a700() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::FUN_14048a700() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_14048a700

// @f4 0x14048a720
namespace f4m_14048a720 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt99Mask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[153] |= 0x4;
    } else {
        fields[153] &= ~0x4;
    }
}
}   // namespace f4m_14048a720

// @f4 0x14048a740
namespace f4m_14048a740 {
int FUN_141b42170(uint8_t* object);

int FUN_14048a740(uint8_t* object, uint32_t index)
{
    switch (index)
    {
    case 0:
        return FUN_141b42170(object + 0x70);
    case 1:
        return FUN_141b42170(object + 0x80);
    case 2:
        return FUN_141b42170(object + 0x90);
    }
    return 0;
}
}   // namespace f4m_14048a740

// @f4 0x14048a780
namespace f4m_14048a780 {
int FUN_141b41fe0(uint8_t* object);

int FUN_14048a780(uint8_t* object, uint32_t index)
{
    switch (index)
    {
    case 0:
        return FUN_141b41fe0(object + 0x70);
    case 1:
        return FUN_141b41fe0(object + 0x80);
    case 2:
        return FUN_141b41fe0(object + 0x90);
    }
    return 0;
}
}   // namespace f4m_14048a780

// @f4 0x14048a7c0
namespace f4m_14048a7c0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// Field names below are guesses; only the size matters here.
class TESForm : public BaseFormComponent {
    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class BGSLocalizedString {
    const char* pData;
};

class TESFullName : public BaseFormComponent {
    BGSLocalizedString cFullName;
};

struct NiColorA {
    float r, g, b, a;
};

class BSFixedString {
public:
    BSFixedString& operator=(const char*);
private:
    const char* pData;
};

class TESTexture : public BaseFormComponent {
public:
    void SetTextureName(const char* apTexture) {
        const uint32_t previousContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = 98;
        strTextureName = apTexture;
        DAT_146a8c9c0 = previousContext;
    }
private:
    BSFixedString strTextureName; // name is a guess
};

class TESWaterForm : public TESForm, public TESFullName {
public:
    void SetNoiseTextureName(unsigned int auiWhich, const char* apTexture);
private:
    bool bNeedUpdate;
    NiColorA fTexScroll0;
    NiColorA fTexScroll1;
    NiColorA fTexScroll2;
    TESTexture NoiseTexture0;
    TESTexture NoiseTexture1;
    TESTexture NoiseTexture2;
};

// src: PC_PDB_2019 0x14048a7c0
void TESWaterForm::SetNoiseTextureName(unsigned int auiWhich, const char* apTexture)
{
    switch (auiWhich) {
    case 0:
        NoiseTexture0.SetTextureName(apTexture);
        break;
    case 1:
        NoiseTexture1.SetTextureName(apTexture);
        break;
    case 2:
        NoiseTexture2.SetTextureName(apTexture);
        break;
    }
}
}   // namespace f4m_14048a7c0

// @f4 0x14048a990
namespace f4m_14048a990 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AttachedObject;
struct AttachedData;

AttachedData* FUN_140327b50(AttachedData* data);
void FUN_140153f00(AttachedData* data);

// Data block created on demand for an object (0x148 bytes, game heap).
struct AttachedData
{
    uint8_t pad000[0x138];
    AttachedObject* owner;  // 0x138
    uint16_t flags;         // 0x140
    uint8_t pad142[6];

};

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct AttachedObject
{
    uint8_t pad000[0x1e8];
    AttachedData* data;  // 0x1e8

    AttachedData* FUN_14048a990();
};

// Returns the object's attached data, creating and initializing it on first use.
AttachedData* AttachedObject::FUN_14048a990()
{
    if (!data)
    {
        AttachedData* memory = (AttachedData*)GameHeapAllocate(sizeof(AttachedData));
        data = memory ? FUN_140327b50(memory) : 0;
        FUN_140153f00(data);
        data->flags |= 4;
        data->owner = this;
    }
    return data;
}
}   // namespace f4m_14048a990

// @f4 0x14048aa30
namespace f4m_14048aa30 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* cbuffer, unsigned* initFence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, unsigned size, unsigned align, bool zeroed);  // MemoryManager::Allocate  // src: PDB 1.10.155
struct TESWaterForm;  // src: PDB 1.10.155
struct TESObjectACTI* FUN_140327b50(struct TESObjectACTI* self);  // TESObjectACTI::TESObjectACTI  // src: PDB 1.10.155
void FUN_140153f00(struct TESForm* self);  // TESForm::SetTemporary  // src: PDB 1.10.155

// Only the fields touched here are modelled; bases and other members are padding.  // src: PDB 1.10.155
struct TESObjectACTI
{
    uint8_t pad[0x138];
    TESWaterForm* pWaterForm;  // +0x138
    uint16_t uiFlags;          // +0x140
};

struct TESWaterForm
{
    uint8_t pad[0x1f0];
    TESObjectACTI* pPlaceableLODWater;  // +0x1f0
    TESObjectACTI* GetPlaceableLODWater();
};

// TESWaterForm::GetPlaceableLODWater  // src: PDB 1.10.155
TESObjectACTI* TESWaterForm::GetPlaceableLODWater()
{
    if (this->pPlaceableLODWater == nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        TESObjectACTI* placeable = (TESObjectACTI*)FUN_141b0efd0(DAT_1438cc980, 0x148, 0, false);
        if (placeable != nullptr)
            placeable = FUN_140327b50(placeable);

        this->pPlaceableLODWater = placeable;
        FUN_140153f00((struct TESForm*)placeable);
        this->pPlaceableLODWater->uiFlags |= 8u;
        this->pPlaceableLODWater->pWaterForm = this;
    }

    return this->pPlaceableLODWater;
}
}   // namespace f4m_14048aa30

// @f4 0x14048aad0
namespace f4m_14048aad0 {
struct WaterShaderData
{
    float specularPower;
    uint32_t shallowColor;
    uint32_t deepColor;
    float depthBlendShallow;
    float depthBlendDeep;
    float reflectionFalloff;
    float surfaceFalloff;
    float surfaceRefraction;
    float reflectionStrength;
    uint32_t reflectionColor;
    uint8_t unusedDisplacementData[0xC];
    float displacementVelocity;
    float displacementFalloff;
    float fresnelAmount;
    float depthOffset;
    float noiseFalloff;
    float noiseScale;
    uint8_t unusedNoiseData[0xC];
    float noiseAmplitude;
    uint8_t unusedShaderData[4];
    uint32_t specularColor;
    float specularAmount;
    float deepColorScale;
    float shallowColorScale;
    float surfaceSpecularStrength;
    uint8_t unusedFogData[8];
    float fogNearDistance;
    uint8_t unusedLayerData[0x18];
    float noiseUVScale[3];
    float noiseLayerAmplitude[3];
    float sparklePower;
    uint8_t unusedLightingData[8];
    float underwaterColorScale;
    uint32_t underwaterColor;
    uint32_t underwaterFogColor;
    uint8_t waterMode;
};

struct WaterVector4
{
    float x, y, z, w;

    WaterVector4(float aX, float aY, float aZ, float aW)
        : x(aX), y(aY), z(aZ), w(aW)
    {
    }

    static WaterVector4 FromPacked(uint32_t color, float alpha)
    {
        const float byteToUnit = 1.0f / 255.0f;
        return WaterVector4(static_cast<uint8_t>(color) * byteToUnit,
                            static_cast<uint8_t>(static_cast<uint16_t>(color) >> 8) * byteToUnit,
                            static_cast<uint8_t>(color >> 16) * byteToUnit, alpha);
    }

    WaterVector4 Linearize() const
    {
        const float red = powf(x, 2.2f);
        const float green = powf(y, 2.2f);
        const float blue = powf(z, 2.2f);
        return WaterVector4(red, green, blue, w);
    }
};

namespace
{
// The lower bound is also the fallback for an unordered comparison.
inline float Clamp(float value, float lower, float upper)
{
    if (!(value >= upper))
    {
        if (!(value >= lower))
            return lower;
    }
    else
    {
        value = upper;
    }
    return value;
}

inline float AtLeast(float value, float lower)
{
    if (!(value >= lower))
        value = lower;
    return value;
}
} // namespace

class BSWaterShaderMaterial
{
public:
    unsigned char baseMaterial[0x58];
    WaterVector4 shallowColor;
    WaterVector4 deepColor;
    WaterVector4 specularColor;
    WaterVector4 reflectionColor;
    WaterVector4 underwaterColor;
    WaterVector4 underwaterFogColor;
    WaterVector4 surfaceParams;
    WaterVector4 specularParams;
    WaterVector4 displacementParams;
    WaterVector4 reflectionParams;
    WaterVector4 surfaceNoiseParams;
    unsigned char otherShaderParams[0x20];
    WaterVector4 noiseLayerAmplitude;
    WaterVector4 noiseLayerScale;
    unsigned char otherLayerParams[0x1a];
    uint8_t waterMode;
};

class TESWaterForm
{
public:
    void UpdateWaterMaterial(BSWaterShaderMaterial* material) const;

private:
    unsigned char baseForm[0x98];
    uint8_t opacity;
    unsigned char otherFormParams[0x17];
    WaterShaderData shader;
};

// src: PC_PDB_2019 0x14048aad0
void TESWaterForm::UpdateWaterMaterial(BSWaterShaderMaterial* material) const
{
    material->shallowColor = WaterVector4::FromPacked(shader.shallowColor, shader.shallowColorScale).Linearize();
    material->deepColor = WaterVector4::FromPacked(shader.deepColor, shader.deepColorScale).Linearize();
    material->specularColor = WaterVector4::FromPacked(shader.specularColor, 0.0f).Linearize();
    material->reflectionColor = WaterVector4::FromPacked(shader.reflectionColor, 0.0f).Linearize();
    material->underwaterColor =
        WaterVector4::FromPacked(shader.underwaterColor, shader.underwaterColorScale).Linearize();
    material->underwaterFogColor = WaterVector4::FromPacked(shader.underwaterFogColor, 0.0f).Linearize();

    material->surfaceParams = WaterVector4(shader.specularAmount, shader.depthOffset, opacity * 0.01f, 250.0f);

    const float specularPower = AtLeast(shader.specularPower, 1.0f);
    const float surfaceSpecularStrength = shader.surfaceSpecularStrength;
    const float sparklePower = Clamp(shader.sparklePower, 1.0f, 8191.0f);
    material->specularParams = WaterVector4(sparklePower, 0.5f, surfaceSpecularStrength, specularPower);

    material->displacementParams = WaterVector4(shader.noiseScale, shader.displacementVelocity,
                                               shader.displacementFalloff, shader.fresnelAmount);
    material->reflectionParams = WaterVector4(shader.surfaceRefraction, shader.reflectionStrength,
                                             shader.reflectionFalloff, shader.surfaceFalloff);
    material->surfaceNoiseParams = WaterVector4(shader.depthBlendShallow, shader.depthBlendDeep,
                                               shader.noiseFalloff, shader.fogNearDistance);
    material->noiseLayerScale =
        WaterVector4(shader.noiseUVScale[0], shader.noiseUVScale[1], shader.noiseUVScale[2], shader.noiseAmplitude);
    material->noiseLayerAmplitude =
        WaterVector4(shader.noiseLayerAmplitude[0], shader.noiseLayerAmplitude[1], shader.noiseLayerAmplitude[2], 0.0f);
    material->waterMode = shader.waterMode;
}
}   // namespace f4m_14048aad0
