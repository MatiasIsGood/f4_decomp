// src/f4staging/f4blk_141370000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x141371810
namespace f4m_141371810 {
struct Service {
    virtual void Destroy(unsigned flags);
};
struct Runtime;
struct RuntimeMethods {
    void* commands[59];
    void (*UnregisterSink)(Runtime*, void*);
};
struct Runtime {
    RuntimeMethods* methods;
    volatile long references;
    void Release() {
        if (_InterlockedDecrement(&references)==0)
            reinterpret_cast<Service*>(this)->Destroy(1);
    }
};
struct OwnedComponent { void* methods; };
struct GameRuntime {
    void* methods;
    void* callback;
    void* stats;
    void* input;
    void* position;
    void* formDelete;
    void* formRemap;
    void* initScript;
    void* resolveNPC;
    void* uniqueID;
    void* singletonState;
    template<class T> T& Field(size_t offset) {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }
    OwnedComponent& EventSources() { return Field<OwnedComponent>(0x58); }
    Runtime*& ScriptRuntime() { return Field<Runtime*>(0xb0); }
    void*& RuntimeOwner() { return Field<void*>(0xb8); }
    OwnedComponent& Loader() { return Field<OwnedComponent>(0xc8); }
    OwnedComponent& SaveState() { return Field<OwnedComponent>(0xf8); }
    OwnedComponent& Bindings() { return Field<OwnedComponent>(0x130); }
    OwnedComponent& Policy() { return Field<OwnedComponent>(0x1e0); }
    OwnedComponent& HandleMap() { return Field<OwnedComponent>(0x1f8); }
    OwnedComponent& HandleList() { return Field<OwnedComponent>(0x228); }
    OwnedComponent& HandleLock() { return Field<OwnedComponent>(0x260); }
    OwnedComponent& ObjectStore() { return Field<OwnedComponent>(0x288); }
    Runtime*& ScriptStore() { return Field<Runtime*>(0x360); }
    OwnedComponent& Scripts() { return Field<OwnedComponent>(0x368); }
    OwnedComponent& Dispatch() { return Field<OwnedComponent>(0x4f0); }
    OwnedComponent& Deferred() { return Field<OwnedComponent>(0x5f0); }
    OwnedComponent& FreeListsA() { return Field<OwnedComponent>(0x620); }
    OwnedComponent& QueueA() { return Field<OwnedComponent>(0x2638); }
    OwnedComponent& FreeListsB() { return Field<OwnedComponent>(0x2660); }
    OwnedComponent& QueueB() { return Field<OwnedComponent>(0x4678); }
    OwnedComponent& FreeListsC() { return Field<OwnedComponent>(0x46a0); }
    OwnedComponent& QueueC() { return Field<OwnedComponent>(0x66b8); }
    OwnedComponent& FreeListsD() { return Field<OwnedComponent>(0x66e0); }
    OwnedComponent& QueueD() { return Field<OwnedComponent>(0x86f8); }
    OwnedComponent& Pending() { return Field<OwnedComponent>(0x8760); }
};
extern __declspec(thread) int DAT_146a8c9c0;
extern GameRuntime* DAT_1458d3308;
extern void* DAT_142d92738[];
extern void* DAT_142d92778[];
extern void* DAT_142d92758[];
extern void* DAT_142d92790[];
extern void* DAT_142d927a8[];
extern void* DAT_142d927c0[];
extern void* DAT_142d927d8[];
extern void* DAT_142d927f0[];
extern void* DAT_142d92808[];
extern void* DAT_142d92820[];
extern void* DAT_142d92668[];
extern void* DAT_142d924a8[];
extern void* DAT_142d92298[];
extern void* DAT_142d92650[];
extern void* DAT_142d92638[];
extern void* DAT_142d92620[];
extern void* DAT_142d92608[];
extern void* DAT_142d925f0[];
extern void* DAT_142c55790[];
extern void* DAT_142d925d8[];
extern void* DAT_142d925c0[];
extern Service* DAT_145add3d0;
extern Service* DAT_145add3c8;
extern Service* DAT_1459da230;
extern Service* DAT_145add3c0;
extern Service* DAT_145add090;
extern Service* DAT_145adcf00;
extern Service* DAT_1459da228;
extern Service* DAT_145adcde0;
extern Service* DAT_145adcc80;
extern Service* DAT_1459da220;
extern Service* DAT_145adccc0;
extern Service* DAT_145adcbb0;
extern Service* DAT_145add3b8;
void FUN_1413762f0(void*);
void FUN_141376220(void*);
void FUN_1404365c0(void*);
void FUN_140435dc0(void*);
void FUN_1413e7040(void*);
void FUN_14137e7b0(void*);
void FUN_14137e0b0(void*);
void FUN_141353a70(void*);
void FUN_1413422f0(void*);
void FUN_14137ef30(void*);
void FUN_14137f070(void*);
void FUN_140034fd0(void*);
void FUN_1412e6d20(void*);
void FUN_14137e880(void*);
void FUN_14131baf0(void*);
void FUN_14137edd0(void*);
void FUN_14271d310(void*);
void FUN_14137e270(void*);
void FUN_1426fcf50(void*);
void FUN_1426fcf30(void*);

struct AllocationContext {
    int previous;
    void Enter() { previous=DAT_146a8c9c0; DAT_146a8c9c0=18; }
    void Leave() { DAT_146a8c9c0=previous; }
};
static inline void DestroyService(Service*& service) {
    if (service) {
        service->Destroy(0);
        service=0;
    }
}
void FUN_141371810(GameRuntime* vm) {
    vm->methods=DAT_142d92738;
    vm->callback=DAT_142d92758;
    vm->stats=DAT_142d92778;
    vm->input=DAT_142d92790;
    vm->position=DAT_142d927a8;
    vm->formDelete=DAT_142d927c0;
    vm->formRemap=DAT_142d927d8;
    vm->initScript=DAT_142d927f0;
    vm->resolveNPC=DAT_142d92808;
    vm->uniqueID=DAT_142d92820;

    AllocationContext context;
    context.Enter();
    FUN_1413762f0(vm);
    FUN_141376220(vm);
    vm->ScriptRuntime()->methods->UnregisterSink(vm->ScriptRuntime(),&vm->stats);
    FUN_1404365c0(&vm->initScript);
    FUN_140435dc0(&vm->formRemap);
    DestroyService(DAT_145add3d0);
    DestroyService(DAT_145add3c8);
    DestroyService(DAT_1459da230);
    DestroyService(DAT_145add3c0);
    DestroyService(DAT_145add090);
    DestroyService(DAT_145adcf00);
    DestroyService(DAT_1459da228);
    DestroyService(DAT_145adcde0);
    DestroyService(DAT_145adcc80);
    DestroyService(DAT_1459da220);
    DestroyService(DAT_145adccc0);
    DestroyService(DAT_145adcbb0);
    DestroyService(DAT_145add3b8);

    FUN_1413e7040(&vm->ScriptRuntime());
    Runtime*& slot = vm->ScriptRuntime();
    vm->RuntimeOwner() = 0;
    if (Runtime* released = slot) { slot = 0; released->Release(); }
    context.Leave();
    FUN_14137e7b0(&vm->Pending());
    FUN_14137e0b0(&vm->QueueD());
    vm->FreeListsD().methods=DAT_142d92668;
    FUN_14137e0b0(&vm->QueueC());
    vm->FreeListsC().methods=DAT_142d92668;
    FUN_14137e0b0(&vm->QueueB());
    vm->FreeListsB().methods=DAT_142d92668;
    FUN_14137e0b0(&vm->QueueA());
    vm->FreeListsA().methods=DAT_142d92668;

    FUN_141353a70(&vm->Deferred());
    FUN_1413422f0(&vm->Dispatch());
    FUN_14137ef30(&vm->Scripts());
    if(vm->ScriptStore()) vm->ScriptStore()->Release();
    FUN_14137f070(&vm->ObjectStore());
    vm->Policy().methods=DAT_142d924a8;
    FUN_140034fd0(&vm->HandleLock());
    FUN_1412e6d20(&vm->HandleList());
    FUN_14137e880(&vm->HandleMap());
    vm->Policy().methods=DAT_142d92298;
    FUN_14131baf0(&vm->Bindings());
    FUN_14137edd0(&vm->SaveState());
    FUN_14271d310(&vm->Loader());
    if(vm->ScriptRuntime()) vm->ScriptRuntime()->Release();
    FUN_14137e270(&vm->EventSources());
    vm->uniqueID=DAT_142d92650;
    vm->resolveNPC=DAT_142d92638;
    vm->initScript=DAT_142d92620;
    vm->formRemap=DAT_142d92608;
    vm->formDelete=DAT_142d925f0;
    vm->position=DAT_142c55790;
    vm->input=DAT_142d925d8;
    vm->stats=DAT_142d925c0;
    FUN_1426fcf50(&vm->callback);
    FUN_1426fcf30(vm);
    DAT_1458d3308=0;
}
}   // namespace f4m_141371810

