// src/f4staging/f4blk_140210000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14021b010
namespace f4m_14021b010 {
// addr: 0x1401f4d50
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct BSHandleRefObject_1401f4d50 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1401f4d50 {
    char pad00[0x20];
    BSHandleRefObject_1401f4d50 handleRef;
};

template <class T>
struct NiPointer_1401f4d50 {
    T* m_pObject;

    ~NiPointer_1401f4d50() throw() {
        if (m_pObject) {
            BSHandleRefObject_1401f4d50* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

extern uint32_t DAT_1458df96c;

bool FUN_14000ab60(const uint32_t& handle, TESObjectREFR_1401f4d50*& out);
bool FUN_1403f4070(TESObjectREFR_1401f4d50& ref);

bool FUN_14021b010() {
    TESObjectREFR_1401f4d50* raw = 0;
    FUN_14000ab60(DAT_1458df96c, raw);
    NiPointer_1401f4d50<TESObjectREFR_1401f4d50> spItem;
    spItem.m_pObject = raw;
    return spItem.m_pObject && FUN_1403f4070(*spItem.m_pObject);
}
}   // namespace f4m_14021b010

// @f4 0x14021b2a0
namespace f4m_14021b2a0 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESObjectREFR
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;

    SmartPtr_14000ac90() : ptr(0) {}
    ~SmartPtr_14000ac90()
    {
        if (ptr) {
            ptr->handleRefObject.DecRefHandle();
        }
    }
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

struct ObjectRefHandle
{
    uint32_t handle;
};

struct TESForm
{
    void* vtable;
    uint64_t unk08;
    uint32_t formFlags;

    bool FUN_1401f4a60(bool unk);
    bool FUN_140213720();
    ObjectRefHandle FUN_140411410();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

inline SmartPtr_14000ac90 LookupReferenceByHandle(const ObjectRefHandle& handle)
{
    SmartPtr_14000ac90 ref;
    ResolveHandle_14000ac90(&handle.handle, ref);
    return ref;
}

struct Unk14021b2a0Owner
{
    bool FUN_1401f4960(TESForm* form);
};

struct Unk14021b2a0Target
{
    void FUN_1402084c0(SmartPtr_14000ac90& ref, bool unk);
    void FUN_140207b10(SmartPtr_14000ac90& ref, bool unk1, bool unk2, bool unk3);
};

struct Unk14021b2a0Functor
{
    Unk14021b2a0Owner** owner;
    Unk14021b2a0Target* target;
    int* firstCount;
    int* secondCount;
};

int FUN_14021b2a0(Unk14021b2a0Functor* self, TESForm* form)
{
    if (form && !form->IsDeleted()) {
        if (form->FUN_1401f4a60(false)) {
            Unk14021b2a0Owner* owner = *self->owner;
            if (owner && owner->FUN_1401f4960(form)) {
                SmartPtr_14000ac90 ref = LookupReferenceByHandle(form->FUN_140411410());
                self->target->FUN_1402084c0(ref, false);
                ++*self->firstCount;
            }
        } else if (form->FUN_140213720()) {
            SmartPtr_14000ac90 ref = LookupReferenceByHandle(form->FUN_140411410());
            self->target->FUN_140207b10(ref, true, false, false);
            ++*self->secondCount;
        }
    }
    return 1;
}
}   // namespace f4m_14021b2a0
