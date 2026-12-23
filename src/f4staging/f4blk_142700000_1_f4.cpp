// src/f4staging/f4blk_142700000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427011f0
namespace f4m_1427011f0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1427011f0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

namespace BSScript {

// An object's script and the values of its properties.  src: PC_PDB_2019 BSScript::BoundScript
class BoundScript {
public:
    enum DiffType {};

    // A property value.  src: PC_PDB_2019 BSScript::BoundScript::SimpleValue
    class SimpleValue {
    public:
        SimpleValue(const SimpleValue& other);
        ~SimpleValue() { DestructValue(); }

        uint32_t eType : 16;
        DiffType eDiffType : 16;
        int64_t data[2];

    private:
        void DestructValue();
    };

    // A property's name and value.  src: PC_PDB_2019 BSScript::BoundScript::PropertySetting
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };
};

} // namespace BSScript

// BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>.  src: PC_PDB_2019 (layout)
class Unknown1427011f0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::Add.  src: PC_PDB_2019 0x1427011f0
    uint32_t FUN_1427011f0(const BSScript::BoundScript::PropertySetting& aValue);
};

uint32_t Unknown1427011f0Array::FUN_1427011f0(const BSScript::BoundScript::PropertySetting& aValue)
{
    Unknown1427011f0Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSScript::BoundScript::PropertySetting));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSScript::BoundScript::PropertySetting*>(data) + index) BSScript::BoundScript::PropertySetting(aValue);
    }
    return index;
}
}   // namespace f4m_1427011f0

// @f4 0x142701ff0
namespace f4m_142701ff0 {
class BSFixedString {
  const char *data;
};

namespace BSScript {
class Variable {
public:
  void PreSave(class IVMSaveLoadInterface &) const;
  unsigned long long data[2];
};
class IVirtualMachine;
class StackFrame;
class Stack;

namespace Internal {
class WritableStringTable {
public:
  void AddToStringTable(const BSFixedString &);
};
} // namespace Internal

namespace UnlinkedTypes {
class Function {
public:
  Function();
  ~Function();
  void AddToStringTable(Internal::WritableStringTable &) const;
  char data[0xf0];
};
} // namespace UnlinkedTypes

class IVMSaveLoadInterface {
public:
  virtual void s0() = 0;
  virtual void s1() = 0;
  virtual void s2() = 0;
  virtual void s3() = 0;
  virtual void s4() = 0;
  virtual void s5() = 0;
  virtual void s6() = 0;
  virtual void s7() = 0;
  virtual void s8() = 0;
  virtual void s9() = 0;
  virtual void s10() = 0;
  virtual void s11() = 0;
  virtual void s12() = 0;
  virtual void s13() = 0;
  virtual void s14() = 0;
  virtual void s15() = 0;
  virtual void s16() = 0;
  virtual void s17() = 0;
  virtual void s18() = 0;
  virtual void s19() = 0;
  virtual Internal::WritableStringTable &GetWritableStringTable() = 0;
};

class IFunction {
public:
  virtual ~IFunction() = 0;
  virtual const BSFixedString &GetName() const = 0;
  virtual const BSFixedString &GetObjectTypeName() const = 0;
  virtual const BSFixedString &GetStateName() const = 0;
  virtual void v4() = 0;
  virtual void v5() = 0;
  virtual void v6() = 0;
  virtual void v7() = 0;
  virtual void v8() = 0;
  virtual bool GetIsStatic() const = 0;
};

class ObjectTypeInfo {
public:
  void *pad0;
  void *pad1;
  BSFixedString name;
};

template <class T> struct BSTSmartPointer {
  T *ptr;
  T *operator->() const { return ptr; }
};

class MemoryPage {
public:
  unsigned size;
  char data[1];
};

struct MemoryPageData {
  MemoryPage *page;
  unsigned availableMemoryInBytes;
};

class StackFrame {
public:
  Stack &rkParent;
  StackFrame *pPreviousFrame;
  BSTSmartPointer<IFunction> pOwningFunction;
  BSTSmartPointer<ObjectTypeInfo> pOwningObjectType;
  unsigned uiIP;
  Variable kSelf;
  unsigned uiSize;
  bool bInstructionsValid;

  void PreSave(IVMSaveLoadInterface &, const IVirtualMachine &) const;
};

class Stack {
public:
  void *refs;
  void *policy;
  void *profilePolicy;
  unsigned capacity : 31;
  unsigned local : 1;
  unsigned pad;
  union {
    MemoryPageData *heap;
    MemoryPageData local[3];
  } data;
  unsigned size;
  unsigned frames;
  StackFrame *top;

  __forceinline MemoryPageData *pages() { return local ? data.local : data.heap; }
  static __forceinline bool Contains(const MemoryPage *p, const StackFrame *f) {
    return (const char *)f >= p->data && (const char *)f < p->data + p->size;
  }
  __forceinline unsigned GetPageForFrame(const StackFrame *frame) {
    unsigned i = 0;
    bool found = false;
    while (i < size && !found) {
      found = Contains(pages()[i].page, frame);
      if (!found)
        ++i;
    }
    return i;
  }
  __forceinline Variable &GetStackFrameVariable(const StackFrame *frame, unsigned index,
                                  unsigned pageHint) {
    unsigned page = pageHint;
    if (!(page < size && Contains(pages()[page].page, frame)))
      page = GetPageForFrame(frame);
    unsigned offset = (unsigned)(size_t)frame - (unsigned)(size_t)pages()[page].page - 4 + sizeof(StackFrame) + index * sizeof(Variable);
    while (offset + sizeof(Variable) > pages()[page].page->size) {
      unsigned sz = pages()[page].page->size;
      offset += pages()[page].availableMemoryInBytes - sz;
      ++page;
    }
    return *(Variable *)(pages()[page].page->data + offset);
  }
};
} // namespace BSScript

extern bool FUN_1427074b0(const void *apLinkedFunction, const void *apObjType,
                          const BSScript::IVirtualMachine &akVM,
                          BSScript::UnlinkedTypes::Function &arkUnlinkedFunction);

namespace BSScript {
// src: PC_PDB_2019 0x142701ff0
void StackFrame::PreSave(IVMSaveLoadInterface &akSaveLoadInterface,
                         const IVirtualMachine &akVM) const {
  Internal::WritableStringTable &table = akSaveLoadInterface.GetWritableStringTable();
  table.AddToStringTable(pOwningObjectType->name);
  table.AddToStringTable(pOwningFunction->GetObjectTypeName());
  table.AddToStringTable(pOwningFunction->GetName());
  if (!pOwningFunction->GetIsStatic())
    table.AddToStringTable(pOwningFunction->GetStateName());
  UnlinkedTypes::Function kunlinkedFunction;
  if (FUN_1427074b0(&pOwningFunction, &pOwningObjectType, akVM, kunlinkedFunction))
    kunlinkedFunction.AddToStringTable(table);
  kSelf.PreSave(akSaveLoadInterface);
  unsigned hint = rkParent.GetPageForFrame(this);
  for (unsigned i = 0; i < uiSize; ++i)
    rkParent.GetStackFrameVariable(this, i, hint).PreSave(akSaveLoadInterface);
}
} // namespace BSScript
}   // namespace f4m_142701ff0
