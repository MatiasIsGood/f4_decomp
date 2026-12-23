// src/f4staging/f4blk_140f10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f1f050
namespace f4m_140f1f050 {
struct Object;

struct Object
{
    uint8_t unknown000[0xb8];
    void* unknown0b8;
    uint8_t unknown0c0[0x10];
    uint8_t unknown0d0[0x8];
};

void* FUN_14040f290(Object*);  // TESObjectREFR::GetWorldspace (src: f4decomp symbol map)
bool FUN_140f1ee00(void*, uint8_t*, void*, void*, float, void*);  // ActorMover::SetGoal (src: PDB 1.10.155)

bool FUN_140f1f050(void* object, Object* object2, float amount, void* entry)
{
    void* node;
    bool flag;
    void* item;

    node = object2->unknown0b8;
    item = FUN_14040f290(object2);
    flag = FUN_140f1ee00(object, object2->unknown0d0, node, item, amount, entry);
    return flag;
}
}   // namespace f4m_140f1f050

// @f4 0x140f1f270
namespace f4m_140f1f270 {
class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();

    char pad00[0xb8];
    TESObjectCELL* parentCell;      // 0xb8
    char padc0[8];
    float rotZ;                     // 0xc8
    char padcc[4];
    float pos[3];                   // 0xd0
};

struct Owner_140f1f270;

void FUN_140f1f0d0(Owner_140f1f270* self, const float* pos, TESObjectCELL* cell, TESWorldSpace* world,
                   float rot, float a, float b, void* extra);

void FUN_140f1f270(Owner_140f1f270* self, TESObjectREFR* refr, float a, float b, void* extra)
{
    TESObjectCELL* cell = refr->parentCell;
    FUN_140f1f0d0(self, refr->pos, cell, refr->GetWorldspace(), refr->rotZ, a, b, extra);
}
}   // namespace f4m_140f1f270

// @f4 0x140f1f3c0
namespace f4m_140f1f3c0 {
struct Object2;
struct Object3;
struct Object4;

struct ActorMover
{
    uint8_t pad0[0x8];
    void* pActor;
};

struct Object2
{
    Object3* ptr;
};

struct Object3
{
    virtual void Release(int flag);
    virtual void unk1();
    virtual void unk2();
    virtual Object4* GetPath(void* request);
    int32_t refCount;
};

struct Object4
{
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void SetRequestAndPath(void* request, void* path);
};

extern uint8_t DAT_146594830[];
extern "C" Object2* FUN_140dadbf0(void* actor);

uint8_t FUN_140f1f3c0(ActorMover* mover, void* request, void* path)
{
    uint8_t result = 0;
    Object2* controller = FUN_140dadbf0(mover->pActor);
    Object3* movement = controller->ptr;
    if (controller->ptr != 0)
    {
        Object3* movement2 = controller->ptr;
        _InterlockedIncrement((long*)&controller->ptr->refCount);
        if (movement2)
        {
            Object4* pathObj = movement->GetPath(&DAT_146594830);
            if (pathObj)
            {
                pathObj->SetRequestAndPath(path, request);
                result = 1;
            }
            if (_InterlockedDecrement((long*)&movement->refCount) == 0)
            {
                movement->Release(1);
            }
        }
    }
    return result;
}
}   // namespace f4m_140f1f3c0

// @f4 0x140f1f820
namespace f4m_140f1f820 {
// FUN_140f1f820: ActorMover::ClearPath  // src: PDB 1.10.155

struct Actor; // src: PDB 1.10.155

struct ActorMover { // src: PDB 1.10.155
    void* vftable;  // +0
    Actor* pActor;  // +8

    void ClearPath(); // src: PDB 1.10.155
};

struct IMovementSetGoal; // src: PDB 1.10.155

// MovementControllerNPC vtable order. // src: PDB 1.10.155
struct MovementControllerNPC {
    virtual void DeletingDestructor(int flags) = 0;                    // +0x00
    virtual bool RegisterInterface(const void* name, void* iface) = 0; // +0x08
    virtual const void* GetInterface(const void* name) = 0;            // +0x10
    virtual IMovementSetGoal* GetInterface_2(const void* name) = 0;    // +0x18
    virtual void UnregisterInterface(const void* name) = 0;            // +0x20
    volatile long refCount; // +8  (BSIntrusiveRefCounted) // src: PDB 1.10.155
};

// IMovementSetGoal vtable order. // src: PDB 1.10.155
struct IMovementSetGoal {
    virtual void DestroyInterface() = 0;                        // +0x00 dtr_IMovementInterface
    virtual bool SetGoal(const void* request) = 0;              // +0x08
    virtual void SetRequestRestrictions(const void* request) = 0; // +0x10
    virtual void SetPath(const void* a, const void* b) = 0;      // +0x18
    virtual void ClearGoal() = 0;                                // +0x20
};

// Actor::QMovementControllerNPC result. // src: PDB 1.10.155
struct MovementControllerHolder {
    MovementControllerNPC* pPtr; // +0
};

extern "C" {
extern unsigned char DAT_146594830[]; // IMovementSetGoal::TypeString // src: PDB 1.10.155
MovementControllerHolder* FUN_140dadbf0(Actor* actor); // Actor::QMovementControllerNPC // src: PDB 1.10.155
}

void ActorMover::ClearPath()
{
    MovementControllerHolder* __restrict pHolder = FUN_140dadbf0(pActor);
    MovementControllerNPC* pPtr = pHolder->pPtr;
    if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
    MovementControllerNPC* pSecond = pHolder->pPtr;
    if (pSecond) {
        IMovementSetGoal* pGoal = pSecond->GetInterface_2(DAT_146594830);
        if (pGoal != nullptr)
            pGoal->ClearGoal();
        if (_InterlockedDecrement(&pSecond->refCount) == 0)
            pSecond->DeletingDestructor(1);
    }
}
}   // namespace f4m_140f1f820

