// src/f4staging/f4blk_1404d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404d0b50
namespace f4m_1404d0b50 {
struct AIProcess;

struct ConsoleLog {
    void PrintLine(const char* fmt, ...);
};
extern ConsoleLog* DAT_1458e0ae0;
extern struct TESObjectREFR* DAT_145aa4388;
extern __declspec(thread) bool DAT_146a8c830;

struct TESForm {
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t inGameFlags;
    unsigned char formType;
};
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
    uint32_t referenceState;
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
};
struct Actor : TESObjectREFR {
    char actorState[0x300 - 0x30];
    AIProcess* process;
    char dialogueState[0x37c - 0x308];
    unsigned int targetHandle;
};

struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
};

struct RefPtr {
    TESObjectREFR* p;
    explicit RefPtr(const unsigned int* handle);
    ~RefPtr()
    {
        BSHandleRefObject* reference = p;
        if (p && (_InterlockedDecrement(&reference->refCount) & 0x3ff) == 0)
            reference->DeleteThis();
    }
};

bool FUN_140e3b300(AIProcess* process);
void FUN_14000ac90(const unsigned int* handle, RefPtr& out);

RefPtr::RefPtr(const unsigned int* handle) : p(0) { FUN_14000ac90(handle, *this); }

static Actor* CastActor(TESObjectREFR* reference)
{
    const unsigned char actorFormType = 0x41;
    return reference->formType == actorFormType ? static_cast<Actor*>(reference) : 0;
}

class Script
{
public:
    static bool IsGreetingPlayerConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
                                                   float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d0b50
bool Script::IsGreetingPlayerConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    unsigned int handle;
    afReturnValue = 0.0f;
    if (arData.pActionRef && CastActor(arData.pActionRef))
    {
        Actor* actor = CastActor(arData.pActionRef);
        if (actor && actor->process)
        {
            TESObjectREFR* player;
            if (FUN_140e3b300(actor->process) &&
                (player = DAT_145aa4388, RefPtr(&(handle = actor->targetHandle)).p == player))
                afReturnValue = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("IsGreeting the player >> %.2f", afReturnValue);
    return true;
}
}   // namespace f4m_1404d0b50
