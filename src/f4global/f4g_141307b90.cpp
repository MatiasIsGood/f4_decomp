#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <functional>
#include <memory>
#include <new>
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
struct TESPackageEvent {
  TESObjectREFR *actor;
  unsigned uiPackageFormID;
  unsigned eType;
};
struct TerminalMenuItemRunEvent;
extern BSFixedString DAT_145adcc50, DAT_145adcc20, DAT_145adcc18;
extern BSFixedString &FUN_141b41ed0(BSFixedString *, const BSFixedString &);
extern TESForm *FUN_140152c90(unsigned);
template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };
class TESQuest;
extern unsigned short DAT_142cbbbc0;

extern __declspec(thread) unsigned DAT_146a8c9c0;
enum MEM_CONTEXT { kScript = 18 };
class AutoMemContext {
  MEM_CONTEXT iOldMemContext;

public:
  AutoMemContext(MEM_CONTEXT ctx, bool, const char *, int)
      : iOldMemContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0)) {
    DAT_146a8c9c0 = ctx;
  }
  ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }
};
class ScrapHeap;
extern void *FUN_141b13f70(ScrapHeap *, size_t, size_t);
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142d8f1d8;
class GameVM;
namespace GameScript {
class FragmentEventHandler;
}
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> EventArray;
struct Captures {

  TESForm *const *package;
  GameScript::FragmentEventHandler *handler;
};
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    return static_cast<T *>(FUN_141b13f70(
        MemoryManager::Instance().GetThreadScrapHeap(), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};
static inline FunctionMethods *tableOf(const Captures &) {
  return &DAT_142d8f1d8;
}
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
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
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
  template <class Fn, class A>
  BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) {
    reset(fn, alloc);
  }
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
  BSTThreadScrapFunction(const Fn &fn)
      : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
typedef BSTThreadScrapFunction<bool(EventArray &)> EventFunction;
typedef BSTThreadScrapFunction<void(BSFixedString &)> SetterFunction;
struct Callback {
  struct EventCallback {
    virtual ~EventCallback();
    long refs;
  } *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    EventCallback *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void FUN_1413752b0(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const EventFunction &,
                          const BSFixedString &, const EventFunction &,
                          const TESQuest *, unsigned short, const Callback &,
                          const SetterFunction &);
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct TESPerkEntryRunEvent;
struct TESPackageEvent;
struct TESSceneActionEvent;
struct TESQuestStageEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
namespace GameScript {
struct HandlePolicy {
        virtual ~HandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int & aruiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, void const * apObject) const;
};
struct SingleActorArgument {
  TESObjectREFR *actor;
  void *vm;
  ~SingleActorArgument() { if (actor) actor->ReleaseHandleRef(); }
};
extern SingleActorArgument *FUN_1412c5950(SingleActorArgument *, TESObjectREFR *const &, void *);
extern EventFunction FUN_14130d100(SingleActorArgument &&);
extern void FUN_141374fb0(GameVM *, unsigned __int64, const BSFixedString &, const EventFunction &, const EventFunction &, const Callback &);
class FragmentSystem {
public:
  bool GetPackageBeginFragment(unsigned, BSFixedString &, BSFixedString &) const;
  bool GetPackageEndFragment(unsigned, BSFixedString &, BSFixedString &) const;
  bool GetPackageChangeFragment(unsigned, BSFixedString &, BSFixedString &) const;
};
class FragmentEventHandler : public BSTEventSink<TerminalMenuItemRunEvent>,
                             public BSTEventSink<TESPackageEvent>,
                             public BSTEventSink<TESPerkEntryRunEvent>,
                             public BSTEventSink<TESQuestStageEvent>,
                             public BSTEventSink<TESSceneActionEvent>,
                             public BSTEventSink<TESSceneEvent>,
                             public BSTEventSink<TESScenePhaseEvent>,
                             public BSTEventSink<TESTopicInfoEvent> {
  char singleton;
  GameVM &rGameVM;
  FragmentSystem &rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *spVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const TESPackageEvent &, BSTEventSource<TESPackageEvent> *);
};
// src: PC_PDB_2019 0x141307b90
BSEventNotifyControl FragmentEventHandler::ProcessEvent(
    const TESPackageEvent &aEvt, BSTEventSource<TESPackageEvent> *) {
  AutoMemContext context(kScript, true, 0, 0);
  BSFixedString objName, funcName, eventName;
  FUN_141b41ca0(&objName);
  FUN_141b41ca0(&funcName);
  FUN_141b41ca0(&eventName);
  if (aEvt.eType == 0) {
    FUN_141b41ed0(&eventName, DAT_145adcc50);
    rFragmentSystem.GetPackageBeginFragment(aEvt.uiPackageFormID, objName, funcName);
  } else if (aEvt.eType == 1) {
    FUN_141b41ed0(&eventName, DAT_145adcc20);
    rFragmentSystem.GetPackageEndFragment(aEvt.uiPackageFormID, objName, funcName);
  } else {
    FUN_141b41ed0(&eventName, DAT_145adcc18);
    rFragmentSystem.GetPackageChangeFragment(aEvt.uiPackageFormID, objName, funcName);
  }
  TESForm *form = FUN_140152c90(aEvt.uiPackageFormID);
  TESForm *ppackage = form && form->cFormType == 0x52 ? form : 0;
  {
    SetterFunction setter;
    SingleActorArgument eventActor;
    EventFunction eventArgs = FUN_14130d100(static_cast<SingleActorArgument &&>(
        *FUN_1412c5950(&eventActor, aEvt.actor, spVM)));
    SingleActorArgument fragmentActor;
    EventFunction args = FUN_14130d100(static_cast<SingleActorArgument &&>(
        *FUN_1412c5950(&fragmentActor, aEvt.actor, spVM)));
    FUN_1413752b0(&rGameVM, aEvt.uiPackageFormID, objName, funcName, args,
                  eventName, eventArgs, 0, DAT_142cbbbc0, Callback(), setter);
  }
  unsigned __int64 handle = rHandlePolicy.GetHandleForObject(aEvt.actor->cFormType, aEvt.actor);
  {
    EventFunction filter;
    Captures capture = {&ppackage, this};
    EventFunction args(capture);
    FUN_141374fb0(&rGameVM, handle, eventName, args, filter, Callback());
  }
  FUN_141b41e60(&eventName);
  FUN_141b41e60(&funcName);
  FUN_141b41e60(&objName);
  return kContinue;
}
}
