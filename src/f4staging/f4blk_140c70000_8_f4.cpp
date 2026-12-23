// src/f4staging/f4blk_140c70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c780d0
namespace f4m_140c780d0 {
class TESObjectREFR;  // src: PC_PDB_2019 0x140c780d0

// src: PC_PDB_2019 0x140c780d0
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;  // src: reasoned name for the packed handle value
};

// src: PC_PDB_2019 0x140c780d0
template <class Object, class Handle>
class BSPointerHandle : public Handle {};

// src: PC_PDB_2019 0x140c780d0
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// src: reasoned name for the callback's traversal result
enum RemoveResult {
    Stop,
    Keep
};

// src: reasoned name for the callback that stops at a matching reference
struct StopAtReference {
    const ReferenceHandle& target;

    RemoveResult operator()(const ReferenceHandle& handle) const
    {
        return handle.value == target.value ? Stop : Keep;
    }
};

// src: PC_PDB_2019 0x140c780d0
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item = nullptr) : item(item) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    T* item;  // src: reasoned name for the current element
};

// src: PC_PDB_2019 0x140c780d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        BSTArrayIterator<T> first(size == 0 ? nullptr : static_cast<T*>(this->data));
        return first;
    }

    BSTArrayIterator<T> end()
    {
        BSTArrayIterator<T> last(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
        return last;
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x140c780d0
template <>
template <>
void BSTArray<ReferenceHandle, BSTArrayHeapAllocator>::ConditionalRemove(
    const StopAtReference& aFunctor, bool /* abRemoveFast */)
{
    auto it = begin();
    RemoveResult result = Keep;
    for (; it != end() && result == Keep; ++it) {
        result = aFunctor(*it);
    }
}
}   // namespace f4m_140c780d0

// @f4 0x140c782e0
namespace f4m_140c782e0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// Something magic effects can be applied to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MagicTarget {
public:
    MagicTarget() : effects(0), dirty(false) {}
    virtual ~MagicTarget();

    void* effects;
    bool dirty;
};

class TESObjectREFR;

// Magic effects on an object that is not an actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NonActorMagicTarget : public BSExtraData, public MagicTarget {
public:
    NonActorMagicTarget();

    ~NonActorMagicTarget();
    TESObjectREFR* ref;
    BSTArray effectList;
    bool processing;
};

// src: modding community (Buffout 4 PDB)
NonActorMagicTarget::NonActorMagicTarget() : BSExtraData(0x32), processing(false)
{
    ref = 0;
}
}   // namespace f4m_140c782e0

// @f4 0x140c78350
namespace f4m_140c78350 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// Something magic effects can be applied to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MagicTarget {
public:
    MagicTarget() : effects(0), dirty(false) {}
    virtual ~MagicTarget();

    void* effects;
    bool dirty;
};

class TESObjectREFR;

// Magic effects on an object that is not an actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NonActorMagicTarget : public BSExtraData, public MagicTarget {
public:
    NonActorMagicTarget(TESObjectREFR* ref);

    ~NonActorMagicTarget();
    TESObjectREFR* ref;
    BSTArray effectList;
    bool processing;
};

// src: modding community (Buffout 4 PDB)
NonActorMagicTarget::NonActorMagicTarget(TESObjectREFR* ref) : BSExtraData(0x32), processing(false)
{
    this->ref = ref;
}
}   // namespace f4m_140c78350
