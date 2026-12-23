// src/f4staging/f4blk_140430000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140435280
namespace f4m_140435280 {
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

extern Manager* FUN_140442230();
extern void FUN_14045b420(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140435280(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_14045b420(FUN_140442230(), &copy);
}
}   // namespace f4m_140435280

// @f4 0x140435340
namespace f4m_140435340 {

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

extern Manager* FUN_1404422d0();
extern void FUN_14045b720(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140435340(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_14045b720(FUN_1404422d0(), &copy);
}



}   // namespace f4m_140435340

// @f4 0x1404359b0
namespace f4m_1404359b0 {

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

extern Manager* FUN_140442730();
extern void FUN_14045cc20(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_1404359b0(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_14045cc20(FUN_140442730(), &copy);
}



}   // namespace f4m_1404359b0

// @f4 0x140435a70
namespace f4m_140435a70 {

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

extern Manager* FUN_1404427d0();
extern void FUN_14045cf20(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140435a70(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_14045cf20(FUN_1404427d0(), &copy);
}



}   // namespace f4m_140435a70

// @f4 0x140435b30
namespace f4m_140435b30 {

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

extern Manager* FUN_140442910();
extern void FUN_14045d520(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140435b30(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_14045d520(FUN_140442910(), &copy);
}



}   // namespace f4m_140435b30

// @f4 0x140435bf0
namespace f4m_140435bf0 {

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

extern Manager* FUN_1404429b0();
extern void FUN_14045d820(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140435bf0(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_14045d820(FUN_1404429b0(), &copy);
}



}   // namespace f4m_140435bf0
