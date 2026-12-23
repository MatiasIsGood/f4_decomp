// src/f4staging/f4blk_140560000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140565b30
namespace f4m_140565b30 {
// The constructor of ConcreteObjectFormFactory<BGSEquipSlot, 124, 81, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 124 (0x7c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSEquipSlot;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140565b30 {
public:
    IFormFactory_140565b30(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140565b30();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_140565b30* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140565b30 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140565b30(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSEquipSlot, 124, 81, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140565b30

// @f4 0x140565be0
namespace f4m_140565be0 {
// The destructor of ConcreteFormFactory<BGSEquipSlot, 124>: clears the factory slot of form type 124 (0x7c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140565be0 {
public:
    virtual ~FormFactoryBase_140565be0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSEquipSlot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140565be0 {
public:
    void FUN_140565be0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_140565be0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSEquipSlot, 124>::FUN_140565be0();
}   // namespace f4m_140565be0

// @f4 0x140565c30
namespace f4m_140565c30 {
// Destroys, and when asked frees, ConcreteFormFactory<BGSEquipSlot, 124>: clears the factory slot of form type 124 (0x7c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140565c30 {
public:
    virtual ~FormFactoryBase_140565c30() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSEquipSlot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140565c30 {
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

template void* ConcreteFormFactory<BGSEquipSlot, 124>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_140565c30

// @f4 0x140565db0
namespace f4m_140565db0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void FUN_140151e30(TESForm*);
extern void FUN_140152130(TESForm*);
class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
template<class T, class Allocator> class BSTArray {
    Allocator storage;
    BSTArrayBase count;
public:
    BSTArray() {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&count);
    }
};
class ActorValueInfo;
class BGSEquipSlot : public TESForm {
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotA;
    unsigned uiFlags;
    ActorValueInfo* pConditionActorValue;
public:
    virtual ~BGSEquipSlot();
    BGSEquipSlot() {
        cFormType = 124;
        uiFlags = 0;
        pConditionActorValue = nullptr;
    }
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x140565db0
TESForm* ConcreteFormFactory<BGSEquipSlot, 124>::Create() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSEquipSlot), 0, false);
    return new (storage) BGSEquipSlot;
}
}   // namespace f4m_140565db0
