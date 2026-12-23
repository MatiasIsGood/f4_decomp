// src/f4staging/f4blk_141070000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141075070
namespace f4m_141075070 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141075070(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141075070

// @f4 0x1410750f0
namespace f4m_1410750f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410750f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410750f0

// @f4 0x141075170
namespace f4m_141075170 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141075170(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141075170

// @f4 0x1410751f0
namespace f4m_1410751f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410751f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410751f0

// @f4 0x141075270
namespace f4m_141075270 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141075270(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141075270

// @f4 0x1410752f0
namespace f4m_1410752f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410752f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410752f0

// @f4 0x141075370
namespace f4m_141075370 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_14108a530(__int64);                 // CombatObjectBase::~CombatObjectBase
void FUN_141b0f2e0(__int64, __int64, int);    // MemoryManager::Deallocate
void FUN_141b0f450(__int64, __int64);         // MemoryManager::UpdateInitState

struct TBO_InstanceData  // src: PDB 1.10.155
{
    virtual ~TBO_InstanceData();  // vtable slot 0: dtr_TBO_InstanceData
    long refCount;                // BSIntrusiveRefCounted, offset 0x08 // src: PDB 1.10.155
};

struct CombatInventoryItemFields  // src: PDB 1.10.155
{
    unsigned char beforeItem[0x18];
    TBO_InstanceData* itemInstance;  // Item.spInstanceData.pPtr, offset 0x18 // src: PDB 1.10.155
};

// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterRestore>::`scalar deleting destructor' // src: PDB 1.10.155
CombatInventoryItemFields* FUN_141075370(CombatInventoryItemFields* self, int flags)
{
    TBO_InstanceData* instance = self->itemInstance;
    if (instance != nullptr && _InterlockedDecrement(&instance->refCount) == 0)
        delete instance;

    FUN_14108a530((__int64)self);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
        FUN_141b0f2e0((__int64)DAT_1438cc980, (__int64)self, 0);
    }
    return self;
}
}   // namespace f4m_141075370

// @f4 0x1410753f0
namespace f4m_1410753f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410753f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410753f0

// @f4 0x141075470
namespace f4m_141075470 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141075470(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141075470

// @f4 0x1410754f0
namespace f4m_1410754f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410754f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410754f0

// @f4 0x141075570
namespace f4m_141075570 {
// Reference-counted caster held by the item (reasoned from the template argument); slot 0 is its deleting destructor.
struct CombatMagicCasterTargetEffect
{
    virtual ~CombatMagicCasterTargetEffect();
    long refCount;
};

class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

// CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>  // src: RTTI
struct CombatInventoryItemMagicStaff
{
    void* vtable;
    void* unk08;
    void* unk10;
    CombatMagicCasterTargetEffect* effect;

    void FUN_14108a530();
    CombatInventoryItemMagicStaff* FUN_141075570(uint32_t flags);
};

// Deleting destructor: releases the effect, runs the base destructor, then frees the block when asked.
CombatInventoryItemMagicStaff* CombatInventoryItemMagicStaff::FUN_141075570(uint32_t flags)
{
    CombatMagicCasterTargetEffect* held = effect;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        delete held;
    FUN_14108a530();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141075570

// @f4 0x1410755f0
namespace f4m_1410755f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410755f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410755f0

// @f4 0x141075670
namespace f4m_141075670 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141075670(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141075670

// @f4 0x1410756f0
namespace f4m_1410756f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410756f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410756f0

// @f4 0x141075770
namespace f4m_141075770 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141075770(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141075770

// @f4 0x1410757f0
namespace f4m_1410757f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (slot 0 of CombatMagicCaster's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCaster* object, unsigned int flags)
{
    object->CombatMagicCaster::~CombatMagicCaster();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410757f0

// @f4 0x141075870
namespace f4m_141075870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterArmor@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterArmor : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterArmor() {}
};

// src: RTTI (slot 0 of CombatMagicCasterArmor's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterArmor* object, unsigned int flags)
{
    object->CombatMagicCasterArmor::~CombatMagicCasterArmor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075870

// @f4 0x1410758f0
namespace f4m_1410758f0 {
extern "C" long _InterlockedDecrement(long volatile* value);

extern "C" void FUN_14108a530(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* a, void* b, void* c);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// src: RTTI. A reference-counted effect handle whose second virtual slot frees it.
class EffectHandle {
public:
    virtual void slot00();
    virtual void release();
    volatile long refCount; // +8
};

// src: RTTI (CombatMagicCaster vftable written by this function).
struct CombatMagicCaster {
    CombatMagicCaster() {}
    virtual void slot00();
    char pad08[8];
    EffectHandle* effect; // +0x10
};

void* FUN_1410758f0(CombatMagicCaster* self, int flags) {
    self->CombatMagicCaster::CombatMagicCaster();

    EffectHandle* effect = self->effect;
    if (effect && _InterlockedDecrement(&effect->refCount) == 0)
        effect->release();

    FUN_14108a530(self);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1410758f0

// @f4 0x141075970
namespace f4m_141075970 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterChameleon@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterChameleon : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterChameleon() {}
};

// src: RTTI (slot 0 of CombatMagicCasterChameleon's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterChameleon* object, unsigned int flags)
{
    object->CombatMagicCasterChameleon::~CombatMagicCasterChameleon();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075970

// @f4 0x1410759f0
namespace f4m_1410759f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterCloak@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterCloak : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterCloak() {}
};

// src: RTTI (slot 0 of CombatMagicCasterCloak's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterCloak* object, unsigned int flags)
{
    object->CombatMagicCasterCloak::~CombatMagicCasterCloak();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410759f0

// @f4 0x141075a70
namespace f4m_141075a70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterDisarm@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterDisarm() {}
};

// src: RTTI (slot 0 of CombatMagicCasterDisarm's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterDisarm* object, unsigned int flags)
{
    object->CombatMagicCasterDisarm::~CombatMagicCasterDisarm();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075a70

// @f4 0x141075af0
namespace f4m_141075af0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterInvisibility@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterInvisibility : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterInvisibility() {}
};

// src: RTTI (slot 0 of CombatMagicCasterInvisibility's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterInvisibility* object, unsigned int flags)
{
    object->CombatMagicCasterInvisibility::~CombatMagicCasterInvisibility();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075af0

// @f4 0x141075b70
namespace f4m_141075b70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterLight@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterLight : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterLight() {}
};

// src: RTTI (slot 0 of CombatMagicCasterLight's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterLight* object, unsigned int flags)
{
    object->CombatMagicCasterLight::~CombatMagicCasterLight();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075b70

// @f4 0x141075bf0
namespace f4m_141075bf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterOffensive@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterOffensive() {}
};

// src: RTTI (slot 0 of CombatMagicCasterOffensive's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterOffensive* object, unsigned int flags)
{
    object->CombatMagicCasterOffensive::~CombatMagicCasterOffensive();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075bf0

// @f4 0x141075c70
namespace f4m_141075c70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterParalyze@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterParalyze : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterParalyze() {}
};

// src: RTTI (slot 0 of CombatMagicCasterParalyze's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterParalyze* object, unsigned int flags)
{
    object->CombatMagicCasterParalyze::~CombatMagicCasterParalyze();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075c70

// @f4 0x141075cf0
namespace f4m_141075cf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    uint8_t pad18[0x8];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d5cfb8[];
extern unsigned char DAT_142d5d7f8[];
extern unsigned char DAT_1438cc980[];
void* FUN_14108a530(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141075cf0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d5d7f8;
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    Object3* value3 = apArg1->m10;
    apArg1->m0 = DAT_142d5cfb8;
    if (value3 != 0)
    {
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    FUN_14108a530(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141075cf0

// @f4 0x141075da0
namespace f4m_141075da0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterRestore : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterRestore() {}
};

// src: RTTI (slot 0 of CombatMagicCasterRestore's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterRestore* object, unsigned int flags)
{
    object->CombatMagicCasterRestore::~CombatMagicCasterRestore();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075da0

// @f4 0x141075e20
namespace f4m_141075e20 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_14108a530(void* object) throw();   // NiRefObject destructor body

class __declspec(novtable) NiRefObject
{
public:
    virtual ~NiRefObject() { FUN_14108a530(this); }
    virtual void DeleteThis() throw();

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object && _InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    T* m_pObject;
};

// src: RTTI (CombatObject, CombatMagicCaster, CombatMagicCasterScript).
class __declspec(novtable) CombatObject : public NiRefObject
{
public:
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

class CombatMagicCaster : public CombatObject
{
public:
    virtual ~CombatMagicCaster() throw() {}

    NiPointer<NiRefObject> magicItem;  // 10
};

class CombatMagicCasterScript : public CombatMagicCaster
{
public:
    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI. CombatMagicCasterScript, virtual slot 0 (scalar deleting destructor).
void* CombatMagicCasterScript::ScalarDeletingDestructor(unsigned int flags)
{
    this->CombatMagicCasterScript::~CombatMagicCasterScript();
    if (flags & 1)
        CombatObject::operator delete(this);
    return this;
}
}   // namespace f4m_141075e20

// @f4 0x141075ea0
namespace f4m_141075ea0 {
struct MemoryManager;
struct CombatMagicCaster;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d5cfb8[];
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_14108a530(CombatMagicCaster* caster);

struct CastState
{
    virtual void Reset();
    virtual void DeleteThis();
    long references;
};

struct CombatMagicCaster
{
    const void* dispatch;
    uint64_t casterState;
    CastState* cast;

    CombatMagicCaster* FUN_141075ea0(uint32_t deletionFlags);
};

CombatMagicCaster* CombatMagicCaster::FUN_141075ea0(uint32_t deletionFlags)
{
    dispatch = DAT_142d5cfb8;
    CastState* state = cast;
    if (state && !_InterlockedDecrement(&state->references))
        state->DeleteThis();

    FUN_14108a530(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141075ea0

// @f4 0x141075f20
namespace f4m_141075f20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterSummon@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterSummon : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterSummon() {}
};

// src: RTTI (slot 0 of CombatMagicCasterSummon's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterSummon* object, unsigned int flags)
{
    object->CombatMagicCasterSummon::~CombatMagicCasterSummon();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075f20

// @f4 0x141075fa0
namespace f4m_141075fa0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        FUN_14108a530(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterTargetEffect@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterTargetEffect : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterTargetEffect() {}
};

// src: RTTI (slot 0 of CombatMagicCasterTargetEffect's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterTargetEffect* object, unsigned int flags)
{
    object->CombatMagicCasterTargetEffect::~CombatMagicCasterTargetEffect();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075fa0
