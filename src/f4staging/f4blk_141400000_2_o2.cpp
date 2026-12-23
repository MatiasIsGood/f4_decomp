// src/f4staging/f4blk_141400000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x1414021f0
namespace f4m_1414021f0 {
struct Object;

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member14_Object k14;
};

unsigned char FUN_14135b960(unsigned __int64, void*);

unsigned char FUN_1414021f0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = FUN_14135b960(auiArg1, &apThis->k10);
	if ((unsigned char)r0)
	{
	unsigned char r1 = FUN_14135b960(auiArg1, &apThis->k14);
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1414021f0

// @f4 0x141402240
namespace f4m_141402240 {
// src: PDB 1.10.155
class BSStorage;

// A reference-counted scripting object; the first word is its vtable.
// src: CommonLibF4
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();  // 00

    long refCount;  // 08
};

// BSTSmartPointer<IVirtualMachine>: one owning pointer.
// src: CommonLibF4
struct SmartVMPointer
{
    IVirtualMachine* pPtr;  // 00
};

// The scripting virtual machine singleton; impl sits after the client interfaces.
// src: CommonLibF4
struct GameVM
{
    char pad0[0xb0];
    SmartVMPointer impl;  // B0
};

// A delayed script functor that resets a reference and its target.
// src: PDB 1.10.155
struct ResetFunctor
{
    void* vtable;                  // 00
    long refCount;                 // 08
    unsigned int stackID;          // 0C
    unsigned int hkObjectToReset;  // 10
    unsigned int hkTargetObject;   // 14
    SmartVMPointer pVM;            // 18
};

extern "C" GameVM* DAT_1458d3308;  // GameVM::pinstanceS, src: PDB 1.10.155

// Reads one object reference handle from the save data.
extern "C" bool FUN_14135ba10(const BSStorage* apStorage, unsigned int* apHandle, bool* apDataValid);

bool FUN_141402240(ResetFunctor* this_, const BSStorage* apStorage, unsigned int aScriptSaveVersion, bool* apDataValid)
{
    bool valid = FUN_14135ba10(apStorage, &this_->hkObjectToReset, apDataValid) &&
                 FUN_14135ba10(apStorage, &this_->hkTargetObject, apDataValid);

    GameVM* gameVM = DAT_1458d3308;
    IVirtualMachine* pOldVM = this_->pVM.pPtr;
    IVirtualMachine* pNewVM = gameVM->impl.pPtr;
    if (pNewVM != pOldVM)
    {
        if (pNewVM != nullptr)
            _InterlockedIncrement(&pNewVM->refCount);
        this_->pVM.pPtr = pNewVM;
        if (pOldVM != nullptr && _InterlockedDecrement(&pOldVM->refCount) == 0)
            delete pOldVM;
    }

    return valid;
}
}   // namespace f4m_141402240

// @f4 0x1414023e0
namespace f4m_1414023e0 {
struct ByteSink {
    void* field_00;
    void* field_08;
    uint8_t* cursor;
};

// Stand-in for the request object passed to the functor. Slot 5 of its vtable is virtual.
class RagdollRequest {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int mode, bool* flag);

    void* field_08;
    ByteSink* sink;
    bool field_18;
};

// src: RTTI (GameScript::anonymous namespace ForceAddRemoveRagdollFunctor)
class ForceAddRemoveRagdollFunctor {
public:
    bool FUN_1414023e0(RagdollRequest* request);

    void* vtable;
    void* field_08;
    void* field_10;
    uint64_t field_18;
    bool field_20;
};

extern "C++" int FUN_140466520(RagdollRequest* request, int mode);
bool FUN_14135b960(RagdollRequest* request, void* reference);

