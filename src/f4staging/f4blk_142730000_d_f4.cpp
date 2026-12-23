// src/f4staging/f4blk_142730000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14273d730
namespace f4m_14273d730 {
// Stand-ins for the engine's smart pointer and its intrusive reference policy (not in the shared headers yet).
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSScript {

class BSFixedString {
public:
    const char* handle;
};

class IFunction {
public:
    virtual ~IFunction();
    volatile long refCount;
};

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    volatile long refCount;
};

namespace Internal {

class VirtualMachine {
public:
    bool GetStaticFunction(const char* asObjectName, const char* asFunctionName,
                           BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apObj,
                           BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunc);

private:
    char earlierMembers[192];
    BSSpinLock kTypeInfoLock;
};

}  // namespace Internal
}  // namespace BSScript

// The callees: the string constructor returns the address of the string it built.
BSScript::BSFixedString* FUN_141b41d40(BSScript::BSFixedString* self, const char* text);
void FUN_141b41e60(BSScript::BSFixedString* self);
bool FUN_142741810(BSScript::Internal::VirtualMachine* self, const BSScript::BSFixedString& name,
                   BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apObj);
bool FUN_1426f3c20(const BSScript::ObjectTypeInfo* self, const BSScript::BSFixedString& name,
                   BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>& apFunc, bool found);

// src: PC_PDB_2019 0x14273d730
bool BSScript::Internal::VirtualMachine::GetStaticFunction(const char* asObjectName, const char* asFunctionName,
                                                           BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apObj,
                                                           BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunc)
{
    bool result = true;
    BSAutoLock<BSSpinLock> lock(kTypeInfoLock);
    BSFixedString objectName;
    BSFixedString* objectNameRef = FUN_141b41d40(&objectName, asObjectName);
    bool objectFound = FUN_142741810(this, *objectNameRef, apObj);
    FUN_141b41e60(&objectName);
    if (objectFound)
    {
        ObjectTypeInfo* typeInfo = apObj.pPtr;
        BSFixedString functionName;
        BSFixedString* functionNameRef = FUN_141b41d40(&functionName, asFunctionName);
        FUN_1426f3c20(typeInfo, *functionNameRef, apFunc, result);
        FUN_141b41e60(&functionName);
        if (apFunc.pPtr == 0)
            result = false;
    }
    else
    {
        ObjectTypeInfo* oldObject = apObj.pPtr;
        if (oldObject != 0)
        {
            apObj.pPtr = 0;
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
                delete oldObject;
        }
        IFunction* oldFunction = apFunc.pPtr;
        if (oldFunction != 0)
        {
            apFunc.pPtr = 0;
            if (_InterlockedDecrement(&oldFunction->refCount) == 0)
                delete oldFunction;
        }
        result = false;
    }
    return result;
}
}   // namespace f4m_14273d730

