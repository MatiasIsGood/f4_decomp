// src/f4staging/f4blk_142560000_f_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14256f970
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14256f970 {
#define BSTARRAY_SPECIAL_MEMBERS


class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const char* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arOther)
    {
        Set(arOther.pString ? arOther.pString : "", 0);
        return *this;
    }

    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}

    const T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> FUN_140b5efe0() const;
    BSTArrayConstIterator<T> end() const;
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    bool Reserve(uint32_t auiCount)
    {
        if (Allocator::capacity < auiCount)
            return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, auiCount, sizeof(T));
        return true;
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

struct BSStringArrayIter {
    const BSString* p;
    BSStringArrayIter(const BSString* ptr) : p(ptr) {}
    bool operator!=(const BSStringArrayIter& o) const { return p != o.p; }
    BSStringArrayIter& operator++() { ++p; return *this; }
    const BSString& operator*() const { return *p; }
};

// src: PC_PDB_2019 0x14256f970
template <>
template <>
bool BSTArray<BSString, BSTArrayHeapAllocator>::CopyTo<BSString, BSTArrayHeapAllocator>(BSTArray<BSString, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BSTArrayConstIterator<BSString> itObj = FUN_140b5efe0();
        BSTArrayConstIterator<BSString> lastObj = end();
        for (BSStringArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            arDestArray[index++] = *it;
        }
        arDestArray.SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BSTArrayConstIterator<BSString> itObj = FUN_140b5efe0();
        BSTArrayConstIterator<BSString> lastObj = end();
        for (BSStringArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index++] = *it;
            }
            else
            {
                arDestArray.Add(*it);
            }
        }
    }

    return true;
}
}   // namespace f4m_14256f970
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256fae0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14256fae0 {
#define BSTARRAY_SPECIAL_MEMBERS


class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const char* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arOther)
    {
        Set(arOther.pString ? arOther.pString : "", 0);
        return *this;
    }

    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
class BNetImage
{
public:
    BSString kURL;
    uint64_t unk10;
};
}

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}

    const T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> FUN_140b5f000() const;
    BSTArrayConstIterator<T> end() const;
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    bool Reserve(uint32_t auiCount)
    {
        if (Allocator::capacity < auiCount)
            return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, auiCount, sizeof(T));
        return true;
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

struct BNetImageArrayIter {
    const BSPlatform::BNetImage* p;
    BNetImageArrayIter(const BSPlatform::BNetImage* ptr) : p(ptr) {}
    bool operator!=(const BNetImageArrayIter& o) const { return p != o.p; }
    BNetImageArrayIter& operator++() { ++p; return *this; }
    const BSPlatform::BNetImage& operator*() const { return *p; }
};

// src: PC_PDB_2019 0x14256fae0
template <>
template <>
bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BNetImage, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BSTArrayConstIterator<BSPlatform::BNetImage> itObj = FUN_140b5f000();
        BSTArrayConstIterator<BSPlatform::BNetImage> lastObj = end();
        for (BNetImageArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            arDestArray[index++] = *it;
        }
        arDestArray.SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BSTArrayConstIterator<BSPlatform::BNetImage> itObj = FUN_140b5f000();
        BSTArrayConstIterator<BSPlatform::BNetImage> lastObj = end();
        for (BNetImageArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index++] = *it;
            }
            else
            {
                arDestArray.Add(*it);
            }
        }
    }

    return true;
}
}   // namespace f4m_14256fae0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256fc90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14256fc90 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform
{
    namespace BSUserContent
    {
        class ReleaseNote
        {
        public:
            ReleaseNote& operator=(const ReleaseNote& arOther);
            char pad00[0x58];
        };
    }
}

