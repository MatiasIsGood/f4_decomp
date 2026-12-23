// src/f4staging/f4blk_140430000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404361a0
namespace f4m_1404361a0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pString;
};

class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    long refCount;
};

class TESObjectREFR
{
public:
    char pad[0x20];
    BSHandleRefObject handleRefObject;   // 0x20
};

class TESObjectREFRPtr
{
public:
    TESObjectREFRPtr() : pObject(0) {}
    ~TESObjectREFRPtr()
    {
        if (pObject)
        {
            BSHandleRefObject* h = &pObject->handleRefObject;
            long count = _InterlockedExchangeAdd(&h->refCount, -1) - 1;
            if ((count & 0x3ff) == 0)
                h->DeleteThis();
        }
    }
    TESObjectREFR* pObject;
};

class HitData
{
public:
    HitData(const HitData& akOther);
    ~HitData();
    char data[0xE0];
};

class TESHitEvent
{
public:
    TESHitEvent(const HitData& d) : Data(d), spTarget(), spCause(), Material(), iSourceFormID(0), iProjectileFormID(0), bUsesHitData(true) {}
    HitData Data;                   // 0x00
    TESObjectREFRPtr spTarget;      // 0xE0
    TESObjectREFRPtr spCause;       // 0xE8
    BSFixedString Material;         // 0xF0
    uint32_t iSourceFormID;         // 0xF8
    uint32_t iProjectileFormID;     // 0xFC
    bool bUsesHitData;              // 0x100
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& akEvent);
};

BSTEventSource<TESHitEvent>& FUN_140444670();

namespace TESObjectREFR_Events
{
    // src: PC_PDB_2019 0x1404361a0
    void SendHit(const HitData& arHitData);
}

// src: PC_PDB_2019 0x1404361a0
void TESObjectREFR_Events::SendHit(const HitData& arHitData)
{
    TESHitEvent kEvent(arHitData);
    FUN_140444670().Notify(kEvent);
}
}   // namespace f4m_1404361a0

// @f4 0x1404365f0
namespace f4m_1404365f0 {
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

extern Manager* FUN_140442d70();
extern void FUN_14045ea20(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_1404365f0(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_14045ea20(FUN_140442d70(), &copy);
}
}   // namespace f4m_1404365f0

// @f4 0x140436e10
namespace f4m_140436e10 {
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

extern Manager* FUN_140443630();
extern void FUN_140461420(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void FUN_140436e10(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    FUN_140461420(FUN_140443630(), &copy);
}
}   // namespace f4m_140436e10
