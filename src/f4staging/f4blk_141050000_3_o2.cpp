// src/f4staging/f4blk_141050000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include <string.h>
#include "TESForm.h"

// @f4 0x141053020
namespace f4m_141053020 {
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
void* FUN_141053020(FunctorObject* object, unsigned int flags)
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
}   // namespace f4m_141053020

// @f4 0x1410530a0
namespace f4m_1410530a0 {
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
void* FUN_1410530a0(FunctorObject* object, unsigned int flags)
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
}   // namespace f4m_1410530a0

// @f4 0x141053120
namespace f4m_141053120 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct MagicResource
{
    virtual void Delete(unsigned flags);
    volatile long references;
};

struct CombatInventoryItemMagic
{
    std::aligned_storage<0x18, 8>::type inventoryItem;
    MagicResource* resource;
};

void FUN_14108a530(CombatInventoryItemMagic* item);

CombatInventoryItemMagic* FUN_141053120(CombatInventoryItemMagic* item, unsigned flags)
{
    MagicResource* resource = item->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        resource->Delete(1);
    FUN_14108a530(item);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, item, false);
    }
    return item;
}
}   // namespace f4m_141053120

// @f4 0x1410531a0
namespace f4m_1410531a0 {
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
void* FUN_1410531a0(FunctorObject* object, unsigned int flags)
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
}   // namespace f4m_1410531a0

// @f4 0x141053220
namespace f4m_141053220 {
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
void* FUN_141053220(FunctorObject* object, unsigned int flags)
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
}   // namespace f4m_141053220

// @f4 0x1410532a0
namespace f4m_1410532a0 {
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
void* FUN_1410532a0(FunctorObject* object, unsigned int flags)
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
}   // namespace f4m_1410532a0

// @f4 0x141053320
namespace f4m_141053320 {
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
void* FUN_141053320(FunctorObject* object, unsigned int flags)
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
}   // namespace f4m_141053320

// @f4 0x1410533a0
namespace f4m_1410533a0 {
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
void* FUN_1410533a0(FunctorObject* object, unsigned int flags)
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
}   // namespace f4m_1410533a0

// @f4 0x141053420
namespace f4m_141053420 {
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
void* FUN_141053420(FunctorObject* object, unsigned int flags)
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
}   // namespace f4m_141053420

// @f4 0x1410534c0
namespace f4m_1410534c0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141051dd0(void* memory);  // CombatInventoryItemGrenade's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemGrenade on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, false);
    if (memory) {
        return FUN_141051dd0(memory);
    }
    return 0;
}
}   // namespace f4m_1410534c0

// @f4 0x141053510
namespace f4m_141053510 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141051e80(void* memory);  // CombatInventoryItemMelee's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMelee on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return FUN_141051e80(memory);
    }
    return 0;
}
}   // namespace f4m_141053510

// @f4 0x141053560
namespace f4m_141053560 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141051f20(void* memory);  // CombatInventoryItemOneHandedBlock's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemOneHandedBlock on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return FUN_141051f20(memory);
    }
    return 0;
}
}   // namespace f4m_141053560

// @f4 0x1410535b0
namespace f4m_1410535b0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141051fd0(void* memory);  // CombatInventoryItemRanged's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemRanged on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, false);
    if (memory) {
        return FUN_141051fd0(memory);
    }
    return 0;
}
}   // namespace f4m_1410535b0

// @f4 0x141053600
namespace f4m_141053600 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141052090(void* memory);  // CombatInventoryItemShield's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemShield on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return FUN_141052090(memory);
    }
    return 0;
}
}   // namespace f4m_141053600

// @f4 0x141053650
namespace f4m_141053650 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141052150(void* memory);  // CombatInventoryItemThrown's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemThrown on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, false);
    if (memory) {
        return FUN_141052150(memory);
    }
    return 0;
}
}   // namespace f4m_141053650

// @f4 0x1410536a0
namespace f4m_1410536a0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141052200(void* memory);  // CombatInventoryItemTorch's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemTorch on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return FUN_141052200(memory);
    }
    return 0;
}
}   // namespace f4m_1410536a0

