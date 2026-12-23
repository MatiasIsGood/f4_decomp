// src/f4staging/f4blk_142580000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14258ba60
namespace f4m_14258ba60 {
struct forward_iterator_tag {
};

struct IntVector;
void FUN_142589810(IntVector* vector, int32_t* where, const int32_t* first, const int32_t* last, forward_iterator_tag tag);

struct IntIterator {
    __forceinline IntIterator(int32_t* ptr) : ptr(ptr) {}

    int32_t* ptr;
};

struct IntVector {
    IntIterator FUN_14258ba60(IntIterator where, const int32_t* first, const int32_t* last);

    int32_t* begin;
    int32_t* end;
    int32_t* capacity;
};

// src: VS2012 <vector> (insert(where, first, last))
IntIterator IntVector::FUN_14258ba60(IntIterator where, const int32_t* first, const int32_t* last) {
    ptrdiff_t offset = where.ptr - begin;
    forward_iterator_tag tag;
    FUN_142589810(this, where.ptr, first, last, tag);
    return IntIterator(begin + offset);
}
}   // namespace f4m_14258ba60

// @f4 0x14258bf50
namespace f4m_14258bf50 {
void FUN_14258a390(char* first, char* middle, char* last, ptrdiff_t* unused1, char* unused2);

// Rotates the byte range so that `middle` becomes its first element, and returns where the old first element ends up.
char* FUN_14258bf50(char* first, char* middle, char* last)
{
    if (first != middle && middle != last) {
        FUN_14258a390(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_14258bf50

// @f4 0x14258bfa0
namespace f4m_14258bfa0 {
extern "C" void FUN_14258a4b0(void* dst, void* src, void* end, uint32_t flags, uint64_t extra);

extern "C" void* FUN_14258bfa0(void* dst, void* src, void* end)
{
    if (dst != src && src != end) {
        FUN_14258a4b0(dst, src, end, 0, 0);
    }
    uint64_t count = (static_cast<uint8_t*>(end) - static_cast<uint8_t*>(src)) >> 2;
    return static_cast<uint8_t*>(dst) + count * 4;
}
}   // namespace f4m_14258bfa0
