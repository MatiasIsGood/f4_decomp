// src/f4staging/f4blk_1420b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1420bb310
namespace f4m_1420bb310 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1420bb310
class AvmDisplayObj
{
public:
    virtual void OnEventUnload();
};

class AvmInteractiveObj : public AvmDisplayObj
{
public:
    virtual void OnEventUnload() override;
};

// src: PC_PDB_2019 0x1420bb310
void AvmInteractiveObj::OnEventUnload()
{
    AvmDisplayObj::OnEventUnload();
}

}
}
}
}   // namespace f4m_1420bb310

// @f4 0x1420bb330
namespace f4m_1420bb330 {
void FUN_1420bad50();

void FUN_1420bb330(void)
{
    FUN_1420bad50();
    return;
}
}   // namespace f4m_1420bb330

// @f4 0x1420bb350
namespace f4m_1420bb350 {
void FUN_1420bad50();

void FUN_1420bb350(void)
{
    FUN_1420bad50();
    return;
}
}   // namespace f4m_1420bb350

// @f4 0x1420bb380
namespace f4m_1420bb380 {
void FUN_1420bad50();

void FUN_1420bb380(void)
{
    FUN_1420bad50();
    return;
}
}   // namespace f4m_1420bb380

// @f4 0x1420bb3a0
namespace f4m_1420bb3a0 {
void FUN_1420bad50();

void FUN_1420bb3a0(void)
{
    FUN_1420bad50();
    return;
}
}   // namespace f4m_1420bb3a0

// @f4 0x1420bb3c0
namespace f4m_1420bb3c0 {
// src: PDB 1.10.155 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and method names, layouts, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, the nested HeapDesc, HeapInfo and LimitHandler, virtual slots 0, 6 and 20,
    // GetLimit); the slots this function does not call are named by their vtable offsets, the ranges it does not
    // touch are gaps
    class MemoryHeap
    {
    public:
        struct HeapDesc
        {
            uint8_t unknown000[0x28];
            unsigned __int64 Limit;
            uint8_t unknown030[0x10];
        };

        struct HeapInfo
        {
            HeapDesc Desc;
            uint8_t unknown040[0x10];
        };

        struct LimitHandler
        {
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit) = 0;
            virtual void OnFreeSegment(MemoryHeap* heap, unsigned __int64 freedSize) = 0;

            bool IsInsideAlloc() const { return AllocCount != 0; }

            int AllocCount;
        };

        virtual ~MemoryHeap();
        virtual void unknownVirtual008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void SetLimit(unsigned __int64 limit) = 0;
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void unknown068();
        virtual void unknown070();
        virtual void unknown078();
        virtual void unknown080();
        virtual void unknown088();
        virtual void unknown090();
        virtual void unknown098();
        virtual unsigned __int64 GetFootprint() const = 0;

        unsigned __int64 GetLimit() const { return Info.Desc.Limit; }

