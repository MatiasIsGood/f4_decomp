// src/f4staging/f4blk_140310000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14031d500
namespace f4m_14031d500 {
// The constructor of ConcreteObjectFormFactory<TESLevItem, 56, 18, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 56 (0x38); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESLevItem;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14031d500 {
public:
    IFormFactory_14031d500(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14031d500();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14031d500* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14031d500 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14031d500(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESLevItem, 56, 18, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14031d500

// @f4 0x14031d6f0
namespace f4m_14031d6f0 {
// The destructor of ConcreteFormFactory<TESLevItem, 56>: clears the factory slot of form type 56 (0x38), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14031d6f0 {
public:
    virtual ~FormFactoryBase_14031d6f0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESLevItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14031d6f0 {
public:
    void FUN_14031d6f0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14031d6f0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESLevItem, 56>::FUN_14031d6f0();
}   // namespace f4m_14031d6f0

// @f4 0x14031d980
namespace f4m_14031d980 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class TESBoundObject;
class TESLeveledList;
extern void FUN_140324310(TESBoundObject*);
extern void FUN_14015b610(TESLeveledList*);
extern void FUN_140152130(TESForm*);

class __declspec(novtable) TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class __declspec(novtable) TESBoundObject : public TESForm {
public:
    TESBoundObject() { FUN_140324310(this); }
    short boundData[2][3];
    __declspec(align(8)) unsigned char objectTemplate[32];
    unsigned char previewTransform[16];
    unsigned char soundTagComponent[8];
};

class __declspec(novtable) TESLeveledList {
public:
    TESLeveledList() { FUN_14015b610(this); }
    virtual bool GetMultCalc();
    void* chanceGlobal;
    void* keywordChances;
    void* leveledLists;
    void* scriptAddedLists;
    signed char scriptListCount, baseListCount, chanceNone, llFlags, maxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList {
public:
    virtual ~TESLevItem();
    virtual bool GetMultCalc();
    TESLevItem() {
        formType = 56;
        FUN_140152130(this);
    }
};
class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class Form, int ID> class ConcreteFormFactory : public IFormFactory {
public:
    virtual TESForm* Create();
    const char* pName;
};
template<>
// src: PC_PDB_2019 0x14031d980
TESForm* ConcreteFormFactory<TESLevItem, 56>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(TESLevItem), 0, false);
    return new (storage) TESLevItem;
}
}   // namespace f4m_14031d980
