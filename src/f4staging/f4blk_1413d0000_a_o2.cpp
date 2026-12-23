// src/f4staging/f4blk_1413d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// @f4 0x1413da2e0
namespace f4m_1413da2e0 {
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142da1148[];  // "Cannot unregister for distance events for a None target"
extern const char DAT_142da1180[];  // "Cannot unregister for distance events from a None source"
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1459da220;

struct BSScriptObject;
struct DistanceEventHandler;
struct CachedErrorMessage;

// Virtual machine interface; only the cached-error report at slot 0x1E0 is used.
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
    virtual void b51() = 0;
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

// A cached error message: its vtable, the plain-text message and a fixed string used to format it.
struct CachedErrorMessage
{
    void *vftable;
    const char *text;
    __int64 fixedString;
};

// Intrusive smart pointer to a script object.
struct SmartObjectPtr
{
    BSScriptObject *pPtr;
};

unsigned __int64 FUN_1426ec110(BSScriptObject *);
void FUN_1426ed160(BSScriptObject *);
int FUN_1426ed210(BSScriptObject *);
void FUN_1426ebfa0(BSScriptObject *);
void FUN_14147ab90(DistanceEventHandler *, SmartObjectPtr *, unsigned __int64, unsigned __int64);
void FUN_1413de080(IVirtualMachine *, const char *, unsigned int, int);
void FUN_141b0f2e0(void *, BSScriptObject *, int);
void FUN_141b0f450(void *, void *);
void FUN_141b41ca0(void *);
void FUN_141b41e60(void *);
void FUN_14270a120(void *);
void FUN_14270a140(void *);

namespace GameScript
{
namespace
{
// src: PDB 1.10.155
void mem_ScriptObject_UnregisterForDistanceEvents(IVirtualMachine *apVM, unsigned int auiStackID,
                                                  BSScriptObject *apSelf, BSScriptObject *arg1,
                                                  BSScriptObject *arg2)
{
    BSScriptObject *pPtr;
    DistanceEventHandler *instance;
    CachedErrorMessage errorMessage;
    SmartObjectPtr apObject;
    int stackID = auiStackID;

    if (arg1 != nullptr)
    {
        if (arg2 != nullptr)
        {
            apObject.pPtr = apSelf;
            if (apSelf)
                FUN_1426ed160(apSelf);
            instance = (DistanceEventHandler *)DAT_1459da220;
            // The distance-event handler takes the source handle before the target handle.
            FUN_14147ab90(instance, &apObject, FUN_1426ec110(arg1), FUN_1426ec110(arg2));
            pPtr = apObject.pPtr;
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
            FUN_1413de080(apVM, DAT_142da1148, stackID, 2);
        }
    }
    else
    {
        FUN_14270a120(&errorMessage);
        errorMessage.vftable = (void *)&DAT_142d8dce0;
        errorMessage.text = DAT_142da1180;
        FUN_141b41ca0(&errorMessage.fixedString);
        apVM->PostCachedErrorToLogger(&errorMessage, stackID, 2);
        FUN_141b41e60(&errorMessage.fixedString);
        FUN_14270a140(&errorMessage);
    }
}
}  // namespace
}  // namespace GameScript
}   // namespace f4m_1413da2e0

// @f4 0x1413da660
namespace f4m_1413da660 {
struct ListenerRegistry;

struct Listener {
    uint64_t unk00;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern ListenerRegistry* DAT_145adcf00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void FUN_1426ed160(Listener* listener) throw();
int32_t FUN_1426ed210(Listener* listener) throw();
void FUN_1426ebfa0(Listener* listener) throw();
void RemoveRegisteredListener(ListenerRegistry* registry, void** listener) throw();

void FUN_1413da660(void* unused1, void* unused2, Listener* listener)
{
    Listener* slot = listener;
    if (slot)
        FUN_1426ed160(slot);
    RemoveRegisteredListener(DAT_145adcf00, (void**)&slot);
    Listener* held = slot;
    if (held) {
        if (FUN_1426ed210(held) == 0) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(held, false);
        }
    }
}
}   // namespace f4m_1413da660

