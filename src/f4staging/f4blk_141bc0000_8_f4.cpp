// src/f4staging/f4blk_141bc0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141bc8730
namespace f4m_141bc8730 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct RefObject_141bc8730
{
    virtual ~RefObject_141bc8730();
    virtual void DeleteThis();
    volatile long refCount; // placeholder at 8 after vptr
};

template <class T> struct Ptr_141bc8730
{
    T* p;
    Ptr_141bc8730() : p(0) {}
    void Reset()
    {
        T* old = p;
        if (old)
        {
            p = 0;
            if (AtomicDecrement(&old->refCount) == 0) old->DeleteThis();
        }
    }
    explicit Ptr_141bc8730(T* o) : p(o) { if (p) _InterlockedIncrement((long*)&p->refCount); }
    Ptr_141bc8730& operator=(T* o)
    {
        T* old = p;
        p = o;
        if (o) _InterlockedIncrement((long*)&o->refCount);
        if (old && AtomicDecrement(&old->refCount) == 0) old->DeleteThis();
        return *this;
    }
};

struct NiAVObject_FUN_141ba4850
{
    virtual ~NiAVObject_FUN_141ba4850();
    char pad[0x118];
    NiAVObject_FUN_141ba4850();
};

struct NiGeometry : NiAVObject_FUN_141ba4850
{
    Ptr_141bc8730<RefObject_141bc8730> spA;   // 0x120
    Ptr_141bc8730<RefObject_141bc8730> spB;   // 0x128
    Ptr_141bc8730<RefObject_141bc8730> spData; // 0x130
    void* f138;
    void* f140;
    NiGeometry(RefObject_141bc8730* data);
};

NiGeometry::NiGeometry(RefObject_141bc8730* data) : spData(data), f138(0), f140(0)
{
    spB.Reset();
    spA.Reset();
}
}   // namespace f4m_141bc8730
