// src/f4staging/f4blk_140f40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f48080
namespace f4m_140f48080 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct ActivateHandler;

void FUN_140f47d00(ActivateHandler* object);  // ActivateHandler's destructor

// src: RTTI (slot 0 of ActivateHandler's vtable, .?AUActivateHandler@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActivateHandler* object, unsigned int flags)
{
    FUN_140f47d00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f48080

// @f4 0x140f480e0
namespace f4m_140f480e0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSFixedString_140f480e0
{
    void FUN_141b41e60(); // destructor

    const char* data;
};

// src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    uint8_t unk08[0x28];
};

struct Handler_140f480e0 : BSInputEventUser
{
    Handler_140f480e0* FUN_140f480e0(uint32_t flags);

    BSFixedString_140f480e0 name; // 0x30
};

// Deleting destructor: releases the name, runs the base destructor and frees the object when bit 0 is set.
Handler_140f480e0* Handler_140f480e0::FUN_140f480e0(uint32_t flags)
{
    name.FUN_141b41e60();
    this->BSInputEventUser::~BSInputEventUser();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140f480e0

// @f4 0x140f48150
namespace f4m_140f48150 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUAutoMoveHandler@@)
struct AutoMoveHandler : public PlayerInputHandler {
public:
    virtual ~AutoMoveHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of AutoMoveHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* AutoMoveHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->AutoMoveHandler::~AutoMoveHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48150

// @f4 0x140f481a0
namespace f4m_140f481a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AUGrabRotationHandler@@)
struct GrabRotationHandler : public HeldStateHandler {
public:
    virtual ~GrabRotationHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of GrabRotationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* GrabRotationHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->GrabRotationHandler::~GrabRotationHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f481a0

// @f4 0x140f481f0
namespace f4m_140f481f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* FUN_140f481f0(unsigned int flags);
};

