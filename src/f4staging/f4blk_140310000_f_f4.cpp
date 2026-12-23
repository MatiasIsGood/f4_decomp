// src/f4staging/f4blk_140310000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x14031f3f0
namespace f4m_14031f3f0 {
// The constructor of ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 85 (0x55); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESLevSpell;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14031f3f0 {
public:
    IFormFactory_14031f3f0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14031f3f0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14031f3f0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14031f3f0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14031f3f0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14031f3f0

// @f4 0x14031f500
namespace f4m_14031f500 {
// The destructor of ConcreteFormFactory<TESLevSpell, 85>: clears the factory slot of form type 85 (0x55), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14031f500 {
public:
    virtual ~FormFactoryBase_14031f500() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESLevSpell;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14031f500 {
public:
    void FUN_14031f500();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14031f500()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESLevSpell, 85>::FUN_14031f500();
}   // namespace f4m_14031f500

// @f4 0x14031fa70
namespace f4m_14031fa70 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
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


// A form's icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESIcon();
    virtual ~TESIcon();
    uint8_t pad08[0x8];
};
// A form's message icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSMessageIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSMessageIcon();
    virtual ~BGSMessageIcon();
    uint8_t pad08[0x10];
};
// A form's weight.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESWeightForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESWeightForm();
    virtual ~TESWeightForm();
    uint8_t pad08[0x8];
};
// A form's value.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESValueForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESValueForm();
    virtual ~TESValueForm();
    uint8_t pad08[0x8];
};
// A form's equip slot.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSEquipType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSEquipType();
    virtual ~BGSEquipType();
    uint8_t pad08[0x8];
};
// A form's texture.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    uint8_t pad08[0x8];
};

// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    float r;
    float g;
    float b;
};
class BGSSoundDescriptorForm;
class BGSLensFlare;
class BGSGodRays;

// A light.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon,
                      public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm, public BGSEquipType,
                      public BGSPropertySheet, public BGSOpenCloseForm, public BGSKeywordForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectLIGH();
    virtual ~TESObjectLIGH();

    // The light's data record.  src: PC_PDB_2019 (struct name); fields src: modding community (CommonLibF4);
    // alignment src: reasoned (the game clears it 8 bytes at a time)
    struct __declspec(align(8)) OBJ_LIGH {
        int32_t time;
        uint32_t radius;
        uint32_t color;
        uint32_t flags;
        float falloffExponent;
        float fov;                        // +14
        float nearDistance;               // +18
        float flickerPeriod;
        float flickerIntensityAmplitude;
        float flickerMovementAmplitude;
        float constant;                   // +28
        float scalar;                     // +2C
        float exponent;                   // +30
        float godRaysNearClip;            // +34
    };

    OBJ_LIGH data;                // +148
    float fFade;                  // +180
    uint32_t pad184;
    BGSSoundDescriptorForm* pSound;   // +188
    TESTexture kGoboTexture;      // +190
    NiColor EmittanceColor;       // +1A0
    BGSLensFlare* pLensFlare;     // +1B0
    BGSGodRays* pGodRays;         // +1B8
};

// Builds an empty light with the default light data.
// src: PC_PDB_2019 0x14031fa70
TESObjectLIGH::TESObjectLIGH()
{
    formType = 0x22;
    pSound = 0;
    memset(&data, 0, sizeof(data));
    data.nearDistance = 0.001f;
    fFade = 1.0f;
    data.fov = 90.0f;
    data.constant = 0.0f;
    data.scalar = 1.0f;
    data.exponent = 2.0f;
    data.godRaysNearClip = 10.0f;
    pLensFlare = 0;
    pGodRays = 0;
}
}   // namespace f4m_14031fa70
