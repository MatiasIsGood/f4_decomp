// src/f4staging/f4blk_1405e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405ef3b0
namespace f4m_1405ef3b0 {
// The destructor of ConcreteFormFactory<TESQuest, 80>: clears the factory slot of form type 80 (0x50), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1405ef3b0 {
public:
    virtual ~FormFactoryBase_1405ef3b0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESQuest;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1405ef3b0 {
public:
    void FUN_1405ef3b0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1405ef3b0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESQuest, 80>::FUN_1405ef3b0();
}   // namespace f4m_1405ef3b0

// @f4 0x1405ef5c0
namespace f4m_1405ef5c0 {

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~HeapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct ArrayPair_1405ef5c0 {
    uint64_t unk00;
    HeapArray first;
    HeapArray second;

    ~ArrayPair_1405ef5c0();
};

// src: reasoned name (destructor of an unidentified class that holds two heap arrays)
ArrayPair_1405ef5c0::~ArrayPair_1405ef5c0()
{
}
}   // namespace f4m_1405ef5c0
