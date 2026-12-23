// src/f4staging/f4blk_141450000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <intrin.h>
#include <memory>
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include <utility>

// @f4 0x14145e230
namespace f4m_14145e230 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction FUN_14130d210(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(FUN_14130d210(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void FUN_141374fb0(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString DAT_145adf548;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~ScriptContext() { DAT_146a8c9c0 = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemPlacedEvent;
struct ItemRepairedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemGrabbedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145e230
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
                                BSTEventSource<Workshop::ItemGrabbedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, workshop, DAT_145adf548,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, item, DAT_145adf548,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145e230

// @f4 0x14145e470
namespace f4m_14145e470 {
struct FuncBase_14145e470 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145e470 {
    ~SmallBufGuard_14145e470() {}
};

struct ScrapFunc_14145e470 {
    void* storage[3];
    FuncBase_14145e470* impl;

    ScrapFunc_14145e470() : impl(0) {}
    ScrapFunc_14145e470(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145e470() : SmallBufGuard_14145e470());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145e470*>(storage);
    }
    ~ScrapFunc_14145e470() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145e470*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf490;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145e470 {
    uint32_t prev;
    MemoryContextTracker_14145e470(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145e470() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145e470 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145e470 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145e470 {
    CallbackObj_14145e470* ptr;
    SmartPtr_14145e470() : ptr(0) {}
    ~SmartPtr_14145e470() {
        CallbackObj_14145e470* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145e470 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145e470 {
    Form_14145e470* form;
};

struct BasicEventHandler_14145e470 {
    uint8_t pad00[0x28];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145e470* handlePolicy;

    uint32_t ProcessEvent(const Event_14145e470& ev, void* source);
};

// Dispatches a Papyrus basic event when the target form is non-null.
// src: PC_PDB_2019 0x14145e470
uint32_t BasicEventHandler_14145e470::ProcessEvent(const Event_14145e470& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145e470 tracker(0x12);
    Form_14145e470* obj = ev.form;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc_14145e470 filterFunc;
        ScrapFunc_14145e470 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
        SmartPtr_14145e470 callback;
        FUN_141374fb0(vm, handle, &DAT_145adf490, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace f4m_14145e470

// @f4 0x14145e5b0
namespace f4m_14145e5b0 {
struct FuncBase_14145e5b0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145e5b0 {
    void* storage[3];
    FuncBase_14145e5b0* impl;

    ScrapFunc_14145e5b0() : impl(0) {}
    ~ScrapFunc_14145e5b0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145e5b0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145e5b0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145e5b0;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint64_t DAT_145adf498;
    extern SingleArg_14145e5b0* FUN_1412c5840(SingleArg_14145e5b0* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc_14145e5b0 FUN_14130d210(SingleArg_14145e5b0* arg);

struct MemoryContextTracker_14145e5b0 {
    uint32_t prev;
    MemoryContextTracker_14145e5b0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145e5b0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145e5b0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145e5b0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145e5b0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145e5b0* rc = reinterpret_cast<RefTarget_14145e5b0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145e5b0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145e5b0 {
    CallbackObj_14145e5b0* ptr;
    SmartPtr_14145e5b0() : ptr(0) {}
    ~SmartPtr_14145e5b0() {
        CallbackObj_14145e5b0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Form_14145e5b0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145e5b0 {
    Form_14145e5b0* form;
    void* arg;
};

struct BasicEventHandler_14145e5b0 {
    uint8_t pad00[0x20];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145e5b0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const Event_14145e5b0& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler_14145e5b0::ProcessEvent(const Event_14145e5b0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145e5b0 tracker(0x12);
    Form_14145e5b0* obj = ev.form;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc_14145e5b0 filterFunc;
        SingleArg_14145e5b0 arg;
        ScrapFunc_14145e5b0 argFunc = FUN_14130d210(FUN_1412c5840(&arg, &ev.arg, ivm));
        SmartPtr_14145e5b0 callback;
        FUN_141374fb0(vm, handle, &DAT_145adf498, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace f4m_14145e5b0

// @f4 0x14145e8a0
namespace f4m_14145e8a0 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
namespace Workshop {
struct WorkshopModeEvent {
  TESForm *pWorkshop;
  bool bStarting;
};
}

struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~ScriptContext() { DAT_146a8c9c0 = previous; }
};

class ScrapHeap;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(void *, int *);
extern ScrapHeap *FUN_141b0e470(void *);
extern void *FUN_141b13f70(ScrapHeap *, size_t, size_t);

struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142db5078;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <> class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

namespace GameScript {
class BasicEventHandler;
}
struct BoolArgument {
  BoolArgument(bool v, void *machine) : value(v), pVM(machine) {}
  BoolArgument(const BoolArgument &other) : value(other.value), pVM(other.pVM) {}
  bool value;
  void *pVM;
};
static inline FunctionMethods *tableOf(const BoolArgument &) { return &DAT_142db5078; }

template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc) : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> __forceinline void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A> BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) { reset(fn, alloc); }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn) : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
};
}  // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class BSTSmartPointer;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)> Arguments;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object> &)> Filter;
struct Callback {
  BSScript::IStackCallbackFunctor *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    BSScript::IStackCallbackFunctor *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void FUN_141374fb0(const GameVM *, VMHandle, const BSFixedString &, const Arguments &, const Filter &,
                          const Callback &);
extern BSFixedString DAT_145adf558;

struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[480];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks, public BSTEventSink<Workshop::WorkshopModeEvent> {
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  void *pVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent &arEvt,
                                            BSTEventSource<Workshop::WorkshopModeEvent> *);
};

// src: PC_PDB_2019 0x14145e8a0
BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::WorkshopModeEvent &arEvt,
                                                     BSTEventSource<Workshop::WorkshopModeEvent> *) {
  ScriptContext context;
  if (arEvt.pWorkshop) {
    VMHandle handle = rHandlePolicy.GetHandle(arEvt.pWorkshop->formType, arEvt.pWorkshop);
    {
      Filter filter;
      BoolArgument captures(arEvt.bStarting, pVM);
      Arguments args(captures);
      FUN_141374fb0(&rGameVM, handle, DAT_145adf558, args, filter, Callback());
    }
  }
  return kContinue;
}
}  // namespace GameScript
}   // namespace f4m_14145e8a0

// @f4 0x14145eb90
namespace f4m_14145eb90 {
extern __declspec(thread) int DAT_146a8c9c0;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker
{
    explicit MemoryContextTracker(int context) : savedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextTracker() { DAT_146a8c9c0 = savedContext; }

    int savedContext;
};

class BSScrapArrayAllocator;

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetFloat(float afValue)
    {
        if (varType.GetRawType() == TypeInfo::kFloat)
            value.u = *reinterpret_cast<const unsigned int*>(&afValue);
    }

    Variable& operator=(Variable& arRHS)
    {
        TypeInfo kType = arRHS.varType;
        arRHS.varType = varType;
        varType = kType;
        unsigned __int64 uiValue = arRHS.value.u;
        arRHS.value.u = value.u;
        value.u = uiValue;
        return *this;
    }

    TypeInfo varType;
    union
    {
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};
} // namespace BSScript

// src: PC_PDB_2019 (BSTArray<BSScript::Variable,BSScrapArrayAllocator>)
template <class T, class Allocator> class BSTArray
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    void* pAllocator;
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

// Packs one float argument for a script event.  src: reasoned (lambda in BGSGameScriptBasicEventHandler.cpp)
struct PackFloatArgFunctor
{
    bool FUN_14145eb90(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const float* pfValue;
};

// src: PC_PDB_2019 0x14145eb90
bool PackFloatArgFunctor::FUN_14145eb90(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    MemoryContextTracker tracker(0x12);
    arArgs.SetSize(1);
    float fValue = *pfValue;
    BSScript::Variable kArg(BSScript::TypeInfo::kFloat);
    kArg.SetFloat(fValue);
    arArgs[0] = kArg;
    return true;
}
}   // namespace f4m_14145eb90

// @f4 0x14145eea0
namespace f4m_14145eea0 {
extern __declspec(thread) int DAT_146a8c9c0;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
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
        // move assignment swaps type and value with the temporary, whose destructor (Cleanup) then releases the old value
        Variable& operator=(Variable&& arOther)
        {
            std::swap(arOther.kType, kType);
            std::swap(arOther.kValue.p, kValue.p);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);
        void Cleanup();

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

// TESForm::As<Actor>() as the image inlines it (form type 0x41 = ACHR)
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// BSScript::Internal::CreateVarFromValue<Actor> / <BGSMod::Attachment::Mod> (no decorated names in the shared symbol map)
BSScript::Variable FUN_141460840(Actor* apValue, BSScript::IVirtualMachine& arVM);
BSScript::Variable FUN_141460ca0(BGSMod::Attachment::Mod* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

inline const BSScript::Variable& GetNoneVar()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}

// stand-in for the event the handler forwards (the actor and the mod)
struct ModEvent_14145eea0
{
    TESObjectREFR* pActor;              // 00
    BGSMod::Attachment::Mod* pMod;      // 08
};

// stand-in for BGSGameScriptBasicEventHandler (only the VM it keeps)
struct Handler_14145eea0
{
    uint8_t pad00[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// closure of <lambda_a7f34831f1a4f8719fb3c49ce8627133> (captures &aEvent, this)
struct Closure_14145eea0
{
    const ModEvent_14145eea0* pEvent;
    Handler_14145eea0* pThis;
};

// src: PC_PDB_2019 0x14145eea0
// <lambda_a7f34831f1a4f8719fb3c49ce8627133>::operator()(BSScrapArray<BSScript::Variable>& arArgs)
bool FUN_14145eea0(const Closure_14145eea0* apClosure, BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs)
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);
    TESObjectREFR* pRef = apClosure->pEvent->pActor;
    if (pRef && AsActor(pRef))
    {
        BSScript::Variable kVar = FUN_141460840(static_cast<Actor*>(pRef), *apClosure->pThis->pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        arArgs[0] = GetNoneVar();
    }
    {
        BSScript::Variable kVar = FUN_141460ca0(apClosure->pEvent->pMod, *apClosure->pThis->pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    return true;
}
}   // namespace f4m_14145eea0
