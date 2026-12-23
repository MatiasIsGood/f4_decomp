// src/f4staging/f4blk_1412e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1412ea6e0
namespace f4m_1412ea6e0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    inline ~TLSAutoTag() {
        DAT_146a8c9c0 = prev;
    }
};

extern "C" {
    void __fastcall FUN_1412f9e80(void* tbl, void* fn, bool bFree);
    void __fastcall FUN_1412f9fa0(void* tbl, void* fn, bool bFree);
    void __fastcall FUN_1412fa0c0(void* tbl, void* fn, bool bFree);
    void __fastcall FUN_1413033d0(uint64_t* k, void* v);
    void __fastcall FUN_1413033e0(uint64_t* k, void* v);
    void __fastcall FUN_1413033f0(uint64_t* k, void* v);
}

struct CombatEventHandler_1412ea6e0 {
    uint8_t unk0[0x28];
    BSSpinLock m_28;
    uint8_t unk1[8];
    uint8_t m_38[0x28];
    BSSpinLock m_60;
    uint8_t unk2[8];
    uint8_t m_70[0x28];
    BSSpinLock m_98;
    uint8_t unk3[8];
    uint8_t m_a8[0x28];

    void DropAllRunningData();
};

// src: PC_PDB_2019 0x1412ea6e0
void CombatEventHandler_1412ea6e0::DropAllRunningData() {
    TLSAutoTag tag(0x12);
    {
        BSAutoLock<BSSpinLock> guard(m_28);
        FUN_1412f9e80(m_38, FUN_1413033d0, false);
    }
    {
        BSAutoLock<BSSpinLock> guard(m_60);
        FUN_1412f9fa0(m_70, FUN_1413033e0, false);
    }
    {
        BSAutoLock<BSSpinLock> guard(m_98);
        FUN_1412fa0c0(m_a8, FUN_1413033f0, false);
    }
}
}   // namespace f4m_1412ea6e0

// @f4 0x1412ea820
namespace f4m_1412ea820 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

class Unknown1412ea820Arg;

// The pair of arguments handed on to each handler.
struct Unknown1412ea820Pair {
    void* first;
    void* second;
};

// A handler list guarded by the spin lock in front of it.
class Unknown1412fba20 {
public:
    bool FUN_1412fba20(uint64_t* scratch, Unknown1412ea820Pair* pair, Unknown1412ea820Arg* arg, void* first, void* second);
    bool FUN_1412fbb70(uint64_t* scratch, Unknown1412ea820Pair* pair, Unknown1412ea820Arg* arg, void* first, void* second);
    bool FUN_1412fbcc0(uint64_t* scratch, Unknown1412ea820Pair* pair, Unknown1412ea820Arg* arg, void* first, void* second);

    uint64_t unk00;
};

struct ContextScope_1412ea820 {
    ContextScope_1412ea820(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_1412ea820() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Locker_1412ea820 {
    Locker_1412ea820(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_1412ea820()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

class Unknown1412ea820 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSSpinLock lock28;
    Unknown1412fba20 list30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    BSSpinLock lock60;
    Unknown1412fba20 list68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    BSSpinLock lock98;
    Unknown1412fba20 listA0;

    bool FUN_1412ea820(Unknown1412ea820Arg* arg, void* first, void* second);
};

// Runs the three handler lists in turn, each under its own lock, and stops at the first one that declines.
bool Unknown1412ea820::FUN_1412ea820(Unknown1412ea820Arg* arg, void* first, void* second)
{
    ContextScope_1412ea820 context(0x12);
    Unknown1412ea820Pair pair;
    pair.first = first;
    pair.second = second;
    uint64_t scratch;
    bool result;
    {
        Locker_1412ea820 locker(&lock28);
        result = list30.FUN_1412fba20(&scratch, &pair, arg, first, second);
    }
    if (result) {
        {
            Locker_1412ea820 locker(&lock60);
            result = list68.FUN_1412fbb70(&scratch, &pair, arg, first, second);
        }
        if (result) {
            Locker_1412ea820 locker(&lock98);
            result = listA0.FUN_1412fbcc0(&scratch, &pair, arg, first, second);
        }
    }
    return result;
}
}   // namespace f4m_1412ea820

// @f4 0x1412ea9b0
namespace f4m_1412ea9b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~MemTagGuard() { DAT_146a8c9c0 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Pair_1412ea9b0 {
    void* a3;
    void* a4;
};

struct Obj_1412ea9b0 {
    uint8_t unk00[0x28];
    BSSpinLock lock_28;
    uint8_t sub_30[0x30];
    BSSpinLock lock_60;
    uint8_t sub_68[0x30];
    BSSpinLock lock_98;
    uint8_t sub_a0[0x30];

    bool TargetFunc(void* a2, void* a3, void* a4, uint16_t a5, void* a6);
};

extern "C" bool FUN_1412fa740(void* sub, Pair_1412ea9b0* p, void* a2, void* a3, void* a4, void* a6);
extern "C" bool FUN_1412faa00(void* sub, Pair_1412ea9b0* p, void* a2, void* a3, void* a4, void* a6);
extern "C" bool FUN_1412facc0(void* sub, Pair_1412ea9b0* p, void* a2, void* a3, void* a4, void* a6);

bool Obj_1412ea9b0::TargetFunc(void* a2, void* a3, void* a4, uint16_t a5, void* a6) {
    MemTagGuard tag(0x12);
    Pair_1412ea9b0 p;
    p.a3 = a3;
    p.a4 = a4;
    bool ok;
    {
        LockGuard g1(&lock_28);
        ok = FUN_1412fa740(sub_30, &p, a2, a3, a4, a6);
    }
    if (ok) {
        LockGuard g2(&lock_60);
        ok = FUN_1412faa00(sub_68, &p, a2, a3, a4, a6);
    }
    if (ok && a5 >= 4) {
        LockGuard g3(&lock_98);
        ok = FUN_1412facc0(sub_a0, &p, a2, a3, a4, a6);
    }
    return ok;
}
}   // namespace f4m_1412ea9b0

// @f4 0x1412eab50
namespace f4m_1412eab50 {
// Thread-local state value; saved, set for the duration of the call, then restored.
extern __declspec(thread) int DAT_146a8c9c0;

// Scoped lock over a BSSpinLock pointer.  src: modding community (BSAutoLock)
struct BSAutoLock_1412eab50
{
    BSSpinLock* lock;

    explicit BSAutoLock_1412eab50(BSSpinLock* target) : lock(target) { lock->Lock(); }
    ~BSAutoLock_1412eab50()
    {
        if (lock)
            lock->Unlock();
    }
};

// The key and the addresses of the remaining arguments, forwarded together.
// Saves the thread-local state, sets it, and restores it on scope exit.
struct StateScope_1412eab50
{
    int saved;
    explicit StateScope_1412eab50(int state) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = state; }
    ~StateScope_1412eab50() { DAT_146a8c9c0 = saved; }
};

struct Arguments_1412eab50
{
    void** key;
    void** arg4;
    void** arg5;
    void** arg6;
    void** arg7;
    void** arg8;
    void** arg9;
    void** arg10;
    void** arg11;
};

struct Map_1412eab50;
void FUN_1412f3be0(Map_1412eab50* map, void** arg3, Arguments_1412eab50* arguments);

struct Owner_1412eab50
{
    char pad00[0x28];
    BSSpinLock lock;             // 0x28
    char map[8];                 // 0x30

    void FUN_1412eab50(void** key, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7, void* arg8, void* arg9, void* arg10, void* arg11);
};

// Under the lock (and with the thread-local state set to 0x12), forwards a non-null key and the arguments to the map.
void Owner_1412eab50::FUN_1412eab50(void** key, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7, void* arg8, void* arg9, void* arg10, void* arg11)
{
    if (*key)
    {
        StateScope_1412eab50 state(0x12);
        BSAutoLock_1412eab50 guard(&lock);
        Arguments_1412eab50 arguments = { key, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11 };
        FUN_1412f3be0((Map_1412eab50*)map, &arg3, &arguments);
    }
}
}   // namespace f4m_1412eab50

// @f4 0x1412eac80
namespace f4m_1412eac80 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    inline ~TLSAutoTag() {
        DAT_146a8c9c0 = prev;
    }
};

