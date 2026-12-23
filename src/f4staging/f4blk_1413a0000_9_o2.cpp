// src/f4staging/f4blk_1413a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"

// @f4 0x1413a90c0
namespace f4m_1413a90c0 {
struct ScriptObjectRef_1413a90c0 {
    void* obj;
};

struct HandlePolicy_1413a90c0 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413a90c0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413a90c0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413a90c0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x6b)
void* UnpackScriptForm_1413a90c0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413a90c0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x6bu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x6bu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413a90c0

// @f4 0x1413a9180
namespace f4m_1413a9180 {
// Private stand-in for FUN_1413a9180 (Q5 debt until shared headers land).
struct ElementHolder {
    void* lookup;                // 0x00
    char pad0008[0x30];
    unsigned int count;          // 0x38
};

void* FUN_142704060(void* lookup, void* holder, unsigned int index, unsigned int extra);
void* FUN_1413a90c0(void* found, void* link);

// Bounds-checks the index, locates the entry through the lookup side, then
// hands it to the shared completion step along with the caller's link.
void* FUN_1413a9180(ElementHolder* self, unsigned int index, unsigned int extra, void* link)
{
    if (index < self->count) {
        return FUN_1413a90c0(FUN_142704060(self->lookup, self, index, extra), link);
    }

    return NULL;
}
}   // namespace f4m_1413a9180

// @f4 0x1413a91c0
namespace f4m_1413a91c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a91c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a91c0

// @f4 0x1413a91d0
namespace f4m_1413a91d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a91d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a91d0

// @f4 0x1413a91e0
namespace f4m_1413a91e0 {
class NiObject {
public:
    bool FUN_1413a91e0();

    void* vtable;
};

bool NiObject::FUN_1413a91e0()
{
    return vtable != 0;
}
}   // namespace f4m_1413a91e0

// @f4 0x1413a91f0
namespace f4m_1413a91f0 {
class BGSKeyword;
class BGSLocation;
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction3<...>::StubHandler<...>::CallStub).
bool FUN_1413a8ea0(BSScript::Variable& arSelf, void (*apStub)(BSScript::IVirtualMachine*, unsigned int, BGSKeyword*, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int),
    BGSLocation* aArg1, TESObjectREFR* aArg2, TESObjectREFR* aArg3, unsigned int aArg4, unsigned int aArg5, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<BGSLocation*>
{
    static BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static BGSLocation* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
        {
            int i = arVar.value.i;
            return i < 0 ? 0 : i;
        }
        return 0;
    }
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction5)
template <class Self, class R, class A1, class A2, class A3, class A4, class A5> class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4, A5);
};

// src: PC_PDB_2019 0x1413a91f0
template <>
bool NativeFunction5<BGSKeyword, void, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    Stack* pStack = arStackFrame.pParent;  // named local: decides arVM r14 / p3 rbp allocation (found by permuter)
    unsigned int uiPage = pStack->GetPageForFrame(&arStackFrame);
    BGSLocation* p1 = TypeTraits<BGSLocation*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    TESObjectREFR* p2 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    unsigned int p4 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    unsigned int p5 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 4, uiPage, arVM);
    return FUN_1413a8ea0(arSelf, pStub, p1, p2, p3, p4, p5, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace f4m_1413a91f0

// @f4 0x1413a9390
namespace f4m_1413a9390 {
class BGSKeyword;
class BGSLocation;
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction3<...>::StubHandler<...>::CallStub).
bool FUN_1413a8fc0(BSScript::Variable& arSelf, bool (*apStub)(BSScript::IVirtualMachine*, unsigned int, BGSKeyword*, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int),
    BGSLocation* aArg1, TESObjectREFR* aArg2, TESObjectREFR* aArg3, unsigned int aArg4, unsigned int aArg5, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<BGSLocation*>
{
    static BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static BGSLocation* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
        {
            int i = arVar.value.i;
            return i < 0 ? 0 : i;
        }
        return 0;
    }
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction5)
template <class Self, class R, class A1, class A2, class A3, class A4, class A5> class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4, A5);
};