template <class T>
class BSTArrayConstIterator
{
public:
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayConstIterator() : pCurrent(0) {}
    const T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const_iterator FUN_140b7a500() const;   // begin()
    const_iterator end() const;
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256fc90
template <>
template <>
bool BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        {
            const const_iterator& rBegin = FUN_140b7a500();
            const const_iterator& rEnd = end();
            for (const_iterator kIter = rBegin, kEnd = rEnd; kIter != kEnd; ++kIter)
                arDestArray[uiIndex++] = *kIter;
        }
        arDestArray.SetSize(size);
        return true;
    }

    const uint32_t uiCapacity = arDestArray.capacity;
    if (uiCapacity < size)
    {
        const bool bAllocated = arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPlatform::BSUserContent::ReleaseNote));
        if (!bAllocated)
            return bAllocated;
    }

    const uint32_t uiDestSize = arDestArray.size;
    uint32_t uiIndex = 0;
    {
        const const_iterator& rBegin = FUN_140b7a500();
        const const_iterator& rEnd = end();
        for (const_iterator kIter = rBegin, kEnd = rEnd; kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
    }
    return true;
}
}   // namespace f4m_14256fc90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256fde0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14256fde0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
    enum BNetPlatform {
        kNone = 0
    };
}

struct BNetPlatformConstIter {
    const BSPlatform::BNetPlatform* p;
    BNetPlatformConstIter() : p(0) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BNetPlatformConstIter FUN_140b7a520() const;
    BNetPlatformConstIter FUN_140b7a700() const;
    bool FUN_142571960(uint32_t newSize);

    BNetPlatformConstIter begin() const { return FUN_140b7a520(); }
    BNetPlatformConstIter end() const { return FUN_140b7a700(); }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::data)[index];
    }

    bool Reserve(uint32_t count)
    {
        if (Allocator::capacity < count)
        {
            return BSTArrayBase::SetAllocSize(
                BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, count, sizeof(T));
        }
        return true;
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            new (&(*this)[idx]) T(item);
        }
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256fde0
template <>
template <>
bool BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>(
    BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>& arDestArray) const
{
    struct Iter {
        const BSPlatform::BNetPlatform* p;
        Iter(const BSPlatform::BNetPlatform* ptr) : p(ptr) {}
        bool operator!=(const Iter& o) const { return p != o.p; }
        Iter& operator++() { ++p; return *this; }
        const BSPlatform::BNetPlatform& operator*() const { return *p; }
    };

    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            arDestArray[index] = *it;
            ++index;
        }
        arDestArray.FUN_142571960(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index] = *it;
                ++index;
            }
            else
            {
                arDestArray.PushBack(*it);
            }
        }
    }

    return true;
}
}   // namespace f4m_14256fde0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256ff60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14256ff60 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
    namespace BSUserContent {
        enum DLC {
            kDLCNone = 0
        };
    }
}

struct BNetPlatformConstIter {
    const BSPlatform::BSUserContent::DLC* p;
    BNetPlatformConstIter() : p(0) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BNetPlatformConstIter FUN_140b7a560() const;
    BNetPlatformConstIter FUN_140b7a760() const;
    bool FUN_1425719f0(uint32_t newSize);

    BNetPlatformConstIter begin() const { return FUN_140b7a560(); }
    BNetPlatformConstIter end() const { return FUN_140b7a760(); }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::data)[index];
    }

    bool Reserve(uint32_t count)
    {
        if (Allocator::capacity < count)
        {
            return BSTArrayBase::SetAllocSize(
                BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, count, sizeof(T));
        }
        return true;
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            new (&(*this)[idx]) T(item);
        }
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256ff60
template <>
template <>
bool BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>(
    BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>& arDestArray) const
{
    struct Iter {
        const BSPlatform::BSUserContent::DLC* p;
        Iter(const BSPlatform::BSUserContent::DLC* ptr) : p(ptr) {}
        bool operator!=(const Iter& o) const { return p != o.p; }
        Iter& operator++() { ++p; return *this; }
        const BSPlatform::BSUserContent::DLC& operator*() const { return *p; }
    };

    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            arDestArray[index] = *it;
            ++index;
        }
        arDestArray.FUN_1425719f0(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index] = *it;
                ++index;
            }
            else
            {
                arDestArray.PushBack(*it);
            }
        }
    }

    return true;
}
}   // namespace f4m_14256ff60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
