// src/f4staging/f4blk_141350000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14135c100
namespace f4m_14135c100 {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_SCRIPT_UTILS = 0x12
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The engine's interned string handle (BSFixedString.h does not declare its members yet).
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

// sNoneObjNameC (src: PC_PDB_2019): the name a script gives an object that is not there.
extern BSFixedString DAT_145add160;

namespace BSScript
{
// How the script VM turns game objects into handles and back. Only the two slots used here are named, after the
// overrides in the shared symbol map:
//   ?GetHandleForObject@HandlePolicy@GameScript@@UEBA_KIPEBX@Z
//   ?ConvertHandleToString@HandlePolicy@GameScript@@UEBAX_KAEAVBSFixedString@@@Z
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const;   // 0x38
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;   // 0x78
};

// The script VM; only the slot used here is named (by use: it returns the policy the two calls above go to).
class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const;   // 0x198
};
}

// The captures of the callback that names a form for a script message: the form and the VM.
struct FormObjectNameCallback
{
    void operator()(BSFixedString& arName) const;

    const TESForm* pForm;                   // 0x0
    const BSScript::IVirtualMachine* pVM;   // 0x8
};

// A lambda's operator() in the game (BGSGameScriptUtils.cpp); the closure's name and its two captures are reasoned.
// Gives the handle string of the captured form, or the "none" name when there is no form.
// src: PC_PDB_2019 0x14135c100
void FormObjectNameCallback::operator()(BSFixedString& arName) const
{
    AutoMemContext memContext(MEM_CONTEXT_SCRIPT_UTILS);
    const BSScript::IObjectHandlePolicy& rPolicy = pVM->GetObjectHandlePolicy();
    if (pForm)
    {
        const unsigned __int64 uiHandle = rPolicy.GetHandleForObject(pForm->cFormType, pForm);
        rPolicy.ConvertHandleToString(uiHandle, arName);
    }
    else
    {
        arName = DAT_145add160;
    }
}
}   // namespace f4m_14135c100

// @f4 0x14135c250
namespace f4m_14135c250 {
// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int DAT_146a8c9c0;

// Memory contexts; only the one this lambda switches to is known here.
enum MEM_CONTEXT
{
    MC_14135c250 = 0x12
};

// Switches the thread's memory context for the lifetime of the object.  src: PC_PDB_2019 (constructor 0x1400078e0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// src: PC_PDB_2019 (class BSFixedString, 8 bytes)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRHS);  // 0x141b41ed0

    void* pData;
};

// sNoneObjNameC (pack data_names)
extern const BSFixedString DAT_145add160;

namespace BSScript
{
    class ILoader;
    class ITypeLinkedCallback;
    class ObjectTypeInfo;
    class StructTypeInfo;
    class Object;
    class Struct;
    class Array;
    class TypeInfo;
    class IFunction;
    class Variable;
    class BoundScript;
    class IStackCallbackFunctor;
    class ErrorLogger;

