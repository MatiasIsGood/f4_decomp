// src/f4staging/f4blk_140e80000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140e885b0
namespace f4m_140e885b0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e885b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Names one animation subgraph.  src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

// src: PC_PDB_2019 SubGraphIdleRootData
struct SubGraphIdleRootData {
    SubGraphIdleRootData(const SubgraphIdentifier& aSubGraphID, const BSFixedString& aIdleRootName, bool abForFirstPerson)
        : SubGraphID(aSubGraphID), IdleRootName(aIdleRootName), cCount(0), cActiveCount(0), bForFirstPerson(abForFirstPerson)
    {
    }

    SubgraphIdentifier SubGraphID;
    BSFixedString IdleRootName;
    uint8_t cCount;
    uint8_t cActiveCount;
    bool bForFirstPerson;
};

// A BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140e885b0
class Unknown140e885b0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Builds a SubGraphIdleRootData at the end; returns its index.  src: PC_PDB_2019 0x140e885b0
    uint32_t FUN_140e885b0(const SubgraphIdentifier& aP0, const BSFixedString& aP1, bool aP2);
};

uint32_t Unknown140e885b0Array::FUN_140e885b0(const SubgraphIdentifier& aP0, const BSFixedString& aP1, bool aP2)
{
    Unknown140e885b0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(SubGraphIdleRootData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<SubGraphIdleRootData*>(data) + index) SubGraphIdleRootData(aP0, aP1, aP2);
    }
    return index;
}
}   // namespace f4m_140e885b0

// @f4 0x140e88660
namespace f4m_140e88660 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1>
    uint32_t Add(A1 first);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019 0x140e88660
template <>
template <>
uint32_t BSTArray<BSFixedString, BSScrapArrayAllocator>::Add<const BSFixedString&>(const BSFixedString& first)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(data) + index) BSFixedString(first);
    }
    return index;
}
}   // namespace f4m_140e88660

// @f4 0x140e88790
namespace f4m_140e88790 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes; its destructor and pointer comparison)
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 (SubGraphIdleRootData, 24 bytes: the root's name at 0x8, two flags at 0x10 and 0x11; names assumed)
struct SubGraphIdleRootData
{
    void* pRoot;
    BSFixedString strName;              // 0x08
    unsigned char ucLoading;            // 0x10
    unsigned char ucReferenceCount;     // 0x11
};

// The lambda in AIProcess_MiddleHigh.cpp that marks the roots that are referenced and no longer loading.
class lambda_405b5eaf775c73550d65684c6abb5d81
{
public:
    BSContainer::ForEachResult operator()(const SubGraphIdleRootData& arData, bool& rbRemove) const
    {
        if (arData.ucReferenceCount > 0 && !arData.ucLoading)
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140e88790
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<SubGraphIdleRootData>::ConditionalRemove<lambda_405b5eaf775c73550d65684c6abb5d81>(
    const lambda_405b5eaf775c73550d65684c6abb5d81& aFunctor, bool abRemoveFast);
}   // namespace f4m_140e88790
