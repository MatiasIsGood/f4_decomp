// src/f4staging/f4blk_141450000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <functional>

// @f4 0x1414592b0
namespace f4m_1414592b0 {
struct FuncBase_1414592b0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_1414592b0 {
    void* storage[3];
    FuncBase_1414592b0* impl;

    ScrapFunc_1414592b0() : impl(0) {}
    ~ScrapFunc_1414592b0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_1414592b0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_1414592b0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_1414592b0;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145aa4388;
    extern void* DAT_145adf460;
    extern SingleArg_1414592b0* FUN_1412c5950(SingleArg_1414592b0* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_1414592b0 FUN_14130d100(SingleArg_1414592b0* arg);

// src: reasoned name
struct MemoryContextTracker_1414592b0 {
    uint32_t prev;
    MemoryContextTracker_1414592b0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_1414592b0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_1414592b0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_1414592b0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_1414592b0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_1414592b0* rc = reinterpret_cast<RefTarget_1414592b0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_1414592b0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_1414592b0 {
    CallbackObj_1414592b0* ptr;
    SmartPtr_1414592b0() : ptr(0) {}
    ~SmartPtr_1414592b0() {
        CallbackObj_1414592b0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_1414592b0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler_1414592b0 {
    uint8_t pad00[0x1d0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_1414592b0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x1414592b0
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x1414592b0
uint32_t BasicEventHandler_1414592b0::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker_1414592b0 tracker(0x12);
    Form_1414592b0* obj = static_cast<Form_1414592b0*>(DAT_145aa4388);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_1414592b0 filterFunc;
    SingleArg_1414592b0 arg;
    ScrapFunc_1414592b0 argFunc = FUN_14130d100(FUN_1412c5950(&arg, ev, ivm));
    SmartPtr_1414592b0 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf460, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_1414592b0

// @f4 0x141459720
namespace f4m_141459720 {
struct FuncBase_141459720 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_141459720 {
    ~SmallBufGuard_141459720() {}
};

struct ScrapFunc_141459720 {
    void* storage[3];
    FuncBase_141459720* impl;

    ScrapFunc_141459720() : impl(0) {}
    ScrapFunc_141459720(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_141459720() : SmallBufGuard_141459720());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_141459720*>(storage);
    }
    ~ScrapFunc_141459720() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141459720*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf480;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
    extern void* DAT_145aa4388;
}

struct MemoryContextTracker_141459720 {
    uint32_t prev;
    MemoryContextTracker_141459720(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_141459720() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_141459720 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_141459720 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141459720 {
    CallbackObj_141459720* ptr;
    SmartPtr_141459720() : ptr(0) {}
    ~SmartPtr_141459720() {
        CallbackObj_141459720* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141459720 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_141459720 {
    Form_141459720* form;
};

struct BasicEventHandler_141459720 {
    uint8_t pad00[0x1b0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141459720* handlePolicy;

    uint32_t ProcessEvent(const Event_141459720& ev, void* source);
};

// Dispatches a player Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141459720
uint32_t BasicEventHandler_141459720::ProcessEvent(const Event_141459720& ev, void* source) {
    (void)source;
    (void)ev;
    MemoryContextTracker_141459720 tracker(0x12);
    Form_141459720* obj = static_cast<Form_141459720*>(DAT_145aa4388);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141459720 filterFunc;
    ScrapFunc_141459720 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_141459720 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf480, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141459720

// @f4 0x141459860
namespace f4m_141459860 {
struct FuncBase_141459860 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_141459860 {
    void* storage[3];
    FuncBase_141459860* impl;

    ScrapFunc_141459860() : impl(0) {}
    ~ScrapFunc_141459860() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141459860*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_141459860 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_141459860;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145aa4388;
    extern void* DAT_145adf488;
    extern SingleArg_141459860* FUN_1412c5840(SingleArg_141459860* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_141459860 FUN_14130d210(SingleArg_141459860* arg);

// src: reasoned name
struct MemoryContextTracker_141459860 {
    uint32_t prev;
    MemoryContextTracker_141459860(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_141459860() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_141459860 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_141459860 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_141459860() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_141459860* rc = reinterpret_cast<RefTarget_141459860*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_141459860 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141459860 {
    CallbackObj_141459860* ptr;
    SmartPtr_141459860() : ptr(0) {}
    ~SmartPtr_141459860() {
        CallbackObj_141459860* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141459860 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler_141459860 {
    uint8_t pad00[0x1a8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141459860* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141459860
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x141459860
uint32_t BasicEventHandler_141459860::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker_141459860 tracker(0x12);
    Form_141459860* obj = static_cast<Form_141459860*>(DAT_145aa4388);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141459860 filterFunc;
    SingleArg_141459860 arg;
    ScrapFunc_141459860 argFunc = FUN_14130d210(FUN_1412c5840(&arg, ev, ivm));
    SmartPtr_141459860 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf488, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141459860

// @f4 0x1414599d0
namespace f4m_1414599d0 {
struct FuncBase_1414599d0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_1414599d0 {
    void* storage[3];
    FuncBase_1414599d0* impl;

    ScrapFunc_1414599d0() : impl(0) {}
    ~ScrapFunc_1414599d0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_1414599d0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_1414599d0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_1414599d0;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145aa4388;
    extern void* DAT_145adf4d8;
    extern SingleArg_1414599d0* FUN_1412c5840(SingleArg_1414599d0* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_1414599d0 FUN_14130d210(SingleArg_1414599d0* arg);

// src: reasoned name
struct MemoryContextTracker_1414599d0 {
    uint32_t prev;
    MemoryContextTracker_1414599d0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_1414599d0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_1414599d0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_1414599d0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_1414599d0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_1414599d0* rc = reinterpret_cast<RefTarget_1414599d0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_1414599d0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_1414599d0 {
    CallbackObj_1414599d0* ptr;
    SmartPtr_1414599d0() : ptr(0) {}
    ~SmartPtr_1414599d0() {
        CallbackObj_1414599d0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_1414599d0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler_1414599d0 {
    uint8_t pad00[0x1a0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_1414599d0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x1414599d0
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x1414599d0
uint32_t BasicEventHandler_1414599d0::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker_1414599d0 tracker(0x12);
    Form_1414599d0* obj = static_cast<Form_1414599d0*>(DAT_145aa4388);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_1414599d0 filterFunc;
    SingleArg_1414599d0 arg;
    ScrapFunc_1414599d0 argFunc = FUN_14130d210(FUN_1412c5840(&arg, ev, ivm));
    SmartPtr_1414599d0 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf4d8, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_1414599d0

// @f4 0x141459cc0
namespace f4m_141459cc0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_145adf428;

void FUN_141b0f450(MemoryManager* manager, int* state) throw();
void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment) throw();

namespace BSScript { class Variable; }

template <class T>
class BSScrapArray;

// STL allocator drawing from the calling thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;

    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() throw() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    pointer allocate(size_type count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return (pointer)FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), count * sizeof(T), __alignof(T));
    }
    void deallocate(pointer p, size_type count);
    void destroy(pointer p) { p->~T(); }
    ~BSTThreadScrapSTLAllocator() throw() {}
};

namespace GameScript
{
    template <class T>
    class SingleSimpleArgument
    {
    public:
        SingleSimpleArgument(T value, void* context) : value(value), context(context) {}
        SingleSimpleArgument(const SingleSimpleArgument& other) : value(other.value), context(other.context) {}
        bool operator()(BSScrapArray<BSScript::Variable>& args);

        T value;
        void* context;
    };
}

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ScriptArgumentFunction;

class RefCountedResult_141459cc0
{
public:
    virtual ~RefCountedResult_141459cc0() throw();

    volatile long refCount;   // 0x08
};

struct ResultPtr_141459cc0
{
    ResultPtr_141459cc0() throw() : ptr(0) {}
    ~ResultPtr_141459cc0() throw()
    {
        RefCountedResult_141459cc0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }

    RefCountedResult_141459cc0* ptr;
};


void FUN_141374fb0(void* vm, void* object, void* eventName, const ScriptArgumentFunction& args,
                   const ScriptArgumentFunction& callback, ResultPtr_141459cc0* result) throw();

class Form_141459cc0
{
public:
    uint8_t GetFormType() const { return formType; }

    char pad00[0x1a];
    uint8_t formType;   // 0x1a
};

struct Event_141459cc0
{
    Form_141459cc0* form;   // 0x00
    bool flag;              // 0x08
};

class HandlePolicy_141459cc0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void* GetObject(uint8_t type, Form_141459cc0* form) throw();
};

class BasicEventHandler_141459cc0
{
public:
    int FUN_141459cc0(const Event_141459cc0& event);

    char pad000[0x190];
    void* vm;                           // 0x190
    char pad198[0x1a0 - 0x198];
    HandlePolicy_141459cc0* policy;     // 0x1a0
    char pad1a8[0x1b0 - 0x1a8];
    void* context;                      // 0x1b0
};

// Sets the thread's memory context for the lifetime of the object.
struct ScopedMemoryContext_141459cc0
{
    explicit ScopedMemoryContext_141459cc0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141459cc0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

int BasicEventHandler_141459cc0::FUN_141459cc0(const Event_141459cc0& event)
{
    ScopedMemoryContext_141459cc0 memoryContext(0x12);
    {
        void* object = policy->GetObject(event.form->GetFormType(), event.form);
        ScriptArgumentFunction callback;
        GameScript::SingleSimpleArgument<bool> argument(event.flag, context);
        ScriptArgumentFunction args(argument, BSTThreadScrapSTLAllocator<void>());
        ResultPtr_141459cc0 result;
        FUN_141374fb0(vm, object, &DAT_145adf428, args, callback, &result);
    }
    return 0;
}
}   // namespace f4m_141459cc0

// @f4 0x141459e50
namespace f4m_141459e50 {
struct FuncBase_141459e50 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_141459e50 {
    void* storage[3];
    FuncBase_141459e50* impl;

    ScrapFunc_141459e50() : impl(0) {}
    ~ScrapFunc_141459e50() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141459e50*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_141459e50 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_141459e50;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf300;
    extern SingleArg_141459e50* FUN_1412c5840(SingleArg_141459e50* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_141459e50 FUN_14130d210(SingleArg_141459e50* arg);

// src: reasoned name
struct MemoryContextTracker_141459e50 {
    uint32_t prev;
    MemoryContextTracker_141459e50(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_141459e50() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_141459e50 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_141459e50 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_141459e50() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_141459e50* rc = reinterpret_cast<RefTarget_141459e50*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_141459e50 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141459e50 {
    CallbackObj_141459e50* ptr;
    SmartPtr_141459e50() : ptr(0) {}
    ~SmartPtr_141459e50() {
        CallbackObj_141459e50* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141459e50 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_141459e50 {
    Form_141459e50* form;
    void* arg;
};
struct BasicEventHandler_141459e50 {
    uint8_t pad00[0x180];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141459e50* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141459e50
    uint32_t ProcessEvent(const Event_141459e50& ev, void* source);
};

// src: PC_PDB_2019 0x141459e50
uint32_t BasicEventHandler_141459e50::ProcessEvent(const Event_141459e50& ev, void* source) {
    (void)source;
    MemoryContextTracker_141459e50 tracker(0x12);
    Form_141459e50* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141459e50 filterFunc;
    SingleArg_141459e50 arg;
    ScrapFunc_141459e50 argFunc = FUN_14130d210(FUN_1412c5840(&arg, &ev.arg, ivm));
    SmartPtr_141459e50 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf300, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141459e50
