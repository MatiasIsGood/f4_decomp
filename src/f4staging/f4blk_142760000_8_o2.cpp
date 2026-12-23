// src/f4staging/f4blk_142760000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x142768000
#pragma push_macro("ENGINE_LOCKS_H")
namespace f4m_142768000 {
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

namespace BSScript { namespace Internal { struct FunctionMessage; } }

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& message) = 0;
    virtual bool TryPush(const T& message) = 0;
    virtual bool Pop(T& message) = 0;
    virtual bool TryPop(T& message) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    bool Push(const T& message);
    bool TryPush(const T& message);
    bool Pop(T& message);
    bool TryPop(T& message);
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    uint32_t queueLock;
};

template <class T>
bool BSTCommonMessageQueue<T>::Push(const T& message)
{
    LockWord(queueLock);
    bool pushed = DoTryPush(message);
    UnlockWord(queueLock);
    return pushed;
}

// src: PC_PDB_2019 0x142768000
template bool BSTCommonMessageQueue<BSScript::Internal::FunctionMessage>::Push(const BSScript::Internal::FunctionMessage& message);
}   // namespace f4m_142768000
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x142768050
namespace f4m_142768050 {
void FUN_14276c7f0();

void FUN_142768050(void)
{
    FUN_14276c7f0();
    return;
}
}   // namespace f4m_142768050

// @f4 0x142768190
namespace f4m_142768190 {
struct BTreeNode_142768190
{
    uint64_t keys[6];
    BTreeNode_142768190* children[7];
    uint32_t count;
};

struct BTreeSet_142768190
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode_142768190* root;
};
bool FUN_142768190(BTreeSet_142768190* set, const uint64_t& key)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode_142768190* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == key)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_142768190

// @f4 0x142768290
namespace f4m_142768290 {
struct Array_142768290 {
    char pad00[0xc];
    uint32_t end;    // 0C
    uint32_t begin;  // 10

    uint32_t Count() const { return end - begin; }
};
struct Pair_142768290 {
    Array_142768290* first;
    Array_142768290* second;
};

// True when either array is missing or empty.
bool FUN_142768290(Pair_142768290* pair)
{
    Array_142768290* first = pair->first;
    if (!first || !first->Count()) {
        return true;
    }
    Array_142768290* second = pair->second;
    if (!second || !second->Count()) {
        return true;
    }
    return false;
}
}   // namespace f4m_142768290

// @f4 0x1427682c0
namespace f4m_1427682c0 {
// src: reasoned - tests an indexed bit in a 64-bit flag word.
bool IsWideFlagSet(const unsigned __int64* flags, unsigned int index)
{
    return (*flags & (1ULL << index)) != 0;
}
}   // namespace f4m_1427682c0

// @f4 0x1427682d0
namespace f4m_1427682d0 {
// src: reasoned - tests whether any flag bits above the lowest three are set.
bool HasHigherFlagBits(const unsigned int* flags)
{
    return (*flags & ~7u) > 0u;
}
}   // namespace f4m_1427682d0

// @f4 0x1427682e0
namespace f4m_1427682e0 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_1427682e0
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool FUN_1427682e0() const;
};

// True when the two values differ (their difference is not zero).
bool Counter_1427682e0::FUN_1427682e0() const
{
	return m_first - m_second != 0;
}
}   // namespace f4m_1427682e0

// @f4 0x1427682f0
namespace f4m_1427682f0 {
// src: REASONED returns bit one of the referenced 32-bit value.
uint32_t GetSecondBitFromDword(const uint32_t* value) {
    return (*value >> 1) & 1u;
}
}   // namespace f4m_1427682f0

// @f4 0x142768300
namespace f4m_142768300 {
struct Object_142768300
{
    char pad00[0x84];
    uint32_t state;                 // 0x84

    bool FUN_142768300() const;
};

bool Object_142768300::FUN_142768300() const
{
    return state - 1 <= 1;
}
}   // namespace f4m_142768300