    private:
        uint8_t unknown008[0x30];
        HeapInfo Info;
    };

    // src: PDB 1.10.155 (member, operator->)
    template <class Pointee>
    class Ptr
    {
    public:
        Pointee* operator->() const { return pObject; }

    private:
        Pointee* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (member, ScheduleCollect and its parameter): a scheduled collection is always a quick
            // one and upgrades no generations (bits 3 and 2; the PDB names no flags); the range this function does
            // not touch is a gap
            class ASRefCountCollector
            {
            public:
                void ScheduleCollect(unsigned flags)
                {
                    CollectionScheduledFlags = (flags | 0x8);
                    CollectionScheduledFlags &= ~0x4u;
                }

            private:
                uint8_t unknown000[0xe0];
                unsigned CollectionScheduledFlags;
            };

            // src: PDB 1.10.155 (member, the nested HeapLimit with its members, Collect, OnExceedLimit and
            // OnFreeSegment and their parameters); the base class's range is a gap here
            class MemoryContextImpl
            {
            public:
                struct HeapLimit : MemoryHeap::LimitHandler
                {
                    MemoryContextImpl* MemContext;
                    unsigned __int64 UserLevelLimit;
                    unsigned __int64 LastCollectionFootprint;
                    unsigned __int64 CurrentLimit;
                    float HeapLimitMultiplier;

                    void Collect(MemoryHeap* heap);

                    virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit);
                    virtual void OnFreeSegment(MemoryHeap* heap, unsigned __int64 freedSize);
                };

                uint8_t unknown000[0x20];
                Ptr<ASRefCountCollector> ASGC;
            };

            // The movie's heap went over its limit by overLimit. When it has grown by a share of its footprint since
            // the last collection, or the raised limit would pass the user's, the garbage is collected (only
            // scheduled, emergency, while inside an allocation) and the limit is raised just enough for the user's;
            // otherwise the limit is raised.
            bool MemoryContextImpl::HeapLimit::OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit)
            {
                unsigned __int64 used = heap->GetFootprint();
                unsigned __int64 limit = heap->GetLimit();

                __int64 growth = (__int64)used - LastCollectionFootprint;
                unsigned __int64 raisedLimit =
                    (limit + overLimit) + (unsigned __int64)(used * HeapLimitMultiplier);

                if (growth >= (__int64)(used * HeapLimitMultiplier) ||
                    (UserLevelLimit != 0 && raisedLimit > UserLevelLimit))
                {
                    if (IsInsideAlloc())
                    {
                        // not now: the collection could move the block being reallocated
                        MemContext->ASGC->ScheduleCollect(0x2);

                        LastCollectionFootprint = used;
                    }
                    else
                    {
                        Collect(heap);

                        if (UserLevelLimit != 0 && raisedLimit > UserLevelLimit)
                        {
                            if (overLimit > (used - LastCollectionFootprint))
                            {
                                CurrentLimit = limit + (overLimit - (used - LastCollectionFootprint));
                                heap->SetLimit(CurrentLimit);
                                CurrentLimit = heap->GetLimit();
                            }
                            else
                            {
                                heap->SetLimit(CurrentLimit);
                                CurrentLimit = heap->GetLimit();
                            }
                        }
                    }
                }
                else
                {
                    heap->SetLimit(raisedLimit);
                    CurrentLimit = heap->GetLimit();
                }

                return true;
            }
        }
    }
}
}   // namespace f4m_1420bb3c0

