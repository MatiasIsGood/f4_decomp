// BSSpinLock.h: the engine's recursive spin lock (standards Q5: use this, do not redefine it).
// src: PC_PDB_2019 (class BSSpinLock, 8 bytes: the owning thread's id, then the lock count, which is volatile).
// Field names: the PDB calls them OwningThread and uiLockCount; the tree's names are kept until a rename pass.
//
// Lock the way the game does: lock.Lock(), then lock.Unlock(). Unlock is inline in the
// game (it is written out in most callers); Lock, TryLock, IsLockedByUs and Wait are called.
// Constructor (12 Dec 2026, RedWatchWanderer, 0x141ce81c0): the game's inline BSSpinLock() zeroes both fields from its
// initializer list. It is opt-in, because a declared constructor changes the construction of every class that holds a
// lock: write #define BSSPINLOCK_SPECIAL_MEMBERS before the first #include.
#pragma once
#include "f4_common.h"
#include <intrin.h>
#if defined(BSSPINLOCK_INLINE_LOCK)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);   // kernel32, as <windows.h> declares them
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
#endif

struct BSSpinLock {
#if defined(BSSPINLOCK_SPECIAL_MEMBERS)
    BSSpinLock() : owningThread(0), lockCount(0) {}
#endif
#if defined(BSSPINLOCK_INLINE_LOCK)
    // opt-in (17 Dec 2026, chaosen3; shape of 18 Dec 2026, chaosen3 and #900350): Lock inline, for units the game built
    // with Lock inlined (TES::FinishLoadGame 0x1400fc840). Write #define BSSPINLOCK_INLINE_LOCK before the first #include;
    // without it Lock is called out of line as before. The wait is a one-member object with two Sleep calls: that shape
    // compiles to the kept copy 0x1400244d0 and to the game's inlined copies; a sleep time picked in a variable and passed
    // to one Sleep call matches the kept copy only. The object's real name is not known (the PDB's line map for
    // bscore/bsspinlock.h lines 87-105 fits this shape).
    struct SpinWait {
        SpinWait() : count(0) {}
        void operator()() {
            if (count < 10000) {
                ++count;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        uint32_t count;
    };
    void Lock(const char* id = 0) {
        const unsigned long currentThread = GetCurrentThreadId();
        if (owningThread == currentThread) {
            _InterlockedIncrement(reinterpret_cast<volatile long*>(&lockCount));
        } else {
            SpinWait wait;
            while (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&lockCount), 1, 0) != 0) {
                wait();
            }
            owningThread = static_cast<uint32_t>(currentThread);
            _mm_mfence();
        }
    }
#else
    void Lock(const char* id = 0);                   // 0x1400244d0
#endif
    bool TryLock();                                  // 0x1407e61b0
    bool IsLockedByUs() const;                       // 0x140876e70
    void Wait();                                     // 0x1403dea80

    // 0x140026aa0 where the compiler did not inline it.
    void Unlock() {
        const uint32_t count = lockCount;
        const uint32_t remaining = count - 1;
        if (remaining == 0) {
            owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&lockCount), static_cast<long>(remaining), static_cast<long>(count));
        } else {
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&lockCount));
        }
    }

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSAutoLock: the engine's scoped lock guard.  src: PC_PDB_2019 (class BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>,
// 8 bytes: pLock; base BSAutoLockDefaultPolicy<BSSpinLock>, empty). The constructor from a pointer locks only a non-null
// lock (0x14016eee0); the destructor unlocks only a non-null lock (0x14001fb50); the reference form is 0x14001e9b0.
template <class T>
struct BSAutoLockDefaultPolicy {
    static void Lock(T& lock) { lock.Lock(); }
    static void Unlock(T& lock) { lock.Unlock(); }
};

template <class T, template <class> class Policy = BSAutoLockDefaultPolicy>
class BSAutoLock : public Policy<T> {
public:
    explicit BSAutoLock(T& lock) : pLock(&lock) { Policy<T>::Lock(*pLock); }
    explicit BSAutoLock(T* lock) : pLock(lock) { if (pLock) Policy<T>::Lock(*pLock); }
    ~BSAutoLock() { if (pLock) Policy<T>::Unlock(*pLock); }

    T* pLock;
};
