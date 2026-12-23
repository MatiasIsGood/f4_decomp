// src/f4staging/f4blk_141370000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"

// @f4 0x141373230
namespace f4m_141373230 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, bool initial);

struct Guard {
    BSSpinLock* lock;
    Guard(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, false); }
    ~Guard() {
        if (!lock) return;
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct Owner {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028;
    uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
    uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8;
    uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8;
    uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8;
    uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208;
    uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
    uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8;
    uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8;
    uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328;
    uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388;
    uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8;
    uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8;
    uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418;
    uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448;
    uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478;
    uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8;
    uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8;
    uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508;
    uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538;
    uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568;
    uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598;
    uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8;
    uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0;
    BSSpinLock lock;
    bool flag;
};

void FUN_141373230(Owner* self, bool value)
{
    Guard g(&self->lock);
    self->flag = value;
}
}   // namespace f4m_141373230

// @f4 0x1413732a0
namespace f4m_1413732a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class BSPrecisionTimer {
public:
    static __int64 GetTimer() throw();
};
extern float DAT_143845850;

struct BSFixedString {
    const char *entry;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
    T message;
    BSFixedString cache;
public:
    explicit CachedErrorMessageImpl(T text) throw() : message(text) {}
    virtual void GetErrorMsg(BSFixedString &) const;
};
}
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
    template <class T> void PostError(T aMessage, Severity aeSeverity) throw() {
        Internal::CachedErrorMessageImpl<T> error(aMessage);
        PostCachedError(error, aeSeverity);
    }
private:
    void PostCachedError(const ICachedErrorMessage &aErrorFunctor, Severity aeSeverity) throw();
};
class IVirtualMachine {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void Update(float afUpdateBudget);
    virtual void vf05();
    virtual bool IsCompletelyFrozen() const;
};
}

class GameVM {
public:
    char pad000[0xb0];
    BSScript::IVirtualMachine *pImpl;
    char pad0b8[0x130 - 0xb8];
    BSScript::ErrorLogger kLogger;
    char pad131[0x5f8 - 0x131];
    BSSpinLock kFreezeLock;
    bool bFrozen;

    void Update(float afUpdateBudgetMS) throw();
    void FreezeAndWait();
};

// src: PC_PDB_2019 0x1413732a0
void GameVM::FreezeAndWait() {
    BSSpinLock &lock = kFreezeLock;
    {
        BSAutoLock<BSSpinLock> autoLock(kFreezeLock);
        bFrozen = true;
    }
    __int64 start = BSPrecisionTimer::GetTimer();
    __int64 timeout = static_cast<__int64>(DAT_143845850 * 30000.0f);
    bool bTimedOut = false;
    for (;;) {
        bool bVMFrozen = false;
        unsigned thread = GetCurrentThreadId();
        long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&lock.lockCount));
        if (lock.owningThread == thread) {
            _InterlockedIncrement(count);
        } else {
            unsigned spins = 0;
            while (_InterlockedCompareExchange(count, 1, 0)) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            lock.owningThread = thread;
            _mm_mfence();
        }
        if (bFrozen)
            bVMFrozen = pImpl->IsCompletelyFrozen();
        lock.Unlock();
        if (bVMFrozen || bTimedOut)
            break;
        Update(0.0f);
        pImpl->Update(0.0f);
        if (BSPrecisionTimer::GetTimer() - start > timeout) {
            kLogger.PostError("error: VM timed out while waiting to freeze!", BSScript::ErrorLogger::kError);
            bTimedOut = true;
        }
    }
}
}   // namespace f4m_1413732a0

// @f4 0x141373470
namespace f4m_141373470 {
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

bool FUN_141373470(Object* object)
{
    AutoLock guard(object->lock);
    return object->unknown600;
}
}   // namespace f4m_141373470

// @f4 0x1413734e0
namespace f4m_1413734e0 {
struct Object_1413734e0
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
};

struct Holder_1413734e0
{
    uint8_t unk000[0xb0];
    Object_1413734e0* object;    
    uint8_t unk0b8[0x5f8 - 0xb8];
    BSSpinLock lock;             
    uint8_t unk600;              
};

bool FUN_1413734e0(Holder_1413734e0* holder)
{
    BSSpinLock* lock = &holder->lock;
    bool result = false;

    lock->Lock(0);

    if (holder->unk600 != 0)
    {
        result = holder->object->unk30();
    }

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace f4m_1413734e0

// @f4 0x141373570
namespace f4m_141373570 {
struct LockGuard_141373570
{
    BSSpinLock* m_lock;
    LockGuard_141373570(BSSpinLock* a_lock) : m_lock(a_lock)
    {
        m_lock->Lock(0);
    }
    ~LockGuard_141373570()
    {
        if (m_lock)
            m_lock->Unlock();
    }
};

struct S_141373570_Arg
{
    unsigned int m_o0;
    unsigned int m_o4;
};

int FUN_141373570(void* a_this, const S_141373570_Arg* a_arg)
{
    bool b1 = a_arg->m_o4 > 100;
    bool b2 = a_arg->m_o0 > 200;
    LockGuard_141373570 guard(reinterpret_cast<BSSpinLock*>(reinterpret_cast<char*>(a_this) + 0x8778));
    unsigned int* flags = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(a_this) + 0x8790);
    if (b1)
        *flags |= 2u;
    else
        *flags &= ~2u;
    if (b2)
        *flags |= 4u;
    else
        *flags &= ~4u;
    return 0;
}
}   // namespace f4m_141373570

