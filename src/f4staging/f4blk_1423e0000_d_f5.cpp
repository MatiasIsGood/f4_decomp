// src/f4staging/f4blk_1423e0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1423edb90
namespace f4m_1423edb90 {
namespace Scaleform {

struct ArrayDefaultPolicy {};


class Range
{
public:
    __int64             Index;
    unsigned __int64    Length;

    Range() : Index(0), Length(0) {}
    Range(__int64 index, unsigned __int64 length) : Index(index), Length(length) {}

    __int64 MoveIndex(__int64 delta)
    {
        delta = (delta > (__int64)Length) ? (__int64)Length : delta;
        Index += delta;
        Length = (unsigned __int64)(Length - delta);
        return Index;
    }
    __int64 MoveRange(__int64 delta) { Index += delta; return Index; }
    unsigned __int64 ShrinkRange(unsigned __int64 lengthDelta)
    {
        if (lengthDelta > Length)
            Length = 0;
        else
            Length -= lengthDelta;
        return Length;
    }
    __int64 NextIndex() const  { return Index + (__int64)Length; }
    __int64 LastIndex() const  { return Index + (__int64)Length - 1; }
    __int64 FirstIndex() const { return Index; }
    bool IsEmpty() const { return Length == 0; }

    bool Contains(__int64 index) const
    {
        return (index >= Index && index <= LastIndex());
    }
    bool Contains(const Range& r) const
    {
        return (r.Index >= Index && r.LastIndex() <= LastIndex());
    }
    int CompareTo(__int64 index) const
    {
        if (Contains(index))
            return 0;
        if (index < Index)
            return int(Index - index);
        else
            return int(LastIndex() - index);
    }
};

template <class T>
class RangeData : public Range
{
    T Data;
public:
    RangeData() {}
    RangeData(__int64 index, unsigned __int64 length, const T& data)
        : Range(index, length), Data(data) {}
    T& GetData() { return Data; }
    const T& GetData() const { return Data; }
    void SetData(const T& data) { Data = data; }
};

template <class T, int SID>
struct AllocatorLH
{
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void Destruct(T* p) { p->~T(); }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    T*                  Data;
    unsigned __int64    Size;
    SizePolicy          Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void Resize(unsigned __int64 newSize);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    typedef typename ArrayData::AllocatorType Allocator;

    ArrayData Data;

    unsigned __int64 GetSize() const { return Data.Size; }
    void Clear() { Data.Resize(0); }
    ValueType& operator[](unsigned __int64 index) { return Data.Data[index]; }
    const ValueType& operator[](unsigned __int64 index) const { return Data.Data[index]; }

    void RemoveAt(unsigned __int64 index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            Allocator::Destruct(Data.Data + index);
            memmove(Data.Data + index, Data.Data + index + 1,
                    sizeof(ValueType) * (Data.Size - 1 - index));
            --Data.Size;
        }
    }
    void InsertAt(unsigned __int64 index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            memmove(Data.Data + index + 1, Data.Data + index,
                    sizeof(ValueType) * (Data.Size - 1 - index));
        }
        Allocator::Construct(Data.Data + index, val);
    }
};

template <class T, int SID, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > {};

template <class T, class Array>
class RangeDataArray
{
    unsigned __int64 FindNearestRangeIndex(__int64 index) const
    {
        if (Ranges.GetSize() == 0)
            return 0;
        unsigned __int64 lower = 0;
        unsigned __int64 upper = Ranges.GetSize() - 1;
        unsigned __int64 lowest = 0;
        unsigned __int64 mid = 0;
        while (lower < upper && upper != (unsigned __int64)-1)
        {
            mid = (lower + upper) >> 1;
            int cmpRes = Ranges[mid].CompareTo(index);
            if (cmpRes == 0)
                return mid;
            if (cmpRes < 0)
            {
                lowest = lower;
                lower = mid + 1;
            }
            else
                upper = mid - 1;
        }
        if (lower == upper && Ranges[lower].CompareTo(index) == 0)
            return lower;
        for (; lowest < upper; ++lowest)
        {
            if (Ranges[lowest + 1].CompareTo(index) >= 0)
                break;
        }
        return lowest;
    }
public:
    typedef RangeData<T> TypedRangeData;
    typedef Array RangeArrayType;

