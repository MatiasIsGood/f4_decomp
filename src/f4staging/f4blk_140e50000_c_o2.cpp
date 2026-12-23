// src/f4staging/f4blk_140e50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e5c830
namespace f4m_140e5c830 {
// AIProcess::ProcessGreetDead_High  // src: PC_PDB_2019 0x140e5c830

struct Actor;
struct TESObjectREFR;
struct BGSDialogueBranch;

struct NiRefObject  // src: PDB 1.10.155
{
    void* __vftable;
    volatile long m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = static_cast<void**>(__vftable);
            ((void(__fastcall*)(NiRefObject*))vtable[1])(this);
        }
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    void* __vftable;
    unsigned char pad08[0x12];
    unsigned char cFormType;  // src: PDB 1.10.155
    unsigned char formTail[5];
    NiRefObject BSHandleRefObject;  // src: PDB 1.10.155
    unsigned char pad30[0x384 - 0x30];
    unsigned int hDialogueItemTarget;  // src: PDB 1.10.155
};

struct BSPointerHandleSmartPointer  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

struct HighProcessData  // src: PDB 1.10.155
{
    unsigned char pad00[0x570];
    unsigned char bIgnoreGreetDead;
};

class AIProcess  // src: PC_PDB_2019 0x140e5c830
{
public:
    void* pMiddleLow;  // src: PDB 1.10.155
    void* pMiddleHigh;  // src: PDB 1.10.155
    HighProcessData* pHigh;  // src: PDB 1.10.155
    unsigned char pad18[0xbc - 0x18];
    unsigned int hTarget;  // src: PDB 1.10.155

private:
    void ProcessGreetDead_High(Actor* apActor);  // src: PC_PDB_2019 0x140e5c830
};

extern unsigned __int64 DAT_145aa4388;
extern float DAT_14371b8b8;

extern "C" {
bool __fastcall FUN_140e99520(void* apThis);  // PlayerCharacter::IsSleepingorResting
void __fastcall FUN_140d892e0(Actor* apActor, bool aSkip);  // Actor::EndInterruptPackage
void __declspec(noalias) __fastcall FUN_14000ab60(const void* apHandle, BSPointerHandleSmartPointer* spOut);  // GetSmartPointer
bool __fastcall FUN_140e6fe70(AIProcess* apThis, Actor* apActor);  // AIProcess::SetTargetForPackage
void __fastcall FUN_140e2a800(AIProcess* apThis, Actor* apActor, int aIndex);  // AIProcess::AddToProcedureIndexRunning
float __fastcall FUN_14040f6f0(TESObjectREFR* apThis, TESObjectREFR* apTarget, bool aCheck1, bool aCheck2, bool aCheck3);  // TESObjectREFR::GetDistanceSqFromReference
unsigned int* __fastcall FUN_140411410(TESObjectREFR* apThis, unsigned int* apOut);  // TESObjectREFR::GetHandle
bool __fastcall FUN_140e2a210(AIProcess* apThis);  // AIProcess::GetCurrentActionComplete
bool __fastcall FUN_140e3a4d0(AIProcess* apThis, Actor* apActor, int aType, int aSubType, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool a1, bool a2, bool a3, bool a4);  // AIProcess::ProcessGreet
void __fastcall FUN_140e2a1f0(AIProcess* apThis, bool aComplete);  // AIProcess::SetCurrentActionComplete
bool __fastcall FUN_140e358c0(AIProcess* apThis, Actor* apActor, bool a1, bool a2);  // AIProcess::StopCurrentIdle
}

void AIProcess::ProcessGreetDead_High(Actor* apActor)  // src: PC_PDB_2019 0x140e5c830
{
    if (FUN_140e99520(reinterpret_cast<void*>(DAT_145aa4388)))
    {
        FUN_140d892e0(apActor, false);
        return;
    }

    BSPointerHandleSmartPointer sptarget;
    sptarget.m_pObject = nullptr;
    FUN_14000ab60(&hTarget, &sptarget);
    if (sptarget.m_pObject == nullptr)
        FUN_140e6fe70(this, apActor);

    FUN_14000ab60(&hTarget, &sptarget);
    TESObjectREFR* target = sptarget.m_pObject;
    if (target == nullptr)
    {
        FUN_140e2a800(this, apActor, 1);
        return;
    }

    Actor* greetTarget = target->cFormType == 0x41 ? reinterpret_cast<Actor*>(target) : nullptr;
    if (greetTarget != nullptr)
    {
        float maxDistance = DAT_14371b8b8;
        float distanceSq = FUN_14040f6f0(reinterpret_cast<TESObjectREFR*>(apActor), reinterpret_cast<TESObjectREFR*>(greetTarget), false, false, true);
        if (distanceSq > maxDistance * maxDistance)
            goto addProcedure;

        unsigned int handleBits;
        unsigned int* handle = FUN_140411410(reinterpret_cast<TESObjectREFR*>(apActor), &handleBits);
        if (reinterpret_cast<TESObjectREFR*>(greetTarget)->hDialogueItemTarget == *handle)
        {
            FUN_140e358c0(this, apActor, false, true);
        }
        else
        {
            if (!FUN_140e2a210(this))
            {
                FUN_140e3a4d0(this, apActor, 7, 85, target, nullptr, false, false, false, false);
                FUN_140e2a1f0(this, true);
                goto releaseTarget;
            }
            HighProcessData* high = pHigh;
            if (high != nullptr && high->bIgnoreGreetDead)
                goto releaseTarget;
            FUN_140e358c0(this, apActor, false, true);
        }
    }

addProcedure:
    FUN_140e2a800(this, apActor, 1);

releaseTarget:
    target->BSHandleRefObject.DecRefHandle();
}
}   // namespace f4m_140e5c830

// @f4 0x140e5ca00
namespace f4m_140e5ca00 {
extern "C" void  FUN_140e310d0(void* self, void* arg2);
extern "C" float DAT_143719450;
extern "C" float DAT_142c5442c;

// src: reasoned name
struct Out
{
    uint8_t m_auGap00[0x10];
    union
    {
        uint64_t m_uField10;  // 0x10
        struct
        {
            uint32_t m_uLo;
            float    m_fField14;  // 0x14
        };
    };
};

// src: reasoned name
void FUN_140e5ca00(void* self, void* arg2, Out* out)
{
    FUN_140e310d0(self, arg2);
    struct Zero { uint64_t m_v; };
    Zero zero = Zero();
    out->m_uField10 = zero.m_v;
    out->m_fField14 = DAT_143719450 - DAT_142c5442c;
}
}   // namespace f4m_140e5ca00
