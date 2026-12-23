// src/f4staging/f4blk_1404d0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404d2a30
namespace f4m_1404d2a30 {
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

    char pad08[0x1a - 0x08];
    unsigned char cFormType;
    char pad1b[0x20 - 0x1b];
};

class TESFurniture;
class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }

    char pad30[0xe0 - 0x30];
    TESFurniture* pBaseObject;

    TESFurniture* GetFurniture() const { return pBaseObject; }
};

// NiPointer<TESObjectREFR> as the shared symbol map names it
struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() : pObject(0) {}
    SmartPtr_14000ac90(SmartPtr_14000ac90&& rhs) : pObject(rhs.pObject) { rhs.pObject = 0; }
    ~SmartPtr_14000ac90()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    TESObjectREFR* pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
bool ResolveHandle_14000ac90(const unsigned int* phandle, SmartPtr_14000ac90& rptr);

// the invalid handle value
extern unsigned int DAT_1438cce04;

struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(DAT_1438cce04) {}
    ObjectRefHandle(unsigned int auiHandle) : uiHandle(auiHandle) {}
    ObjectRefHandle(const ObjectRefHandle& rhs) : uiHandle(rhs.uiHandle) {}

    SmartPtr_14000ac90 get() const
    {
        SmartPtr_14000ac90 spResult;
        ResolveHandle_14000ac90(&uiHandle, spResult);
        return spResult;
    }

    unsigned int uiHandle;
};

unsigned int* AIProcess_GetCurrentFurnitureHandle(void* pProcess, unsigned int* pOut);

class AIProcess
{
public:
    ObjectRefHandle GetCurrentFurniture() { unsigned int uiHandle; return ObjectRefHandle(*AIProcess_GetCurrentFurnitureHandle(this, &uiHandle)); }
};
unsigned int FUN_140e75310(AIProcess* pProcess);

class Actor : public TESObjectREFR
{
public:
    char pade8[0x300 - 0xe8];
    AIProcess* pCurrentProcess;

    AIProcess* GetProcess() const { return pCurrentProcess; }
};

class BSFurnitureMarker
{
public:
    char pad00[0x1c];
    unsigned int uiEntryTypes;
};

class TESFurniture
{
public:
    const BSFurnitureMarker* GetMarker(unsigned int auiIndex);
};

struct ConditionCheckParams
{
    TESObjectREFR* pSubject;
};

// the furniture reference, held while its marker is read
struct FurnitureRef
{
    FurnitureRef(SmartPtr_14000ac90&& arspRef) : spRef(static_cast<SmartPtr_14000ac90&&>(arspRef)) {}

    SmartPtr_14000ac90 spRef;
};

namespace Script
{
    bool IsFurnitureEntryTypeConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d2a30
bool Script::IsFurnitureEntryTypeConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult)
{
    // the result is cleared as a 32-bit integer zero (as in the game's other condition functions)
    *(uint32_t*)&afResult = 0;
    TESObjectREFR* pRef = arParams.pSubject;
    Actor* pActor = pRef ? pRef->AsActor() : 0;
    AIProcess* pProcess = pActor ? pActor->GetProcess() : 0;
    const unsigned int uiMarker = pProcess ? FUN_140e75310(pProcess) : (unsigned int)-1;
    ObjectRefHandle hFurniture = pProcess ? pProcess->GetCurrentFurniture() : ObjectRefHandle();
    FurnitureRef kFurniture(hFurniture.get());
    TESObjectREFR* pFurnitureRef = kFurniture.spRef.pObject;
    TESFurniture* pFurniture = (pFurnitureRef && pFurnitureRef->IsFurniture()) ? pFurnitureRef->GetFurniture() : 0;
    if (pFurniture)
    {
        const BSFurnitureMarker* pMarker = pFurniture->GetMarker(uiMarker);
        if (pMarker)
        {
            afResult = (pMarker->uiEntryTypes & (unsigned int)(uintptr_t)apParam1) > 0 ? 1.0f : 0.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->PrintLine("IsFurnitureEntryType >> %0.2f", afResult);
        }
    }
    return true;
}
}   // namespace f4m_1404d2a30

