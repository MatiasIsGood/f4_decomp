// src/f4staging/f4blk_140f80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f86000
namespace f4m_140f86000 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVIdleDialogueExitHandler@@)
class IdleDialogueExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~IdleDialogueExitHandler() {}
};

// src: RTTI (slot 0 of IdleDialogueExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IdleDialogueExitHandler* object, unsigned int flags)
{
    object->IdleDialogueExitHandler::~IdleDialogueExitHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86000

// @f4 0x140f86050
namespace f4m_140f86050 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVIdleFlavorHandler@@)
class IdleFlavorHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~IdleFlavorHandler() {}
};

// src: RTTI (slot 0 of IdleFlavorHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IdleFlavorHandler* object, unsigned int flags)
{
    object->IdleFlavorHandler::~IdleFlavorHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86050

// @f4 0x140f860a0
namespace f4m_140f860a0 {
class Actor;
class BSFixedString;

template <class Receiver, class Event>
struct IHandlerFunctor
{
    virtual ~IHandlerFunctor() {}
    IHandlerFunctor* FUN_140f860a0(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

template <>
IHandlerFunctor<Actor, BSFixedString>*
IHandlerFunctor<Actor, BSFixedString>::FUN_140f860a0(uint32_t flags)
{
    this->IHandlerFunctor::~IHandlerFunctor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140f860a0

// @f4 0x140f860f0
namespace f4m_140f860f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVJumpAnimEventHandler@@)
class JumpAnimEventHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~JumpAnimEventHandler() {}
};

// src: RTTI (slot 0 of JumpAnimEventHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(JumpAnimEventHandler* object, unsigned int flags)
{
    object->JumpAnimEventHandler::~JumpAnimEventHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f860f0

// @f4 0x140f86140
namespace f4m_140f86140 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKillActorHandler@@)
class KillActorHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KillActorHandler() {}
};

// src: RTTI (slot 0 of KillActorHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KillActorHandler* object, unsigned int flags)
{
    object->KillActorHandler::~KillActorHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86140

// @f4 0x140f86190
namespace f4m_140f86190 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKillMoveEndHandler@@)
class KillMoveEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KillMoveEndHandler() {}
};

// src: RTTI (slot 0 of KillMoveEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KillMoveEndHandler* object, unsigned int flags)
{
    object->KillMoveEndHandler::~KillMoveEndHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86190

// @f4 0x140f861e0
namespace f4m_140f861e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKillMoveStartHandler@@)
class KillMoveStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KillMoveStartHandler() {}
};

// src: RTTI (slot 0 of KillMoveStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KillMoveStartHandler* object, unsigned int flags)
{
    object->KillMoveStartHandler::~KillMoveStartHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f861e0

// @f4 0x140f86230
namespace f4m_140f86230 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKnockdownHandler@@)
class KnockdownHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KnockdownHandler() {}
};

// src: RTTI (slot 0 of KnockdownHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KnockdownHandler* object, unsigned int flags)
{
    object->KnockdownHandler::~KnockdownHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86230

// @f4 0x140f86280
namespace f4m_140f86280 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKnockdownTargetHandler@@)
class KnockdownTargetHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KnockdownTargetHandler() {}
};

// src: RTTI (slot 0 of KnockdownTargetHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KnockdownTargetHandler* object, unsigned int flags)
{
    object->KnockdownTargetHandler::~KnockdownTargetHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86280

// @f4 0x140f862d0
namespace f4m_140f862d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVLeftHandSpellCastHandler@@)
class LeftHandSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~LeftHandSpellCastHandler() {}
};

// src: RTTI (slot 0 of LeftHandSpellCastHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LeftHandSpellCastHandler* object, unsigned int flags)
{
    object->LeftHandSpellCastHandler::~LeftHandSpellCastHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f862d0

// @f4 0x140f86320
namespace f4m_140f86320 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVLeftHandSpellFireHandler@@)
class LeftHandSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~LeftHandSpellFireHandler() {}
};

