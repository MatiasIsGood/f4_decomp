// src/f4staging/f4blk_1402d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1402d5280
namespace f4m_1402d5280 {
// The constructor of ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 147 (0x93); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSInstanceNamingRules;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402d5280 {
public:
    IFormFactory_1402d5280(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402d5280();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402d5280* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402d5280 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402d5280(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402d5280

// @f4 0x1402d5400
namespace f4m_1402d5400 {
// The destructor of ConcreteFormFactory<BGSInstanceNamingRules, 147>: clears the factory slot of form type 147 (0x93), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402d5400 {
public:
    virtual ~FormFactoryBase_1402d5400() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSInstanceNamingRules;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402d5400 {
public:
    void FUN_1402d5400();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1402d5400()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSInstanceNamingRules, 147>::FUN_1402d5400();
}   // namespace f4m_1402d5400

// @f4 0x1402d5800
namespace f4m_1402d5800 {
// src: PDB 1.10.155

extern "C" void* DAT_142c4a948[];
extern "C" void* DAT_142c496c8[];

class BSFixedStringCS {
public:
    const char* s;
    BSFixedStringCS(const BSFixedStringCS& o);
};

class BGSKeywordForm {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void CopyComponent(const BGSKeywordForm* other);
    uint8_t unk08[0x18];
    BGSKeywordForm();
};

class BGSInstanceNamingRules {
public:
    class RuleData {
    public:
        BSFixedStringCS text;
        BGSKeywordForm keywords;
        float f28;
        uint8_t f2c;
        uint8_t f2d;
        uint16_t f2e;
        uint8_t f30;
        __forceinline RuleData(const RuleData& o)
            : text(o.text), keywords(), f28(o.f28), f2c(o.f2c), f2d(o.f2d), f2e(o.f2e), f30(o.f30) {
            keywords.CopyComponent(&o.keywords);
        }
    };
};

struct LocalFunctor_1402d5800 {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor_1402d5800(BSTArrayHeapAllocator* a) : vftable(DAT_142c4a948), allocator(a) {}
    __forceinline ~LocalFunctor_1402d5800() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_1402d5800(const T& item);
};

template <>
uint32_t BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::Add_1402d5800(const BGSInstanceNamingRules::RuleData& item) {
    uint32_t idx;
    {
        LocalFunctor_1402d5800 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BGSInstanceNamingRules::RuleData));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<BGSInstanceNamingRules::RuleData*>(data) + idx) BGSInstanceNamingRules::RuleData(item);
    }
    return idx;
}
}   // namespace f4m_1402d5800