// @f4 0x141371c50
namespace f4m_141371c50 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct StrRef_1371c50 {
    void* vtbl;
    const char* lit;
    uint64_t bsStr;
};

struct VObj_1371c50 {
    virtual void v0();
    virtual void v8();
    virtual void v10();
    virtual void v18(float f);
    virtual void v20();
    virtual void v28();
    virtual uint8_t v30();
};

struct Obj_1371c50 {
    uint8_t unk00[0xb0];
    VObj_1371c50* vobj;
    uint8_t unkB8[0x130 - 0xb8];
    uint8_t sub130[0x5f8 - 0x130];
    BSSpinLock lock;
    uint8_t flag600;
};

extern float DAT_143845850;
extern float DAT_142c87544;
extern float DAT_143815050;
extern uint8_t DAT_142d8dce0;
extern const char DAT_142d92c70[];

extern "C" int64_t __fastcall FUN_141b158f0();
extern "C" void __fastcall FUN_14270a120(StrRef_1371c50* s);
extern "C" void __fastcall FUN_141b41ca0(uint64_t* bsStr);
extern "C" void __fastcall FUN_14270a8f0(void* sub, StrRef_1371c50* s, uint32_t a3);
extern "C" void __fastcall FUN_141b41e60(uint64_t* bsStr);
extern "C" void __fastcall FUN_14270a140(StrRef_1371c50* s);

