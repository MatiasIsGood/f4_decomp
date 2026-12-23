// src/f4staging/f4blk_1404b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1404bacb0
namespace f4m_1404bacb0 {
// The constructor of ConcreteObjectFormFactory<BGSMusicTrackFormWrapper, 120, 77, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 120 (0x78); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMusicTrackFormWrapper;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404bacb0 {
public:
    IFormFactory_1404bacb0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404bacb0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1404bacb0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404bacb0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404bacb0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSMusicTrackFormWrapper, 120, 77, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404bacb0

// @f4 0x1404bad20
namespace f4m_1404bad20 {
// The destructor of ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>: clears the factory slot of form type 120 (0x78), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404bad20 {
public:
    virtual ~FormFactoryBase_1404bad20() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMusicTrackFormWrapper;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404bad20 {
public:
    void FUN_1404bad20();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1404bad20()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::FUN_1404bad20();
}   // namespace f4m_1404bad20

// @f4 0x1404baf30
namespace f4m_1404baf30 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESForm
{
public:
    TESForm();
    virtual ~TESForm();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSIMusicTrack
{
public:
    BSIMusicTrack() : uiUnk08(0) {}
    virtual ~BSIMusicTrack();
    unsigned int uiUnk08;
};

class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack
{
public:
    BGSMusicTrackFormWrapper() : pTrack(0) { cFormType = 0x78; }
    virtual ~BGSMusicTrackFormWrapper();
    BSIMusicTrack* pTrack;
};

class IFormFactory
{
public:
    virtual ~IFormFactory();
    virtual TESForm* Create() = 0;
};

template <class T, int FORM_TYPE>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual TESForm* Create();
};

template <class T, int FORM_TYPE>
TESForm* ConcreteFormFactory<T, FORM_TYPE>::Create()
{
    return new T();
}

// src: PC_PDB_2019 0x1404baf30
template class ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>;
}   // namespace f4m_1404baf30
