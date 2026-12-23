// src/f4staging/f4blk_141630000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141638540
namespace f4m_141638540 {

// Tears down a world-step listener that keeps a fixed table of animation-graph references and two arrays.

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* object;
};

// A Havok behavior graph wrapper.  src: PC_PDB_2019
class BShkbAnimationGraph {
public:
    virtual void DeleteThis(uint32_t flags);

    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = this->size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        this->Deallocate();
        this->size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

// Notified by the physics world on every step.  src: RTTI
class bhkIWorldStepListener {
public:
    virtual ~bhkIWorldStepListener() {}
};

// src: reasoned name (an animation-graph step listener; the class is not identified yet)
class Unknown141638540 {
public:
    ~Unknown141638540();

    bhkIWorldStepListener listener;
    uint64_t unk08;
    uint64_t unk10;
    BSTSmartPointer<BShkbAnimationGraph> graphs[30];
    BSTArray<BSTSmartPointer<BShkbAnimationGraph>, BSTArrayHeapAllocator> graphArray;
    uint64_t unk120;
    BSTArray<uint32_t, BSTArrayHeapAllocator> values;
};

Unknown141638540::~Unknown141638540()
{
}
}   // namespace f4m_141638540