    RangeArrayType Ranges;

    unsigned __int64 Count() const { return Ranges.GetSize(); }
    TypedRangeData& operator[](unsigned __int64 position) { return Ranges[position]; }
    const TypedRangeData& operator[](unsigned __int64 position) const { return Ranges[position]; }

    class Iterator
    {
    public:
        RangeDataArray<T, Array>*   pArray;
        __int64                     Index;

        explicit Iterator(RangeDataArray<T, Array>& arr) : pArray(&arr), Index(0) {}
        Iterator(RangeDataArray<T, Array>& arr, bool)
            : pArray(&arr), Index(pArray->Count() - 1) {}

        void InsertBefore(const TypedRangeData& range) { pArray->Ranges.InsertAt(Index, range); }
        void InsertAfter(const TypedRangeData& range) { pArray->Ranges.InsertAt(Index + 1, range); }
        void Remove()
        {
            if (Index >= 0 && (unsigned __int64)Index < pArray->Count())
                pArray->Ranges.RemoveAt(Index);
        }
    public:
        Iterator(const Iterator& it) : pArray(it.pArray), Index(it.Index) {}
        Iterator() : pArray(0), Index(-1) {}

        Iterator& operator++()
        {
            if (Index < (__int64)pArray->Count())
                ++Index;
            return *this;
        }
        Iterator operator+(__int64 delta) const
        {
            Iterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if ((unsigned __int64)(Index + delta) >= pArray->Count())
                it.Index = (__int64)pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }
        TypedRangeData& operator*() { return (*pArray)[Index]; }
        TypedRangeData* operator->() { return &(*pArray)[Index]; }
        bool IsFinished() const
        {
            return Index < 0 || (unsigned __int64)Index >= pArray->Count();
        }
    };

    Iterator Begin() { return Iterator(*this); }
    Iterator GetIteratorByNearestIndex(__int64 index)
    {
        return Begin() + FindNearestRangeIndex(index);
    }
    void ClearRange(__int64 startPos, unsigned __int64 length);
};

// src: PC_PDB_2019 0x1423edb90
void RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> >::ClearRange(
    __int64 startPos, unsigned __int64 length)
{
    if (Count() == 0)
        return;

    Iterator it = GetIteratorByNearestIndex(startPos);
    if (length == (unsigned __int64)-1)
        length = 0x7fffffffffffffffLL - startPos;

    if (it->Contains(Range(startPos, length)))
    {
        if (it->Index == startPos)
        {
            it->MoveIndex((__int64)length);
            if (it->IsEmpty())
                it.Remove();
            else
                ++it;
        }
        else if (it->NextIndex() > startPos + (__int64)length)
        {
            TypedRangeData r = *it;
            it->ShrinkRange(it->NextIndex() - startPos);
            r.MoveIndex((__int64)(it->Length + length));
            ++it;
            it.InsertBefore(r);
            ++it;
        }
        else
        {
            it->ShrinkRange(length);
            ++it;
            ++it;
        }
    }
    else if (it->Contains(startPos))
    {
        it->ShrinkRange(it->NextIndex() - startPos);
        ++it;
        ++it;
    }
    // Q14: the game evaluates CompareTo here and both paths advance the iterator
    else if (it->CompareTo(startPos) > 0)
        ++it;
    else
        ++it;

    while (!it.IsFinished() && Range(startPos, length).Contains(*it))
        it.Remove();
    if (!it.IsFinished() && it->Contains(startPos + (__int64)length - 1))
        it->MoveIndex(startPos + (__int64)length - it->Index);
}

} // namespace Scaleform
}   // namespace f4m_1423edb90
