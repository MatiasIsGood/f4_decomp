// src/f4staging/f4blk_141450000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <functional>

// @f4 0x14145d2a0
namespace f4m_14145d2a0 {
struct FuncBase_14145d2a0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145d2a0 {
    ~SmallBufGuard_14145d2a0() {}
};

struct ScrapFunc_14145d2a0 {
    void* storage[3];
    FuncBase_14145d2a0* impl;

    ScrapFunc_14145d2a0() : impl(0) {}
    ScrapFunc_14145d2a0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145d2a0() : SmallBufGuard_14145d2a0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145d2a0*>(storage);
    }
    ~ScrapFunc_14145d2a0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145d2a0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf4a8;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145d2a0 {
    uint32_t prev;
    MemoryContextTracker_14145d2a0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145d2a0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145d2a0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145d2a0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145d2a0 {
    CallbackObj_14145d2a0* ptr;
    SmartPtr_14145d2a0() : ptr(0) {}
    ~SmartPtr_14145d2a0() {
        CallbackObj_14145d2a0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145d2a0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145d2a0 {
    Form_14145d2a0* form;
};

struct BasicEventHandler_14145d2a0 {
    uint8_t pad00[0x70];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145d2a0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145d2a0& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145d2a0
uint32_t BasicEventHandler_14145d2a0::ProcessEvent(const Event_14145d2a0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145d2a0 tracker(0x12);
    Form_14145d2a0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145d2a0 filterFunc;
    ScrapFunc_14145d2a0 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145d2a0 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf4a8, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145d2a0

// @f4 0x14145d660
namespace f4m_14145d660 {
struct FuncBase_14145d660 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145d660 {
    void* storage[3];
    FuncBase_14145d660* impl;

    ScrapFunc_14145d660() : impl(0) {}
    ~ScrapFunc_14145d660() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145d660*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145d660 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145d660;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf510;
    extern SingleArg_14145d660* FUN_1412c5840(SingleArg_14145d660* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_14145d660 FUN_14130d210(SingleArg_14145d660* arg);

// src: reasoned name
struct MemoryContextTracker_14145d660 {
    uint32_t prev;
    MemoryContextTracker_14145d660(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145d660() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145d660 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145d660 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145d660() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145d660* rc = reinterpret_cast<RefTarget_14145d660*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145d660 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145d660 {
    CallbackObj_14145d660* ptr;
    SmartPtr_14145d660() : ptr(0) {}
    ~SmartPtr_14145d660() {
        CallbackObj_14145d660* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145d660 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145d660 {
    Form_14145d660* form;
    void* arg;
};
struct BasicEventHandler_14145d660 {
    uint8_t pad00[0x60];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145d660* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145d660
    uint32_t ProcessEvent(const Event_14145d660& ev, void* source);
};

// src: PC_PDB_2019 0x14145d660
uint32_t BasicEventHandler_14145d660::ProcessEvent(const Event_14145d660& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145d660 tracker(0x12);
    Form_14145d660* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145d660 filterFunc;
    SingleArg_14145d660 arg;
    ScrapFunc_14145d660 argFunc = FUN_14130d210(FUN_1412c5840(&arg, &ev.arg, ivm));
    SmartPtr_14145d660 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf510, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145d660

// @f4 0x14145d7c0
namespace f4m_14145d7c0 {
struct FuncBase_14145d7c0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145d7c0 {
    void* storage[3];
    FuncBase_14145d7c0* impl;

    ScrapFunc_14145d7c0() : impl(0) {}
    ~ScrapFunc_14145d7c0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145d7c0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145d7c0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145d7c0;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf518;
    extern SingleArg_14145d7c0* FUN_1412c5840(SingleArg_14145d7c0* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_14145d7c0 FUN_14130d210(SingleArg_14145d7c0* arg);

// src: reasoned name
struct MemoryContextTracker_14145d7c0 {
    uint32_t prev;
    MemoryContextTracker_14145d7c0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145d7c0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145d7c0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145d7c0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145d7c0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145d7c0* rc = reinterpret_cast<RefTarget_14145d7c0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145d7c0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145d7c0 {
    CallbackObj_14145d7c0* ptr;
    SmartPtr_14145d7c0() : ptr(0) {}
    ~SmartPtr_14145d7c0() {
        CallbackObj_14145d7c0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145d7c0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145d7c0 {
    Form_14145d7c0* form;
    void* arg;
};
struct BasicEventHandler_14145d7c0 {
    uint8_t pad00[0x58];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145d7c0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145d7c0
    uint32_t ProcessEvent(const Event_14145d7c0& ev, void* source);
};

// src: PC_PDB_2019 0x14145d7c0
uint32_t BasicEventHandler_14145d7c0::ProcessEvent(const Event_14145d7c0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145d7c0 tracker(0x12);
    Form_14145d7c0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145d7c0 filterFunc;
    SingleArg_14145d7c0 arg;
    ScrapFunc_14145d7c0 argFunc = FUN_14130d210(FUN_1412c5840(&arg, &ev.arg, ivm));
    SmartPtr_14145d7c0 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf518, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145d7c0

// @f4 0x14145d920
namespace f4m_14145d920 {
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
extern void FUN_1412e3de0(void *self);
extern BSFixedString DAT_145adf528;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~ScriptContext() { DAT_146a8c9c0 = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemPlacedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
struct ItemDestroyedEvent {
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

// src: PC_PDB_2019 0x14145d920
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
                                BSTEventSource<Workshop::ItemDestroyedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, workshop, DAT_145adf528,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, item, DAT_145adf528,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
    FUN_1412e3de0(&rHandlePolicy);
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145d920

// @f4 0x14145db70
namespace f4m_14145db70 {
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
extern BSFixedString DAT_145adf530;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~ScriptContext() { DAT_146a8c9c0 = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemPlacedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemMovedEvent {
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

// src: PC_PDB_2019 0x14145db70
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
                                BSTEventSource<Workshop::ItemMovedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, workshop, DAT_145adf530,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, item, DAT_145adf530,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145db70

// @f4 0x14145ddb0
namespace f4m_14145ddb0 {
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
extern BSFixedString DAT_145adf538;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~ScriptContext() { DAT_146a8c9c0 = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemPlacedEvent {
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

// src: PC_PDB_2019 0x14145ddb0
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
                                BSTEventSource<Workshop::ItemPlacedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, workshop, DAT_145adf538,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, item, DAT_145adf538,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145ddb0

// @f4 0x14145dff0
namespace f4m_14145dff0 {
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
extern BSFixedString DAT_145adf540;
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
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemRepairedEvent {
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

// src: PC_PDB_2019 0x14145dff0
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
                                BSTEventSource<Workshop::ItemRepairedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, workshop, DAT_145adf540,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      FUN_141374fb0(&rGameVM, item, DAT_145adf540,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145dff0
