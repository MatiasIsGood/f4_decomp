// src/f4staging/f4blk_140f80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f82040
namespace f4m_140f82040 {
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
//   BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_AttackStateChangeHandler4_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82040

// @f4 0x140f82090
namespace f4m_140f82090 {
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
//   BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_AttackStateChangeHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82090

// @f4 0x140f820e0
namespace f4m_140f820e0 {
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
//   BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_AttackStopHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f820e0

// @f4 0x140f82130
namespace f4m_140f82130 {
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
//   BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_AttackWinEndHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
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
}   // namespace f4m_140f82130

// @f4 0x140f82180
namespace f4m_140f82180 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

class Actor;
class BSFixedString;

template <class Receiver, class Event>
class IHandlerFunctor;

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    IBSTCreator* FUN_140f82180(uint32_t deletionFlags);
};

typedef IHandlerFunctor<Actor, BSFixedString> ActorEventHandler;

template <>
IBSTCreator<ActorEventHandler>* IBSTCreator<ActorEventHandler>::FUN_140f82180(uint32_t deletionFlags)
{
    this->IBSTCreator::~IBSTCreator();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140f82180

// @f4 0x140f821d0
namespace f4m_140f821d0 {
// BSTDerivedCreator<AwakeSoundFadeHandler,IHandlerFunctor<Actor,BSFixedString> >  // src: PDB 1.10.155
struct AwakeSoundFadeCreator
{
    const void* vftable;  // 0x00  // src: PDB 1.10.155
};

// IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142d4cbf8[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* cbuffer, void* memory, bool aligned);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(void* cbuffer, void* initFence);

// BSTDerivedCreator<AwakeSoundFadeHandler,IHandlerFunctor<Actor,BSFixedString> >::`scalar deleting destructor'  // src: PDB 1.10.155
AwakeSoundFadeCreator* FUN_140f821d0(AwakeSoundFadeCreator* thisPtr, unsigned int flags)
{
    thisPtr->vftable = DAT_142d4cbf8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_140f821d0

// @f4 0x140f82220
namespace f4m_140f82220 {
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
//   BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_AwakeSoundPauseHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82220

// @f4 0x140f82270
namespace f4m_140f82270 {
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
//   BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_AwakeSoundResumeHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82270

// @f4 0x140f822c0
namespace f4m_140f822c0 {
struct HandlerCreator
{
    const void* dispatch;
};

struct MemoryManager;

extern const void* DAT_142d4cbf8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

HandlerCreator* FUN_140f822c0(HandlerCreator* creator, uint32_t deletionFlags)
{
    creator->dispatch = DAT_142d4cbf8;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140f822c0

// @f4 0x140f82310
namespace f4m_140f82310 {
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
//   BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_BedEnterHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82310

// @f4 0x140f82360
namespace f4m_140f82360 {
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
//   BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_BedFurnitureExitHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82360

// @f4 0x140f823b0
namespace f4m_140f823b0 {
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
//   BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_BowDrawnHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f823b0

// @f4 0x140f82400
namespace f4m_140f82400 {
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
//   BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_BowReleaseHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82400

// @f4 0x140f82450
namespace f4m_140f82450 {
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
//   BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_BowZoomStartHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82450

// @f4 0x140f824a0
namespace f4m_140f824a0 {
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
//   BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_BowZoomStopHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f824a0

// @f4 0x140f824f0
namespace f4m_140f824f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraOverrideStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCameraOverrideStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f824f0

// @f4 0x140f82540
namespace f4m_140f82540 {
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
//   BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_CameraOverrideStopHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82540

// @f4 0x140f82590
namespace f4m_140f82590 {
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
//   BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_CameraShakeHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82590

// @f4 0x140f825e0
namespace f4m_140f825e0 {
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
//   BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_ChairEnterHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f825e0

// @f4 0x140f82630
namespace f4m_140f82630 {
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
//   BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_ChairFurnitureExitHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82630

// @f4 0x140f82680
namespace f4m_140f82680 {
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
//   BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_CullFurnitureBoneHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82680

// @f4 0x140f826d0
namespace f4m_140f826d0 {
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
//   BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_CullWeaponsHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f826d0

// @f4 0x140f82720
namespace f4m_140f82720 {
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
//   BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_DeathEmoteHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82720

// @f4 0x140f82770
namespace f4m_140f82770 {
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
//   BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_DeathStopHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82770

// @f4 0x140f827c0
namespace f4m_140f827c0 {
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
//   BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_DesyncInteractionHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f827c0

// @f4 0x140f82810
namespace f4m_140f82810 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

class Actor;
class BSFixedString;

template <class TTarget, class TArgument>
class IHandlerFunctor;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

class DisableCharacterBumperHandler;

class DisableCharacterBumperHandlerCreator : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >
{
public:
    virtual ~DisableCharacterBumperHandlerCreator() {}
    virtual IHandlerFunctor<Actor, BSFixedString>* Create() { return 0; }
};

DisableCharacterBumperHandlerCreator* FUN_140f82810(DisableCharacterBumperHandlerCreator* creator, unsigned int flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140f82810

// @f4 0x140f82860
namespace f4m_140f82860 {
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
//   BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_DisableCharacterPitchHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82860

// @f4 0x140f828b0
namespace f4m_140f828b0 {
struct MemoryManager;

struct FactoryCreator
{
    const void* dispatch;

    FactoryCreator* FUN_140f828b0(uint32_t flags);
};

extern const void* DAT_142d4cbf8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

FactoryCreator* FactoryCreator::FUN_140f828b0(uint32_t flags)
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
}   // namespace f4m_140f828b0

// @f4 0x140f82900
namespace f4m_140f82900 {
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
//   BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_DoNotInterruptAnimationHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82900

// @f4 0x140f82950
namespace f4m_140f82950 {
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
//   BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_EjectShellCasingHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82950

// @f4 0x140f829a0
namespace f4m_140f829a0 {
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
//   BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_EnableCharacterBumperHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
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
}   // namespace f4m_140f829a0

// @f4 0x140f829f0
namespace f4m_140f829f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterPitchHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VEnableCharacterPitchHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f829f0

// @f4 0x140f82a40
namespace f4m_140f82a40 {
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
//   BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_EnableCollisionHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82a40

// @f4 0x140f82a90
namespace f4m_140f82a90 {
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
//   BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_EndSummonAnimationHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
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
}   // namespace f4m_140f82a90

// @f4 0x140f82ae0
namespace f4m_140f82ae0 {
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
//   BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FaceEmotionalIdleHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82ae0

// @f4 0x140f82b30
namespace f4m_140f82b30 {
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
//   BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionEndHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82b30

// @f4 0x140f82b80
namespace f4m_140f82b80 {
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
//   BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionEntryEndHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82b80

// @f4 0x140f82bd0
namespace f4m_140f82bd0 {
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
//   BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionGrabHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82bd0

// @f4 0x140f82c20
namespace f4m_140f82c20 {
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
//   BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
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
}   // namespace f4m_140f82c20

// @f4 0x140f82c70
namespace f4m_140f82c70 {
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
//   BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionReleaseHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82c70

// @f4 0x140f82cc0
namespace f4m_140f82cc0 {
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
//   BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightCrashLandStartHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82cc0

// @f4 0x140f82d10
namespace f4m_140f82d10 {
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
//   BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightCruisingHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82d10

// @f4 0x140f82d60
namespace f4m_140f82d60 {
// Virtual slot 0 (scalar deleting destructor) of the flight-hovering handler creator: runs the creator base
// destructor and, when bit 0 of a_flags is set, returns the object to the pooled heap.

class Actor;         // src: RTTI
class BSFixedString;  // src: RTTI

struct HeapPool
{
	void FUN_141b0f450(int32_t* a_initState);
	void FUN_141b0f2e0(void* a_memory, int32_t a_flags);
};

extern HeapPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

template <class T, class Arg>
class IHandlerFunctor;  // src: RTTI

template <class T>
class IBSTCreator  // src: RTTI
{
public:
	virtual ~IBSTCreator() {}
	virtual T* Create();
};

class FlightHoveringHandlerCreator : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >
{
public:
	FlightHoveringHandlerCreator* FUN_140f82d60(uint32_t a_flags);
};

FlightHoveringHandlerCreator* FlightHoveringHandlerCreator::FUN_140f82d60(uint32_t a_flags)
{
	this->IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >::~IBSTCreator();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(this, 0);
	}
	return this;
}
}   // namespace f4m_140f82d60

// @f4 0x140f82db0
namespace f4m_140f82db0 {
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
//   BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightLandEndHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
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
}   // namespace f4m_140f82db0

// @f4 0x140f82e00
namespace f4m_140f82e00 {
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
//   BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightLandHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82e00

// @f4 0x140f82e50
namespace f4m_140f82e50 {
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
//   BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightLandingHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82e50

// @f4 0x140f82ea0
namespace f4m_140f82ea0 {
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
//   BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightPerchingHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82ea0

// @f4 0x140f82ef0
namespace f4m_140f82ef0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightTakeOffHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightTakeOffHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f82ef0

// @f4 0x140f82f40
namespace f4m_140f82f40 {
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
//   BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_GetUpEndHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82f40

// @f4 0x140f82f90
namespace f4m_140f82f90 {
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
//   BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_GetUpStartHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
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
}   // namespace f4m_140f82f90

// @f4 0x140f82fe0
namespace f4m_140f82fe0 {
struct Creator
{
    const void* const* vtable;
};

struct MemoryManager;
extern const void* const DAT_142d4cbf8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

Creator* FUN_140f82fe0(Creator* creator, uint32_t deletionFlags)
{
    creator->vtable = DAT_142d4cbf8;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140f82fe0
