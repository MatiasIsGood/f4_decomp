// src/f4staging/f4blk_141420000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14142d530
namespace f4m_14142d530 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7e875a23 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7e875a23* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_7e875a23* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7e875a23* CachedErrorMessageImpl_7e875a23::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14142d530

// @f4 0x14142d5a0
namespace f4m_14142d5a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9b68ddba {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9b68ddba* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_9b68ddba* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9b68ddba* CachedErrorMessageImpl_9b68ddba::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14142d5a0

// @f4 0x14142d610
namespace f4m_14142d610 {
// GameScript::ConcreteDelayFunctorFactory<AddItemFunctor, 19>
struct AddItemFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da6f18[];  // ConcreteDelayFunctorFactory<AddItemFunctor, 19> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(AddItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<AddItemFunctor,19>, virtual slot 0 (scalar deleting destructor)
AddItemFunctorFactory* AddItemFunctorFactory_ScalarDeletingDestructor(AddItemFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da6f18;
    FUN_1412d4980(0x13);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142d610

// @f4 0x14142d680
namespace f4m_14142d680 {
// GameScript::ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16>
struct ApplyHavokImpulseFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7a08[];  // ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ApplyHavokImpulseFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor,16>, virtual slot 0 (scalar deleting destructor)
ApplyHavokImpulseFunctorFactory* ApplyHavokImpulseFunctorFactory_ScalarDeletingDestructor(ApplyHavokImpulseFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7a08;
    FUN_1412d4980(0x10);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142d680

// @f4 0x14142d6f0
namespace f4m_14142d6f0 {
// GameScript::ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27>
struct ClearDestructionFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7ca8[];  // ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ClearDestructionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ClearDestructionFunctor,27>, virtual slot 0 (scalar deleting destructor)
ClearDestructionFunctorFactory* ClearDestructionFunctorFactory_ScalarDeletingDestructor(ClearDestructionFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7ca8;
    FUN_1412d4980(0x1b);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142d6f0

// @f4 0x14142d760
namespace f4m_14142d760 {
// GameScript::ConcreteDelayFunctorFactory<DamageObjectFunctor, 2>
struct DamageObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7598[];  // ConcreteDelayFunctorFactory<DamageObjectFunctor, 2> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DamageObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DamageObjectFunctor,2>, virtual slot 0 (scalar deleting destructor)
DamageObjectFunctorFactory* DamageObjectFunctorFactory_ScalarDeletingDestructor(DamageObjectFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7598;
    FUN_1412d4980(0x2);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142d760

// @f4 0x14142d7d0
namespace f4m_14142d7d0 {
// GameScript::ConcreteDelayFunctorFactory<DeleteFunctor, 5>
struct DeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da76d8[];  // ConcreteDelayFunctorFactory<DeleteFunctor, 5> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DeleteFunctor,5>, virtual slot 0 (scalar deleting destructor)
DeleteFunctorFactory* DeleteFunctorFactory_ScalarDeletingDestructor(DeleteFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da76d8;
    FUN_1412d4980(0x5);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142d7d0

// @f4 0x14142d840
namespace f4m_14142d840 {
// GameScript::ConcreteDelayFunctorFactory<DisableFunctor, 4>
struct DisableFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7678[];  // ConcreteDelayFunctorFactory<DisableFunctor, 4> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DisableFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DisableFunctor,4>, virtual slot 0 (scalar deleting destructor)
DisableFunctorFactory* DisableFunctorFactory_ScalarDeletingDestructor(DisableFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7678;
    FUN_1412d4980(0x4);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142d840

// @f4 0x14142d8b0
namespace f4m_14142d8b0 {
// GameScript::ConcreteDelayFunctorFactory<DropObjectFunctor, 12>
struct DropObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7898[];  // ConcreteDelayFunctorFactory<DropObjectFunctor, 12> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DropObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropObjectFunctor,12>, virtual slot 0 (scalar deleting destructor)
DropObjectFunctorFactory* DropObjectFunctorFactory_ScalarDeletingDestructor(DropObjectFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7898;
    FUN_1412d4980(0xc);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142d8b0

// @f4 0x14142d920
namespace f4m_14142d920 {
// GameScript::ConcreteDelayFunctorFactory<DropRefFunctor, 30>
struct DropRefFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7288[];  // ConcreteDelayFunctorFactory<DropRefFunctor, 30> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DropRefFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropRefFunctor,30>, virtual slot 0 (scalar deleting destructor)
DropRefFunctorFactory* DropRefFunctorFactory_ScalarDeletingDestructor(DropRefFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7288;
    FUN_1412d4980(0x1e);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142d920

// @f4 0x14142d990
namespace f4m_14142d990 {
// GameScript::ConcreteDelayFunctorFactory<EnableFunctor, 3>
struct EnableFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7618[];  // ConcreteDelayFunctorFactory<EnableFunctor, 3> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(EnableFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<EnableFunctor,3>, virtual slot 0 (scalar deleting destructor)
EnableFunctorFactory* EnableFunctorFactory_ScalarDeletingDestructor(EnableFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7618;
    FUN_1412d4980(0x3);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142d990

// @f4 0x14142da00
namespace f4m_14142da00 {
// GameScript::ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15>
struct ForceAddRemoveRagdollFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7958[];  // ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ForceAddRemoveRagdollFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor,15>, virtual slot 0 (scalar deleting destructor)
ForceAddRemoveRagdollFunctorFactory* ForceAddRemoveRagdollFunctorFactory_ScalarDeletingDestructor(ForceAddRemoveRagdollFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7958;
    FUN_1412d4980(0xf);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142da00

// @f4 0x14142da70
namespace f4m_14142da70 {
// GameScript::ConcreteDelayFunctorFactory<MoveToFunctor, 0>
struct MoveToFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7400[];  // ConcreteDelayFunctorFactory<MoveToFunctor, 0> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(MoveToFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToFunctor,0>, virtual slot 0 (scalar deleting destructor)
MoveToFunctorFactory* MoveToFunctorFactory_ScalarDeletingDestructor(MoveToFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7400;
    FUN_1412d4980(0x0);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142da70

// @f4 0x14142dae0
namespace f4m_14142dae0 {
// GameScript::ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26>
struct MoveToNearestNavmeshLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7510[];  // ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(MoveToNearestNavmeshLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor,26>, virtual slot 0 (scalar deleting destructor)
MoveToNearestNavmeshLocFunctorFactory* MoveToNearestNavmeshLocFunctorFactory_ScalarDeletingDestructor(MoveToNearestNavmeshLocFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7510;
    FUN_1412d4980(0x1a);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142dae0

// @f4 0x14142db50
namespace f4m_14142db50 {
// GameScript::ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1>
struct MoveToOwnEditorLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da74a0[];  // ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(MoveToOwnEditorLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor,1>, virtual slot 0 (scalar deleting destructor)
MoveToOwnEditorLocFunctorFactory* MoveToOwnEditorLocFunctorFactory_ScalarDeletingDestructor(MoveToOwnEditorLocFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da74a0;
    FUN_1412d4980(0x1);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142db50

// @f4 0x14142dbc0
namespace f4m_14142dbc0 {
// GameScript::ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9>
struct NonLatentDeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7758[];  // ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(NonLatentDeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<NonLatentDeleteFunctor,9>, virtual slot 0 (scalar deleting destructor)
NonLatentDeleteFunctorFactory* NonLatentDeleteFunctorFactory_ScalarDeletingDestructor(NonLatentDeleteFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7758;
    FUN_1412d4980(0x9);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142dbc0

// @f4 0x14142dc30
namespace f4m_14142dc30 {
// GameScript::ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29>
struct RemoveComponentFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da71a8[];  // ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(RemoveComponentFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveComponentFunctor,29>, virtual slot 0 (scalar deleting destructor)
RemoveComponentFunctorFactory* RemoveComponentFunctorFactory_ScalarDeletingDestructor(RemoveComponentFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da71a8;
    FUN_1412d4980(0x1d);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142dc30

// @f4 0x14142dca0
namespace f4m_14142dca0 {
// GameScript::ConcreteDelayFunctorFactory<RemoveItemFunctor, 23>
struct RemoveItemFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7088[];  // ConcreteDelayFunctorFactory<RemoveItemFunctor, 23> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(RemoveItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveItemFunctor,23>, virtual slot 0 (scalar deleting destructor)
RemoveItemFunctorFactory* RemoveItemFunctorFactory_ScalarDeletingDestructor(RemoveItemFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7088;
    FUN_1412d4980(0x17);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142dca0

// @f4 0x14142dd10
namespace f4m_14142dd10 {
struct MemoryManager;

struct DelayFunctorFactory
{
    const void* vtable;

    DelayFunctorFactory* FUN_14142dd10(uint32_t flags);
};

extern const char DAT_142da7b68;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1412d4980(int32_t functorType);
void FUN_1412d48a0(DelayFunctorFactory* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

DelayFunctorFactory* DelayFunctorFactory::FUN_14142dd10(uint32_t flags)
{
    const int32_t resetFunctor = 0x11;
    vtable = &DAT_142da7b68;
    FUN_1412d4980(resetFunctor);
    FUN_1412d48a0(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14142dd10

// @f4 0x14142dd80
namespace f4m_14142dd80 {
// GameScript::ConcreteDelayFunctorFactory<SetAngleFunctor, 7>
struct SetAngleFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7830[];  // ConcreteDelayFunctorFactory<SetAngleFunctor, 7> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(SetAngleFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetAngleFunctor,7>, virtual slot 0 (scalar deleting destructor)
SetAngleFunctorFactory* SetAngleFunctorFactory_ScalarDeletingDestructor(SetAngleFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7830;
    FUN_1412d4980(0x7);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142dd80

// @f4 0x14142ddf0
namespace f4m_14142ddf0 {
// GameScript::ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8>
struct SetMotionTypeFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da9590[];  // ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(SetMotionTypeFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetMotionTypeFunctor,8>, virtual slot 0 (scalar deleting destructor)
SetMotionTypeFunctorFactory* SetMotionTypeFunctorFactory_ScalarDeletingDestructor(SetMotionTypeFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da9590;
    FUN_1412d4980(0x8);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142ddf0

// @f4 0x14142de60
namespace f4m_14142de60 {
// GameScript::ConcreteDelayFunctorFactory<SetPositionFunctor, 6>
struct SetPositionFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da77c0[];  // ConcreteDelayFunctorFactory<SetPositionFunctor, 6> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(SetPositionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetPositionFunctor,6>, virtual slot 0 (scalar deleting destructor)
SetPositionFunctorFactory* SetPositionFunctorFactory_ScalarDeletingDestructor(SetPositionFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da77c0;
    FUN_1412d4980(0x6);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142de60

// @f4 0x14142ded0
namespace f4m_14142ded0 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142da93a8[];

void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* memory, bool aligned);

// ConcreteDelayFunctorFactory<SetScaleFunctor, 11> (src: RTTI)
struct SetScaleFunctorFactory
{
    const void* const* vtable;

    void* FUN_14142ded0(uint32_t flags);
};

void FUN_1412d4980(int functorType);
void FUN_1412d48a0(SetScaleFunctorFactory* factory);

void* SetScaleFunctorFactory::FUN_14142ded0(uint32_t flags)
{
    vtable = DAT_142da93a8;
    FUN_1412d4980(11);
    FUN_1412d48a0(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14142ded0

// @f4 0x14142df40
namespace f4m_14142df40 {
// GameScript::ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24>
struct WaitFor3DFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7be8[];  // ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(WaitFor3DFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitFor3DFunctor,24>, virtual slot 0 (scalar deleting destructor)
WaitFor3DFunctorFactory* WaitFor3DFunctorFactory_ScalarDeletingDestructor(WaitFor3DFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7be8;
    FUN_1412d4980(0x18);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142df40

// @f4 0x14142dfb0
namespace f4m_14142dfb0 {
// GameScript::ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28>
struct WaitForResourceRecalcFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7c48[];  // ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(WaitForResourceRecalcFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor,28>, virtual slot 0 (scalar deleting destructor)
WaitForResourceRecalcFunctorFactory* WaitForResourceRecalcFunctorFactory_ScalarDeletingDestructor(WaitForResourceRecalcFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da7c48;
    FUN_1412d4980(0x1c);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14142dfb0
