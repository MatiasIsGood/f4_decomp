// src/f4staging/f4blk_141450000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141458a60
namespace f4m_141458a60 {
struct FuncBase_141458a60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_141458a60 {
    ~SmallBufGuard_141458a60() {}
};

struct ScrapFunc_141458a60 {
    void* storage[3];
    FuncBase_141458a60* impl;

    ScrapFunc_141458a60() : impl(0) {}
    ScrapFunc_141458a60(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_141458a60() : SmallBufGuard_141458a60());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_141458a60*>(storage);
    }
    ~ScrapFunc_141458a60() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141458a60*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf400;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_141458a60 {
    uint32_t prev;
    MemoryContextTracker_141458a60(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_141458a60() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_141458a60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_141458a60 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141458a60 {
    CallbackObj_141458a60* ptr;
    SmartPtr_141458a60() : ptr(0) {}
    ~SmartPtr_141458a60() {
        CallbackObj_141458a60* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141458a60 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_141458a60 {
    Form_141458a60* form;
};

struct BasicEventHandler_141458a60 {
    uint8_t pad00[0x1f8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141458a60* handlePolicy;

    uint32_t ProcessEvent(const Event_141458a60& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141458a60
uint32_t BasicEventHandler_141458a60::ProcessEvent(const Event_141458a60& ev, void* source) {
    (void)source;
    MemoryContextTracker_141458a60 tracker(0x12);
    Form_141458a60* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141458a60 filterFunc;
    ScrapFunc_141458a60 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_141458a60 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf400, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141458a60

// @f4 0x141458b90
namespace f4m_141458b90 {
struct FuncBase_141458b90 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_141458b90 {
    ~SmallBufGuard_141458b90() {}
};

struct ScrapFunc_141458b90 {
    void* storage[3];
    FuncBase_141458b90* impl;

    ScrapFunc_141458b90() : impl(0) {}
    ScrapFunc_141458b90(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_141458b90() : SmallBufGuard_141458b90());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_141458b90*>(storage);
    }
    ~ScrapFunc_141458b90() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141458b90*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf440;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_141458b90 {
    uint32_t prev;
    MemoryContextTracker_141458b90(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_141458b90() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_141458b90 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_141458b90 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141458b90 {
    CallbackObj_141458b90* ptr;
    SmartPtr_141458b90() : ptr(0) {}
    ~SmartPtr_141458b90() {
        CallbackObj_141458b90* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141458b90 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_141458b90 {
    Form_141458b90* form;
};

struct BasicEventHandler_141458b90 {
    uint8_t pad00[0x1f0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141458b90* handlePolicy;

    uint32_t ProcessEvent(const Event_141458b90& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141458b90
uint32_t BasicEventHandler_141458b90::ProcessEvent(const Event_141458b90& ev, void* source) {
    (void)source;
    MemoryContextTracker_141458b90 tracker(0x12);
    Form_141458b90* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141458b90 filterFunc;
    ScrapFunc_141458b90 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_141458b90 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf440, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141458b90

// @f4 0x141458e40
namespace f4m_141458e40 {
struct FuncBase_141458e40 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_141458e40 {
    void* storage[3];
    FuncBase_141458e40* impl;

    ScrapFunc_141458e40() : impl(0) {}
    ~ScrapFunc_141458e40() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141458e40*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_141458e40 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_141458e40;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145aa4388;
    extern void* DAT_145adf448;
    extern SingleArg_141458e40* FUN_1412c5840(SingleArg_141458e40* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_141458e40 FUN_14130d210(SingleArg_141458e40* arg);

// src: reasoned name
struct MemoryContextTracker_141458e40 {
    uint32_t prev;
    MemoryContextTracker_141458e40(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_141458e40() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_141458e40 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_141458e40 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_141458e40() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_141458e40* rc = reinterpret_cast<RefTarget_141458e40*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_141458e40 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141458e40 {
    CallbackObj_141458e40* ptr;
    SmartPtr_141458e40() : ptr(0) {}
    ~SmartPtr_141458e40() {
        CallbackObj_141458e40* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141458e40 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler_141458e40 {
    uint8_t pad00[0x1e8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141458e40* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141458e40
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x141458e40
uint32_t BasicEventHandler_141458e40::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker_141458e40 tracker(0x12);
    Form_141458e40* obj = static_cast<Form_141458e40*>(DAT_145aa4388);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141458e40 filterFunc;
    SingleArg_141458e40 arg;
    ScrapFunc_141458e40 argFunc = FUN_14130d210(FUN_1412c5840(&arg, ev, ivm));
    SmartPtr_141458e40 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf448, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141458e40
