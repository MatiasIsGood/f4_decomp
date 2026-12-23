// src/f4staging/f4blk_140330000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140330110
namespace f4m_140330110 {
// The constructor of ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 105 (0x69); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectARMA;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140330110 {
public:
    IFormFactory_140330110(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140330110();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_140330110* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140330110 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140330110(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140330110

// @f4 0x140330220
namespace f4m_140330220 {
// The destructor of ConcreteFormFactory<TESObjectARMA, 105>: clears the factory slot of form type 105 (0x69), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140330220 {
public:
    virtual ~FormFactoryBase_140330220() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectARMA;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140330220 {
public:
    void FUN_140330220();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_140330220()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectARMA, 105>::FUN_140330220();
}   // namespace f4m_140330220

// @f4 0x1403304f0
namespace f4m_1403304f0 {
// Stand-in for the engine string type: the function uses its copy constructor.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);

private:
    const char* m_data;
};

// Three dwords copied into the object.
struct Values_1403304f0
{
    unsigned int value00; // +0x00
    unsigned int value04; // +0x04
    unsigned int value08; // +0x08
};

// Record initialized in place. The destination fields are volatile so the
// stores keep their source order, as in the original.
struct Object_1403304f0
{
    BSFixedString name;            // +0x00
    volatile unsigned int field08; // +0x08
    volatile unsigned int field0C; // +0x0c
    volatile unsigned int field10; // +0x10
    void* volatile field18;        // +0x18
};

void FUN_1403304f0(Object_1403304f0* self, void* p,
                   const BSFixedString& name,
                   const Values_1403304f0* values)
{
    if (!self)
        return;

    new (&self->name) BSFixedString(name);

    self->field08 = values->value00;
    self->field0C = values->value04;
    self->field10 = values->value08;
    self->field18 = p;
}
}   // namespace f4m_1403304f0