// @f4 0x142768310
namespace f4m_142768310 {
void* FUN_142768310(void* object)
{
    return object;
}
}   // namespace f4m_142768310

// @f4 0x142768320
namespace f4m_142768320 {
// Returns the object it is given.
void* FUN_142768320(void* object)
{
    return object;
}
}   // namespace f4m_142768320

// @f4 0x142768330
namespace f4m_142768330 {
// Returns its argument unchanged.
void* FUN_142768330(void* object)
{
    return object;
}
}   // namespace f4m_142768330

// @f4 0x142768340
namespace f4m_142768340 {
// Returns its argument unchanged.
void* FUN_142768340(void* object)
{
    return object;
}
}   // namespace f4m_142768340

// @f4 0x142768350
namespace f4m_142768350 {
struct Obj;

Obj* FUN_142768350(Obj* self)
{
    return self;
}
}   // namespace f4m_142768350

// @f4 0x142768360
namespace f4m_142768360 {
// Returns the pointer it is given (identity).
void* FUN_142768360(void* object)
{
    return object;
}
}   // namespace f4m_142768360

// @f4 0x142768370
namespace f4m_142768370 {
// Returns its argument unchanged.
void* FUN_142768370(void* object)
{
    return object;
}
}   // namespace f4m_142768370

// @f4 0x142768380
namespace f4m_142768380 {
// Returns the object it is given.
void* FUN_142768380(void* object)
{
    return object;
}
}   // namespace f4m_142768380

// @f4 0x142768390
namespace f4m_142768390 {
// Returns its argument unchanged.
void* FUN_142768390(void* object)
{
    return object;
}
}   // namespace f4m_142768390

// @f4 0x1427683a0
namespace f4m_1427683a0 {
// Returns its argument unchanged.
void* FUN_1427683a0(void* object)
{
    return object;
}
}   // namespace f4m_1427683a0

// @f4 0x1427683b0
namespace f4m_1427683b0 {
// Returns its argument unchanged.
void* FUN_1427683b0(void* object)
{
    return object;
}
}   // namespace f4m_1427683b0

// @f4 0x1427683c0
namespace f4m_1427683c0 {
// Returns its argument unchanged.
void* FUN_1427683c0(void* object)
{
    return object;
}
}   // namespace f4m_1427683c0

// @f4 0x1427683d0
namespace f4m_1427683d0 {
// FUN_1427683d0: hands its argument back unchanged.
void* FUN_1427683d0(void* self)
{
    return self;
}
}   // namespace f4m_1427683d0

// @f4 0x1427683e0
namespace f4m_1427683e0 {
// FUN_1427683e0: hands its argument back unchanged.
void* FUN_1427683e0(void* self)
{
    return self;
}
}   // namespace f4m_1427683e0

// @f4 0x1427683f0
namespace f4m_1427683f0 {
struct Obj;

Obj* FUN_1427683f0(Obj* self)
{
    return self;
}
}   // namespace f4m_1427683f0

// @f4 0x142768400
namespace f4m_142768400 {
// Returns its argument unchanged.
void* FUN_142768400(void* object)
{
    return object;
}
}   // namespace f4m_142768400

// @f4 0x142768410
namespace f4m_142768410 {
// FUN_142768410: hands its argument back unchanged.
void* FUN_142768410(void* self)
{
    return self;
}
}   // namespace f4m_142768410

// @f4 0x142768420
namespace f4m_142768420 {
// FUN_142768420: hands its argument back unchanged.
void* FUN_142768420(void* self)
{
    return self;
}
}   // namespace f4m_142768420

// @f4 0x142768430
namespace f4m_142768430 {
// FUN_142768430: hands its argument back unchanged.
void* FUN_142768430(void* self)
{
    return self;
}
}   // namespace f4m_142768430