bool ForceAddRemoveRagdollFunctor::FUN_1414023e0(RagdollRequest* request)
{
    if (FUN_14135b960(request, &field_10)) {
        bool flag = field_20 != 0;
        if (request->field_18 != 0 && request->sink != nullptr) {
            if (FUN_140466520(request, 1) == 0) {
                ByteSink* sink = request->sink;
                *sink->cursor = flag;
                sink->cursor++;
                return true;
            }
            return false;
        }
        if (request->VirtualSlot5(1, &flag) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1414023e0

// @f4 0x141402480
namespace f4m_141402480 {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Pad08();
    virtual void Pad10();
    virtual void Pad18();
    virtual uint32_t Read(uint32_t auiSize, void* apData) const;
};

struct Handle {
    uint32_t uiHandle;
};

bool FUN_14135ba10(const BSStorage& arStorage, Handle& arHandle, bool& arDataValid);

class RefCounted {
public:
    virtual void Destroy(uint32_t auiFlags);
    volatile long uiRefCount;
};

struct GlobalHolder {
    uint64_t uiPad00[22];
    RefCounted* pObject;
};

extern GlobalHolder* DAT_1458d3308;

struct RefCountedPtr {
    RefCounted* pObject;

    void operator=(RefCounted* apNew) {
        RefCounted* pOld = pObject;
        if (apNew != pOld) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObject = apNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0) {
                pOld->Destroy(1);
            }
        }
    }
};

class WaitFor3DFunctor {
public:
    virtual bool LoadImpl(const BSStorage& aStorage, uint32_t auiVersion, bool& arDataValid);
    uint64_t uiPad08;
    Handle kHandle;
    uint32_t uiPad14;
    RefCountedPtr kObject;
    bool bFlag;
};

// src: PC_PDB_2019 0x141402480
bool WaitFor3DFunctor::LoadImpl(const BSStorage& aStorage, uint32_t, bool& arDataValid)
{
    uint8_t ucFlag = 0;
    bool bResult;
    if (FUN_14135ba10(aStorage, kHandle, arDataValid)) {
        uint8_t ucTemp;
        if (aStorage.Read(1, &ucTemp) == 0) {
            ucFlag = ucTemp;
            bResult = true;
        } else {
            bResult = false;
        }
    } else {
        bResult = false;
    }

    bFlag = (ucFlag != 0);
    kObject = DAT_1458d3308->pObject;
    return bResult;
}
}   // namespace f4m_141402480

// @f4 0x141402620
namespace f4m_141402620 {
struct ByteSink {
    void* field_00;
    void* field_08;
    uint8_t* cursor;
};

// Stand-in for the request object passed to the functor. Slot 5 of its vtable is virtual.
class RagdollRequest {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int mode, bool* flag);

    void* field_08;
    ByteSink* sink;
    bool field_18;
};

// src: RTTI (GameScript::anonymous namespace ForceAddRemoveRagdollFunctor)
class ForceAddRemoveRagdollFunctor {
public:
    bool FUN_141402620(RagdollRequest* request);

    void* vtable;
    void* field_08;
    void* field_10;
    uint64_t field_18;
    bool field_20;
};

extern "C++" int FUN_140466520(RagdollRequest* request, int mode);
bool FUN_14135b960(RagdollRequest* request, void* reference);

