// src/f4staging/f4blk_140560000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140569960
namespace f4m_140569960 {
// The constructor of ConcreteObjectFormFactory<BGSKeyword, 4, 70, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 4 (0x4); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSKeyword;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140569960 {
public:
    IFormFactory_140569960(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140569960();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_140569960* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140569960 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140569960(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSKeyword, 4, 70, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140569960

// @f4 0x140569b50
namespace f4m_140569b50 {
// The destructor of ConcreteFormFactory<BGSKeyword, 4>: clears the factory slot of form type 4 (0x4), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140569b50 {
public:
    virtual ~FormFactoryBase_140569b50() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSKeyword;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140569b50 {
public:
    void FUN_140569b50();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_140569b50()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSKeyword, 4>::FUN_140569b50();
}   // namespace f4m_140569b50

// @f4 0x140569c40
namespace f4m_140569c40 {
// Destroys, and when asked frees, ConcreteFormFactory<BGSKeyword, 4>: clears the factory slot of form type 4 (0x4), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140569c40 {
public:
    virtual ~FormFactoryBase_140569c40() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSKeyword;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140569c40 {
public:
    virtual ~ConcreteFormFactory();
    void* DeletingDestructor(uint32_t a_flags);
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

// Vtable slot 0 (the scalar deleting destructor): destroys the factory and, when bit 0 of the flags is set,
// returns its memory to the heap.
template <class T, uint32_t FORM_TYPE>
void* ConcreteFormFactory<T, FORM_TYPE>::DeletingDestructor(uint32_t a_flags)
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}

template void* ConcreteFormFactory<BGSKeyword, 4>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_140569c40