void* BSInputEventUser::FUN_140f481f0(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f481f0

// @f4 0x140f48240
namespace f4m_140f48240 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct IMovementPlayerControls;

void FUN_1424ef0d0(IMovementPlayerControls* object);  // IMovementPlayerControls's destructor

// src: RTTI (slot 0 of IMovementPlayerControls's vtable, .?AUIMovementPlayerControls@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMovementPlayerControls* object, unsigned int flags)
{
    FUN_1424ef0d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f48240

// @f4 0x140f482a0
namespace f4m_140f482a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUJumpHandler@@)
struct JumpHandler : public PlayerInputHandler {
public:
    virtual ~JumpHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of JumpHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* JumpHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->JumpHandler::~JumpHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f482a0

// @f4 0x140f482f0
namespace f4m_140f482f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AULookHandler@@)
struct LookHandler : public PlayerInputHandler {
public:
    virtual ~LookHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of LookHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* LookHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->LookHandler::~LookHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f482f0

// @f4 0x140f48340
namespace f4m_140f48340 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AUMeleeThrowHandler@@)
struct MeleeThrowHandler : public HeldStateHandler {
public:
    virtual ~MeleeThrowHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of MeleeThrowHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* MeleeThrowHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->MeleeThrowHandler::~MeleeThrowHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48340

// @f4 0x140f48390
namespace f4m_140f48390 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUMovementHandler@@)
struct MovementHandler : public PlayerInputHandler {
public:
    virtual ~MovementHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of MovementHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* MovementHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->MovementHandler::~MovementHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48390

// @f4 0x140f483e0
namespace f4m_140f483e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f425e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f483e0(void* apArg1, int apArg2)
{
    FUN_140f425e0(apArg1, apArg2);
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
}   // namespace f4m_140f483e0

// @f4 0x140f48440
namespace f4m_140f48440 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of PlayerInputHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* PlayerInputHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->PlayerInputHandler::~PlayerInputHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48440

// @f4 0x140f48490
namespace f4m_140f48490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUReadyWeaponHandler@@)
struct ReadyWeaponHandler : public PlayerInputHandler {
public:
    virtual ~ReadyWeaponHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ReadyWeaponHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ReadyWeaponHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->ReadyWeaponHandler::~ReadyWeaponHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48490

// @f4 0x140f484e0
namespace f4m_140f484e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AURunHandler@@)
struct RunHandler : public HeldStateHandler {
public:
    virtual ~RunHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of RunHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* RunHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->RunHandler::~RunHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f484e0

// @f4 0x140f48530
namespace f4m_140f48530 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUSneakHandler@@)
struct SneakHandler : public PlayerInputHandler {
public:
    virtual ~SneakHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of SneakHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* SneakHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->SneakHandler::~SneakHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48530

// @f4 0x140f48580
namespace f4m_140f48580 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AUSprintHandler@@)
struct SprintHandler : public HeldStateHandler {
public:
    virtual ~SprintHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of SprintHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* SprintHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->SprintHandler::~SprintHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48580

// @f4 0x140f485d0
namespace f4m_140f485d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct TogglePOVHandler;

void FUN_140f47e80(TogglePOVHandler* object);  // TogglePOVHandler's destructor

// src: RTTI (slot 0 of TogglePOVHandler's vtable, .?AUTogglePOVHandler@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TogglePOVHandler* object, unsigned int flags)
{
    FUN_140f47e80(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f485d0

// @f4 0x140f48630
namespace f4m_140f48630 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUToggleRunHandler@@)
struct ToggleRunHandler : public PlayerInputHandler {
public:
    virtual ~ToggleRunHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ToggleRunHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ToggleRunHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->ToggleRunHandler::~ToggleRunHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48630

// @f4 0x140f48680
namespace f4m_140f48680 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140f48680(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_140f48680(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_140f48680

// @f4 0x140f486e0
namespace f4m_140f486e0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_140f486e0(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140f486e0

// @f4 0x140f48740
namespace f4m_140f48740 {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(PlayerInputHandler* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t PlayerInputHandlerPtrArray::Add(PlayerInputHandler* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(PlayerInputHandler*));
    if (index != (uint32_t)-1) {
        new (&static_cast<PlayerInputHandler**>(data)[index]) PlayerInputHandler*(item);
    }
    return index;
}
}   // namespace f4m_140f48740

// @f4 0x140f487a0
namespace f4m_140f487a0 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSpellAttack_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSpellAttack_Event*));
}
}   // namespace f4m_140f487a0

// @f4 0x140f487e0
namespace f4m_140f487e0 {
struct HeldStateHandler;  // HeldStateHandler

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HeldStateHandlerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HeldStateHandler*));
}
}   // namespace f4m_140f487e0

// @f4 0x140f48820
namespace f4m_140f48820 {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PlayerInputHandlerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PlayerInputHandler*));
}
}   // namespace f4m_140f48820

// @f4 0x140f48870
namespace f4m_140f48870 {
struct HeldStateHandler
{
    uint8_t pad00[0x28];
};

struct BSFixedString_f48870
{
    uint8_t pad00[8];
};

enum POWER_ATTACK_STATE : uint32_t
{
    POWER_ATTACK_NONE = 0
};

struct SettingT_INISettingCollection;

struct ActorMagicCaster;

struct AttackBlockHandler
{
    HeldStateHandler base00;
    uint64_t uiDualAttackStartTime;
    BSFixedString_f48870 strDebounceEvent;
    POWER_ATTACK_STATE eCheckForPowerAttack;
    uint32_t uiNumPowerAttacks;
    SettingT_INISettingCollection* pInitialDelay;
    SettingT_INISettingCollection* pSubsequentDelay;
    float fAttackTimer;
    uint64_t uiRightAttackTimestamp;
    float fRightAttackHeldSeconds;
    float fRightAttackLastHeldSeconds;
    float fRightAttackLatchEngage;
    float fRightAttackLatchRelease;
    bool bDebounce;
    bool bCastAttemptMade;
    bool bLeftAttackButtonHeld;
    bool bRightAttackButtonHeld;
    bool bRightAttackQueued;
    bool bRightAttackPrevFrame;
    bool bSetAttackTimer;
    bool bCheckPostMeleeActions;
    bool bCheckPostThrowActions;
    uint8_t pad79[7];