    // Slot order from the modding community's published layout of the 1.10.163 interface; the names
    // GetHandleForObject and ConvertHandleToString and their signatures are confirmed by
    // GameScript::HandlePolicy's overrides (PC_PDB_2019 0x1412e2370, 0x1412e31e0).
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiTypeID, unsigned __int64 aHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 aHandle, unsigned int& auiTypeID) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 aHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiTypeID, const void* apObject) const = 0;  // +0x38
        virtual bool HasParent(unsigned __int64 aChildHandle) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned __int64 aChildHandle) const = 0;
        virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 aNewHandle) const = 0;
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 aSaveHandle) const = 0;
        virtual void* GetObjectForHandle(unsigned int auiTypeID, unsigned __int64 aHandle) const = 0;
        virtual void PersistHandle(unsigned __int64 aHandle) = 0;
        virtual void ReleaseHandle(unsigned __int64 aHandle) = 0;
        virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const = 0;  // +0x78
    };

    // Slot order from the modding community's published layout of the 1.10.163 interface. Smart-pointer
    // and functor parameters are written as plain pointers; only the slot positions matter here.
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();                                                                       // 00
        virtual void SetLoader(ILoader* apLoader) = 0;                                                    // 01
        virtual void SetLinkedCallback(ITypeLinkedCallback* apCallback) = 0;                              // 02
        virtual void Update(float afBudget) = 0;                                                          // 03
        virtual void UpdateTasklets(float afBudget) = 0;                                                  // 04
        virtual void SetOverstressed(bool abOverstressed) = 0;                                            // 05
        virtual bool IsCompletelyFrozen() const = 0;                                                      // 06
        virtual bool RegisterObjectType(unsigned int auiTypeID, const char* apName) = 0;                  // 07
        virtual bool GetScriptObjectType(unsigned int auiTypeID, ObjectTypeInfo*& arpType) = 0;           // 08-09
        virtual bool GetScriptObjectType(const BSFixedString& arName, ObjectTypeInfo*& arpType) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int auiTypeID, ObjectTypeInfo*& arpType) const = 0;  // 0A-0B
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString& arName, ObjectTypeInfo*& arpType) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString& arName, unsigned int& auiTypeID) const = 0;  // 0C
        virtual void GetScriptObjectsWithATypeID(void* apNameList) const = 0;                            // 0D
        virtual bool GetParentNativeType(const BSFixedString& arChild, ObjectTypeInfo*& arpParent) = 0;    // 0E
        virtual bool TypeIsValid(const BSFixedString& arName) = 0;                                        // 0F
        virtual bool ReloadType(const char* apName) = 0;                                                  // 10
        virtual void TasksToJobs(void* apJobList) = 0;                                                    // 11
        virtual void CalculateFullReloadList(const void* apTypes, void* apList) const = 0;               // 12
        virtual bool GetScriptStructType(const BSFixedString& arName, StructTypeInfo*& arpType) = 0;      // 13
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString& arName, StructTypeInfo*& arpType) const = 0;  // 14
        virtual bool GetChildStructTypes(const BSFixedString& arParent, void* apTypes) const = 0;         // 15
        virtual bool CreateObject(const BSFixedString& arName, Object*& arpObject) = 0;                   // 16-17
        virtual bool CreateObject(const BSFixedString& arName, const void* apProperties, Object*& arpObject) = 0;
        virtual bool CreateStruct(const BSFixedString& arName, Struct*& arpStruct) = 0;                   // 18
        virtual bool CreateArray(unsigned int aeElementType, const BSFixedString& arElementTypeName, unsigned int auiCount, Array*& arpArray) = 0;  // 19-1A
        virtual bool CreateArray(const TypeInfo& arType, unsigned int auiCount, Array*& arpArray) = 0;
        virtual bool BindNativeMethod(IFunction* apFunction) = 0;                                         // 1B
        virtual void SetCallableFromTasklets(const char* apObject, const char* apFunction, bool abCallable) = 0;  // 1C-1D
        virtual void SetCallableFromTasklets(const char* apObject, const char* apState, const char* apFunction, bool abCallable) = 0;
        virtual void ForEachBoundObject(unsigned __int64 aHandle, const void* apFunctor) = 0;             // 1E
        virtual bool FindBoundObject(unsigned __int64 aHandle, const char* apTypeName, bool abAllowConst, Object*& arpObject, bool abExactMatch) const = 0;  // 1F
        virtual void MoveBoundObjects(unsigned __int64 aSourceHandle, unsigned __int64 aDestHandle) = 0;  // 20
        virtual void ResetAllBoundObjects(unsigned __int64 aHandle) = 0;                                  // 21
        virtual bool CastObject(Object* const& arpSource, ObjectTypeInfo* const& arpTargetType, Object*& arpCast) = 0;  // 22
        virtual bool SetPropertyValue(Object* const& arpSelf, const char* apProperty, const Variable& arValue, IStackCallbackFunctor* const& arpCallback) = 0;  // 23
        virtual bool GetPropertyValue(Object* const& arpSelf, const char* apProperty, IStackCallbackFunctor* const& arpCallback) = 0;  // 24
        virtual bool GetVariableValue(Object* const& arpObject, unsigned int auiIndex, Variable& arValue) const = 0;  // 25-26
        virtual bool GetVariableValue(unsigned __int64 aHandle, const BSFixedString& arScript, unsigned int auiIndex, Variable& arValue) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64 aHandle, const BSFixedString& arEvent) const = 0;  // 27
        virtual bool AddEventRelay(unsigned __int64 aSourceHandle, const BSFixedString& arEvent, Object* const& arpDest) = 0;  // 28
        virtual void RemoveEventRelay(unsigned __int64 aSourceHandle, const BSFixedString& arEvent, Object* const& arpDest) = 0;  // 29
        virtual void RemoveAllEventRelays(Object* const& arpDest) = 0;                                    // 2A
        virtual void SendEvent(unsigned __int64 aHandle, const BSFixedString& arEvent, const void* apArgs, const void* apFilter, IStackCallbackFunctor* const& arpCallback) = 0;  // 2B
        virtual bool DispatchStaticCall(const BSFixedString& arObject, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;  // 2C
        virtual bool DispatchMethodCall(unsigned __int64 aHandle, const BSFixedString& arObject, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;  // 2D-2E
        virtual bool DispatchMethodCall(Object* const& arpSelf, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64 aHandle, BoundScript* const& arpScript, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;  // 2F
        virtual bool IsWaitingOnLatent(unsigned int auiStackID) const = 0;                                // 30
        virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arValue) = 0;             // 31
        virtual ErrorLogger& GetErrorLogger() const = 0;                                                  // 32
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;                                         // 33 (+0x198)
    };
}

