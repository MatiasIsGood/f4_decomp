// src/f4staging/f4blk_141300000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <memory>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1413081b0
namespace f4m_1413081b0 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
};
struct TESQuestStageEvent {
  void *spCallback;
  unsigned uiFormID;
  unsigned short usStageID;
  unsigned char ucItemID;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };
class TESQuest;
extern unsigned short DAT_142cbbbc0;
extern BSFixedString DAT_145adcc48;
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
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142ca2408, DAT_142d8f298;
class GameVM;
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> EventArray;
namespace BSScript {
bool ZeroFunctionArguments(EventArray &);
}
typedef bool (*ArgumentFiller)(EventArray &);
namespace GameScript {
class FragmentEventHandler;
}
struct QuestStageArguments {
  const TESQuestStageEvent *evt;
  GameScript::FragmentEventHandler *handler;
  bool operator()(EventArray &) const;
};
static inline FunctionMethods *tableOf(const ArgumentFiller &) {
  return &DAT_142ca2408;
}
static inline FunctionMethods *tableOf(const QuestStageArguments &) {
  return &DAT_142d8f298;
}
class ScrapHeap;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern ScrapHeap *FUN_141b0e470(void *);
extern void *FUN_141b13f70(ScrapHeap *, size_t, size_t);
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
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(
        FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), n * sizeof(T), 8));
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
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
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
extern void FUN_1413752b0(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const EventFunction &,
                          const BSFixedString &, const EventFunction &,
                          const TESQuest *, unsigned short, void *const &,
                          const SetterFunction &);
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESSceneActionEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
namespace GameScript {
class HandlePolicy;
class FragmentSystem {
public:
  bool GetQuestFragment(unsigned auiQuestFormID, unsigned auiStageID,
                        unsigned auiItemID, BSFixedString &arsObjectName,
                        BSFixedString &arsFunctionName) const;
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
  virtual BSEventNotifyControl ProcessEvent(const TESQuestStageEvent &,
                                            BSTEventSource<TESQuestStageEvent> *);
};
// src: PC_PDB_2019 0x1413081b0
BSEventNotifyControl
FragmentEventHandler::ProcessEvent(const TESQuestStageEvent &aEvt,
                                   BSTEventSource<TESQuestStageEvent> *) {
  AutoMemContext current(kScript, true, 0, 0);
  BSFixedString objName, funcName;
  rFragmentSystem.GetQuestFragment(aEvt.uiFormID, aEvt.usStageID, aEvt.ucItemID,
                                   objName, funcName);
  ArgumentFiller zero = BSScript::ZeroFunctionArguments;
  QuestStageArguments arguments = {&aEvt, this};
  FUN_1413752b0(&rGameVM, aEvt.uiFormID, objName, funcName,
                EventFunction(zero), DAT_145adcc48, EventFunction(arguments),
                0, DAT_142cbbbc0, aEvt.spCallback, SetterFunction());
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_1413081b0

// @f4 0x1413083a0
namespace f4m_1413083a0 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  ~BSFixedString();
};
struct TESSceneActionEvent {
  unsigned uiSceneFormID, uiActionID, uiQuestFormID, uiRefAliasID;
  unsigned short usQuestStageID;
  void *pCallback;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };
class TESQuest;
class TESForm {
  char identity[26];

public:
  unsigned char formType;
  static TESForm *GetFormByNumericID(unsigned);
};
class BGSScene : public TESForm {
  char sceneData[141];

public:
  TESQuest *pParentQuest;
};
extern unsigned short DAT_142cbbbc0;
extern BSFixedString DAT_145adcc08;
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
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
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
extern FunctionMethods DAT_142d8f358, DAT_142d8f318, DAT_142d8f2d8;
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

