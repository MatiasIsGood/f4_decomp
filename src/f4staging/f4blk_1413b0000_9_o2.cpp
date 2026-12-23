// src/f4staging/f4blk_1413b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1413b9020
namespace f4m_1413b9020 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413b9020 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413b9020 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413b9020* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1413b9020* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1413b9020(void* context, Entry1413b9020** item)
{
    EntryManager1413b9020* manager = DAT_1458cd0a0;
    Entry1413b9020* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413b9020

// @f4 0x1413b9080
namespace f4m_1413b9080 {
void FUN_140011500(void* target);

int32_t FUN_1413b9080(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_1413b9080

// @f4 0x1413b90b0
namespace f4m_1413b90b0 {
void FUN_1400115b0(void* target);

int32_t FUN_1413b90b0(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_1413b90b0

// @f4 0x1413b90d0
namespace f4m_1413b90d0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_1413b90d0: notify the optional object, then report success.
int FUN_1413b90d0(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1413b90d0

// @f4 0x1413b9100
namespace f4m_1413b9100 {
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
int FUN_1413b9100(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413b9100

// @f4 0x1413b91f0
namespace f4m_1413b91f0 {
struct Variable;

struct Obj_1413b91f0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188(uint32_t arg, void* data) = 0;
};

union First_1413b91f0 {
    uint64_t packed;                    
    uint32_t tag;                       
    float number;                       
};

struct Block_1413b91f0 {
    First_1413b91f0 first;              
    uint64_t unk08;                     
    uint64_t unk10;                     
};

void* FUN_1413bea10(Obj_1413b91f0* obj, uint32_t arg2, void* arg3, void* arg4);
bool FUN_1413bebb0(void* result, void* arg4, uint32_t zero, uint32_t arg2, Obj_1413b91f0* obj);
int FUN_1404de1a0(void* data);
void FUN_1426f0960(Variable*);

bool FUN_1413b91f0(Obj_1413b91f0* obj, uint32_t arg2, void* arg3, void* arg4)
{
    void* result = FUN_1413bea10(obj, arg2, arg3, arg4);
    if (FUN_1413bebb0(result, arg4, 0, arg2, obj))
        return true;

    Block_1413b91f0 block;
    block.first.packed = 0;
    block.first.tag = 4;
    uint64_t bits = block.first.packed;
    block.first.number = 0.0f;
    block.unk10 = 0;
    block.unk08 = bits;

    if (FUN_1404de1a0(&block.unk08) == 4)
        block.unk10 = block.first.tag;

    obj->unk188(arg2, &block.unk08);
    FUN_1426f0960((Variable*)&block.unk08);
    return true;
}
}   // namespace f4m_1413b91f0

// @f4 0x1413b92a0
namespace f4m_1413b92a0 {
// src: PC_PDB_2019 0x1413b92a0
namespace BSScript {
class TypeInfo {
public:
    enum RawType { kNone = 0, kOther, kInt, kFloat = 4, kString, kBool };
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    RawType GetRawType() const;
};
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
private:
    void Cleanup();
    friend struct VariableAccess;
};
struct VariableAccess { static void cleanup(Variable& v) { v.Cleanup(); } };
} // namespace BSScript
extern "C" void* FUN_1413bea10(void);
extern "C" bool FUN_1413bebb0(void* mover, void const* text, unsigned int one, unsigned int stackID, void* vm);
struct VmTable {
    void* pad[0x188 / 8];
    void (*setVariable)(void* vm, unsigned int stackID, BSScript::Variable* value);
};
struct Frame { BSScript::TypeInfo temp; BSScript::Variable var; };
extern "C" bool FUN_1413b92a0(void* apVM, unsigned int auiStackID, void* a3, BSFixedString const& arg1)
{
    if (FUN_1413bebb0(FUN_1413bea10(), (void const*)&arg1, 1, auiStackID, apVM))
        return true;
    Frame frame;
    frame.temp.raw = 0;
    frame.temp.type = BSScript::TypeInfo::kFloat;
    unsigned __int64 saved = frame.temp.raw;
    *(float*)&frame.temp = 0.0f;
    BSScript::Variable& var = frame.var;
    var.VarType.raw = saved;
    var.uiValue = 0;
    if (var.VarType.GetRawType() == BSScript::TypeInfo::kFloat)
        var.uiValue = *(unsigned int*)&frame.temp;
    VmTable* table = *(VmTable**)apVM;
    table->setVariable(apVM, auiStackID, &var);
    BSScript::VariableAccess::cleanup(var);
    return true;
}
}   // namespace f4m_1413b92a0

// @f4 0x1413b9350
namespace f4m_1413b9350 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class GameVM
{
public:
    void CloseUserLog(const BSFixedString& arLogName);
};
extern GameVM* DAT_1458d3308;   // the script virtual machine of the game

namespace GameScript {

// src: STRING "CloseUserLog" (native function of the script class Debug)
void CloseUserLog(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arLogName)
{
    DAT_1458d3308->CloseUserLog(arLogName);
}

}
}   // namespace f4m_1413b9350

// @f4 0x1413b9650
namespace f4m_1413b9650 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class ProcessLists
{
public:
    void FUN_140f070d0(bool abEnable);   // stores the switch and stops high-process movement when it is off
};
extern ProcessLists* DAT_1458cee98;   // the actor process lists

namespace GameScript {

// src: STRING "EnableAI" (native function of the script class Debug)
void EnableAI(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool abEnable)
{
    DAT_1458cee98->FUN_140f070d0(abEnable);
}

}
}   // namespace f4m_1413b9650

// @f4 0x1413b9670
namespace f4m_1413b9670 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class TES
{
public:
    void FUN_1400fbfe0(bool abDisabled);   // passes the switch to the physics world
};
extern TES* tes;
extern bool DAT_1458d08b0;   // collisions are off

namespace GameScript {

// src: STRING "EnableCollisions" (native function of the script class Debug)
void EnableCollisions(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool abEnable)
{
    DAT_1458d08b0 = !abEnable;
    tes->FUN_1400fbfe0(DAT_1458d08b0);
}

}
}   // namespace f4m_1413b9670

// @f4 0x1413b9750
namespace f4m_1413b9750 {
void FUN_140f5d870(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413b9750(void* p0, void* p1, char* p2)
{
    char* v1 = *reinterpret_cast<char**>(p2);
    FUN_140f5d870(v1);
    return 1;
}
}   // namespace f4m_1413b9750

// @f4 0x1413b9770
namespace f4m_1413b9770 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_140f5d870(unsigned __int64);

unsigned int FUN_1413b9770(void*, Arg1* apArg1)
{
	FUN_140f5d870(apArg1->u0);
	return 1;
}
}   // namespace f4m_1413b9770

// @f4 0x1413b97b0
namespace f4m_1413b97b0 {
struct RefBase_1413b97b0 {
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;
    int pad;
};

struct Target_1413b97b0 {
    char pad[0x20];
    RefBase_1413b97b0 ref;
    char pad2[0x300 - 0x20 - 16];
    void* handler;
};

void FUN_140023740(const uint32_t* id, Target_1413b97b0** out) throw();
void FUN_1413bc030(void* handler, void* arg) throw();

struct Visitor_1413b97b0 {
    void* arg;

    bool FUN_1413b97b0(const uint32_t* id);
};

bool Visitor_1413b97b0::FUN_1413b97b0(const uint32_t* id)
{
    Target_1413b97b0* found = 0;
    FUN_140023740(id, &found);
    Target_1413b97b0* obj = found;
    if (obj) {
        if (obj->handler)
            FUN_1413bc030(obj->handler, arg);
        RefBase_1413b97b0* r = &obj->ref;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0)
            r->Destroy();
    }
    return true;
}
}   // namespace f4m_1413b97b0

// @f4 0x1413b9830
namespace f4m_1413b9830 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class UI
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240;
    bool bMenusEnabled;   // 0x248
};
extern UI* DAT_1458d0898;   // the menu system

namespace GameScript {

// src: STRING "EnableMenus" (native function of the script class Debug)
void EnableMenus(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool abEnable)
{
    DAT_1458d0898->bMenusEnabled = abEnable;
}

}
}   // namespace f4m_1413b9830

