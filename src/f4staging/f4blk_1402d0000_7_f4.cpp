// src/f4staging/f4blk_1402d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402d7c80
namespace f4m_1402d7c80 {
struct BSStringPool_Entry;

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSStringPool_Entry* pData;
};

namespace BGSMaterialSwap
{
struct Entry
{
    BSFixedString cSwapMaterial;
    float fColorRemappingIndex;
};
}

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage
{
    TKey Key;
    TValue Value;

    BSTScatterTableDefaultKVStorage(const TKey& aKey, const TValue& aValue);
};

// src: PC_PDB_2019 0x1402d7c80
BSTScatterTableDefaultKVStorage<BSFixedString, BGSMaterialSwap::Entry>::BSTScatterTableDefaultKVStorage(const BSFixedString& aKey, const BGSMaterialSwap::Entry& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace f4m_1402d7c80

// @f4 0x1402d7d80
namespace f4m_1402d7d80 {
// The constructor of ConcreteObjectFormFactory<BGSMaterialSwap, 145, 111, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 145 (0x91); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMaterialSwap;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402d7d80 {
public:
    IFormFactory_1402d7d80(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402d7d80();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402d7d80* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402d7d80 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402d7d80(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSMaterialSwap, 145, 111, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402d7d80

// @f4 0x1402d7f90
namespace f4m_1402d7f90 {
// The destructor of ConcreteFormFactory<BGSMaterialSwap, 145>: clears the factory slot of form type 145 (0x91), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402d7f90 {
public:
    virtual ~FormFactoryBase_1402d7f90() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMaterialSwap;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402d7f90 {
public:
    void FUN_1402d7f90();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1402d7f90()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMaterialSwap, 145>::FUN_1402d7f90();
}   // namespace f4m_1402d7f90
