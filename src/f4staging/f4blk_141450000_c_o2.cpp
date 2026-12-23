// src/f4staging/f4blk_141450000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <functional>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14145c2f0
namespace f4m_14145c2f0 {
class BSFixedString;
class ArgumentArray;
class EventSource;

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern const void* DAT_142ca2408[];
extern BSFixedString DAT_145adf3e8;
extern BSFixedString DAT_145adf520;

typedef bool (*ArgumentFiller)(ArgumentArray& arguments);
bool FUN_1426fcec0(ArgumentArray& arguments);
uint64_t FUN_1412e3720(uint32_t formId);

// Base of an in-place stored callable (std::function implementation object).
struct FunctionImpl
{
    virtual void* Copy(void* where) const = 0;
    virtual void* Move(void* where) = 0;
    virtual bool Call(ArgumentArray& arguments) = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool deallocate) = 0;
};

struct ScrapAllocator
{
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}
};

struct FillerImpl
{
    const void* const* vtable;
    ArgumentFiller filler;
    ScrapAllocator allocator;

    FillerImpl(ArgumentFiller f, const ScrapAllocator& a = ScrapAllocator()) :
        vtable(DAT_142ca2408), filler(f), allocator(a)
    {
    }
};

struct ArgumentFunction
{
    void* space[3];
    FunctionImpl* impl;

    void Destroy()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl*>(this));
            impl = 0;
        }
    }
};

struct StackCallback
{
    virtual ~StackCallback();
    long refCount;
};

struct CallbackPointer
{
    StackCallback* object;

    void Release()
    {
        StackCallback* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

struct ScriptDispatcher
{
    void FUN_141374fb0(uint64_t handle, const BSFixedString& name, const ArgumentFunction& arguments,
        const ArgumentFunction& filter, CallbackPointer& result);
};

struct Updater
{
    void FUN_1412e3de0();
};

struct SavedContext
{
    uint32_t value;
};

struct ChangeEvent
{
    uint32_t formId;
    bool started;
};

struct EventHandler
{
    uint8_t pad00[0xb8];
    ScriptDispatcher* dispatcher;
    void* unkc0;
    Updater* updater;

    int FUN_14145c2f0(const ChangeEvent& event, EventSource* source);
};

// Sends one of two script events for the form under the script memory context; the second one also
// triggers an update.
int EventHandler::FUN_14145c2f0(const ChangeEvent& event, EventSource* source)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x12;
    uint64_t handle = FUN_1412e3720(event.formId);
    if (event.started) {
        ArgumentFunction arguments;
        ::new (static_cast<void*>(&arguments)) FillerImpl(FUN_1426fcec0);
        arguments.impl = reinterpret_cast<FunctionImpl*>(&arguments);
        ArgumentFunction filter;
        filter.impl = 0;
        CallbackPointer result;
        result.object = 0;
        dispatcher->FUN_141374fb0(handle, DAT_145adf3e8, arguments, filter, result);
        result.Release();
        arguments.Destroy();
        filter.Destroy();
    } else {
        {
            ArgumentFunction arguments;
            ::new (static_cast<void*>(&arguments)) FillerImpl(FUN_1426fcec0);
            arguments.impl = reinterpret_cast<FunctionImpl*>(&arguments);
            ArgumentFunction filter;
            filter.impl = 0;
            CallbackPointer result;
            result.object = 0;
            dispatcher->FUN_141374fb0(handle, DAT_145adf520, arguments, filter, result);
            result.Release();
            arguments.Destroy();
            filter.Destroy();
        }
        updater->FUN_1412e3de0();
    }
    DAT_146a8c9c0 = saved.value;
    return 0;
}
}   // namespace f4m_14145c2f0

