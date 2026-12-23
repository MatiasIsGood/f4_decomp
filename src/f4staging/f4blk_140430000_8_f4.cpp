// src/f4staging/f4blk_140430000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1404380e0
namespace f4m_1404380e0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;  // 08
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& rhs) : object(rhs.object)
    {
        T* obj = rhs.object;
        if (obj)
            obj->IncRef();
        object = obj;
    }
    ~NiPointer()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

void* FUN_140443ef0();
void FUN_140463e20(void* manager, const NiPointer<TESObjectREFR>& ref);

void FUN_1404380e0(const NiPointer<TESObjectREFR>& ref)
{
    NiPointer<TESObjectREFR> copy(ref);
    FUN_140463e20(FUN_140443ef0(), copy);
}
}   // namespace f4m_1404380e0

// @f4 0x140438460
namespace f4m_140438460 {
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

extern Manager* FUN_140443310();
extern void FUN_140460520(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140438460(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_140460520(FUN_140443310(), &copy);
}
}   // namespace f4m_140438460

// @f4 0x1404385e0
namespace f4m_1404385e0 {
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

extern Manager* FUN_1404416f0();
extern void FUN_140457e20(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_1404385e0(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_140457e20(FUN_1404416f0(), &copy);
}
}   // namespace f4m_1404385e0

// @f4 0x1404386a0
namespace f4m_1404386a0 {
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

extern Manager* FUN_1404413d0();
extern void FUN_140456f20(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_1404386a0(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_140456f20(FUN_1404413d0(), &copy);
}
}   // namespace f4m_1404386a0

// @f4 0x140438880
namespace f4m_140438880 {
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

extern Manager* FUN_140441470();
extern void FUN_140457220(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140438880(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_140457220(FUN_140441470(), &copy);
}
}   // namespace f4m_140438880

// @f4 0x140438b30
namespace f4m_140438b30 {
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

extern Manager* FUN_140441510();
extern void FUN_140457520(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140438b30(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_140457520(FUN_140441510(), &copy);
}
}   // namespace f4m_140438b30

// @f4 0x140438bf0
namespace f4m_140438bf0 {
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

extern Manager* FUN_140441970();
extern void FUN_140458a20(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140438bf0(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_140458a20(FUN_140441970(), &copy);
}
}   // namespace f4m_140438bf0

// @f4 0x140438cb0
namespace f4m_140438cb0 {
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

extern Manager* FUN_140441a10();
extern void FUN_140458d20(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140438cb0(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_140458d20(FUN_140441a10(), &copy);
}
}   // namespace f4m_140438cb0
