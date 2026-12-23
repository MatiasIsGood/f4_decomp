// src/f4staging/f4blk_1404f0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404fcc20
namespace f4m_1404fcc20 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    void* formFields[3];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class AIProcess;

class Actor : public TESObjectREFR
{
public:
    char unknown030[0x300 - 0x30];
    AIProcess* pCurrentProcess;   // 0x300
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global handle table: the age and in-use bits, and the referenced object's handle base.
struct HandleEntry
{
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

// The reference-holding pointer filled in by the handle lookup.
struct SmartPtr_14000ac90 : public NiPointer<TESObjectREFR>
{
    SmartPtr_14000ac90& operator=(TESObjectREFR* object)
    {
        NiPointer<TESObjectREFR>::operator=(object);
        return *this;
    }
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer: resolves a handle through the
// global handle table, taking a reference when the entry is live and its age matches.
inline bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arPointer)
{
    uint32_t value = *apHandle;
    if (value == 0)
    {
        arPointer = 0;
        return false;
    }

    uint32_t index = value & 0x1fffff;
    HandleEntry& entry = DAT_1438cd030[index];
    arPointer = entry.object ? static_cast<TESObjectREFR*>(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (arPointer->refCount >> 11) == index)
        return true;

    arPointer = 0;
    return false;
}

// Resolves a handle to a reference-holding pointer.
inline SmartPtr_14000ac90 GetHandleReference(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    SmartPtr_14000ac90 spObject;
    ResolveHandle_14000ac90(&arHandle.handle, spObject);
    return spObject;
}

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e2a230() const;   // GetIdleTarget
};

class TESIdleForm;
class BGSAction;

class TESIdleManager
{
public:
    TESIdleForm* FUN_1405ab170(TESObjectREFR* apActor, TESObjectREFR* apTarget, const BGSAction* apAction);   // GetIdleToPlay
};

extern TESIdleManager* DAT_1458d0aa0;   // TESIdleManager::pinstance

struct SCRIPT_PARAMETER;
class ScriptLocals;

class Script
{
public:
    static bool PickIdleFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404fcc20
bool Script::PickIdleFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor && pActor->pCurrentProcess)
    {
        SmartPtr_14000ac90 spTarget = GetHandleReference(pActor->pCurrentProcess->FUN_140e2a230());
        DAT_1458d0aa0->FUN_1405ab170(pActor, spTarget, 0);
    }
    return true;
}
}   // namespace f4m_1404fcc20
