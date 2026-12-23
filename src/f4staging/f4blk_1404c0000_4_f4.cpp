// src/f4staging/f4blk_1404c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1404c4020
namespace f4m_1404c4020 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

class MemoryContext
{
public:
    explicit MemoryContext(uint32_t context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class TESForm
{
public:
    void SetFormID(uint32_t formID, bool updateFile)
    {
        typedef void (*SetFormIDFn)(TESForm*, uint32_t, bool);
        const SetFormIDFn* methods = *reinterpret_cast<const SetFormIDFn* const*>(this);
        methods[0x41](this, formID, updateFile);
    }

    void SetFormEditorID(const char* editorID)
    {
        typedef bool (*SetFormEditorIDFn)(TESForm*, const char*);
        const SetFormEditorIDFn* methods = *reinterpret_cast<const SetFormEditorIDFn* const*>(this);
        methods[0x3b](this, editorID);
    }
};

class BGSTextureSet : public TESForm
{
public:
    BGSTextureSet();
    static void CreateNullTextureSet();
};

class TESDataHandler
{
public:
    bool AddFormToDataHandler(TESForm* form);
};

extern BGSTextureSet* DAT_1459d9c80;
extern TESDataHandler* DAT_1458cf080;

// src: PC_PDB_2019 0x1404c4020
void BGSTextureSet::CreateNullTextureSet()
{
    MemoryContext memoryContext(0x62);
    if (!DAT_1459d9c80) {
        const size_t textureSetSize = 0x350;
        if (void* storage = MemoryManager::GetSingleton()->Allocate(textureSetSize, 0, false))
            DAT_1459d9c80 = ::new (storage) BGSTextureSet;
        else
            DAT_1459d9c80 = nullptr;

        DAT_1459d9c80->SetFormID(0x28, true);
        DAT_1459d9c80->SetFormEditorID("NullTextureSet");
        DAT_1458cf080->AddFormToDataHandler(DAT_1459d9c80);
    }
}
}   // namespace f4m_1404c4020

// @f4 0x1404c43a0
namespace f4m_1404c43a0 {
// The constructor of ConcreteObjectFormFactory<BGSTextureSet, 9, 35, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 9 (0x9); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSTextureSet;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404c43a0 {
public:
    IFormFactory_1404c43a0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404c43a0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1404c43a0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404c43a0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404c43a0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSTextureSet, 9, 35, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404c43a0

// @f4 0x1404c44a0
namespace f4m_1404c44a0 {
// The destructor of ConcreteFormFactory<BGSTextureSet, 9>: clears the factory slot of form type 9 (0x9), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404c44a0 {
public:
    virtual ~FormFactoryBase_1404c44a0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSTextureSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404c44a0 {
public:
    void FUN_1404c44a0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1404c44a0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSTextureSet, 9>::FUN_1404c44a0();
}   // namespace f4m_1404c44a0
