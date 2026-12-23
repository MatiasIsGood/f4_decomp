// src/f4staging/f4blk_1412e0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1412e7730
namespace f4m_1412e7730 {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

class TESObjectREFR;

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESForm {
    uint8_t pad0[0x14];
    uint32_t formID;
    uint8_t pad18[0x8];
    BSHandleRefObject refObj;
};

struct SmartPtr_14000ac90 {
    TESForm* ptr;
    SmartPtr_14000ac90() : ptr(nullptr) {}
    ~SmartPtr_14000ac90() {
        if (ptr) {
            ptr->refObj.DecRef();
        }
    }
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    H handle;
    SmartPtr_14000ac90 get() const {
        SmartPtr_14000ac90 ref;
        ResolveHandle_14000ac90(&handle.handle, ref);
        return ref;
    }
};

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetOriginalReferenceHandle() const;
};

struct SelfObj {
    uint8_t pad0[0x18];
    TESForm* form;
    uint8_t pad20[6];
    uint8_t flag26;
};

struct ArgObj {
    uint8_t pad0[0x18];
    ExtraDataList* extraList;
};

extern "C" bool FUN_1412e7730(SelfObj* self, ArgObj* arg) {
    bool result = false;
    if (self->flag26 == 0) {
        SmartPtr_14000ac90 ref = arg->extraList->GetOriginalReferenceHandle().get();
        if (ref.ptr) {
            if (ref.ptr->formID == self->form->formID) {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_1412e7730
