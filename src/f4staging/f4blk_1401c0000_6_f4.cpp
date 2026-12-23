// src/f4staging/f4blk_1401c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1401c66a0
namespace f4m_1401c66a0 {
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

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// One piece of extra data.  src: RTTI
class BSExtraData;

// A lock that many readers or one writer can hold.  src: RTTI; layout src: reasoned (8 bytes)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void FUN_141b10930();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void FUN_141b10bf0();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB, name)
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

// The extra data entries of a list.  src: RTTI; layout src: reasoned (0x18 bytes)
class BaseExtraList {
public:
    // BaseExtraList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* FUN_140080680(uint8_t type);

    uint8_t pad00[0x18];
};

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetByType: the extra data of one type, read under the list's lock.  src: modding community
    // (CommonLibF4, name)
    BSExtraData* GetByType(uint8_t type)
    {
        BSAutoReadLock locker(&lock);
        return list.FUN_140080680(type);
    }

    uint8_t pad00[0x8];
    BaseExtraList list;     // src: reasoned (+0x8)
    BSReadWriteLock lock;   // src: reasoned (+0x20)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Finds extra data of one type on the equipped stack.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct FindEquippedExtraDataFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if ((stack.flags & 7) != 0) {
            found = stack.extra->GetByType(type);
            return BSContainer::kStop;
        }
        ++stackIndex;
        return BSContainer::kContinue;
    }

    BSExtraData* found;
    int32_t stackIndex;  // src: reasoned (+0x8)
    uint8_t type;        // src: reasoned (+0xc)
};

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindEquippedExtraDataFunctor>(FindEquippedExtraDataFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1401c66a0
