// src/f4staging/f4blk_140ac0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x140ac8cd0
namespace f4m_140ac8cd0 {
// src: PC_PDB_2019 0x140ac8cd0
// BSPointerHandleSmartPointer<TESObjectREFR>& BSTCachedCalculation<lambda>::operator()() (Game/Interface/HUD/
// HUDRolloverModel.cpp): on first use resolves the (itself cached) robot-being-built handle to a reference and keeps
// it. The lambda's own name cannot be spelled in source, so this instance is written as a plain member under its
// placeholder name.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (TESObjectREFR; its BSHandleRefObject base sits at +0x20)
class TESObjectREFR
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& rhs) throw() { handle = rhs.handle; return *this; }

    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& rhs) throw() : ptr(rhs.ptr)
    {
        if (ptr)
            ptr->handleRef.IncRefCount();
        ptr = rhs.ptr;
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs) throw()
    {
        T* old = ptr;
        if (old != rhs.ptr) {
            if (rhs.ptr)
                rhs.ptr->handleRef.IncRefCount();
            ptr = rhs.ptr;
            if (old)
                old->handleRef.DecRefCount();
        }
        return *this;
    }

    T* ptr;
};

typedef NiPointer<TESObjectREFR> ObjectRefPtr;

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut) throw();
};

// src: PC_PDB_2019 (BuildABot::QBuildRobot)
namespace BuildABot
{
    BSPointerHandle<TESObjectREFR> QBuildRobot() throw();
}

// src: PC_PDB_2019 (BSTOptional: a value plus a has-value flag)
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    T& operator*() { return value; }
    __forceinline BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
        return *this;
    }

    T value;
    bool bHasValue;
};

// src: PC_PDB_2019 (BSTCachedCalculation<F>: a value computed on first use)
template <class T, class F>
class BSTCachedCalculation
{
public:
    T& operator()()
    {
        if (!Cache.HasValue())
            Cache = Calculation();
        return *Cache;
    }

    BSTOptional<T> Cache;
    F Calculation;
};

// The inner lambda: the robot being built.
struct BuildRobotCalculation
{
    ObjectRefHandle operator()() const { return BuildABot::QBuildRobot(); }
};

typedef BSTCachedCalculation<ObjectRefHandle, BuildRobotCalculation> BuildRobotCache;

// The outer lambda: captures the cached handle and resolves it.
struct BuildRobotRefCalculation
{
    __forceinline ObjectRefPtr operator()() const throw()
    {
        ObjectRefHandle& hRef = (*pHandleCache)();
        ObjectRefPtr spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        return spRef;
    }

    BuildRobotCache* pHandleCache;   // 00
};

class BuildRobotRefCache
{
public:
    ObjectRefPtr& FUN_140ac8cd0() throw();

    BSTOptional<ObjectRefPtr> Cache;    // 00
    BuildRobotRefCalculation Calculation;   // 10
};

ObjectRefPtr& BuildRobotRefCache::FUN_140ac8cd0() throw()
{
    if (!Cache.HasValue())
        Cache = Calculation();
    return *Cache;
}
}   // namespace f4m_140ac8cd0