// @f4 0x1404d2ba0
namespace f4m_1404d2ba0 {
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

    char pad08[0x1a - 0x08];
    unsigned char cFormType;
    char pad1b[0x20 - 0x1b];
};

class TESFurniture;
class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }

    char pad30[0xe0 - 0x30];
    TESFurniture* pBaseObject;

    TESFurniture* GetFurniture() const { return pBaseObject; }
};

// NiPointer<TESObjectREFR> as the shared symbol map names it
struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() : pObject(0) {}
    SmartPtr_14000ac90(SmartPtr_14000ac90&& rhs) : pObject(rhs.pObject) { rhs.pObject = 0; }
    ~SmartPtr_14000ac90()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    TESObjectREFR* pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
bool ResolveHandle_14000ac90(const unsigned int* phandle, SmartPtr_14000ac90& rptr);

// the invalid handle value
extern unsigned int DAT_1438cce04;

struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(DAT_1438cce04) {}
    ObjectRefHandle(unsigned int auiHandle) : uiHandle(auiHandle) {}
    ObjectRefHandle(const ObjectRefHandle& rhs) : uiHandle(rhs.uiHandle) {}

    SmartPtr_14000ac90 get() const
    {
        SmartPtr_14000ac90 spResult;
        ResolveHandle_14000ac90(&uiHandle, spResult);
        return spResult;
    }

    unsigned int uiHandle;
};

unsigned int* FUN_140e753a0(void* pProcess, unsigned int* pOut);

class AIProcess
{
public:
    ObjectRefHandle GetCurrentFurniture() { unsigned int uiHandle; return ObjectRefHandle(*FUN_140e753a0(this, &uiHandle)); }
};
unsigned int FUN_140e75330(AIProcess* pProcess);

class Actor : public TESObjectREFR
{
public:
    char pade8[0x300 - 0xe8];
    AIProcess* pCurrentProcess;

    AIProcess* GetProcess() const { return pCurrentProcess; }
};

class BSFurnitureMarker
{
public:
    char pad00[0x1c];
    unsigned int uiEntryTypes;
};

class TESFurniture
{
public:
    const BSFurnitureMarker* GetMarker(unsigned int auiIndex);
};

struct ConditionCheckParams
{
    TESObjectREFR* pSubject;
};

// the furniture reference, held while its marker is read
struct FurnitureRef
{
    FurnitureRef(SmartPtr_14000ac90&& arspRef) : spRef(static_cast<SmartPtr_14000ac90&&>(arspRef)) {}

    SmartPtr_14000ac90 spRef;
};

namespace Script
{
    bool IsFurnitureExitTypeConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d2ba0 (the game prints the entry-type label here too)
bool Script::IsFurnitureExitTypeConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult)
{
    // the result is cleared as a 32-bit integer zero (as in the game's other condition functions)
    *(uint32_t*)&afResult = 0;
    TESObjectREFR* pRef = arParams.pSubject;
    Actor* pActor = pRef ? pRef->AsActor() : 0;
    AIProcess* pProcess = pActor ? pActor->GetProcess() : 0;
    const unsigned int uiMarker = pProcess ? FUN_140e75330(pProcess) : (unsigned int)-1;
    ObjectRefHandle hFurniture = pProcess ? pProcess->GetCurrentFurniture() : ObjectRefHandle();
    FurnitureRef kFurniture(hFurniture.get());
    TESObjectREFR* pFurnitureRef = kFurniture.spRef.pObject;
    TESFurniture* pFurniture = (pFurnitureRef && pFurnitureRef->IsFurniture()) ? pFurnitureRef->GetFurniture() : 0;
    if (pFurniture)
    {
        const BSFurnitureMarker* pMarker = pFurniture->GetMarker(uiMarker);
        if (pMarker)
        {
            afResult = (pMarker->uiEntryTypes & (unsigned int)(uintptr_t)apParam1) > 0 ? 1.0f : 0.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->PrintLine("IsFurnitureEntryType >> %0.2f", afResult);
        }
    }
    return true;
}
}   // namespace f4m_1404d2ba0