// @f4 0x1420bb4f0
namespace f4m_1420bb4f0 {
namespace Scaleform {
namespace GFx {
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
  void *operations[12];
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
    Value &exception = *this;
    if (exception.kind() > Value::LastPrimitive) {
      if (exception.isWeak()) {
        WeakProxy *proxy = exception.weak;
        if (!--proxy->count)
          DAT_146577eb0->ops->Free(DAT_146577eb0, proxy);
        exception.weak = 0;
        exception.object = 0;
        exception.closure = 0;
        exception.flags &= ~0x21fu;
      } else
        FUN_1420c6890(&exception);
    }
    exception.flags = 0;
  }
  bool isWeak() const { return static_cast<unsigned char>(flags >> 9) & 1; }
};
struct InstanceTraits;
struct TraitOps {
  void *operations[13];
  bool (*supports)(InstanceTraits *, InstanceTraits *);
};
struct InstanceTraits {
  TraitOps *ops;
};
struct ClassTraits {
  char base[144];
  ClassTraits *parent;
  char state[48];
  InstanceTraits *instance;
};
struct Handler {
  int from, to, target, type, name;
};
struct HandlerTable {
  Handler *data;
  size_t size, capacity;
};
struct MethodBody {
  char body[32];
  HandlerTable handlers;
};
struct Multiname {
  int fields[4];
};
struct ConstantPool {
  char tables[176];
  Multiname *names;
};
class VM;
class CallFrame;
struct VMFile {
  char object[40];
  VM *vm;
  char state[104];
  ConstantPool *pool;
  char pools[48];
  MethodBody *methods;
};
struct ValueStack {
  Value *top;
};
class VM {
  int OnException(size_t offset, CallFrame &cf);

public:
  char state[64];
  ValueStack OpStack;
  char registers[96];
  bool HandleException;
  Value ExceptionObj;
};
class CallFrame {
public:
  bool discard;
  char state[39];
  VMFile *file;
  int method;
  char scope[28];
  Value *saved;
};
extern bool FUN_1421a9920(HandlerTable *, size_t, size_t &);
extern ClassTraits *FUN_1420a3550(VM *, Value *);
extern ClassTraits *FUN_1420cc3a0(VM *, VMFile *, Multiname *);
extern void FUN_1420bebb0(ValueStack *, Value *, bool);
extern void FUN_1420850c0(CallFrame *);
inline bool handles(ClassTraits *wanted, ClassTraits *t) {
  if (wanted == t)
    return true;
  while (t) {
    if (t->instance->ops->supports(t->instance, wanted->instance))
      return true;
    t = t->parent;
    if (t == wanted)
      return true;
  }
  return false;
}
// src: PC_PDB_2019 0x1420bb4f0
int VM::OnException(size_t offset, CallFrame &cf) {
  MethodBody &method = cf.file->methods[cf.method];
  int target = -1;
  size_t handler_num = 0;
  while (FUN_1421a9920(&method.handlers, offset, handler_num)) {
    const Handler &h = method.handlers.data[handler_num];
    const int type = h.type;
    if (!type) {
      VM *owner = cf.file->vm;
      FUN_1420bebb0(&owner->OpStack, cf.saved, !cf.discard && !owner->HandleException);
      Value *dest = ++this->OpStack.top;
      const Value &other = this->ExceptionObj;
      if (dest) {
        dest->flags = other.flags;
        dest->weak = other.weak;
        dest->object = other.object;
        dest->closure = other.closure;
        Value::Kind k = other.kind();
        if (k > Value::LastPrimitive) {
          if (other.isWeak())
            ++other.weak->count;
          else {
            GCObject *p;
            switch (k) {
            case Value::String:
              ++other.text->count;
              break;
            case 11:
            case 12:
            case 13:
            case 14:
            case Value::LastObject:
              p = other.object;
              if (p)
                p->count = (p->count + 1) & 0x8fbfffff;
              break;
            case 16:
            case Value::LastClosure:
              p = other.closure;
              if (p)
                p->count = (p->count + 1) & 0x8fbfffff;
              break;
            }
          }
        }
      }
      this->ExceptionObj.clear();
      FUN_1420850c0(&cf);
      target = h.target;
      break;
    }
    if (this->ExceptionObj.kind() != Value::Undefined) {
      ClassTraits *t = FUN_1420a3550(this, &this->ExceptionObj);
      this->HandleException = false;
      ClassTraits *wanted =
          FUN_1420cc3a0(this, cf.file, &cf.file->pool->names[type]);
      this->HandleException = true;
      if (wanted) {
        if (handles(wanted, t)) {
          VM *owner = cf.file->vm;
          FUN_1420bebb0(&owner->OpStack, cf.saved,
                        !cf.discard && !owner->HandleException);
          Value *dest = ++this->OpStack.top;
          const Value &other = this->ExceptionObj;
          if (dest) {
            dest->flags = other.flags;
            dest->weak = other.weak;
            dest->object = other.object;
            dest->closure = other.closure;
            Value::Kind k = other.kind();
            if (k > Value::LastPrimitive) {
              if (other.isWeak())
                ++other.weak->count;
              else {
                GCObject *p;
                switch (k) {
                case Value::String:
                  ++other.text->count;
                  break;
                case 11:
                case 12:
                case 13:
                case 14:
                case Value::LastObject:
                  p = other.object;
                  if (p)
                    p->count = (p->count + 1) & 0x8fbfffff;
                  break;
                case 16:
                case Value::LastClosure:
                  p = other.closure;
                  if (p)
                    p->count = (p->count + 1) & 0x8fbfffff;
                  break;
                }
              }
            }
          }
          this->ExceptionObj.clear();
          FUN_1420850c0(&cf);
          target = h.target;
          break;
        }
      }
    }
    ++handler_num;
  }
  this->HandleException = target < 0;
  return target;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420bb4f0

// @f4 0x1420bb820
namespace f4m_1420bb820 {
void FUN_1420bb860();

void FUN_1420bb820(void)
{
    FUN_1420bb860();
    return;
}
}   // namespace f4m_1420bb820

// @f4 0x1420bb840
namespace f4m_1420bb840 {
void FUN_1420bb860();

void FUN_1420bb840(void)
{
    FUN_1420bb860();
    return;
}
}   // namespace f4m_1420bb840

// @f4 0x1420bb9c0
namespace f4m_1420bb9c0 {
void FUN_1420bb860();

void FUN_1420bb9c0(void)
{
    FUN_1420bb860();
    return;
}
}   // namespace f4m_1420bb9c0

// @f4 0x1420bb9e0
namespace f4m_1420bb9e0 {
void FUN_1420bb860();

void FUN_1420bb9e0(void)
{
    FUN_1420bb860();
    return;
}
}   // namespace f4m_1420bb9e0

// @f4 0x1420bbbb0
namespace f4m_1420bbbb0 {
// src: PC_PDB_2019 0x1420bbbb0

struct MemoryHeap {
    virtual void vf00() {}
    virtual void vf01() {}
    virtual void vf02() {}
    virtual void vf03() {}
    virtual void vf04() {}
    virtual void vf05() {}
    virtual void OnFreeSegmentNotify(unsigned __int64 newLimit) {}
};

struct HeapLimit {
    void* vptr;                                  // 0
    int unk08;                                   // 8
    void* MemContext;                            // 16
    unsigned __int64 UserLevelLimit;             // 24 (0x18)
    unsigned __int64 LastCollectionFootprint;    // 32
    unsigned __int64 CurrentLimit;               // 40 (0x28)
    float HeapLimitMultiplier;                   // 48
    int unk52;                                   // 52
};

void FUN_1420bbbb0(HeapLimit* self, MemoryHeap* heap, unsigned __int64 freeingSize)
{
    unsigned __int64 cur = self->CurrentLimit;
    if (cur > self->UserLevelLimit && cur > freeingSize)
    {
        unsigned __int64 newLimit = cur - freeingSize;
        self->CurrentLimit = newLimit;
        heap->OnFreeSegmentNotify(newLimit);
    }
}
}   // namespace f4m_1420bbbb0

// @f4 0x1420bbbe0
namespace f4m_1420bbbe0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420bbbe0() {
}
}   // namespace f4m_1420bbbe0

// @f4 0x1420bbbf0
namespace f4m_1420bbbf0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420bbbf0() {
}
}   // namespace f4m_1420bbbf0

