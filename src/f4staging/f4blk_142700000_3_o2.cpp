// src/f4staging/f4blk_142700000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x142703960
namespace f4m_142703960 {
// src: PC_PDB_2019 0x142703960 (BSScript/BSScriptStack.cpp)
// BSScript::Stack::Stack: an empty script stack with its page policy, profiler, id, type, completion callback and the
// object to unbind when it finishes.

// BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet)
void FUN_141b10d00(BSTArrayBase* apArray);

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;   // 00
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRHS) : pPtr(aRHS.pPtr)
    {
        if (aRHS.pPtr)
            RefManager<T>::Acquire(aRHS.pPtr);
    }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: inline storage flagged in the top bit of the capacity)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    unsigned int uiCapacity;   // 00
    union
    {
        void* pHeap;
        char cLocal[N];
    } Data;                    // 08
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>
{
public:
    BSTSmallArray() { FUN_141b10d00(&kBase); }

    BSTArrayBase kBase;   // after the allocator
};

namespace BSScript
{
    struct IMemoryPagePolicy;
    class IProfilePolicy;
    class StackFrame;

    namespace Internal
    {
        class CodeTasklet;
    }

    // src: PC_PDB_2019 (reduced)
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        void IncRef() { kRefCount.IncRef(); }

        BSIntrusiveRefCounted kRefCount;   // 08
    };

    // src: PC_PDB_2019 (reduced)
    class Object
    {
    public:
        void IncRef();
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoneType = 0
        };

        TypeInfo() : uiRawType(0) {}

        union
        {
            unsigned __int64 uiRawType;   // 00
            RawType eRawType;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable)
    class Variable
    {
    public:
        Variable()
        {
            varType.eRawType = TypeInfo::kNoneType;
            value.p = 0;
        }

        TypeInfo varType;   // 00
        union
        {
            void* p;
            int i;
        } value;            // 08
    };

    // src: PC_PDB_2019
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum StackType
        {
        };

        enum State
        {
        };

        enum FreezeState
        {
        };

        // src: PC_PDB_2019 (16-byte page record)
        struct MemoryPageData
        {
            void* pPage;                  // 00
            unsigned int uiAvailable;     // 08
        };

        Stack(IMemoryPagePolicy& arkPagePolicy, IProfilePolicy* apProfilePolicy, unsigned int auiStackID,
              StackType aeStackType, const BSTSmartPointer<IStackCallbackFunctor>& akCallback,
              const BSTSmartPointer<Object>& akObjToUnbind);

        IMemoryPagePolicy& rkPolicy;                               // 08
        IProfilePolicy* pProfilePolicy;                            // 10
        BSTSmallArray<MemoryPageData, 3> kPages;                   // 18
        unsigned int uiFrames;                                     // 58
        StackFrame* pTop;                                          // 60
        State eState;                                              // 68
        FreezeState eFreezeState;                                  // 6c
        Variable kReturnValue;                                     // 70
        unsigned int uiStackID;                                    // 80
        StackType eStackType;                                      // 84
        BSTSmartPointer<Internal::CodeTasklet> pOwningTasklet;     // 88
        BSTSmartPointer<IStackCallbackFunctor> kCallback;          // 90
        BSTSmartPointer<Object> kObjToUnbind;                      // 98
        BSTSmartPointer<Stack> kNextStack;                         // a0
    };

    Stack::Stack(IMemoryPagePolicy& arkPagePolicy, IProfilePolicy* apProfilePolicy, unsigned int auiStackID,
                 StackType aeStackType, const BSTSmartPointer<IStackCallbackFunctor>& akCallback,
                 const BSTSmartPointer<Object>& akObjToUnbind) :
        rkPolicy(arkPagePolicy),
        pProfilePolicy(apProfilePolicy),
        uiFrames(0),
        pTop(0),
        eState(State(0)),
        eFreezeState(FreezeState(0)),
        uiStackID(auiStackID),
        eStackType(aeStackType),
        kCallback(akCallback),
        kObjToUnbind(akObjToUnbind)
    {
    }
}
}   // namespace f4m_142703960

// @f4 0x142703a20
namespace f4m_142703a20 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
};

class Counted {
public:
    virtual ~Counted();
    long refCount;
};

struct Storage;
struct Block;
struct Owner {
    uint8_t pad00[0x18];
    uint8_t part18[0x38];
    uint8_t part50[0x20];
    uint8_t part70[0x18];
    Counted* shared88;
    Counted* shared90;
    Block* block98;
    Storage* storageA0;
};

bool FUN_142703b30(Owner* o);
void FUN_1426ee8b0(Storage* s);
uint32_t FUN_1426ed210(Block* b);
void FUN_1426ebfa0(Block* b);
void FUN_1426f0960(void* p);
void FUN_142709080(void* p, bool flag);
void FUN_141b10fc0(void* p);

