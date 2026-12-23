// src/f4staging/f4blk_141360000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include <new>

// @f4 0x14136a290
namespace f4m_14136a290 {
// src: PC_PDB_2019 0x14136a290
// GameScript::StoryEventArguments<Ref,Form,Empty,Empty,Empty,Empty>::operator()(BSScrapArray<BSScript::Variable>&) const
extern __declspec(thread) int32_t DAT_146a8c9c0; // src: reasoned (TLS memory context)

struct BGSKeyword;
struct BGSStoryEvent;
BGSKeyword* FUN_1407ec6f0(const BGSStoryEvent* self, uint32_t idx); // BGSStoryEvent::QKeyword

namespace BSScript {
class Variable {
private:
  void Assign(const Variable& other);
public:
  void operator=(const Variable& other) { Assign(other); }
private:
  void Cleanup();
public:
  ~Variable() { Cleanup(); }
  struct TypeInfo { union { uint64_t bits; uint32_t rawType; }; } varType;
  uint64_t value;
};
}
using BSScript::Variable;

Variable FUN_14135c860(BGSKeyword* form, void* vm);       // CreateVarFromValue<TESForm>

struct ScrapStorage { // BSScrapArray<BSScript::Variable>
  void* heap;
  Variable* data;
  uint32_t capacity;
};
struct VarArray : ScrapStorage, BSTArrayBase {};
bool FUN_140551440(VarArray* self, uint32_t n); // BSTArray::SetSize

struct StoryEventArgs { // src: reasoned
  uint32_t referenceIndex;
  uint32_t keywordIndex;
  uint8_t emptyConverters[4];
  BGSStoryEvent* event;
  void* vm;
  uint32_t argCount;
};
void FUN_14136bf10(const StoryEventArgs* self, BGSStoryEvent* event, void* vm, Variable* out); // RefStoryEventArgConverter::ConvertVariable

extern Variable DAT_145a69250; // noneVar
extern uint32_t DAT_145a69260; // src: reasoned (noneVar init guard)
extern "C" void DAT_142bd23c0(); // src: reasoned (noneVar atexit dtor)
extern "C" int __cdecl atexit(void (__cdecl*)(void));

template<unsigned Index>
static inline void EmptyConvert(Variable* data)
{
  uint32_t guard = DAT_145a69260;
  if (!(guard & 1)) {
    DAT_145a69250.varType.bits = 0;
    DAT_145a69250.varType.rawType = 0;
    DAT_145a69250.value = 0;
    DAT_145a69260 = guard | 1;
    atexit(DAT_142bd23c0);
  }
  data[Index] = DAT_145a69250;
}

struct ContextScope {
  int32_t previous;
  explicit ContextScope(int32_t next) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
  ~ContextScope() { DAT_146a8c9c0 = previous; }
};
bool FUN_14136a290(const StoryEventArgs* self, VarArray* arArgs)
{
  ContextScope scope(0x12);
  FUN_140551440(arArgs, self->argCount);
  FUN_14136bf10(self, self->event, self->vm, arArgs->data);
  if (self->argCount > 1) {
    Variable* dst = arArgs->data;
    void* vm = self->vm;
    Variable tmp = FUN_14135c860(FUN_1407ec6f0(self->event, self->keywordIndex), vm);
    Variable::TypeInfo newType = tmp.varType;
    tmp.varType = dst[1].varType;
    uint64_t newValue = tmp.value;
    dst[1].varType = newType;
    uint64_t oldValue = dst[1].value;
    dst[1].value = newValue;
    tmp.value = oldValue;
  }
  if (self->argCount > 2) EmptyConvert<2>(arArgs->data);
  if (self->argCount > 3) EmptyConvert<3>(arArgs->data);
  if (self->argCount > 4) EmptyConvert<4>(arArgs->data);
  if (self->argCount > 5) EmptyConvert<5>(arArgs->data);
  return true;
}
}   // namespace f4m_14136a290

// @f4 0x14136a690
namespace f4m_14136a690 {
extern __declspec(thread) int DAT_146a8c9c0;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable FUN_14135ca90(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = FUN_14135ca90(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                arVar = DAT_145a69250;
            }
        };

