// src/f4staging/f4blk_140d30000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x140d33280
namespace f4m_140d33280 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class NiAVObject : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// QueueWithOverflow<NiPointer<NiAVObject>,64>: a fixed ring of N items that spills into a list.  src: modding community (Buffout 4
// PDB, name)
class Actor3DQueue {
public:
    // QueueWithOverflow<NiPointer<NiAVObject>,64>::Pop  // src: modding community (Buffout 4 PDB)
    bool FUN_140d321f0(NiPointer<NiAVObject>& item);
};

// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: modding community (Buffout 4 PDB)
class Actor3DCleanupQueue {
public:
    // Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community
    // (Buffout 4 PDB)
    bool CleanNextItem()
    {
        NiPointer<NiAVObject> item;
        return queue.FUN_140d321f0(item);
    }

    bool PumpQueue();

    uint8_t pad00[0x80];
    Actor3DQueue queue;
};

// Lets the next queued item go in memory context 86; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool Actor3DCleanupQueue::PumpQueue()
{
    MemoryContextScope context(86);
    return CleanNextItem() ? true : false;
}
}   // namespace f4m_140d33280

// @f4 0x140d33300
namespace f4m_140d33300 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

class QueuedItem
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : ptr(0) {}
	~BSTSmartPointer()
	{
		if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
			ptr->DeletingDestructor(1);
	}

	T* ptr;
};

struct ItemQueue
{
	bool FUN_140d319f0(BSTSmartPointer<QueuedItem>& a_out);  // try pop
};

// src: RTTI owner (CleanupQueue<AnimationQueuePolicy, ...>, virtual function slot 1) - pops and drops one item
class AnimationCleanupQueue
{
public:
	bool FUN_140d33300();

	uint8_t   unk00[0x80];
	ItemQueue queue;  // 80
};

bool AnimationCleanupQueue::FUN_140d33300()
{
	AllocContext context(115);
	bool popped;
	{
		BSTSmartPointer<QueuedItem> item;
		popped = queue.FUN_140d319f0(item);
	}
	context.Restore();
	return popped ? true : false;
}
}   // namespace f4m_140d33300

// @f4 0x140d33470
namespace f4m_140d33470 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class BSCloneReserver : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// A fixed ring of N items that spills into a list when full.  src: PC_PDB_2019 (class name)
template <class T, uint32_t N>
class QueueWithOverflow {
public:
    // QueueWithOverflow<NiPointer<BSCloneReserver>, 64>::Pop  // src: PC_PDB_2019 0x140d31d40
    bool Pop(T& item);
};

// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: PC_PDB_2019 (class name; the policy classes are in an unnamed namespace)
class CloneReserverCleanupQueue {
public:
    // Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community
    // (Buffout 4 PDB)
    bool CleanNextItem()
    {
        NiPointer<BSCloneReserver> item;
        return queue.Pop(item);
    }

    bool PumpQueue();

    uint8_t pad00[0x80];
    QueueWithOverflow<NiPointer<BSCloneReserver>, 64> queue;
};

// Lets the next queued item go in memory context 86; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool CloneReserverCleanupQueue::PumpQueue()
{
    MemoryContextScope context(86);
    return CleanNextItem() ? true : false;
}
}   // namespace f4m_140d33470

// @f4 0x140d33540
namespace f4m_140d33540 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>: a queue of objects released a few at a time.  src: modding community (Buffout 4 PDB)
class MuzzleFlashCleanupQueue {
public:
    bool PumpQueue();

    // CleanupQueue::CleanNextItem  // src: modding community (Buffout 4 PDB)
    bool FUN_140d2ce40();
};

// Releases the next queued item in memory context 86; returns whether there was one.  src: modding community
// (Buffout 4 PDB)
bool MuzzleFlashCleanupQueue::PumpQueue()
{
    MemoryContextScope context(86);
    return FUN_140d2ce40() ? true : false;
}
}   // namespace f4m_140d33540

// @f4 0x140d33590
namespace f4m_140d33590 {
// addr: 0x140d33590
// src: public symbols, PC_PDB_2019 0x140d33590
// CleanupQueue<QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140d33590
{
    explicit ScopedMemoryContext_140d33590(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d33590() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class QueuedFile_140d33590
{
public:
    virtual void* DeleteThis(unsigned int flags);
    char pad[0x28];
    volatile long m_uiRefCount;
};

inline long AtomicDecrement_140d33590(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer_140d33590
{
public:
    NiPointer_140d33590() throw() : m_pObject(0) {}
    ~NiPointer_140d33590() throw()
    {
        if (m_pObject && AtomicDecrement_140d33590(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis(1);
    }
    T* m_pObject;
};

struct Queue_140d33590 { char data[0xf00]; };
bool FUN_140d32380(Queue_140d33590* q, NiPointer_140d33590<QueuedFile_140d33590>& out) throw();

struct CleanupQueue_140d33590
{
    char pad[0x80];
    Queue_140d33590 ItemQueue;

    // Pops one queued entry; the entry is released when it leaves scope.
    bool PopItem()
    {
        NiPointer_140d33590<QueuedFile_140d33590> item;
        return FUN_140d32380(&ItemQueue, item);
    }

    bool FUN_140d33590();
};

bool CleanupQueue_140d33590::FUN_140d33590()
{
    ScopedMemoryContext_140d33590 scope(0x56);
    if (PopItem())
        return true;
    return false;
}
}   // namespace f4m_140d33590

// @f4 0x140d33690
namespace f4m_140d33690 {
// src: PC_PDB_2019 0x140d33690

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) {
            unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_pObject->m_uiRefCount));
            if (!uiCount)
                m_pObject->Release();
        }
    }

    T* m_pObject;
};

class BSTempEffect : public NiRefObject {
public:
    void Release() { DeleteThis(); }
};

// A fixed queue of 16 items with an overflow array.
template <class T, int N>
class QueueWithOverflow {
public:
    bool FUN_140d31ed0(T& arItem);
};

// The deferred-deletion queue of temporary effects.
class TempEffectCleanupQueue {
public:
    virtual bool FUN_140d33690();
    bool FUN_140d32ec0();

