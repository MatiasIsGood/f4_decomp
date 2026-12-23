// src/f4staging/f4blk_142080000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <new>

// @f4 0x14208a0c0
namespace f4m_14208a0c0 {
struct Heap {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void Free(void *p);
};
extern Heap *DAT_146577eb0;
extern void FUN_1420c6890(void *);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
  char *pData;
  void *pManager;
  ASStringNode *pNext;
  unsigned RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASString {
public:
  ASStringNode *pNode;
  explicit ASString(ASStringNode *n) : pNode(n) { ++n->RefCount; }
  ~ASString() {
    ASStringNode *node = pNode;
    if (!--node->RefCount)
      node->ReleaseNode();
  }
};
class ASStringManager {
public:
  ASStringNode *CreateStringNode(const char *);
};
class Value;
class MovieImpl;
namespace AS3 {
struct StrNode {
  int RefCount;
};
class Value {
public:
  unsigned Flags;
  void *Bonus;
  struct {
    void *V1;
    void *V2;
  } value;
  Value() : Flags(0), Bonus(0) {}
  ~Value() {
    if (static_cast<int>(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1) {
        StrNode *node = static_cast<StrNode *>(Bonus);
        if (--node->RefCount == 0)
          DAT_146577eb0->Free(node);
        Flags &= 0xfffffde0;
        Bonus = 0;
        value.V1 = 0;
        value.V2 = 0;
      } else {
        FUN_1420c6890(this);
      }
    }
  }
};
struct Traits {
  char traitsState[0x70];
  unsigned char Flags;
  unsigned traitAttributes;
  unsigned BuiltinType;
  bool IsInstance(unsigned first, unsigned count) const {
    return BuiltinType - first < count &&
           (static_cast<unsigned char>(
                ~static_cast<unsigned char>(Flags >> 5)) &
            1);
  }
};
class VM {
public:
  char vmState[0xa8];
  bool Exception;
  char domainState[0xf7];
  void *AppDomain;
};
class DisplayObjectBase;
struct DisplayObject {
  char objectState[0x28];
  Traits *pTraits;
  char instanceState[0x30];
  DisplayObjectBase *pDispObj;
};
struct AvmInterface {
  void **vtable;
  AvmInterface *ToContainer() {
    return reinterpret_cast<AvmInterface *(*)(AvmInterface *)>(vtable[5])(this);
  }
};
struct Container {
  char avmState[0x18];
  struct DisplayList {
    char containerState[0xe0];
    unsigned size;
  } *display;
  char containerBase[0x28];
  AvmInterface iface;
};
class DisplayObjectBase {
public:
  char displayState[0x6d];
  unsigned char AvmObjOffset;
  __forceinline Container *GetContainer() {
    AvmInterface *asContainer =
        reinterpret_cast<AvmInterface *>(reinterpret_cast<char *>(this) +
                                         sizeof(unsigned) * AvmObjOffset)
            ->ToContainer();
    return asContainer ? reinterpret_cast<Container *>(
                             reinterpret_cast<char *>(asContainer) -
                             offsetof(Container, iface))
                       : 0;
  }
};
class MovieRoot {
public:
  char rootState[0x48];
  VM *pVM;
  char movieState[0x318];
  ASStringManager *pStringManager;
};
} // namespace AS3
class MovieImpl {
public:
  char movieState[0x18];
  AS3::MovieRoot *pASMovieRoot;
};
class Value {
public:
  class ObjectInterface {
  public:
    void *vtable;
    MovieImpl *pMovieRoot;
    bool CreateEmptyMovieClip(void *pdata, Value *pmc, const char *instanceName,
                              long depth);
  };
};
extern bool FUN_142086510(AS3::VM *, const char *, void *, AS3::Value *,
                          unsigned, const AS3::Value *, bool);
extern int FUN_142093ff0(AS3::VM *, unsigned);
extern void FUN_142260b40(AS3::DisplayObject *, const AS3::Value &,
                          const ASString &);
extern void FUN_14207b1e0(AS3::Container *, AS3::DisplayObjectBase *, unsigned);
extern void FUN_142078190(AS3::MovieRoot *, const AS3::Value &, Value *);
// src: PC_PDB_2019 0x14208a0c0
bool Value::ObjectInterface::CreateEmptyMovieClip(void *pdata, Value *pmc,
                                                  const char *instanceName,
                                                  long depth) {
  AS3::MovieRoot *root = pMovieRoot->pASMovieRoot;
  AS3::DisplayObject *parent = static_cast<AS3::DisplayObject *>(pdata);
  if (!parent->pTraits->IsInstance(24, 5))
    return false;
  AS3::DisplayObjectBase *display = parent->pDispObj;
  AS3::Value asObj;
  AS3::VM *vm = root->pVM;
  bool constructed = FUN_142086510(vm, "flash.display.Sprite", vm->AppDomain,
                                   &asObj, 0, 0, false);
  bool ok = false;
  if (!vm->Exception) {
    if (constructed)
      FUN_142093ff0(vm, 1);
    ok = !vm->Exception;
  }
  if (!ok)
    return false;
  AS3::DisplayObject *child = static_cast<AS3::DisplayObject *>(asObj.value.V1);
  if (!child->pTraits->IsInstance(17, 12))
    return false;
  AS3::Value undefVal;
  FUN_142260b40(child, undefVal,
                ASString(root->pStringManager->CreateStringNode(instanceName)));
  AS3::Container *container = display ? display->GetContainer() : 0;
  if (depth < 0)
    depth = container->display->size;
  FUN_14207b1e0(container, child->pDispObj, depth);
  FUN_142078190(root, asObj, pmc);
  return true;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14208a0c0

// @f4 0x14208a6b0
namespace f4m_14208a6b0 {
extern "C" int __cdecl printf(const char *, ...);
extern void FUN_14209ed00(void *self, const void *gfxVal, void *pdestVal);
extern bool FUN_142086510(void *self, char const *gname, void *appDomain,
                          void *result, unsigned int argc, void *argv,
                          bool extCall);
extern int FUN_142093ff0(void *self, unsigned int max_stack_depth);
extern void FUN_1420bce60(void *self, void *e);
extern void FUN_142078190(void *self, void *value, void *pdestVal);
extern void FUN_1421aca00(void *self);
extern void FUN_1420c6790(void *self);
extern void FUN_1420c6890(void *);
struct MemoryHeap {
  struct Methods {
    void *beforeFree[12];
    void (*Free)(MemoryHeap *, void *);
    void *realloc;
    void *(*AutoAlloc)(MemoryHeap *, const void *, size_t, const unsigned *);
  };
  Methods *ops;
  void Free(void *p) { ops->Free(this, p); }
};
extern MemoryHeap *DAT_146577eb0;
extern const char DAT_142eb3970[];
extern bool DAT_143866608;
namespace Scaleform {
namespace GFx {
class Value {
  void *storage[4];
};
namespace AS3 {
struct GCObject {
  char state[32];
  unsigned refCount;
  void Release() {
    if (refCount & 0x3fffff) {
      --refCount;
      FUN_1420c6790(this);
    }
  }
};
struct Namespace : GCObject {};
struct Object : GCObject {};
template <class T> void drop(T *p) {
  if ((size_t(p) & 1) != 0)
    return;
  if (p)
    p->Release();
}
struct ASStringNode {
  char state[24];
  unsigned refCount;
};
class Value {
public:
  unsigned flags;
  unsigned *proxy;
  void *first, *second;
  Value() : flags(0), proxy(0) {}
  bool managed() const { return (int)(flags & 31) > 9; }
  bool weak() const { return ((unsigned char)(flags >> 9) & 1) != 0; }
  void releaseWeak() {
    unsigned *p = proxy;
    unsigned count = *p - 1;
    *p = count;
    if (!count)
      DAT_146577eb0->Free(p);
    flags &= 0xfffffde0;
    proxy = 0;
    first = 0;
    second = 0;
  }
  void release() {
    if (managed()) {
      if (weak())
        releaseWeak();
      else
        FUN_1420c6890(this);
    }
  }
  void clear() {
    release();
    flags &= ~31u;
  }
  ~Value() {
    if (managed()) {
      if (weak())
        releaseWeak();
      else {
        switch (static_cast<int>(flags & 31)) {
        case 10: {
          ASStringNode *n = static_cast<ASStringNode *>(first);
          if (!--n->refCount)
            FUN_1421aca00(n);
          return;
        }
        case 11:
          drop(static_cast<Namespace *>(first));
          break;
        case 12:
        case 13:
        case 14:
        case 15:
          drop(static_cast<Object *>(first));
          break;
        case 16:
        case 17:
          drop(static_cast<Object *>(second));
          break;
        default:
          return;
        }
      }
    }
  }
};
struct File {
  char data[48];
  void *domain;
};
struct Frame {
  char execution[40];
  File *file;
  char rest[88];
};
template <class T> struct AutoPtr {
  T *pObject;
  bool owner;
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
};
template <class T> struct SPtr {
  T *pObject;
  operator T *() const { return pObject; }
};
struct VMAppDomain {};
template <class T, int PageShift, int PageSize, int Stat> struct ArrayPagedCC {
  void *heap;
  size_t size;
  void *pageState[2];
  T **pages;
  size_t GetSize() const { return size; }
  const T &operator[](size_t i) const {
    return pages[i >> PageShift][i & (PageSize - 1)];
  }
  const T &Back() const { return (*this)[GetSize() - 1]; }
};
struct VM {
  char state[168];
  bool exception;
  Value error;
  char execState[24];
  ArrayPagedCC<Frame, 6, 64, 329> CallStack;
  char domains[0x1a0 - 0x110];
  SPtr<VMAppDomain> CurrentDomain;
  void *domain() const {
    if (CallStack.GetSize() && DAT_143866608)
      return CallStack.Back().file->domain;
    return CurrentDomain;
  }
};
class ASVM : public VM {};
class MovieRoot {
  char state[64];
  AutoPtr<ASVM> vm;

public:
  virtual void CreateObject(GFx::Value *, const char *, const GFx::Value *,
                            unsigned);
};
// src: PC_PDB_2019 0x14208a6b0
void MovieRoot::CreateObject(GFx::Value *pvalue, const char *className,
                             const GFx::Value *pargs, unsigned nargs) {
  enum { MaxLocalArgs = 10, LocalBufferBytes = 400 };
  void *storage[LocalBufferBytes / sizeof(void *)];
  Value *argv = nargs > MaxLocalArgs
                    ? static_cast<Value *>(DAT_146577eb0->ops->AutoAlloc(
                          DAT_146577eb0, this, nargs * sizeof(Value), 0))
                    : reinterpret_cast<Value *>(storage);
  for (unsigned i = 0; i < nargs; ++i)
    FUN_14209ed00(this, pargs + i, new (argv + i) Value);
  Value result;
  bool execute = FUN_142086510(vm, className ? className : "Object",
                               vm->domain(), &result, nargs, argv, false);
  if (!vm->exception) {
    if (execute)
      FUN_142093ff0(vm, 1);
  } else {
    printf(DAT_142eb3970, className);
    VM *machine = vm;
    machine->exception = false;
    Value &error = machine->error;
    FUN_1420bce60(machine, &error);
    error.clear();
  }

  FUN_142078190(this, &result, pvalue);
  for (unsigned i = 0; i < nargs; ++i)
    argv[i].release();
  if (nargs > MaxLocalArgs)
    DAT_146577eb0->Free(argv);
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14208a6b0

// @f4 0x14208ad80
namespace f4m_14208ad80 {
namespace Scaleform {
namespace GFx {
struct EventId {
  enum IdCode { None };
  IdCode Id;
  unsigned WcharCode, KeyCode;
  union {
    unsigned char AsciiCode, ButtonId;
    unsigned TouchID;
  };
  union {
    unsigned ControllerFlags;
    struct {
      unsigned char RollOverCnt;
      char ControllerIndex;
      unsigned char KeysState;
      char MouseWheelDelta;
    };
  };
  EventId(IdCode code)
      : Id(code), WcharCode(0), KeyCode(0), AsciiCode(0),
        ControllerFlags(0xff00) {}
};

class MovieDefImpl;
namespace AS3 {
struct WeakProxy {
  unsigned count;
};
struct ASStringNode {
  char links[24];
  unsigned count;
};
struct GCObject {
  char state[32];
  unsigned count;
};
struct Value;
extern void FUN_1420c6890(Value *);
struct MemoryHeap;
struct HeapOps {
  void *operations[10];
  void *(*Alloc)(MemoryHeap *, size_t, const void *);
  void *allocAligned;
  void (*Free)(MemoryHeap *, void *);
};
struct MemoryHeap {
  HeapOps *ops;
};
extern MemoryHeap *DAT_146577eb0;
struct Value {
  unsigned flags;
  WeakProxy *weak;
  union {
    GCObject *object;
    ASStringNode *text;
  };
  GCObject *closure;
  enum Kind {
    Undefined,
    LastPrimitive = 9,
    String = 10,
    LastObject = 15,
    LastClosure = 17
  };
  Kind kind() const { return static_cast<Kind>(flags & 31); }
  void clear() {
    Value &value = *this;
    if (value.kind() > Value::LastPrimitive) {
      if (value.isWeak()) {
        WeakProxy *proxy = value.weak;
        if (!--proxy->count)
          DAT_146577eb0->ops->Free(DAT_146577eb0, proxy);
        value.weak = 0;
        value.object = 0;
        value.closure = 0;
        value.flags &= ~0x21fu;
      } else
        FUN_1420c6890(&value);
    }
    value.flags &= ~31u;
  }
  bool isWeak() const { return static_cast<unsigned char>(flags >> 9) & 1; }
};

struct Stage;
class AvmStage;
struct ResourceId {
  unsigned value;
  explicit ResourceId(unsigned v) : value(v) {}
  ResourceId(const ResourceId &r) : value(r.value) {}
};

class MovieRoot;
struct Stage {
  char displayBase[8];
  unsigned count;
  char characterData[0xb0];
  short depth;
};
extern Stage *FUN_1420635e0(Stage *, MovieDefImpl *, MovieRoot *, void *,
                            const ResourceId &);
class AvmStage {
public:
  AvmStage(Stage *);
  const void *methods;
  char displayState[0x20];
  void *appDomain;
  char containerState[8];
  const void *containerMethods;
  unsigned short flags;
  char stageState[6];
  const void *stageMethods;
};
extern void FUN_14205eac0(AvmStage *, Stage *);
extern const char DAT_142eb1d60[], DAT_142eb1e50[], DAT_142eb1f00[];
extern unsigned char DAT_143866608;
extern void FUN_14210ecb0(void *);
extern void FUN_1420c6790(void *);
extern void FUN_14210ec90(void *);
struct SPtr {
  GCObject *pObject;
  void clear() {
    if (GCObject *obj = pObject) {
      if (reinterpret_cast<size_t>(obj) & 1)
        pObject =
            reinterpret_cast<GCObject *>(reinterpret_cast<size_t>(obj) - 1);
      else if (obj->count & 0x3fffff) {
        --obj->count;
        FUN_1420c6790(obj);
      }
      pObject = 0;
    }
  }
};
struct ActionEntry {
  ActionEntry *pNextEntry;
  int Type;
  Stage *pCharacter;
  SPtr pAS3Obj;
  EventId mEventId;
  Value Function;
  void *CFunction;
  void *pNLoadInitCL;
};
struct Queue {
  ActionEntry *head;
  ActionEntry *insert;
  ActionEntry *last;
};
struct ActionQueueType {
  Queue Entries[7];
  unsigned ModId;
  char freeEntryState[28];
};
extern ActionEntry *FUN_1420a8f70(ActionQueueType *);
struct ABCFile {
  char header[0x30];
  void *domain;
};
struct CallFrame {
  char frameState[0x28];
  ABCFile *file;
  char executionState[0x58];
};
struct VM {
  char vmState[0xf0];
  size_t callCount;
  char callStorage[0x10];
  CallFrame **pages;
  char domainState[0x90];
  void *defaultDomain;
};
struct Movie {
  char state[0x40];
  MemoryHeap *heap;
};
class MovieRoot {
public:
  char base[0x10];
  Movie *movie;
  char movieState[0x30];
  VM *vm;
  char actionState[0x38];
  ActionQueueType queue;
  char stageState[8];
  Stage *stage;
  AvmStage *CreateStage(MovieDefImpl *pdefImpl);
};
inline AvmStage::AvmStage(Stage *stage) {
  FUN_14205eac0(this, stage);
  this->flags = 0;
  stage->depth = -1;
  this->methods = DAT_142eb1d60;
  this->containerMethods = DAT_142eb1e50;
  this->stageMethods = DAT_142eb1f00;
}
// src: PC_PDB_2019 0x14208ad80
AvmStage *MovieRoot::CreateStage(MovieDefImpl *pdefImpl) {
  MemoryHeap *heap = this->movie->heap;
  char *storage = static_cast<char *>(heap->ops->Alloc(heap, 0x180, 0));
  Stage *stage = storage ? FUN_1420635e0(reinterpret_cast<Stage *>(storage),
                                         pdefImpl, this, 0, ResourceId(0x40000))
                         : 0;
  if (this->stage)
    FUN_14210ecb0(this->stage);
  this->stage = stage;
  AvmStage *avm = new (storage + 0x130) AvmStage(stage);
  VM *vm = this->vm;
  void *domain;
  if (this->vm->callCount && DAT_143866608) {
    vm = this->vm;
    size_t top = vm->callCount - 1;
    domain = vm->pages[top >> 6][top & 63].file->domain;
  } else
    domain = vm->defaultDomain;
  if (DAT_143866608)
    avm->appDomain = domain;
  Stage *target = this->stage;
  ActionQueueType &actions = this->queue;
  ActionEntry *action = FUN_1420a8f70(&actions);
  Queue &list = actions.Entries[0];
  if (!list.insert) {
    action->pNextEntry = list.head;
    list.head = action;
  } else {
    action->pNextEntry = list.insert->pNextEntry;
    list.insert->pNextEntry = action;
  }
  list.insert = action;
  if (!action->pNextEntry)
    list.last = action;
  ++actions.ModId;
  action->Type = 1;
  if (target)
    ++target->count;
  if (action->pCharacter)
    FUN_14210ecb0(action->pCharacter);
  action->pCharacter = target;
  action->mEventId.Id = static_cast<EventId::IdCode>(1);
  action->mEventId.WcharCode = 0;
  action->mEventId.KeyCode = 0;
  action->mEventId.AsciiCode = 0;
  action->mEventId.ControllerFlags = 0xff00;
  action->CFunction = 0;
  action->pAS3Obj.clear();
  action->Function.clear();
  if (action->pNLoadInitCL)
    FUN_14210ec90(action->pNLoadInitCL);
  action->pNLoadInitCL = 0;
  return avm;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14208ad80
