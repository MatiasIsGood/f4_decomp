// src/f4staging/f4blk_141160000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x141169130
namespace f4m_141169130 {
struct RefCounted_141169130
{
    virtual void Unk00();
    virtual void Release();         // slot 1
    volatile long refCount;         // 0x08
};

struct SmartPointer_141169130
{
    SmartPointer_141169130(const SmartPointer_141169130& other)
    {
        RefCounted_141169130* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        pointer = p;
    }
    ~SmartPointer_141169130()
    {
        RefCounted_141169130* p = pointer;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->Release();
        }
    }

    RefCounted_141169130* pointer;
};

struct ItemArray_141169130 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

struct RawPointer_141169130
{
    RefCounted_141169130* pointer;
};

void FUN_141169560(ItemArray_141169130* self, uint32_t index, uint32_t count, RawPointer_141169130* item);

uint32_t FUN_141169130(ItemArray_141169130* self, SmartPointer_141169130 item)
{
    uint32_t capacity = self->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, capacity, 0x30);
    if (index != 0xffffffff)
    {
        RawPointer_141169130 copy;
        RefCounted_141169130* p = item.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        copy.pointer = p;
        FUN_141169560(self, index, 1, &copy);
    }
    return index;
}
}   // namespace f4m_141169130

// @f4 0x141169300
namespace f4m_141169300 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        FUN_14086c050(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextBase;
// src: RTTI (class key)
class CombatBehaviorContextMelee;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextMelee...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* FUN_1410f6ed0();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return FUN_1410f6ed0(); }
};

// The context CombatBehaviorContextMelee behaviors run in.  src: RTTI (name); layout src: reasoned (112 bytes)
class CombatBehaviorContextMelee {
public:
    CombatBehaviorContextMelee() { FUN_141164950(); }

    // CombatBehaviorContextMelee::CombatBehaviorContextMelee(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextMelee* FUN_141164950();

    // CombatBehaviorContextMelee::GatherAttackData(void)  // src: modding community (Buffout 4 PDB)
    void FUN_141166410();
    void Enter() { FUN_141166410(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t data[112];
};

// Makes room for a CombatBehaviorContextMelee and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextMelee>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextMelee) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextMelee();
    return object;
}
}   // namespace f4m_141169300
