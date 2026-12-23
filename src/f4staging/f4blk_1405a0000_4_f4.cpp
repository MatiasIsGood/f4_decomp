// src/f4staging/f4blk_1405a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <float.h>

// @f4 0x1405a4010
namespace f4m_1405a4010 {
// The constructor of ConcreteObjectFormFactory<TESEyes, 16, 51, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 16 (0x10); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESEyes;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1405a4010 {
public:
    IFormFactory_1405a4010(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1405a4010();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1405a4010* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1405a4010 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1405a4010(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESEyes, 16, 51, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1405a4010

// @f4 0x1405a4080
namespace f4m_1405a4080 {
// The destructor of ConcreteFormFactory<TESEyes, 16>: clears the factory slot of form type 16 (0x10), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1405a4080 {
public:
    virtual ~FormFactoryBase_1405a4080() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESEyes;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1405a4080 {
public:
    void FUN_1405a4080();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1405a4080()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESEyes, 16>::FUN_1405a4080();
}   // namespace f4m_1405a4080

// @f4 0x1405a4520
namespace f4m_1405a4520 {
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

// A form's reactions to other factions and races.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESReactionForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESReactionForm();
    virtual ~TESReactionForm();
    uint8_t pad08[0x18];
};

class TESNPC;
// One rank of a faction.  src: PC_PDB_2019 (struct name)
struct RANK_DATA;
// A game time used by the AI.  src: PC_PDB_2019 (class name); layout src: reasoned
class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}
    float fTime;
};

// A group actors belong to, with ranks, crimes and vendors.  src: PC_PDB_2019 (class name, field names)
class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESFaction();
    virtual ~TESFaction();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    // A BSTHashMap<const TESNPC*, unsigned int>.  src: PC_PDB_2019 (field name)
    void* pCrimeGoldMap;
    // FACTION_DATA, FACTION_CRIME_DATA and FACTION_VENDOR_DATA (set by InitializeData).  src: PC_PDB_2019 (field names);
    // layout src: reasoned
    uint8_t data[0x8];
    uint8_t CrimeData[0x48];
    uint8_t VendorData[0x38];
    BSSimpleList<RANK_DATA*> m_rankDataList;
    int iMajorCrime;
    int iMinorCrime;
    AITimeStamp fResistArrestTimeStamp;
    float fPCEnemyFlagTimeStamp;
};

TESFaction::TESFaction()
{
    m_rankDataList.m_item = 0;
    m_rankDataList.m_pkNext = 0;
    InitializeData();
    formType = 0xe;
}
}   // namespace f4m_1405a4520
