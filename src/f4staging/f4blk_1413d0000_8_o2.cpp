// src/f4staging/f4blk_1413d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413d8440
namespace f4m_1413d8440 {
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142da0cc8[];
extern const char DAT_142da0cf8[];
extern const char DAT_142da0d28[];
extern const char DAT_142da0d60[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_145adcbb0;
extern unsigned __int64 DAT_14671e578;

// Vtable layout of the script object handle policy: EmptyHandle is slot 6.
struct IObjectHandlePolicy
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual unsigned __int64 EmptyHandle() = 0;
};

struct CachedErrorMessage
{
    void *vftable;
    const char *text;
};

struct ErrorLocals
{
    CachedErrorMessage msg;
    __int64 fixedString;
};

struct IVirtualMachine
{
    virtual void a0() = 0;
    virtual void a1() = 0;
    virtual void a2() = 0;
    virtual void a3() = 0;
    virtual void a4() = 0;
    virtual void a5() = 0;
    virtual void a6() = 0;
    virtual void a7() = 0;
    virtual void a8() = 0;
    virtual void a9() = 0;
    virtual void a10() = 0;
    virtual void a11() = 0;
    virtual void a12() = 0;
    virtual void a13() = 0;
    virtual void a14() = 0;
    virtual void a15() = 0;
    virtual void a16() = 0;
    virtual void a17() = 0;
    virtual void a18() = 0;
    virtual void a19() = 0;
    virtual void a20() = 0;
    virtual void a21() = 0;
    virtual void a22() = 0;
    virtual void a23() = 0;
    virtual void a24() = 0;
    virtual void a25() = 0;
    virtual void a26() = 0;
    virtual void a27() = 0;
    virtual void a28() = 0;
    virtual void a29() = 0;
    virtual void a30() = 0;
    virtual void a31() = 0;
    virtual void a32() = 0;
    virtual void a33() = 0;
    virtual void a34() = 0;
    virtual void a35() = 0;
    virtual void a36() = 0;
    virtual void a37() = 0;
    virtual void a38() = 0;
    virtual void a39() = 0;
    virtual void a40() = 0;
    virtual void a41() = 0;
    virtual void a42() = 0;
    virtual void a43() = 0;
    virtual void a44() = 0;
    virtual void a45() = 0;
    virtual void a46() = 0;
    virtual void a47() = 0;
    virtual void a48() = 0;
    virtual void a49() = 0;
    virtual void a50() = 0;
    virtual IObjectHandlePolicy *GetObjectHandlePolicy() = 0;
    virtual void b52() = 0;
    virtual void b53() = 0;
    virtual void b54() = 0;
    virtual void b55() = 0;
    virtual void b56() = 0;
    virtual void b57() = 0;
    virtual void b58() = 0;
    virtual void b59() = 0;
    virtual void PostCachedErrorToLogger(CachedErrorMessage *msg, unsigned int auiStackID, int severity) = 0;
};

struct SmartObjectPtr
{
    void *pPtr;
};

struct BSScriptObject;
struct TESForm;
struct CombatEventHandler;

unsigned __int64 FUN_1426ec110(BSScriptObject *);
void FUN_1426ed160(BSScriptObject *);
int FUN_1426ed210(BSScriptObject *);
void FUN_1426ebfa0(BSScriptObject *);
void FUN_1412eb070(CombatEventHandler *, SmartObjectPtr *, unsigned __int64, unsigned __int64, TESForm *, bool);
bool FUN_1412eb2f0(CombatEventHandler *, unsigned __int64);
bool FUN_1412eb380(CombatEventHandler *, unsigned __int64);
bool FUN_1412eb480(CombatEventHandler *, TESForm *);
void FUN_141359110(TESForm *, const char *, IVirtualMachine *, unsigned int, int);
void FUN_1413593e0(unsigned __int64, const char *, IVirtualMachine *, unsigned int, int);
void FUN_141b0f2e0(void *, BSScriptObject *, int);
void FUN_141b0f450(void *, void *);
void FUN_141b41ca0(void *);
void FUN_141b41e60(void *);
void FUN_14270a120(void *);
void FUN_14270a140(void *);

// FUN_1413d8440  // src: PDB 1.10.155 GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForMagicEffectApplyEvent
void FUN_1413d8440(IVirtualMachine *apVM, unsigned int auiStackID, BSScriptObject *apSelf,
                   BSScriptObject *arg1, BSScriptObject *arg2, TESForm *arg3, bool arg4)
{
    BSScriptObject *pPtr;
    unsigned __int64 casterHandle;
    IObjectHandlePolicy *vmPolicy;
    ErrorLocals errorLocals;
    unsigned __int64 emptyHandle;
    SmartObjectPtr apObject;
    int stackID = auiStackID;
    CombatEventHandler *instance;
    unsigned __int64 targetHandle;

    emptyHandle = ((IObjectHandlePolicy *)DAT_14671e578)->EmptyHandle();
    if (FUN_1426ec110(apSelf) != emptyHandle)
    {
        vmPolicy = apVM->GetObjectHandlePolicy();
        unsigned __int64 baseHandle = vmPolicy->EmptyHandle();
        targetHandle = arg1 ? FUN_1426ec110(arg1) : baseHandle;
        casterHandle = baseHandle;
        if (arg2)
            casterHandle = FUN_1426ec110(arg2);

        instance = (CombatEventHandler *)DAT_145adcbb0;
        if (FUN_1412eb2f0(instance, targetHandle))
        {
            if (FUN_1412eb380(instance, casterHandle))
            {
                if (FUN_1412eb480(instance, arg3))
                {
                    apObject.pPtr = apSelf;
                    if (apSelf)
                        FUN_1426ed160(apSelf);
                    FUN_1412eb070(instance, &apObject, targetHandle, casterHandle, arg3, arg4);
                    pPtr = (BSScriptObject *)apObject.pPtr;
                    if (pPtr && FUN_1426ed210(pPtr) == 0)
                    {
                        FUN_1426ebfa0(pPtr);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, pPtr, 0);
                    }
                }
                else
                {
                    FUN_141359110(arg3, DAT_142da0cc8, apVM, stackID, 2);
                }
            }
            else
            {
                FUN_1413593e0(casterHandle, DAT_142da0cf8, apVM, stackID, 2);
            }
        }
        else
        {
            FUN_1413593e0(targetHandle, DAT_142da0d28, apVM, stackID, 2);
        }
    }
    else
    {
        FUN_14270a120(&errorLocals.msg);
        errorLocals.msg.vftable = (void *)&DAT_142d8dce0;
        errorLocals.msg.text = DAT_142da0d60;
        FUN_141b41ca0(&errorLocals.fixedString);
        apVM->PostCachedErrorToLogger(&errorLocals.msg, stackID, 2);
        FUN_141b41e60(&errorLocals.fixedString);
        FUN_14270a140(&errorLocals.msg);
    }
}
}   // namespace f4m_1413d8440

