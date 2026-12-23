// src/f4staging/f4blk_141450000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include <functional>
#include <stdint.h>

// @f4 0x14145a540
namespace f4m_14145a540 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct ScopedAllocatorContext {
    ScopedAllocatorContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedAllocatorContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct NotifiedItem;

struct NotifyingContainer {
    char pad0[0x70];
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;
    char pad84[0x3c];
    BSSpinLock lock;
};

struct NotifyEvent {
    NotifyingContainer* container;
};

struct HandlerPrimary {
    virtual ~HandlerPrimary();
    char data[0x90];
};

struct HandlerSink {
    virtual int FUN_14145a540(const NotifyEvent& event) = 0;
};

struct EventHandler : HandlerPrimary, HandlerSink {
    int FUN_14145a540(const NotifyEvent& event);
};

struct HandlerVisitor {
    EventHandler* handler;
};

int FUN_14145f340(HandlerVisitor* visitor, NotifiedItem* item) throw();

// Visits the container's items from last to first while the visitor asks to continue
// src: placeholder name (an event sink override of an unidentified class)
int EventHandler::FUN_14145a540(const NotifyEvent& event)
{
    ScopedAllocatorContext context(0x12);
    NotifyingContainer* container = event.container;
    if (container) {
        HandlerVisitor visitor = {this};
        BSAutoLock guard(&container->lock);
        int result = 1;
        for (int64_t i = static_cast<int>(container->itemCount.size - 1); i >= 0 && result == 1; --i) {
            NotifiedItem* item = static_cast<NotifiedItem**>(container->items.data)[i];
            result = FUN_14145f340(&visitor, item);
        }
    }
    return 0;
}
}   // namespace f4m_14145a540

// @f4 0x14145ab70
namespace f4m_14145ab70 {
class HeapManager;
class ScrapHeap;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* manager, int* state);
ScrapHeap* FUN_141b0e470(HeapManager* manager);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment);

// Thread-local memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// BSTThreadScrapSTLAllocator: allocates from the calling thread's scrap heap.
struct ScrapAllocator
{
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}
    template <class T>
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * sizeof(T), 8);
    }
};

class TESForm
{
public:
    const void* const* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
    uint8_t GetFormType() const { return formType; }
};

struct TESCommandModeGiveCommandEvent
{
    TESForm* reference;
};

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual uint64_t GetHandleForObject(uint8_t type, const TESForm* object);
};

// Type-erased callable behind a std::function.
class FunctionImpl
{
public:
    virtual void* Copy(void* where);
    virtual void* Move(void* where);
    virtual bool Call(void* arguments);
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)>: small-object storage and the implementation pointer.
struct ArgumentFunction
{
    void* space[3];
    FunctionImpl* impl;

    // Stores a copy of the callable, in place when it fits, otherwise on the allocator's heap.
    template <class Impl, class Callable>
    void Assign(const Callable& value, ScrapAllocator allocator)
    {
        void* where = 0;
        Impl* created = 0;
        if (sizeof(Impl) <= sizeof(space))
        {
            where = space;
            created = ::new (where) Impl(value);
        }
        else
        {
            ScrapAllocator implAllocator = allocator;
            where = implAllocator.allocate<Impl>(1);
            created = ::new (where) Impl(value, implAllocator);
        }
        impl = reinterpret_cast<FunctionImpl*>(created);
    }

    void Tidy()
    {
        if (impl)
        {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl*>(space));
            impl = 0;
        }
    }
};

class BasicEventHandler;

// std::_Func_impl<lambda, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&> vtable.
extern const void* DAT_142db51b8[];

struct FunctionBase
{
    const void* const* vtable;
    FunctionBase(const void* const* table) : vtable(table) {}
};

// Lambda that fills the script arguments: captures the event and the handler.
struct SendArguments
{
    const TESCommandModeGiveCommandEvent* event;
    BasicEventHandler* handler;
    SendArguments(const TESCommandModeGiveCommandEvent* e, BasicEventHandler* h) : event(e), handler(h) {}
};

template <class T>
struct CallableObject
{
    T object;
    CallableObject(const T& value) : object(value) {}
};

// Function implementation holding the lambda and its allocator.
struct SendArgumentsImpl : FunctionBase
{
    CallableObject<SendArguments> callee;
    ScrapAllocator allocator;
    SendArgumentsImpl(const SendArguments& value, const ScrapAllocator& a = ScrapAllocator())
        : FunctionBase(DAT_142db51b8), callee(value), allocator(a)
    {
    }
};

class IStackCallbackFunctor
{
public:
    virtual ~IStackCallbackFunctor();
    long refCount;
};

