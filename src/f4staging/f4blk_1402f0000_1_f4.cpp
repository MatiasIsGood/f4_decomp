// src/f4staging/f4blk_1402f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402f1230
namespace f4m_1402f1230 {
// The constructor of ConcreteObjectFormFactory<BGSMovableStatic, 38, 42, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 38 (0x26); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMovableStatic;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402f1230 {
public:
    IFormFactory_1402f1230(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402f1230();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402f1230* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402f1230 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402f1230(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSMovableStatic, 38, 42, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402f1230