// @f4 0x1420bbc00
namespace f4m_1420bbc00 {
// Empty stub: returns immediately without touching any state.
void FUN_1420bbc00() {
}
}   // namespace f4m_1420bbc00

// @f4 0x1420bbc10
namespace f4m_1420bbc10 {
// Empty stub: returns immediately without touching any state.
void FUN_1420bbc10() {
}
}   // namespace f4m_1420bbc10

// @f4 0x1420bbc20
namespace f4m_1420bbc20 {
// Empty stub: returns immediately without touching any state.
void FUN_1420bbc20() {
}
}   // namespace f4m_1420bbc20

// @f4 0x1420bbc40
namespace f4m_1420bbc40 {
// Empty stub: returns immediately without touching any state.
void FUN_1420bbc40() {
}
}   // namespace f4m_1420bbc40

// @f4 0x1420bbc50
namespace f4m_1420bbc50 {
// Empty stub: returns immediately without touching any state.
void FUN_1420bbc50() {
}
}   // namespace f4m_1420bbc50

// @f4 0x1420bbc60
namespace f4m_1420bbc60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object3* vf14(void*, int, void*);
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x88];
    void* mb0;
    uint8_t padb8[0x60];
    void* m118;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    uint8_t pad20[0xb8];
    void* md8;
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_142eb2e00[];
extern unsigned char DAT_142eb31b0[];
void* FUN_14210ecb0(void*);
void* FUN_142203d50(Object3*, void*, void*, int, void*);
void* FUN_1422040a0(Object3*);
void FUN_142209df0(void*, int);