void FUN_142703a20(Owner* self)
{
    ContextSlot context(0x12);
    while (FUN_142703b30(self)) {
    }
    context.Restore();
    FUN_1426ee8b0(self->storageA0);
    Block* block = self->block98;
    if (block) {
        if (FUN_1426ed210(block) == 0) {
            FUN_1426ebfa0(block);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
        }
    }
    Counted* shared = self->shared90;
    if (shared) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    shared = self->shared88;
    if (shared) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    FUN_1426f0960(self->part70);
    FUN_142709080(self->part18, true);
    FUN_141b10fc0(self->part50);
}
}   // namespace f4m_142703a20

// @f4 0x142703b30
namespace f4m_142703b30 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScriptMemoryContext {
  unsigned previous;
  ScriptMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  void Restore() { DAT_146a8c9c0 = previous; }
};

namespace BSScript {
class Variable {
public:
  uint64_t type, value;
};
class IFunction {
public:
  virtual ~IFunction();
  virtual const BSFixedString &GetName() const = 0;
  virtual const BSFixedString &GetObjectTypeName() const = 0;
  virtual const BSFixedString &GetStateName() const = 0;
  volatile long refCount;
};
class IProfilePolicy {
public:
  virtual ~IProfilePolicy();
  virtual void StackFramePushQueued(unsigned, unsigned,
                                    const class FunctionCallQueryPointer &) = 0;
  virtual void StackFramePushed(unsigned, unsigned, const Variable &,
                                const BSFixedString &, const BSFixedString &,
                                const BSFixedString &) = 0;
  virtual void StackFramePopQueued(unsigned, unsigned, const Variable &,
                                   const BSFixedString &, const BSFixedString &,
                                   const BSFixedString &) = 0;
  virtual void StackFramePopped(unsigned, unsigned, const Variable &,
                                const BSFixedString &, const BSFixedString &,
                                const BSFixedString &) = 0;
};
class Stack;
class StackFrame {
public:
  Stack &rkParent;
  StackFrame *pPreviousFrame;
  IFunction *pOwningFunction;
  void *pOwningObjectType;
  unsigned uiIP;
  Variable kSelf;
  unsigned uiSize;
  bool bInstructionsValid;
  void Clear();
};
struct MemoryPage {
  unsigned size;
  char data[1];
};
class IMemoryPagePolicy {
public:
  virtual ~IMemoryPagePolicy();
  virtual unsigned MaximumStackDepth() const = 0;
  virtual unsigned StackLimitSlot2() const = 0;
  virtual unsigned AllocatePage(unsigned, unsigned, MemoryPage *&) = 0;
  virtual unsigned GetLargestAvailablePage(MemoryPage *&) = 0;
  virtual void DisposePage(MemoryPage *&) = 0;
};
class Stack {
public:
  struct MemoryPageData {
    MemoryPage *page;
    unsigned availableMemoryInBytes;
  };
  struct PageArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
      MemoryPageData *heap;
      MemoryPageData pages[3];
    };
    unsigned size;
    MemoryPageData &operator[](unsigned i) { return (local ? pages : heap)[i]; }
    void FUN_1427098f0();
  };
  unsigned refCount;
  IMemoryPagePolicy &rkPolicy;
  IProfilePolicy *pProfilePolicy;
  PageArray kPages;
  unsigned uiFrames;
  StackFrame *pTop;
  unsigned eState, eFreezeState;
  Variable kReturnValue;
  unsigned uiStackID;
  unsigned GetPageForFrame(const StackFrame *) const;
  bool PopFrame();
};

// src: PC_PDB_2019 0x142703b30
bool Stack::PopFrame() {
  ScriptMemoryContext context;
  bool popped = false;
  if (uiFrames > 0 && kPages.size > 0 && pTop) {
    if (pProfilePolicy) {
      IFunction *function = pTop->pOwningFunction;
      if (function) {
        _InterlockedIncrement(&function->refCount);
        StackFrame *profiled = pTop;
        pProfilePolicy->StackFramePopped(
            uiStackID, uiFrames - 1, profiled->kSelf,
            function->GetObjectTypeName(), function->GetStateName(),
            function->GetName());
        if (_InterlockedDecrement(&function->refCount) == 0)
          delete function;
      }
    }
    StackFrame *frame = pTop;
    pTop = frame->pPreviousFrame;
    unsigned bytes = sizeof(StackFrame) + frame->uiSize * sizeof(Variable);
    frame->Clear();
    unsigned first = GetPageForFrame(frame);
    if (reinterpret_cast<char *>(frame) != kPages[first].page->data)
      ++first;
    for (unsigned i = kPages.size - 1; i >= first && kPages.size > 0; --i) {
      unsigned pageSize = kPages[i].page->size;
      unsigned available = kPages[i].availableMemoryInBytes;
      bytes += available - pageSize;
      rkPolicy.DisposePage(kPages[i].page);
      kPages.FUN_1427098f0();
    }
    if (bytes && first) {
      memset(frame, 0, bytes);
      kPages[first - 1].availableMemoryInBytes += bytes;
    }
    --uiFrames;
    popped = true;
  }
  context.Restore();
  return popped;
}
} // namespace BSScript
}   // namespace f4m_142703b30

