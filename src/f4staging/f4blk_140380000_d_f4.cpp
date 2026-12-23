// src/f4staging/f4blk_140380000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x14038d3c0
namespace f4m_14038d3c0 {
// The constructor of ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 5 (0x5); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSLocationRefType;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14038d3c0 {
public:
    IFormFactory_14038d3c0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14038d3c0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14038d3c0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14038d3c0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14038d3c0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14038d3c0

// @f4 0x14038d430
namespace f4m_14038d430 {
// The destructor of ConcreteFormFactory<BGSLocationRefType, 5>: clears the factory slot of form type 5 (0x5), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14038d430 {
public:
    virtual ~FormFactoryBase_14038d430() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSLocationRefType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14038d430 {
public:
    void FUN_14038d430();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14038d430()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSLocationRefType, 5>::FUN_14038d430();
}   // namespace f4m_14038d430

// @f4 0x14038d680
namespace f4m_14038d680 {
// Sets the keyword's editor ID from a text: always succeeds.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSFixedString.h; constructor and destructor bound by the f4decomp symbol map
class BSFixedString
{
public:
    BSFixedString(const char* string);
    ~BSFixedString();

    BSFixedString& FUN_141b41fc0(const BSFixedString& other);   // assigns another fixed string

    void* data;
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSKeyword); formEditorID after CommonLibF4 TESForms.h
class BGSKeyword : public TESForm
{
public:
    bool FUN_14038d680(const char* editorID);   // SetFormEditorID

    BSFixedString formEditorID;   // 020
};

bool BGSKeyword::FUN_14038d680(const char* editorID)
{
    formEditorID.FUN_141b41fc0(BSFixedString(editorID));
    return true;
}
}   // namespace f4m_14038d680

// @f4 0x14038dc10
namespace f4m_14038dc10 {

struct ScrapBuffer
{
    void* data;
    uint32_t size;
    const uint8_t* cursor;
    uint16_t version;

    explicit ScrapBuffer(uint32_t a_size) : size(a_size) { FUN_141b47f50(); }
    ~ScrapBuffer() { FUN_141b47fb0(); }

    void FUN_141b47f50();
    void FUN_141b47fb0();

    template <class T>
    void Read(T& a_value)
    {
        uint8_t* dst = reinterpret_cast<uint8_t*>(&a_value);
        for (uint32_t i = 0; i < sizeof(T); ++i) {
            dst[i] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord_14038dc10
{
    uint64_t first;
    uint64_t second;
    uint32_t third;
};

struct RecordOwner_14038dc10
{
    bool FUN_1401317f0(void* a_data, uint32_t a_size);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint16_t version;
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t dataSize;
};

bool FUN_14038dc10(RecordOwner_14038dc10* a_owner, SavedRecord_14038dc10* a_out)
{
    ScrapBuffer buffer(a_owner->dataSize);
    buffer.cursor = static_cast<const uint8_t*>(buffer.data);
    buffer.version = a_owner->version;
    const bool result = a_owner->FUN_1401317f0(buffer.data, buffer.size);
    if (result) {
        uint32_t first = 0;
        uint32_t second = 0;
        buffer.Read(first);
        buffer.Read(second);
        buffer.Read(a_out->third);
        a_out->first = first;
        a_out->second = second;
    }
    return result;
}


}   // namespace f4m_14038dc10

// @f4 0x14038dd70
namespace f4m_14038dd70 {
// The constructor of ConcreteObjectFormFactory<BGSReferenceEffect, 60, 89, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 60 (0x3c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSReferenceEffect;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14038dd70 {
public:
    IFormFactory_14038dd70(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14038dd70();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14038dd70* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14038dd70 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14038dd70(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSReferenceEffect, 60, 89, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14038dd70

// @f4 0x14038ddc0
namespace f4m_14038ddc0 {
// The destructor of ConcreteFormFactory<BGSReferenceEffect, 60>: clears the factory slot of form type 60 (0x3c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14038ddc0 {
public:
    virtual ~FormFactoryBase_14038ddc0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSReferenceEffect;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14038ddc0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

template ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
}   // namespace f4m_14038ddc0

// @f4 0x14038ddf0
namespace f4m_14038ddf0 {
// The destructor of ConcreteFormFactory<BGSReferenceEffect, 60>: clears the factory slot of form type 60 (0x3c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14038ddf0 {
public:
    virtual ~FormFactoryBase_14038ddf0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSReferenceEffect;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14038ddf0 {
public:
    void FUN_14038ddf0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14038ddf0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSReferenceEffect, 60>::FUN_14038ddf0();
}   // namespace f4m_14038ddf0
