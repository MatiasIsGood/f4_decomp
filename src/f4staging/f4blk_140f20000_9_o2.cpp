// src/f4staging/f4blk_140f20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140f29870
namespace f4m_140f29870 {
// src: PC_PDB_2019 0x140f29870

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void FinishLoadGame();
};

template <size_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    char pad04[4];
    union {
        void* heapBuffer;
        char inlineBuffer[N];
    };

    void* data() {
        return (capacity & 0x80000000) ? (void*)inlineBuffer : heapBuffer;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() {
        if (!this->size)
            return nullptr;
        return (T*)this->data();
    }

    T* end() {
        if (!this->size)
            return nullptr;
        return (T*)this->data() + this->size;
    }
};

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();

    struct ActiveAgentSmartPtr {
        uintptr_t ptr;
        MovementAgent* get() const {
            return (MovementAgent*)(ptr & ~1ULL);
        }
    };

    char pad08[0x28];
    BSTArray<ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8> > m_activeAgents;
};

class MovementControllerNPC : public MovementControllerAI {
public:
    void FinishLoadGame();
};

void MovementControllerNPC::FinishLoadGame() {
    for (auto& item : m_activeAgents) {
        if (MovementAgent* agent = item.get()) {
            agent->FinishLoadGame();
        }
    }
}
}   // namespace f4m_140f29870

// @f4 0x140f29d80
namespace f4m_140f29d80 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140f29d80 {
    uint8_t unk00[0x150];
    BSSpinLock lock;
    uint8_t sub158[0x18];
    uint8_t sub170[8];
};

extern "C" bool FUN_140f2c8f0(void* a, uint32_t b, void* c);

bool FUN_140f29d80(Obj_140f29d80* self, uint32_t val) {
    LockGuard guard(&self->lock);
    return FUN_140f2c8f0(self->sub158, val, self->sub170);
}
}   // namespace f4m_140f29d80

// @f4 0x140f29e10
namespace f4m_140f29e10 {
// src: reasoned layout: the controller's state object (slots 1-6 used here)
class MovementControllerState10 {
public:
    virtual void Slot00();
    virtual void Slot01();   // slot 1
    virtual void Slot02();   // slot 2
    virtual void Slot03();   // slot 3
    virtual bool Slot04();   // slot 4
    virtual bool Slot05();   // slot 5
    virtual bool Slot06();   // slot 6
};

// src: RTTI (MovementControllerNPC; this part sits at +0x10 of the state object); the started flag at +0x6A
struct MovementControllerPart10 {
    uint8_t unk00[0x6a];
    bool started;  // 6A
};

// src: RTTI (slot 1 of the MovementControllerNPC vtable for this part); the function's name is not known. Runs once:
// slot 2 when slot 4 agrees; otherwise, when slot 5 agrees, slot 3 or slot 1 depending on slot 6.
void FUN_140f29e10(MovementControllerPart10* part)
{
    if (part->started) {
        return;
    }
    part->started = true;
    MovementControllerState10* state = reinterpret_cast<MovementControllerState10*>(reinterpret_cast<char*>(part) - 0x10);
    if (state->Slot04()) {
        state->Slot02();
    } else if (state->Slot05()) {
        if (state->Slot06()) {
            state->Slot03();
        } else {
            state->Slot01();
        }
    }
}
}   // namespace f4m_140f29e10

// @f4 0x140f29e90
namespace f4m_140f29e90 {
class BSFixedString;
const BSFixedString& FUN_140f37de0() throw();  // the "Planner Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: releasing the last reference deletes the object)
struct DirectControlPointer {
    DirectControlInterface* object;

    DirectControlPointer() throw() : object(0) {}
    ~DirectControlPointer() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: RTTI (MovementControllerNPC's planner interface vtable at +0x138); slot 1 is called first
class MovementControllerNPCPlannerView {
public:
    virtual void v00();
    virtual void v01();
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlPointer* result) throw();  // finds the named interface
void FUN_140f38170(DirectControlInterface* control, void* value) throw();  // the step for this slot

// src: RTTI (slot 2 of MovementControllerNPC's interface vtable at +0x138); the function's name is not known. Calls
// slot 1, then hands the arguments to the controller's "Planner Direct Control" interface when it has one.
void FUN_140f29e90(MovementControllerNPCPlannerView* view, void* value)
{
    view->v01();
    DirectControlPointer control;
    if (FUN_1424ee660(reinterpret_cast<char*>(view) - 0x138, FUN_140f37de0(), &control)) {
        FUN_140f38170(control.object, value);
    }
}
}   // namespace f4m_140f29e90

// @f4 0x140f29f10
namespace f4m_140f29f10 {
class BSFixedString;
const BSFixedString& FUN_140f37de0() throw();  // the "Planner Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: releasing the last reference deletes the object)
struct DirectControlPointer {
    DirectControlInterface* object;

    DirectControlPointer() throw() : object(0) {}
    ~DirectControlPointer() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: RTTI (MovementControllerNPC's planner interface vtable at +0x138); slot 1 is called first
class MovementControllerNPCPlannerView {
public:
    virtual void v00();
    virtual void v01();
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlPointer* result) throw();  // finds the named interface
void FUN_140f381e0(DirectControlInterface* control, float value) throw();  // the step for this slot

// src: RTTI (slot 3 of MovementControllerNPC's interface vtable at +0x138); the function's name is not known. Calls
// slot 1, then hands the arguments to the controller's "Planner Direct Control" interface when it has one.
void FUN_140f29f10(MovementControllerNPCPlannerView* view, float value)
{
    view->v01();
    DirectControlPointer control;
    if (FUN_1424ee660(reinterpret_cast<char*>(view) - 0x138, FUN_140f37de0(), &control)) {
        FUN_140f381e0(control.object, value);
    }
}
}   // namespace f4m_140f29f10

// @f4 0x140f29f90
namespace f4m_140f29f90 {
class BSFixedString;
const BSFixedString& FUN_140f37de0() throw();  // the "Planner Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: releasing the last reference deletes the object)
struct DirectControlPointer {
    DirectControlInterface* object;

    DirectControlPointer() throw() : object(0) {}
    ~DirectControlPointer() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: RTTI (MovementControllerNPC's planner interface vtable at +0x138); slot 1 is called first
class MovementControllerNPCPlannerView {
public:
    virtual void v00();
    virtual void v01();
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlPointer* result) throw();  // finds the named interface
void FUN_140f38240(DirectControlInterface* control, void* value) throw();  // the step for this slot

// src: RTTI (slot 2 of MovementControllerNPC's interface vtable at +0x138); the function's name is not known. Calls
// slot 1, then hands the arguments to the controller's "Planner Direct Control" interface when it has one.
void FUN_140f29f90(MovementControllerNPCPlannerView* view, void* value)
{
    view->v01();
    DirectControlPointer control;
    if (FUN_1424ee660(reinterpret_cast<char*>(view) - 0x138, FUN_140f37de0(), &control)) {
        FUN_140f38240(control.object, value);
    }
}
}   // namespace f4m_140f29f90