// @f4 0x14273db60
namespace f4m_14273db60 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned saved;
  explicit MemoryContext(unsigned id) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {
    if (ptr)
      ptr->IncRef();
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && old->DecRef() == 0)
      delete old;
  }
};
namespace BSScript {
class Stack {
public:
  long refCount;
  char pageData[84];
  unsigned uiFrames;
  char frameState[36];
  unsigned uiStackID;
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
  ~Stack();
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
};
namespace Internal {
class IFuncCallQuery {
  long refCount;

public:
  virtual ~IFuncCallQuery();
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
};
struct FunctionMessage {
  enum Type { Return, Call };
  Type eType;
  BSTSmartPointer<Stack> pStack;
  BSTSmartPointer<IFuncCallQuery> pFuncQuery;
  FunctionMessage(Type t, Stack *stack,
                  const BSTSmartPointer<IFuncCallQuery> &q)
      : eType(t), pStack(stack), pFuncQuery(q) {}
};
struct FuncQueue {
  virtual ~FuncQueue();
  virtual bool Push(const FunctionMessage &);
  char queueState[32];
};
struct FuncArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Push(const FunctionMessage &m) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned i = AddUninitialized(allocator, capacity, sizeof(FunctionMessage));
    new (static_cast<FunctionMessage *>(data) + i) FunctionMessage(m);
  }
};
struct ProfilePolicy {
  virtual ~ProfilePolicy();
  virtual void Queue(unsigned stackID, unsigned frames,
                     const BSTSmartPointer<IFuncCallQuery> &query);
};
class VirtualMachine {
  char runtime[176];
  ProfilePolicy *pProfilePolicy;
  char policies[392];
  BSSpinLock kFuncQueueLock;
  char messages[32792];
  FuncQueue kFuncMsgQueue;
  FuncArray kOverflowFuncMsgArray;
  char tasklets[24];
  unsigned uiWaitingFunctionMessages;

public:
  bool QueueFunctionCall(Stack *, const BSTSmartPointer<IFuncCallQuery> &);
};
// src: PC_PDB_2019 0x14273db60
bool VirtualMachine::QueueFunctionCall(
    Stack *apStack, const BSTSmartPointer<IFuncCallQuery> &akQuery) {
  if (pProfilePolicy)
    pProfilePolicy->Queue(apStack->uiStackID, apStack->uiFrames, akQuery);
  MemoryContext context(18);
  bool result;
  {
    BSAutoLock<BSSpinLock> guard(kFuncQueueLock);
    bool queued = kFuncMsgQueue.Push(
        FunctionMessage(FunctionMessage::Call, apStack, akQuery));
    if (!queued) {
      kOverflowFuncMsgArray.Push(
          FunctionMessage(FunctionMessage::Call, apStack, akQuery));
      queued = true;
    }
    ++uiWaitingFunctionMessages;
    result = queued;
  }

  return result;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14273db60

// @f4 0x14273dde0
namespace f4m_14273dde0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned saved;
  explicit MemoryContext(unsigned id) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {
    if (ptr)
      ptr->IncRef();
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && old->DecRef() == 0)
      delete old;
  }
};
namespace BSScript {
class StackFunction {
public:
  virtual ~StackFunction();
  virtual const void *GetName() const;
  virtual const void *GetObjectTypeName() const;
  virtual const void *GetStateName() const;
  long refs;
  void IncRef() { _InterlockedIncrement(&refs); }
  long DecRef() { return _InterlockedDecrement(&refs); }
};
struct StackFrame {
  char links[16];
  StackFunction *pFunction;
  char frameInfo[16];
  char self;
};
class Stack {
public:
  long refCount;
  char pageData[84];
  unsigned uiFrames;
  StackFrame *pFrame;
  char frameState[24];
  unsigned uiStackID;
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
  ~Stack();
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
};
namespace Internal {
class IFuncCallQuery {
  long refCount;

public:
  virtual ~IFuncCallQuery();
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
};
struct FunctionMessage {
  enum Type { Call = 1, Return };
  Type eType;
  BSTSmartPointer<Stack> pStack;
  BSTSmartPointer<IFuncCallQuery> pFuncQuery;
  FunctionMessage(Type t, Stack *stack,
                  const BSTSmartPointer<IFuncCallQuery> &q)
      : eType(t), pStack(stack), pFuncQuery(q) {}
};
struct FuncQueue {
  virtual ~FuncQueue();
  virtual bool Push(const FunctionMessage &);
  char queueState[32];
};
struct FuncArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Push(const FunctionMessage &m) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned i = AddUninitialized(allocator, capacity, sizeof(FunctionMessage));
    new (static_cast<FunctionMessage *>(data) + i) FunctionMessage(m);
  }
};
struct ProfilePolicy {
  virtual ~ProfilePolicy();
  virtual void Enter();
  virtual void Exit();
  virtual void QueueReturn(unsigned, unsigned, const void *, const void *,
                           const void *, const void *);
  virtual void Queue(unsigned stackID, unsigned frames,
                     const BSTSmartPointer<IFuncCallQuery> &query);
};
class VirtualMachine {
  char runtime[176];
  ProfilePolicy *pProfilePolicy;
  char policies[392];
  BSSpinLock kFuncQueueLock;
  char messages[32792];
  FuncQueue kFuncMsgQueue;
  FuncArray kOverflowFuncMsgArray;
  char tasklets[24];
  unsigned uiWaitingFunctionMessages;

public:
  bool QueueReturn(Stack *apStack);
};
// src: PC_PDB_2019 0x14273dde0
bool VirtualMachine::QueueReturn(Stack *apStack) {
  if (pProfilePolicy && apStack->pFrame) {
    StackFrame *frame = apStack->pFrame;
    BSTSmartPointer<StackFunction> function(0);
    if (frame->pFunction) {
      function.ptr = frame->pFunction;
      function.ptr->IncRef();
    }
    unsigned frames = apStack->uiFrames, stackID = apStack->uiStackID;
    pProfilePolicy->QueueReturn(
        stackID, frames - 1, &frame->self, function.ptr->GetObjectTypeName(),
        function.ptr->GetStateName(), function.ptr->GetName());
  }
  MemoryContext context(18);
  bool result;
  {
    BSAutoLock<BSSpinLock> guard(kFuncQueueLock);
    bool queued = kFuncMsgQueue.Push(
        FunctionMessage(FunctionMessage::Return, apStack, nullptr));
    if (!queued) {
      kOverflowFuncMsgArray.Push(
          FunctionMessage(FunctionMessage::Return, apStack, nullptr));
      queued = true;
    }
    ++uiWaitingFunctionMessages;
    result = queued;
  }

  return result;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14273dde0
