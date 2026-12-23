// src/f4staging/f4blk_141320000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <intrin.h>

// @f4 0x141328570
namespace f4m_141328570 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class BSFixedString;
extern BSFixedString *FUN_141b41d70(BSFixedString *, const BSFixedString &);
extern void FUN_141b41e60(BSFixedString *);
class BSFixedString {
public:
  const char *data;
  BSFixedString(const BSFixedString &key) { FUN_141b41d70(this, key); }
  ~BSFixedString() { FUN_141b41e60(this); }
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR {
public:
  void **methods;
  char formData[0xc];
  unsigned formID;
  char formFlags[2];
  unsigned char formType;
  char refData[5];
  RefCountBase handleRef;
};
class TESForm {
public:
  void **methods;
  char formData[0xc];
  unsigned formID;
  char formFlags[2];
  unsigned char formType;
  TESObjectREFR *AsReference() {
    typedef TESObjectREFR *(*Get)(TESForm *);
    return reinterpret_cast<Get>(methods[51])(this);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
};
struct TESEquipEvent {
  NiPointer<TESObjectREFR> actor;
  unsigned baseObject;
  unsigned originalRefr;
  unsigned short uniqueID;
  bool equipped;
};
struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESContainerChangedEvent;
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
class SingleActorArgument;
}
using GameScript::SingleActorArgument;
template <class T> struct BSTThreadScrapSTLAllocator {
  ~BSTThreadScrapSTLAllocator() {}
};
struct ArgImpl;
struct ArgMethods {
  void *operations[4];
  void (*destroy)(ArgImpl *, bool);
};
struct ArgImpl {
  ArgMethods *methods;
  ArgImpl(ArgMethods *m) : methods(m) {}
};
struct ArgFunction {
  void *storage[3];
  ArgImpl *impl;
  ~ArgFunction() {
    if (impl) {
      impl->methods->destroy(impl, static_cast<void *>(impl) != storage);
      impl = 0;
    }
  }
};
extern ArgFunction FUN_14130d100(SingleActorArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleActorArgument &&a)
      : fn(FUN_14130d100(static_cast<SingleActorArgument &&>(a))) {}
  typedef BSTThreadScrapSTLAllocator<void> Alloc;
  template <class C> void Reset(const C &capture, Alloc) {
    fn.impl = new typename C::Impl(capture);
  }
  template <class C> Arguments(const C &capture) { Reset(capture, Alloc()); }
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine {
public:
  void **methods;
  void SendEvent(VMHandle handle, const BSFixedString &name,
                 const Arguments &args, const Filter &filter,
                 const Callback &callback) {
    typedef void (*Send)(IVirtualMachine *, VMHandle, const BSFixedString &,
                         const Arguments &, const Filter &, const Callback &);
    reinterpret_cast<Send>(methods[43])(this, handle, name, args, filter,
                                        callback);
  }
};
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const void *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const void *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleActorArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  ~SingleActorArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern SingleActorArgument FUN_1412c5950(const NiPointer<TESObjectREFR> &,
                                         IVirtualMachine &);
extern VMHandle FUN_1412e3760(unsigned short, unsigned);
extern TESForm *FUN_140152c90(unsigned);
extern void FUN_141375060(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern void FUN_141374fb0(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString DAT_145adcd78, DAT_145adcda0, DAT_145adcda8,
    DAT_145adcdb0;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~ScriptContext() { DAT_146a8c9c0 = previous; }
};
extern ArgMethods DAT_142d902a8;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0e470(void *);
extern void *FUN_141b13f70(void *, size_t, size_t);
namespace GameScript {
class InventoryEventHandler;
}
struct ActorArguments;
struct ActorCapture {
  typedef ActorArguments Impl;
  TESForm **baseObject;
  GameScript::InventoryEventHandler *handler;
  TESObjectREFR **reference;
};
struct ActorArguments : ArgImpl {
  ActorCapture capture;
  typedef BSTThreadScrapSTLAllocator<ActorArguments> Allocator;
  Allocator allocator;
  ActorArguments(const ActorCapture &c, Allocator a = Allocator())
      : ArgImpl(&DAT_142d902a8), capture(c), allocator(a) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
  }
};
namespace GameScript {
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent> {
  char singleton;
  GameVM &rGameVM;
  HandlePolicy &rHandlePolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const TESEquipEvent &arEvt, BSTEventSource<TESEquipEvent> *);
};

// src: PC_PDB_2019 0x141328570
BSEventNotifyControl
InventoryEventHandler::ProcessEvent(const TESEquipEvent &arEvt,
                                    BSTEventSource<TESEquipEvent> *) {
  ScriptContext context;
  BSFixedString sactorFuncName(arEvt.equipped ? DAT_145adcda0 : DAT_145adcda8);
  TESForm *refForm = FUN_140152c90(arEvt.originalRefr);
  TESObjectREFR *prefr = refForm ? refForm->AsReference() : 0;
  VMHandle actor = rHandlePolicy.GetHandle(arEvt.actor.ptr->formType,
                                           arEvt.actor.ptr);
  TESForm *pbaseObj = FUN_140152c90(arEvt.baseObject);
  {
    Filter filter;
    ActorCapture capture = {&pbaseObj, this, &prefr};
    Arguments args(capture);
    FUN_141374fb0(&rGameVM, actor, sactorFuncName, args, filter, Callback());
  }
  if (arEvt.uniqueID || prefr) {
    BSFixedString sobjFuncName(arEvt.equipped ? DAT_145adcd78 : DAT_145adcdb0);
    bool hasUniqueID = arEvt.uniqueID != 0;
    if (hasUniqueID) {
      VMHandle effect = FUN_1412e3760(arEvt.uniqueID, arEvt.actor.ptr->formID);
      Filter filter;
      pVM->SendEvent(effect, sobjFuncName, FUN_1412c5950(arEvt.actor, *pVM),
                     filter, Callback());
    }
    if (prefr) {
      VMHandle handle = rHandlePolicy.GetHandle(prefr->formType, prefr);
      if (hasUniqueID) {
        Filter filter;
        FUN_141375060(&rGameVM, handle, sobjFuncName,
                      FUN_1412c5950(arEvt.actor, *pVM), filter, Callback());
      } else {
        Filter filter;
        FUN_141374fb0(&rGameVM, handle, sobjFuncName,
                      FUN_1412c5950(arEvt.actor, *pVM), filter, Callback());
      }
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_141328570
