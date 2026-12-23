// src/f4staging/f4blk_140ef0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ef3010
namespace f4m_140ef3010 {
void FUN_140ef3010(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3010

// @f4 0x140ef3070
namespace f4m_140ef3070 {
void FUN_140ef3070(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3070

// @f4 0x140ef30d0
namespace f4m_140ef30d0 {
void FUN_140ef30d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef30d0

// @f4 0x140ef3130
namespace f4m_140ef3130 {
void FUN_140ef3130(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3130

// @f4 0x140ef3190
namespace f4m_140ef3190 {
void FUN_140ef3190(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3190

// @f4 0x140ef31f0
namespace f4m_140ef31f0 {
void FUN_140ef31f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef31f0

// @f4 0x140ef3250
namespace f4m_140ef3250 {
void FUN_140ef3250(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3250

// @f4 0x140ef32b0
namespace f4m_140ef32b0 {
void FUN_140ef32b0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef32b0

// @f4 0x140ef3310
namespace f4m_140ef3310 {
void FUN_140ef3310(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3310

// @f4 0x140ef3370
namespace f4m_140ef3370 {
void FUN_140ef3370(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3370

// @f4 0x140ef33d0
namespace f4m_140ef33d0 {
void FUN_140ef33d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef33d0

// @f4 0x140ef3430
namespace f4m_140ef3430 {
void FUN_140ef3430(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3430

// @f4 0x140ef3490
namespace f4m_140ef3490 {
void FUN_140ef3490(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3490

// @f4 0x140ef34f0
namespace f4m_140ef34f0 {
void FUN_140ef34f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef34f0

// @f4 0x140ef3550
namespace f4m_140ef3550 {
void FUN_140ef3550(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3550

// @f4 0x140ef35b0
namespace f4m_140ef35b0 {
void FUN_140ef35b0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef35b0

// @f4 0x140ef3610
namespace f4m_140ef3610 {
void FUN_140ef3610(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3610

// @f4 0x140ef3670
namespace f4m_140ef3670 {
void FUN_140ef3670(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3670

// @f4 0x140ef36d0
namespace f4m_140ef36d0 {
void FUN_140ef36d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef36d0

// @f4 0x140ef3730
namespace f4m_140ef3730 {
void FUN_140ef3730(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3730

// @f4 0x140ef3790
namespace f4m_140ef3790 {
void FUN_140ef3790(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3790

// @f4 0x140ef37f0
namespace f4m_140ef37f0 {
void FUN_140ef37f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef37f0

// @f4 0x140ef3850
namespace f4m_140ef3850 {
void FUN_140ef3850(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3850

// @f4 0x140ef38b0
namespace f4m_140ef38b0 {
void FUN_140ef38b0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef38b0

// @f4 0x140ef3910
namespace f4m_140ef3910 {
void FUN_140ef3910(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3910

// @f4 0x140ef3970
namespace f4m_140ef3970 {
void FUN_140ef3970(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3970

// @f4 0x140ef39d0
namespace f4m_140ef39d0 {
void FUN_140ef39d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef39d0

// @f4 0x140ef3a30
namespace f4m_140ef3a30 {
void FUN_140ef3a30(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3a30

// @f4 0x140ef3a90
namespace f4m_140ef3a90 {
void FUN_140ef3a90(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3a90

// @f4 0x140ef3af0
namespace f4m_140ef3af0 {
void FUN_140ef3af0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3af0

// @f4 0x140ef3b50
namespace f4m_140ef3b50 {
void FUN_140ef3b50(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3b50

// @f4 0x140ef3bb0
namespace f4m_140ef3bb0 {
void FUN_140ef3bb0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3bb0

// @f4 0x140ef3c10
namespace f4m_140ef3c10 {
void FUN_140ef3c10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3c10

// @f4 0x140ef3c70
namespace f4m_140ef3c70 {
void FUN_140ef3c70(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3c70

// @f4 0x140ef3cd0
namespace f4m_140ef3cd0 {
void FUN_140ef3cd0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3cd0

// @f4 0x140ef3d30
namespace f4m_140ef3d30 {
void FUN_140ef3d30(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3d30

// @f4 0x140ef3d90
namespace f4m_140ef3d90 {
void FUN_140ef3d90(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef3d90

// @f4 0x140ef3df0
namespace f4m_140ef3df0 {
class MagicItem;

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32> > MagicItemArray;
typedef BSTArrayIterator<MagicItem*> MagicItemIterator;

template<>
// src: PC_PDB_2019 0x140ef3df0
MagicItemIterator MagicItemArray::RemoveFast(MagicItemIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(MagicItem*));
    --size;
    return MagicItemIterator(*this, index);
}
}   // namespace f4m_140ef3df0

// @f4 0x140ef3eb0
namespace f4m_140ef3eb0 {
struct SmallArray_140ef3eb0
{
    uint32_t flags;             // 0x00: bit 31 = elements live inline at 0x08
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[32];
    };
    BSTArrayBase base;          // 0x28

    void* Data() { return (flags & 0x80000000) ? (void*)inlineData : heapData; }

    void FUN_140ef3eb0(uint32_t index, uint32_t count);
};

void SmallArray_140ef3eb0::FUN_140ef3eb0(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    uint32_t total = count;
    uint32_t remaining = size - index - count;
    if (remaining < count)
        count = remaining;
    uint32_t src = size - count;
    base.MoveItems(Data(), index, src, count, 8);
    base.size -= total;
}
}   // namespace f4m_140ef3eb0

// @f4 0x140ef3f10
namespace f4m_140ef3f10 {
// addr: 0x140ef3f10
// src: reasoned from PC_PDB_2019 0x140ef3f10 (BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::RemoveFast)
// Removes the item an iterator points at by swapping in the last one; returns an iterator to the same slot,
// or a null iterator when the array became empty.

// src: PC_PDB_2019 (BGSBehaviorRootData, 32 bytes, contents not needed here)
struct BGSBehaviorRootData_140ef3f10
{
    uint8_t pad[32];
};

// src: PC_PDB_2019 (BSTArrayIterator<BGSBehaviorRootData>, one item pointer)
class Iterator_140ef3f10
{
public:
    Iterator_140ef3f10() : pItem(0) {}
    Iterator_140ef3f10(BGSBehaviorRootData_140ef3f10* apItem) : pItem(apItem) {}
    Iterator_140ef3f10(const Iterator_140ef3f10& arOther) : pItem(arOther.pItem) {}

    BGSBehaviorRootData_140ef3f10* pItem;
};

// src: PC_PDB_2019 (BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>, reduced)
class Array_140ef3f10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140ef3f10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140ef3f10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140ef3f10();
        return Iterator_140ef3f10(pData + auiIndex);
    }

    void FUN_140ef3f80(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140ef3f10 FUN_140ef3f10(Iterator_140ef3f10 aWhere);

    void* pAllocator;                       // 00
    BGSBehaviorRootData_140ef3f10* pData;   // 08
    uint32_t uiCapacity;                    // 10
    uint32_t uiPad;                         // 14
    uint32_t uiSize;                        // 18
};

Iterator_140ef3f10 Array_140ef3f10::FUN_140ef3f10(Iterator_140ef3f10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_140ef3f80(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140ef3f10

// @f4 0x140ef3f80
namespace f4m_140ef3f80 {
class BSFixedString {
public:
    ~BSFixedString();
    uint64_t data;
};

struct Elem_140ef3f80 {
    BSFixedString s1;
    BSFixedString s2;
    uint8_t unk10[0x10];
};

struct Arr_140ef3f80 {
    uint8_t unk00[8];
    Elem_140ef3f80* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
};

void FUN_140ef3f80(Arr_140ef3f80* arr, uint32_t index, uint32_t count) {
    uint32_t rem = arr->base.size - index - count;
    uint32_t moveCount = count;
    if (rem < count) {
        moveCount = rem;
    }
    Elem_140ef3f80* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            it->s2.~BSFixedString();
            it->s1.~BSFixedString();
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->data, index, arr->base.size - moveCount, moveCount, sizeof(Elem_140ef3f80));
    arr->base.size -= count;
}
}   // namespace f4m_140ef3f80
