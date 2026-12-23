// src/f4staging/f4blk_140310000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14031c270
namespace f4m_14031c270 {
// The constructor of ConcreteObjectFormFactory<TESLevCharacter, 46, 14, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 46 (0x2e); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESLevCharacter;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14031c270 {
public:
    IFormFactory_14031c270(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14031c270();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14031c270* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14031c270 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14031c270(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESLevCharacter, 46, 14, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14031c270

// @f4 0x14031c2e0
namespace f4m_14031c2e0 {
// The destructor of ConcreteFormFactory<TESLevCharacter, 46>: clears the factory slot of form type 46 (0x2e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14031c2e0 {
public:
    virtual ~FormFactoryBase_14031c2e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESLevCharacter;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14031c2e0 {
public:
    void FUN_14031c2e0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14031c2e0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESLevCharacter, 46>::FUN_14031c2e0();
}   // namespace f4m_14031c2e0

// @f4 0x14031c4a0
namespace f4m_14031c4a0 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// One slot of the table (24 bytes; the array keeps its count in front, so the slot has a destructor).
struct FUN_14031c4a0_Slot
{
    FUN_14031c4a0_Slot() : unk00(NULL), unk08(NULL), unk10(0x10001), unk14(0) {}
    ~FUN_14031c4a0_Slot() {}

    static void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void  operator delete[](void*) {}

    void*    unk00;
    void*    unk08;
    uint32_t unk10;
    uint8_t  unk14;
};

// Reasoned: allocates the slot table on first use.
struct FUN_14031c4a0_Table
{
    uint8_t             unk00[0x18];
    FUN_14031c4a0_Slot* slots;     // 0x18
    uint8_t             unk20[9];
    uint8_t             slotCount; // 0x29

    void FUN_14031c4a0(uint8_t count);
};

void FUN_14031c4a0_Table::FUN_14031c4a0(uint8_t count)
{
    if (!slots)
    {
        slots = new FUN_14031c4a0_Slot[count];
        memset(slots, 0, count * sizeof(FUN_14031c4a0_Slot));
        slotCount = count;
    }
}
}   // namespace f4m_14031c4a0