void __fastcall target_141371c50(Obj_1371c50* self) {
    {
        LockGuard guard(&self->lock);
        self->flag600 = 1;
    }
    int64_t t0 = FUN_141b158f0();
    int64_t timeout = static_cast<int64_t>(DAT_142c87544 * DAT_143845850);
    uint8_t logged = 0;
    while (!self->vobj->v30()) {
        if (logged) {
            break;
        }
        self->vobj->v18(DAT_143815050);
        if (FUN_141b158f0() - t0 > timeout) {
            StrRef_1371c50 s;
            FUN_14270a120(&s);
            s.vtbl = &DAT_142d8dce0;
            s.lit = DAT_142d92c70;
            FUN_141b41ca0(&s.bsStr);
            FUN_14270a8f0(self->sub130, &s, 1);
            FUN_141b41e60(&s.bsStr);
            FUN_14270a140(&s);
            logged = 1;
        }
    }
}
}   // namespace f4m_141371c50

// @f4 0x141371d90
namespace f4m_141371d90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf30;
extern SingletonSource DAT_145add640;
Singleton* FUN_14133fd50(SingletonSource* source);

// Creates the global object on first use.
void FUN_141371d90()
{
    if (!DAT_145adcf30)
        DAT_145adcf30 = FUN_14133fd50(&DAT_145add640);
}
}   // namespace f4m_141371d90

// @f4 0x141371dc0
namespace f4m_141371dc0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { FUN_1400244d0(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct Object
{
    uint8_t unknown000[0x5f8];
    BSSpinLock lock;
    bool unknown600;
};

bool FUN_141371dc0(Object* object)
{
    AutoLock guard(object->lock);
    return object->unknown600;
}
}   // namespace f4m_141371dc0

// @f4 0x141371e30
namespace f4m_141371e30 {
void FUN_141312bb0(char*, char*);
void FUN_141330230(char*, char*);
extern char* DAT_1459da228;
extern char* DAT_145adccc0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_141371e30(char* p0)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0xB8));
    char* v2 = DAT_145adccc0;
    FUN_141312bb0(v2, v1);
    char* v4 = *reinterpret_cast<char**>((p0 + 0xB8));
    char* v5 = DAT_1459da228;
    FUN_141330230(v5, v4);
}
}   // namespace f4m_141371e30

// @f4 0x141371f90
namespace f4m_141371f90 {
void FUN_141377ff0(void*, void*, void*, void*);

void FUN_141371f90(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    FUN_141377ff0(apArg2, apArg4, apArg3, apArg4);
}
}   // namespace f4m_141371f90

// @f4 0x141371fb0
namespace f4m_141371fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x288];
    unsigned char m288; // +0x288
};

void FUN_14131c0c0(void*);

void FUN_141371fb0(Object* apArg1)
{
    FUN_14131c0c0(&apArg1->m288);
}
}   // namespace f4m_141371fb0
