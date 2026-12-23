// src/f4staging/f4blk_140f40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140f45350
namespace f4m_140f45350 {
struct PlayerInputHandler {
    virtual ~PlayerInputHandler();
};

struct PlayerControls {
    uint8_t unknown00[0x1e0];
    PlayerInputHandler* movementHandler;
    PlayerInputHandler* lookHandler;
    PlayerInputHandler* sprintHandler;
    PlayerInputHandler* readyWeaponHandler;
    PlayerInputHandler* autoMoveHandler;
    PlayerInputHandler* toggleRunHandler;
    PlayerInputHandler* activateHandler;
    PlayerInputHandler* jumpHandler;
    PlayerInputHandler* attackHandler;
    PlayerInputHandler* runHandler;
    PlayerInputHandler* sneakHandler;
    PlayerInputHandler* togglePOVHandler;
    PlayerInputHandler* meleeThrowHandler;
    PlayerInputHandler* grabRotationHandler;

    void ClearInputHandlers();
};

void FUN_140f45760(PlayerControls* controls, PlayerInputHandler* handler);

static inline void DeleteHandler(PlayerInputHandler*& handler) {
    delete handler;
    handler = 0;
}

// src: CommonLibF4 PlayerControls handler fields and the two passes that unregister and delete them.
void PlayerControls::ClearInputHandlers() {
    FUN_140f45760(this, movementHandler);
    FUN_140f45760(this, lookHandler);
    FUN_140f45760(this, readyWeaponHandler);
    FUN_140f45760(this, autoMoveHandler);
    FUN_140f45760(this, toggleRunHandler);
    FUN_140f45760(this, activateHandler);
    FUN_140f45760(this, jumpHandler);
    FUN_140f45760(this, sprintHandler);
    FUN_140f45760(this, grabRotationHandler);
    FUN_140f45760(this, attackHandler);
    FUN_140f45760(this, runHandler);
    FUN_140f45760(this, sneakHandler);
    FUN_140f45760(this, togglePOVHandler);
    FUN_140f45760(this, meleeThrowHandler);

    DeleteHandler(movementHandler);
    DeleteHandler(lookHandler);
    DeleteHandler(sprintHandler);
    DeleteHandler(readyWeaponHandler);
    DeleteHandler(autoMoveHandler);
    DeleteHandler(toggleRunHandler);
    DeleteHandler(grabRotationHandler);
    DeleteHandler(activateHandler);
    DeleteHandler(jumpHandler);
    DeleteHandler(attackHandler);
    DeleteHandler(runHandler);
    DeleteHandler(sneakHandler);
    DeleteHandler(togglePOVHandler);
    DeleteHandler(meleeThrowHandler);
}
}   // namespace f4m_140f45350

// @f4 0x140f455e0
namespace f4m_140f455e0 {
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145ad4278[];
extern unsigned char DAT_145ad4280[];

void FUN_141b10c00(void*);
void FUN_141b109b0(void*);
unsigned int FUN_141b10d80(void*, void*, unsigned int, int);

struct PlayerInputHandler {
    uint64_t unk0;
    uint8_t flags;
};

struct HeldStateHandler {
    uint64_t unk0;
};

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void** items() const { return (void**)data; }
};

class PlayerControls {
public:
    uint8_t pad0[0x90];
    PtrArray HandlersA;
    PtrArray HeldStateHandlersA;
    void FUN_140f455e0(PlayerInputHandler* apHandler, bool abIsHeldStateHandler);
};

void PlayerControls::FUN_140f455e0(PlayerInputHandler* apHandler, bool abIsHeldStateHandler)
{
    uint32_t foundA = 0xffffffff;
    uint32_t indexA;
    PtrArray* handlers = (PtrArray*)((uint8_t*)this + 0x90);
    indexA = 0;
    uint32_t countA = handlers->size;
    for (uint32_t i = 0; i < countA; i++) {
        if (0xffffffff != foundA)
            break;
        if (handlers->items()[i] == apHandler)
            foundA = indexA;
        indexA++;
    }
    if (foundA != 0xffffffff)
        goto skipA;

    apHandler->flags = 1;
    FUN_141b109b0(DAT_145ad4278);
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)handlers);
        auto t1 = handlers->capacity;
        uint32_t index = handlers->AddUninitialized(functor, t1, 8);
        ((void**)&functor)[0] = DAT_142c4a948;
        if (index != 0xffffffff) {
            void** slot = handlers->items() + index;
            if (slot)
                *slot = apHandler;
        }
    }
    FUN_141b10c00(DAT_145ad4278);

skipA:

    if (abIsHeldStateHandler) {
        FUN_141b109b0(DAT_145ad4280);
        PtrArray* __restrict held = (PtrArray*)((uint8_t*)this + 0xa8);
        unsigned int countB = held->size;
        uint32_t foundB = 0xffffffff;
        uint32_t indexB = 0;
        for (uint32_t i = 0; i < countB; i++) {
            if (0xffffffff != foundB)
                break;
            if (held->items()[i] == apHandler)
                foundB = indexB;
            indexB++;
        }
        if (0xffffffff != foundB)
            goto skipB;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)held);
            uint32_t index = held->AddUninitialized(functor, held->capacity, 8);
            ((void**)&functor)[0] = DAT_142c4a948;
            void** slot = held->items() + index;
            if (slot)
                *slot = apHandler;
        }
    skipB:
        FUN_141b10c00(DAT_145ad4280);
    }
}
}   // namespace f4m_140f455e0

// @f4 0x140f45d10
namespace f4m_140f45d10 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ad43a8;
extern EventSource DAT_145ad4350;
void FUN_142be5ae0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140f45d10()
{
	if (!(DAT_145ad43a8 & 1))
	{
		DAT_145ad43a8 |= 1;
		DAT_145ad4350.kLock.owningThread = 0;
		DAT_145ad4350.kLock.lockCount = 0;
		(void)DAT_145ad4350.kLock;
		InitArray(&DAT_145ad4350.kSinks);
		InitArray(&DAT_145ad4350.kPendingRegister);
		InitArray(&DAT_145ad4350.kPendingUnregister);
		DAT_145ad4350.ucNotifying = 0;
		FUN_142936bcc(FUN_142be5ae0);
	}
	return &DAT_145ad4350;
}
}   // namespace f4m_140f45d10

// @f4 0x140f45db0
namespace f4m_140f45db0 {
void* FUN_140f45d10();
void FUN_140f4b4f0(void* apThis, void** apValue);

void FUN_140f45db0(void* apValue)
{
	void* pValue = apValue;
	FUN_140f4b4f0(FUN_140f45d10(), &pValue);
}
}   // namespace f4m_140f45db0
