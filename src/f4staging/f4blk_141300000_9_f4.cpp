// src/f4staging/f4blk_141300000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <new>
#include <utility>
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1413090f0
namespace f4m_1413090f0 {
struct ScriptTypeInfo {
    union { uint64_t raw; unsigned int type; };
    ScriptTypeInfo& operator=(const ScriptTypeInfo& other) { raw = other.raw; return *this; }
};
struct _141309ec0_Variable {
    ScriptTypeInfo typeInfo;
    uint64_t value;
};
struct _141309ec0_VM;
_141309ec0_Variable* BindScriptObject_141309ec0(_141309ec0_Variable*, void*, _141309ec0_VM*);
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern unsigned int DAT_145a69260;
extern _141309ec0_Variable DAT_145a69250;
extern void DAT_142bd23c0();
void FUN_1426f0960(_141309ec0_Variable*);
void FUN_1426f0fb0(_141309ec0_Variable*, const _141309ec0_Variable*);
struct ScriptResultArray {
    void* heap;
    _141309ec0_Variable* values;
};
bool FUN_140551440(ScriptResultArray*, unsigned int);
struct ScriptBindingProvider {
    _141309ec0_VM* GetVM() const { return *reinterpret_cast<_141309ec0_VM* const*>(reinterpret_cast<const char*>(this) + 0x60); }
};
class ScriptContextGuard {
    unsigned int previous;
public:
    ScriptContextGuard(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScriptContextGuard() { DAT_146a8c9c0 = previous; }
};
template<class T> inline void SwapBindingValue(T& first, T& second) {
    T saved = first;
    first = second;
    second = saved;
}
struct PackageScriptBinding {
    void** package;
    ScriptBindingProvider* provider;
};
// src: PC_PDB_2019 0x1413090f0
bool FUN_1413090f0(const PackageScriptBinding* binding, ScriptResultArray* results) {
    ScriptContextGuard context(0x12);
    FUN_140551440(results, 1);
    if (*binding->package) {
        _141309ec0_Variable value;
        BindScriptObject_141309ec0(&value, *binding->package, binding->provider->GetVM());
        _141309ec0_Variable* result = results->values;
        SwapBindingValue(value.typeInfo, result->typeInfo);
        SwapBindingValue(value.value, result->value);
        FUN_1426f0960(&value);
    } else {
        if (!(DAT_145a69260 & 1)) {
            DAT_145a69260 |= 1;
            DAT_145a69250.typeInfo.raw = 0;
            DAT_145a69250.typeInfo.type = 0;
            DAT_145a69250.value = 0;
            atexit(DAT_142bd23c0);
        }
        FUN_1426f0fb0(results->values, &DAT_145a69250);
    }

    return true;
}
}   // namespace f4m_1413090f0

// @f4 0x141309210
namespace f4m_141309210 {
extern __declspec(thread) int DAT_146a8c9c0;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        // move assignment swaps type and value with the temporary, whose destructor (Cleanup) then releases the old value
        Variable& operator=(Variable&& arOther)
        {
            std::swap(arOther.kType, kType);
            std::swap(arOther.kValue.p, kValue.p);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);
        void Cleanup();

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

// TESForm::As<Actor>() as the image inlines it (form type 0x41 = ACHR)
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> / <Actor> (no decorated names in the shared symbol map)
BSScript::Variable FUN_141309c90(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);
BSScript::Variable FUN_14130a0f0(Actor* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

inline const BSScript::Variable& GetNoneVar()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}

// stand-in for the event the handler forwards (two references)
struct FragmentEvent_141309210
{
    TESObjectREFR* pRef;     // 00
    TESObjectREFR* pActor;   // 08
};

// stand-in for BGSGameScriptFragmentEventHandler (only the VM it keeps)
struct Handler_141309210
{
    uint8_t pad00[0x60];
    BSScript::IVirtualMachine* pVM;   // 60
};

// closure of <lambda_74a5677d8445429941d293114f04ff81> (captures &aEvent, this)
struct Closure_141309210
{
    const FragmentEvent_141309210* pEvent;
    Handler_141309210* pThis;
};

// src: PC_PDB_2019 0x141309210
// <lambda_74a5677d8445429941d293114f04ff81>::operator()(BSScrapArray<BSScript::Variable>& arArgs)
bool FUN_141309210(const Closure_141309210* apClosure, BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs)
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable kVar = FUN_141309c90(apClosure->pEvent->pRef, *apClosure->pThis->pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    TESObjectREFR* pRef = apClosure->pEvent->pActor;
    if (pRef && AsActor(pRef))
    {
        BSScript::Variable kVar = FUN_14130a0f0(static_cast<Actor*>(pRef), *apClosure->pThis->pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        arArgs[1] = GetNoneVar();
    }
    return true;
}
}   // namespace f4m_141309210

// @f4 0x141309620
namespace f4m_141309620 {
// A pooled string: two strings are equal when they share the same pool entry.
class BSFixedString {
public:
    bool operator==(const BSFixedString& aRhs) const { return pEntry == aRhs.pEntry; }