// src: RTTI (slot 0 of LeftHandSpellFireHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LeftHandSpellFireHandler* object, unsigned int flags)
{
    object->LeftHandSpellFireHandler::~LeftHandSpellFireHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86320

// @f4 0x140f86370
namespace f4m_140f86370 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVLoopingActivateHandler@@)
class LoopingActivateHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~LoopingActivateHandler() {}
};

// src: RTTI (slot 0 of LoopingActivateHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LoopingActivateHandler* object, unsigned int flags)
{
    object->LoopingActivateHandler::~LoopingActivateHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86370

// @f4 0x140f863c0
namespace f4m_140f863c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVMotionDrivenHandler@@)
class MotionDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~MotionDrivenHandler() {}
};

// src: RTTI (slot 0 of MotionDrivenHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MotionDrivenHandler* object, unsigned int flags)
{
    object->MotionDrivenHandler::~MotionDrivenHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f863c0

// @f4 0x140f86410
namespace f4m_140f86410 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVMountDismountEndHandler@@)
class MountDismountEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~MountDismountEndHandler() {}
};

// src: RTTI (slot 0 of MountDismountEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MountDismountEndHandler* object, unsigned int flags)
{
    object->MountDismountEndHandler::~MountDismountEndHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86410

// @f4 0x140f86460
namespace f4m_140f86460 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVNPCAttachHandler@@)
class NPCAttachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~NPCAttachHandler() {}
};

// src: RTTI (slot 0 of NPCAttachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NPCAttachHandler* object, unsigned int flags)
{
    object->NPCAttachHandler::~NPCAttachHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86460

// @f4 0x140f864b0
namespace f4m_140f864b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVNPCDetachHandler@@)
class NPCDetachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~NPCDetachHandler() {}
};

// src: RTTI (slot 0 of NPCDetachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NPCDetachHandler* object, unsigned int flags)
{
    object->NPCDetachHandler::~NPCDetachHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f864b0

// @f4 0x140f86500
namespace f4m_140f86500 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPairedAttackDialogueHandler@@)
class PairedAttackDialogueHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PairedAttackDialogueHandler() {}
};

// src: RTTI (slot 0 of PairedAttackDialogueHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PairedAttackDialogueHandler* object, unsigned int flags)
{
    object->PairedAttackDialogueHandler::~PairedAttackDialogueHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86500

// @f4 0x140f86550
namespace f4m_140f86550 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPairedStopHandler@@)
class PairedStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PairedStopHandler() {}
};

// src: RTTI (slot 0 of PairedStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PairedStopHandler* object, unsigned int flags)
{
    object->PairedStopHandler::~PairedStopHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86550

// @f4 0x140f865a0
namespace f4m_140f865a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPerformActivationHandler@@)
class PerformActivationHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PerformActivationHandler() {}
};

// src: RTTI (slot 0 of PerformActivationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PerformActivationHandler* object, unsigned int flags)
{
    object->PerformActivationHandler::~PerformActivationHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f865a0

// @f4 0x140f865f0
namespace f4m_140f865f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPickNewIdleHandler@@)
class PickNewIdleHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PickNewIdleHandler() {}
};

// src: RTTI (slot 0 of PickNewIdleHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PickNewIdleHandler* object, unsigned int flags)
{
    object->PickNewIdleHandler::~PickNewIdleHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f865f0

// @f4 0x140f86640
namespace f4m_140f86640 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPipboyBootSequenceHandler@@)
class PipboyBootSequenceHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PipboyBootSequenceHandler() {}
};

// src: RTTI (slot 0 of PipboyBootSequenceHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyBootSequenceHandler* object, unsigned int flags)
{
    object->PipboyBootSequenceHandler::~PipboyBootSequenceHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86640

// @f4 0x140f86690
namespace f4m_140f86690 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPitchOverrideEndHandler@@)
class PitchOverrideEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PitchOverrideEndHandler() {}
};

