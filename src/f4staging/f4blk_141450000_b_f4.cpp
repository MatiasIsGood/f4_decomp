// src/f4staging/f4blk_141450000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <memory>
#include <new>

// @f4 0x14145b020
namespace f4m_14145b020 {
struct FuncBase_14145b020 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145b020 {
    void* storage[3];
    FuncBase_14145b020* impl;

    ScrapFunc_14145b020() : impl(0) {}
    ~ScrapFunc_14145b020() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b020*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145b020 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145b020;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf378;
    extern SingleArg_14145b020* FUN_1412c5950(SingleArg_14145b020* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_14145b020 FUN_14130d100(SingleArg_14145b020* arg);

// src: reasoned name
struct MemoryContextTracker_14145b020 {
    uint32_t prev;
    MemoryContextTracker_14145b020(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145b020() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145b020 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145b020 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145b020() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145b020* rc = reinterpret_cast<RefTarget_14145b020*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145b020 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b020 {
    CallbackObj_14145b020* ptr;
    SmartPtr_14145b020() : ptr(0) {}
    ~SmartPtr_14145b020() {
        CallbackObj_14145b020* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b020 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b020 {
    Form_14145b020* form;
    void* arg;
};
struct BasicEventHandler_14145b020 {
    uint8_t pad00[0x128];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b020* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145b020
    uint32_t ProcessEvent(const Event_14145b020& ev, void* source);
};

// src: PC_PDB_2019 0x14145b020
uint32_t BasicEventHandler_14145b020::ProcessEvent(const Event_14145b020& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b020 tracker(0x12);
    Form_14145b020* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b020 filterFunc;
    SingleArg_14145b020 arg;
    ScrapFunc_14145b020 argFunc = FUN_14130d100(FUN_1412c5950(&arg, &ev.arg, ivm));
    SmartPtr_14145b020 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf378, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b020

// @f4 0x14145b310
namespace f4m_14145b310 {
struct FuncBase_14145b310 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145b310 {
    ~SmallBufGuard_14145b310() {}
};

struct ScrapFunc_14145b310 {
    void* storage[3];
    FuncBase_14145b310* impl;

    ScrapFunc_14145b310() : impl(0) {}
    ScrapFunc_14145b310(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145b310() : SmallBufGuard_14145b310());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145b310*>(storage);
    }
    ~ScrapFunc_14145b310() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b310*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf3a8;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145b310 {
    uint32_t prev;
    MemoryContextTracker_14145b310(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145b310() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145b310 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145b310 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b310 {
    CallbackObj_14145b310* ptr;
    SmartPtr_14145b310() : ptr(0) {}
    ~SmartPtr_14145b310() {
        CallbackObj_14145b310* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b310 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b310 {
    Form_14145b310* form;
};

struct BasicEventHandler_14145b310 {
    uint8_t pad00[0x118];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b310* handlePolicy;

    uint32_t ProcessEvent(const Event_14145b310& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b310
uint32_t BasicEventHandler_14145b310::ProcessEvent(const Event_14145b310& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b310 tracker(0x12);
    Form_14145b310* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b310 filterFunc;
    ScrapFunc_14145b310 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145b310 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf3a8, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b310

// @f4 0x14145b440
namespace f4m_14145b440 {
struct FuncBase_14145b440 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145b440 {
    ~SmallBufGuard_14145b440() {}
};

struct ScrapFunc_14145b440 {
    void* storage[3];
    FuncBase_14145b440* impl;

    ScrapFunc_14145b440() : impl(0) {}
    ScrapFunc_14145b440(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145b440() : SmallBufGuard_14145b440());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145b440*>(storage);
    }
    ~ScrapFunc_14145b440() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b440*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf3b0;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145b440 {
    uint32_t prev;
    MemoryContextTracker_14145b440(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145b440() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145b440 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145b440 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b440 {
    CallbackObj_14145b440* ptr;
    SmartPtr_14145b440() : ptr(0) {}
    ~SmartPtr_14145b440() {
        CallbackObj_14145b440* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b440 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b440 {
    Form_14145b440* form;
};

struct BasicEventHandler_14145b440 {
    uint8_t pad00[0x110];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b440* handlePolicy;

    uint32_t ProcessEvent(const Event_14145b440& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b440
uint32_t BasicEventHandler_14145b440::ProcessEvent(const Event_14145b440& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b440 tracker(0x12);
    Form_14145b440* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b440 filterFunc;
    ScrapFunc_14145b440 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145b440 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf3b0, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b440

// @f4 0x14145b570
namespace f4m_14145b570 {
struct FuncBase_14145b570 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145b570 {
    ~SmallBufGuard_14145b570() {}
};

struct ScrapFunc_14145b570 {
    void* storage[3];
    FuncBase_14145b570* impl;

    ScrapFunc_14145b570() : impl(0) {}
    ScrapFunc_14145b570(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145b570() : SmallBufGuard_14145b570());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145b570*>(storage);
    }
    ~ScrapFunc_14145b570() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b570*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf3b8;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145b570 {
    uint32_t prev;
    MemoryContextTracker_14145b570(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145b570() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145b570 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145b570 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b570 {
    CallbackObj_14145b570* ptr;
    SmartPtr_14145b570() : ptr(0) {}
    ~SmartPtr_14145b570() {
        CallbackObj_14145b570* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b570 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b570 {
    Form_14145b570* form;
};

struct BasicEventHandler_14145b570 {
    uint8_t pad00[0x108];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b570* handlePolicy;

    uint32_t ProcessEvent(const Event_14145b570& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b570
uint32_t BasicEventHandler_14145b570::ProcessEvent(const Event_14145b570& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b570 tracker(0x12);
    Form_14145b570* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b570 filterFunc;
    ScrapFunc_14145b570 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145b570 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf3b8, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b570

// @f4 0x14145b6a0
namespace f4m_14145b6a0 {
struct FuncBase_14145b6a0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145b6a0 {
    ~SmallBufGuard_14145b6a0() {}
};

struct ScrapFunc_14145b6a0 {
    void* storage[3];
    FuncBase_14145b6a0* impl;

    ScrapFunc_14145b6a0() : impl(0) {}
    ScrapFunc_14145b6a0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145b6a0() : SmallBufGuard_14145b6a0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145b6a0*>(storage);
    }
    ~ScrapFunc_14145b6a0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b6a0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf3c0;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145b6a0 {
    uint32_t prev;
    MemoryContextTracker_14145b6a0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145b6a0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145b6a0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145b6a0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b6a0 {
    CallbackObj_14145b6a0* ptr;
    SmartPtr_14145b6a0() : ptr(0) {}
    ~SmartPtr_14145b6a0() {
        CallbackObj_14145b6a0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b6a0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b6a0 {
    Form_14145b6a0* form;
};

struct BasicEventHandler_14145b6a0 {
    uint8_t pad00[0x100];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b6a0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145b6a0& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b6a0
uint32_t BasicEventHandler_14145b6a0::ProcessEvent(const Event_14145b6a0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b6a0 tracker(0x12);
    Form_14145b6a0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b6a0 filterFunc;
    ScrapFunc_14145b6a0 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145b6a0 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf3c0, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b6a0

// @f4 0x14145b7d0
namespace f4m_14145b7d0 {
struct FuncBase_14145b7d0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145b7d0 {
    void* storage[3];
    FuncBase_14145b7d0* impl;

    ScrapFunc_14145b7d0() : impl(0) {}
    ~ScrapFunc_14145b7d0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b7d0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145b7d0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145b7d0;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf3c8;
    extern SingleArg_14145b7d0* FUN_1412c5840(SingleArg_14145b7d0* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_14145b7d0 FUN_14130d210(SingleArg_14145b7d0* arg);

// src: reasoned name
struct MemoryContextTracker_14145b7d0 {
    uint32_t prev;
    MemoryContextTracker_14145b7d0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145b7d0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145b7d0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145b7d0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145b7d0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145b7d0* rc = reinterpret_cast<RefTarget_14145b7d0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145b7d0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b7d0 {
    CallbackObj_14145b7d0* ptr;
    SmartPtr_14145b7d0() : ptr(0) {}
    ~SmartPtr_14145b7d0() {
        CallbackObj_14145b7d0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b7d0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b7d0 {
    Form_14145b7d0* form;
    void* arg;
};
struct BasicEventHandler_14145b7d0 {
    uint8_t pad00[0xf8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b7d0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145b7d0
    uint32_t ProcessEvent(const Event_14145b7d0& ev, void* source);
};

// src: PC_PDB_2019 0x14145b7d0
uint32_t BasicEventHandler_14145b7d0::ProcessEvent(const Event_14145b7d0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b7d0 tracker(0x12);
    Form_14145b7d0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b7d0 filterFunc;
    SingleArg_14145b7d0 arg;
    ScrapFunc_14145b7d0 argFunc = FUN_14130d210(FUN_1412c5840(&arg, &ev.arg, ivm));
    SmartPtr_14145b7d0 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf3c8, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b7d0

// @f4 0x14145b940
namespace f4m_14145b940 {
struct FuncBase_14145b940 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145b940 {
    void* storage[3];
    FuncBase_14145b940* impl;

    ScrapFunc_14145b940() : impl(0) {}
    ~ScrapFunc_14145b940() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b940*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145b940 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145b940;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint64_t DAT_145adf4d0;
    extern uint64_t DAT_145adf3d0;
    extern void FUN_1412e3de0(void* policy);
    extern SingleArg_14145b940* FUN_1412c5840(SingleArg_14145b940* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc_14145b940 FUN_14130d210(SingleArg_14145b940* arg);

struct MemoryContextTracker_14145b940 {
    uint32_t prev;
    MemoryContextTracker_14145b940(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145b940() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145b940 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145b940 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145b940() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145b940* rc = reinterpret_cast<RefTarget_14145b940*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145b940 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b940 {
    CallbackObj_14145b940* ptr;
    SmartPtr_14145b940() : ptr(0) {}
    ~SmartPtr_14145b940() {
        CallbackObj_14145b940* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Form_14145b940 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b940 {
    Form_14145b940* form;
    void* arg;
    uint32_t evType;
};

struct BasicEventHandler_14145b940 {
    uint8_t pad00[0xf0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b940* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const Event_14145b940& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler_14145b940::ProcessEvent(const Event_14145b940& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b940 tracker(0x12);
    {
        Form_14145b940* obj = ev.form;
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc_14145b940 filterFunc;
        SingleArg_14145b940 arg;
        ScrapFunc_14145b940 argFunc = FUN_14130d210(FUN_1412c5840(&arg, &ev.arg, ivm));
        SmartPtr_14145b940 callback;
        const uint64_t* evName = (ev.evType == 0) ? &DAT_145adf4d0 : &DAT_145adf3d0;
        FUN_141374fb0(vm, handle, evName, &argFunc, &filterFunc, &callback);
    }
    if (ev.evType == 1) {
        FUN_1412e3de0(handlePolicy);
    }
    return 0;
}
}   // namespace f4m_14145b940

// @f4 0x14145bad0
namespace f4m_14145bad0 {
struct FuncBase_14145bad0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145bad0 {
    ~SmallBufGuard_14145bad0() {}
};

struct ScrapFunc_14145bad0 {
    void* storage[3];
    FuncBase_14145bad0* impl;

    ScrapFunc_14145bad0() : impl(0) {}
    ScrapFunc_14145bad0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145bad0() : SmallBufGuard_14145bad0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145bad0*>(storage);
    }
    ~ScrapFunc_14145bad0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145bad0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf4b8;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern void* DAT_145adf3d8;
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145bad0 {
    uint32_t prev;
    MemoryContextTracker_14145bad0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145bad0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145bad0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145bad0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145bad0 {
    CallbackObj_14145bad0* ptr;
    SmartPtr_14145bad0() : ptr(0) {}
    ~SmartPtr_14145bad0() {
        CallbackObj_14145bad0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145bad0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145bad0 {
    Form_14145bad0* form;
    uint8_t flag;
};

struct BasicEventHandler_14145bad0 {
    uint8_t pad00[0xe8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145bad0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145bad0& ev, void* source);
};

// Dispatches a conditional Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145bad0
uint32_t BasicEventHandler_14145bad0::ProcessEvent(const Event_14145bad0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145bad0 tracker(0x12);
    Form_14145bad0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    const void* evName = ev.flag ? &DAT_145adf3d8 : &DAT_145adf4b8;
    ScrapFunc_14145bad0 filterFunc;
    ScrapFunc_14145bad0 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145bad0 callback;
    FUN_141374fb0(vm, handle, evName, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145bad0

// @f4 0x14145bda0
namespace f4m_14145bda0 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct TESLimbCrippleEvent {
  TESForm *pActor;
  void *pLimbValue;
  unsigned char eLimb;
  bool bCrippled;
};

struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~ScriptContext() { DAT_146a8c9c0 = previous; }
};

class ScrapHeap;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(void *, int *);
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
extern FunctionMethods DAT_142db5278;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <> class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

namespace GameScript {
class BasicEventHandler;
}
struct CrippleCaptures {
  const TESLimbCrippleEvent *pEvt;
  GameScript::BasicEventHandler *pHandler;
};
static inline FunctionMethods *tableOf(const CrippleCaptures &) { return &DAT_142db5278; }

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
    Implementation(Fn &fn, const Alloc &alloc) : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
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
  template <class Fn, class A> BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) { reset(fn, alloc); }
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
  BSTThreadScrapFunction(const Fn &fn) : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
};
}  // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class BSTSmartPointer;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)> Arguments;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object> &)> Filter;
struct Callback {
  BSScript::IStackCallbackFunctor *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    BSScript::IStackCallbackFunctor *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void FUN_141374fb0(const GameVM *, VMHandle, const BSFixedString &, const Arguments &, const Filter &,
                          const Callback &);
extern BSFixedString DAT_145adf418, DAT_145adf368;

struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[0x118];
};
struct LaterEventSinks {
  virtual ~LaterEventSinks();
  char sinks[0xc0];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<TESLimbCrippleEvent>,
                          public LaterEventSinks {
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  void *pVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const TESLimbCrippleEvent &arEvt,
                                            BSTEventSource<TESLimbCrippleEvent> *);
};

// src: PC_PDB_2019 0x14145bda0
BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESLimbCrippleEvent &arEvt,
                                                     BSTEventSource<TESLimbCrippleEvent> *) {
  ScriptContext context;
  VMHandle handle = rHandlePolicy.GetHandle(arEvt.pActor->formType, arEvt.pActor);
  {
    Filter filter;
    CrippleCaptures captures = {&arEvt, this};
    Arguments args(captures);
    FUN_141374fb0(&rGameVM, handle, arEvt.bCrippled ? DAT_145adf418 : DAT_145adf368, args, filter, Callback());
  }
  return kContinue;
}
}  // namespace GameScript
}   // namespace f4m_14145bda0

// @f4 0x14145bf30
namespace f4m_14145bf30 {
struct FuncBase_14145bf30 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145bf30 {
    ~SmallBufGuard_14145bf30() {}
};

struct ScrapFunc_14145bf30 {
    void* storage[3];
    FuncBase_14145bf30* impl;

    ScrapFunc_14145bf30() : impl(0) {}
    ScrapFunc_14145bf30(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145bf30() : SmallBufGuard_14145bf30());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145bf30*>(storage);
    }
    ~ScrapFunc_14145bf30() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145bf30*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf468;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
    extern void* DAT_145aa4388;
}

struct MemoryContextTracker_14145bf30 {
    uint32_t prev;
    MemoryContextTracker_14145bf30(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145bf30() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145bf30 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145bf30 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145bf30 {
    CallbackObj_14145bf30* ptr;
    SmartPtr_14145bf30() : ptr(0) {}
    ~SmartPtr_14145bf30() {
        CallbackObj_14145bf30* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145bf30 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145bf30 {
    Form_14145bf30* form;
};

struct BasicEventHandler_14145bf30 {
    uint8_t pad00[0xd0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145bf30* handlePolicy;

    uint32_t ProcessEvent(const Event_14145bf30& ev, void* source);
};

// Dispatches a player Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145bf30
uint32_t BasicEventHandler_14145bf30::ProcessEvent(const Event_14145bf30& ev, void* source) {
    (void)source;
    (void)ev;
    MemoryContextTracker_14145bf30 tracker(0x12);
    Form_14145bf30* obj = static_cast<Form_14145bf30*>(DAT_145aa4388);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145bf30 filterFunc;
    ScrapFunc_14145bf30 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145bf30 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf468, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145bf30
