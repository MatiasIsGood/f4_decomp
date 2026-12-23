// src/f4staging/f4blk_140c20000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140c220c0
namespace f4m_140c220c0 {

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// src: RTTI (class key and template parameter)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (capacity & 0x80000000) ? localBuffer : heapBuffer; }

    uint32_t capacity;   // bit 31: the local buffer is in use
    union {
        void* heapBuffer;
        char localBuffer[N];
    };
};

struct BSAnimationGraphEvent;

template <class Event>
class BSTEventSink;

// src: PC_PDB_2019 (RegisterSink 0x1404338f0, UnregisterSink 0x140433d30)
template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
    void UnregisterSink(BSTEventSink<Event>* sink);
};

// An animation graph whose event source sits at 0x68.  src: reasoned name
struct AnimationGraph_140c220c0
{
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
    BSTEventSource<BSAnimationGraphEvent> animationGraphEventSource;  // 68  src: reasoned name
};

// A request to add or remove one animation event sink on every graph.  src: reasoned name
struct GraphSinkRequest_140c220c0
{
    BSTEventSink<BSAnimationGraphEvent>* sink;  // 00
    bool registerSink;                          // 08
    bool skip;                                  // 09
};

// The owner of the graphs: a list of graphs guarded by a spin lock.  src: reasoned name
struct GraphManager_140c220c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTSmallArrayHeapAllocator<8> graphsAllocator;  // 40
    BSTArrayBase graphs;                            // 50
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock graphsLock;                          // C8
};

void FUN_140c220c0(GraphManager_140c220c0* manager, GraphSinkRequest_140c220c0* request)
{
    ScopedMemoryContext context(0x73);
    BSAutoLock<BSSpinLock> guard(manager->graphsLock);

    for (uint32_t i = 0; i < manager->graphs.size; ++i) {
        AnimationGraph_140c220c0* graph = static_cast<AnimationGraph_140c220c0**>(manager->graphsAllocator.QBuffer())[i];
        if (graph && !request->skip) {
            if (request->registerSink) {
                graph->animationGraphEventSource.RegisterSink(request->sink);
            } else {
                graph->animationGraphEventSource.UnregisterSink(request->sink);
            }
        }
        request->skip = false;
    }
}
}   // namespace f4m_140c220c0

// @f4 0x140c22910
namespace f4m_140c22910 {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct Owner_140b30820_140c22910 {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void FUN_140c22840(Owner_140b30820_140c22910* self);

struct Locker_140b30820_140c22910 {
    Locker_140b30820_140c22910(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_140b30820_140c22910()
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

void FUN_140c22910(Owner_140b30820_140c22910* self)
{
    Locker_140b30820_140c22910 locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    FUN_140c22840(self);
}
}   // namespace f4m_140c22910

// @f4 0x140c22d40
namespace f4m_140c22d40 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent_140b30f10_140c22d40 {
    uint8_t value;
    bool valid;

    ValueEvent_140b30f10_140c22d40() : valid(false) {}
    explicit ValueEvent_140b30f10_140c22d40(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink_140b30f10_140c22d40 {
    virtual ~ValueSink_140b30f10_140c22d40();
    virtual int ProcessEvent(const ValueEvent_140b30f10_140c22d40& event, void* source);
};

struct ValueSource_140b30f10_140c22d40 {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope_140b30f10_140c22d40 {
    BSSpinLock* lock;
    explicit LockScope_140b30f10_140c22d40(BSSpinLock* a_lock) : lock(a_lock) { FUN_1400244d0(lock, 0); }
    ~LockScope_140b30f10_140c22d40()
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
int FUN_140c22d40(ValueSource_140b30f10_140c22d40* self, ValueSink_140b30f10_140c22d40** sink)
{
    LockScope_140b30f10_140c22d40 guard(&self->lock);
    ValueSink_140b30f10_140c22d40* target = *sink;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent_140b30f10_140c22d40(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent_140b30f10_140c22d40(), 0);
    }
    return 0;
}
}   // namespace f4m_140c22d40