// src: RTTI (slot 0 of PitchOverrideEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PitchOverrideEndHandler* object, unsigned int flags)
{
    object->PitchOverrideEndHandler::~PitchOverrideEndHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86690

// @f4 0x140f866e0
namespace f4m_140f866e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPitchOverrideStartHandler@@)
class PitchOverrideStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PitchOverrideStartHandler() {}
};

// src: RTTI (slot 0 of PitchOverrideStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PitchOverrideStartHandler* object, unsigned int flags)
{
    object->PitchOverrideStartHandler::~PitchOverrideStartHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f866e0

// @f4 0x140f86730
namespace f4m_140f86730 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVBedEnterHandler@@)
class BedEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BedEnterHandler() {}
};

// src: RTTI (.?AVPlayerBedEnterHandler@@)
class PlayerBedEnterHandler : public BedEnterHandler {
public:
    virtual ~PlayerBedEnterHandler() {}
};

// src: RTTI (slot 0 of PlayerBedEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerBedEnterHandler* object, unsigned int flags)
{
    object->PlayerBedEnterHandler::~PlayerBedEnterHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86730

// @f4 0x140f86780
namespace f4m_140f86780 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVChairEnterHandler@@)
class ChairEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ChairEnterHandler() {}
};

// src: RTTI (.?AVPlayerChairEnterHandler@@)
class PlayerChairEnterHandler : public ChairEnterHandler {
public:
    virtual ~PlayerChairEnterHandler() {}
};

// src: RTTI (slot 0 of PlayerChairEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerChairEnterHandler* object, unsigned int flags)
{
    object->PlayerChairEnterHandler::~PlayerChairEnterHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86780

// @f4 0x140f867d0
namespace f4m_140f867d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerFastEquipSoundHandler@@)
class PlayerFastEquipSoundHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerFastEquipSoundHandler() {}
};

// src: RTTI (slot 0 of PlayerFastEquipSoundHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerFastEquipSoundHandler* object, unsigned int flags)
{
    object->PlayerFastEquipSoundHandler::~PlayerFastEquipSoundHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f867d0

// @f4 0x140f86820
namespace f4m_140f86820 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerFurnitureExitHandler@@)
class PlayerFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerFurnitureExitHandler() {}
};

// src: RTTI (slot 0 of PlayerFurnitureExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerFurnitureExitHandler* object, unsigned int flags)
{
    object->PlayerFurnitureExitHandler::~PlayerFurnitureExitHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86820

// @f4 0x140f86870
namespace f4m_140f86870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerSightedStateChangeHandler@@)
class PlayerSightedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerSightedStateChangeHandler() {}
};

// src: RTTI (slot 0 of PlayerSightedStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerSightedStateChangeHandler* object, unsigned int flags)
{
    object->PlayerSightedStateChangeHandler::~PlayerSightedStateChangeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86870

// @f4 0x140f868c0
namespace f4m_140f868c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerSneakStateChangeHandler@@)
class PlayerSneakStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerSneakStateChangeHandler() {}
};

// src: RTTI (slot 0 of PlayerSneakStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerSneakStateChangeHandler* object, unsigned int flags)
{
    object->PlayerSneakStateChangeHandler::~PlayerSneakStateChangeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f868c0

// @f4 0x140f86910
namespace f4m_140f86910 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerTerminalEnterHandler@@)
class PlayerTerminalEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerTerminalEnterHandler() {}
};

// src: RTTI (slot 0 of PlayerTerminalEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerTerminalEnterHandler* object, unsigned int flags)
{
    object->PlayerTerminalEnterHandler::~PlayerTerminalEnterHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86910

// @f4 0x140f86960
namespace f4m_140f86960 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRagdollAndGetUpHandler@@)
class RagdollAndGetUpHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RagdollAndGetUpHandler() {}
};

// src: RTTI (slot 0 of RagdollAndGetUpHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RagdollAndGetUpHandler* object, unsigned int flags)
{
    object->RagdollAndGetUpHandler::~RagdollAndGetUpHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86960

// @f4 0x140f869b0
namespace f4m_140f869b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRagdollStartHandler@@)
class RagdollStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RagdollStartHandler() {}
};

