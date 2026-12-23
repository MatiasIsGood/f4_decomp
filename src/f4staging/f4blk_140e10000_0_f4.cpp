// src/f4staging/f4blk_140e10000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140e103f0
namespace f4m_140e103f0 {
// src: PC_PDB_2019 0x140e103f0
// BSTArray<BSTSmartPointer<RefrInteraction, BSTArrayHeapAllocator>::ForEach<lambda> (Game/AI/Actor_Interaction.cpp):
// walks the interactions of a reference and hands every passenger interaction to the caller's inner check; its result
// decides whether the walk goes on. The lambda's own name cannot be spelled in source, so its closure is a struct
// of that name.

class Actor;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, template <class> class RefCount>
class BSTSmartPointer;

// src: PC_PDB_2019 (SyncQueueObj: the queued object of the interaction sync queue; intrusive count at +0x08)
class SyncQueueObj
{
public:
    enum SYNC_STATUS
    {
        kError = -1   // the status the base class answers by default; the enumerator names are not known
    };

    virtual ~SyncQueueObj();
    virtual SYNC_STATUS QueuedSync();

protected:
    template <class T, template <class> class RefCount>
    friend class BSTSmartPointer;

    volatile long uiRefCount;          // 0x08
};

// src: PC_PDB_2019 (RefrInteraction, reduced: the interaction of one reference, keyed by INTERACT_METHOD)
class RefrInteraction : public SyncQueueObj
{
public:
    enum INTERACT_METHOD
    {
        kPassenger = 1
    };

    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;   // +0x10
    virtual INTERACT_METHOD GetInteractMethod() const;                                               // +0x18
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the reference policy of the smart pointer below; only its
// name is needed, as the template argument of the array's element type)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject) {
            if (_InterlockedDecrement(&pObject->uiRefCount) == 0)
                delete pObject;
        }
    }

    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

// The caller's inner check (a lambda of the caller, kept out of line): decides for one interaction whether the
// walk goes on.
struct PassengerCheckFunctor;

BSContainer::ForEachResult FUN_140e0ff60(PassengerCheckFunctor* apCheck, RefrInteraction* apInteraction);

// The functor of this ForEach: captures the caller's inner check by reference and runs it on every passenger interaction.
struct lambda_7d2858143696d6319ecb06ce2ba626af
{
    __forceinline BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spInteraction) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (spInteraction) {
            if (spInteraction->GetInteractMethod() == RefrInteraction::kPassenger)
                result = FUN_140e0ff60(pCheck, spInteraction.pObject);
        }
        return result;
    }

    PassengerCheckFunctor* pCheck;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        iterator(const iterator& arOther) : pItem(arOther.pItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }

        T* pItem;
    };

    iterator begin() const { return iterator(!this->size ? 0 : (T*)this->data); }
    iterator end() const { return iterator(!this->size ? 0 : (T*)this->data + this->size); }

    // Q14: the walk takes its iterator by value, which keeps it in its stack slot (reloaded after every call) as the game has it
    template <class F>
    __forceinline BSContainer::ForEachResult ForEachIn(iterator aIt, const F& functor) const
    {
        T* aEnd = end().pItem;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; aIt.pItem != aEnd; ++aIt) {
            result = functor(*aIt);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

typedef BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> InteractionPointer;
typedef BSTArray<InteractionPointer, BSTArrayHeapAllocator> InteractionArray;

// src: PC_PDB_2019 0x140e103f0
template <>
template <>
BSContainer::ForEachResult InteractionArray::ForEach<lambda_7d2858143696d6319ecb06ce2ba626af>(
    const lambda_7d2858143696d6319ecb06ce2ba626af& functor) const
{
    return ForEachIn(begin(), functor);
}
}   // namespace f4m_140e103f0

// @f4 0x140e10e50
#pragma push_macro("ENGINE_LOCKS_H")
namespace f4m_140e10e50 {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8

// 8 bytes: the writing thread's id, then the reader count with the write flag 0x80000000. All four are calls.
class BSReadWriteLock {
public:
    void LockForRead();     // 0x141b10930
    void LockForWrite();    // 0x141b109b0
    void UnlockRead();      // 0x141b10bf0
    void UnlockWrite();     // 0x141b10c00