// @f4 0x141373610
namespace f4m_141373610 {
extern bool DAT_143815110;
extern float DAT_143815080;
struct InputManager;
extern InputManager* DAT_145add3c0;
void FUN_14146c180(InputManager* manager);

struct MenuCursor {
    void FUN_141343a10(bool show);
};

struct MenuEvent {
    uint32_t type;
    bool handled;
};

struct MenuRoot;
void FUN_141372600(MenuRoot* root, float delay);

struct MenuEventSink {
    __forceinline MenuCursor* GetCursor() {
        return reinterpret_cast<MenuCursor*>(reinterpret_cast<uint8_t*>(this) + 0x4d0);
    }
    __forceinline MenuRoot* GetRoot() {
        return reinterpret_cast<MenuRoot*>(reinterpret_cast<uint8_t*>(this) - 0x20);
    }

    uint32_t FUN_141373610(MenuEvent* event);
};

// Shows or hides the cursor for open/close events.
uint32_t MenuEventSink::FUN_141373610(MenuEvent* event) {
    if (event->type == 0) {
        if (DAT_143815110) {
            MenuCursor* cursor = GetCursor();
            if (cursor) {
                cursor->FUN_141343a10(true);
            }
        }
    } else if (event->type == 4) {
        if (DAT_143815110) {
            MenuCursor* cursor = GetCursor();
            if (cursor) {
                cursor->FUN_141343a10(false);
            }
        }
        FUN_14146c180(DAT_145add3c0);
        if (!event->handled) {
            FUN_141372600(GetRoot(), DAT_143815080);
        }
    }
    return 0;
}
}   // namespace f4m_141373610

// @f4 0x1413736a0
namespace f4m_1413736a0 {
char* FUN_1412e37a0(uint32_t);
void FUN_141373930(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413736a0(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    if (value1 != 0xFFFFFFFF) {
        char* result2 = FUN_1412e37a0(value1);
        FUN_141373930((arg0 - 0x18), result2);
    }
    return 0;
}
}   // namespace f4m_1413736a0

// @f4 0x1413736d0
namespace f4m_1413736d0 {
uint64_t FUN_1412e3720(uint32_t);
uint64_t FUN_141373930(uint64_t, uint64_t);

uint32_t FUN_1413736d0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t callResult1 = FUN_1412e3720(value1);
    FUN_141373930(arg1 - 0x28, callResult1);
    return 0;
}
}   // namespace f4m_1413736d0

// @f4 0x141373700
namespace f4m_141373700 {
struct Pair_141373700
{
    uint32_t first;  // 0x00
    uint32_t second; // 0x04
};

// The primary base: the first 0x30 bytes.
struct Primary_141373700
{
    virtual void unk00();

    uint8_t unk08[0x28];
};

// The secondary base whose interface the handler implements.
struct Handler_141373700
{
    virtual uint32_t Handle(const Pair_141373700& pair);
};

struct Target_141373700
{
    void FUN_1412e4180(uint32_t first, uint32_t second);
};

struct Owner_141373700 : Primary_141373700, Handler_141373700
{
    virtual uint32_t Handle(const Pair_141373700& pair);
    void FUN_141377560(uint32_t first, uint32_t second);

    uint8_t          unk038[0x1A8];
    Target_141373700 target;   // 0x1E0
    uint8_t          unk1E1[0x438];
    bool             redirect; // 0x619
};

// Passes the pair on, to the target when redirected and to the owner otherwise.
uint32_t Owner_141373700::Handle(const Pair_141373700& pair)
{
    if (!redirect)
    {
        FUN_141377560(pair.first, pair.second);
        return 0;
    }
    target.FUN_1412e4180(pair.first, pair.second);
    return 0;
}
}   // namespace f4m_141373700

// @f4 0x141373740
namespace f4m_141373740 {
// src: PC_PDB_2019 0x141373740
// GameVM::ProcessEvent: the reference that just received its scripts is turned into a script handle and handed to
// the object bind policy.

enum BSEventNotifyControl
{
    kContinue = 0
};

struct TESInitScriptEvent
{
    TESObjectREFR* hObjectInitialized;   // 0x00
};

template <class T>
class BSTEventSource;

// The virtual machine and the entry at +0x198 that returns its object handle policy.  src: reasoned name
struct IVirtualMachineVtbl
{
    char pad000[0x198];
    void* (*GetObjectHandlePolicy)(void* aThis);
};

struct IVirtualMachine
{
    IVirtualMachineVtbl* vtbl;
};

// The object handle policy and the entry at +0x38 that maps a form type and a reference to a handle.  src: reasoned name
struct IObjectHandlePolicyVtbl
{
    char pad000[0x38];
    unsigned __int64 (*GetHandleForObject)(void* aThis, unsigned int aFormType, TESObjectREFR* aObject);
};

struct IObjectHandlePolicy
{
    IObjectHandlePolicyVtbl* vtbl;
};

namespace GameScript
{
    // The object bind policy; only InitScripts is needed here.  src: reasoned name
    class ObjectBindPolicy
    {
    public:
        void InitScripts(unsigned __int64 aHandle);
    };
}

class GameVM
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESInitScriptEvent const& arEvt, BSTEventSource<TESInitScriptEvent>* apSource);

    char pad008[0x70];                                // 0x08
    IVirtualMachine* pImpl;                           // 0x78
    char pad080[0x1d0];                               // 0x80
    GameScript::ObjectBindPolicy kObjectBindPolicy;   // 0x250
};