// src: RTTI (slot 0 of RagdollStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RagdollStartHandler* object, unsigned int flags)
{
    object->RagdollStartHandler::~RagdollStartHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f869b0

// @f4 0x140f86a00
namespace f4m_140f86a00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVReadyStateChangeHandler@@)
class ReadyStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ReadyStateChangeHandler() {}
};

// src: RTTI (slot 0 of ReadyStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReadyStateChangeHandler* object, unsigned int flags)
{
    object->ReadyStateChangeHandler::~ReadyStateChangeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86a00

// @f4 0x140f86a50
namespace f4m_140f86a50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRecoilStopHandler@@)
class RecoilStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RecoilStopHandler() {}
};

// src: RTTI (slot 0 of RecoilStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RecoilStopHandler* object, unsigned int flags)
{
    object->RecoilStopHandler::~RecoilStopHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86a50

// @f4 0x140f86aa0
namespace f4m_140f86aa0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVReevaluateGraphStateHandler@@)
class ReevaluateGraphStateHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ReevaluateGraphStateHandler() {}
};

// src: RTTI (slot 0 of ReevaluateGraphStateHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReevaluateGraphStateHandler* object, unsigned int flags)
{
    object->ReevaluateGraphStateHandler::~ReevaluateGraphStateHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86aa0

// @f4 0x140f86af0
namespace f4m_140f86af0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRelaxedStateChangeHandler@@)
class RelaxedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RelaxedStateChangeHandler() {}
};

// src: RTTI (slot 0 of RelaxedStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RelaxedStateChangeHandler* object, unsigned int flags)
{
    object->RelaxedStateChangeHandler::~RelaxedStateChangeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86af0

// @f4 0x140f86b40
namespace f4m_140f86b40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVReloadCompleteHandler@@)
class ReloadCompleteHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ReloadCompleteHandler() {}
};

// src: RTTI (slot 0 of ReloadCompleteHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReloadCompleteHandler* object, unsigned int flags)
{
    object->ReloadCompleteHandler::~ReloadCompleteHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86b40

// @f4 0x140f86b90
namespace f4m_140f86b90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVReloadStateChangeHandler@@)
class ReloadStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ReloadStateChangeHandler() {}
};

// src: RTTI (slot 0 of ReloadStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReloadStateChangeHandler* object, unsigned int flags)
{
    object->ReloadStateChangeHandler::~ReloadStateChangeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86b90

// @f4 0x140f86be0
namespace f4m_140f86be0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRemoveRagdollHandler@@)
class RemoveRagdollHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RemoveRagdollHandler() {}
};

// src: RTTI (slot 0 of RemoveRagdollHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RemoveRagdollHandler* object, unsigned int flags)
{
    object->RemoveRagdollHandler::~RemoveRagdollHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86be0

// @f4 0x140f86c30
namespace f4m_140f86c30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRightHandSpellCastHandler@@)
class RightHandSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RightHandSpellCastHandler() {}
};

// src: RTTI (slot 0 of RightHandSpellCastHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RightHandSpellCastHandler* object, unsigned int flags)
{
    object->RightHandSpellCastHandler::~RightHandSpellCastHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86c30

// @f4 0x140f86c80
namespace f4m_140f86c80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRightHandSpellFireHandler@@)
class RightHandSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RightHandSpellFireHandler() {}
};

// src: RTTI (slot 0 of RightHandSpellFireHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RightHandSpellFireHandler* object, unsigned int flags)
{
    object->RightHandSpellFireHandler::~RightHandSpellFireHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86c80

// @f4 0x140f86cd0
namespace f4m_140f86cd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSandManKillHandler@@)
class SandManKillHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SandManKillHandler() {}
};