void FUN_1420bbc60(Object2* apArg1, int apArg2)
{
    Object3* value6;
    {
        int tmp;
        int tmp2;
        tmp = 0x142;
        Object3* result = (Object3*)(DAT_146577eb0->vf14(apArg1, 0xe0, &tmp));
        if (result != 0)
        {
            void* value2 = apArg1->m20;
            void* value3 = apArg1->mb0;
            tmp2 = 0;
            FUN_142203d50(result, value3, value2, 0, &tmp2);
            result->m0 = DAT_142eb2e00;
            result->m18 = DAT_142eb31b0;
            (&result->md8)[0] = 0;
            value6 = result;
        }
        else
        {
            value6 = 0;
        }
    }
    if (apArg1->m118 != 0)
    {
        FUN_14210ecb0(apArg1->m118);
    }
    apArg1->m118 = value6;
    FUN_1422040a0(value6);
    FUN_142209df0(apArg1, apArg2);
}
}   // namespace f4m_1420bbc60

// @f4 0x1420bbd30
namespace f4m_1420bbd30 {
extern "C" void FUN_14210ecb0(void*);
extern "C" void FUN_142220130(void*, const void*, void*);
extern "C" unsigned __int64 DAT_146577eb0;

struct WeakPtrProxy {
    int refCount;
    int pad;
    void* pObject;
};

struct FocusGroupDescr {
    char pad[0x28];
    WeakPtrProxy* pLastFocusedProxy;
    char pad2[0x30];
};

struct MovieImpl {
    char pad_0000[0x2950];
    FocusGroupDescr FocusGroups[16];
    unsigned int FocusGroupsCnt;
    uint8_t FocusGroupIndexes[16];
};

struct DisplayObject {
    char pad_00[0x8];
    volatile int refCount;
    char pad_0c[0x61];
    uint8_t avmObjOffset;
};

struct AvmInteractiveObjBase;
struct AvmDisplayObjContainerBase;

struct AvmDisplayObj {
    void* (__fastcall *dtr)(AvmDisplayObj*);
    AvmInteractiveObjBase* (__fastcall *ToAvmInteractiveObjBase)(AvmDisplayObj*);
    void* pad_10;
    void* pad_18;
    void* pad_20;
    AvmDisplayObjContainerBase* (__fastcall *ToAvmDispContainerBase)(AvmDisplayObj*);
};

struct AvmInteractiveObj {
    AvmDisplayObj* vtbl;
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
};

struct MemoryHeap {
    struct Vtbl {
        char pad[0x60];
        void (__fastcall *Free)(MemoryHeap* heap, void* ptr);
    };
    Vtbl* vtbl;
};

namespace Scaleform {
    namespace GFx {
        struct InteractiveObject;

        struct EventId {
            char pad[0x11];
            char controllerIndex;
        };

        namespace AS3 {
            class MovieRoot {
            public:
                char pad_00[0x118];
                DisplayObject* pStage;

