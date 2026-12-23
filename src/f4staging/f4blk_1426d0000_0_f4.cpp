// src/f4staging/f4blk_1426d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426d0280
namespace f4m_1426d0280 {
// 0x730-byte record; its constructor is out of line.
struct Record
{
    uint8_t bytes[0x730];

    Record() { FUN_142672740(); }
    Record* FUN_142672740();
};

// Heap storage for records, laid out as first/last/end pointers.
struct RecordVector
{
    Record* first;
    Record* last;
    Record* end;

    void FUN_1426cfe30(size_t extra);

    bool Empty() const { return first == last; }
    void Construct(Record* where) { new (where) Record(); }
    void EmplaceBack()
    {
        if (last == end)
            FUN_1426cfe30(1);
        Construct(last);
        ++last;
    }
};

// Small vector: a heap vector of records plus one record stored inline.
struct RecordList
{
    RecordVector heap;
    size_t count;
    Record inlineRecords[1];

    void FUN_1426cfb10(size_t newCount);
    Record* FUN_1426d0280();
};

// Appends a default-constructed record and returns it. While the heap vector is empty the
// first record lives inline; a second one moves the inline record to the heap first.
Record* RecordList::FUN_1426d0280()
{
    if (!heap.Empty())
    {
        heap.EmplaceBack();
        Record* last = heap.last;
        count = last - heap.first;
        return last - 1;
    }
    size_t newCount = count + 1;
    if (newCount > 1)
    {
        FUN_1426cfb10(newCount);
        heap.EmplaceBack();
        Record* last = heap.last;
        count = last - heap.first;
        return last - 1;
    }
    Record* record = new (&inlineRecords[newCount - 1]) Record();
    ++count;
    return record;
}
}   // namespace f4m_1426d0280
