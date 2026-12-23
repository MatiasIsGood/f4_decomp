// src/f4staging/f4blk_140520000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include <intrin.h>
#include "TESObjectREFR.h"

// @f4 0x1405211f0
namespace f4m_1405211f0 {
class BSFixedString
{
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* QString() const;
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0xc];
    uint32_t formID;
    uint8_t pad18[2];
    uint8_t formType;
};

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    // src: PC_PDB_2019 0x1405211f0
    static bool FindForm(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFmt, ...);
};
extern "C" ConsoleLog* DAT_1458e0ae0;

struct FormTypeInfo
{
    uint32_t formType;
    uint32_t pad;
    const char* name;
    uint8_t pad10[8];
};
extern "C" FormTypeInfo DAT_1436d67d0[];

struct TableEntry
{
    BSFixedString name;
    TESForm* form;
    TableEntry* next;
};

class FormMap
{
public:
    uint8_t pad0[0xc];
    uint32_t m_size;
    uint8_t pad10[0x18];
    TableEntry* m_entries;

    struct Iterator
    {
        TableEntry* cur;
        TableEntry* end;
        __forceinline Iterator() : cur(0), end(0) {}
        __forceinline Iterator& operator++()
        {
            do
            {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }
        __forceinline bool operator!=(const TableEntry* p) const { return cur != p; }
    };

    __forceinline Iterator begin() const
    {
        Iterator it;
        if (m_entries)
        {
            it.cur = m_entries;
            it.end = m_entries + m_size;
        }
        while (m_entries && it.cur < it.end && !it.cur->next)
            ++it.cur;
        return it;
    }
    __forceinline TableEntry* end() const
    {
        return m_entries ? (m_entries + m_size) : 0;
    }
};
extern "C" FormMap* DAT_1458d36d0;

const char* BSstristr(const char* apHaystack, const char* apNeedle);

bool Script::FindForm(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char pstring1[512];
    memset(pstring1, 0, sizeof(pstring1));
    char pstring2[512];
    memset(pstring2, 0, sizeof(pstring2));

    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pstring1, pstring2))
        return false;

    FormMap* pMap = DAT_1458d36d0;
    if (pMap)
    {
        FormMap::Iterator it = pMap->begin();
        while (it != pMap->end())
        {
            BSFixedString editorID;
            TESForm* form = 0;
            if (it.cur)
            {
                editorID = it.cur->name;
                form = it.cur->form;
            }
            if ((pstring2[0] == 0 && BSstristr(editorID.QString(), pstring1)) ||
                (pstring2[0] != 0 && _stricmp(pstring1, DAT_1436d67d0[form->formType].name) == 0 && BSstristr(editorID.QString(), pstring2)))
            {
                uint32_t id = form->formID;
                const char* s = editorID.QString();
                DAT_1458e0ae0->PrintLine("%s %s(%08X)", DAT_1436d67d0[form->formType].name, s, id);
            }
            ++it;
        }
    }
    return true;
}
}   // namespace f4m_1405211f0

// @f4 0x140521b50
namespace f4m_140521b50 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR : public TESForm {};

class ConsoleLog { public: void PrintLine(const char* apFormat, ...); };
extern ConsoleLog* DAT_1458e0ae0;   // ConsoleLog::pinstanceS

extern const char DAT_142c9c520[];  // "Stopped"
extern const char DAT_142c9c528[];  // "Waiting For Stage"
extern const char DAT_142c9c540[];  // "Waiting For Promotion"
extern const char DAT_142c9c558[];  // "Running"
extern const char DAT_142c9c560[];  // "Enabled (but not running or waiting)"
extern const char DAT_142c9c588[];  // "--- Quest state ----..."
extern const char DAT_142c9c5b8[];  // " (Dormant)"
extern const char DAT_142c9c5c4[];  // "Yes"
extern const char DAT_142c9c5c8[];  // "No"
extern const char DAT_142c9c5d0[];  // "Enabled?\t\t\t%s%s"
extern const char DAT_142c9c5e0[];  // "State:\t\t\t%s"
extern const char DAT_142c9c5f0[];  // "Current stage:\t%u"
extern const char DAT_142c9c608[];  // "Priority:\t\t%u"
extern const char DAT_142c4bb83[];  // ""