  const TESSceneActionEvent *evt;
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
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(
        FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), n * sizeof(T), 8));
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
struct EventArguments;
struct QuestSetter;
static inline FunctionMethods *tableOf(const EventArguments &) {
  return &DAT_142d8f318;
}
static inline FunctionMethods *tableOf(const Captures &) {
  return &DAT_142d8f2d8;
}
static inline FunctionMethods *tableOf(const QuestSetter &) {
  return &DAT_142d8f358;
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
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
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
struct EventArguments {
  const Captures *info, *fragment;
  EventArguments(const Captures &i, const Captures &f)
      : info(&i), fragment(&f) {}
};
struct QuestSetter {
  const TESSceneActionEvent *evt;
  void operator()(BSFixedString &) const;
};
extern void FUN_1413752b0(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const EventFunction &,
                          const BSFixedString &, const EventFunction &,
                          const TESQuest *, unsigned short, void *const &,
                          const SetterFunction &);
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
namespace GameScript {
class FragmentSystem {
public:
  bool GetSceneActionFragment(unsigned, unsigned, BSFixedString &,
                              BSFixedString &) const;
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

public:
  virtual BSEventNotifyControl
  ProcessEvent(const TESSceneActionEvent &,
               BSTEventSource<TESSceneActionEvent> *);
};
// src: PC_PDB_2019 0x1413083a0
BSEventNotifyControl
FragmentEventHandler::ProcessEvent(const TESSceneActionEvent &aEvt,
                                   BSTEventSource<TESSceneActionEvent> *) {
  AutoMemContext current(kScript, true, 0, 0);
  TESQuest *quest = 0;
  if (aEvt.usQuestStageID != DAT_142cbbbc0) {
    TESForm *form = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
    if (form && form->formType == 126)
      quest = static_cast<BGSScene *>(form)->pParentQuest;
  }
  BSFixedString objName, funcName;
  rFragmentSystem.GetSceneActionFragment(aEvt.uiSceneFormID, aEvt.uiActionID,
                                         objName, funcName);
  Captures fragmentArgs = {&aEvt, this}, infoArgs = {&aEvt, this};
  QuestSetter setter = {&aEvt};
  FUN_1413752b0(&rGameVM, aEvt.uiSceneFormID, objName, funcName,
                EventFunction(fragmentArgs), DAT_145adcc08,
                EventFunction(EventArguments(infoArgs, fragmentArgs)), quest,
                aEvt.usQuestStageID, aEvt.pCallback, SetterFunction(setter));
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_1413083a0

// @f4 0x141308610
namespace f4m_141308610 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
};
struct TESSceneEvent {
  unsigned uiSceneFormID;
  unsigned eType;
  unsigned short usQuestStageID;
  void *spCallback;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };
class TESQuest;
class TESForm {
  char identity[26];

public:
  unsigned char formType;
  static TESForm *GetFormByNumericID(unsigned);
};
class BGSScene : public TESForm {
  char sceneData[141];

public:
  TESQuest *pParentQuest;
};
extern unsigned short DAT_142cbbbc0;
extern BSFixedString DAT_145adcc10, DAT_145adcc20;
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
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142ca2408, DAT_142d8f398;
class GameVM;
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> EventArray;
namespace BSScript {
bool ZeroFunctionArguments(EventArray &);
}
typedef bool (*ArgumentFiller)(EventArray &);
struct QuestSetter {
  const TESSceneEvent *evt;
  void operator()(BSFixedString &) const;
};
static inline FunctionMethods *tableOf(const ArgumentFiller &) {
  return &DAT_142ca2408;
}
static inline FunctionMethods *tableOf(const QuestSetter &) {
  return &DAT_142d8f398;
}
class ScrapHeap;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern ScrapHeap *FUN_141b0e470(void *);
extern void *FUN_141b13f70(ScrapHeap *, size_t, size_t);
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
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(
        FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), n * sizeof(T), 8));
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
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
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
extern void FUN_1413752b0(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const EventFunction &,
                          const BSFixedString &, const EventFunction &,
                          const TESQuest *, unsigned short, void *const &,
                          const SetterFunction &);
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneActionEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
namespace GameScript {
class HandlePolicy;
class FragmentSystem {
public:
  bool GetSceneBeginFragment(unsigned, BSFixedString &, BSFixedString &) const;
  bool GetSceneEndFragment(unsigned, BSFixedString &, BSFixedString &) const;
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
  virtual BSEventNotifyControl ProcessEvent(const TESSceneEvent &,
                                            BSTEventSource<TESSceneEvent> *);
};
// src: PC_PDB_2019 0x141308610
BSEventNotifyControl
FragmentEventHandler::ProcessEvent(const TESSceneEvent &aEvt,
                                   BSTEventSource<TESSceneEvent> *) {
  AutoMemContext current(kScript, true, 0, 0);
  TESQuest *quest = 0;
  if (aEvt.usQuestStageID != DAT_142cbbbc0) {
    TESForm *form = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
    if (form && form->formType == 126)
      quest = static_cast<BGSScene *>(form)->pParentQuest;
  }
  BSFixedString objName, funcName, eventName;
  if (aEvt.eType == 0) {
    eventName = DAT_145adcc10;
    rFragmentSystem.GetSceneBeginFragment(aEvt.uiSceneFormID, objName,
                                          funcName);
  } else {
    eventName = DAT_145adcc20;
    rFragmentSystem.GetSceneEndFragment(aEvt.uiSceneFormID, objName, funcName);
  }
  ArgumentFiller zero = BSScript::ZeroFunctionArguments;
  QuestSetter setter = {&aEvt};
  FUN_1413752b0(&rGameVM, aEvt.uiSceneFormID, objName, funcName,
                EventFunction(zero), eventName, EventFunction(zero), quest,
                aEvt.usQuestStageID, aEvt.spCallback, SetterFunction(setter));
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_141308610

// @f4 0x141308820
namespace f4m_141308820 {
class MemoryManager;
class ScrapHeap {
public:
  void Deallocate(void *);
};
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *buffer, uint32_t *initFence);
extern ScrapHeap *FUN_141b0e470(MemoryManager *manager);
extern void *FUN_141b13f70(ScrapHeap *heap, uint64_t size, uint64_t alignment);
class MemoryManager {
public:
  static MemoryManager &Instance() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
  }
  ScrapHeap *GetThreadScrapHeap() { return FUN_141b0e470(this); }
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
  T *allocate(size_t count) {
    return static_cast<T *>(
        FUN_141b13f70(MemoryManager::Instance().GetThreadScrapHeap(),
                      count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *p, size_t) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(p);
  }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};

template <class T> class BSScrapArray;
namespace BSScript {
class Variable;
}
class VirtualMachine;

namespace GameScript {
template <class T> class SingleSimpleArgument {
public:
  SingleSimpleArgument(T v, VirtualMachine *machine) : value(v), vm(machine) {}
  SingleSimpleArgument(const SingleSimpleArgument &other)
      : value(other.value), vm(other.vm) {}
  bool operator()(BSScrapArray<BSScript::Variable> &arguments) const;
  T value;
  VirtualMachine *vm;
};
} // namespace GameScript

typedef std::function<bool(BSScrapArray<BSScript::Variable> &)>
    ArgumentFunction;

class BSFixedString {
public:
  const char *data;
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
};
struct TESForm {
  char state[26];
  unsigned char formType;
};
class TESQuest;
struct BGSScene : TESForm {
  char sceneState[141];
  TESQuest *parentQuest;
};
extern TESForm *FUN_140152c90(unsigned);
struct TESScenePhaseEvent {
  unsigned sceneID, phaseIndex, type;
  unsigned short stage;
  void *callback;
};
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
struct EventSinks {
  virtual ~EventSinks();
  char otherSinks[40];
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const unsigned short DAT_142cbbbc0;
extern const BSFixedString DAT_145adcc38, DAT_145adcc40;
namespace BSScript {
bool ZeroFunctionArguments(BSScrapArray<Variable> &);
}
struct SceneNameFunction {
  struct Methods {
    void *beforeDelete[4];
    void (*Delete)(void *, bool);
  };
  struct Storage {
    Methods *ops;
    const TESScenePhaseEvent *event;
    void *reserved;
  } local;
  Storage *impl;
  SceneNameFunction(const TESScenePhaseEvent &);
  ~SceneNameFunction() {
    if (impl) {
      impl->ops->Delete(impl, impl != &local);
      impl = 0;
    }
  }
};
extern SceneNameFunction::Methods DAT_142d8f418;
inline SceneNameFunction::SceneNameFunction(const TESScenePhaseEvent &e) {
  local.ops = &DAT_142d8f418;
  local.event = &e;
  impl = &local;
}

class GameVM;
extern void FUN_1413752b0(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const ArgumentFunction &,
                          const BSFixedString &, const ArgumentFunction &,
                          const TESQuest *, unsigned short, void *const &,
                          const SceneNameFunction &);
namespace GameScript {
class FragmentSystem;
extern bool FUN_1412d6ab0(FragmentSystem *, unsigned, unsigned, BSFixedString &,
                          BSFixedString &);
extern bool FUN_1412d6d40(FragmentSystem *, unsigned, unsigned, BSFixedString &,
                          BSFixedString &);
class FragmentEventHandler : public EventSinks,
                             public BSTEventSink<TESScenePhaseEvent> {
  char otherState[16];
  GameVM &rGameVM;
  FragmentSystem &rFragmentSystem;
  void *rHandlePolicy;
  VirtualMachine *spVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const TESScenePhaseEvent &,
               BSTEventSource<TESScenePhaseEvent> *);
};
// src: PC_PDB_2019 0x141308820
BSEventNotifyControl
FragmentEventHandler::ProcessEvent(const TESScenePhaseEvent &aEvt,
                                   BSTEventSource<TESScenePhaseEvent> *) {
  struct ScopedMemoryContext {
    unsigned saved;
    ScopedMemoryContext() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x12; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
  } context;
  {
    TESQuest *quest = 0;
    if (aEvt.stage != DAT_142cbbbc0) {
      TESForm *form = FUN_140152c90(aEvt.sceneID);
      if (form && form->formType == 126)
        quest = static_cast<BGSScene *>(form)->parentQuest;
    }
    BSFixedString objName, funcName, eventName;
    if (aEvt.type == 0) {
      eventName = DAT_145adcc38;
      FUN_1412d6ab0(&rFragmentSystem, aEvt.sceneID, aEvt.phaseIndex, objName,
                    funcName);
    } else {
      eventName = DAT_145adcc40;
      FUN_1412d6d40(&rFragmentSystem, aEvt.sceneID, aEvt.phaseIndex, objName,
                    funcName);
    }
    typedef BSTThreadScrapSTLAllocator<void> Allocator;

    FUN_1413752b0(&rGameVM, aEvt.sceneID, objName, funcName,
                  ArgumentFunction(std::allocator_arg, Allocator(),
                                   &BSScript::ZeroFunctionArguments),
                  eventName,
                  ArgumentFunction(std::allocator_arg, Allocator(),
                                   SingleSimpleArgument<unsigned>(
                                       aEvt.phaseIndex + 1, spVM)),
                  quest, aEvt.stage, aEvt.callback, SceneNameFunction(aEvt));
  }
  return Continue;
}
} // namespace GameScript
}   // namespace f4m_141308820
