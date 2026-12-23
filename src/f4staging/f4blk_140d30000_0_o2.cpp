// src/f4staging/f4blk_140d30000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d30030
namespace f4m_140d30030 {
// Returns zero.
int FUN_140d30030() { return 0; }
}   // namespace f4m_140d30030

// @f4 0x140d30040
namespace f4m_140d30040 {
// Returns zero.
int FUN_140d30040() { return 0; }
}   // namespace f4m_140d30040

// @f4 0x140d30050
namespace f4m_140d30050 {
// Returns zero.
int FUN_140d30050() { return 0; }
}   // namespace f4m_140d30050

// @f4 0x140d30060
namespace f4m_140d30060 {
// Returns zero.
int FUN_140d30060() { return 0; }
}   // namespace f4m_140d30060

// @f4 0x140d30070
namespace f4m_140d30070 {
// Returns zero.
int FUN_140d30070() { return 0; }
}   // namespace f4m_140d30070

// @f4 0x140d30080
namespace f4m_140d30080 {
// Returns zero.
int FUN_140d30080() { return 0; }
}   // namespace f4m_140d30080

// @f4 0x140d30090
namespace f4m_140d30090 {
// Returns zero.
int FUN_140d30090() { return 0; }
}   // namespace f4m_140d30090

// @f4 0x140d300a0
namespace f4m_140d300a0 {
// Returns zero.
int FUN_140d300a0() { return 0; }
}   // namespace f4m_140d300a0

// @f4 0x140d300b0
namespace f4m_140d300b0 {
struct BufferState_140d300b0
{
    uint8_t unk00000[0xa080];
    uint32_t readPos;          
    uint8_t unk0a084[0xa180 - 0xa084];
    uint32_t writePos;         
    uint8_t unk0a184[0x124b8 - 0xa184];
    uint32_t totalWritten;     
};

struct Positions_140d300b0
{
    int write;                  
    int read;                   
};

uint32_t FUN_140d300b0(BufferState_140d300b0* state)
{
    Positions_140d300b0 positions = { state->writePos, state->readPos };
    int read = positions.read & 0xfff;
    int write = positions.write & 0xfff;
    int delta;
    if (write >= read)
        delta = write - read;
    else
        delta = write - read + 0x1000;
    return state->totalWritten + delta;
}
}   // namespace f4m_140d300b0

// @f4 0x140d300f0
namespace f4m_140d300f0 {
struct Queue {
    uint8_t pad00[0xc080];
    volatile int32_t read;
    uint8_t padC084[0xfc];
    volatile int32_t write;
    uint8_t padC184[0x8334];
    int32_t count;
};

extern "C" int32_t FUN_140d300f0(const Queue* self) {
    int32_t w = self->write;
    int32_t r = self->read;
    int32_t ri = r & 0xfff;
    int32_t wi = w & 0xfff;
    int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x1000);
    return self->count + d;
}
}   // namespace f4m_140d300f0

// @f4 0x140d30130
namespace f4m_140d30130 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_140d30130() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::FUN_140d30130() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d30130

// @f4 0x140d30160
namespace f4m_140d30160 {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x300];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x534];
    volatile int32_t base; // 0x5b8
};

int32_t FUN_140d30160(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 0x3f;
    int32_t h = hv & 0x3f;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t  + 0x40;
    return q->base + d;
}
}   // namespace f4m_140d30160

// @f4 0x140d30190
namespace f4m_140d30190 {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x100];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x3b4];
    volatile int32_t base; // 0x5b8
};

int32_t FUN_140d30190(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 7;
    int32_t h = hv & 7;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t + 8;
    return q->base + d;
}
}   // namespace f4m_140d30190

// @f4 0x140d301c0
namespace f4m_140d301c0 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x500];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_140d301c0() const;
};

int Owner::FUN_140d301c0() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d301c0

// @f4 0x140d301f0
namespace f4m_140d301f0 {
// Fixed ring of 4096 pending entries; the three cursors sit on their own cache lines.
struct PendingRing
{
    void* slots[0x1000];
    volatile uint32_t readIndex;
    uint8_t pad8004[0x7c];
    volatile uint32_t reserveIndex;
    uint8_t pad8084[0x7c];
    volatile uint32_t writeIndex;
    uint8_t pad8104[0x7c];
};

// Block-linked overflow queue used once the ring is full.
struct OverflowQueue
{
    void* allocator;
    void* head;
    void* tailLink;
    void* tail;
    void* freeBlocks;
    void* writePos;
    uint32_t count;
};

struct PendingQueue
{
    uint8_t unk0000[0x2000];
    PendingRing ring;
    uint8_t unka180[0x8280];
    BSSpinLock overflowLock;
    OverflowQueue overflow;

