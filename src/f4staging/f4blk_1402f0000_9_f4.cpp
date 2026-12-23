// src/f4staging/f4blk_1402f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402f92e0
namespace f4m_1402f92e0 {
// The constructor of ConcreteObjectFormFactory<BGSPackIn, 139, 103, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 139 (0x8b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSPackIn;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402f92e0 {
public:
    IFormFactory_1402f92e0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402f92e0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402f92e0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402f92e0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402f92e0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSPackIn, 139, 103, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402f92e0

// @f4 0x1402f9350
namespace f4m_1402f9350 {
// The destructor of ConcreteFormFactory<BGSPackIn, 139>: clears the factory slot of form type 139 (0x8b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402f9350 {
public:
    virtual ~FormFactoryBase_1402f9350() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSPackIn;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402f9350 {
public:
    void FUN_1402f9350();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1402f9350()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSPackIn, 139>::FUN_1402f9350();
}   // namespace f4m_1402f9350

// @f4 0x1402f9e20
namespace f4m_1402f9e20 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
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

// A form's model.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    virtual ~TESModel();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    uint8_t pad08[0x28];
};
// A form that is loaded ahead of use.  src: PC_PDB_2019 (class name)
class BGSPreloadable : public BaseFormComponent {
public:
    virtual ~BGSPreloadable();
};

class TESObjectLIGH;
class BGSExplosion;
class BGSSoundDescriptorForm;
class TESObjectWEAP;
class BGSTextureSet;
class BGSCollisionLayer;
class BGSProjectile;
// A projectile's data record.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
// The default relaunch interval, 0.25.  src: reasoned (a constant the game reads from memory)
extern const float DAT_1436e2448;
struct BGSProjectileData {
    BGSProjectileData()
    {
        explosionProximity = 0.0f;
        explosionTimer = 0.0f;
        flags = 0x10000;
        gravity = 0.0f;
        speed = 1000.0f;
        range = 4000.0f;
        light = 0;
        muzzleFlashLight = 0;
        explosionType = 0;
        activeSoundLoop = 0;
        muzzleFlashDuration = 0.0f;
        fadeOutTime = 0.0f;
        force = 0.0f;
        countdownSound = 0;
        deactivateSound = 0;
        defaultWeaponSource = 0;
        coneSpread = 0.0f;
        collisionRadius = 10.0f;
        lifetime = 0.0f;
        relaunchInterval = DAT_1436e2448;
        decalData = 0;
        collisionLayer = 0;
        vatsProjectile = 0;
        tracerFrequency = 0;
    }
    uint32_t flags;                          // +00
    float gravity;                           // +04
    float speed;                             // +08
    float range;                             // +0C
    TESObjectLIGH* light;                    // +10
    TESObjectLIGH* muzzleFlashLight;         // +18
    float explosionProximity;                // +20
    float explosionTimer;                    // +24
    BGSExplosion* explosionType;             // +28
    BGSSoundDescriptorForm* activeSoundLoop; // +30
    float muzzleFlashDuration;               // +38
    float fadeOutTime;                       // +3C
    float force;                             // +40
    BGSSoundDescriptorForm* countdownSound;  // +48
    BGSSoundDescriptorForm* deactivateSound; // +50
    TESObjectWEAP* defaultWeaponSource;      // +58
    float coneSpread;                        // +60
    float collisionRadius;                   // +64
    float lifetime;                          // +68
    float relaunchInterval;                  // +6C
    BGSTextureSet* decalData;                // +70
    BGSCollisionLayer* collisionLayer;       // +78
    BGSProjectile* vatsProjectile;           // +80
    int8_t tracerFrequency;                  // +88
};

// A projectile.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProjectile();
    virtual ~BGSProjectile();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    BGSProjectileData Data;     // +C0  src: PC_PDB_2019 (layout)
    TESModel MuzzleFlashModel;  // +150  src: PC_PDB_2019 (layout)
    uint32_t eSoundLevel;       // +180  src: PC_PDB_2019 (layout; a SOUND_LEVEL)
};

// Builds a projectile with the default data, then sets the form type and the data defaults.
// src: PC_PDB_2019 0x1402f9e20
BGSProjectile::BGSProjectile()
{
    formType = 0x33;
    InitializeData();
}
}   // namespace f4m_1402f9e20