                // src: PC_PDB_2019 0x1420bbd30
                virtual void OnKeyDown(InteractiveObject* pmovie, const EventId& evt, int keyMask);
            };
        }
    }
}

// src: PC_PDB_2019 0x1420bbd30
void Scaleform::GFx::AS3::MovieRoot::OnKeyDown(Scaleform::GFx::InteractiveObject* pmovie, const Scaleform::GFx::EventId& evt, int keyMask)
{
    (void)pmovie;
    void* target = nullptr;
    DisplayObject* focused = nullptr;

    MovieImpl* movieImpl = *(MovieImpl**)((char*)this - 0x28);
    unsigned int controllerIndex = (unsigned int)(signed char)evt.controllerIndex;
    uint8_t focusGroupIndex = movieImpl->FocusGroupIndexes[controllerIndex];
    FocusGroupDescr* focusGroup = &movieImpl->FocusGroups[focusGroupIndex];

    WeakPtrProxy* proxy = focusGroup->pLastFocusedProxy;
    if (proxy != nullptr)
    {
        if (proxy->pObject != nullptr)
        {
            focused = (DisplayObject*)proxy->pObject;
            int count = focused->refCount;
            if (count == 0)
            {
                focused = nullptr;
            }
            else
            {
                focused->refCount = count + 1;
                ++focused->refCount;
                FUN_14210ecb0(focused);
            }
        }
        else
        {
            if (--proxy->refCount == 0)
            {
                MemoryHeap* heap = *(MemoryHeap**)&DAT_146577eb0;
                heap->vtbl->Free(heap, proxy);
            }
            focusGroup->pLastFocusedProxy = nullptr;
        }
    }

    MovieImpl* reloadedImpl = *(MovieImpl**)((char*)this - 0x28);
    unsigned int reloadedControllerIndex = (unsigned int)(signed char)evt.controllerIndex;
    uint8_t reloadedIndex = reloadedImpl->FocusGroupIndexes[reloadedControllerIndex];
    if ((keyMask & (1 << reloadedIndex)) == 0)
    {
        if (focused != nullptr)
        {
            AvmDisplayObj** avmObj = (AvmDisplayObj**)((char*)focused + (size_t)focused->avmObjOffset * 4);
            AvmInteractiveObjBase* baseObj = (*avmObj)->ToAvmInteractiveObjBase((AvmDisplayObj*)avmObj);
            if (baseObj != nullptr)
            {
                target = (char*)baseObj - 0x38;
            }
        }
        else
        {
            DisplayObject* stage = this->pStage;
            if (stage != nullptr)
            {
                AvmDisplayObj** avmObj = (AvmDisplayObj**)((char*)stage + (size_t)stage->avmObjOffset * 4);
                AvmDisplayObjContainerBase* baseObj = (*avmObj)->ToAvmDispContainerBase((AvmDisplayObj*)avmObj);
                if (baseObj != nullptr)
                {
                    target = (char*)baseObj - 0x48;
                }
            }
        }

        AvmInteractiveObj* avmDisplay = (AvmInteractiveObj*)target;
        void* dispatcher = avmDisplay->pAS3RawPtr;
        if (dispatcher == nullptr)
        {
            dispatcher = avmDisplay->pAS3CollectiblePtr;
        }
        if (((uintptr_t)dispatcher & 1) != 0)
        {
            dispatcher = (char*)dispatcher - 1;
        }
        if (dispatcher != nullptr)
        {
            FUN_142220130(dispatcher, &evt, focused);
        }
    }

    if (focused != nullptr)
    {
        FUN_14210ecb0(focused);
    }
}
}   // namespace f4m_1420bbd30

// @f4 0x1420bbe70
namespace f4m_1420bbe70 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420bbe70()
{
    return false;
}
}   // namespace f4m_1420bbe70

// @f4 0x1420bbe80
namespace f4m_1420bbe80 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420bbe80()
{
    return false;
}
}   // namespace f4m_1420bbe80

