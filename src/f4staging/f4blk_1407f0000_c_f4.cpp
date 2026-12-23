// src/f4staging/f4blk_1407f0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1407fc240
namespace f4m_1407fc240 {
struct PackedRecord;
void FUN_1407ec510(PackedRecord* record, const PackedRecord* other);

struct PackedRecord {
    PackedRecord(const PackedRecord& other) { FUN_1407ec510(this, &other); }

    uint8_t unk00[0x38];
};

struct PackedRecordArray {
    PackedRecord* data;
};

// Copy-constructs count records from value starting at index.
void FUN_1407fc240(PackedRecordArray* array, uint32_t index, uint32_t count, const PackedRecord* value) {
    PackedRecord* record = &array->data[index];
    for (uint32_t i = 0; i < count; ++i, ++record) {
        if (record) {
            new (record) PackedRecord(*value);
        }
    }
}
}   // namespace f4m_1407fc240

// @f4 0x1407fc350
namespace f4m_1407fc350 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class TESObjectREFR;

// src: PC_PDB_2019 (class and member names).  Reasoned field: the running flag.
class TESQuest {
public:
    bool IsRunning() const { return ((usFlags >> 15) & 1) != 0; }
    void CompleteREFSceneAction(TESObjectREFR* apRef);

    uint8_t unk000[0xf4];
    uint16_t usFlags;
};

// src: PC_PDB_2019 (class and field names)
class BGSStoryTeller {
public:
    class CompleteQuestSceneActionsforReferenceFunctor {
    public:
        BSContainer::ForEachResult operator()(TESQuest* apQuest)
        {
            ScopedMemoryContext context(114);
            if (apQuest && apQuest->IsRunning()) {
                apQuest->CompleteREFSceneAction(pRef);
            }
            return BSContainer::Continue;
        }

        TESObjectREFR* pRef;
    };
};

// src: PC_PDB_2019 0x1407fc350
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<TESQuest*, BSTArrayHeapAllocator>::ForEach(BGSStoryTeller::CompleteQuestSceneActionsforReferenceFunctor&);
}   // namespace f4m_1407fc350

// @f4 0x1407fcdc0
namespace f4m_1407fcdc0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BGSStoryEvent {
public:
    // src: PC_PDB_2019
    BGSStoryEvent(const BGSStoryEvent& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: PC_PDB_2019 0x1407fcdc0
template <>
uint32_t BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::Add(const BGSStoryEvent& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEvent));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSStoryEvent*>(data) + index) BGSStoryEvent(value);
    }
    return index;
}
}   // namespace f4m_1407fcdc0
