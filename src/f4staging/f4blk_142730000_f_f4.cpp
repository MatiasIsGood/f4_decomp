// src/f4staging/f4blk_142730000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14273faf0
namespace f4m_14273faf0 {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

template <class T>
struct PtrArray_14273faf0 {
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return BSTArrayIterator<T>(last);
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

namespace BSJobs {
class JobList {
public:
    void AddJob(void (*a_job)(void*), void* a_data, const char* a_name);
};
}

void DAT_14274bcc0(void* a_tasklet);

namespace BSScript { namespace Internal {
class CodeTasklet;

class VirtualMachine {
public:
    virtual void TasksToJobs(BSJobs::JobList& arJobList);

    uint8_t unk0008[0x238];
    BSSpinLock lock;                                    // +0x240
    uint8_t unk0248[0x82a0 - 0x248];
    PtrArray_14273faf0<CodeTasklet*> tasks;             // +0x82a0
};
} }

// src: PC_PDB_2019 0x14273faf0
// Hands every waiting tasklet to the job list as a job, then empties the list, under the lock.
void BSScript::Internal::VirtualMachine::TasksToJobs(BSJobs::JobList& arJobList)
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (CodeTasklet* tasklet : tasks) {
        arJobList.AddJob(DAT_14274bcc0, tasklet, 0);
    }
    tasks.Clear();
}
}   // namespace f4m_14273faf0

// @f4 0x14273fd10
namespace f4m_14273fd10 {
class BSPrecisionTimer {
public:
    static __int64 GetTimer();
};

class MemoryManager {
public:
    void FUN_141b0f450(unsigned*);
    void Deallocate(void*, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern float DAT_143845850;
extern __declspec(thread) unsigned DAT_146a8c9c0;

namespace BSScript {
class Object {
public:
    void FUN_1426ed160();
    unsigned FUN_1426ed210();
    void FUN_1426ebfa0();

    ~Object() { FUN_1426ebfa0(); }
    static void operator delete(void* object)
    {
        if (DAT_1438cce00 != 2)
            DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
        DAT_1438cc980.Deallocate(object, false);
    }
};
}

template<class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && object->FUN_1426ed210() == 0)
            delete object;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (other.ptr != ptr) {
            T* old = ptr;
            T* p = other.ptr;
            if (p)
                p->FUN_1426ed160();
            ptr = p;
            if (old && old->FUN_1426ed210() == 0)
                delete old;
        }
        return *this;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(data); }
    __forceinline void EraseSwap(unsigned index)
    {
        unsigned n = 1;
        unsigned avail = size - index - 1;
        if (avail < n)
            n = avail;
        Data()[index].~BSTSmartPointer<BSScript::Object>();
        MoveItems(data, index, size - n, n, 8);
        --size;
    }
};

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

namespace BSScript { namespace Internal {
class VirtualMachine;
}}
extern bool FUN_142741940(BSScript::Internal::VirtualMachine*, const BSTSmartPointer<BSScript::Object>&);

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    void ProcessResetQueue(float afTimeBudget);

    char pad0[0xbea8];
    BSSpinLock kObjectResetLock;
    BSTArray<BSTSmartPointer<Object>, BSTArrayHeapAllocator> kObjectsAwaitingReset;
};

// src: PC_PDB_2019 0x14273fd10
void VirtualMachine::ProcessResetQueue(float afTimeBudget)
{
    MemoryContext context(0x12);
    __int64 start = BSPrecisionTimer::GetTimer();
    __int64 budget = (__int64)(DAT_143845850 * afTimeBudget);
    BSAutoLock<BSSpinLock> lock(kObjectResetLock);
    unsigned i = 0;
    bool more;
    do {
        BSTSmartPointer<Object> pobj;
        if (i < kObjectsAwaitingReset.size && BSPrecisionTimer::GetTimer() - start <= budget) {
            more = true;
            pobj = kObjectsAwaitingReset.Data()[i];
            if (pobj.ptr) {
                if (FUN_142741940(this, pobj)) {
                    kObjectsAwaitingReset.EraseSwap(i);
                } else
                    ++i;
            }
        } else
            more = false;
    } while (more);
}
}}
}   // namespace f4m_14273fd10