// @f4 0x1420bbe90
namespace f4m_1420bbe90 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420bbe90()
{
    return false;
}
}   // namespace f4m_1420bbe90

// @f4 0x1420bbea0
namespace f4m_1420bbea0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420bbea0()
{
    return false;
}
}   // namespace f4m_1420bbea0

// @f4 0x1420bbec0
namespace f4m_1420bbec0 {
namespace Scaleform {
namespace GFx {

class EventId;
class DisplayObject;

namespace AS3 {
namespace Instances {
namespace fl_events {

class EventDispatcher
{
public:
    bool Dispatch(const EventId& e, DisplayObject* target);
};

}
}

struct AvmDisplayObj
{
    uintptr_t pAS3RawPtr;
    uintptr_t pAS3CollectiblePtr;
    DisplayObject* pDispObj;

    bool HasAS3Obj() const
    {
        return (pAS3CollectiblePtr != 0) || (pAS3RawPtr != 0);
    }

    Instances::fl_events::EventDispatcher* GetAS3Obj() const
    {
        uintptr_t p = pAS3CollectiblePtr ? pAS3CollectiblePtr : pAS3RawPtr;
        if (p & 1)
        {
            --p;
        }
        return reinterpret_cast<Instances::fl_events::EventDispatcher*>(p);
    }
};

class AvmTextField
{
public:
    virtual bool OnKeyEvent(const EventId& e, int* keyState);
};

}
}
}

// src: PC_PDB_2019 0x1420bbec0
bool Scaleform::GFx::AS3::AvmTextField::OnKeyEvent(const Scaleform::GFx::EventId& e, int*)
{
    const AvmDisplayObj* obj = reinterpret_cast<const AvmDisplayObj*>(reinterpret_cast<const uint8_t*>(this) - 0x30);
    if (obj->HasAS3Obj())
    {
        DisplayObject* dispObj = obj->pDispObj;
        obj->GetAS3Obj()->Dispatch(e, dispObj);
    }
    return false;
}
}   // namespace f4m_1420bbec0

// @f4 0x1420bbf10
namespace f4m_1420bbf10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
};


void FUN_1420bbf10(Object* apArg1)
{
    apArg1->vf72();
}
}   // namespace f4m_1420bbf10

// @f4 0x1420bbf20
namespace f4m_1420bbf20 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void FUN_14210ecb0(void*);
extern "C" void FUN_142220130(void*, const void*, void*);
extern "C" unsigned __int64 DAT_146577eb0;

struct WeakPtrProxy {
    int refCount;
    int pad;
    void* pObject;
};

struct FocusGroupDescr {
    char pad[0x28];
    WeakPtrProxy* pLastFocusedProxy;
    char pad2[0x30];
};

struct MovieImpl {
    char pad_0000[0x2950];
    FocusGroupDescr FocusGroups[16];
    unsigned int FocusGroupsCnt;
    uint8_t FocusGroupIndexes[16];
};

struct DisplayObject {
    char pad_00[0x8];
    volatile int refCount;
    char pad_0c[0x61];
    uint8_t avmObjOffset;
};

struct AvmInteractiveObjBase;
struct AvmDisplayObjContainerBase;

struct AvmDisplayObj {
    void* (__fastcall *dtr)(AvmDisplayObj*);
    AvmInteractiveObjBase* (__fastcall *ToAvmInteractiveObjBase)(AvmDisplayObj*);
    void* pad_10;
    void* pad_18;
    void* pad_20;
    AvmDisplayObjContainerBase* (__fastcall *ToAvmDispContainerBase)(AvmDisplayObj*);
};

struct AvmInteractiveObj {
    AvmDisplayObj* vtbl;
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
};

struct MemoryHeap {
    struct Vtbl {
        char pad[0x60];
        void (__fastcall *Free)(MemoryHeap* heap, void* ptr);
    };
    Vtbl* vtbl;
};

namespace Scaleform {
    namespace GFx {
        struct InteractiveObject;