// @f4 0x14145c4c0
namespace f4m_14145c4c0 {
struct TESForm {
  void *methods;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESObjectREFRTranslationEvent {
  TESForm *reference;
  enum State { Failed, Complete, AlmostComplete } state;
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
struct TranslationEventSink {
  void *eventSinks[22];
  GameVM *gameVM;
  void *fragmentSystem;
  HandlePolicy *handles;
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
extern FixedString DAT_145adf4f8, DAT_145adf4f0, DAT_145adf4e8;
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

// src: RTTI GameScript::BasicEventHandler, OnTranslationFailed and
// OnTranslationComplete
BSEventNotifyControl
FUN_14145c4c0(TranslationEventSink *sink,
              const TESObjectREFRTranslationEvent &event,
              BSTEventSource<TESObjectREFRTranslationEvent> *) {
  MemoryContext context(18);
  const uint64_t handle = sink->handles->methods->getHandle(
      sink->handles, event.reference->formType, event.reference);
  switch (event.state) {
  case TESObjectREFRTranslationEvent::Failed: {
    EventFilter filter;
    FUN_141374fb0(sink->gameVM, handle, DAT_145adf4f8, FUN_1426fcec0, filter,
                  CallbackPtr());
    break;
  }
  case TESObjectREFRTranslationEvent::Complete: {
    EventFilter filter;
    FUN_141374fb0(sink->gameVM, handle, DAT_145adf4f0, FUN_1426fcec0, filter,
                  CallbackPtr());
    break;
  }
  case TESObjectREFRTranslationEvent::AlmostComplete: {
    EventFilter filter;
    FUN_141374fb0(sink->gameVM, handle, DAT_145adf4e8, FUN_1426fcec0, filter,
                  CallbackPtr());
    break;
  }
  }
  context.restore();
  return Continue;
}
}   // namespace f4m_14145c4c0

// @f4 0x14145cb30
namespace f4m_14145cb30 {
struct TESForm {
  void *methods;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const void *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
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
extern FixedString DAT_145adf4a0, DAT_145adf4c0;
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

struct TESQuestInitEvent {
  unsigned questID;
};
struct TESQuest;
extern TESForm *FUN_140152c90(unsigned);
struct QuestAlias;
template <class T> struct AliasIterator {
  T *current;
  AliasIterator(T *value) : current(value) {}

  AliasIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const AliasIterator &other) const {
    return current != other.current;
  }
  T &operator*() const { return *current; }
};
template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef AliasIterator<T> iterator;
  T *entries() const { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
};

struct TESQuest : TESForm {
  char questData[0x50];
  AliasArray<QuestAlias *> pAliasesA;
  char journalData[0x6d];
  unsigned char initFlags;
  char storyData[0x1d2];
  void *pStartEventData;
};
struct VirtualMachine;
struct VirtualMethods {
  void (*other[33])();
  void (*reset)(VirtualMachine *, uint64_t);
};
struct VirtualMachine {
  VirtualMethods *methods;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(E const &, BSTEventSource<E> *) = 0;
};
struct EarlierQuestSinks {
  virtual ~EarlierQuestSinks();
  char sinks[352];
};
namespace GameScript {
class BasicEventHandler : public EarlierQuestSinks,
                          public BSTEventSink<TESQuestInitEvent> {
public:
  void *otherSinks[17];
  GameVM *rGameVM;
  void *rFragmentSystem;
  HandlePolicy *rHandlePolicy;
  void *rObjectBindPolicy;
  VirtualMachine *pVM;
  virtual BSEventNotifyControl
  ProcessEvent(TESQuestInitEvent const &, BSTEventSource<TESQuestInitEvent> *);
};
} // namespace GameScript
struct AliasCallback {
  GameScript::BasicEventHandler *handler;
  bool &reset;
};
extern int FUN_14145fce0(const AliasCallback *, QuestAlias *);
extern void FUN_141359590(uint64_t, void *, VirtualMachine *);
// src: PC_PDB_2019 0x14145cb30
BSEventNotifyControl GameScript::BasicEventHandler::ProcessEvent(
    TESQuestInitEvent const &arEvt, BSTEventSource<TESQuestInitEvent> *) {
  MemoryContext context(18);
  TESForm *form = FUN_140152c90(arEvt.questID);
  if (form && form->formType == 80) {
    TESQuest *quest = static_cast<TESQuest *>(form);
    uint64_t handle =
        rHandlePolicy->methods->getHandle(rHandlePolicy, 80, quest);
    bool breset = !(quest->initFlags & 1);
    if (breset) {
      pVM->methods->reset(pVM, handle);
      for (auto iter = quest->pAliasesA.begin(), last = quest->pAliasesA.end();
           iter != last; ++iter) {
        uint64_t alias =
            rHandlePolicy->methods->getHandle(rHandlePolicy, 160, *iter);
        pVM->methods->reset(pVM, alias);
      }
    }
    {
      EventFilter filter;
      ArgumentBuilder builder(FUN_1426fcec0);
      FUN_141374fb0(rGameVM, handle, DAT_145adf4a0, builder, filter,
                    CallbackPtr());
    }
    if (breset) {
      EventFilter filter;
      ArgumentBuilder builder(FUN_1426fcec0);
      FUN_141374fb0(rGameVM, handle, DAT_145adf4c0, builder, filter,
                    CallbackPtr());
    }
    AliasCallback callback = {this, breset};
    for (auto iter = quest->pAliasesA.begin(), last = quest->pAliasesA.end();
         iter != last; ++iter)
      if (FUN_14145fce0(&callback, *iter) != 1)
        break;
    if (quest->pStartEventData)
      FUN_141359590(handle, quest->pStartEventData, pVM);
  }
  context.restore();
  return Continue;
}
}   // namespace f4m_14145cb30
