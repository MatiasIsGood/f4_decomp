// src/f4staging/f4blk_141260000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14126c430
namespace f4m_14126c430 {
// The value this source holds: one byte (layout from this constructor).
class ShowingDialogueSpeechChallengeAnim
{
public:
	unsigned char m_value;
};

template <class T>
class BSTValueRequestEvent
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};

// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	BSTOptional(const T& a_value) : m_hasValue(false)
	{
		new (m_storage) T(a_value);
		m_hasValue = true;
	}

	char m_storage[sizeof(T)];
	bool m_hasValue;
};

class BSReadWriteLock
{
public:
	BSReadWriteLock() : writerThread(0), lockCount(0) {}

	volatile long writerThread;
	volatile long lockCount;
};

struct ValueRequestEventSourceLayout_14126c430
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

struct HeapLayout_14126c430
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
};

extern ValueRequestEventSourceLayout_14126c430* DAT_145a65390;
extern char DAT_145a65560[];
extern HeapLayout_14126c430* DAT_1458cec18;

ValueRequestEventSourceLayout_14126c430* FUN_140a7cc90(void* a_storage, void* a_heap);
void FUN_14126ce00(void* a_sinks, void* a_sink);
void FUN_14126c730(void* a_source);

inline ValueRequestEventSourceLayout_14126c430* GetRequestSource_14126c430()
{
	if (!DAT_145a65390)
		DAT_145a65390 = FUN_140a7cc90(DAT_145a65560, &DAT_1458cec18->m_unk10);
	return DAT_145a65390;
}

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	BSTValueEventSource(const T& a_value);
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	BSReadWriteLock m_lock;
};

template <>
BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSource(const ShowingDialogueSpeechChallengeAnim& a_value) :
	m_value(a_value)
{
	FUN_14126ce00(&GetRequestSource_14126c430()->m_sinks, this);
	FUN_14126c730(this);
}
}   // namespace f4m_14126c430

// @f4 0x14126c800
namespace f4m_14126c800 {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct Owner_140b30820_14126c800 {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void FUN_14126c730(Owner_140b30820_14126c800* self);

struct Locker_140b30820_14126c800 {
    Locker_140b30820_14126c800(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_140b30820_14126c800()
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

void FUN_14126c800(Owner_140b30820_14126c800* self)
{
    Locker_140b30820_14126c800 locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    FUN_14126c730(self);
}
}   // namespace f4m_14126c800

// @f4 0x14126c860
namespace f4m_14126c860 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class DialogueMenu : public IMenu {
public:
    // DialogueMenu::DialogueMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    DialogueMenu* FUN_14126b180(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pDialogueMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a DialogueMenu.  src: reasoned (the TMenuFactory shape; it constructs a DialogueMenu)
template <>
IMenu* TMenuFactory<DialogueMenu, &g_pDialogueMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x168);  // sizeof(DialogueMenu)
    if (memory) {
        return static_cast<DialogueMenu*>(memory)->FUN_14126b180(message);
    }
    return 0;
}
}   // namespace f4m_14126c860

// @f4 0x14126cbe0
namespace f4m_14126cbe0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent_140b30f10_14126cbe0 {
    uint8_t value;
    bool valid;

    ValueEvent_140b30f10_14126cbe0() : valid(false) {}
    explicit ValueEvent_140b30f10_14126cbe0(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink_140b30f10_14126cbe0 {
    virtual ~ValueSink_140b30f10_14126cbe0();
    virtual int ProcessEvent(const ValueEvent_140b30f10_14126cbe0& event, void* source);
};

struct ValueSource_140b30f10_14126cbe0 {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope_140b30f10_14126cbe0 {
    BSSpinLock* lock;
    explicit LockScope_140b30f10_14126cbe0(BSSpinLock* a_lock) : lock(a_lock) { FUN_1400244d0(lock, 0); }
    ~LockScope_140b30f10_14126cbe0()
    {
        if (lock) {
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
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int FUN_14126cbe0(ValueSource_140b30f10_14126cbe0* self, ValueSink_140b30f10_14126cbe0** sink)
{
    LockScope_140b30f10_14126cbe0 guard(&self->lock);
    ValueSink_140b30f10_14126cbe0* target = *sink;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent_140b30f10_14126cbe0(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent_140b30f10_14126cbe0(), 0);
    }
    return 0;
}
}   // namespace f4m_14126cbe0