// @f4 0x140f1f920
namespace f4m_140f1f920 {
class ActorMover;
class NiPoint3;
class ActorMover {
public:
    void SetLookAtTarget(NiPoint3 const & arPoint, float afToleranceCCW, float afToleranceCW, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration);
};

extern uint8_t DAT_146594888;
uint8_t * FUN_140dadbf0(uint8_t *);

// src: PC_PDB_2019 0x140f1f920
void ActorMover::SetLookAtTarget(NiPoint3 const & arPoint, float afToleranceCCW, float afToleranceCW, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arPoint;
    int64_t *v1;
    uint8_t *v2;
    int64_t *v3;

    if (*(uint8_t **)(self + 8) != (uint8_t *)0x0) {
        v2 = FUN_140dadbf0(*(uint8_t **)(self + 8));
        v1 = *(int64_t **)v2;
        if (v1 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v1 + 1));
            if (v1 > 0) {
                v3 = (int64_t *)(*(uint64_t (**)(int64_t *, uint8_t *))(*v1 + 0x18))(v1,&DAT_146594888);
                if (v3 != (int64_t *)0x0) {
                    struct { uint32_t f0; float f1; float f2; float f3; float f4; float f5; float f6; } m_s48;
                    m_s48.f1 = *(float *)a1;
                    m_s48.f2 = *(float *)(a1 + 4);
                    m_s48.f0 = 2;
                    m_s48.f3 = *(float *)(a1 + 8);
                    m_s48.f4 = 0.0f;
                    m_s48.f5 = afToleranceCCW;
                    m_s48.f6 = afToleranceCW;
                    (*(void (**)(int64_t *, uint32_t *, float, float))(*v3 + 8))(v3,&m_s48.f0,afNormalizedRotationSpeed,afNormalizedRotationAcceleration);
                }
                v3 = v1 + 1;
                if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                    (*(void (**)(int64_t *, uint64_t))*v1)(v1,1);
                }
            }
        }
    }
    return;
}
}   // namespace f4m_140f1f920

// @f4 0x140f1fb40
namespace f4m_140f1fb40 {
typedef uint64_t vfunc_t(...);

class ActorMover;
class ActorMover {
public:
    bool HasLookAtTarget() const;
};

extern uint8_t DAT_146594890;
uint8_t * FUN_140dadbf0(uint8_t *);

// src: PC_PDB_2019 0x140f1fb40
bool ActorMover::HasLookAtTarget() const
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    uint8_t *v2;
    int64_t *v3;
    int *v4;
    bool v5;

    v5 = false;
    v2 = FUN_140dadbf0(*(uint8_t **)(self + 8));
    v1 = *(int64_t **)v2;
    if (v1 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v1 + 1));
        if (v1 > 0) {
            v3 = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*v1 + 0x18)))(v1,&DAT_146594890);
            if (v3 != (int64_t *)0x0) {
                v4 = (int *)(*(vfunc_t *)(*(vfunc_t **)(*v3 + 8)))(v3);
                v5 = *v4 != 0;
            }
            v3 = v1 + 1;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                (*(vfunc_t *)(*(vfunc_t **)*v1))(v1,1);
            }
        }
    }
    return v5;
}
}   // namespace f4m_140f1fb40

// @f4 0x140f1fbc0
namespace f4m_140f1fbc0 {
typedef uint64_t vfunc_t(...);

class ActorMover;
class ActorMover {
public:
    void ClearLookAtTarget();
};

extern float DAT_1438487e0;
extern float DAT_1438487e4;
extern float DAT_1438487e8;
extern uint8_t DAT_146594888;
uint8_t * FUN_140dadbf0(uint8_t *);

// src: PC_PDB_2019 0x140f1fbc0
void ActorMover::ClearLookAtTarget()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    uint8_t *v2;
    int64_t *v3;

    v2 = FUN_140dadbf0(*(uint8_t **)(self + 8));
    v1 = *(int64_t **)v2;
    if (v1 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v1 + 1));
        if (v1 > 0) {
            v3 = (int64_t *)(*(uint64_t (**)(int64_t *, uint8_t *))(*v1 + 0x18))(v1,&DAT_146594888);
            if (v3 != (int64_t *)0x0) {
                struct { uint32_t f0; float f1; float f2; float f3; float f4; uint32_t f5; uint32_t f6; } m_s28;
                m_s28.f0 = 0;
                m_s28.f5 = 0x7f7fffff;
                m_s28.f1 = DAT_1438487e0;
                m_s28.f2 = DAT_1438487e4;
                m_s28.f6 = 0x7f7fffff;
                m_s28.f3 = DAT_1438487e8;
                m_s28.f4 = 0.0f;
                (*(void (**)(int64_t *, uint32_t *))(*v3 + 0x10))(v3,&m_s28.f0);
            }
            v3 = v1 + 1;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {

                (*(vfunc_t *)(*(vfunc_t **)*v1))(v1,1);
                return;
            }
        }
    }
    return;
}
}   // namespace f4m_140f1fbc0
