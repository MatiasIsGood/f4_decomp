// src/f4staging/f4blk_140f80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f83030
namespace f4m_140f83030 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HeadTrackingOffHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83030

// @f4 0x140f83080
namespace f4m_140f83080 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HeadTrackingOnHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83080

// @f4 0x140f830d0
namespace f4m_140f830d0 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HeadTrackingRotationOffHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f830d0

// @f4 0x140f83120
namespace f4m_140f83120 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HeadTrackingRotationOnHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83120

// @f4 0x140f83170
namespace f4m_140f83170 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HitFrameHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83170

// @f4 0x140f831c0
namespace f4m_140f831c0 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HolotapeLoadedHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f831c0

// @f4 0x140f83210
namespace f4m_140f83210 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_IdleDialogueEnterHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83210

// @f4 0x140f83260
namespace f4m_140f83260 {
struct MemoryManager;

struct FactoryCreator
{
    const void* dispatch;

    FactoryCreator* FUN_140f83260(uint32_t flags);
};

extern const void* DAT_142d4cbf8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

FactoryCreator* FactoryCreator::FUN_140f83260(uint32_t flags)
{
    dispatch = DAT_142d4cbf8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140f83260

// @f4 0x140f832b0
namespace f4m_140f832b0 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_IdleFlavorHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f832b0

// @f4 0x140f83300
namespace f4m_140f83300 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_InterruptCastHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83300

// @f4 0x140f83350
namespace f4m_140f83350 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_JumpAnimEventHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83350

// @f4 0x140f833a0
namespace f4m_140f833a0 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_KillActorHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f833a0

// @f4 0x140f833f0
namespace f4m_140f833f0 {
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

class Actor;
class BSFixedString;

// Animation-event handler interface.
template <class Owner, class Key>
class IHandlerFunctor;

// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Creator of the kill-move end handler (BSTDerivedCreator, RTTI).
class KillMoveEndHandlerCreator : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >
{
public:
    IHandlerFunctor<Actor, BSFixedString>* Create();

    KillMoveEndHandlerCreator* FUN_140f833f0(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
KillMoveEndHandlerCreator* KillMoveEndHandlerCreator::FUN_140f833f0(uint32_t flags)
{
    this->IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140f833f0

// @f4 0x140f83440
namespace f4m_140f83440 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_KillMoveStartHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83440

// @f4 0x140f83490
namespace f4m_140f83490 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_KnockdownHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83490

// @f4 0x140f834e0
namespace f4m_140f834e0 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_KnockdownTargetHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f834e0

// @f4 0x140f83530
namespace f4m_140f83530 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_LeftHandSpellCastHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83530

// @f4 0x140f83580
namespace f4m_140f83580 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_LeftHandSpellFireHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
{
    object->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f83580

// @f4 0x140f835d0
namespace f4m_140f835d0 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_LoopingActivateHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f835d0

// @f4 0x140f83620
namespace f4m_140f83620 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_MotionDrivenHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83620

// @f4 0x140f83670
namespace f4m_140f83670 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_MountDismountEndHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83670

// @f4 0x140f836c0
namespace f4m_140f836c0 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_NPCAttachHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
{
    object->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f836c0

// @f4 0x140f83710
namespace f4m_140f83710 {
class Actor;
class BSFixedString;
template <class T0, class T1> class IHandlerFunctor;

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
//   BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_NPCDetachHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140f83710

// @f4 0x140f83760
namespace f4m_140f83760 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedAttackDialogueHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPairedAttackDialogueHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83760

// @f4 0x140f837b0
namespace f4m_140f837b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPairedStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f837b0

// @f4 0x140f83800
namespace f4m_140f83800 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PerformActivationHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPerformActivationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83800

// @f4 0x140f83850
namespace f4m_140f83850 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PickNewIdleHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPickNewIdleHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83850

// @f4 0x140f838a0
namespace f4m_140f838a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PipboyBootSequenceHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPipboyBootSequenceHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f838a0

// @f4 0x140f838f0
namespace f4m_140f838f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPitchOverrideEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f838f0

// @f4 0x140f83940
namespace f4m_140f83940 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPitchOverrideStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83940

// @f4 0x140f83990
namespace f4m_140f83990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerBedEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerBedEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83990

// @f4 0x140f839e0
namespace f4m_140f839e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerChairEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerChairEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f839e0

// @f4 0x140f83a30
namespace f4m_140f83a30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFastEquipSoundHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerFastEquipSoundHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83a30

// @f4 0x140f83a80
namespace f4m_140f83a80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFurnitureExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerFurnitureExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83a80

// @f4 0x140f83ad0
namespace f4m_140f83ad0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSightedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerSightedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83ad0

// @f4 0x140f83b20
namespace f4m_140f83b20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSneakStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerSneakStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83b20

// @f4 0x140f83b70
namespace f4m_140f83b70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerTerminalEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerTerminalEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83b70

// @f4 0x140f83bc0
namespace f4m_140f83bc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollAndGetUpHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRagdollAndGetUpHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83bc0

// @f4 0x140f83c10
namespace f4m_140f83c10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRagdollStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83c10

// @f4 0x140f83c60
namespace f4m_140f83c60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReadyStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VReadyStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83c60

// @f4 0x140f83cb0
namespace f4m_140f83cb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RecoilStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRecoilStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83cb0

// @f4 0x140f83d00
namespace f4m_140f83d00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReevaluateGraphStateHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VReevaluateGraphStateHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83d00

// @f4 0x140f83d50
namespace f4m_140f83d50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RelaxedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRelaxedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83d50

// @f4 0x140f83da0
namespace f4m_140f83da0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadCompleteHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VReloadCompleteHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83da0

// @f4 0x140f83df0
namespace f4m_140f83df0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VReloadStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83df0

// @f4 0x140f83e40
namespace f4m_140f83e40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RemoveRagdollHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRemoveRagdollHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83e40

// @f4 0x140f83e90
namespace f4m_140f83e90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRightHandSpellCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83e90

// @f4 0x140f83ee0
namespace f4m_140f83ee0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRightHandSpellFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83ee0

// @f4 0x140f83f30
namespace f4m_140f83f30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SandManKillHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VSandManKillHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83f30

// @f4 0x140f83f80
namespace f4m_140f83f80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SightedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VSightedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83f80

// @f4 0x140f83fd0
namespace f4m_140f83fd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SneakStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VSneakStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f83fd0