// @f4 0x142703d70
namespace f4m_142703d70 {
class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSScrapArrayAllocator {
public:
    void* pAllocator;
    void* pBuffer;
    uint32_t uiBufferSize;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {

class TypeInfo {
public:
    uint64_t uiRawType;
};

class Variable {
public:
    TypeInfo VarType;
    uint64_t uiValue;
};

class ObjectTypeInfo;

class IFunction {
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const = 0;
    virtual const BSFixedString& GetObjectTypeName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual TypeInfo GetReturnType() const = 0;
    virtual uint32_t GetParamCount() const = 0;
    virtual void GetParam(uint32_t auiIndex, BSFixedString& aName, TypeInfo& aType) const = 0;
    virtual uint32_t GetStackFrameSize() const = 0;
};

class IProfilePolicy {
public:
    virtual ~IProfilePolicy();
    virtual void StackFramePushQueued(uint32_t auiStackID, uint32_t auiFrameNumber, const void* apCallQuery) = 0;
    virtual void StackFramePushed(uint32_t auiStackID, uint32_t auiFrameNumber, const Variable& akSelf, const BSFixedString& asScriptName, const BSFixedString& asStateName, const BSFixedString& asFunctionName) = 0;
};

class IMemoryPagePolicy;

// Stand-in for BSTSmallArray<Stack::MemoryPageData,3> (0x40 bytes).
struct MemoryPageData {
    void* pPage;
    uint32_t uiPageSize;
};
struct MemoryPages {
    uint32_t uiBufferSize;
    union {
        void* pHeapBuffer;
        MemoryPageData kLocal[3];
    };
    uint32_t uiSize;
};

class StackFrame {
    bool InitFrame(const BSTSmartPointer<IFunction>& apFunc, const BSTSmartPointer<ObjectTypeInfo>& apObjType, const Variable& akSelf, const BSScrapArray<Variable>& akArguments);
    friend class Stack;
};

class Stack {
public:
    enum PushResult { PR_OK, PR_FAILED };

    PushResult PushFrame(const BSTSmartPointer<IFunction>& apFunc, const BSTSmartPointer<ObjectTypeInfo>& apObjType, const Variable& akSelf, const BSScrapArray<Variable>& akArguments);
    bool PopFrame();

private:
    PushResult PushBlankFrame(uint32_t auiFrameSize, bool abIsNative);

    uint32_t uiRefCount;               // +0x0
    IMemoryPagePolicy* pPolicy;        // +0x8 (reference in the engine)
    IProfilePolicy* pProfilePolicy;    // +0x10
    MemoryPages kPages;                // +0x18 BSTSmallArray<MemoryPageData,3>
    uint32_t uiFrames;                 // +0x58
    StackFrame* pTop;                  // +0x60
    uint32_t eState;                   // +0x68
    uint32_t eFreezeState;             // +0x6c
    Variable kReturnValue;             // +0x70
    uint32_t uiStackID;                // +0x80
};

// src: PC_PDB_2019 0x142703d70
Stack::PushResult Stack::PushFrame(const BSTSmartPointer<IFunction>& apFunc, const BSTSmartPointer<ObjectTypeInfo>& apObjType, const Variable& akSelf, const BSScrapArray<Variable>& akArguments)
{
    PushResult eResult = PR_FAILED;
    if (apFunc.pPtr && apObjType.pPtr) {
        uint32_t uiNumArgs = akArguments.size;
        if (uiNumArgs <= apFunc.pPtr->GetStackFrameSize()) {
            eResult = PushBlankFrame(apFunc.pPtr->GetStackFrameSize(), false);
            if (eResult == PR_OK && pTop) {
                if (pProfilePolicy) {
                    IFunction* pFunc = apFunc.pPtr;
                    pProfilePolicy->StackFramePushed(uiStackID, uiFrames - 1, akSelf, pFunc->GetObjectTypeName(), pFunc->GetStateName(), pFunc->GetName());
                }
                if (!pTop->InitFrame(apFunc, apObjType, akSelf, akArguments)) {
                    PopFrame();
                    eResult = PR_FAILED;
                }
            }
        }
    }
    return eResult;
}

}
}   // namespace f4m_142703d70
