// src/f4staging/f4blk_1404d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404d8890
namespace f4m_1404d8890 {
// the per-thread switch that echoes condition results to the console
extern __declspec(thread) bool DAT_146a8c830;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&lRefCount);
        if ((lCount & 0x3ff) == 0)
            DeleteThis();
    }

    long lRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abIgnoreRadius) const;
};

class Actor : public TESObjectREFR
{
};

// NiPointer<TESObjectREFR> as the shared symbol map names it
struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() : pObject(0) {}
    // the move constructor (VC11 rvalue references)
    ~SmartPtr_14000ac90()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    SmartPtr_14000ac90(SmartPtr_14000ac90&& rhs) : pObject(rhs.pObject) { rhs.pObject = 0; }

    TESObjectREFR* pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
bool ResolveHandle_14000ac90(const unsigned int* phandle, SmartPtr_14000ac90& rptr);

struct ObjectRefHandle
{
    SmartPtr_14000ac90 get() const
    {
        SmartPtr_14000ac90 ptr;
        ResolveHandle_14000ac90(&uiHandle, ptr);
        return ptr;
    }

    unsigned int uiHandle;
};

// the command location resolved to a reference together with the actor doing the command: the game resolves the handle,
// then asks for the actor, then moves the resolved pointer into place (arguments are evaluated right to left)
struct DistanceQuery
{
    DistanceQuery(Actor* apActor, SmartPtr_14000ac90&& arspTarget) : spTarget(static_cast<SmartPtr_14000ac90&&>(arspTarget)), pActor(apActor) {}

    SmartPtr_14000ac90 spTarget;
    Actor* pActor;
};

class PlayerCharacter : public Actor
{
public:
    Actor* GetActorDoingPlayerCommand();

    char pad30[0x6c4 - 0x30];
    ObjectRefHandle hCommandLocation;
};

extern PlayerCharacter* DAT_145aa4388;

struct ConditionCheckParams
{
    TESObjectREFR* pSubject;
};

namespace Script
{
    bool GetCommandLocationDistanceConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d8890
bool Script::GetCommandLocationDistanceConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult)
{
    // the result is cleared as a 32-bit integer zero (as in the game's other condition functions)
    *(uint32_t*)&afResult = 0;
    ObjectRefHandle hLocation = DAT_145aa4388->hCommandLocation;
    DistanceQuery kQuery(DAT_145aa4388->GetActorDoingPlayerCommand(), hLocation.get());
    if (kQuery.spTarget.pObject)
        afResult = kQuery.pActor->GetDistanceFromReference(kQuery.spTarget.pObject, false, false);
    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("CommandLocationDistance: %0.f", afResult);
    return true;
}
}   // namespace f4m_1404d8890