bool ForceAddRemoveRagdollFunctor::FUN_141402620(RagdollRequest* request)
{
    if (FUN_14135b960(request, &field_10)) {
        bool flag = field_20 != 0;
        if (request->field_18 != 0 && request->sink != nullptr) {
            if (FUN_140466520(request, 1) == 0) {
                ByteSink* sink = request->sink;
                *sink->cursor = flag;
                sink->cursor++;
                return true;
            }
            return false;
        }
        if (request->VirtualSlot5(1, &flag) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141402620

// @f4 0x1414026c0
namespace f4m_1414026c0 {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Ptr {
    RefObj* p;
    void Set(RefObj* n) {
        RefObj* old = p;
        if (n != old) {
            if (n) _InterlockedIncrement(&n->refs);
            p = n;
            if (old && _InterlockedDecrement(&old->refs) == 0) old->Delete(1);
        }
    }
};
struct Holder { char pad[0xb0]; RefObj* current; };
extern Holder* DAT_1458d3308;
struct VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual int GetResult(int index, bool* out);
    bool FUN_14135ba10(void* stack, void* arg);
};
struct WaitForResourceRecalcFunctor {
    void* vt; char pad[8]; char stack[8]; Ptr ref; bool result;
    bool FUN_1414026c0(VM* vm, void* unused, void* arg);
};
bool WaitForResourceRecalcFunctor::FUN_1414026c0(VM* vm, void* unused, void* arg) {
    unsigned char value = 0;
    bool ok;
    bool out;
    if (vm->FUN_14135ba10(stack, arg) && vm->GetResult(1, &out) == 0) {
        value = out;
        ok = true;
    } else {
        ok = false;
    }
    result = value != 0;
    ref.Set(DAT_1458d3308->current);
    return ok;
}
}   // namespace f4m_1414026c0

// @f4 0x1414028b0
namespace f4m_1414028b0 {
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void FUN_14135b960(unsigned __int64, void*);
void FUN_1414028b0(Obj* self, unsigned __int64 a) { FUN_14135b960(a, self->m_arr); }
}   // namespace f4m_1414028b0

// @f4 0x1414028d0
namespace f4m_1414028d0 {
// src: Bethesda engine (BSScript::IVirtualMachine: virtual dtor, intrusive count at +8)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

    volatile long refCount;  // 08
};

// src: Bethesda engine (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
struct VirtualMachinePtr
{
    VirtualMachinePtr& operator=(IVirtualMachine* object)
    {
        IVirtualMachine* old = ptr;
        if (object != old)
        {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    IVirtualMachine* ptr;
};

// src: RTTI (GameScript::Internal::VirtualMachine, the game's script VM; its IVirtualMachine pointer at +0xB0)
class GameVM
{
public:
    IVirtualMachine* GetVM() const { return *(IVirtualMachine* const*)((const char*)this + 0xB0); }
};

extern GameVM* DAT_1458d3308;  // the game VM singleton

class BSStorage;

bool FUN_14135ba10(const BSStorage* storage, void* handle, void* loadInfo);  // reads a form ID and resolves a reference handle

namespace GameScript
{
    // src: RTTI. GameScript::`anonymous namespace'::ClearDestructionFunctor (a DelayFunctor)
    class ClearDestructionFunctor
    {
    public:
        virtual ~ClearDestructionFunctor();

        bool LoadImpl(const BSStorage* storage, uint32_t version, void* loadInfo);

        volatile long     refCount;      // 08
        uint32_t          stackID;       // 0C
        uint32_t          targetHandle;  // 10
        VirtualMachinePtr vm;            // 18
    };

    // src: RTTI, virtual slot 6; reasoned name (DelayFunctor load: restores the target, then re-attaches the VM)
    bool ClearDestructionFunctor::LoadImpl(const BSStorage* storage, uint32_t version, void* loadInfo)
    {
        bool result = FUN_14135ba10(storage, &targetHandle, loadInfo);
        vm = DAT_1458d3308->GetVM();
        return result;
    }
}
}   // namespace f4m_1414028d0

// @f4 0x141402a10
namespace f4m_141402a10 {
class ExtraDataList;
class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* m_pObject;
};

namespace BSScript {
struct ErrorLogger { enum Severity { kError = 2 }; };
class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(T const& message, unsigned int stackID,
                           ErrorLogger::Severity severity) const;
};
}

struct IAnimationGraphManagerHolder {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& out);
};

class TESObjectREFR {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void Notify(unsigned int flags);
    char pad[0xf8];
    ExtraDataList* pExtraDataList;
};

class ExtraDataList {
public:
    void AddScriptedAnimDependentRefr(TESObjectREFR& ref);
};

class BSAnimationGraphManager {
public:
    bool AddDependentManager(BSTSmartPointer<BSAnimationGraphManager> const& manager,
                             bool flag);
};

namespace GameScript {
void LogFormError(TESForm const* form, char const* message,
                  BSScript::IVirtualMachine* vm, unsigned int stackID,
                  BSScript::ErrorLogger::Severity severity);
}

struct RefBase {
    void** vtbl;
    volatile long refCount;
};

extern "C" const char DAT_142da7d68[];

// src: PC_PDB_2019 0x141402a10
bool FUN_141402a10(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                   TESObjectREFR* apSelf, TESObjectREFR* arg1)
{
    BSTSmartPointer<BSAnimationGraphManager> spselfManager;
    BSTSmartPointer<BSAnimationGraphManager> spdependentManager;
    spselfManager.m_pObject = 0;
    spdependentManager.m_pObject = 0;
    bool result = false;

    if (((IAnimationGraphManagerHolder*)((char*)apSelf + 0x48))
            ->GetAnimationGraphManager(spselfManager)) {
        if (arg1) {
            if (((IAnimationGraphManagerHolder*)((char*)arg1 + 0x48))
                    ->GetAnimationGraphManager(spdependentManager)) {
                result = spselfManager.m_pObject->AddDependentManager(
                    spdependentManager, false);
                apSelf->pExtraDataList->AddScriptedAnimDependentRefr(*arg1);
                apSelf->Notify(0x80000000);
            } else {
                GameScript::LogFormError(
                    (TESForm const*)arg1,
                    "Cannot make unanimated object dependent.", apVM,
                    auiStackID, BSScript::ErrorLogger::kError);
            }
        } else {
            apVM->PostErrorToLogger("Cannot make none object dependent.",
                                    auiStackID, BSScript::ErrorLogger::kError);
        }
    } else {
        GameScript::LogFormError((TESForm const*)apSelf, DAT_142da7d68,
                                 apVM, auiStackID, BSScript::ErrorLogger::kError);
    }

    int delta = -1;
    BSAnimationGraphManager* dependent = spdependentManager.m_pObject;
    if (dependent) {
        long old = _InterlockedExchangeAdd(
            &((RefBase*)dependent)->refCount, delta);
        if (--old == 0)
            ((void (__cdecl*)(void*, unsigned int))((RefBase*)dependent)->vtbl[0])(
                dependent, delta + 2);
    }
    BSAnimationGraphManager* self = spselfManager.m_pObject;
    if (self) {
        if (_InterlockedDecrement(&((RefBase*)self)->refCount) == 0)
            ((void (__cdecl*)(void*, unsigned int))((RefBase*)self)->vtbl[0])(
                self, 1);
    }
    return result;
}
}   // namespace f4m_141402a10

