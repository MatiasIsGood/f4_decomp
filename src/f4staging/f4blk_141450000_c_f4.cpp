// src/f4staging/f4blk_141450000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14145c070
namespace f4m_14145c070 {
struct FuncBase_14145c070 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145c070 {
    ~SmallBufGuard_14145c070() {}
};

struct ScrapFunc_14145c070 {
    void* storage[3];
    FuncBase_14145c070* impl;

    ScrapFunc_14145c070() : impl(0) {}
    ScrapFunc_14145c070(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145c070() : SmallBufGuard_14145c070());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145c070*>(storage);
    }
    ~ScrapFunc_14145c070() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145c070*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf3f8;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145c070 {
    uint32_t prev;
    MemoryContextTracker_14145c070(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145c070() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145c070 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145c070 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145c070 {
    CallbackObj_14145c070* ptr;
    SmartPtr_14145c070() : ptr(0) {}
    ~SmartPtr_14145c070() {
        CallbackObj_14145c070* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145c070 {
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1b[0x119];
    uint8_t cleared;
};

struct Event_14145c070 {
    Form_14145c070* form;
};

struct BasicEventHandler_14145c070 {
    uint8_t pad00[0xc8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145c070* handlePolicy;

    uint32_t ProcessEvent(const Event_14145c070& ev, void* source);
};

// Dispatches a location cleared Papyrus event when the location flag is set.
// src: PC_PDB_2019 0x14145c070
uint32_t BasicEventHandler_14145c070::ProcessEvent(const Event_14145c070& ev, void* source) {
    (void)source;
    if (ev.form->cleared != 0) {
        MemoryContextTracker_14145c070 tracker(0x12);
        Form_14145c070* obj = ev.form;
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc_14145c070 filterFunc;
        ScrapFunc_14145c070 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
        SmartPtr_14145c070 callback;
        FUN_141374fb0(vm, handle, &DAT_145adf3f8, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace f4m_14145c070

// @f4 0x14145c1c0
namespace f4m_14145c1c0 {
struct FuncBase_14145c1c0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145c1c0 {
    ~SmallBufGuard_14145c1c0() {}
};

struct ScrapFunc_14145c1c0 {
    void* storage[3];
    FuncBase_14145c1c0* impl;

    ScrapFunc_14145c1c0() : impl(0) {}
    ScrapFunc_14145c1c0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145c1c0() : SmallBufGuard_14145c1c0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145c1c0*>(storage);
    }
    ~ScrapFunc_14145c1c0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145c1c0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf408;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145c1c0 {
    uint32_t prev;
    MemoryContextTracker_14145c1c0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145c1c0() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145c1c0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145c1c0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145c1c0 {
    CallbackObj_14145c1c0* ptr;
    SmartPtr_14145c1c0() : ptr(0) {}
    ~SmartPtr_14145c1c0() {
        CallbackObj_14145c1c0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145c1c0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145c1c0 {
    Form_14145c1c0* form;
};

struct BasicEventHandler_14145c1c0 {
    uint8_t pad00[0xc0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145c1c0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145c1c0& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145c1c0
uint32_t BasicEventHandler_14145c1c0::ProcessEvent(const Event_14145c1c0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145c1c0 tracker(0x12);
    Form_14145c1c0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145c1c0 filterFunc;
    ScrapFunc_14145c1c0 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145c1c0 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf408, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145c1c0

// @f4 0x14145c750
namespace f4m_14145c750 {
struct FuncBase_14145c750 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145c750 {
    ~SmallBufGuard_14145c750() {}
};

struct ScrapFunc_14145c750 {
    void* storage[3];
    FuncBase_14145c750* impl;

    ScrapFunc_14145c750() : impl(0) {}
    ScrapFunc_14145c750(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145c750() : SmallBufGuard_14145c750());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145c750*>(storage);
    }
    ~ScrapFunc_14145c750() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145c750*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf438;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145c750 {
    uint32_t prev;
    MemoryContextTracker_14145c750(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145c750() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145c750 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145c750 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145c750 {
    CallbackObj_14145c750* ptr;
    SmartPtr_14145c750() : ptr(0) {}
    ~SmartPtr_14145c750() {
        CallbackObj_14145c750* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145c750 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145c750 {
    Form_14145c750* form;
};

struct BasicEventHandler_14145c750 {
    uint8_t pad00[0xa8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145c750* handlePolicy;

    uint32_t ProcessEvent(const Event_14145c750& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145c750
uint32_t BasicEventHandler_14145c750::ProcessEvent(const Event_14145c750& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145c750 tracker(0x12);
    Form_14145c750* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145c750 filterFunc;
    ScrapFunc_14145c750 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145c750 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf438, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145c750

// @f4 0x14145c880
namespace f4m_14145c880 {
struct FuncBase_14145c880 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145c880 {
    void* storage[3];
    FuncBase_14145c880* impl;

    ScrapFunc_14145c880() : impl(0) {}
    ~ScrapFunc_14145c880() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145c880*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145c880 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145c880;

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint64_t DAT_145adf410;
    extern uint64_t DAT_145adf330;
    extern SingleArg_14145c880* FUN_1412c5840(SingleArg_14145c880* self, const void* ev, void* ivm);
    extern void FUN_141374fb0(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc_14145c880 FUN_14130d210(SingleArg_14145c880* arg);

struct MemoryContextTracker_14145c880 {
    uint32_t prev;
    MemoryContextTracker_14145c880(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145c880() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145c880 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145c880 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145c880() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145c880* rc = reinterpret_cast<RefTarget_14145c880*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145c880 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145c880 {
    CallbackObj_14145c880* ptr;
    SmartPtr_14145c880() : ptr(0) {}
    ~SmartPtr_14145c880() {
        CallbackObj_14145c880* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Form_14145c880 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145c880 {
    Form_14145c880* form;
    void* arg;
    uint8_t bFlag;
};

struct BasicEventHandler_14145c880 {
    uint8_t pad00[0xa0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145c880* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const Event_14145c880& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler_14145c880::ProcessEvent(const Event_14145c880& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145c880 tracker(0x12);
    Form_14145c880* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145c880 filterFunc;
    SingleArg_14145c880 arg;
    ScrapFunc_14145c880 argFunc = FUN_14130d210(FUN_1412c5840(&arg, &ev.arg, ivm));
    SmartPtr_14145c880 callback;
    const uint64_t* evName = ev.bFlag ? &DAT_145adf410 : &DAT_145adf330;
    FUN_141374fb0(vm, handle, evName, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145c880

// @f4 0x14145ca00
namespace f4m_14145ca00 {
struct FuncBase_14145ca00 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145ca00 {
    ~SmallBufGuard_14145ca00() {}
};

struct ScrapFunc_14145ca00 {
    void* storage[3];
    FuncBase_14145ca00* impl;

    ScrapFunc_14145ca00() : impl(0) {}
    ScrapFunc_14145ca00(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145ca00() : SmallBufGuard_14145ca00());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145ca00*>(storage);
    }
    ~ScrapFunc_14145ca00() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145ca00*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf420;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145ca00 {
    uint32_t prev;
    MemoryContextTracker_14145ca00(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145ca00() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145ca00 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145ca00 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145ca00 {
    CallbackObj_14145ca00* ptr;
    SmartPtr_14145ca00() : ptr(0) {}
    ~SmartPtr_14145ca00() {
        CallbackObj_14145ca00* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145ca00 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145ca00 {
    Form_14145ca00* form;
};

struct BasicEventHandler_14145ca00 {
    uint8_t pad00[0x98];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145ca00* handlePolicy;

    uint32_t ProcessEvent(const Event_14145ca00& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145ca00
uint32_t BasicEventHandler_14145ca00::ProcessEvent(const Event_14145ca00& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145ca00 tracker(0x12);
    Form_14145ca00* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145ca00 filterFunc;
    ScrapFunc_14145ca00 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14145ca00 callback;
    FUN_141374fb0(vm, handle, &DAT_145adf420, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145ca00

// @f4 0x14145ce60
namespace f4m_14145ce60 {
struct FuncBase_14145ce60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145ce60 {
    ~SmallBufGuard_14145ce60() {}
};

struct ScrapFunc_14145ce60 {
    void* storage[3];
    FuncBase_14145ce60* impl;

    ScrapFunc_14145ce60() : impl(0) {}
    ScrapFunc_14145ce60(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145ce60() : SmallBufGuard_14145ce60());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145ce60*>(storage);
    }
    ~ScrapFunc_14145ce60() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145ce60*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void* DAT_145adf4c0;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct MemoryContextTracker_14145ce60 {
    uint32_t prev;
    MemoryContextTracker_14145ce60(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_14145ce60() {
        DAT_146a8c9c0 = prev;
    }
};

struct HandlePolicy_14145ce60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145ce60 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145ce60 {
    CallbackObj_14145ce60* ptr;
    SmartPtr_14145ce60() : ptr(0) {}
    ~SmartPtr_14145ce60() {
        CallbackObj_14145ce60* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct IVM_14145ce60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void OnReset(uint64_t handle) = 0;
};

struct Form_14145ce60 {
    uint8_t pad00[0x10];
    uint32_t flags;
    uint8_t pad14[6];
    uint8_t formType;
    bool IsDeleted() const { return (flags >> 5) & 1; }
};

struct Event_14145ce60 {
    Form_14145ce60* form;
};

struct BasicEventHandler_14145ce60 {
    uint8_t pad00[0x88];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145ce60* handlePolicy;
    uint8_t pad_ivm[0x8];
    IVM_14145ce60* ivm;

    uint32_t ProcessEvent(const Event_14145ce60& ev, void* source);
};

// Notifies the VM and dispatches a reset Papyrus event for non-deleted forms.
// src: PC_PDB_2019 0x14145ce60
uint32_t BasicEventHandler_14145ce60::ProcessEvent(const Event_14145ce60& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145ce60 tracker(0x12);
    Form_14145ce60* obj = ev.form;
    if (!obj->IsDeleted()) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ivm->OnReset(handle);
        ScrapFunc_14145ce60 filterFunc;
        ScrapFunc_14145ce60 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
        SmartPtr_14145ce60 callback;
        FUN_141374fb0(vm, handle, &DAT_145adf4c0, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace f4m_14145ce60

// @f4 0x14145cfc0
namespace f4m_14145cfc0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Unknown14145cfc0ContextScope {
    Unknown14145cfc0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown14145cfc0ContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The callable held by an Unknown14145cfc0Function; slot 4 destroys it.
class Unknown14145cfc0Callable {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20(bool deallocate);
};

// A function object with small inline storage; the callable lives in the storage or on the heap.
struct Unknown14145cfc0Function {
    ~Unknown14145cfc0Function()
    {
        if (unk18) {
            unk18->Unk20(unk18 != reinterpret_cast<Unknown14145cfc0Callable*>(this));
            unk18 = nullptr;
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Unknown14145cfc0Callable* unk18;
};

struct Unknown14145cfc0EmptyFunction : Unknown14145cfc0Function {
    Unknown14145cfc0EmptyFunction() { unk18 = nullptr; }
};

class Unknown14145cfc0Counted {
public:
    virtual void Unk00();
    virtual void Unk08();

    uint32_t unk08;

    void Release()
    {
        uint32_t count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&unk08), -1) - 1;
        if (!(count & 0x3ff)) {
            Unk08();
        }
    }
};

class Unknown14145cfc0ObjectBase {
public:
    virtual ~Unknown14145cfc0ObjectBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Unknown14145cfc0Object : public Unknown14145cfc0ObjectBase, public Unknown14145cfc0Counted {
};

struct Unknown14145cfc0ObjectPtr {
    ~Unknown14145cfc0ObjectPtr()
    {
        if (unk00) {
            static_cast<Unknown14145cfc0Counted*>(unk00)->Release();
        }
    }

    Unknown14145cfc0Object* unk00;
    uint64_t unk08;
};

class Unknown14145cfc0Result {
public:
    virtual ~Unknown14145cfc0Result();

    uint32_t unk08;
};

struct Unknown14145cfc0ResultPtr {
    Unknown14145cfc0ResultPtr() : unk00(nullptr) {}
    ~Unknown14145cfc0ResultPtr()
    {
        Unknown14145cfc0Result* result = unk00;
        if (result && !_InterlockedDecrement(reinterpret_cast<long*>(&result->unk08))) {
            delete result;
        }
    }

    Unknown14145cfc0Result* unk00;
};

struct Unknown14145cfc0Arg {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

class Unknown14145cfc0Type;
class Unknown14145cfc0Source;
class Unknown14145cfc0Handler;
class Unknown145adf4c8;
extern Unknown145adf4c8 DAT_145adf4c8;

Unknown14145cfc0Type* FUN_1412e3760(uint16_t kind, uint32_t id);
Unknown14145cfc0ObjectPtr* FUN_1412c5950(Unknown14145cfc0ObjectPtr* result, Unknown14145cfc0Arg* arg, Unknown14145cfc0Source* source);
void FUN_14130d100(Unknown14145cfc0Function* function, Unknown14145cfc0ObjectPtr* object);
void FUN_141374fb0(Unknown14145cfc0Handler* handler, Unknown14145cfc0Type* type, Unknown145adf4c8* name, Unknown14145cfc0Function* function, Unknown14145cfc0Function* callback, Unknown14145cfc0ResultPtr* result);

class Unknown14145cfc0 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Unknown14145cfc0Handler* unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    Unknown14145cfc0Source* unkA0;

    uint32_t FUN_14145cfc0(Unknown14145cfc0Arg* arg);
};

uint32_t Unknown14145cfc0::FUN_14145cfc0(Unknown14145cfc0Arg* arg)
{
    Unknown14145cfc0ContextScope context(0x12);
    Unknown14145cfc0Type* type = FUN_1412e3760(arg->unk0C, arg->unk08);
    Unknown14145cfc0EmptyFunction callback;
    Unknown14145cfc0ObjectPtr object;
    Unknown14145cfc0Function function;
    FUN_14130d100(&function, FUN_1412c5950(&object, arg, unkA0));
    Unknown14145cfc0ResultPtr result;
    FUN_141374fb0(unk80, type, &DAT_145adf4c8, &function, &callback, &result);
    return 0;
}
}   // namespace f4m_14145cfc0
