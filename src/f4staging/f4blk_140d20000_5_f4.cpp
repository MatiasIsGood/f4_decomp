// src/f4staging/f4blk_140d20000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d255b0
namespace f4m_140d255b0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140d255b0
{
    explicit ScopedMemoryContext_140d255b0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d255b0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class RefObject_140d255b0
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct Target_140d255b0
{
    char pad00[0x80];
    char field80[0x10];
};

void FUN_140d33d80(void* self, RefObject_140d255b0** p) throw();

class Owner_140d255b0
{
public:
    virtual bool Check();
    void FUN_140d255b0(RefObject_140d255b0** p, Target_140d255b0* target);
};

void Owner_140d255b0::FUN_140d255b0(RefObject_140d255b0** p, Target_140d255b0* target)
{
    if (Check())
    {
        ScopedMemoryContext_140d255b0 scope(0x56);
        FUN_140d33d80(target->field80, p);
    }
    else
    {
        ScopedMemoryContext_140d255b0 scope(0x56);
        RefObject_140d255b0* o = *p;
        if (o)
        {
            _InterlockedIncrement(&o->refCount);
            if (AtomicDecrement(&o->refCount) == 0)
                o->DeleteThis();
        }
    }
}
}   // namespace f4m_140d255b0

// @f4 0x140d256e0
namespace f4m_140d256e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140d256e0
{
    explicit ScopedMemoryContext_140d256e0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d256e0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) throw() : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    T* m_pObject;
};

template <class T, int N>
class QueueWithOverflow
{
public:
    void Push(const T& aItem);
    char data[0xf00];
};

class IGCQueue
{
public:
    virtual bool IsUsingPool() const;
};

struct Actor3DQueue : public IGCQueue
{
    char pad[0x78];
    QueueWithOverflow<NiPointer<NiAVObject>, 64> ItemQueue;    // 0x80
};

class IDDQueueCollection
{
public:
    virtual bool v0();
    template <class Q> void AddToQueue(const NiPointer<NiAVObject>& aObject, Q& aQueue);
};

// src: PC_PDB_2019 0x140d256e0
template <>
void IDDQueueCollection::AddToQueue<Actor3DQueue>(const NiPointer<NiAVObject>& aObject, Actor3DQueue& aQueue)
{
    if (v0())
    {
        ScopedMemoryContext_140d256e0 scope(0x56);
        aQueue.ItemQueue.Push(aObject);
    }
    else
    {
        ScopedMemoryContext_140d256e0 scope(0x56);
        NiPointer<NiAVObject> tmp(aObject);
    }
}
}   // namespace f4m_140d256e0

// @f4 0x140d25780
namespace f4m_140d25780 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140d25780
{
    explicit ScopedMemoryContext_140d25780(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d25780() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class RefObject_140d25780
{
public:
    virtual void Destroy(uint32_t flags);
    char pad08[0x30 - 0x8];
    volatile long refCount;     // 0x30
};

struct Target_140d25780
{
    char pad00[0x80];
    char field80[0x10];
};

void FUN_140d34000(void* self, RefObject_140d25780** p) throw();

class Owner_140d25780
{
public:
    virtual bool Check();
    void FUN_140d25780(RefObject_140d25780** p, Target_140d25780* target);
};

void Owner_140d25780::FUN_140d25780(RefObject_140d25780** p, Target_140d25780* target)
{
    if (Check())
    {
        ScopedMemoryContext_140d25780 scope(0x56);
        FUN_140d34000(target->field80, p);
    }
    else
    {
        ScopedMemoryContext_140d25780 scope(0x56);
        RefObject_140d25780* o = *p;
        if (o)
        {
            _InterlockedIncrement(&o->refCount);
            if (AtomicDecrement(&o->refCount) == 0)
                o->Destroy(1);
        }
    }
}
}   // namespace f4m_140d25780