struct HitFilter {
    uint64_t* ptrs[9];
};

extern "C" {
    void __fastcall FUN_1412f88b0(void* map, uint64_t* out, HitFilter* filter);
}

struct CombatEventHandler_1412eac80 {
    uint8_t unk0[0x28];
    BSSpinLock m_28;
    uint8_t m_30[0x30];

    void UnregisterForHitEvent(
        uint64_t* pHandle, uint64_t a3, uint64_t a4,
        uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
        uint64_t a9, uint64_t a10, uint64_t a11);
};

// src: PC_PDB_2019 0x1412eac80
void CombatEventHandler_1412eac80::UnregisterForHitEvent(
    uint64_t* pHandle, uint64_t a3, uint64_t a4,
    uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
    uint64_t a9, uint64_t a10, uint64_t a11) {
    if (*pHandle == 0) {
        return;
    }
    TLSAutoTag tag(0x12);
    BSAutoLock<BSSpinLock> guard(m_28);
    HitFilter filter;
    filter.ptrs[0] = pHandle;
    filter.ptrs[1] = &a4;
    filter.ptrs[2] = &a5;
    filter.ptrs[3] = &a6;
    filter.ptrs[4] = &a7;
    filter.ptrs[5] = &a8;
    filter.ptrs[6] = &a9;
    filter.ptrs[7] = &a10;
    filter.ptrs[8] = &a11;
    FUN_1412f88b0(m_30, &a3, &filter);
}
}   // namespace f4m_1412eac80

// @f4 0x1412eadb0
namespace f4m_1412eadb0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_1412eadb0 {
    explicit MemoryContextScope_1412eadb0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1412eadb0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_1412eadb0;

class Source_1412eadb0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void* GetHandleSource();   // +0x198
};

// GameScript::(anonymous namespace)::UnregisterForAllEvents<GameScript::Internal::HitRegistrationList>
void FUN_1412fcbf0(const ObjectPtr_1412eadb0& a_object, uint64_t a_target, void* a_source, void* a_list);

namespace GameScript {
class CombatEventHandler {
public:
    void UnregisterForAllHitEvents(const ObjectPtr_1412eadb0& apObject, uint64_t ahTarget);


    uint8_t unk00[0x20];
    Source_1412eadb0* source;   // +0x20
    BSSpinLock lock;            // +0x28
    uint8_t hitRegistrations[8];   // +0x30
};
}

// src: PC_PDB_2019 0x1412eadb0
// When the object is set: removes all its hit registrations for the target, under the lock, with memory context 0x12.
void GameScript::CombatEventHandler::UnregisterForAllHitEvents(const ObjectPtr_1412eadb0& apObject, uint64_t ahTarget)
{
    if (apObject.ptr) {
        MemoryContextScope_1412eadb0 context(0x12);
        BSAutoLock<BSSpinLock> guard(lock);
        FUN_1412fcbf0(apObject, ahTarget, source->GetHandleSource(), hitRegistrations);
    }
}
}   // namespace f4m_1412eadb0