// The lambda's closure: the object it names (+0) and the script virtual machine (+8).
struct NameClosure_14135c250
{
    const void* pObject;
    BSScript::IVirtualMachine* pVM;
};

// <lambda_c64b4243e6ee272369864dd28396c1d2>::operator()(BSFixedString& arName), written as a free
// function over its closure (a lambda's call operator cannot be defined out of line).
// src: PC_PDB_2019 0x14135c250
void FUN_14135c250(const NameClosure_14135c250* apClosure, BSFixedString& arName)
{
    AutoMemContext kMemContext(MC_14135c250, true, 0, 0);
    BSScript::IObjectHandlePolicy& rPolicy = apClosure->pVM->GetObjectHandlePolicy();
    if (apClosure->pObject)
    {
        unsigned __int64 uiHandle = rPolicy.GetHandleForObject(0xA0, apClosure->pObject);
        rPolicy.ConvertHandleToString(uiHandle, arName);
    }
    else
    {
        arName = DAT_145add160;
    }
}
}   // namespace f4m_14135c250

// @f4 0x14135c860
namespace f4m_14135c860 {
struct _14135c860_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14135c860_TypePtr {
    _14135c860_TypeInfo* ptr;
    _14135c860_TypePtr() : ptr(0) {}
    ~_14135c860_TypePtr() {
        _14135c860_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _14135c860_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _14135c860_Variable {
    _14135c860_VarType type;
    uint64_t value;
};

struct _14135c860_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _14135c860_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _14135c860_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _14135c860_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_14135c860_VarType* FUN_1426fcb40(_14135c860_VarType* out, _14135c860_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_14135c860_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_14135d680(void** objPtr, void* obj, _14135c860_Policy* pol, _14135c860_VM* vm);
_14135c860_VarType* FUN_1426fcb80(_14135c860_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_14135c860_Variable* v);
void FUN_1426ef120(_14135c860_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_14135c860() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _14135c860_ObjPtr {
    void* ptr;
    _14135c860_ObjPtr() : ptr(0) {}
    ~_14135c860_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_14135c860(), p, false);
        }
    }
};

static inline void InitType_14135c860(_14135c860_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_14135c860(_14135c860_Variable* v, const _14135c860_VarType& t) {
    _14135c860_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
_14135c860_Variable* BindScriptObject_14135c860(_14135c860_Variable* out, void* obj, _14135c860_VM* vm) {
    InitType_14135c860(&out->type);
    out->value = 0;
    if (obj) {
        _14135c860_VarType vt;
        {
            _14135c860_TypePtr tp;
            _14135c860_VarType tmp;
            _14135c860_VarType def;
            _14135c860_VarType* p;
            if (vm->ResolveType(0x0, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _14135c860_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_14135d680(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _14135c860_VarType tmp2;
            ResetVar_14135c860(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_14135c860

// @f4 0x14135ccc0
namespace f4m_14135ccc0 {
struct _14135ccc0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14135ccc0_TypePtr {
    _14135ccc0_TypeInfo* ptr;
    _14135ccc0_TypePtr() : ptr(0) {}
    ~_14135ccc0_TypePtr() {
        _14135ccc0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _14135ccc0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _14135ccc0_Variable {
    _14135ccc0_VarType type;
    uint64_t value;
};

struct _14135ccc0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _14135ccc0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _14135ccc0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _14135ccc0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_14135ccc0_VarType* FUN_1426fcb40(_14135ccc0_VarType* out, _14135ccc0_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_14135ccc0_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_14135d820(void** objPtr, void* obj, _14135ccc0_Policy* pol, _14135ccc0_VM* vm);
_14135ccc0_VarType* FUN_1426fcb80(_14135ccc0_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_14135ccc0_Variable* v);
void FUN_1426ef120(_14135ccc0_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_14135ccc0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _14135ccc0_ObjPtr {
    void* ptr;
    _14135ccc0_ObjPtr() : ptr(0) {}
    ~_14135ccc0_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_14135ccc0(), p, false);
        }
    }
};

static inline void InitType_14135ccc0(_14135ccc0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_14135ccc0(_14135ccc0_Variable* v, const _14135ccc0_VarType& t) {
    _14135ccc0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x4 and stores it in the output variable.
// src: reasoned name
_14135ccc0_Variable* BindScriptObject_14135ccc0(_14135ccc0_Variable* out, void* obj, _14135ccc0_VM* vm) {
    InitType_14135ccc0(&out->type);
    out->value = 0;
    if (obj) {
        _14135ccc0_VarType vt;
        {
            _14135ccc0_TypePtr tp;
            _14135ccc0_VarType tmp;
            _14135ccc0_VarType def;
            _14135ccc0_VarType* p;
            if (vm->ResolveType(0x4, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _14135ccc0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x4, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_14135d820(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _14135ccc0_VarType tmp2;
            ResetVar_14135ccc0(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_14135ccc0
