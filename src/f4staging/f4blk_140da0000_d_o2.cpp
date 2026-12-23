// src/f4staging/f4blk_140da0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140dad120
namespace f4m_140dad120 {
void FUN_140dac560();

void FUN_140dad120(void)
{
    FUN_140dac560();
    return;
}
}   // namespace f4m_140dad120

// @f4 0x140dad130
namespace f4m_140dad130 {
void FUN_140dac6c0();

void FUN_140dad130(void)
{
    FUN_140dac6c0();
    return;
}
}   // namespace f4m_140dad130

// @f4 0x140dad2a0
namespace f4m_140dad2a0 {
class hknpCharacterState {
public:
    enum hknpCharacterStateType { HK_CHARACTER_ON_GROUND = 0, HK_CHARACTER_FLYING = 4 };
};

class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;

private:
    __declspec(align(16)) char characterStateData[0x60];
};

class bhkCharacterController {
public:
    typedef hknpCharacterState::hknpCharacterStateType StateType;
    StateType GetState() const { return characterContext.getState(); }
    void SetTrueState(StateType state);

    void SetFlying(bool flying)
    {
        const StateType state = flying ? hknpCharacterState::HK_CHARACTER_FLYING : hknpCharacterState::HK_CHARACTER_ON_GROUND;
        pendingState = state;
        SetTrueState(state);
    }

private:
    char beforeCharacterContext[0x2a0];
    hknpCharacterContext characterContext;
    uint32_t collisionFilterInfo;
    StateType pendingState;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class MovementControllerNPC {
public:
    void SetFlying(bool flying);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class Actor;
namespace ActorUtils {
    bool FixupCollisionForLandedFlyingActor(Actor& actor);
}

class Actor {
public:
    void SetFlying(bool flying);

private:
    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
    char beforeMovementController[0x318 - 0x308];
    BSTSmartPointer<MovementControllerNPC> spMovementController;
};

// src: PC_PDB_2019 0x140dad2a0
void Actor::SetFlying(bool flying)
{
    if (pCurrentProcess) {
        if (bhkCharacterController* controller = pCurrentProcess->GetCharController()) {
            const bool wasFlying = controller->GetState() == hknpCharacterState::HK_CHARACTER_FLYING;
            controller->SetFlying(flying);
            if (wasFlying && !flying)
                ActorUtils::FixupCollisionForLandedFlyingActor(*this);
        }
    }
    spMovementController->SetFlying(flying);
}
}   // namespace f4m_140dad2a0

// @f4 0x140dad340
namespace f4m_140dad340 {
// The pathing request object: vtable slot 0 deletes it, slot 1 returns the
// request kind, the refcount sits at +0x08 and the payload id at +0x170.
// src: reasoned name
class PathObject
{
public:
    virtual void Delete(uint32_t uiFree);   // +0x00
    virtual uint32_t GetKind();             // +0x08

