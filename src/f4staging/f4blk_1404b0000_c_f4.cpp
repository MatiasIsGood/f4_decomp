// src/f4staging/f4blk_1404b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1404bc020
namespace f4m_1404bc020 {
// The constructor of ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 113 (0x71); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMusicType;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404bc020 {
public:
    IFormFactory_1404bc020(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404bc020();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1404bc020* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404bc020 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404bc020(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404bc020

// @f4 0x1404bc100
namespace f4m_1404bc100 {
// The destructor of ConcreteFormFactory<BGSMusicType, 113>: clears the factory slot of form type 113 (0x71), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404bc100 {
public:
    virtual ~FormFactoryBase_1404bc100() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMusicType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404bc100 {
public:
    void FUN_1404bc100();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1404bc100()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMusicType, 113>::FUN_1404bc100();
}   // namespace f4m_1404bc100

// @f4 0x1404bc3b0
namespace f4m_1404bc3b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class BSIMusicType;
class BSFixedString;
extern void FUN_140151e30(TESForm*);
extern void FUN_1404bc060(BSIMusicType*);
extern void FUN_141b41ca0(BSFixedString*);

class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct TrackArray : BSTArrayHeapAllocator, BSTArrayBase {};

class __declspec(novtable) BSIMusicType {
public:
    BSIMusicType() { FUN_1404bc060(this); }
    virtual void DoUpdate() = 0;
    unsigned flags;
    signed char priority;
    unsigned short ducksOtherMusicBy;
    float fadeTime;
    unsigned currentTrackIndex;
    TrackArray trackHistory;
    TrackArray tracks;
    int typeStatus;
};

class BSFixedString {
public:
    BSFixedString() { FUN_141b41ca0(this); }
    const char* data;
};

class BGSMusicType : public TESForm, public BSIMusicType {
public:
    BGSMusicType() { formType = 113; }
    virtual ~BGSMusicType();
    virtual void DoUpdate();
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    BSFixedString formEditorID;
};
template<class Form, int ID> class ConcreteFormFactory {
public:
    virtual TESForm* Create();
    const char* pName;
};

template<>
// src: PC_PDB_2019 0x1404bc3b0
TESForm* ConcreteFormFactory<BGSMusicType, 113>::Create()
{
    return new BGSMusicType;
}
}   // namespace f4m_1404bc3b0

// @f4 0x1404bccc0
namespace f4m_1404bccc0 {
// The constructor of ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 138 (0x8a); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSReverbParameters;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404bccc0 {
public:
    IFormFactory_1404bccc0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404bccc0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1404bccc0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404bccc0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404bccc0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404bccc0

// @f4 0x1404bcd40
namespace f4m_1404bcd40 {
// The destructor of ConcreteFormFactory<BGSReverbParameters, 138>: clears the factory slot of form type 138 (0x8a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404bcd40 {
public:
    virtual ~FormFactoryBase_1404bcd40() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSReverbParameters;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404bcd40 {
public:
    void FUN_1404bcd40();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1404bcd40()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSReverbParameters, 138>::FUN_1404bcd40();
}   // namespace f4m_1404bcd40

// @f4 0x1404bcfa0
namespace f4m_1404bcfa0 {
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

// The sound system's view of a sound category.  src: PC_PDB_2019 (class name)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// A group of sounds with shared volume settings.  src: PC_PDB_2019 (class name, field names)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSoundCategory();
    virtual ~BGSSoundCategory();
    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    unsigned int uiAppFlags;
    unsigned short usAttenuation[6];
    unsigned short usStateFlags;
    unsigned short usStaticMult;
    unsigned short usDefaultMenuValue;
};

BGSSoundCategory::BGSSoundCategory()
    : pParentCategory(0), pSliderCategory(0), fVolumeMult(1.0f), fSnapshotMult(1.0f), fCurrCompressionMult(1.0f),
      fFullyCompressedMult(1.0f), fFrequencyMult(1.0f), fMinFrequencyMult(0.1f), uiAppFlags(0), usStateFlags(0),
      usStaticMult(0xffff), usDefaultMenuValue(0xffff)
{
    formType = 0x86;
    memset(usAttenuation, 0, sizeof(usAttenuation));
}
}   // namespace f4m_1404bcfa0
