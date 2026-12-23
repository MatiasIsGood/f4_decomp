// src/f4staging/f4blk_1402c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1402ca670
namespace f4m_1402ca670 {
// The constructor of ConcreteObjectFormFactory<BGSAudioEffectChain, 149, 117, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 149 (0x95); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSAudioEffectChain;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402ca670 {
public:
    IFormFactory_1402ca670(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402ca670();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402ca670* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402ca670 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402ca670(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSAudioEffectChain, 149, 117, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402ca670

// @f4 0x1402ca8e0
namespace f4m_1402ca8e0 {
// The destructor of ConcreteFormFactory<BGSAudioEffectChain, 149>: clears the factory slot of form type 149 (0x95), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402ca8e0 {
public:
    virtual ~FormFactoryBase_1402ca8e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAudioEffectChain;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402ca8e0 {
public:
    void FUN_1402ca8e0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1402ca8e0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSAudioEffectChain, 149>::FUN_1402ca8e0();
}   // namespace f4m_1402ca8e0

// @f4 0x1402cad80
namespace f4m_1402cad80 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void FUN_140151e30(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_140152130(TESForm*);
class BSIAudioEffectParameters;

template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase arrayBase;
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&arrayBase);
    }
};

class __declspec(novtable) BSIAudioEffectChain {
public:
    virtual ~BSIAudioEffectChain();
};
class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain {
    BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator> EffectA;
public:
    BGSAudioEffectChain() { cFormType = 149; FUN_140152130(this); }
    virtual ~BGSAudioEffectChain();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x1402cad80
TESForm* ConcreteFormFactory<BGSAudioEffectChain, 149>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSAudioEffectChain), 0, false);
    return new (storage) BGSAudioEffectChain;
}
}   // namespace f4m_1402cad80