// @f4 0x1413b9850
namespace f4m_1413b9850 {
char* FUN_1401bd4b0();
void FUN_141b41d40(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1413b9850(char* arg0)
{
    char* result1 = FUN_1401bd4b0();
    FUN_141b41d40(arg0, result1);
    return arg0;
}
}   // namespace f4m_1413b9850

// @f4 0x1413b9880
namespace f4m_1413b9880 {
char* FUN_1401bd4d0();
void FUN_141b41d40(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1413b9880(char* arg0)
{
    char* result1 = FUN_1401bd4d0();
    FUN_141b41d40(arg0, result1);
    return arg0;
}
}   // namespace f4m_1413b9880

// @f4 0x1413b98b0
namespace f4m_1413b98b0 {
char* FUN_1401bd4c0();
void FUN_141b41d40(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1413b98b0(char* arg0)
{
    char* result1 = FUN_1401bd4c0();
    FUN_141b41d40(arg0, result1);
    return arg0;
}
}   // namespace f4m_1413b98b0

// @f4 0x1413b98e0
namespace f4m_1413b98e0 {
extern void* DAT_1458d0ae8;

void FUN_1412ada10(void*, const char*, void*, int, uint32_t, uint8_t);
void* FUN_141b41fe0(void*);

void FUN_1413b98e0(void*, void*, void*, void* object)
{
    FUN_1412ada10(DAT_1458d0ae8, "DEBUG", FUN_141b41fe0(object), 0, 5, 0);
}
}   // namespace f4m_1413b98e0

// @f4 0x1413b9920
namespace f4m_1413b9920 {
void FUN_140ae1e90(void*, int, bool, bool);
void* FUN_141b41fe0(void*);
uint32_t FUN_141b42170(void*);

void FUN_1413b9920(void*, void*, void*, void* object)
{
    if (FUN_141b42170(object) != 0) {
        FUN_140ae1e90(FUN_141b41fe0(object), 0, true, true);
    }
}
}   // namespace f4m_1413b9920

// @f4 0x1413b9960
namespace f4m_1413b9960 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class GameVM
{
public:
    bool OpenUserLog(const BSFixedString& arLogName);
};
extern GameVM* DAT_1458d3308;   // the script virtual machine of the game

namespace GameScript {

// src: STRING "OpenUserLog" (native function of the script class Debug)
bool OpenUserLog(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arLogName)
{
    return DAT_1458d3308->OpenUserLog(arLogName);
}

}
}   // namespace f4m_1413b9960

// @f4 0x1413b9980
namespace f4m_1413b9980 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class Main
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    unsigned int unk20;
    bool bQuitGame;   // 0x24
};
extern Main* DAT_145aa4278;   // the main program object

namespace GameScript {

// src: STRING "QuitGame" (native function of the script class Debug)
void QuitGame(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*)
{
    DAT_145aa4278->bQuitGame = true;
}

}
}   // namespace f4m_1413b9980

