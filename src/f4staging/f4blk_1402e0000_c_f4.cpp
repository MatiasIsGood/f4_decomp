// src/f4staging/f4blk_1402e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1402ec020
namespace f4m_1402ec020 {
// The destructor of ConcreteFormFactory<BGSDebris, 91>: clears the factory slot of form type 91 (0x5b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402ec020 {
public:
    virtual ~FormFactoryBase_1402ec020() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSDebris;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402ec020 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

template ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
}   // namespace f4m_1402ec020

// @f4 0x1402ec470
namespace f4m_1402ec470 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class TESForm;
void FUN_140151e30(TESForm* form);

class __declspec(novtable) TESForm {
public:
    __forceinline TESForm() {
        FUN_140151e30(this);
    }
    virtual ~TESForm();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[5];
};

class __declspec(novtable) BGSPreloadable {
public:
    virtual ~BGSPreloadable();
};

class BGSDebris : public TESForm, public BGSPreloadable {
public:
    __forceinline BGSDebris() {
        formType = 0x5b;
    }
    virtual ~BGSDebris();

    struct Data {
        __forceinline Data() : data(0), unk08(0) {}

        void* data;
        uint64_t unk08;
    } debris;
};

// Allocates a new debris form.
BGSDebris* FUN_1402ec470() {
    return new BGSDebris();
}
}   // namespace f4m_1402ec470
