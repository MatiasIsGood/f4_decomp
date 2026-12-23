// src/f4staging/f4blk_1427b0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1427b0050
namespace f4m_1427b0050 {
namespace BSPrecomputedVisibility { class TomeCollection; }
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& a_other);
    T* ptr;
};

typedef BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> TomePointer_1427b0050;

class Loader_1427b0050 {
public:
    virtual ~Loader_1427b0050();

    uint8_t unk08[0x28];
    volatile long refCount;           // +0x30
    uint32_t unk34;
    uint64_t unk38;
    TomePointer_1427b0050 tomes;      // +0x40
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
    void StageTomeBuildJobResult();

public:
    uint8_t unk00[0x30];
    BSSpinLock lock;                  // +0x30
    uint8_t unk38[0xd0 - 0x38];
    Loader_1427b0050* loader;         // +0xd0
    uint8_t unkd8[0x10];
    TomePointer_1427b0050 tomes;      // +0xe8
};
}

// src: PC_PDB_2019 0x1427b0050
// Takes the build job's tome collection (under the lock) when it has one, then drops the job.
void BSPrecomputedVisibility::MultiCellVisibilityData::StageTomeBuildJobResult()
{
    if (loader->tomes.ptr) {
        {
            BSAutoLock<BSSpinLock> guard(lock);
            tomes = loader->tomes;
        }
    }
    Loader_1427b0050* old = this->loader;
    if (old) {
        this->loader = 0;
        const long count = _InterlockedDecrement(&old->refCount);
        if (count == 0) {
            delete old;
        }
    }
}
}   // namespace f4m_1427b0050

// @f4 0x1427b00f0
namespace f4m_1427b00f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* a_ptr) : ptr(a_ptr)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    BSTSmartPointer(const BSTSmartPointer& a_other) : ptr(a_other.ptr)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& a_other)
    {
        T* old = ptr;
        if (a_other.ptr != old) {
            if (a_other.ptr) {
                _InterlockedIncrement(&a_other.ptr->refCount);
            }
            ptr = a_other.ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* operator->() const { return ptr; }

    T* ptr;
};

extern "C" long _InterlockedIncrement(long*);
extern "C" long _InterlockedDecrement(long*);

struct ArrayStandIn
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_1427b5400(ArrayStandIn* a_array, uint32_t a_index, uint32_t a_count);

struct Source
{
    long refCount;
};

class Node_FUN_1427ad260
{
public:
    void* operator new(size_t a_size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(a_size, 0, false);
    }

    void operator delete(void* a_memory)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(a_memory, false);
    }

    Node_FUN_1427ad260();
    ~Node_FUN_1427ad260() { FUN_1427ad340(); }

    void FUN_1427ad340();
    void FUN_1427ad400(ArrayStandIn* a_items);
    void FUN_1427ad500(BSTSmartPointer<Source> a_source);

    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct MemoryContextScope
{
    MemoryContextScope(uint32_t a_context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTSmartPointer<Node_FUN_1427ad260> node;
    BSTSmartPointer<Source> source;
    ArrayStandIn items;

    void FUN_1427b00f0();
};

void Owner::FUN_1427b00f0()
{
    MemoryContextScope context(39);
    BSTSmartPointer<Node_FUN_1427ad260> created(new Node_FUN_1427ad260());
    created->FUN_1427ad400(&items);
    created->FUN_1427ad500(source);
    if (items.allocator.data) {
        FUN_1427b5400(&items, 0, items.base.size);
        items.allocator.Deallocate();
        items.base.size = 0;
    }
    node = created;
}
}   // namespace f4m_1427b00f0