// @f4 0x1413d8bb0
namespace f4m_1413d8bb0 {
struct Object
{
    virtual void* vf0();
    virtual void* vf1();
    virtual void* vf2();
    virtual void* vf3();
    virtual void* vf4();
    virtual void* vf5();
    virtual void* vf6();
    virtual void* vf7();
    virtual void* vf8();
    virtual void* vf9();
    virtual void* vf10();
    virtual void* vf11();
    virtual void* vf12();
    virtual void* vf13();
    virtual void* vf14();
    virtual void* vf15();
    virtual void* vf16();
    virtual void* vf17();
    virtual void* vf18();
    virtual void* vf19();
    virtual void* vf20();
    virtual void* vf21();
    virtual void* vf22();
    virtual void* vf23();
    virtual void* vf24();
    virtual void* vf25();
    virtual void* vf26();
    virtual void* vf27();
    virtual void* vf28();
    virtual void* vf29();
    virtual void* vf30();
    virtual void* vf31();
    virtual void* vf32();
    virtual void* vf33();
    virtual void* vf34();
    virtual void* vf35();
    virtual void* vf36();
    virtual void* vf37();
    virtual void* vf38();
    virtual void* vf39();
    virtual void* vf40();
    virtual void* vf41();
    virtual void* vf42();
    virtual void* vf43();
    virtual void* vf44();
    virtual void* vf45();
    virtual void* vf46();
    virtual void* vf47();
    virtual void* vf48();
    virtual void* vf49();
    virtual void* vf50();
    virtual void* vf51();
    virtual void* vf52();
    virtual void* vf53();
    virtual void* vf54();
    virtual void* vf55();
    virtual void* vf56();
    virtual void* vf57();
    virtual void* vf58();
    virtual void* vf59();
    virtual void* vf60(void*, uint32_t, uint32_t);
    virtual void* vf61();
    virtual void* vf62();
    virtual void* vf63();
    virtual void* vf64();
    virtual void* vf65();
    virtual void* vf66();
    virtual void* vf67();
    virtual void* vf68();
    virtual void* vf69();
    virtual void* vf70();
    virtual void* vf71();
    virtual void* vf72();
    virtual void* vf73();
    virtual void* vf74();
    virtual void* vf75();
    virtual void* vf76();
    virtual void* vf77();
    virtual void* vf78();
    virtual void* vf79();
    virtual void* vf80();
    virtual void* vf81();
    virtual void* vf82();
    virtual void* vf83();
    virtual void* vf84();
    virtual void* vf85();
    virtual void* vf86();
    virtual void* vf87();
    virtual void* vf88();
    virtual void* vf89();
    virtual void* vf90();
    virtual void* vf91();
    virtual void* vf92();
    virtual void* vf93();
    virtual void* vf94();
    virtual void* vf95();
    virtual void* vf96();
    virtual void* vf97();
    virtual void* vf98();
    virtual void* vf99();
    virtual void* vf100();
    virtual void* vf101();
    virtual void* vf102();
    virtual void* vf103();
    virtual void* vf104();
    virtual void* vf105();
    virtual void* vf106();
    virtual void* vf107();
    virtual void* vf108();
    virtual void* vf109();
    virtual void* vf110();
    virtual void* vf111();
    virtual void* vf112();
    virtual void* vf113();
    virtual void* vf114();
    virtual void* vf115();
    virtual void* vf116();
    virtual void* vf117();
    virtual void* vf118();
    virtual void* vf119();
    virtual void* vf120();
};

struct CachedErrorMessage
{
    void* vtable;
    const char* message;
    void* fixedString;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142d8dce0[];
extern void* DAT_145adcbb0;
extern void* DAT_14671e578;
void FUN_1412eb4b0(void*, void**, void*);
bool FUN_1412eb710(void*, uint64_t);
void FUN_1413593e0(uint64_t, const char*, Object*, uint32_t, uint32_t);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
void FUN_1426ebfa0(void*);
uint64_t FUN_1426ec110(Object*);
void FUN_1426ed160(Object*);
uint32_t FUN_1426ed210(Object*);
void FUN_14270a120(void*) throw();
void FUN_14270a140(void*);

static inline void FreeObject(Object* object)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, object, 0);
}