    void CastSpell(ActorMagicCaster* apCaster, bool abDual);
};

struct MagicCaster
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual int GetCastingIndex();
};

struct ActorMagicCaster : MagicCaster
{
    uint8_t pad48[0x208];
};

struct TESObjectREFR;
struct MagicItem;
struct Actor;
struct PlayerCharacter;
struct BSTEventSource_SpellAttackEvent;

struct SpellAttackEvent
{
    MagicItem* item;
};

struct PlayerCharacterData
{
    uint8_t pad00[0x3e8];
    MagicItem** entries;
};

extern PlayerCharacterData* DAT_145aa4388;

extern "C" bool FUN_140e138d0(Actor* actor, TESObjectREFR* target);
extern "C" bool FUN_140c63050(MagicCaster* caster, MagicItem* item, TESObjectREFR* target, bool dual);
extern "C" bool FUN_140077930(MagicItem* item);
extern "C" void FUN_140eb3400(PlayerCharacter* player, int action, TESObjectREFR* target);
extern "C" BSTEventSource_SpellAttackEvent* FUN_140f45d10();
extern "C" void FUN_140f4b4f0(BSTEventSource_SpellAttackEvent* source, const SpellAttackEvent& event);

// src: PC_PDB_2019 0x140f48870
void AttackBlockHandler::CastSpell(ActorMagicCaster* apCaster, bool abDual)
{
    PlayerCharacterData* playerData = DAT_145aa4388;
    MagicItem* item = *((MagicItem**)((uint8_t*)playerData + 0x3e8 + (int64_t)apCaster->GetCastingIndex() * 8));
    bool dual = abDual;
    ActorMagicCaster* caster = apCaster;
    if (dual)
        FUN_140e138d0((Actor*)DAT_145aa4388, nullptr);
    else
        FUN_140c63050(caster, item, nullptr, false);
    bCastAttemptMade = true;
    bool selfTargeted = FUN_140077930(item);
    if (selfTargeted)
        FUN_140eb3400((PlayerCharacter*)DAT_145aa4388, 12, nullptr);
    else
        FUN_140eb3400((PlayerCharacter*)DAT_145aa4388, 2, nullptr);
    SpellAttackEvent event;
    event.item = item;
    FUN_140f4b4f0(FUN_140f45d10(), event);
}
}   // namespace f4m_140f48870

// @f4 0x140f48ba0
namespace f4m_140f48ba0 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSpellAttack_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f48ba0

// @f4 0x140f48bd0
namespace f4m_140f48bd0 {
struct HeldStateHandler;  // HeldStateHandler

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HeldStateHandlerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f48bd0

// @f4 0x140f48c00
namespace f4m_140f48c00 {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PlayerInputHandlerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f48c00

// @f4 0x140f48c70
namespace f4m_140f48c70 {
// Does nothing (an empty override or callback).
void FUN_140f48c70()
{
}
}   // namespace f4m_140f48c70

// @f4 0x140f48c80
namespace f4m_140f48c80 {
// Does nothing (an empty override or callback).
void FUN_140f48c80()
{
}
}   // namespace f4m_140f48c80

// @f4 0x140f48c90
namespace f4m_140f48c90 {
// Does nothing (an empty override or callback).
void FUN_140f48c90()
{
}
}   // namespace f4m_140f48c90

// @f4 0x140f48ca0
namespace f4m_140f48ca0 {
extern "C" void* DAT_1458d0780;
extern "C" void FUN_141b20a70(void* a, void* b, const char* name);
extern "C" void FUN_141b21ea0(void* a, uint32_t id, uint32_t flags, uint32_t zero, int mode);

extern "C" void FUN_140f48ca0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** slot = reinterpret_cast<void**>(p + 0x28);
    if (*slot == nullptr) {
        FUN_141b20a70(DAT_1458d0780, slot, "Activation Handler Disable");
        void* obj = *slot;
        if (obj != nullptr) {
            uint32_t id = *reinterpret_cast<uint32_t*>(obj);
            FUN_141b21ea0(DAT_1458d0780, id, 0x100, 0, 2);
        }
    }
}
}   // namespace f4m_140f48ca0
