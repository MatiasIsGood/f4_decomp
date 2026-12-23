// src/f4staging/f4blk_140480000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140489ba0
namespace f4m_140489ba0 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A form's texture.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    uint8_t pad08[0x8];
};

// A colour with alpha.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct NiColorA {
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

// The settings of the water shader.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
struct WaterShaderData {
    WaterShaderData() { Initialize(); }
    // src: PC_PDB_2019 (bound name)
    void Initialize();
    uint8_t pad00[0xD0];
};

class BGSMaterialType;
class BGSSoundDescriptorForm;
class SpellItem;
class NiTexture;
class TESObjectACTI;
class BSWaterShaderMaterial;
class TESImageSpace;
// A kind of water.  src: PC_PDB_2019 (class name, bases and layout)
class TESWaterForm : public TESForm, public TESFullName {
public:
    // src: PC_PDB_2019 (bound name)
    TESWaterForm();
    virtual ~TESWaterForm();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    bool bNeedUpdate;                             // +30
    NiColorA fTexScroll0;                         // +34
    NiColorA fTexScroll1;                         // +44
    NiColorA fTexScroll2;                         // +54
    TESTexture NoiseTexture0;                     // +68
    TESTexture NoiseTexture1;                     // +78
    TESTexture NoiseTexture2;                     // +88
    uint8_t cAlpha;                               // +98
    uint8_t cFlags;                               // +99
    BGSMaterialType* pMaterialType;               // +A0
    BGSSoundDescriptorForm* pWaterSound;          // +A8
    WaterShaderData Data;                         // +B0
    TESWaterForm* pWaterWeatherControl[3];        // +180
    int32_t iCurrentTextureSelect01;              // +198
    int32_t iCurrentTextureSelect02;              // +19C
    uint32_t fFrequencyX;                         // +1A0
    uint32_t fFrequencyY;                         // +1A4
    int32_t iOctaves;                             // +1A8
    float fAmplitude;                             // +1AC
    float fLacunarity;                            // +1B0
    float fBias;                                  // +1B4
    float fGain;                                  // +1B8
    SpellItem* pConsumeSpell;                     // +1C0
    SpellItem* pContactSpell;                     // +1C8
    NiPointer<NiTexture> spNoiseTexture0;         // +1D0
    NiPointer<NiTexture> spNoiseTexture1;         // +1D8
    NiPointer<NiTexture> spNoiseTexture2;         // +1E0
    TESObjectACTI* pPlaceableAutoWater;           // +1E8
    TESObjectACTI* pPlaceableLODWater;            // +1F0
    BSWaterShaderMaterial* pWaterShaderMaterial;  // +1F8
    bool bResetNoiseTextures;                     // +200
    TESImageSpace* pImageSpace;                   // +208
    NiPoint3 kLinearVelocity;                     // +210
    NiPoint3 kAngularVelocity;                    // +21C
};

// Builds an empty kind of water, then sets the data and noise defaults.
// src: PC_PDB_2019 0x140489ba0
TESWaterForm::TESWaterForm()
{
    formType = 0x57;
    InitializeData();
    iCurrentTextureSelect01 = 0;
    iCurrentTextureSelect02 = 0;
    fFrequencyX = 9;
    fFrequencyY = 9;
    iOctaves = 4;
    fAmplitude = 0.5f;
    fLacunarity = 2.0f;
    fBias = 0.5f;
    fGain = 0.5f;
    pContactSpell = 0;
    pConsumeSpell = 0;
    bNeedUpdate = true;
    bResetNoiseTextures = false;
    pPlaceableAutoWater = 0;
    pPlaceableLODWater = 0;
    pWaterShaderMaterial = 0;
}
}   // namespace f4m_140489ba0
