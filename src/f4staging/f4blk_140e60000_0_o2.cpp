// src/f4staging/f4blk_140e60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e601b0
namespace f4m_140e601b0 {
extern "C" float DAT_142c4b1f0;

struct Interface_140e601b0 {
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
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual int unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual bool unk250(void* arg, int zero, float value, bool flag);
};

struct Context_140e601b0 {
    uint8_t unk000[0x128];              
    Interface_140e601b0 target;         
};

Interface_140e601b0* FUN_140e2a710(void* owner, Context_140e601b0* context);
void FUN_140e2a770(void* owner, int zero);
void FUN_140e2a1f0(void* owner, bool flag);

bool FUN_140e601b0(void* owner, Context_140e601b0* context)
{
    Interface_140e601b0* obj = FUN_140e2a710(owner, context);
    if (obj == 0)
        return false;
    if (obj->unk250(context, 0, DAT_142c4b1f0, false) || context->target.unk120() == 7)
    {
        FUN_140e2a1f0(owner, true);
        return false;
    }
    FUN_140e2a770(owner, 0);
    return false;
}
}   // namespace f4m_140e601b0

// @f4 0x140e60240
namespace f4m_140e60240 {
// src: reasoned layout from this function: the second argument (flags at +0x130)
struct GuardedFlagsSubject {
    uint8_t unk000[0x130];
    uint32_t flags;   // 130
};

bool FUN_140e55980(void* owner, GuardedFlagsSubject* subject, void* extra);   // the guarded work

// src: the function's name is not known. Sets flag 0x40000000 around FUN_140e55980 and clears it again when that succeeds.
void FUN_140e60240(void* owner, GuardedFlagsSubject* subject)
{
    subject->flags |= 0x40000000;
    if (FUN_140e55980(owner, subject, 0)) {
        subject->flags &= ~0x40000000u;
    }
}
}   // namespace f4m_140e60240

// @f4 0x140e60280
namespace f4m_140e60280 {
// AIProcess::ProcessKill_High  // src: PDB 1.10.155

struct Actor;
struct TESObjectREFR;

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    bool(__fastcall** vtable)(TESObjectREFR*, bool);
    unsigned char pad0[0x12];
    unsigned char cFormType;  // src: PDB 1.10.155
    unsigned char formTail[5];
    BSHandleRefObject BSHandleRefObject;  // src: PDB 1.10.155

    bool IsDead(bool aCheck)  // src: PDB 1.10.155
    {
        return ((bool(__fastcall*)(TESObjectREFR*, bool))vtable[0x600 / 8])(this, aCheck);
    }
};

struct BSPointerHandleSmartPointer  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

struct AIProcess  // src: PDB 1.10.155
{
    unsigned char pad0[0xbc];
    unsigned int hTarget;  // src: PDB 1.10.155
};

extern "C" {
void FUN_14000ab60(void* apHandle, BSPointerHandleSmartPointer* spOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
void FUN_140e3b430(AIProcess* apThis, Actor* apActor, Actor* apTarget, void* apUnused);  // AIProcess::EnterCombat  // src: PDB 1.10.155
void FUN_140e55980(AIProcess* apThis, Actor* apActor, void* apUnused);  // AIProcess::ProcessActivate_High  // src: PDB 1.10.155
}

void FUN_140e60280(AIProcess* this_, Actor* apActor)
{
    BSPointerHandleSmartPointer sptarget;  // src: PDB 1.10.155
    sptarget.m_pObject = nullptr;
    FUN_14000ab60(&this_->hTarget, &sptarget);

    TESObjectREFR* m_pObject = sptarget.m_pObject;
    if (m_pObject != nullptr)
    {
        if (m_pObject->IsDead(false))
        {
            FUN_140e55980(this_, apActor, nullptr);
        }
        else
        {
            Actor* target = m_pObject->cFormType == 0x41 ? reinterpret_cast<Actor*>(m_pObject) : nullptr;
            FUN_140e3b430(this_, apActor, target, nullptr);
        }
        m_pObject->BSHandleRefObject.DecRefHandle();
    }
}
}   // namespace f4m_140e60280

// @f4 0x140e60330
namespace f4m_140e60330 {
// src: reasoned layout from this function: the second argument (flags at +0x130)
struct GuardedFlagsSubject {
    uint8_t unk000[0x130];
    uint32_t flags;   // 130
};

bool FUN_140e55980(void* owner, GuardedFlagsSubject* subject, void* extra);   // the guarded work

// src: the function's name is not known. Sets flag 0x40000000 around FUN_140e55980 and clears it again when that succeeds.
void FUN_140e60330(void* owner, GuardedFlagsSubject* subject)
{
    subject->flags |= 0x40000000;
    if (FUN_140e55980(owner, subject, 0)) {
        subject->flags &= ~0x40000000u;
    }
}
}   // namespace f4m_140e60330
