// src/f4staging/f4blk_140210000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14021eaa0
namespace f4m_14021eaa0 {
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void IncRefHandle() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESForm
{
    virtual void slot0();
    unsigned char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(T* p) throw() : m_pObject(p) { if (p) p->IncRefHandle(); }
    NiPointer(const NiPointer& o) throw() { T* p = o.m_pObject; if (p) p->IncRefHandle(); m_pObject = p; }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefHandle(); }
    operator T*() const throw() { return m_pObject; }
    T* m_pObject;
};

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {};

template <class I>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& o) throw() : NiPointer<TESObjectREFR>(o) {}
    ~BSPointerHandleSmartPointer() throw() {}
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class U>
    uint32_t Add(U item);

    BSTArrayBase base;          // 0x18
};

// src: PC_PDB_2019 0x14021eaa0
template <class T, class Allocator>
template <class U>
uint32_t BSTArray<T, Allocator>::Add(U item)
{
    uint32_t capacity = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xffffffff)
    {
        NiPointer<TESObjectREFR> tmp(item);
        new (static_cast<T*>(this->data) + index) T(tmp);
    }
    return index;
}

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefSmartPtr;
template uint32_t BSTArray<TESObjectREFR*, BSScrapArrayAllocator>::Add<RefSmartPtr>(RefSmartPtr);
}   // namespace f4m_14021eaa0