// src: RTTI (slot 0 of SandManKillHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SandManKillHandler* object, unsigned int flags)
{
    object->SandManKillHandler::~SandManKillHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86cd0

// @f4 0x140f86d20
namespace f4m_140f86d20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSightedStateChangeHandler@@)
class SightedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SightedStateChangeHandler() {}
};

// src: RTTI (slot 0 of SightedStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SightedStateChangeHandler* object, unsigned int flags)
{
    object->SightedStateChangeHandler::~SightedStateChangeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86d20

// @f4 0x140f86d70
namespace f4m_140f86d70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSneakStateChangeHandler@@)
class SneakStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SneakStateChangeHandler() {}
};

// src: RTTI (slot 0 of SneakStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SneakStateChangeHandler* object, unsigned int flags)
{
    object->SneakStateChangeHandler::~SneakStateChangeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86d70

// @f4 0x140f86dc0
namespace f4m_140f86dc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVStaggeredStopHandler@@)
class StaggeredStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~StaggeredStopHandler() {}
};

// src: RTTI (slot 0 of StaggeredStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StaggeredStopHandler* object, unsigned int flags)
{
    object->StaggeredStopHandler::~StaggeredStopHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86dc0

// @f4 0x140f86e10
namespace f4m_140f86e10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVStartFloatingHandler@@)
class StartFloatingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~StartFloatingHandler() {}
};

// src: RTTI (slot 0 of StartFloatingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StartFloatingHandler* object, unsigned int flags)
{
    object->StartFloatingHandler::~StartFloatingHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86e10

// @f4 0x140f86e60
namespace f4m_140f86e60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVStartPCapVoiceHandler@@)
class StartPCapVoiceHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~StartPCapVoiceHandler() {}
};

// src: RTTI (slot 0 of StartPCapVoiceHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StartPCapVoiceHandler* object, unsigned int flags)
{
    object->StartPCapVoiceHandler::~StartPCapVoiceHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86e60

// @f4 0x140f86eb0
namespace f4m_140f86eb0 {
class Actor;
class BSFixedString;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

template<class Receiver, class Event>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor() {}

    IHandlerFunctor* FUN_140f86eb0(uint8_t deleteFlags);
};

template<class Receiver, class Event>
IHandlerFunctor<Receiver, Event>* IHandlerFunctor<Receiver, Event>::FUN_140f86eb0(uint8_t deleteFlags)
{
    this->IHandlerFunctor::~IHandlerFunctor();
    if (deleteFlags & 1)
        ReleaseMemory(this);
    return this;
}

template class IHandlerFunctor<Actor, BSFixedString>;
}   // namespace f4m_140f86eb0

// @f4 0x140f86f00
namespace f4m_140f86f00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVStopMountCameraHandler@@)
class StopMountCameraHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~StopMountCameraHandler() {}
};

// src: RTTI (slot 0 of StopMountCameraHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StopMountCameraHandler* object, unsigned int flags)
{
    object->StopMountCameraHandler::~StopMountCameraHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86f00

// @f4 0x140f86f50
namespace f4m_140f86f50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSyncDeferDeathHandler@@)
class SyncDeferDeathHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SyncDeferDeathHandler() {}
};

// src: RTTI (slot 0 of SyncDeferDeathHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SyncDeferDeathHandler* object, unsigned int flags)
{
    object->SyncDeferDeathHandler::~SyncDeferDeathHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86f50

// @f4 0x140f86fa0
namespace f4m_140f86fa0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSyncEarlyExitHandler@@)
class SyncEarlyExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SyncEarlyExitHandler() {}
};

// src: RTTI (slot 0 of SyncEarlyExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SyncEarlyExitHandler* object, unsigned int flags)
{
    object->SyncEarlyExitHandler::~SyncEarlyExitHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86fa0

// @f4 0x140f86ff0
namespace f4m_140f86ff0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVUncullBoneHandler@@)
class UncullBoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UncullBoneHandler() {}
};

// src: RTTI (slot 0 of UncullBoneHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UncullBoneHandler* object, unsigned int flags)
{
    object->UncullBoneHandler::~UncullBoneHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f86ff0
