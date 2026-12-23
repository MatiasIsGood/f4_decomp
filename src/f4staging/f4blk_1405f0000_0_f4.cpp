// src/f4staging/f4blk_1405f0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1405f03c0
namespace f4m_1405f03c0 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace {
struct CheckRefAgainstConditionsFunc;
}
BSContainer::ForEachResult FUN_1405f02a0(const CheckRefAgainstConditionsFunc* apThis, TESObjectREFR* apRef);

namespace {
struct CheckRefAgainstConditionsFunc {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> ahRef) const;
    void* pUnknown00;
};
}


// src: PC_PDB_2019 0x1405f03c0
BSContainer::ForEachResult CheckRefAgainstConditionsFunc::operator()(BSPointerHandle<TESObjectREFR> ahRef) const {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (spref) {
        result = FUN_1405f02a0(this, spref.m_pObject);
    }
    return result;
}
}   // namespace f4m_1405f03c0