// @f4 0x141402f00
namespace f4m_141402f00 {
extern "C" void FUN_1400899e0(void* self, void* ptr, uint8_t flag);
extern "C" void FUN_1403f71a0(void* self);

struct FUN_141402f00_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void FUN_141402f00(FUN_141402f00_Struct* self, void* param)
{
    FUN_1400899e0(param, self->unk00, 1);
    void* target = *self->unk08;
    if (target != nullptr) {
        FUN_1403f71a0(target);
    }
}
}   // namespace f4m_141402f00

// @f4 0x141402f40
namespace f4m_141402f40 {
struct Form;
struct FormVtbl { void* pad[51]; __int64 (*Check)(Form*); };            // +0x198
struct Form { const FormVtbl* vtbl; };

struct Actor;
struct ActorVtbl { void* pad[60]; void (*Handle)(Actor*, void*, int, int); };   // +0x1e0
struct Actor { const ActorVtbl* vtbl; };

struct Target { char pad[256]; __int64 data; };                            // +0x100
struct Params {
    Target* target;             // +0x00
    __int64 list;               // +0x08
    unsigned short kind;        // +0x10
};

struct Scope { __int64 handle; Form* form; };

struct FnImpl;
struct FnImplVtbl { void* pad[4]; void (*Destroy)(FnImpl*, bool heap); };
struct FnImpl { const FnImplVtbl* vtbl; };
struct Callback { char buf[24]; FnImpl* impl; };                            // impl at +0x18

struct Filter { const void* vtbl; unsigned short kind; char pad[14]; };
struct Options { const void* vtbl; bool on; bool off; char pad[6]; };
struct Event { const void* vtbl; const void* vtbl2; };

struct DirectFrame {            // the form path
    Scope scope;                // +0x00
    Filter filter;              // +0x10
    Options options;            // +0x28
    Callback cb;                // +0x38
};
struct ActorFrame {             // the actor path
    char pad[16];
    Event event;                // +0x10
    Scope scope;                // +0x20
};
union Frame { DirectFrame d; ActorFrame a; };

extern unsigned char g_142d8dce0[];
extern unsigned char g_142da6e10[];
extern unsigned char g_142da6e28[];
extern unsigned char g_142da7e10[];
extern unsigned char g_142da7e38[];
void FUN_1403fb460(__int64, Filter*, Options*, int);
void FUN_141359110(Form*, const void*, Actor*, int, int);
void FUN_141403110(Scope*, __int64);
void FUN_14141c3c0(Callback*, Scope*);
void FUN_141b41ca0(Scope*);
void FUN_141b41d70(Scope*, __int64);
void FUN_141b41e60(Scope*);
int FUN_141b42170(__int64);
void FUN_14270a120(Event*);
void FUN_14270a140(Event*);

void FUN_141402f40(Actor* self, int arg, Params* params, __int64 handle, Form* form)
{
    Frame f;
    if (FUN_141b42170(handle) && form) {
        if (form->vtbl->Check(form) == 0) {
            FUN_141b41d70(&f.d.scope, handle);
            Target* target = params->target;
            f.d.scope.form = form;
            if (target) {
                FUN_141403110(&f.d.scope, target->data);
                FUN_141b41e60(&f.d.scope);
                return;
            }
            __int64 list = params->list;
            f.d.filter.vtbl = g_142da6e10;
            f.d.filter.kind = params->kind;
            f.d.options.on = true;
            f.d.options.off = false;
            f.d.options.vtbl = g_142da6e28;
            FUN_14141c3c0(&f.d.cb, &f.d.scope);
            f.d.options.on = true;
            f.d.options.off = false;
            FUN_1403fb460(list, &f.d.filter, &f.d.options, 0);
            FnImpl* impl = f.d.cb.impl;
            if (impl)
                impl->vtbl->Destroy(impl, impl != (FnImpl*)&f.d.cb);
            FUN_141b41e60(&f.d.scope);
            return;
        }
        FUN_141359110(form, g_142da7e10, self, arg, 2);
        return;
    }
    FUN_14270a120(&f.a.event);
    f.a.event.vtbl = g_142d8dce0;
    f.a.event.vtbl2 = g_142da7e38;
    FUN_141b41ca0(&f.a.scope);
    self->vtbl->Handle(self, &f.a.event, arg, 2);
    FUN_141b41e60(&f.a.scope);
    FUN_14270a140(&f.a.event);
}
}   // namespace f4m_141402f40