    unsigned char unknown8[0x78];
    QueueWithOverflow<NiPointer<BSTempEffect>, 16> ItemQueue;   // 0x80
};

bool TempEffectCleanupQueue::FUN_140d33690()
{
    MemoryContextScope Context(0x56);
    bool bProcessed = FUN_140d32ec0();
    bool bPopped;
    {
        NiPointer<BSTempEffect> spEffect;
        bPopped = ItemQueue.FUN_140d31ed0(spEffect);
    }
    return bPopped || bProcessed;
}
}   // namespace f4m_140d33690

// @f4 0x140d33950
namespace f4m_140d33950 {
extern void* FUN_140d30890(void*);
extern void FUN_140d2bd20(void*, void*);
extern void* FUN_140d34f30(void*);

struct LockGuard_140d33950 {
    BSSpinLock* m_target;
    LockGuard_140d33950(BSSpinLock* target) : m_target(target) {
        m_target->Lock(0);
    }
    ~LockGuard_140d33950() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

struct S_140d33950 {
    void FUN_140d33950(uint64_t* a2);
};

void S_140d33950::FUN_140d33950(uint64_t* a2) {
    uint64_t* item = (uint64_t*)FUN_140d30890((char*)this + 0x500);
    if (item) {
        *item = *a2;
        FUN_140d2bd20((char*)this + 0x100, item);
        return;
    }
    LockGuard_140d33950 lock((BSSpinLock*)((char*)this + 0x900));
    item = (uint64_t*)FUN_140d34f30((char*)this + 0x908);
    if (item) {
        *item = *a2;
    }
}
}   // namespace f4m_140d33950

// @f4 0x140d33a00
namespace f4m_140d33a00 {
template <int N>
struct F4Skip {
    F4Skip<N / 2> a;
    F4Skip<N - N / 2> b;
};

template <>
struct F4Skip<1> {
    uint8_t x;
};

struct LockGuard {
    BSSpinLock* m_target;
    LockGuard(BSSpinLock* target) : m_target(target) {
        m_target->Lock(nullptr);
    }
    ~LockGuard() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

struct S140d33a00Node {
    uint64_t a;
    uint64_t b;
};

struct S140d33a00 {
    F4Skip<0x80> s0;
    uint64_t m_o80;
    F4Skip<0x278> s88;
    uint64_t m_o300;
    F4Skip<0x278> s308;
    BSSpinLock m_o580;
    uint64_t m_o588;
};

S140d33a00Node* FUN_140d30940(uint64_t* a1);
void FUN_140d2bde0(uint64_t* a1, S140d33a00Node* a2);
S140d33a00Node* FUN_140d34fc0(uint64_t* a1);

void FUN_140d33a00(S140d33a00* a1, const S140d33a00Node* a2) {
    S140d33a00Node* node = FUN_140d30940(&a1->m_o300);
    if (node) {
        *node = *a2;
        FUN_140d2bde0(&a1->m_o80, node);
    } else {
        LockGuard guard(&a1->m_o580);
        S140d33a00Node* node2 = FUN_140d34fc0(&a1->m_o588);
        if (node2) {
            *node2 = *a2;
        }
    }
}
}   // namespace f4m_140d33a00

// @f4 0x140d33b70
namespace f4m_140d33b70 {
extern uint32_t* FUN_140d309f0(void* a_ptr);
extern void FUN_140d2bea0(void* a_ptr, uint32_t* a_val);
extern uint32_t* FUN_140d35050(void* a_ptr);

struct LockGuard_140d33b70 {
    BSSpinLock* target;
    explicit LockGuard_140d33b70(BSSpinLock* a_lock) : target(a_lock) {
        target->Lock(0);
    }
    ~LockGuard_140d33b70() {
        if (target) {
            target->Unlock();
        }
    }
};

struct Obj_140d33b70 {
    void FUN_140d33b70(const uint32_t* a_val);
};

void Obj_140d33b70::FUN_140d33b70(const uint32_t* a_val) {
    char* self = reinterpret_cast<char*>(this);
    uint32_t* slot = FUN_140d309f0(self + 0xa200);
    if (slot) {
        *slot = *a_val;
        FUN_140d2bea0(self + 0x2000, slot);
        return;
    }

    LockGuard_140d33b70 lock(reinterpret_cast<BSSpinLock*>(self + 0x12400));
    uint32_t* fallback = FUN_140d35050(self + 0x12408);
    if (fallback) {
        *fallback = *a_val;
    }
}
}   // namespace f4m_140d33b70