        // StoryEventArguments<Ref, Location, Location, Empty, Empty, Empty>
        class StoryEventArguments_14136a690
        {
        public:
            bool FUN_14136a690(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            RefStoryEventArgConverter kArg1;   // 00
            LocationStoryEventArgConverter kArg2;   // 04
            LocationStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 0D
            EmptyStoryEventArgConverter kArg6;   // 0E
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x14136a690 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_14136a690::FUN_14136a690(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace f4m_14136a690

// @f4 0x14136a8b0
namespace f4m_14136a8b0 {
// src: PC_PDB_2019 0x14136a290
// GameScript::StoryEventArguments<Ref,Form,Empty,Empty,Empty,Empty>::operator()(BSScrapArray<BSScript::Variable>&) const
extern __declspec(thread) int32_t DAT_146a8c9c0; // src: reasoned (TLS memory context)

struct BGSKeyword;
struct BGSStoryEvent;
BGSKeyword* FUN_1407ec700(const BGSStoryEvent* self, uint32_t idx); // BGSStoryEvent::QKeyword

namespace BSScript {
class Variable {
private:
  void Assign(const Variable& other);
public:
  void operator=(const Variable& other) { Assign(other); }
private:
  void Cleanup();
public:
  ~Variable() { Cleanup(); }
  struct TypeInfo { union { uint64_t bits; uint32_t rawType; }; } varType;
  uint64_t value;
};
}
using BSScript::Variable;

Variable FUN_14135ca90(BGSKeyword* form, void* vm);       // CreateVarFromValue<TESForm>

struct ScrapStorage { // BSScrapArray<BSScript::Variable>
  void* heap;
  Variable* data;
  uint32_t capacity;
};
struct VarArray : ScrapStorage, BSTArrayBase {};
bool FUN_140551440(VarArray* self, uint32_t n); // BSTArray::SetSize

struct StoryEventArgs { // src: reasoned
  uint32_t referenceIndex;
  uint32_t keywordIndex;
  uint8_t emptyConverters[4];
  BGSStoryEvent* event;
  void* vm;
  uint32_t argCount;
};
void FUN_14136bf10(const StoryEventArgs* self, BGSStoryEvent* event, void* vm, Variable* out); // RefStoryEventArgConverter::ConvertVariable

extern Variable DAT_145a69250; // noneVar
extern uint32_t DAT_145a69260; // src: reasoned (noneVar init guard)
extern "C" void DAT_142bd23c0(); // src: reasoned (noneVar atexit dtor)
extern "C" int __cdecl atexit(void (__cdecl*)(void));

template<unsigned Index>
static inline void EmptyConvert(Variable* data)
{
  uint32_t guard = DAT_145a69260;
  if (!(guard & 1)) {
    DAT_145a69250.varType.bits = 0;
    DAT_145a69250.varType.rawType = 0;
    DAT_145a69250.value = 0;
    DAT_145a69260 = guard | 1;
    atexit(DAT_142bd23c0);
  }
  data[Index] = DAT_145a69250;
}

struct ContextScope {
  int32_t previous;
  explicit ContextScope(int32_t next) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
  ~ContextScope() { DAT_146a8c9c0 = previous; }
};
bool FUN_14136a8b0(const StoryEventArgs* self, VarArray* arArgs)
{
  ContextScope scope(0x12);
  FUN_140551440(arArgs, self->argCount);
  FUN_14136bf10(self, self->event, self->vm, arArgs->data);
  if (self->argCount > 1) {
    Variable* dst = arArgs->data;
    void* vm = self->vm;
    Variable tmp = FUN_14135ca90(FUN_1407ec700(self->event, self->keywordIndex), vm);
    Variable::TypeInfo newType = tmp.varType;
    tmp.varType = dst[1].varType;
    uint64_t newValue = tmp.value;
    dst[1].varType = newType;
    uint64_t oldValue = dst[1].value;
    dst[1].value = newValue;
    tmp.value = oldValue;
  }
  if (self->argCount > 2) EmptyConvert<2>(arArgs->data);
  if (self->argCount > 3) EmptyConvert<3>(arArgs->data);
  if (self->argCount > 4) EmptyConvert<4>(arArgs->data);
  if (self->argCount > 5) EmptyConvert<5>(arArgs->data);
  return true;
}
}   // namespace f4m_14136a8b0

// @f4 0x14136aac0
namespace f4m_14136aac0 {
extern __declspec(thread) int DAT_146a8c9c0;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable FUN_14135ca90(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable FUN_14135c860(TESForm* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = FUN_14135ca90(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = FUN_14135c860(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                arVar = DAT_145a69250;
            }
        };

        // StoryEventArguments<Ref, Location, Form, Empty, Empty, Empty>
        class StoryEventArguments_14136aac0
        {
        public:
            bool FUN_14136aac0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            RefStoryEventArgConverter kArg1;   // 00
            LocationStoryEventArgConverter kArg2;   // 04
            FormStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 0D
            EmptyStoryEventArgConverter kArg6;   // 0E
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x14136aac0 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_14136aac0::FUN_14136aac0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace f4m_14136aac0