    int GetRingCount() const
    {
        int write = static_cast<int>(ring.writeIndex & 0xfff);
        int read = static_cast<int>(ring.readIndex & 0xfff);
        if (write >= read)
            return write - read;
        return write - read + 0x1000;
    }

    int FUN_140d301f0() const;
};

// Number of queued entries: those in the ring plus those in the overflow queue.
int PendingQueue::FUN_140d301f0() const
{
    return overflow.count + GetRingCount();
}
}   // namespace f4m_140d301f0

// @f4 0x140d30230
namespace f4m_140d30230 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_140d30230() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::FUN_140d30230() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d30230

// @f4 0x140d30260
namespace f4m_140d30260 {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int FUN_140d30260(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace f4m_140d30260

// @f4 0x140d30290
namespace f4m_140d30290 {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int FUN_140d30290(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace f4m_140d30290

// @f4 0x140d302c0
namespace f4m_140d302c0 {
// QueueWithOverflow<NiPointer<BSTempEffect>,16> layout from the 1.10.155 PDB.
// src: PDB 1.10.155
struct TempEffectQueue
{
	char pad0[0x180];
	volatile int uiQueueStart;
	char pad1[0xfc];
	volatile int uiQueueEnd;
	char pad2[0x434];
	int overflowSize;
};

// src: PDB 1.10.155  QueueWithOverflow<NiPointer<BSTempEffect>,16>::ItemCount
int FUN_140d302c0(TempEffectQueue* pQueue)
{
	int endRaw = pQueue->uiQueueEnd;
	int start = pQueue->uiQueueStart & 0x1f;
	int end = endRaw & 0x1f;
	int count;
	if (end >= start)
	{
		count = end - start;
	}
	else
	{
		count = end - start + 32;
	}
	int overflowSize = pQueue->overflowSize;
	return count + overflowSize;
}
}   // namespace f4m_140d302c0

// @f4 0x140d302f0
namespace f4m_140d302f0 {
// src: reasoned name — 12-bit ring window start
int FUN_140d302f0(void* self)
{
    struct Counters
    {
        int tail;
        int head;
    };
    Counters c = { *(int*)((char*)self + 0xc100), *(int*)((char*)self + 0xc000) };
    c.head &= 0xfff;
    c.tail &= 0xfff;
    int count = (c.tail >= c.head) ? c.tail - c.head : c.tail - c.head + 0x1000;
    return *(int*)((char*)self + 0x14438) + count;
}
}   // namespace f4m_140d302f0

// @f4 0x140d30330
namespace f4m_140d30330 {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int FUN_140d30330(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace f4m_140d30330

// @f4 0x140d30360
namespace f4m_140d30360 {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name (sibling of 0x140d30330, same code)
int FUN_140d30360(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace f4m_140d30360

// @f4 0x140d30390
namespace f4m_140d30390 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a73d38;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_140d30390() {
    if (DAT_145a73d38) {
        DAT_145a73d38->Destroy(false);
        DAT_145a73d38 = nullptr;
    }
}
}   // namespace f4m_140d30390

// @f4 0x140d303c0
namespace f4m_140d303c0 {
// CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d20) {
        g_145a73d20->~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d20 = nullptr;
    }
}
}   // namespace f4m_140d303c0

// @f4 0x140d303f0
namespace f4m_140d303f0 {
// CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d28;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d28) {
        g_145a73d28->~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d28 = nullptr;
    }
}
}   // namespace f4m_140d303f0

// @f4 0x140d30420
namespace f4m_140d30420 {
// CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d40) {
        g_145a73d40->~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d40 = nullptr;
    }
}
}   // namespace f4m_140d30420

// @f4 0x140d30450
namespace f4m_140d30450 {
// CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d58;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d58) {
        g_145a73d58->~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d58 = nullptr;
    }
}
}   // namespace f4m_140d30450

// @f4 0x140d30480
namespace f4m_140d30480 {
// CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* g_145a73d68;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d68) {
        g_145a73d68->~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        g_145a73d68 = nullptr;
    }
}
}   // namespace f4m_140d30480

// @f4 0x140d304b0
namespace f4m_140d304b0 {
// CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d60;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d60) {
        g_145a73d60->~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d60 = nullptr;
    }
}
}   // namespace f4m_140d304b0