void FUN_1413d8bb0(Object* apVM, uint32_t auiStackID, Object* apSelf, Object* arg1)
{
    Object* vm = (Object*)DAT_14671e578;
    uint64_t handle = (uint64_t)vm->vf6();
    uint64_t selfHandle = FUN_1426ec110(apSelf);
    if (selfHandle != handle)
    {
        Object* target = (Object*)apVM->vf51();
        handle = (uint64_t)target->vf6();
        if (arg1 != 0)
        {
            handle = FUN_1426ec110(arg1);
        }
        void* logger = DAT_145adcbb0;
        if (FUN_1412eb710(logger, handle) != false)
        {
            Object* updateTarget = apSelf;
            if (apSelf != 0)
            {
                FUN_1426ed160(apSelf);
            }
            FUN_1412eb4b0(logger, (void**)&updateTarget, (void*)handle);
            Object* old = updateTarget;
            if (old != 0)
            {
                if (FUN_1426ed210(old) == 0)
                {
                    FUN_1426ebfa0(old);
                    FreeObject(old);
                }
            }
        }
        else
        {
            FUN_1413593e0(handle, "is not a valid radiation damage target", apVM, auiStackID, 2);
        }
    }
    else
    {
        CachedErrorMessage message;
        FUN_14270a120(&message);
        message.vtable = DAT_142d8dce0;
        message.message = "Cannot register unbound script to receive radiation damage events";
        FUN_141b41ca0(&message.fixedString);
        apVM->vf60(&message, auiStackID, 2);
        FUN_141b41e60(&message.fixedString);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413d8bb0
