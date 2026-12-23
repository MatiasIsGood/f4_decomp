// twin propagate: copied from matched 0x141405f60 (imm-masked-identical body), references renamed positionally; constants substituted
#include "f4_common.h"
#include <intrin.h>

// Papyrus ObjectReference native (name is context only). Builds a deferred functor holding the
// object's handle, the stack id and a counted VM reference, and queues it with the VM singleton.

extern char DAT_1438cc980;      // memory manager heap
extern uint32_t DAT_1438cce00;  // memory manager init state
extern void *DAT_1458d3308;     // VM singleton pointer

inline void *operator new(size_t, void *p) { return p; }
inline void operator delete(void *, void *) {}

struct RefCounted {
    void *vtable;               // +0x00
    int32_t refCount;           // +0x08
};

struct RefCountedPtr {
    RefCounted *ptr;
    RefCountedPtr(RefCounted *p) : ptr(p) {
        if (ptr != 0) {
            _InterlockedIncrement(reinterpret_cast<long *>(&ptr->refCount));
        }
    }
};

void FUN_141b0f450(char *memoryManager, uint32_t *initState);
void *FUN_141b0efd0(void *memoryManager, uint64_t size, uint32_t align, bool aligned);
uint32_t *FUN_140411410(void *object, uint32_t *handleStorage);

namespace GameScript {

class DelayFunctor {
public:
    virtual ~DelayFunctor();
    int32_t refCount;           // +0x08
    uint32_t stackId;           // +0x0c

    DelayFunctor(uint32_t id) : refCount(0), stackId(id) {}
};

namespace {

class ForceAddRemoveRagdollFunctor : public DelayFunctor {
public:
    uint32_t handle;              // +0x10
    uint32_t field_14;            // +0x14
    RefCountedPtr virtualMachine; // +0x18
    uint8_t enableFlag;           // +0x20

    virtual ~ForceAddRemoveRagdollFunctor();

    ForceAddRemoveRagdollFunctor(uint32_t id, uint32_t *handlePtr, RefCounted *vm, uint8_t flag)
        : DelayFunctor(id)
        , handle(*handlePtr)
        , virtualMachine(vm)
        , enableFlag(flag)
    {
    }
};

} // namespace
} // namespace GameScript

bool FUN_141373170(void *gameVM, GameScript::DelayFunctor **pending);

// Papyrus native body: returns the result of queueing the functor.
bool FUN_141405e70(RefCounted *virtualMachine, uint32_t stackId, void *object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void *raw = FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, false);
    GameScript::DelayFunctor *functor;
    if (raw != 0) {
        uint32_t handleStorage;
        uint32_t *handle = FUN_140411410(object, &handleStorage);
        functor = new (raw) GameScript::ForceAddRemoveRagdollFunctor(stackId, handle, virtualMachine, 1);
    } else {
        functor = 0;
    }
    GameScript::DelayFunctor *pending = functor;
    if (pending != 0) {
        _InterlockedIncrement(reinterpret_cast<long *>(&pending->refCount));
    }
    bool queued = FUN_141373170(DAT_1458d3308, &pending);
    GameScript::DelayFunctor *released = pending;
    if (released != 0 && _InterlockedDecrement(reinterpret_cast<long *>(&released->refCount)) == 0) {
        delete released;
    }
    return queued;
}
