// src/f4staging/f4blk_141150000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141152560
namespace f4m_141152560 {
uint64_t FUN_14108bbf0(uint64_t, uint64_t);
uint64_t FUN_140e8f060(uint64_t, uint64_t);
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_141152560(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_14108bbf0(arg2, value131);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_14108bbf0(arg2, value431);
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_14108bbf0(arg2, value551);
    FUN_140e8f060(arg1 + 0x24, arg2);
    const float value791 = *reinterpret_cast<const float*>(arg1 + 0x18);
    const float value841 = *reinterpret_cast<const float*>(arg1 + 0x1c);
    const float value891 = *reinterpret_cast<const float*>(arg1 + 0x20);
    const uint32_t value951 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value1011 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value951 + 12) <= value1011)) {
        FUN_140d0a110(arg2, (value951 + 12));
    }
    const uint32_t value1161 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>((static_cast<uint64_t>(value1161) + value1191)) = value791;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value1161) + value1191) + 0x4) = value841;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value1161) + value1191) + 0x8) = value891;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value951 + 12);
    return (static_cast<uint64_t>(value1161) + value1191);
}
}   // namespace f4m_141152560

// @f4 0x141152610
namespace f4m_141152610 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Intrusively reference-counted object (count at +8, DeleteThis in slot 1).
class RefCounted_141152610
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (AtomicDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;              // 0x08
};

template <class T>
class SmartPointer_141152610
{
public:
    SmartPointer_141152610& operator=(T* const& object)
    {
        T* old = pointer;
        if (old != object)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};

struct SaveStream_141152610;

RefCounted_141152610* FUN_14108b190(SaveStream_141152610* stream);       // reads a saved object reference
void FUN_140e8f110(void* value, SaveStream_141152610* stream);
void FUN_140d06e20(SaveStream_141152610* stream, void* buffer, uint32_t size, uint32_t elementSize);

struct SavedState_141152610
{
    void FUN_141152610(SaveStream_141152610* stream);

    SmartPointer_141152610<RefCounted_141152610> first;     // 0x00
    SmartPointer_141152610<RefCounted_141152610> second;    // 0x08
    SmartPointer_141152610<RefCounted_141152610> third;     // 0x10
    float position[3];                                      // 0x18
    char value24[0x4];                                      // 0x24
};

// Loads the three object references, the 0x24 value and the position from the save stream.
void SavedState_141152610::FUN_141152610(SaveStream_141152610* stream)
{
    first = FUN_14108b190(stream);
    second = FUN_14108b190(stream);
    third = FUN_14108b190(stream);
    FUN_140e8f110(value24, stream);
    FUN_140d06e20(stream, position, sizeof(position), sizeof(float));
}
}   // namespace f4m_141152610

// @f4 0x1411529d0
namespace f4m_1411529d0 {
// The thread-local holder slot at .tls offset 0x8f0.  src: data in the executable
extern "C" { extern __declspec(thread) void* DAT_146a8c8f0; }

// The queue advance.  src: traced callee
extern "C" void FUN_1410c7be0(void* p);

// The object's virtual table; slot 5 is the reset.  src: reasoned name
struct VTable {
    void* m_pad000[5];
    void (*m_pMethod5)(void* self);   // +0x28
};

// The object.  src: reasoned name
struct Obj {
    VTable* m_pVTable;    // +0x00
    uint8_t m_pad008[0xc];
    uint32_t m_uField14;  // +0x14
};

// Resets the object and advances the queue outside the fast range.  src: reasoned name
void FUN_1411529d0(Obj** self)
{
    (*self)->m_pVTable->m_pMethod5(*self);

    uint32_t n = (*self)->m_uField14;
    if (n - 1 > 3)
        FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411529d0

// @f4 0x141152a50
namespace f4m_141152a50 {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct Res141152a50 {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder141152a50 {
    Res141152a50* ptr;       // +0x00
};

extern "C" Res141152a50* FUN_14108b190(Res141152a50*);

void FUN_141152a50(Holder141152a50* self, Res141152a50* p)
{
    Res141152a50* np = FUN_14108b190(p);
    Res141152a50* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace f4m_141152a50

// @f4 0x141152ae0
namespace f4m_141152ae0 {
struct Node_141152ae0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141152ae0* a_node, Node_141152ae0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141152ae0
{
    Node_141152ae0* node;
};

uint32_t FUN_141152ae0(NodeRef_141152ae0* a_this, Node_141152ae0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141152ae0

// @f4 0x141152b50
namespace f4m_141152b50 {
struct Node_141152b50
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141152b50* a_node, Node_141152b50* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141152b50
{
    Node_141152b50* node;
};

uint32_t FUN_141152b50(NodeRef_141152b50* a_this, Node_141152b50* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141152b50

// @f4 0x141152bc0
namespace f4m_141152bc0 {
struct Node_141152bc0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_141152bc0)(Node_141152bc0*, Node_141152bc0*);
extern PredFn_141152bc0** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_141152bc0(Node_141152bc0** a, Node_141152bc0* b) {
    if ((b->flags & 0x80) != 0) {
        Node_141152bc0* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141152bc0

// @f4 0x141152c30
namespace f4m_141152c30 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141152c30(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141152c30

// @f4 0x141152c60
namespace f4m_141152c60 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141152c60(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141152c60
