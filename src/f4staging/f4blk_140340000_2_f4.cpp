// src/f4staging/f4blk_140340000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140342380
namespace f4m_140342380 {
// The destructor of ConcreteFormFactory<TESObjectDOOR, 32>: clears the factory slot of form type 32 (0x20), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140342380 {
public:
    virtual ~FormFactoryBase_140342380() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectDOOR;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140342380 {
public:
    void FUN_140342380();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_140342380()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectDOOR, 32>::FUN_140342380();
}   // namespace f4m_140342380

// @f4 0x140342c20
namespace f4m_140342c20 {
extern void FUN_141b42770(void *destination, const void *source);
struct CopiedPayload {
  uint32_t identifier;
  void *value;
  CopiedPayload(const CopiedPayload &source) : identifier(source.identifier) {
    FUN_141b42770(&value, &source.value);
  }
};
struct PayloadResult {
  CopiedPayload payload;
  bool ready;
};
// src: reasoned — constructs a result payload in place and marks the result
// ready.
void CopyConstructPayloadResult(PayloadResult *destination,
                                const PayloadResult *source) {
  new (&destination->payload) CopiedPayload(source->payload);
  destination->ready = true;
}
}   // namespace f4m_140342c20