        struct EventId {
            char pad[0x11];
            char controllerIndex;
        };

        namespace AS3 {
            class MovieRoot {
            public:
                char pad_00[0x118];
                DisplayObject* pStage;

                // src: PC_PDB_2019 0x1420bbf20
                virtual void FUN_1420bbf20(InteractiveObject* pmovie, const EventId& evt, int keyMask);
            };
        }
    }
}

// src: PC_PDB_2019 0x1420bbf20
void Scaleform::GFx::AS3::MovieRoot::FUN_1420bbf20(Scaleform::GFx::InteractiveObject* pmovie, const Scaleform::GFx::EventId& evt, int keyMask)
{
    (void)pmovie;
    void* target = nullptr;
    DisplayObject* focused = nullptr;

    MovieImpl* movieImpl = *(MovieImpl**)((char*)this - 0x28);
    unsigned int controllerIndex = (unsigned int)(signed char)evt.controllerIndex;
    uint8_t focusGroupIndex = movieImpl->FocusGroupIndexes[controllerIndex];
    FocusGroupDescr* focusGroup = &movieImpl->FocusGroups[focusGroupIndex];

    WeakPtrProxy* proxy = focusGroup->pLastFocusedProxy;
    if (proxy != nullptr)
    {
        if (proxy->pObject != nullptr)
        {
            focused = (DisplayObject*)proxy->pObject;
            int count = focused->refCount;
            if (count == 0)
            {
                focused = nullptr;
            }
            else
            {
                focused->refCount = count + 1;
                ++focused->refCount;
                FUN_14210ecb0(focused);
            }
        }
        else
        {
            if (--proxy->refCount == 0)
            {
                MemoryHeap* heap = *(MemoryHeap**)&DAT_146577eb0;
                heap->vtbl->Free(heap, proxy);
            }
            focusGroup->pLastFocusedProxy = nullptr;
        }
    }

    MovieImpl* reloadedImpl = *(MovieImpl**)((char*)this - 0x28);
    unsigned int reloadedControllerIndex = (unsigned int)(signed char)evt.controllerIndex;
    uint8_t reloadedIndex = reloadedImpl->FocusGroupIndexes[reloadedControllerIndex];
    if ((keyMask & (1 << reloadedIndex)) == 0)
    {
        if (focused != nullptr)
        {
            AvmDisplayObj** avmObj = (AvmDisplayObj**)((char*)focused + (size_t)focused->avmObjOffset * 4);
            AvmInteractiveObjBase* baseObj = (*avmObj)->ToAvmInteractiveObjBase((AvmDisplayObj*)avmObj);
            if (baseObj != nullptr)
            {
                target = (char*)baseObj - 0x38;
            }
        }
        else
        {
            DisplayObject* stage = this->pStage;
            if (stage != nullptr)
            {
                AvmDisplayObj** avmObj = (AvmDisplayObj**)((char*)stage + (size_t)stage->avmObjOffset * 4);
                AvmDisplayObjContainerBase* baseObj = (*avmObj)->ToAvmDispContainerBase((AvmDisplayObj*)avmObj);
                if (baseObj != nullptr)
                {
                    target = (char*)baseObj - 0x48;
                }
            }
        }

        AvmInteractiveObj* avmDisplay = (AvmInteractiveObj*)target;
        void* dispatcher = avmDisplay->pAS3RawPtr;
        if (dispatcher == nullptr)
        {
            dispatcher = avmDisplay->pAS3CollectiblePtr;
        }
        if (((uintptr_t)dispatcher & 1) != 0)
        {
            dispatcher = (char*)dispatcher - 1;
        }
        if (dispatcher != nullptr)
        {
            FUN_142220130(dispatcher, &evt, focused);
        }
    }

    if (focused != nullptr)
    {
        FUN_14210ecb0(focused);
    }
}
}   // namespace f4m_1420bbf20
