// src/f4staging/f4blk_1405c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1405cb4d0
namespace f4m_1405cb4d0 {
// The constructor of ConcreteObjectFormFactory<TESNPC, 45, 13, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 45 (0x2d); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESNPC;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1405cb4d0 {
public:
    IFormFactory_1405cb4d0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1405cb4d0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1405cb4d0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1405cb4d0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1405cb4d0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESNPC, 45, 13, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1405cb4d0

// @f4 0x1405cb880
namespace f4m_1405cb880 {
// Reference: FNV tesobjectclot.cpp and local task-0981 component adapters. src: this target RTTI/vtables identify TESActorBase and each component.
// Inline constructor adapters invoke the separately verified original component constructors; novtable avoids duplicating their vptr initialization.
struct TESForm;struct BGSKeyword;struct TBO_InstanceData;template<class T>struct BSScrapArray;
struct __declspec(novtable) BaseFormComponent {virtual ~BaseFormComponent();virtual unsigned int GetFormComponentType()const;virtual void InitializeDataComponent();virtual void ClearDataComponent();virtual void InitComponent();virtual void CopyComponent(BaseFormComponent*,TESForm*);virtual void CopyComponent(BaseFormComponent*);};
struct __declspec(novtable) TESBoundAnimObject:BaseFormComponent {virtual ~TESBoundAnimObject();unsigned __int64 field8,field10;unsigned short field18;unsigned char formType,field1b;unsigned int field1c;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
void FUN_140326c70();TESBoundAnimObject(){FUN_140326c70();}};
struct __declspec(novtable) BGSModelMaterialSwap:BaseFormComponent {virtual ~BGSModelMaterialSwap();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
void FUN_140052c50();BGSModelMaterialSwap(){FUN_140052c50();}};
struct __declspec(novtable) TESIcon:BaseFormComponent {virtual ~TESIcon();
unsigned __int64 field8;
void FUN_14015aed0();TESIcon(){FUN_14015aed0();}};
struct __declspec(novtable) BGSMessageIcon:BaseFormComponent {virtual ~BGSMessageIcon();
unsigned __int64 field8;
unsigned __int64 field10;
void FUN_140142540();BGSMessageIcon(){FUN_140142540();}};
struct __declspec(novtable) TESWeightForm:BaseFormComponent {virtual ~TESWeightForm();
unsigned __int64 field8;
void FUN_14016a1e0();TESWeightForm(){FUN_14016a1e0();}};
struct __declspec(novtable) TESValueForm:BaseFormComponent {virtual ~TESValueForm();
unsigned __int64 field8;
void FUN_140169a30();TESValueForm(){FUN_140169a30();}};
struct __declspec(novtable) BGSDestructibleObjectForm:BaseFormComponent {virtual ~BGSDestructibleObjectForm();
unsigned __int64 field8;
void FUN_140139560();BGSDestructibleObjectForm(){FUN_140139560();}};
struct __declspec(novtable) BGSEquipType:BaseFormComponent {virtual ~BGSEquipType();
unsigned __int64 field8;
void FUN_14013f3b0();BGSEquipType(){FUN_14013f3b0();}};
struct BGSPropertySheet:BaseFormComponent {virtual ~BGSPropertySheet();void* field8;BGSPropertySheet():field8(0){}};
struct BGSOpenCloseForm:BaseFormComponent {virtual ~BGSOpenCloseForm();BGSOpenCloseForm(){}};
struct __declspec(novtable) IKeywordFormBase {virtual ~IKeywordFormBase();virtual bool HasKeyword(const BGSKeyword*,const TBO_InstanceData*)const;virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>&,const TBO_InstanceData*)const;};
// BGSKeywordForm is a vptr-prefix view, not a complete class-size declaration.
// KeywordComponent holds the complete verified 0x20-byte layout and invokes its original constructor.
struct __declspec(novtable) BGSKeywordForm {virtual ~BGSKeywordForm();};
struct __declspec(novtable) KeywordComponent:BGSKeywordForm,IKeywordFormBase {void* keywords;unsigned int numKeywords,field1c;void FUN_140140f00();KeywordComponent(){FUN_140140f00();}};
struct LocalizedString {void* value;void FUN_1401b2cf0();void FUN_1401b2e60(unsigned int);LocalizedString(){FUN_1401b2cf0();}};
struct TESFullName:BaseFormComponent {virtual ~TESFullName();LocalizedString name;TESFullName(){}};
struct __declspec(novtable) TESActorBaseData:BaseFormComponent {virtual ~TESActorBaseData();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
void FUN_1401480f0();TESActorBaseData(){FUN_1401480f0();}};
struct __declspec(novtable) TESContainer:BaseFormComponent {virtual ~TESContainer();
unsigned __int64 field8;
unsigned __int64 field10;
void FUN_14014e520();TESContainer(){FUN_14014e520();}};
struct __declspec(novtable) TESSpellList:BaseFormComponent {virtual ~TESSpellList();
unsigned __int64 field8;
void FUN_1401667d0();TESSpellList(){FUN_1401667d0();}};
struct __declspec(novtable) TESAIForm:BaseFormComponent {virtual ~TESAIForm();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
void FUN_14014c8d0();TESAIForm(){FUN_14014c8d0();}};
struct __declspec(novtable) BGSSkinForm:BaseFormComponent {virtual ~BGSSkinForm();
unsigned __int64 field8;
void FUN_1401471d0();BGSSkinForm(){FUN_1401471d0();}};
struct __declspec(novtable) BGSAttackDataForm:BaseFormComponent {virtual ~BGSAttackDataForm();
unsigned __int64 field8;
void FUN_1401380f0();BGSAttackDataForm(){FUN_1401380f0();}};
struct __declspec(novtable) BGSPerkRankArray:BaseFormComponent {virtual ~BGSPerkRankArray();
unsigned __int64 field8;
unsigned __int64 field10;
void FUN_1401463e0();BGSPerkRankArray(){FUN_1401463e0();}};
struct ActorValueOwner {virtual ~ActorValueOwner();ActorValueOwner(){}};
struct TESActorBase:TESBoundAnimObject,TESActorBaseData,TESContainer,TESSpellList,TESAIForm,TESFullName,ActorValueOwner,BGSDestructibleObjectForm,BGSSkinForm,KeywordComponent,BGSAttackDataForm,BGSPerkRankArray,BGSPropertySheet {TESActorBase();virtual ~TESActorBase();};
TESActorBase::TESActorBase(){}
}   // namespace f4m_1405cb880
