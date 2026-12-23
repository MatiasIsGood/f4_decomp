// src/f4staging/f4blk_1408b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1408b4030
namespace f4m_1408b4030 {
class CombatObjectBase;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<CombatObjectBase>* FUN_1408b4030(IBSTCreator<CombatObjectBase>* creator, unsigned int flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1408b4030

// @f4 0x1408b4080
namespace f4m_1408b4080 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b4080(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b4080

// @f4 0x1408b40d0
namespace f4m_1408b40d0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatCoveredPathDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatCoveredPathDebugData_BSTCreateFactoryManager_unsignedint_CombatObjectBase_512_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1408b40d0

// @f4 0x1408b4120
namespace f4m_1408b4120 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b4120(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b4120

// @f4 0x1408b4170
namespace f4m_1408b4170 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b4170(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b4170

// @f4 0x1408b41c0
namespace f4m_1408b41c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b41c0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b41c0

// @f4 0x1408b4210
namespace f4m_1408b4210 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b4210(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b4210

// @f4 0x1408b4260
namespace f4m_1408b4260 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b4260(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b4260

// @f4 0x1408b42b0
namespace f4m_1408b42b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b42b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b42b0

// @f4 0x1408b4300
namespace f4m_1408b4300 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b4300(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b4300

// @f4 0x1408b4350
namespace f4m_1408b4350 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1408b4350

// @f4 0x1408b43a0
namespace f4m_1408b43a0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatCoveredPathDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1408b43a0

// @f4 0x1408b43f0
namespace f4m_1408b43f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b43f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b43f0

// @f4 0x1408b4440
namespace f4m_1408b4440 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A heap object holding one counted reference at +8.
struct CountedRefHolderAt8 {
    void* unk00;               // 00
    CountedRefObject* object;  // 08
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolderAt8* FUN_1408b4440(CountedRefHolderAt8* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408b4440

// @f4 0x1408b44b0
namespace f4m_1408b44b0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void FUN_1408638f0(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* FUN_1408b44b0(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_1408638f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408b44b0

// @f4 0x1408b4530
namespace f4m_1408b4530 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void FUN_1408638f0(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* FUN_1408b4530(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_1408638f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408b4530

// @f4 0x1408b45b0
namespace f4m_1408b45b0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void FUN_1408638f0(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* FUN_1408b45b0(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_1408638f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408b45b0

// @f4 0x1408b4630
namespace f4m_1408b4630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408638f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408b4630(void* apArg1, int apArg2)
{
    FUN_1408638f0(apArg1, apArg2);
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
}   // namespace f4m_1408b4630

// @f4 0x1408b4690
namespace f4m_1408b4690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408638f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408b4690(void* apArg1, int apArg2)
{
    FUN_1408638f0(apArg1, apArg2);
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
}   // namespace f4m_1408b4690

// @f4 0x1408b46f0
namespace f4m_1408b46f0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void FUN_1408638f0(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* FUN_1408b46f0(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_1408638f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408b46f0

// @f4 0x1408b4770
namespace f4m_1408b4770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408638f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408b4770(void* apArg1, int apArg2)
{
    FUN_1408638f0(apArg1, apArg2);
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
}   // namespace f4m_1408b4770

// @f4 0x1408b47d0
namespace f4m_1408b47d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct GoalPolicy;
struct PathBuilder;

void FUN_140863bd0(GoalPolicy* policy) throw();
void FUN_1411e36f0(PathBuilder* builder) throw();

// Goal policy state torn down by its own routine.
struct GoalPolicy
{
    ~GoalPolicy() { FUN_140863bd0(this); }

    uint8_t data[0x10];
};

// Path builder with a covered-goal policy at 0x80; the base builder's teardown runs out of line.
struct PathBuilder
{
    uint8_t baseData[0x80];
    GoalPolicy goalPolicy;  // 0x80

    PathBuilder* FUN_1408b47d0(uint32_t flags);
};

// Deleting destructor: tears down the goal policy and the base builder, then frees it when asked to.
PathBuilder* PathBuilder::FUN_1408b47d0(uint32_t flags)
{
    goalPolicy.~GoalPolicy();
    FUN_1411e36f0(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1408b47d0

// @f4 0x1408b4840
namespace f4m_1408b4840 {
extern "C" void FUN_140863bd0(void* self);
extern "C" void FUN_1424891c0(void* self);
extern "C" void FUN_1411e36f0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1408b4840 {
    uint8_t unk00[0x80];
    uint8_t unk80[0x150];
};

extern "C" Cls_1408b4840* FUN_1408b4840(Cls_1408b4840* self, uint32_t flags)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1D0;
    int edi = 1;
    do {
        rbx -= 0x88;
        FUN_140863bd0(rbx);
        --edi;
    } while (edi >= 0);
    FUN_1424891c0(reinterpret_cast<uint8_t*>(self) + 0x80);
    FUN_1411e36f0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1408b4840

// @f4 0x1408b48f0
namespace f4m_1408b48f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d0efd8[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* path);
void FUN_1408b39d0(void* request);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d0efd8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1408b39d0(path->request);
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1408b48f0

// @f4 0x1408b4970
namespace f4m_1408b4970 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d0f1d8[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* path);
void FUN_1408b39d0(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d0f1d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1408b39d0(path->request);
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1408b4970

// @f4 0x1408b49f0
namespace f4m_1408b49f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d0f0d8[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestCovered_DestinationNone* path);
void FUN_1408b39d0(void* request);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestCovered_DestinationNone* CombatPathT_CoveredPath_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d0f0d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1408b39d0(path->request);
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1408b49f0

// @f4 0x1408b4a70
namespace f4m_1408b4a70 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d0ee38[];
void FUN_1411d9840(CombatPathT_Path_RequestCovered_DestinationNone* path);
void FUN_1408b39d0(void* request);
void FUN_1411d8ee0(CombatPathT_Path_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestCovered_DestinationNone* CombatPathT_Path_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d0ee38;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1408b39d0(path->request);
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1408b4a70

// @f4 0x1408b4af0
namespace f4m_1408b4af0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408ab4f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408b4af0(void* apArg1, int apArg2)
{
    FUN_1408ab4f0(apArg1, apArg2);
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
}   // namespace f4m_1408b4af0

// @f4 0x1408b4b50
namespace f4m_1408b4b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408b3940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408b4b50(void* apArg1, int apArg2)
{
    FUN_1408b3940(apArg1, apArg2);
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
}   // namespace f4m_1408b4b50

// @f4 0x1408b4bb0
namespace f4m_1408b4bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411e36f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408b4bb0(void* apArg1, int apArg2)
{
    FUN_1411e36f0(apArg1, apArg2);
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
}   // namespace f4m_1408b4bb0

// @f4 0x1408b4c10
namespace f4m_1408b4c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408b3ab0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408b4c10(void* apArg1, int apArg2)
{
    FUN_1408b3ab0(apArg1, apArg2);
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
}   // namespace f4m_1408b4c10

// @f4 0x1408b4c70
namespace f4m_1408b4c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b11be0(void*);
void FUN_141b10fc0(void*);
void FUN_14108a530(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

struct SmallArrayHeapAllocatorCore
{
    uint32_t m_flags;
    uint32_t m_capacity;
    union
    {
        void* m_data;
        uint8_t m_inline[0x140];
    };

    void* QBuffer()
    {
        return (m_flags & 0x80000000u) ? (void*)m_inline : m_data;
    }
};

struct ShapeCollection
{
    SmallArrayHeapAllocatorCore m_allocator;
    uint32_t m_count;

    void Destroy()
    {
        if (m_allocator.QBuffer())
        {
            FUN_141b11be0(&m_allocator);
            m_count = 0;
        }
        FUN_141b10fc0(&m_count);
    }
};

struct CombatObject
{
    void* m_vfptr;
    uint32_t m_refCount;
};

class CombatPathingSearchArea : public CombatObject, public ShapeCollection
{
public:
    void* FUN_1408b4c70(unsigned int flags);
};

void* CombatPathingSearchArea::FUN_1408b4c70(unsigned int flags)
{
    Destroy();
    FUN_14108a530(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1408b4c70

// @f4 0x1408b4e00
namespace f4m_1408b4e00 {
// A BSTArray seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

// src: reasoned name. One 0x28-byte item of the array.
struct ArrayItem28 {
    char unk[0x28];
};

void FUN_1408b0ab0(ScrapArrayParts* array, uint32_t index, uint32_t count, const ArrayItem28& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x28-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t FUN_1408b4e00(ScrapArrayParts* array, const ArrayItem28& value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x28);
    if (index != 0xffffffff) {
        FUN_1408b0ab0(array, index, 1, value);
    }
    return index;
}
}   // namespace f4m_1408b4e00

// @f4 0x1408b4e70
namespace f4m_1408b4e70 {
namespace CombatMathUtilities
{
	class GenericShape;
}

// Small-buffer allocator: a capacity word (bit 31 set while the block is on the heap),
// then either the heap pointer or N bytes of inline storage.  src: PC_PDB_2019 0x1408b4e70
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity;
	union {
		void* heap;
		char local[N];
	} data;
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b4e70
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	uint32_t Add(const T& aValue);
};

typedef BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > GenericShapeArray;

void FUN_1408b0ca0(GenericShapeArray* array, uint32_t aiStartIndex, uint32_t aiCount,
	const CombatMathUtilities::GenericShape& aP0);

// Appends one element and returns its index, or 0xFFFFFFFF when the array cannot grow.
// src: PC_PDB_2019 0x1408b4e70
template <>
uint32_t GenericShapeArray::Add(const CombatMathUtilities::GenericShape& aValue)
{
	uint32_t cap = capacity;
	cap &= ~0x80000000u;

	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > functor(this);

	const uint32_t index = AddUninitialized(functor, cap, 0xA0);
	if (index != static_cast<uint32_t>(-1)) {
		FUN_1408b0ca0(this, index, 1, aValue);
	}
	return index;
}
}   // namespace f4m_1408b4e70

// @f4 0x1408b4ef0
namespace f4m_1408b4ef0 {
struct HashMap {
    uint8_t pad[0x20];
    void* buckets;
};

struct Owner {
    uint8_t pad[0xd8];
    HashMap map;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, int flag);
bool FUN_1400a79b0(HashMap* m, void* buckets, uint32_t hash, uint32_t* a, uint32_t* b, uint8_t* c);
void FUN_1400b3e50(HashMap* m);

bool FUN_1408b4ef0(Owner* self, uint32_t key)
{
    uint32_t hash;
    uint8_t found;
    HashMap* m = &self->map;
    FUN_141b107a0(&hash, key, 0);
    uint32_t h = hash;
    bool ok = FUN_1400a79b0(m, m->buckets, h, &key, &key, &found);
    while (!ok) {
        FUN_1400b3e50(m);
        ok = FUN_1400a79b0(m, m->buckets, h, &key, &key, &found);
    }
    return ok;
}
}   // namespace f4m_1408b4ef0
