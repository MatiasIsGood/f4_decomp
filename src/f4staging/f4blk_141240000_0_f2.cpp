// src/f4staging/f4blk_141240000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141240b20
namespace f4m_141240b20 {
// Stand-ins for the owner and its collaborators (Q5 flagged until include/ has them).
struct Node141240b20 {
    void* f00;              // +0x00
};

struct Other141240b20 {
    uint64_t unk00;         // +0x00
    uint64_t unk08;         // +0x08
    uint64_t unk10;         // +0x10
    uint32_t f18;           // +0x18
};

class Owner141240b20 {
public:
    Node141240b20* root;    // +0x00
    float* pval;            // +0x08

    int FUN_141240b20(Other141240b20* o);
};

extern float FUN_1412406a0(void*, Other141240b20*, uint32_t);

int Owner141240b20::FUN_141240b20(Other141240b20* o)
{
    float r = FUN_1412406a0(root->f00, o, o->f18);
    float cur = *pval;
    *pval = (cur < r) ? cur : r;
    return 1;
}
}   // namespace f4m_141240b20

// @f4 0x141240e60
namespace f4m_141240e60 {
struct Actor;

struct WeaponEntry {
    uint64_t uiPad00[3];
    uint32_t uiEquipIndex;
};

struct ActorHolder {
    Actor* pActor;
};

struct Context {
    ActorHolder* pActorHolder;
    float* pMinTime;
};

struct Functor {
    Context* pContext;
};

float FUN_1412406a0(Actor* apActor, const WeaponEntry& arWeapon, uint32_t auiEquipIndex);

int32_t FUN_141240e60(const Functor* apFunctor, const WeaponEntry& arWeapon)
{
    Context* pContext = apFunctor->pContext;
    float fTime = FUN_1412406a0(pContext->pActorHolder->pActor, arWeapon, arWeapon.uiEquipIndex);
    float* pMinTime = pContext->pMinTime;
    *pMinTime = (*pMinTime < fTime) ? *pMinTime : fTime;
    return 1;
}
}   // namespace f4m_141240e60