// @f4 0x1410536f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410536f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410536f0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410536f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053710
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053710 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141053710(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053710
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053730
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053730 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141053730(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053730
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053750
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053750 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141053750(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053750
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053770
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053770 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141053770(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053770
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053790
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053790 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141053790(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053790
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410537b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410537b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410537b0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410537b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410537d0
namespace f4m_1410537d0 {
extern uint32_t DAT_145ad781c, DAT_145ad7818;
extern const char DAT_142d5c4c0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemGrenade; caches the registered type ID.
uint32_t FUN_1410537d0() {
    if (!(DAT_145ad781c & 1)) {
        DAT_145ad781c |= 1;
        return DAT_145ad7818 = FUN_14108a550(DAT_142d5c4c0);
    }
    return DAT_145ad7818;
}
}   // namespace f4m_1410537d0

// @f4 0x141053810
namespace f4m_141053810 {
extern uint32_t DAT_145ad7804, DAT_145ad7800;
extern const char DAT_142d5c250[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemMelee; caches the registered type ID.
uint32_t FUN_141053810() {
    if (!(DAT_145ad7804 & 1)) {
        DAT_145ad7804 |= 1;
        return DAT_145ad7800 = FUN_14108a550(DAT_142d5c250);
    }
    return DAT_145ad7800;
}
}   // namespace f4m_141053810

// @f4 0x141053850
namespace f4m_141053850 {
extern uint32_t DAT_145ad782c, DAT_145ad7828;
extern const char DAT_142d5c660[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemOneHandedBlock; caches the registered type ID.
uint32_t FUN_141053850() {
    if (!(DAT_145ad782c & 1)) {
        DAT_145ad782c |= 1;
        return DAT_145ad7828 = FUN_14108a550(DAT_142d5c660);
    }
    return DAT_145ad7828;
}
}   // namespace f4m_141053850

// @f4 0x141053890
namespace f4m_141053890 {
extern uint32_t DAT_145ad780c, DAT_145ad7808;
extern const char DAT_142d5c320[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemRanged; caches the registered type ID.
uint32_t FUN_141053890() {
    if (!(DAT_145ad780c & 1)) {
        DAT_145ad780c |= 1;
        return DAT_145ad7808 = FUN_14108a550(DAT_142d5c320);
    }
    return DAT_145ad7808;
}
}   // namespace f4m_141053890

// @f4 0x1410538d0
namespace f4m_1410538d0 {
extern uint32_t DAT_145ad7824, DAT_145ad7820;
extern const char DAT_142d5c590[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemShield; caches the registered type ID.
uint32_t FUN_1410538d0() {
    if (!(DAT_145ad7824 & 1)) {
        DAT_145ad7824 |= 1;
        return DAT_145ad7820 = FUN_14108a550(DAT_142d5c590);
    }
    return DAT_145ad7820;
}
}   // namespace f4m_1410538d0

// @f4 0x141053910
namespace f4m_141053910 {
extern uint32_t DAT_145ad7814, DAT_145ad7810;
extern const char DAT_142d5c3f0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemThrown; caches the registered type ID.
uint32_t FUN_141053910() {
    if (!(DAT_145ad7814 & 1)) {
        DAT_145ad7814 |= 1;
        return DAT_145ad7810 = FUN_14108a550(DAT_142d5c3f0);
    }
    return DAT_145ad7810;
}
}   // namespace f4m_141053910

// @f4 0x141053950
namespace f4m_141053950 {
extern uint32_t DAT_145ad7834, DAT_145ad7830;
extern const char DAT_142d5c740[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemTorch; caches the registered type ID.
uint32_t FUN_141053950() {
    if (!(DAT_145ad7834 & 1)) {
        DAT_145ad7834 |= 1;
        return DAT_145ad7830 = FUN_14108a550(DAT_142d5c740);
    }
    return DAT_145ad7830;
}
}   // namespace f4m_141053950

// @f4 0x141053a70
namespace f4m_141053a70 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141053a70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141053a70

// @f4 0x141053ac0
namespace f4m_141053ac0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141053ac0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141053ac0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141053ac0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141053ac0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141053ac0(void* context, Entry141053ac0** item)
{
    EntryManager141053ac0* manager = DAT_1458cd0a0;
    Entry141053ac0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141053ac0

// @f4 0x141053b10
namespace f4m_141053b10 {
class MagicItem {
public:
    const void* const* methods;
    int GetCastingType() const {
        typedef int (*Query)(const MagicItem*);
        return reinterpret_cast<Query>(const_cast<void*>(methods[105]))(this);
    }
    int GetDelivery() const {
        typedef int (*Query)(const MagicItem*);
        return reinterpret_cast<Query>(const_cast<void*>(methods[107]))(this);
    }
};
class Actor;
class EffectItem;
class CombatController;
class CombatMagicEffectData;
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
class MagicItemTraversalFunctor {
public:
    SETTING_VALUE result;
    MagicItemTraversalFunctor(){memset(&result,0,sizeof(result));}
    virtual bool Visit(EffectItem*)=0;
};
class CombatMagicItemData:public MagicItemTraversalFunctor {
public:
    const MagicItem* pMagic;
    CombatController* pCombatController;
    NiPointer<Actor> spAttacker,spTarget;
    EffectItem* pBestEffect;
    float fBestEffectScore;
    CombatMagicEffectData* pBestEffectData;
    float fTotalScore;
    bool bSelf,bConcentration;
    CombatMagicItemData(const MagicItem* magic,CombatController* controller);
    virtual bool Visit(EffectItem*);
};
// src: PC_PDB_2019 0x141053b10
CombatMagicItemData::CombatMagicItemData(const MagicItem* magic,CombatController* controller)
    :pMagic(magic),pCombatController(controller),pBestEffect(0),fBestEffectScore(-1.0f),pBestEffectData(0),fTotalScore(0) {
    bConcentration=pMagic->GetCastingType()==2;
    bSelf=pMagic->GetDelivery()==0;
}
}   // namespace f4m_141053b10

// @f4 0x141053d70
namespace f4m_141053d70 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
namespace EffectArchetypes {
enum ArchetypeID {};
bool IsFlagSet(ArchetypeID aeID, unsigned int aiFlag);
} // namespace EffectArchetypes
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, uint64_t auiData, unsigned int aInitialValue);
}
class ActorValueInfo : public TESForm {};

class EffectSetting : public TESForm {
public:
  struct EffectSettingData {
    char pad00[0x5c];
    float fSecondaryAVWeight;
    EffectArchetypes::ArchetypeID eArchetype;
    ActorValueInfo *pPrimaryAV;
    class BGSProjectile *pProjectileBase;
    class BGSExplosion *pExplosion;
    unsigned int eCastingType;
    unsigned int eDelivery;
    ActorValueInfo *pSecondaryAV;
  };
  char components[0x40];
  void *pFilterValidationFunction;
  void *pFilterValidationItem;
  EffectSettingData data;
  ActorValueInfo *GetPrimaryActorValue() const { return data.pPrimaryAV; }
};

struct EffectItemData {
  float fMagnitude;
  int iArea;
  int iDuration;
};

class EffectItem {
public:
  EffectItemData data;
  EffectSetting *pEffectSetting;
  bool IsHostile();
};

struct CombatMagicEffectData;
struct CombatMagicEffectKey {
  bool bHostile;
  bool bSelf;
  EffectArchetypes::ArchetypeID eArchetype;
  unsigned int uiActorValueID;
  CombatMagicEffectKey(bool abHostile, bool abSelf, EffectArchetypes::ArchetypeID aeArchetype,
                       unsigned int auiActorValueID)
      : bHostile(abHostile), bSelf(abSelf), eArchetype(aeArchetype), uiActorValueID(auiActorValueID) {}

  uint64_t GetKey() const {
    return (uint64_t(uiActorValueID) << 32) | (uint64_t(eArchetype & 0xffff) << 16) |
           (uint64_t(bHostile) << 1) | uint64_t(bSelf);
  }
};

struct EffectDataEntry {
  uint64_t key;
  CombatMagicEffectData *pData;
  EffectDataEntry *pNext;
};

class CombatMagicEffectDataManager {
public:
  char pad00[0x14];
  unsigned int uiCapacity;
  unsigned int uiFree, uiGood;
  EffectDataEntry *pSentinel;
  uint64_t allocator;
  EffectDataEntry *pEntries;
  bool GetAt(const uint64_t &aKey, CombatMagicEffectData *&apData) {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey, 0);
    EffectDataEntry *pFound = 0;
    if (pEntries) {
      EffectDataEntry *pEntry = pEntries + ((uiCapacity - 1) & uiHash);
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->key == aKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    bool bFound = pFound != 0;
    if (bFound)
      apData = pFound->pData;
    return bFound;
  }
};
extern CombatMagicEffectDataManager *DAT_145ad8330;

class MagicItemTraversalFunctor {
public:
  virtual BSContainer::ForEachResult operator()(EffectItem *apEffect) = 0;
  char pad08[8];
};

class MagicItem;
class CombatController;
class Actor;
template <class T> class NiPointer {
public:
  T *m_pObject;
};

class CombatMagicItemData : public MagicItemTraversalFunctor {
public:
  const MagicItem *pMagic;
  CombatController *pCombatController;
  NiPointer<Actor> spAttacker;
  NiPointer<Actor> spTarget;
  EffectItem *pBestEffect;
  float fBestEffectScore;
  CombatMagicEffectData *pBestEffectData;
  float fTotalScore;
  bool bSelf;
  bool bConcentration;
  virtual BSContainer::ForEachResult operator()(EffectItem *apEffect);

protected:
  void AddEffect(EffectItem *apEffect, CombatMagicEffectData *apEffectData, float afWeight);
};

// src: PC_PDB_2019 0x141053d70
BSContainer::ForEachResult CombatMagicItemData::operator()(EffectItem *apEffect) {
  EffectSetting *pEffectSetting = apEffect->pEffectSetting;
  bool bValueModifier = EffectArchetypes::IsFlagSet(pEffectSetting->data.eArchetype, 2);
  ActorValueInfo *pPrimaryAV = bValueModifier ? pEffectSetting->GetPrimaryActorValue() : 0;
  CombatMagicEffectData *pEffectData;
  if (DAT_145ad8330->GetAt(CombatMagicEffectKey(apEffect->IsHostile(), bSelf, pEffectSetting->data.eArchetype,
                                                pPrimaryAV ? pPrimaryAV->iFormID : 0)
                               .GetKey(),
                           pEffectData))
    AddEffect(apEffect, pEffectData, 1.0f);
  if (bValueModifier && pEffectSetting->data.pSecondaryAV) {
    if (DAT_145ad8330->GetAt(CombatMagicEffectKey(apEffect->IsHostile(), bSelf,
                                                  pEffectSetting->data.eArchetype,
                                                  pEffectSetting->data.pSecondaryAV->iFormID)
                                 .GetKey(),
                             pEffectData))
      AddEffect(apEffect, pEffectData,
                pEffectSetting->data.pSecondaryAV ? pEffectSetting->data.fSecondaryAVWeight : 0.0f);
  }
  return BSContainer::kContinue;
}
}   // namespace f4m_141053d70

// @f4 0x141053f70
namespace f4m_141053f70 {
class CombatInventoryItemMagic;
class CombatMagicItemData;
class EffectItem;
class TESForm;
namespace CombatInventoryItem {
enum TYPE {};
}
class CombatMagicItemData {
public:
    CombatInventoryItemMagic * CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, float afScore) const;
};
class EffectItem {
public:
    float GetMagnitude() const;
    int GetDuration() const;
};

// src: PC_PDB_2019 0x141053f70
CombatInventoryItemMagic * CombatMagicItemData::CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, float afScore) const
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeType;
    uint8_t * a2 = (uint8_t *)apItem;
    int v1;
    uint8_t *v2;
    float v3;
    float v4;
    float v5;

    v2 = (uint8_t *)(*(uint64_t (**)(uint32_t, uint8_t *, float))(*(int64_t *)(self + 0x40) + 0x18))(a1,a2,afScore);
    if (self[0x4d] != (uint8_t)0x0) {
        v4 = 0.0f;
    }
    else {
        v1 = ((EffectItem *)(*(uint8_t **)(self + 0x30)))->GetDuration();
        v4 = (float)v1;
    }
    *(uint64_t *)(v2 + 0x38) = *(uint64_t *)(self + 0x30);
    v5 = 1.0f;
    if (v4 > 1.0f) {
        v5 = v4;
    }
    v3 = ((EffectItem *)(*(uint8_t **)(self + 0x30)))->GetMagnitude();
    *(float *)(v2 + 0x44) = v3 * v5;
    *(float *)(v2 + 0x40) = v4;
    return (CombatInventoryItemMagic *)(v2);
}
}   // namespace f4m_141053f70