    const void* pEntry;
};

// The reference counted base of script objects (count after the vtable pointer).
class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    T& operator*() const { return *pObject; }

    T* pObject;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {
    // The type of a script value; the low word holds the raw type for the simple types.
    class TypeInfo {
    public:
        enum RawType {
            kNone
        };

        TypeInfo() {}
        TypeInfo(RawType eType) : uiRawType(0) { *reinterpret_cast<RawType*>(&uiRawType) = eType; }

        uint64_t uiRawType;
    };

    // A script value.
    class Variable {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& aRhs)
        {
            Assign(aRhs);
            return *this;
        }

        // Takes the value of aRhs and gives it this one's old value, which aRhs then releases.
        Variable& operator=(Variable&& aRhs)
        {
            TypeInfo kOldType = aRhs.kType;
            aRhs.kType = kType;
            kType = kOldType;
            int64_t iOldValue = aRhs.kValue.i;
            aRhs.kValue.i = kValue.i;
            kValue.i = iOldValue;
            return *this;
        }

        TypeInfo kType;
        union {
            int64_t i;
        } kValue;

    private:
        void Assign(const Variable& aRhs);
        void Cleanup();
    };

    class IVirtualMachine : public BSIntrusiveRefCounted {
    };
}

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pVtable;                  // 0x00 (no virtuals used here)
    void* pSourceFiles;             // 0x08
    uint32_t uiFormFlags;           // 0x10
    uint32_t uiFormID;              // 0x14
    uint16_t usInGameFormFlags;     // 0x18
    uint8_t ucFormType;             // 0x1A
};

enum {
    FORM_TYPE_QUEST = 0x50   // name guessed: GetAlias below is a TESQuest member
};

class BGSBaseAlias {
public:
    // Slots 0 to 2 are not used here.
    virtual ~BGSBaseAlias();
    virtual void Unused01();
    virtual void Unused02();
    // src: modding community (slot 3)
    virtual const BSFixedString& QType() const;
};

class BGSRefAlias : public BGSBaseAlias {
};

class TESQuest : public TESForm {
public:
    BGSBaseAlias* GetAlias(uint32_t auiAliasID) const;
};

// The alias type names a reference alias can have (which global is which is not known).
extern BSFixedString DAT_1459da838;
extern BSFixedString DAT_1458e29a8;

// src: PC_PDB_2019 (BSScript::Internal::CreateVarFromValue<BGSRefAlias>)
BSScript::Variable FUN_14130a320(const BGSRefAlias* apValue, BSScript::IVirtualMachine& arVM);

// The event sent when a scene action runs. Field names are guessed from their use.
struct TESSceneActionEvent {
    uint32_t uiSceneFormID;
    uint32_t uiActionID;
    uint32_t uiQuestFormID;
    uint32_t uiAliasID;
};

namespace GameScript {
    // The handler that runs script fragments. Only the VM pointer is used here; the other fields are not named.
    class FragmentEventHandler {
    public:
        void* pSinkVtable00;   // the eight event-sink base vtables
        void* pSinkVtable08;
        void* pSinkVtable10;
        void* pSinkVtable18;
        void* pSinkVtable20;
        void* pSinkVtable28;
        void* pSinkVtable30;
        void* pSinkVtable38;
        void* pUnknown40;      // meaning unknown
        void* pGameVM;         // guessed name
        void* pUnknown50;      // meaning unknown
        void* pUnknown58;      // meaning unknown
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;
    };
}


// Function-local static with its compiler-generated guard word and atexit destructor.
union NoneVarStorage_141309620 {
    uint64_t words[2];
    uint32_t dwords[4];
};
extern uint32_t DAT_145a69260;
extern NoneVarStorage_141309620 DAT_145a69250;
extern char DAT_142bd23c0;
extern "C" void FUN_142936bcc(void*);
extern "C" void FUN_1426f0fb0(void*, const void*);

struct TlsData_141309620 {
    uint8_t unk00[0x9c0];
    uint32_t state;
};

// Files the allocations of a scope under one memory context and restores the previous one at its end.
// Name guessed.
class ScopedMemoryContext {
public:
    ScopedMemoryContext(uint32_t auiContext) : uiPrevContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevContext; }

private:
    uint32_t uiPrevContext;
};

