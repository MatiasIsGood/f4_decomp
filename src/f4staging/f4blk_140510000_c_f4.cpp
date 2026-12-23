// src/f4staging/f4blk_140510000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x14051cae0
namespace f4m_14051cae0 {
class TESObjectREFR;

// Whether console commands on this thread print their results.
extern __declspec(thread) bool DAT_146a8c830;
// The reference last picked in the console on this thread.
extern __declspec(thread) TESObjectREFR* DAT_146a8c878;

// A form.
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID() const;

    unsigned int GetFormID() const { return iFormID; }

    uint64_t unk08;
    uint32_t unk10;
    uint32_t iFormID;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A counted pointer.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    // Takes over a count that was already taken on the object.
    struct Adopt {
        Adopt(T* apObject) : m_pObject(apObject) {}
        T* m_pObject;
    };
    NiPointer(const Adopt& aAdopted) : m_pObject(aAdopted.m_pObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}

    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// The object a handle stands for, with one count held on it; null when it is gone.  The manager fills a smart
// pointer, which is one plain pointer in memory; the count it took is handed over to the returned smart pointer.
template <class T>
inline NiPointer<T> GetSmartPointer(BSPointerHandle<T>& arHandle)
{
    T* pObject = 0;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, reinterpret_cast<NiPointer<T>&>(pObject));
    return typename NiPointer<T>::Adopt(pObject);
}

class Console {
public:
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abBackwards);
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;

class ConsoleLog {
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }

    void PrintLine(const char* apFormat, ...);
};

struct SCRIPT_PARAMETER;
class ScriptLocals;

void FUN_1404e4400(int* apNumericID, float* apValue);

class Script {
public:
    static bool PickNextRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                                    unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14051cae0
bool Script::PickNextRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                 TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                                 unsigned int& auiOffset)
{
    BSPointerHandle<TESObjectREFR> href = Console::PickNextRef(false);
    NiPointer<TESObjectREFR> spref(GetSmartPointer(href));
    if (DAT_146a8c830 && spref) {
        ConsoleLog::GetSingleton()->PrintLine("Selected Ref: %s (%08X)", spref->GetFormEditorID(), spref->GetFormID());
    }
    DAT_146a8c878 = spref;
    int irefID = spref ? spref->GetFormID() : 0;
    FUN_1404e4400(&irefID, &afReturnValue);
    return true;
}
}   // namespace f4m_14051cae0

// @f4 0x14051cbe0
namespace f4m_14051cbe0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: uiFormID at 0x14, its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual const char* GetFormEditorID() const;   // slot 58 (+0x1d0)

    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x14 - 8];
    unsigned int uiFormID;                // 0x14
    char cFormData18[0x20 - 0x18];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Console::PickNextRef)
class Console
{
public:
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abActorsOnly) throw();
};

// src: PC_PDB_2019 (ConsoleLog::PrintLine)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...) throw();
};

extern ConsoleLog* DAT_1458e0ae0;                              // the console log
extern __declspec(thread) bool DAT_146a8c830;                  // the thread's script runs from the console
extern __declspec(thread) TESObjectREFR* DAT_146a8c878;        // the thread's selected console reference
__declspec(noalias) void FUN_1404e4400(const int& aiFormID, float& afResult) throw();   // returns a form as a script result

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool PickNextActorFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Selects the next actor in the console, reports it when run from the console and returns it as the result.
// src: PC_PDB_2019 0x14051cbe0
bool Script::PickNextActorFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BSPointerHandle<TESObjectREFR> hRef = Console::PickNextRef(true);
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    if (DAT_146a8c830 && spRef)
    {
        ConsoleLog* pLog = DAT_1458e0ae0;
        const unsigned int uiFormID = spRef->uiFormID;
        pLog->PrintLine("Selected Actor: %s (%08X)", spRef->GetFormEditorID(), uiFormID);
    }
    DAT_146a8c878 = spRef;
    unsigned int uiFormID = 0;
    if (spRef)
        uiFormID = spRef->uiFormID;
    FUN_1404e4400(uiFormID, afReturnValue);
    return true;
}
}   // namespace f4m_14051cbe0
