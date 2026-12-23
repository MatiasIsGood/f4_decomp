// src/f4staging/f4blk_140ad0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>
#include <intrin.h>

// @f4 0x140adac60
namespace f4m_140adac60 {
template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandleValue;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    H m_Handle;
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& sp) : m_pObject(sp.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T> class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    T& GetValue() { return Value; }
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue)
            Value = arValue;
        else
        {
            new (&Value) T(arValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

// BSTCachedCalculation<<lambda_c5b5acc74751226b440a3634d1a93d8b> > (lambda type, not bindable)
class CachedTarget_140aded30
{
public:
    const ObjectRefHandle& FUN_140aded30();
};

// the cached calculation's lambda: captures the other cached calculation by reference
struct HandleCalc_140adac60
{
    CachedTarget_140aded30& rTarget;
    ObjectRefHandle operator()() const { return rTarget.FUN_140aded30(); }
};

template <class F> class BSTCachedCalculation
{
public:
    ObjectRefHandle& operator()()
    {
        if (!cachedValue.HasValue())
            cachedValue = calculate();
        return cachedValue.GetValue();
    }

    BSTOptional<ObjectRefHandle> cachedValue;
    F calculate;
};

struct Closure_140adac60
{
    NiPointer<TESObjectREFR> FUN_140adac60() const;
    BSTCachedCalculation<HandleCalc_140adac60>& rCachedHandle;
};

// <lambda_ba98617837fa1a780a8bad2ae1e3d4b8>::operator() (HUDTargetHealthModel.cpp; lambda closure stand-in)
NiPointer<TESObjectREFR> Closure_140adac60::FUN_140adac60() const
{
    ObjectRefHandle& hRef = rCachedHandle();
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    return spRef;
}
}   // namespace f4m_140adac60