    long m_iRefCount;                       // +0x08
    char pad0C[0x164];                      // +0x0c
    int32_t m_iField170;                    // +0x170
};

// Produces the lookup result for the context.  src: reasoned name
extern "C" void* FUN_140dadfb0(void* pContext);

// Resolves the request object from the lookup result.  src: reasoned name
extern "C" void FUN_140f21130(void* pSource, PathObject** ppObject);

// Returns the interned "PathingRequestFlyLand" kind id.  src: reasoned name
extern "C" uint32_t FUN_140795140(void);

// Releases the object, deleting it when the count reaches zero.  src: reasoned name
inline void ReleasePathObject(PathObject* pObject)
{
    if (pObject != NULL && _InterlockedDecrement(&pObject->m_iRefCount) == 0)
        pObject->Delete(1);
}

// Returns the fly-land request id when the context resolves to one, else 0.
// src: reasoned name
int32_t FUN_140dad340(void* pContext)
{
    PathObject* pObject = NULL;
    FUN_140f21130(FUN_140dadfb0(pContext), &pObject);

    int32_t iResult = 0;
    if (pObject != NULL)
    {
        if (pObject->GetKind() == FUN_140795140())
        {
            if (pObject != NULL)
                iResult = pObject->m_iField170;
        }
    }

    ReleasePathObject(pObject);

    return iResult;
}
}   // namespace f4m_140dad340

// @f4 0x140dadae0
namespace f4m_140dadae0 {
// Vtable slots used by Actor::InitItemImpl.
struct ActorVTable {
    void* unused[0x114];
    void (*CreateMovementController)(void* actor);
};

// Partial Actor layout.  src: PDB 1.10.155
struct Actor {
    void* vtable;                       // 0x000
    char pad008[0x8];                   // 0x008
    unsigned int iFormFlags;            // 0x010
    char pad014[0x14];                  // 0x014
    unsigned int m_uiRefCount;          // 0x028
    char pad02c[0xb4];                  // 0x02c
    struct ActorData* pData;            // 0x0e0
    char pad0e8[0x330];                 // 0x0e8
    void* pRace;                        // 0x418
    char pad420[0x1c];                  // 0x420
    unsigned int uiFlags;               // 0x43c
};

struct ActorData {
    char pad000[0x70];
    unsigned int dataFlags;             // 0x070
    char pad074[0x144];                 // 0x074
    void* raceField;                    // 0x1b8
};

struct SaveLoadGame {
    char pad000[0x360];
    unsigned int iGlobalFlags;          // 0x360
};

extern "C" SaveLoadGame* DAT_145a73360;
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_1458cee98;
extern "C" unsigned DAT_1438cce04;

void FUN_1403ed0f0(void* actor);
void FUN_1400229c0(unsigned int* handle, void* actor);
void FUN_140f10d10(void* processLists, unsigned int* handle);
void FUN_1405b3e30(void* actor);
void FUN_140f097d0(void* processLists, void* actor);
bool FUN_1403f3b30(void* actor);
void FUN_140d89f50(void* actor, bool enable);
bool FUN_140db92f0(void* actor);
void FUN_140153fa0(void* actor, bool enable);

// Actor::InitItemImpl  // src: PDB 1.10.155
void FUN_140dadae0(Actor* self)
{
    self->pRace = self->pData->raceField;
    FUN_1403ed0f0(self);
    ((ActorVTable*)self->vtable)->CreateMovementController(self);

    if (((unsigned char)((unsigned int)DAT_145a73360->iGlobalFlags >> 1) & 1) == 0 && self != DAT_1459d6fd0)
    {
        unsigned int handle;
        if ((self->m_uiRefCount & 0x3ff) == 0)
            handle = DAT_1438cce04;
        else
            FUN_1400229c0(&handle, self);
        FUN_140f10d10(DAT_1458cee98, &handle);
    }

    if (((unsigned char)((unsigned int)self->pData->dataFlags >> 5) & 1) != 0)
        FUN_1405b3e30(self);

    if (((unsigned char)((unsigned int)self->iFormFlags >> 0xb) & 1) != 0)
        FUN_140f097d0(DAT_1458cee98, self);

    if (((unsigned char)((unsigned int)self->pData->dataFlags >> 6) & 1) != 0)
        self->uiFlags |= 0x4000000;

    if (FUN_1403f3b30(self))
        FUN_140d89f50(self, true);

    if (FUN_140db92f0(self))
        FUN_140153fa0(self, true);
}
}   // namespace f4m_140dadae0

// @f4 0x140dadbf0
namespace f4m_140dadbf0 {
struct Obj { char m_pad[1]; };
Obj* FUN_140dadbf0(Obj* self) { return (Obj*)((char*)self + 0x318); }
}   // namespace f4m_140dadbf0

// @f4 0x140dadd30
namespace f4m_140dadd30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dadd30(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x318));
    if (value1 != 0) {
        *reinterpret_cast<char**>((arg0 + 0x318)) = 0;
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
        return;
    }
}
}   // namespace f4m_140dadd30

// @f4 0x140dadd70
namespace f4m_140dadd70 {
extern void FUN_140dc5620(void* context, bool flag);
void FUN_140dadd70(void* context)
{
    FUN_140dc5620(context, true);
}
}   // namespace f4m_140dadd70

// @f4 0x140dadd80
namespace f4m_140dadd80 {
extern void FUN_140dc5620(void* context, unsigned int value);
void FUN_140dadd80(void* context)
{
    FUN_140dc5620(context, 0);
}
}   // namespace f4m_140dadd80

// @f4 0x140dadf50
namespace f4m_140dadf50 {
struct ActorUpdate;
struct ActorManager;
void FUN_140e45440(ActorManager* manager, ActorUpdate* update);
void FUN_140e3c5f0(ActorManager* manager, ActorUpdate* update);

struct ActorState
{
    uint8_t state[0x1a0];
    uint32_t flags;

    bool NeedsRefresh() const { return (flags >> 15) & 1; }
};

struct ActorUpdate
{
    uint8_t updateState[0x130];
    uint32_t flags;
    uint8_t managerState[0x1cc];
    ActorManager* manager;
    uint8_t actorState[0x110];
    ActorState* actor;

    void FUN_140dadf50();
};

void ActorUpdate::FUN_140dadf50()
{
    flags &= 0x7fffffffu;
    if (manager)
    {
        FUN_140e45440(manager, this);
        if (actor->NeedsRefresh())
            FUN_140e3c5f0(manager, this);
    }
}
}   // namespace f4m_140dadf50