BSEventNotifyControl GameVM::ProcessEvent(TESInitScriptEvent const& arEvt, BSTEventSource<TESInitScriptEvent>*)
{
    IVirtualMachine* vm = pImpl;
    IObjectHandlePolicy* handlePolicy = (IObjectHandlePolicy*)vm->vtbl->GetObjectHandlePolicy(vm);
    unsigned __int64 handle = handlePolicy->vtbl->GetHandleForObject(handlePolicy,
        arEvt.hObjectInitialized->cFormType, arEvt.hObjectInitialized);
    kObjectBindPolicy.InitScripts(handle);
    return kContinue;
}
}   // namespace f4m_141373740

// @f4 0x1413737a0
namespace f4m_1413737a0 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t FUN_140152c90(uint64_t);
void FUN_14131c580(uint64_t, uint64_t);

uint64_t FUN_1413737a0(int64_t argument1,uint32_t *argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = FUN_140152c90((uint64_t)(*argument2));

  if ((value1 != 0) && (*(char *)(value1 + 0x1a) == '-')) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x1a0) + 0x38)))((uint64_t)((int64_t *)(argument1 + 0x1a0)), (uint64_t)(0x2d), (uint64_t)(value1));

    FUN_14131c580((uint64_t)(argument1 + 0x248),(uint64_t)(value2));

  }

  return 0;

}
}   // namespace f4m_1413737a0

// @f4 0x141373930
namespace f4m_141373930 {
void FUN_141372be0(char*, char*);
void FUN_14131c6f0(char*, char*);
void FUN_1412ebea0(char*, char*);
void FUN_14147ad70(char*, char*);
void FUN_141330b30(char*, char*);
void FUN_141343680(char*, char*);
extern char* DAT_1459da220;
extern char* DAT_1459da228;
extern char* DAT_145adcbb0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141373930(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1E0));
    char* result2 = (*reinterpret_cast<char* (***)(char*)>((arg0 + 0x1E0)))[6]((arg0 + 0x1E0));
    if (arg1 != result2) {
        FUN_141372be0(arg0, arg1);
        FUN_14131c6f0((arg0 + 0x288), arg1);
        char* value5 = DAT_145adcbb0;
        FUN_1412ebea0(value5, arg1);
        char* value7 = DAT_1459da220;
        FUN_14147ad70(value7, arg1);
        char* value9 = DAT_1459da228;
        FUN_141330b30(value9, arg1);
        FUN_141343680((arg0 + 0x4F0), arg1);
    }
}
}   // namespace f4m_141373930

// @f4 0x1413739c0
namespace f4m_1413739c0 {
struct Member288
{
	char data[0x391];
};

struct Object
{
	char pad00[0x288];
	Member288 k288;
	unsigned char u619;
};
void FUN_1413732a0(Object* apThis);
void FUN_14131c310(void* apThis);
void FUN_141376220(Object* apThis);

void FUN_1413739c0(Object* apThis)
{
	FUN_1413732a0(apThis);
	FUN_14131c310(&apThis->k288);
	apThis->u619 = 1;
	FUN_141376220(apThis);
}
}   // namespace f4m_1413739c0

// @f4 0x141373a00
namespace f4m_141373a00 {
struct SubObject_141373a00
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
};

struct BigObject_141373a00
{
    uint8_t unk000[0xb8];
    SubObject_141373a00* unkB8;
    uint8_t unkC0[0x120];
    uint8_t unk1e0[0xa8];
    uint8_t unk288[0x370];
    BSSpinLock lock;          
    uint8_t unk600;
    uint8_t unk601[0x18];
    uint8_t unk619;
};

void FUN_141376150(BigObject_141373a00* object);
void FUN_1412e4360(void* sub);
void FUN_14131c370(void* sub);
void FUN_1412e3de0(void* sub);

void FUN_141373a00(BigObject_141373a00* object)
{
    SubObject_141373a00* sub = object->unkB8;
    if (sub) {
        sub->unk30();
        sub = object->unkB8;
        sub->unk28();
    }

    FUN_141376150(object);
    object->unk619 = 0;
    FUN_1412e4360(&object->unk1e0);
    FUN_14131c370(&object->unk288);
    FUN_1412e3de0(&object->unk1e0);

    BSSpinLock* lock = &object->lock;
    lock->Lock(0);
    object->unk600 = 0;
    if (lock)
        lock->Unlock();
}
}   // namespace f4m_141373a00
