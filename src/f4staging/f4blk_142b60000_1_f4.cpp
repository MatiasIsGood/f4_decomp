// src/f4staging/f4blk_142b60000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b61ce0
namespace f4m_142b61ce0 {
// Destroys the global ConcreteFormFactory<TESRegion, 61>: clears the factory slot of form type 61 (0x3d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b61ce0 {
public:
    virtual ~FormFactoryBase_142b61ce0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESRegion;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b61ce0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESRegion (form type 61).
extern ConcreteFormFactory<TESRegion, 61> DAT_1436df598;

// Destroys the global factory at shutdown.
void FUN_142b61ce0()
{
    DAT_1436df598.ConcreteFormFactory<TESRegion, 61>::~ConcreteFormFactory();
}
}   // namespace f4m_142b61ce0

// @f4 0x142b61e60
namespace f4m_142b61e60 {
// Destroys the global ConcreteFormFactory<BGSAttractionRule, 151>: clears the factory slot of form type 151 (0x97), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b61e60 {
public:
    virtual ~FormFactoryBase_142b61e60() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAttractionRule;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b61e60 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSAttractionRule (form type 151).
extern ConcreteFormFactory<BGSAttractionRule, 151> DAT_1436dfbf8;

// Destroys the global factory at shutdown.
void FUN_142b61e60()
{
    DAT_1436dfbf8.ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory();
}
}   // namespace f4m_142b61e60
