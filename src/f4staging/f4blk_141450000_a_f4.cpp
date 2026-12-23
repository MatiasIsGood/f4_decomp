// src/f4staging/f4blk_141450000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <intrin.h>
#include <stdint.h>

// @f4 0x14145a140
namespace f4m_14145a140 {
struct TESForm {
  void *methods;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESBookReadEvent {
  TESForm *reference;
  unsigned ownerID;
  unsigned short uniqueID;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const TESForm *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
// Secondary event-sink subobject in GameScript::BasicEventHandler.
struct BookReadEventSink {
  void *eventSinks[46];
  GameVM *gameVM;
  void *fragmentSystem;
  HandlePolicy *handles;
  void *bindPolicy;
  struct VirtualMachine *vm;
};
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
struct FixedString {
  const char *data;
};
extern FixedString DAT_145adf4b0;
extern bool FUN_1426fcec0(Arguments &);

struct ScrapHeap {
  void *FUN_141b13f70(size_t, size_t);
  void FUN_141b14580(void *);
};
struct MemoryManager {
  void FUN_141b0f450(int *);
  ScrapHeap *FUN_141b0e470();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
inline ScrapHeap *currentScrapHeap() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  return DAT_1438cc980.FUN_141b0e470();
}
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        currentScrapHeap()->FUN_141b13f70(count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *ptr, size_t) { currentScrapHeap()->FUN_141b14580(ptr); }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};
template <class F> class ScrapFunction : public std::function<F> {
public:
  ScrapFunction() throw() {}
  ScrapFunction(F *fn) throw()
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         fn) {}
};
typedef ScrapFunction<bool(Arguments &)> ArgumentBuilder;
typedef ScrapFunction<bool(const ScriptObjectPtr &)> EventFilter;
struct StackCallback {
  virtual ~StackCallback();
  volatile long references;
};
struct CallbackPtr {
  StackCallback *ptr;
  CallbackPtr() : ptr(0) {}
  ~CallbackPtr() throw() {
    StackCallback *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void FUN_141374fb0(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern void FUN_141375060(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern uint64_t FUN_1412e3760(unsigned short, unsigned);
struct VirtualMachineMethods {
  void (*precedingMethods[43])();
  void (*sendEvent)(VirtualMachine *, uint64_t, const FixedString &,
                    const ArgumentBuilder &, const EventFilter &,
                    const CallbackPtr &);
};
struct VirtualMachine {
  VirtualMachineMethods *methods;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { Continue, Stop };

// src: RTTI GameScript::BasicEventHandler, event string "OnRead".
BSEventNotifyControl FUN_14145a140(BookReadEventSink *sink,
                                   const TESBookReadEvent &event,
                                   BSTEventSource<TESBookReadEvent> *) {
  MemoryContext context(18);
  bool hasInstance = event.uniqueID != 0;
  if (hasInstance) {
    uint64_t instanceHandle = FUN_1412e3760(event.uniqueID, event.ownerID);
    EventFilter filter;
    ArgumentBuilder arguments(FUN_1426fcec0);
    sink->vm->methods->sendEvent(sink->vm, instanceHandle, DAT_145adf4b0,
                                 arguments, filter, CallbackPtr());
  }
  if (event.reference) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, event.reference->formType, event.reference);
    if (hasInstance) {
      EventFilter filter;
      ArgumentBuilder arguments(FUN_1426fcec0);
      FUN_141375060(sink->gameVM, handle, DAT_145adf4b0, arguments, filter,
                    CallbackPtr());
    } else {
      EventFilter filter;
      ArgumentBuilder arguments(FUN_1426fcec0);
      FUN_141374fb0(sink->gameVM, handle, DAT_145adf4b0, arguments, filter,
                    CallbackPtr());
    }
  }
  context.restore();
  return Continue;
}
}   // namespace f4m_14145a140

// @f4 0x14145a3e0
namespace f4m_14145a3e0 {
struct FuncBase_14145a3e0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145a3e0 {
    ~SmallBufGuard_14145a3e0() {}
};

struct ScrapFunc_14145a3e0 {
    void* storage[3];
    FuncBase_14145a3e0* impl;

    ScrapFunc_14145a3e0() : impl(0) {}
    ScrapFunc_14145a3e0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145a3e0() : SmallBufGuard_14145a3e0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145a3e0*>(storage);
    }
    ~ScrapFunc_14145a3e0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145a3e0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf320;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern void* DAT_145adf318;
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
    extern void FUN_1412e3de0(void* policy);
}

struct MemoryContextTracker_14145a3e0 {
    uint32_t prev;
    MemoryContextTracker_14145a3e0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145a3e0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145a3e0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145a3e0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145a3e0 {
    CallbackObj_14145a3e0* ptr;
    SmartPtr_14145a3e0() : ptr(0) {}
    ~SmartPtr_14145a3e0() {
        CallbackObj_14145a3e0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145a3e0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145a3e0 {
    Form_14145a3e0* form;
    uint8_t flag;
};

struct BasicEventHandler_14145a3e0 {
    uint8_t pad00[0x168];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145a3e0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145a3e0& ev, void* source);
};

// Dispatches a cell attach or detach Papyrus event and updates policy on detach.
// src: PC_PDB_2019 0x14145a3e0
uint32_t BasicEventHandler_14145a3e0::ProcessEvent(const Event_14145a3e0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145a3e0 tracker(0x12);
    Form_14145a3e0* obj = ev.form;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        {
            const void* evName = ev.flag ? &DAT_145adf318 : &DAT_145adf320;
            ScrapFunc_14145a3e0 filterFunc;
            ScrapFunc_14145a3e0 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
            SmartPtr_14145a3e0 callback;
            FUN_141374fb0(vm, handle, evName, &argFunc, &filterFunc, &callback);
        }
        if (!ev.flag) {
            FUN_1412e3de0(handlePolicy);
        }
    }
    return 0;
}
}   // namespace f4m_14145a3e0

// @f4 0x14145a910
namespace f4m_14145a910 {
struct FuncBase_14145a910 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145a910 {
    ~SmallBufGuard_14145a910() {}
};

struct ScrapFunc_14145a910 {
    void* storage[3];
    FuncBase_14145a910* impl;

    ScrapFunc_14145a910() : impl(0) {}
    ScrapFunc_14145a910(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145a910() : SmallBufGuard_14145a910());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145a910*>(storage);
    }
    ~ScrapFunc_14145a910() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145a910*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf348;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145a910 {
    uint32_t prev;
    MemoryContextTracker_14145a910(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145a910() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145a910 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145a910 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145a910 {
    CallbackObj_14145a910* ptr;
    SmartPtr_14145a910() : ptr(0) {}
    ~SmartPtr_14145a910() {
        CallbackObj_14145a910* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145a910 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145a910 {
    Form_14145a910* form;
};

struct BasicEventHandler_14145a910 {
    uint8_t pad00[0x148];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145a910* handlePolicy;

    uint32_t ProcessEvent(const Event_14145a910& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145a910
uint32_t BasicEventHandler_14145a910::ProcessEvent(const Event_14145a910& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145a910 tracker(0x12);
    Form_14145a910* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145a910 filterFunc;
    ScrapFunc_14145a910 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145a910 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf348, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145a910

// @f4 0x14145aa40
namespace f4m_14145aa40 {
struct FuncBase_14145aa40 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145aa40 {
    ~SmallBufGuard_14145aa40() {}
};

struct ScrapFunc_14145aa40 {
    void* storage[3];
    FuncBase_14145aa40* impl;

    ScrapFunc_14145aa40() : impl(0) {}
    ScrapFunc_14145aa40(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145aa40() : SmallBufGuard_14145aa40());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145aa40*>(storage);
    }
    ~ScrapFunc_14145aa40() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145aa40*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf350;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145aa40 {
    uint32_t prev;
    MemoryContextTracker_14145aa40(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145aa40() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145aa40 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145aa40 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145aa40 {
    CallbackObj_14145aa40* ptr;
    SmartPtr_14145aa40() : ptr(0) {}
    ~SmartPtr_14145aa40() {
        CallbackObj_14145aa40* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145aa40 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145aa40 {
    Form_14145aa40* form;
};

struct BasicEventHandler_14145aa40 {
    uint8_t pad00[0x140];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145aa40* handlePolicy;

    uint32_t ProcessEvent(const Event_14145aa40& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145aa40
uint32_t BasicEventHandler_14145aa40::ProcessEvent(const Event_14145aa40& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145aa40 tracker(0x12);
    Form_14145aa40* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145aa40 filterFunc;
    ScrapFunc_14145aa40 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145aa40 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf350, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145aa40
