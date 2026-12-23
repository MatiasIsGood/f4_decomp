// src/f4staging/f4blk_140300000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14030e040
namespace f4m_14030e040 {
// The constructor of ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 44 (0x2c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESAmmo;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14030e040 {
public:
    IFormFactory_14030e040(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14030e040();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14030e040* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14030e040 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14030e040(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14030e040

// @f4 0x14030e210
namespace f4m_14030e210 {
// The destructor of ConcreteFormFactory<TESAmmo, 44>: clears the factory slot of form type 44 (0x2c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14030e210 {
public:
    virtual ~FormFactoryBase_14030e210() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESAmmo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14030e210 {
public:
    void FUN_14030e210();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14030e210()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESAmmo, 44>::FUN_14030e210();
}   // namespace f4m_14030e210

// @f4 0x14030e620
namespace f4m_14030e620 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class bhkPhysicsSystem;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14030e620Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown14030e620Functor& functor, uint32_t count, uint32_t itemSize);

// A BSScrapArray<unsigned int>.
class Unknown14030e620IndexArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown14030e620IndexArray(uint32_t count)
    {
        FUN_141b10d00(this);
        Unknown14030e620Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
    }
};

// bhkUtilFunctions::SystemIndexData.  src: PC_PDB_2019 bhkUtilFunctions::SystemIndexData
struct Unknown14030e620Data {
    Unknown14030e620Data() : pOldSystem(0), BodyIdxA(32) {}

    bhkPhysicsSystem* pOldSystem;
    Unknown14030e620IndexArray BodyIdxA;
};

// A BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14030e620
class Unknown14030e620Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::ConstructDefaultItems
    // src: PC_PDB_2019 0x14030e620
    void FUN_14030e620(uint32_t aiStartIndex, uint32_t aiCount);
};

// Default-constructs aiCount items from aiStartIndex on.
void Unknown14030e620Array::FUN_14030e620(uint32_t aiStartIndex, uint32_t aiCount)
{
    Unknown14030e620Data* item = static_cast<Unknown14030e620Data*>(pBuffer) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (item) Unknown14030e620Data;
        ++item;
    }
}
}   // namespace f4m_14030e620

// @f4 0x14030edc0
namespace f4m_14030edc0 {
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


// A combat style.  src: PC_PDB_2019 (class name, base, field and data type names); data field names src: modding
// community (CommonLibF4)
class TESCombatStyle : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESCombatStyle();
    virtual ~TESCombatStyle();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // src: reasoned (default values from the game)
    struct CombatStyleGeneralData {
        CombatStyleGeneralData() : offensiveMult(0.5f), defensiveMult(0.5f), groupOffensiveMult(1.0f), meleeScoreMult(1.0f), magicScoreMult(1.0f), rangedScoreMult(1.0f), shoutScoreMult(1.0f), unarmedScoreMult(1.0f), staffScoreMult(1.0f), avoidThreatChance(0.2f), dodgeThreatChance(0.2f), evadeThreatChance(0.2f) {}
        float offensiveMult;
        float defensiveMult;
        float groupOffensiveMult;
        float meleeScoreMult;
        float magicScoreMult;
        float rangedScoreMult;
        float shoutScoreMult;
        float unarmedScoreMult;
        float staffScoreMult;
        float avoidThreatChance;
        float dodgeThreatChance;
        float evadeThreatChance;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleMeleeData {
        CombatStyleMeleeData() : attackIncapacitatedMult(1.0f), powerAttackIncapacitatedMult(1.0f), powerAttackBlockingMult(1.0f), bashMult(1.0f), bashRecoilMult(1.0f), bashAttackMult(1.0f), bashPowerAttackMult(1.0f), specialAttackMult(0.1f), blockWhenStaggeredMult(1.0f), attackStaggeredMult(1.0f) {}
        float attackIncapacitatedMult;
        float powerAttackIncapacitatedMult;
        float powerAttackBlockingMult;
        float bashMult;
        float bashRecoilMult;
        float bashAttackMult;
        float bashPowerAttackMult;
        float specialAttackMult;
        float blockWhenStaggeredMult;
        float attackStaggeredMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleRangedData {
        CombatStyleRangedData() : accuracyMult(0.75f) {}
        float accuracyMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleCloseRangeData {
        CombatStyleCloseRangeData() : circleMult(0.2f), fallbackMult(0.2f), flankDistanceMult(0.2f), stalkTimeMult(0.2f), chargeDistanceMult(0.2f), flipThrowProbability(0.0f), sprintFastProbability(0.0f), sideStepProbability(0.0f), throwMaxTargets(1), flankVarianceMult(0.5f) {}
        float circleMult;
        float fallbackMult;
        float flankDistanceMult;
        float stalkTimeMult;
        float chargeDistanceMult;
        float flipThrowProbability;
        float sprintFastProbability;
        float sideStepProbability;
        float disengageProbability;
        uint32_t throwMaxTargets;
        float flankVarianceMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleLongRangeData {
        CombatStyleLongRangeData() : strafeMult(0.5f), adjustRangeMult(0.5f), crouchMult(0.5f), waitMult(0.5f), rangeMult(0.5f) {}
        float strafeMult;
        float adjustRangeMult;
        float crouchMult;
        float waitMult;
        float rangeMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleCoverData {
        CombatStyleCoverData() : coverSearchDistanceMult(0.5f) {}
        float coverSearchDistanceMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleFlightData {
        CombatStyleFlightData() : hoverChance(0.5f), diveBombChance(1.0f), groundAttackChance(0.5f), hoverTime(0.5f), groundAttackTime(0.5f), perchAttackChance(0.5f), perchAttackTime(0.5f), flyingAttackChance(0.75f) {}
        float hoverChance;
        float diveBombChance;
        float groundAttackChance;
        float hoverTime;
        float groundAttackTime;
        float perchAttackChance;
        float perchAttackTime;
        float flyingAttackChance;
    };

    CombatStyleGeneralData GeneralData;        // +20
    CombatStyleMeleeData MeleeData;            // +50
    CombatStyleRangedData RangedData;          // +78
    CombatStyleCloseRangeData CloseRangeData;  // +7C
    CombatStyleLongRangeData LongRangeData;    // +A8
    CombatStyleCoverData CoverData;            // +BC
    CombatStyleFlightData FlightData;          // +C0
    uint32_t uiFlags;                          // +E0
};

// Builds a combat style with the default values.
// src: PC_PDB_2019 0x14030edc0
TESCombatStyle::TESCombatStyle() : uiFlags(1)
{
    formType = 0x53;
    InitializeData();
}
}   // namespace f4m_14030edc0