class QueuedPromoteQuestTask;
class TESQuest : public TESForm
{
public:
    void OutputAliases();
    unsigned int GetCurrentStage();
    bool QStopping() const { return kFlags.bStopping; }
    bool QDormant() const { return kFlags.bDormant; }
    bool QEnabled() const { return kFlags.bEnabled; }
    bool QRunning() const { return QEnabled() && !QStopping() && !pPromoteTask; }
    char pad020[0xf4 - 0x20];
    struct QuestFlags { unsigned short bEnabled : 1; unsigned short bFlags1 : 6; unsigned short bStopping : 1; unsigned short bFlags8 : 6; unsigned short bDormant : 1; unsigned short bFlags15 : 1; } kFlags;   // +0xf4
    unsigned char ucPriority;           // +0xf6
    char pad0F7[0x2d0 - 0xf7];
    QueuedPromoteQuestTask* pPromoteTask;   // +0x2d0
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06();
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject);   // +0x38
    };
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void V001();
        virtual void V002();
        virtual void V003();
        virtual void V004();
        virtual void V005();
        virtual void V006();
        virtual void V007();
        virtual void V008();
        virtual void V009();
        virtual void V010();
        virtual void V011();
        virtual void V012();
        virtual void V013();
        virtual void V014();
        virtual void V015();
        virtual void V016();
        virtual void V017();
        virtual void V018();
        virtual void V019();
        virtual void V020();
        virtual void V021();
        virtual void V022();
        virtual void V023();
        virtual void V024();
        virtual void V025();
        virtual void V026();
        virtual void V027();
        virtual void V028();
        virtual void V029();
        virtual void V030();
        virtual void V031();
        virtual void V032();
        virtual void V033();
        virtual void V034();
        virtual void V035();
        virtual void V036();
        virtual void V037();
        virtual void V038();
        virtual void V039();
        virtual void V040();
        virtual void V041();
        virtual void V042();
        virtual void V043();
        virtual void V044();
        virtual void V045();
        virtual void V046();
        virtual void V047();
        virtual void V048();
        virtual void V049();
        virtual void V050();
        virtual IObjectHandlePolicy* GetObjectHandlePolicy();   // +0x198
        void IncRef() { _InterlockedIncrement(&uiRefCount); }
        long DecRef() { return _InterlockedDecrement(&uiRefCount); }

        volatile long uiRefCount;   // +0x08
    };
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(0) { *this = arRhs; }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pObject;
        if (pOld != arRhs.pObject)
        {
            T* pNew = arRhs.pObject;
            if (pNew)
                pNew->IncRef();
            pObject = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

class GameVM
{
public:
    char pad000[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // +0xb0
};
extern GameVM* DAT_1458d3308;   // GameVM::pinstanceS

void FUN_1405453a0(unsigned __int64 auiHandle, BSTSmartPointer<BSScript::IVirtualMachine>& arVM, const char* apScriptName, bool* apbResult);

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool ShowQuestVarsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console command: dumps a quest's script variables and, unless a script name is given, its aliases and state.
// src: PC_PDB_2019 0x140521b50
bool Script::ShowQuestVarsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pQuest = 0;
    char spapyrusVarAndScriptName[512] = { 0 };
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest, spapyrusVarAndScriptName))
        return false;
    if (pQuest)
    {
        bool printHeader = spapyrusVarAndScriptName[0] != 0;
        BSTSmartPointer<BSScript::IVirtualMachine> pvm(DAT_1458d3308->spVM);
        bool bOut;
        FUN_1405453a0(pvm->GetObjectHandlePolicy()->GetHandleForObject(pQuest->cFormType, pQuest), pvm, spapyrusVarAndScriptName, &bOut);
        if (!printHeader)
        {
            pQuest->OutputAliases();
            const char* pState = DAT_142c9c520;
            if (pQuest->QStopping())
                pState = DAT_142c9c528;
            else if (pQuest->pPromoteTask)
                pState = DAT_142c9c540;
            else if (pQuest->QRunning())
                pState = DAT_142c9c558;
            else if (pQuest->QEnabled())
                pState = DAT_142c9c560;
            DAT_1458e0ae0->PrintLine(DAT_142c9c588);
            DAT_1458e0ae0->PrintLine(DAT_142c9c5d0, pQuest->QEnabled() ? DAT_142c9c5c4 : DAT_142c9c5c8, pQuest->QDormant() ? DAT_142c9c5b8 : DAT_142c4bb83);
            DAT_1458e0ae0->PrintLine(DAT_142c9c5e0, pState);
            ConsoleLog* pLog = DAT_1458e0ae0;
            pLog->PrintLine(DAT_142c9c5f0, pQuest->GetCurrentStage());
            DAT_1458e0ae0->PrintLine(DAT_142c9c608, pQuest->ucPriority);
        }
    }
    return true;
}
}   // namespace f4m_140521b50