// Stand-in for the lambda in FragmentEventHandler::ProcessEvent(const TESSceneActionEvent&, ...), which captures
// the event by reference and the handler (a <lambda_...> type cannot be named in source; this name is guessed).
// It fills the one fragment argument with the event's reference alias, or with None.
struct SceneActionAliasArgument {
    const TESSceneActionEvent& aEvent;
    GameScript::FragmentEventHandler* pHandler;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x141309620
bool SceneActionAliasArgument::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    ScopedMemoryContext kContext(18);
    arArgs.SetSize(1);

    TESForm* pForm = TESForm::GetFormByNumericID(aEvent.uiQuestFormID);
    if (pForm && pForm->ucFormType == FORM_TYPE_QUEST) {
        BGSBaseAlias* pBaseAlias = static_cast<TESQuest*>(pForm)->GetAlias(aEvent.uiAliasID);
        const BGSRefAlias* pAlias = 0;
        if (pBaseAlias && (pBaseAlias->QType() == DAT_1459da838 || pBaseAlias->QType() == DAT_1458e29a8)) {
            pAlias = static_cast<BGSRefAlias*>(pBaseAlias);
        }
        BSScript::Variable kAliasVar = FUN_14130a320(pAlias, *pHandler->spVM);
        arArgs[0] = std::move(kAliasVar);
    } else {
        if ((DAT_145a69260 & 1) == 0) {
            DAT_145a69250.words[0] = 0;
            DAT_145a69250.dwords[0] = 0;
            DAT_145a69260 |= 1;
            DAT_145a69250.words[1] = 0;
            FUN_142936bcc(&DAT_142bd23c0);
        }
        FUN_1426f0fb0(&arArgs[0], &DAT_145a69250);
    }
    return true;
}
}   // namespace f4m_141309620

// @f4 0x141309ec0
namespace f4m_141309ec0 {
struct _141309ec0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141309ec0_TypePtr {
    _141309ec0_TypeInfo* ptr;
    _141309ec0_TypePtr() : ptr(0) {}
    ~_141309ec0_TypePtr() {
        _141309ec0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141309ec0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141309ec0_Variable {
    _141309ec0_VarType type;
    uint64_t value;
};

struct _141309ec0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141309ec0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141309ec0_TypeInfo** out);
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
    virtual _141309ec0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141309ec0_VarType* FUN_1426fcb40(_141309ec0_VarType* out, _141309ec0_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141309ec0_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_14130a760(void** objPtr, void* obj, _141309ec0_Policy* pol, _141309ec0_VM* vm);
_141309ec0_VarType* FUN_1426fcb80(_141309ec0_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141309ec0_Variable* v);
void FUN_1426ef120(_141309ec0_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141309ec0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141309ec0_ObjPtr {
    void* ptr;
    _141309ec0_ObjPtr() : ptr(0) {}
    ~_141309ec0_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141309ec0(), p, false);
        }
    }
};

static inline void InitType_141309ec0(_141309ec0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141309ec0(_141309ec0_Variable* v, const _141309ec0_VarType& t) {
    _141309ec0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x52 and stores it in the output variable.
// src: reasoned name
_141309ec0_Variable* BindScriptObject_141309ec0(_141309ec0_Variable* out, void* obj, _141309ec0_VM* vm) {
    InitType_141309ec0(&out->type);
    out->value = 0;
    if (obj) {
        _141309ec0_VarType vt;
        {
            _141309ec0_TypePtr tp;
            _141309ec0_VarType tmp;
            _141309ec0_VarType def;
            _141309ec0_VarType* p;
            if (vm->ResolveType(0x52, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141309ec0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x52, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_14130a760(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141309ec0_VarType tmp2;
            ResetVar_141309ec0(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141309ec0