// @f4 0x140d304e0
namespace f4m_140d304e0 {
// CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d50;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d50) {
        g_145a73d50->~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d50 = nullptr;
    }
}
}   // namespace f4m_140d304e0

// @f4 0x140d30510
namespace f4m_140d30510 {
// CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* g_145a73d30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d30) {
        g_145a73d30->~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        g_145a73d30 = nullptr;
    }
}
}   // namespace f4m_140d30510

// @f4 0x140d30540
namespace f4m_140d30540 {
// CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy* g_145a73d48;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (g_145a73d48) {
        g_145a73d48->~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d48 = nullptr;
    }
}
}   // namespace f4m_140d30540

// @f4 0x140d30570
namespace f4m_140d30570 {
// `anonymous_namespace'::DDQueueCollection: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_DDQueueCollection {
public:
    virtual ~Anonymous_namespace_DDQueueCollection();
};

extern Anonymous_namespace_DDQueueCollection* g_145a73d18;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_DDQueueCollectionSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_DDQueueCollectionSDM::KillSDM()
{
    if (g_145a73d18) {
        g_145a73d18->~Anonymous_namespace_DDQueueCollection();
        g_145a73d18 = nullptr;
    }
}
}   // namespace f4m_140d30570

// @f4 0x140d305a0
namespace f4m_140d305a0 {
// CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d38) {
        g_145a73d38->~CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d38 = nullptr;
    }
}
}   // namespace f4m_140d305a0

// @f4 0x140d305d0
namespace f4m_140d305d0 {
// CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d20) {
        g_145a73d20->~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d20 = nullptr;
    }
}
}   // namespace f4m_140d305d0

// @f4 0x140d30600
namespace f4m_140d30600 {
// CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d28;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d28) {
        g_145a73d28->~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d28 = nullptr;
    }
}
}   // namespace f4m_140d30600

// @f4 0x140d30630
namespace f4m_140d30630 {
// CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d40) {
        g_145a73d40->~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d40 = nullptr;
    }
}
}   // namespace f4m_140d30630

// @f4 0x140d30660
namespace f4m_140d30660 {
// CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d58;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d58) {
        g_145a73d58->~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d58 = nullptr;
    }
}
}   // namespace f4m_140d30660

// @f4 0x140d30690
namespace f4m_140d30690 {
// CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* g_145a73d68;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d68) {
        g_145a73d68->~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        g_145a73d68 = nullptr;
    }
}
}   // namespace f4m_140d30690

// @f4 0x140d306c0
namespace f4m_140d306c0 {
// CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d60;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d60) {
        g_145a73d60->~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d60 = nullptr;
    }
}
}   // namespace f4m_140d306c0

// @f4 0x140d306f0
namespace f4m_140d306f0 {
// CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145a73d50;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d50) {
        g_145a73d50->~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d50 = nullptr;
    }
}
}   // namespace f4m_140d306f0

// @f4 0x140d30720
namespace f4m_140d30720 {
// CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* g_145a73d30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d30) {
        g_145a73d30->~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        g_145a73d30 = nullptr;
    }
}
}   // namespace f4m_140d30720

// @f4 0x140d30750
namespace f4m_140d30750 {
// CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy* g_145a73d48;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145a73d48) {
        g_145a73d48->~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
        g_145a73d48 = nullptr;
    }
}
}   // namespace f4m_140d30750

// @f4 0x140d30780
namespace f4m_140d30780 {
// `anonymous_namespace'::DDQueueCollection: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_DDQueueCollection {
public:
    virtual ~Anonymous_namespace_DDQueueCollection();
};

extern Anonymous_namespace_DDQueueCollection* g_145a73d18;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::DDQueueCollection>>>
struct Anonymous_namespace_DDQueueCollectionSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_DDQueueCollectionSDMBase::KillSDM()
{
    if (g_145a73d18) {
        g_145a73d18->~Anonymous_namespace_DDQueueCollection();
        g_145a73d18 = nullptr;
    }
}
}   // namespace f4m_140d30780

// @f4 0x140d307b0
namespace f4m_140d307b0 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDeferredDeleter_QueueStatusEvent*));
}
}   // namespace f4m_140d307b0

