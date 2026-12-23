// src/f4staging/f4blk_142520000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14252ea00
namespace f4m_14252ea00 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(size_t a_size, unsigned int a_alignment, bool a_aligned);
    void Deallocate(void* a_memory, bool a_aligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* a_storage, unsigned int* a_state);
};

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_array);
bool FUN_141b10f40(BSTArrayBase* a_array, const BSTArrayBase::IAllocatorFunctor& a_allocator, unsigned int a_capacity, unsigned int a_count, unsigned int a_itemSize);

class BSPathingAvoidNode {
public:
    float center[3];
    float shapeData[5];
    unsigned int type;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    unsigned int Add(const T& a_item);

    void SetAllocSize(unsigned int a_count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        FUN_141b10f40(&base, functor, allocator.capacity, a_count, sizeof(T));
    }

    void ReserveAdditional(unsigned int a_count)
    {
        const unsigned int capacity = allocator.capacity;
        const unsigned int required = a_count + base.size;
        const unsigned int reserve = capacity > required ? capacity : required;
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        FUN_141b10f40(&base, functor, capacity, reserve, sizeof(T));
    }

private:
    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    BSTArrayRefCounted() : refCount(0) {}
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();

private:
    long refCount;
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode> {
public:
    static void* operator new(size_t a_size) { return MemoryManager::GetSingleton().Allocate(a_size, 0, false); }
    static void operator delete(void* a_memory) { MemoryManager::GetSingleton().Deallocate(a_memory, false); }
};

class BSPathingAvoidNodeArraySmall36 {
public:
    const BSPathingAvoidNode* Data() const { return (capacity & 0x80000000) ? local : heap; }
    const BSPathingAvoidNode& operator[](unsigned int a_index) const { return Data()[a_index]; }
    unsigned int Size() const { return size; }

    void Clear()
    {
        if (Data()) {
            size = 0;
        }
    }

private:
    unsigned int capacity;
    union {
        BSPathingAvoidNode local[1];
        BSPathingAvoidNode* heap;
    };
    unsigned int size;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* a_pointer) { a_pointer->IncRefCount(); }
    template <class T>
    static void Release(T* a_pointer) { a_pointer->DecRefCount(); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* a_pointer) : ptr(a_pointer)
    {
        if (ptr) {
            RefCount::Acquire(ptr);
        }
    }

    ~BSTSmartPointer()
    {
        if (ptr) {
            RefCount::Release(ptr);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        T* old = ptr;
        if (old != a_rhs.ptr) {
            if (a_rhs.ptr) {
                RefCount::Acquire(a_rhs.ptr);
            }
            ptr = a_rhs.ptr;
            if (old) {
                RefCount::Release(old);
            }
        }
        return *this;
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BSPathingRequest {
public:
    char pathData[0x98];
    BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodes;
};

class MovementPathManagerAgentStaticAvoider {
public:
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest>& a_request);

private:
    char agentData[0x58];
    BSPathingAvoidNodeArraySmall36 restrictions;
};

// src: PC_PDB_2019 0x14252ea00
void MovementPathManagerAgentStaticAvoider::AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest>& a_request)
{
    const unsigned int restrictionCount = restrictions.Size();
    if (restrictionCount) {
        BSPathingAvoidNodeArray* nodes = a_request->avoidNodes.get();
        if (!nodes) {
            nodes = new BSPathingAvoidNodeArray;
            nodes->SetAllocSize(restrictions.Size());
            const BSTSmartPointer<BSPathingAvoidNodeArray> newNodes(nodes);
            a_request->avoidNodes = newNodes;
        } else {
            nodes->ReserveAdditional(restrictionCount);
        }
        for (unsigned int index = 0; index < restrictions.Size(); ++index) {
            nodes->Add(restrictions[index]);
        }
        restrictions.Clear();
    }
}
}   // namespace f4m_14252ea00
