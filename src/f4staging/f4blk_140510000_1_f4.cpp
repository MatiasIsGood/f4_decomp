// src/f4staging/f4blk_140510000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x1405112d0
namespace f4m_1405112d0 {
// the per-thread switch that echoes script results to the console
extern __declspec(thread) bool DAT_146a8c830;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

struct SCRIPT_PARAMETER;
class ScriptLocals;

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    NiPointer(NiPointer&& rhs) : pObject(rhs.pObject) { rhs.pObject = 0; }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H kHandle;
};

class HandleManager;

template <class T, class M = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr);
};

template <class T>
struct RefHolder
{
    RefHolder(NiPointer<T>&& arspRef) : spRef(static_cast<NiPointer<T>&&>(arspRef)) {}
    NiPointer<T> spRef;
};

inline NiPointer<TESObjectREFR> GetSmartPointer(BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(arHandle, spResult);
    return spResult;
}

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t auiAliasID) const;
};

// the quest the running script belongs to, per thread
extern __declspec(thread) TESQuest* DAT_146a8c850;

// writes a form id into a script result
void FUN_1404e4400(uint32_t* apFormID, float& arResult);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, uint32_t& arOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, ...);
    static bool GetAliasedRefFunction(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, float& arResult, uint32_t& arOpcodeOffset);
};

// src: PC_PDB_2019 0x1405112d0
bool Script::GetAliasedRefFunction(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, float& arResult, uint32_t& arOpcodeOffset)
{
    bool bResult = true;
    *(uint32_t*)&arResult = 0;
    uint32_t uiAliasID = 0;
    if (!ParseParameters(apParamInfo, apScriptData, arOpcodeOffset, apThisObj, apContainingObj, apScriptObj, apLocals, &uiAliasID))
        bResult = false;
    uint32_t uiFormID = 0;
    if (bResult)
    {
        TESQuest* pQuest = DAT_146a8c850;
        if (pQuest)
        {
            BSPointerHandle<TESObjectREFR> hRef = pQuest->GetAliasedRef(uiAliasID);
            RefHolder<TESObjectREFR> kRef(GetSmartPointer(hRef));
            if (kRef.spRef)
            {
                uiFormID = kRef.spRef->iFormID;
                FUN_1404e4400(&uiFormID, arResult);
            }
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->PrintLine("GetAliasedRef >> (%08x)", uiFormID);
    }
    return bResult;
}
}   // namespace f4m_1405112d0