// @f4 0x140d307e0
namespace f4m_140d307e0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140d307e0 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d307e0(DshRing_140d307e0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d307e0

// @f4 0x140d30890
namespace f4m_140d30890 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140d30890 {
    void* slots[64];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30890(DshRing_140d30890* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x3f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x3f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30890

// @f4 0x140d30940
namespace f4m_140d30940 {
// A lock-free ring of 8 pointers; each cursor sits on its own cache line.
struct PointerRing8 {
    void* slots[8];
    uint64_t pad40;
    uint64_t pad48;
    uint64_t pad50;
    uint64_t pad58;
    uint64_t pad60;
    uint64_t pad68;
    uint64_t pad70;
    uint64_t pad78;
    volatile long readCursor;
    uint32_t pad84;
    uint64_t pad88;
    uint64_t pad90;
    uint64_t pad98;
    uint64_t padA0;
    uint64_t padA8;
    uint64_t padB0;
    uint64_t padB8;
    uint64_t padC0;
    uint64_t padC8;
    uint64_t padD0;
    uint64_t padD8;
    uint64_t padE0;
    uint64_t padE8;
    uint64_t padF0;
    uint64_t padF8;
    volatile long releaseCursor;
    uint32_t pad104;
    uint64_t pad108;
    uint64_t pad110;
    uint64_t pad118;
    uint64_t pad120;
    uint64_t pad128;
    uint64_t pad130;
    uint64_t pad138;
    uint64_t pad140;
    uint64_t pad148;
    uint64_t pad150;
    uint64_t pad158;
    uint64_t pad160;
    uint64_t pad168;
    uint64_t pad170;
    uint64_t pad178;
    volatile long writeCursor;
};

// Takes the next pointer, or null when the ring is empty; then moves the release cursor past emptied slots.
void* FUN_140d30940(PointerRing8* ring) {
    long read = ring->readCursor;
    while (read != ring->writeCursor) {
        if (_InterlockedCompareExchange(&ring->readCursor, read + 1, read) == read) {
            void* item = ring->slots[read & 7];
            ring->slots[read & 7] = 0;
            long release = ring->releaseCursor;
            while (ring->slots[ring->releaseCursor & 7] == 0) {
                if (ring->releaseCursor == ring->readCursor) {
                    break;
                }
                if (_InterlockedCompareExchange(&ring->releaseCursor, release + 1, release) != release) {
                    break;
                }
                release = ring->releaseCursor;
            }
            return item;
        }
        read = ring->readCursor;
    }
    return 0;
}
}   // namespace f4m_140d30940

// @f4 0x140d309f0
namespace f4m_140d309f0 {
struct LockFreeQueue_140d309f0 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_140d309f0();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_140d309f0::FUN_140d309f0() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_140d309f0

// @f4 0x140d30ab0
namespace f4m_140d30ab0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140d30ab0 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30ab0(DshRing_140d30ab0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30ab0

// @f4 0x140d30b60
namespace f4m_140d30b60 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140d30b60 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30b60(DshRing_140d30b60* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30b60

// @f4 0x140d30c10
namespace f4m_140d30c10 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140d30c10 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30c10(RingQueue_140d30c10* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30c10

// @f4 0x140d30cc0
namespace f4m_140d30cc0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140d30cc0 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30cc0(RingQueue_140d30cc0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30cc0

// @f4 0x140d30d70
namespace f4m_140d30d70 {
struct LockFreeQueue_140d30d70 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_140d30d70();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_140d30d70::FUN_140d30d70() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_140d30d70

// @f4 0x140d30e30
namespace f4m_140d30e30 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140d30e30 {
    void* slots[32];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30e30(RingQueue_140d30e30* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x1f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x1f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30e30

// @f4 0x140d30ee0
namespace f4m_140d30ee0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140d30ee0 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30ee0(RingQueue_140d30ee0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30ee0

// @f4 0x140d30f90
namespace f4m_140d30f90 {
struct LFQueue_140d30f90 {
    void* slots[128];       // 0x000
    volatile uint32_t head;          // 0x400
    char pad404[0x7c];
    volatile uint32_t cleanup;       // 0x480
    char pad484[0x7c];
    volatile uint32_t limit;         // 0x500

    void* FUN_140d30f90();
};

void* LFQueue_140d30f90::FUN_140d30f90() {
    uint32_t index = head;
    while (index != limit) {
        if ((uint32_t)_InterlockedCompareExchange((long*)&head, index + 1, index) == index) {
            void* item = slots[index & 0x7f];
            slots[index & 0x7f] = 0;
            uint32_t c = cleanup;
            while (slots[cleanup & 0x7f] == 0) {
                if (cleanup == head)
                    break;
                if ((uint32_t)_InterlockedCompareExchange((long*)&cleanup, c + 1, c) != c)
                    break;
                c = cleanup;
            }
            return item;
        }
        index = head;
    }
    return 0;
}
}   // namespace f4m_140d30f90