// @f4 0x140521eb0
namespace f4m_140521eb0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class BSFixedString
{
public:
    const char* data;
    BSFixedString();
    BSFixedString(const char* apStr);
    BSFixedString& operator=(BSFixedString&& arRhs);
    ~BSFixedString();
};

class IObjectHandlePolicy
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apSrcData) const;
};

struct ThreadScrapFunctionImpl
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void DeleteThis(bool abDealloc);
};

struct ThreadScrapFunction
{
    uint64_t storage[3];
    ThreadScrapFunctionImpl* pImpl;
    uint64_t pad20;

    ~ThreadScrapFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ThreadScrapFunctionImpl*>(this));
    }
};

class IVirtualMachine
{
public:
    volatile long uiRefCount;

    virtual ~IVirtualMachine();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void ForEachObject(uint64_t auiHandle, const ThreadScrapFunction& arFunc);
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

struct GameVM
{
    uint8_t pad0[0xb0];
    IVirtualMachine* spVM;
};

extern "C" GameVM* DAT_1458d3308;

struct SmartVM
{
    IVirtualMachine* ptr;
    SmartVM(IVirtualMachine* apVM) : ptr(0)
    {
        if (apVM)
        {
            ptr = apVM;
            _InterlockedIncrement(&apVM->uiRefCount);
        }
    }
    SmartVM(const SmartVM& arOther) : ptr(arOther.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~SmartVM()
    {
        IVirtualMachine* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

struct SetPapyrusVarFunctor
{
    SmartVM spVM;
    BSFixedString kVarName;
    const char* pVarValue;
};

extern "C" void FUN_14053d280(ThreadScrapFunction* apOut, const SetPapyrusVarFunctor* apFunctor);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);

    // src: PC_PDB_2019 0x140521eb0
    static bool SetPapyrusVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                   Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140521eb0
bool Script::SetPapyrusVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = true;
    if (apRefObject)
    {
        char pvarnameA[512] = { 0 };
        char pvarvalueA[512] = { 0 };

        bResult = ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pvarnameA, pvarvalueA);
        if (bResult && pvarnameA[0] && pvarvalueA[0])
        {
            SmartVM spVM(DAT_1458d3308->spVM);
            IObjectHandlePolicy* pPolicy = spVM.ptr->GetObjectHandlePolicy();
            uint32_t uiFormType = apRefObject->cFormType;
            uint64_t uiHandle = pPolicy->GetHandleForObject(uiFormType, apRefObject);

            SetPapyrusVarFunctor kfunctor = { spVM, BSFixedString(), pvarvalueA };
            char* pSuffix = strstr(pvarnameA, "_var");
            if (pSuffix)
                *pSuffix = '\0';
            kfunctor.kVarName = BSFixedString(pvarnameA);

            ThreadScrapFunction kFunc;
            FUN_14053d280(&kFunc, &kfunctor);
            spVM.ptr->ForEachObject(uiHandle, kFunc);
        }
    }

    return bResult;
}
}   // namespace f4m_140521eb0
