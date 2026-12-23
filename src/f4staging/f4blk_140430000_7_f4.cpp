// src/f4staging/f4blk_140430000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140437140
namespace f4m_140437140 {

struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* FUN_140443950();
extern void FUN_140462320(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140437140(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_140462320(FUN_140443950(), &copy);
}



}   // namespace f4m_140437140