// @f4 0x1413b99a0
namespace f4m_1413b99a0 {
class PlayerCharacter { public: static void SetGodMode(bool); };

void FUN_1413b99a0(void*, void*, void*, bool enabled)
{
    PlayerCharacter::SetGodMode(enabled);
}
}   // namespace f4m_1413b99a0

// @f4 0x1413b9b80
namespace f4m_1413b9b80 {
extern char DAT_142d8dce0;
extern char DAT_142d93650;
extern void* DAT_1458d3308;

void* FUN_141374820(void* object);
void FUN_1413427d0(void* object, uint32_t stackId);
void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void FUN_1413b9b80(void* vm, uint32_t stackId, void* base)
{
    void* gameVM = FUN_141374820(DAT_1458d3308);
    if (gameVM != 0) {
        FUN_1413427d0(gameVM, stackId);
    } else {
        CachedErrorMessageImpl message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142d8dce0;
        message.lambda = &DAT_142d93650;
        FUN_141b41ca0(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 1);

        FUN_141b41e60(&message.cachedMessage);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413b9b80

// @f4 0x1413b9c20
namespace f4m_1413b9c20 {
// GameScript::`anonymous namespace'::st_Debug_StartStackRootProfiling  // src: PDB 1.10.155

struct BSIntrusiveRefCounted  // src: PDB 1.10.155
{
    virtual ~BSIntrusiveRefCounted() {}
    long refCount;
};

struct ObjectTypeInfo : BSIntrusiveRefCounted  // src: PDB 1.10.155
{
    char pad10[0x30];
    unsigned int eLinkedValid;
};

struct SmartTypePtr  // src: PDB 1.10.155
{
    ObjectTypeInfo* pPtr;
};

struct IObjectHandlePolicy;  // src: PDB 1.10.155

struct IObjectHandlePolicyVtbl  // src: PDB 1.10.155
{
    char pad0[0x30];
    unsigned __int64 (__fastcall *EmptyHandle)(IObjectHandlePolicy* self);
};

struct IObjectHandlePolicy  // src: PDB 1.10.155
{
    IObjectHandlePolicyVtbl* vftable;
};

struct IVirtualMachine;  // src: PDB 1.10.155

enum ErrorSeverity : unsigned int  // src: PDB 1.10.155
{
    ERR_WARNING = 1,
    ERR_ERROR = 2,
};

struct ICachedErrorMessage;  // src: PDB 1.10.155

struct IVirtualMachineVtbl  // src: PDB 1.10.155
{
    char pad0[0x40];
    bool (__fastcall *GetScriptObjectType)(IVirtualMachine* self, const BSFixedString* name, SmartTypePtr* out);
    char pad48[0x150];
    IObjectHandlePolicy* (__fastcall *GetObjectHandlePolicy)(IVirtualMachine* self);
    char pad198[0x40];
    void (__fastcall *PostCachedErrorToLogger)(IVirtualMachine* self, const void* msg, unsigned int stackID, ErrorSeverity severity);
};

struct IVirtualMachine  // src: PDB 1.10.155
{
    IVirtualMachineVtbl* vftable;
};

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl: vftable, Message, sCachedValue.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;
    const void* Message;
    BSFixedString sCachedValue;
};

struct Profiler;  // src: PDB 1.10.155

struct StartRootFunctor  // src: PDB 1.10.155
{
    const BSFixedString* arg1;
};

extern unsigned __int64 DAT_1458d3308;
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142d93650[];
extern const unsigned char DAT_142d9ca80[];

extern "C" {
    Profiler* FUN_141374820(unsigned __int64 instance);
    void FUN_141342cf0(Profiler* profiler, const BSFixedString* name, unsigned __int64 handle);
    unsigned __int64 FUN_1426ec110(const void* object);
    void FUN_1413bc3b0(IVirtualMachine* vm, const StartRootFunctor* functor, unsigned int stackID, ErrorSeverity severity);
    void FUN_141b41ca0(BSFixedString* self);
    void FUN_141b41e60(BSFixedString* self);
    void FUN_14270a120(CachedErrorMessage* self);
    void FUN_14270a140(CachedErrorMessage* self);
}

void FUN_1413b9c20(IVirtualMachine* apVM, unsigned int auiStackID, void* formal,
                   const BSFixedString* arg1, const void* arg2)
{
    SmartTypePtr objType;
    StartRootFunctor functor;
    const BSFixedString* messageArg;
    CachedErrorMessage typeError;
    const BSFixedString** typeMessage;
    CachedErrorMessage disabledError;
    const char* disabledText;
    Profiler* profiler;

    profiler = FUN_141374820(DAT_1458d3308);
    if (profiler != nullptr)
    {
        objType.pPtr = nullptr;
        if (apVM->vftable->GetScriptObjectType(apVM, arg1, &objType) && objType.pPtr != nullptr)
        {
            if ((objType.pPtr->eLinkedValid & 3) == 3)
            {
                unsigned __int64 handle;
                if (arg2 != nullptr)
                {
                    handle = FUN_1426ec110(arg2);
                }
                else
                {
                    IObjectHandlePolicy* policy = apVM->vftable->GetObjectHandlePolicy(apVM);
                    handle = policy->vftable->EmptyHandle(policy);
                }
                FUN_141342cf0(profiler, arg1, handle);
            }
            else
            {
                functor.arg1 = arg1;
                FUN_1413bc3b0(apVM, &functor, auiStackID, ERR_ERROR);
            }
        }
        else
        {
            messageArg = arg1;
            FUN_14270a120(&typeError);
            typeError.vftable = DAT_142d9ca80;
            typeMessage = &messageArg;
            typeError.Message = typeMessage;
            FUN_141b41ca0(&typeError.sCachedValue);
            apVM->vftable->PostCachedErrorToLogger(apVM, &typeError, auiStackID, ERR_ERROR);
            FUN_141b41e60(&typeError.sCachedValue);
            FUN_14270a140(&typeError);
        }

        ObjectTypeInfo* pPtr = objType.pPtr;
        if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
        {
            delete pPtr;
        }
    }
    else
    {
        FUN_14270a120(&disabledError);
        disabledError.vftable = DAT_142d8dce0;
        disabledText = DAT_142d93650;
        disabledError.Message = disabledText;
        FUN_141b41ca0(&disabledError.sCachedValue);
        apVM->vftable->PostCachedErrorToLogger(apVM, &disabledError, auiStackID, ERR_WARNING);
        FUN_141b41e60(&disabledError.sCachedValue);
        FUN_14270a140(&disabledError);
    }
}
}   // namespace f4m_1413b9c20

// @f4 0x1413b9df0
namespace f4m_1413b9df0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString_1413b9df0
{
    char buffer[0x400];
    char* text;
    uint32_t length;

    LocalString_1413b9df0() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

extern const char DAT_142d9c028[];

void FUN_140550b00(LocalString_1413b9df0* string, const char* format, ...);
const char* FUN_141b41fe0(void* name);

void FUN_1413b9df0(void** name, BSFixedString* result)
{
    LocalString_1413b9df0 text;
    FUN_140550b00(&text, DAT_142d9c028, FUN_141b41fe0(*name));
    *result = text.c_str();
}
}   // namespace f4m_1413b9df0

// @f4 0x1413b9e70
namespace f4m_1413b9e70 {
extern char DAT_142c4bb83[];
extern char DAT_142d9c060[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
const char* FUN_141b41fe0(void* name);
void FUN_140550b00(Buffer_14274e200* buffer, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Formats the heading (format at 0x14307efd0) for the name into a buffer and copies its text (empty when none) into the message.
void FUN_1413b9e70(void** name, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, DAT_142d9c060, FUN_141b41fe0(*name));
    FUN_141b41e70(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_1413b9e70

// @f4 0x1413b9fa0
namespace f4m_1413b9fa0 {
extern char DAT_142d8dce0;
extern char DAT_142d93650;
extern void* DAT_1458d3308;

void* FUN_141374820(void* object);
void FUN_141342ad0(void* object, uint32_t stackId);
void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void FUN_1413b9fa0(void* vm, uint32_t stackId, void* base)
{
    void* gameVM = FUN_141374820(DAT_1458d3308);
    if (gameVM != 0) {
        FUN_141342ad0(gameVM, stackId);
    } else {
        CachedErrorMessageImpl message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142d8dce0;
        message.lambda = &DAT_142d93650;
        FUN_141b41ca0(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 1);

        FUN_141b41e60(&message.cachedMessage);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413b9fa0