// BSTSmartPointer<IStackCallbackFunctor>.
struct CallbackPointer
{
    IStackCallbackFunctor* object;
    void Release()
    {
        IStackCallbackFunctor* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

class BSFixedString;
// Script event name sent to the handle's scripts.
extern BSFixedString DAT_145adf358;

class VirtualMachine;
void FUN_141374fb0(VirtualMachine* vm, uint64_t handle, const BSFixedString& eventName, const ArgumentFunction& arguments,
                   const ArgumentFunction& filter, const CallbackPointer& callback);

struct SavedContext
{
    uint32_t value;
};

// BSTEventSink<TESCommandModeGiveCommandEvent>, the base at +0xC0 of GameScript::BasicEventHandler.
struct CommandModeGiveCommandSink
{
    const void* const* vtable;
    uint32_t FUN_14145ab70(const TESCommandModeGiveCommandEvent& event, void* source);
};

// Sends the event to the scripts of the event's reference: the handler's virtual machine (+0x1F8 of the handler)
// and handle policy (+0x208) sit 0x138 and 0x148 bytes past this sink.
uint32_t CommandModeGiveCommandSink::FUN_14145ab70(const TESCommandModeGiveCommandEvent& event, void* source)
{
    SavedContext saved = {DAT_146a8c9c0};
    DAT_146a8c9c0 = 0x12;
    IObjectHandlePolicy* policy = *reinterpret_cast<IObjectHandlePolicy**>(reinterpret_cast<char*>(this) + 0x148);
    uint64_t handle = policy->GetHandleForObject(event.reference->GetFormType(), event.reference);
    ArgumentFunction filter;
    filter.impl = 0;
    BasicEventHandler* handler = reinterpret_cast<BasicEventHandler*>(reinterpret_cast<char*>(this) - 0xc0);
    ArgumentFunction arguments;
    arguments.Assign<SendArgumentsImpl>(SendArguments(&event, handler), ScrapAllocator());
    CallbackPointer callback;
    callback.object = 0;
    VirtualMachine* vm = *reinterpret_cast<VirtualMachine**>(reinterpret_cast<char*>(this) + 0x138);
    FUN_141374fb0(vm, handle, DAT_145adf358, arguments, filter, callback);
    callback.Release();
    arguments.Tidy();
    filter.Tidy();
    DAT_146a8c9c0 = saved.value;
    return 0;
}
}   // namespace f4m_14145ab70

// @f4 0x14145acf0
namespace f4m_14145acf0 {
struct HandleRefObject {
  virtual ~HandleRefObject();
  virtual void deleteThis() throw();
  volatile long references;
};
struct Actor : TESForm, HandleRefObject {};
struct ActorPtr {
  Actor *ptr;
};
struct TESDeathEvent {
  ActorPtr dying, killer;
  bool dead;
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
struct DeathEventSink {
  void *eventSinks[38];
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
extern FixedString DAT_145adf370, DAT_145adf390, DAT_145adf3e0;
typedef std::function<bool(Arguments &)> BuilderFunction;
struct EventFilter : std::function<bool(const ScriptObjectPtr &)> {
  EventFilter() throw() {}
};
struct SingleActorArgument {
  Actor *actor;
  VirtualMachine *vm;
  ~SingleActorArgument() throw() {
    if (actor) {
      HandleRefObject *ref = actor;
      if ((_InterlockedDecrement(&ref->references) & 0x3ff) == 0)
        ref->deleteThis();
    }
  }
};
extern SingleActorArgument FUN_1412c5950(const ActorPtr &,
                                         VirtualMachine *) throw();
extern BuilderFunction FUN_14130d100(const SingleActorArgument &) throw();
struct ArgumentBuilder {
  BuilderFunction function;
  ArgumentBuilder(const SingleActorArgument &actor) throw()
      : function(FUN_14130d100(actor)) {}
};
struct StackCallback {
  virtual ~StackCallback() throw();
  volatile long references;
};
struct CallbackPtr {
  StackCallback *ptr;
  CallbackPtr() throw() : ptr(0) {}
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

inline void sendEvent(DeathEventSink *sink, uint64_t handle,
                      const FixedString &name, const ArgumentBuilder &arg,
                      const EventFilter &filter) throw() {
  FUN_141374fb0(sink->gameVM, handle, name, arg, filter, CallbackPtr());
}
// src: RTTI GameScript::BasicEventHandler and event names OnDeath, OnDying and
// OnKill
BSEventNotifyControl FUN_14145acf0(DeathEventSink *sink,
                                   const TESDeathEvent &event,
                                   BSTEventSource<TESDeathEvent> *) {
  MemoryContext context(18);
  if (event.dying.ptr) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, event.dying.ptr->cFormType, event.dying.ptr);
    if (event.dead) {
      EventFilter filter;
      sendEvent(sink, handle, DAT_145adf370,
                ArgumentBuilder(FUN_1412c5950(event.killer, sink->vm)), filter);
    } else {
      EventFilter filter;
      sendEvent(sink, handle, DAT_145adf390,
                ArgumentBuilder(FUN_1412c5950(event.killer, sink->vm)), filter);
    }
  }
  if (event.dead && event.killer.ptr) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, event.killer.ptr->cFormType, event.killer.ptr);
    EventFilter filter;
    sendEvent(sink, handle, DAT_145adf3e0,
              ArgumentBuilder(FUN_1412c5950(event.dying, sink->vm)), filter);
  }
  context.restore();
  return Continue;
}
}   // namespace f4m_14145acf0