// @f4 0x1413da6f0
namespace f4m_1413da6f0 {
extern "C" {
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142da11f8[];  // "Cannot unregister for a LOS event for a None target"
extern const char DAT_142da1230[];  // "Cannot unregister for a LOS event from a None actor"
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1459da228;
}

struct BSScriptObject;
struct LOSEventHandler;
struct CachedErrorMessage;

// Virtual machine interface; the object-handle policy and cached-error report are used.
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
    virtual void *GetObjectHandlePolicy() = 0;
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

// The object-handle policy builds handles from a reference's form type.
struct IObjectHandlePolicy
{
    virtual void h0() = 0;
    virtual void h1() = 0;
    virtual void h2() = 0;
    virtual void h3() = 0;
    virtual void h4() = 0;
    virtual void h5() = 0;
    virtual void h6() = 0;
    virtual unsigned __int64 GetHandleForObject(unsigned char auiFormType, BSScriptObject *apObject) = 0;
};

// A cached error message: its vtable, the plain-text message and a fixed string used to format it.
struct CachedErrorMessage
{
    void *vftable;
    const char *text;
    __int64 fixedString;
};

// Intrusive smart pointer to a script object.
struct SmartObjectPtr
{
    BSScriptObject *pPtr;
};

extern "C" {
void FUN_1426ed160(BSScriptObject *);
int FUN_1426ed210(BSScriptObject *);
void FUN_1426ebfa0(BSScriptObject *);
void FUN_1413309d0(LOSEventHandler *, SmartObjectPtr *, unsigned __int64, unsigned __int64);
void FUN_1413bc170(IVirtualMachine *, const char *, unsigned int, int);
void FUN_141b0f2e0(void *, BSScriptObject *, int);
void FUN_141b0f450(void *, void *);
void FUN_141b41ca0(void *);
void FUN_141b41e60(void *);
void FUN_14270a120(void *);
void FUN_14270a140(void *);
}

namespace GameScript
{
namespace
{
// src: PDB 1.10.155
void mem_ScriptObject_UnregisterForLOS(IVirtualMachine *apVM, unsigned int auiStackID,
                                       BSScriptObject *apSelf, TESObjectREFR *arg1,
                                       TESObjectREFR *arg2)
{
    SmartObjectPtr apObject;
    int sourceForm;
    int targetForm;
    unsigned int stackID = auiStackID;
    LOSEventHandler *instance;
    unsigned __int64 handle2;
    __int64 handle1;
    IObjectHandlePolicy *policy;
    BSScriptObject *pPtr;
    CachedErrorMessage errorMessage;

    if (arg1 != nullptr)
    {
        if (arg2 != nullptr)
        {
            policy = (IObjectHandlePolicy *)apVM->GetObjectHandlePolicy();
            sourceForm = arg1->cFormType;
            handle1 = policy->GetHandleForObject(sourceForm, (BSScriptObject *)arg1);
            targetForm = arg2->cFormType;
            handle2 = policy->GetHandleForObject(targetForm, (BSScriptObject *)arg2);
            apObject.pPtr = apSelf;
            if (apSelf)
                FUN_1426ed160(apSelf);
            instance = (LOSEventHandler *)DAT_1459da228;
            FUN_1413309d0(instance, &apObject, handle1, handle2);
            pPtr = apObject.pPtr;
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
            FUN_1413bc170(apVM, DAT_142da11f8, stackID, 2);
        }
    }
    else
    {
        FUN_14270a120(&errorMessage);
        errorMessage.vftable = (void *)&DAT_142d8dce0;
        errorMessage.text = DAT_142da1230;
        FUN_141b41ca0(&errorMessage.fixedString);
        apVM->PostCachedErrorToLogger(&errorMessage, stackID, 2);
        FUN_141b41e60(&errorMessage.fixedString);
        FUN_14270a140(&errorMessage);
    }
}
}  // namespace
}  // namespace GameScript
}   // namespace f4m_1413da6f0

// @f4 0x1413daf50
namespace f4m_1413daf50 {
struct ScriptReceiver;
struct ScriptContext;
struct ScriptObject;
struct ScriptEvent;
struct ScriptVM;
struct MemoryManager;

extern ScriptVM* DAT_145add3c8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1426ed160(ScriptObject* object);
uint32_t FUN_1426ed210(ScriptObject* object);
void FUN_1426ebfa0(ScriptObject* object);
void FUN_141474d50(ScriptVM* vm, ScriptObject* const& object, const ScriptEvent* event);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct ScriptObjectReference
{
    ScriptObject* object;

    explicit ScriptObjectReference(ScriptObject* source) : object(source)
    {
        if (source)
            FUN_1426ed160(source);
    }

    void Release()
    {
        ScriptObject* current = object;
        if (current && FUN_1426ed210(current) == 0)
        {
            FUN_1426ebfa0(current);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, current, false);
        }
    }
};

void FUN_1413daf50(ScriptReceiver*, ScriptContext*, ScriptObject* object, const ScriptEvent* event)
{
    ScriptObjectReference reference(object);
    FUN_141474d50(DAT_145add3c8, reference.object, event);
    reference.Release();
}
}   // namespace f4m_1413daf50

// @f4 0x1413dafe0
namespace f4m_1413dafe0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

struct ScriptObject
{
    void FUN_1426ed160();
    uint32_t FUN_1426ed210();
    void FUN_1426ebfa0();
};

// Counted reference to a script object.
struct ScriptObjectPtr
{
    ScriptObject* object;

    ScriptObjectPtr(ScriptObject* target) : object(target)
    {
        if (object)
            object->FUN_1426ed160();
    }
    void Release()
    {
        ScriptObject* current = object;
        if (current && current->FUN_1426ed210() == 0) {
            current->FUN_1426ebfa0();
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, current, false);
        }
    }
};

struct ScriptEventManager
{
    void FUN_141337420(const ScriptObjectPtr& object, void* argument);
};

extern ScriptEventManager* DAT_145adcf00;

// Hands the script object and argument on to the manager.
void FUN_1413dafe0(void* owner, uint32_t stackId, ScriptObject* object, void* argument)
{
    ScriptObjectPtr ptr(object);
    DAT_145adcf00->FUN_141337420(ptr, argument);
    ptr.Release();
}
}   // namespace f4m_1413dafe0