    uint32_t writerThread;
    uint32_t lockState;
};

// 4 bytes, one word: 0 free, 1 taken. Both halves are inline in the game; Lock below is byte for byte the
// out-of-line copy at 0x140004c90.
class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t tries = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) != 0) {
            if (tries < 10000) {
                ++tries;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&word), 0);
    }

    uint32_t word;
};

// The scoped guard BSAutoLock<T, Policy> and its BSAutoLockDefaultPolicy come from the shared BSSpinLock.h (kit
// 2026-11-23.3; Q5 refuses private copies). Its reference constructor locks without a test, its pointer constructor
// locks only a non-null lock, and its destructor unlocks only a non-null lock: the `test reg,reg; je` before every
// unlock. Construct from the lock object (reference) where the game shows no test before the lock call.
//
// The read and write policies over BSReadWriteLock (BSAutoLock*Policy<M>::Lock in the symbols) are ours.
template <class M>
struct BSAutoLockReadLockPolicy {
    static void Lock(M& m) { m.LockForRead(); }
    static void Unlock(M& m) { m.UnlockRead(); }
};

template <class M>
struct BSAutoLockWriteLockPolicy {
    static void Lock(M& m) { m.LockForWrite(); }
    static void Unlock(M& m) { m.UnlockWrite(); }
};

typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif

class BaseExtraList {
public:
    bool HasExtra(uint8_t type) const;      // 0x140080710

    void* head;
    void* tail;
    uint8_t* presence;
};

class ExtraDataList {
public:
    bool HasExtra(uint8_t acType) const {
        BSAutoReadLock lock(ExtraRWLock);
        return ExtraData.HasExtra(acType);
    }

    uint32_t refCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

class Actor {
public:
    bool IsRefractive();

    uint8_t pad0[0x100];
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x140e10e50
bool Actor::IsRefractive()
{
    return extraList->HasExtra(0x47);
}
}   // namespace f4m_140e10e50
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x140e10f10
namespace f4m_140e10f10 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct RefStrObj {
    virtual void Release(int a);
    volatile long refCount;
};

struct RefStr {
    void* str;
    RefStrObj* obj;
    ~RefStr() {
        RefStrObj* c = obj;
        if (c && _InterlockedDecrement(&c->refCount) == 0) {
            c->Release(1);
        }
    }
};

struct InnerF8 {
    uint8_t unk00[0x58];
    uint8_t sub58[0x20];
    BSReadWriteLock lock78;
};

struct ObjE10f10 {
    uint8_t unk00[0xf8];
    InnerF8* innerF8;
};

struct ArgsE10f10 {
    RefStr s;
    uint32_t id;
    uint32_t unk14;
    void* res;
    void* fn;
};

struct HandleE10f10 {
    uint32_t id;
};

extern void DAT_140e16200();
extern void FUN_140dffd00(ObjE10f10* self, RefStr* out, HandleE10f10 a);
extern void* FUN_1403fe4f0(ObjE10f10* self, HandleE10f10 a);
extern uint32_t FUN_14013f710(RefStr* s, void* p);
extern void FUN_1402f7bf0(RefStr* dst, RefStr* src);
extern void FUN_140e179e0(void* sub58, ArgsE10f10** ppArgs);

// src: PC_PDB_2019 0x140e10f10
void* fn_140e10f10(ObjE10f10* self, HandleE10f10 a) {
    RefStr s1;
    FUN_140dffd00(self, &s1, a);
    void* p = FUN_1403fe4f0(self, a);
    uint32_t id = FUN_14013f710(&s1, p);
    ArgsE10f10 args;
    FUN_1402f7bf0(&args.s, &s1);
    InnerF8* inner = self->innerF8;
    args.id = id;
    args.res = 0;
    args.fn = (void*)&DAT_140e16200;
    if (inner) {
        ArgsE10f10* pArgs = &args;
        ScopedReadLock guard(&inner->lock78);
        FUN_140e179e0(inner->sub58, &pArgs);
    }
    return args.res;
}
}   // namespace f4m_140e10f10
