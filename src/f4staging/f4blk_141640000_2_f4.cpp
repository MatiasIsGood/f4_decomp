// src/f4staging/f4blk_141640000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141642590
namespace f4m_141642590 {
// src: PC_PDB_2019 0x141642590

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the size, 0x18)
class BShkbAnimationGraph
{
public:
    struct PushedSpeedContourInfo
    {
        uint8_t unknown000[0x18];
    };
};

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex and the two Insert
// overloads with their parameters); the inline members with their bodies as the template defines them; an empty array
// gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    bool Insert(unsigned int aiIndex, const T& aValue);

    BSTArrayIterator<T> Insert(BSTArrayIterator<T> aWhere, const T& aValue);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo>
BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::Insert(
    BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo> aWhere,
    const BShkbAnimationGraph::PushedSpeedContourInfo& aValue)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    if (!Insert(uiIndex, aValue))
        return end();
    return BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo>(
        static_cast<BShkbAnimationGraph::PushedSpeedContourInfo*>(QBuffer()) + uiIndex);
}
}   // namespace f4m_141642590

// @f4 0x141642640
namespace f4m_141642640 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

private:
    const char* entry;
};

struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

class BShkbAnimationGraph {
public:
    struct PushedSpeedContourInfo {
        SubgraphIdentifier subgraph;
        BSFixedString contourName;
        bool active;
    };
};

static_assert(sizeof(BShkbAnimationGraph::PushedSpeedContourInfo) == 24, "speed contour element size");

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    void* GetData() { return usesLocalStorage ? local : heap; }
    uint32_t GetCapacity() const { return capacity; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

// BSTArrayBase::InsertUninitialized
bool FUN_141b10e10(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t index, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool Insert(uint32_t index, const T& item);

private:
    bool InsertUninitialized(uint32_t index)
    {
        const uint32_t capacity = this->GetCapacity();
        void* data = this->GetData();
        const BSTArrayAllocatorFunctor<Allocator> allocator(this);
        // The shared array base exposes its sole data member, but not this operation.
        BSTArrayBase& base = reinterpret_cast<BSTArrayBase&>(this->size);
        return FUN_141b10e10(base, allocator, data, capacity, index, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141642640
template <>
bool BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::Insert(
    uint32_t index, const BShkbAnimationGraph::PushedSpeedContourInfo& item)
{
    const bool inserted = InsertUninitialized(index);
    if (inserted)
        new (static_cast<BShkbAnimationGraph::PushedSpeedContourInfo*>(GetData()) + index)
            BShkbAnimationGraph::PushedSpeedContourInfo(item);
    return inserted;
}
}   // namespace f4m_141642640
