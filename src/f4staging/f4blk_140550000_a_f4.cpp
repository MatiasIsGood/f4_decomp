// src/f4staging/f4blk_140550000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x14055a320
namespace f4m_14055a320 {
// The constructor of ConcreteObjectFormFactory<TESSound, 18, 23, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 18 (0x12); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESSound;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14055a320 {
public:
    IFormFactory_14055a320(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14055a320();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14055a320* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14055a320 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14055a320(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESSound, 18, 23, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14055a320

// @f4 0x14055a3a0
namespace f4m_14055a3a0 {
// The destructor of ConcreteFormFactory<TESSound, 18>: clears the factory slot of form type 18 (0x12), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055a3a0 {
public:
    virtual ~FormFactoryBase_14055a3a0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESSound;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055a3a0 {
public:
    void FUN_14055a3a0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14055a3a0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESSound, 18>::FUN_14055a3a0();
}   // namespace f4m_14055a3a0

// @f4 0x14055a3d0
namespace f4m_14055a3d0 {
// Destroys, and when asked frees, ConcreteFormFactory<TESSound, 18>: clears the factory slot of form type 18 (0x12), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055a3d0 {
public:
    virtual ~FormFactoryBase_14055a3d0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESSound;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055a3d0 {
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

template void* ConcreteFormFactory<TESSound, 18>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_14055a3d0

// @f4 0x14055a9a0
namespace f4m_14055a9a0 {
// The constructor of ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 122 (0x7a); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESWordOfPower;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14055a9a0 {
public:
    IFormFactory_14055a9a0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14055a9a0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14055a9a0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14055a9a0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14055a9a0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14055a9a0

// @f4 0x14055aa10
namespace f4m_14055aa10 {
// The destructor of ConcreteFormFactory<TESWordOfPower, 122>: clears the factory slot of form type 122 (0x7a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055aa10 {
public:
    virtual ~FormFactoryBase_14055aa10() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESWordOfPower;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055aa10 {
public:
    void FUN_14055aa10();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14055aa10()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESWordOfPower, 122>::FUN_14055aa10();
}   // namespace f4m_14055aa10

// @f4 0x14055aa50
namespace f4m_14055aa50 {
// Destroys, and when asked frees, ConcreteFormFactory<TESWordOfPower, 122>: clears the factory slot of form type 122 (0x7a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055aa50 {
public:
    virtual ~FormFactoryBase_14055aa50() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESWordOfPower;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055aa50 {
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

template void* ConcreteFormFactory<TESWordOfPower, 122>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_14055aa50

// @f4 0x14055ad50
namespace f4m_14055ad50 {
// The constructor of ConcreteObjectFormFactory<BGSAction, 6, 76, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 6 (0x6); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSAction;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14055ad50 {
public:
    IFormFactory_14055ad50(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14055ad50();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14055ad50* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14055ad50 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14055ad50(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSAction, 6, 76, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14055ad50

// @f4 0x14055adc0
namespace f4m_14055adc0 {
// The destructor of ConcreteFormFactory<BGSAction, 6>: clears the factory slot of form type 6 (0x6), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055adc0 {
public:
    virtual ~FormFactoryBase_14055adc0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055adc0 {
public:
    void FUN_14055adc0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14055adc0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSAction, 6>::FUN_14055adc0();
}   // namespace f4m_14055adc0

// @f4 0x14055adf0
namespace f4m_14055adf0 {
// Destroys, and when asked frees, ConcreteFormFactory<BGSAction, 6>: clears the factory slot of form type 6 (0x6), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055adf0 {
public:
    virtual ~FormFactoryBase_14055adf0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055adf0 {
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

template void* ConcreteFormFactory<BGSAction, 6>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_14055adf0