// src: PC_PDB_2019 0x1413a9390
template <>
bool NativeFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    Stack* pStack = arStackFrame.pParent;  // named local: decides arVM r14 / p3 rbp allocation (found by permuter)
    unsigned int uiPage = pStack->GetPageForFrame(&arStackFrame);
    BGSLocation* p1 = TypeTraits<BGSLocation*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    TESObjectREFR* p2 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    unsigned int p4 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    unsigned int p5 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 4, uiPage, arVM);
    return FUN_1413a8fc0(arSelf, pStub, p1, p2, p3, p4, p5, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace f4m_1413a9390

// @f4 0x1413a9530
namespace f4m_1413a9530 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a9530(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 107, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a9530

// @f4 0x1413a95b0
namespace f4m_1413a95b0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a95b0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a95b0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a95b0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x6b, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a95b0

// @f4 0x1413a9630
namespace f4m_1413a9630 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1413a9630(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1413a9630

// @f4 0x1413a9660
namespace f4m_1413a9660 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1413a9660(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413a9660

// @f4 0x1413a9690
namespace f4m_1413a9690 {
namespace BSScript {
class IVirtualMachine;
class ErrorLogger
{
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};
}

class BGSBaseAlias
{
public:
    char pad00[0x8];
    char pad08[0x8];
    class TESQuest* pOwningQuest;   // 0x10
    char pad18[4];
    uint32_t uiFlags;               // 0x1c

    bool IsOptional() const { return (uiFlags >> 1) & 1; }
};

class BGSLocAlias : public BGSBaseAlias
{
public:
    char pad20[0x40];
};

class TESQuest
{
public:
    void ClearLocAlias(const BGSLocAlias* apAlias);
};

namespace GameScript {
void LogAliasError(const BGSBaseAlias* apAlias, const char* asText, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

namespace {

// src: PC_PDB_2019 0x1413a9690
void mem_LocationAlias_Clear(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocAlias* apSelf)
{
    TESQuest* quest = apSelf->pOwningQuest;
    if (quest)
    {
        if (apSelf->IsOptional())
            quest->ClearLocAlias(apSelf);
        else
            LogAliasError(apSelf, "Cannot clear a non-optional alias", apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
}

}
}
}   // namespace f4m_1413a9690

// @f4 0x1413a96e0
namespace f4m_1413a96e0 {
namespace BSScript {
class IVirtualMachine;
}

class BGSLocation;
class TESQuest
{
public:
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
};
class BGSLocAlias
{
public:
    uint64_t unk00, unk08;
    TESQuest* pOwningQuest;   // 0x10
    unsigned int uiAliasID;   // 0x18
};

namespace GameScript {

// src: STRING "GetLocation" (native function of the script class LocationAlias)
BGSLocation* GetLocation(BSScript::IVirtualMachine*, unsigned int, BGSLocAlias* apAlias)
{
    return apAlias->pOwningQuest ? apAlias->pOwningQuest->GetAliasedLoc(apAlias->uiAliasID) : 0;
}

}
}   // namespace f4m_1413a96e0

// @f4 0x1413a97a0
namespace f4m_1413a97a0 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 162 as "LocationAlias".  src: STRING "LocationAlias"
void FUN_1413a97a0(Holder* holder)
{
    holder->sink->Report(162, "LocationAlias");
}
}   // namespace f4m_1413a97a0

// @f4 0x1413a97c0
namespace f4m_1413a97c0 {
class BGSLocAlias;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d99388;
extern void FUN_14270da50(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
    void (*nextMethod)();
    void (*setCallableFromTasklets)(PapyrusVM*, const char*, const char*, bool);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, size_t, bool) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    void restore() const { DAT_146a8c9c0 = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    unsigned char executionFlags[2];
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        FUN_14270da50(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
}


class BGSLocation;
extern void FUN_1413a9690(PapyrusVM*, unsigned, BGSLocAlias*);
extern BGSLocation* FUN_1413a96e0(PapyrusVM*, unsigned, BGSLocAlias*);
extern void FUN_1413a9700(PapyrusVM*, unsigned, BGSLocAlias*, BGSLocation*);
extern NativeFunctionBase* FUN_1413a9cf0(void*, const char*, const char*, BGSLocation* (*)(PapyrusVM*, unsigned, BGSLocAlias*), PapyrusVM**) throw();
extern NativeFunctionBase* FUN_1413a9e50(void*, const char*, const char*, void (*)(PapyrusVM*, unsigned, BGSLocAlias*, BGSLocation*), PapyrusVM**) throw();

void FUN_1413a97c0(PapyrusVM** machine) {
    typedef BSScript::NativeFunction0<BGSLocAlias, void> Command;
    const char* object = "LocationAlias";
    MemoryContext registration(NativeRegistration);
    (*machine)->methods->bindNativeMethod(*machine, new Command("Clear", object, FUN_1413a9690, DAT_142d99388));
    (*machine)->methods->setCallableFromTasklets(*machine, object, "Clear", true);
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413a9cf0(storage, "GetLocation", object, FUN_1413a96e0, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
        (*machine)->methods->setCallableFromTasklets(*machine, object, "GetLocation", true);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413a9e50(storage, "ForceLocationTo", object, FUN_1413a9700, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
        (*machine)->methods->setCallableFromTasklets(*machine, object, "ForceLocationTo", true);
    }
    registration.restore();
}
}   // namespace f4m_1413a97c0

// @f4 0x1413a99f0
namespace f4m_1413a99f0 {
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct Factory {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct Context {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, RefCounted** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, RefCounted** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, RefCounted** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual Factory* slot_33();
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

TypeDesc* FUN_1426fcb40(TypeDesc* result, RefCounted** object, int flag);
Info* FUN_1426fcc40(TypeDesc* type);
void* FUN_141b41fe0(void* key);
void FUN_1413a9c20(RefCounted** object, void* name, Factory* factory, Context* context);
TypeDesc* FUN_1426fcb80(TypeDesc* result, Info* info, int flag);
void FUN_1426f0960(VariableValue* variable);
void FUN_1426ef120(Variable* variable, RefCounted** object);
int FUN_1426ed210(RefCounted* object);
void FUN_1426ebfa0(RefCounted* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(RefCounted* object)
{
    if (object != 0) {
        if (FUN_1426ed210(object) == 0) {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable FUN_1413a99f0(void* name, Context* context)
{
    Variable result;
    if (name != 0) {
        RefCounted* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (context->slot_09(0x6b, &owner)) {
            source = FUN_1426fcb40(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = FUN_1426fcc40(&type);
        RefCounted* found = 0;
        void* handle = context->slot_33()->slot_07(0x6b, name);
        void* key = FUN_141b41fe0(&info->field_10);
        if (!context->slot_1f(handle, key, 0, &found, false)) {
            if (context->slot_17(&info->field_10, &found)) {
                if (found != 0)
                    FUN_1413a9c20(&found, name, context->slot_33(), context);
            }
        }
        if (found != 0) {
            TypeDesc other;
            TypeDesc newType = *FUN_1426fcb80(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            FUN_1426f0960(&old);
            FUN_1426ef120(&result, &found);
        }
        ReleaseObject(found);
    }
    return result;
}
}   // namespace f4m_1413a99f0

// @f4 0x1413a9c20
namespace f4m_1413a9c20 {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void FUN_1426e3bc0(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative(BSScript::Object** object, const void* native, BSScript::IObjectHandlePolicy* handlePolicy,
                              BSScript::IVirtualMachine* vm)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (vm->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = handlePolicy->GetHandleForObject(0x6b, native);
        if (handlePolicy->HandleIsType(typeId, handle) || handle == handlePolicy->EmptyHandle()) {
            FUN_1426e3bc0(vm->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace f4m_1413a9c20

// @f4 0x1413a9dd0
namespace f4m_1413a9dd0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d99388[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413a9dd0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d99388;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413a9dd0

// @f4 0x1413a9f80
namespace f4m_1413a9f80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413a9f80(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413a9f80

// @f4 0x1413a9fe0
namespace f4m_1413a9fe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413a9fe0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413a9fe0