// @f4 0x142768440
namespace f4m_142768440 {
struct Object_142768440
{
    void* FUN_142768440(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_142768440::FUN_142768440(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_142768440

// @f4 0x142768450
namespace f4m_142768450 {
struct S142768450 { int value00; };
int FUN_142768450(S142768450* self) { return self->value00 & 1; }
}   // namespace f4m_142768450

// @f4 0x142768460
namespace f4m_142768460 {
bool FUN_142768460(const void* self)
{
    return (*reinterpret_cast<const uint64_t*>(static_cast<const unsigned char*>(self) + 0x18) & 0xfffffffffffffffeULL) != 0;
}
}   // namespace f4m_142768460

// @f4 0x142768470
namespace f4m_142768470 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    int unk10;
};

int FUN_142768470(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_142768470

// @f4 0x142768480
namespace f4m_142768480 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* FUN_142768480(Obj* self) { return self->m_value; }
}   // namespace f4m_142768480

// @f4 0x142768490
namespace f4m_142768490 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t FUN_142768490(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) & 0xfffffffffffffffe;
}
}   // namespace f4m_142768490

// @f4 0x1427684a0
namespace f4m_1427684a0 {
void* FUN_1427684a0(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_1427684a0

// @f4 0x1427684b0
namespace f4m_1427684b0 {
void* FUN_1427684b0(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_1427684b0

// @f4 0x1427684c0
namespace f4m_1427684c0 {
struct Object_1427684c0
{
    void* FUN_1427684c0(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_1427684c0::FUN_1427684c0(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_1427684c0

// @f4 0x1427684d0
namespace f4m_1427684d0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1427684d0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1427684d0

// @f4 0x1427684e0
namespace f4m_1427684e0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1427684e0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1427684e0

// @f4 0x1427684f0
namespace f4m_1427684f0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1427684f0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1427684f0

// @f4 0x142768500
namespace f4m_142768500 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_142768500(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142768500

// @f4 0x142768510
namespace f4m_142768510 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_142768510(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142768510

// @f4 0x142768520
namespace f4m_142768520 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_142768520(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142768520

// @f4 0x142768530
namespace f4m_142768530 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_142768530(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142768530

// @f4 0x142768540
namespace f4m_142768540 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int unk38;
};

int FUN_142768540(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_142768540

// @f4 0x142768550
namespace f4m_142768550 {
// Stand-in for the owner class until include/ defines it.
struct Owner_142768550 {
    int value;
};

// Returns the object's value field.
int FUN_142768550(Owner_142768550* self) { return self->value; }
}   // namespace f4m_142768550

// @f4 0x142768560
namespace f4m_142768560 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142768560(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142768560

// @f4 0x142768570
namespace f4m_142768570 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142768570(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142768570

// @f4 0x142768580
namespace f4m_142768580 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142768580(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142768580

// @f4 0x142768590
namespace f4m_142768590 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142768590(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142768590

// @f4 0x1427685a0
namespace f4m_1427685a0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1427685a0(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1427685a0

// @f4 0x1427685b0
namespace f4m_1427685b0 {
struct Object_1427685b0
{
    uint32_t FUN_1427685b0() const;

    uint8_t unk00[0x4];
    uint32_t total; // 0x04
    uint32_t used; // 0x08
};

// The difference of the two counts.
uint32_t Object_1427685b0::FUN_1427685b0() const
{
    return total - used;
}
}   // namespace f4m_1427685b0

// @f4 0x1427685c0
namespace f4m_1427685c0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1427685c0(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1427685c0

// @f4 0x1427685d0
namespace f4m_1427685d0 {
struct Obj {
    char m_pad_0x0[0x84];
    int m_value;
};

int FUN_1427685d0(Obj* self) { return self->m_value; }
}   // namespace f4m_1427685d0

// @f4 0x1427685e0
namespace f4m_1427685e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    int unk68;
};

int FUN_1427685e0(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_1427685e0

// @f4 0x1427685f0
namespace f4m_1427685f0 {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

uint32_t FUN_1427685f0(Object* self)
{
    return self->unk14;
}
}   // namespace f4m_1427685f0

// @f4 0x142768600
namespace f4m_142768600 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int FUN_142768600(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_142768600

// @f4 0x142768610
namespace f4m_142768610 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int FUN_142768610(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_142768610

// @f4 0x142768620
namespace f4m_142768620 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int FUN_142768620(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_142768620

// @f4 0x142768630
namespace f4m_142768630 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int FUN_142768630(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_142768630

// @f4 0x142768640
namespace f4m_142768640 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_142768640(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_142768640

// @f4 0x142768650
namespace f4m_142768650 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

unsigned int FUN_142768650(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_142768650

// @f4 0x142768660
namespace f4m_142768660 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int FUN_142768660(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_142768660

// @f4 0x142768670
namespace f4m_142768670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

unsigned int FUN_142768670(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_142768670

// @f4 0x142768680
namespace f4m_142768680 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int FUN_142768680(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_142768680

// @f4 0x142768690
namespace f4m_142768690 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_142768690(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_142768690

// @f4 0x1427686a0
namespace f4m_1427686a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int FUN_1427686a0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1427686a0

// @f4 0x1427686b0
namespace f4m_1427686b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_1427686b0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1427686b0

// @f4 0x1427686c0
namespace f4m_1427686c0 {
extern char DAT_1438beca4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1427686c0() const;
};

const void* BGSProcedureRangeExecState::FUN_1427686c0() const
{
    return &DAT_1438beca4;
}
}   // namespace f4m_1427686c0

// @f4 0x1427686d0
namespace f4m_1427686d0 {
extern char DAT_1438bec94;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1427686d0() const;
};

const void* BGSProcedureRangeExecState::FUN_1427686d0() const
{
    return &DAT_1438bec94;
}
}   // namespace f4m_1427686d0

// @f4 0x1427686e0
namespace f4m_1427686e0 {
extern char DAT_1438bec9c;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1427686e0() const;
};

const void* BGSProcedureRangeExecState::FUN_1427686e0() const
{
    return &DAT_1438bec9c;
}
}   // namespace f4m_1427686e0

// @f4 0x1427686f0
namespace f4m_1427686f0 {
extern char DAT_1438becc0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1427686f0() const;
};

const void* BGSProcedureRangeExecState::FUN_1427686f0() const
{
    return &DAT_1438becc0;
}
}   // namespace f4m_1427686f0

// @f4 0x142768700
namespace f4m_142768700 {
extern char DAT_1438beca0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142768700() const;
};

const void* BGSProcedureRangeExecState::FUN_142768700() const
{
    return &DAT_1438beca0;
}
}   // namespace f4m_142768700

// @f4 0x142768710
namespace f4m_142768710 {
extern char DAT_1438bec98;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142768710() const;
};

const void* BGSProcedureRangeExecState::FUN_142768710() const
{
    return &DAT_1438bec98;
}
}   // namespace f4m_142768710

// @f4 0x142768720
namespace f4m_142768720 {
extern char DAT_1438becb8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142768720() const;
};

const void* BGSProcedureRangeExecState::FUN_142768720() const
{
    return &DAT_1438becb8;
}
}   // namespace f4m_142768720

// @f4 0x142768730
namespace f4m_142768730 {
extern char DAT_1438beca8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142768730() const;
};

const void* BGSProcedureRangeExecState::FUN_142768730() const
{
    return &DAT_1438beca8;
}
}   // namespace f4m_142768730

// @f4 0x142768740
namespace f4m_142768740 {
extern char DAT_1438becbc;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142768740() const;
};

const void* BGSProcedureRangeExecState::FUN_142768740() const
{
    return &DAT_1438becbc;
}
}   // namespace f4m_142768740

// @f4 0x142768750
namespace f4m_142768750 {
extern char DAT_1438becac;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142768750() const;
};

const void* BGSProcedureRangeExecState::FUN_142768750() const
{
    return &DAT_1438becac;
}
}   // namespace f4m_142768750

// @f4 0x142768760
namespace f4m_142768760 {
extern char DAT_1438becb4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142768760() const;
};

const void* BGSProcedureRangeExecState::FUN_142768760() const
{
    return &DAT_1438becb4;
}
}   // namespace f4m_142768760

// @f4 0x142768770
namespace f4m_142768770 {
extern char DAT_1438becb0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142768770() const;
};

const void* BGSProcedureRangeExecState::FUN_142768770() const
{
    return &DAT_1438becb0;
}
}   // namespace f4m_142768770

// @f4 0x142768780
namespace f4m_142768780 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768780(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768780

// @f4 0x142768790
namespace f4m_142768790 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768790(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768790

// @f4 0x1427687a0
namespace f4m_1427687a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427687a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427687a0

// @f4 0x1427687b0
namespace f4m_1427687b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427687b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427687b0

// @f4 0x1427687c0
namespace f4m_1427687c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427687c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427687c0

// @f4 0x1427687d0
namespace f4m_1427687d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427687d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427687d0

// @f4 0x1427687e0
namespace f4m_1427687e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427687e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427687e0

// @f4 0x1427687f0
namespace f4m_1427687f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427687f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427687f0

// @f4 0x142768800
namespace f4m_142768800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768800(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768800

// @f4 0x142768810
namespace f4m_142768810 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768810(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768810

// @f4 0x142768820
namespace f4m_142768820 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768820(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768820

// @f4 0x142768830
namespace f4m_142768830 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768830(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768830

// @f4 0x142768840
namespace f4m_142768840 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768840(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768840

// @f4 0x142768850
namespace f4m_142768850 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768850(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768850

// @f4 0x142768860
namespace f4m_142768860 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768860(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768860

// @f4 0x142768870
namespace f4m_142768870 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768870(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768870

// @f4 0x142768880
namespace f4m_142768880 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768880(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768880

// @f4 0x142768890
namespace f4m_142768890 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142768890(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768890

// @f4 0x1427688a0
namespace f4m_1427688a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427688a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427688a0

// @f4 0x1427688b0
namespace f4m_1427688b0 {
void* FUN_1427688b0(void* self) {
    return self;
}
}   // namespace f4m_1427688b0

// @f4 0x1427688c0
namespace f4m_1427688c0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_1427688c0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_1427688c0

// @f4 0x142768a70
namespace f4m_142768a70 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_142768a70(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_142768a70

// @f4 0x142768c20
namespace f4m_142768c20 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_142768c20
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_142768c20* next;
};

struct Table_FUN_142768c20
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_142768c20* entries;
};

void FUN_14276ad20(Table_FUN_142768c20* table, Entry_FUN_142768c20* entries, unsigned int hash, Entry_FUN_142768c20* source);

void FUN_142768c20(Table_FUN_142768c20* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_142768c20* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_142768c20* entries = (Entry_FUN_142768c20*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_142768c20), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_142768c20* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_14276ad20(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_142768c20

// @f4 0x142768d30
namespace f4m_142768d30 {
struct Entry_142768d30 {
    uint32_t key;
    uint8_t pad_key[12];
    Entry_142768d30* next;
};

extern "C" Entry_142768d30* FUN_141b13f70(void* alloc, size_t size, size_t align);
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void FUN_14276ae70(void* table, Entry_142768d30* entries, uint32_t hash, Entry_142768d30* src);
extern "C" void FUN_141b14580(void* alloc, void* ptr);

struct ScatterTable_142768d30 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_142768d30* entries;
    void Rehash();
};

static inline Entry_142768d30* AllocEntries_142768d30(void* alloc, uint32_t n) {
    return FUN_141b13f70(alloc, sizeof(Entry_142768d30) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_142768d30::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_142768d30* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_142768d30* newEntries = AllocEntries_142768d30(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_142768d30* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_142768d30* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                FUN_141b107a0(&h, cur->key, 0);
                FUN_14276ae70(this, entries, h, cur);
            }
            ++cur;
        }
        FUN_141b14580(alloc, oldEntries);
    }
}
}   // namespace f4m_142768d30

// @f4 0x142768e00
namespace f4m_142768e00 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_14276afc0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142768e00(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_14276afc0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142768e00

// @f4 0x142768f10
namespace f4m_142768f10 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_14276b110(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142768f10(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_14276b110(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142768f10
