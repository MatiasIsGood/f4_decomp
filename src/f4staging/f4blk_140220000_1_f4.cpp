// src/f4staging/f4blk_140220000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140221ad0
namespace f4m_140221ad0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace Workshop {
// A node of the workshop build menu.  src: modding community (Buffout 4 PDB)
class WorkshopMenuNode {
public:
    // The child nodes.  src: modding community (Buffout 4 PDB, name); layout src: shared header
    struct ChildArray {
        ~ChildArray() { FUN_1402385f0(); }

        // BSTArray<Workshop::WorkshopMenuNode*,BSTArrayHeapAllocator>::~BSTArray  // src: modding community (Buffout 4 PDB)
        void FUN_1402385f0();

        uint8_t storage[0x18];
    };

    ~WorkshopMenuNode() { FUN_1401f8940(); }

    // Workshop::WorkshopMenuNode::Clear  // src: modding community (Buffout 4 PDB)
    void FUN_1401f8940();

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    uint8_t pad00[0x10];
    ChildArray children;  // src: reasoned (+0x10)
};
}

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode> >(
    BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode>& functor)
{
    for (Workshop::WorkshopMenuNode*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140221ad0
