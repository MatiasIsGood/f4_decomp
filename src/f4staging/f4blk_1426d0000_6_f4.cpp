// src/f4staging/f4blk_1426d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426d6b50
namespace f4m_1426d6b50 {
// src: vector reserve diagnostic and fixed-vector storage layout
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*); }
extern void (*DAT_1465a34c0)(void*);
struct Buffer {
    char* first;
    char* last;
    char* limit;
    ~Buffer() {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};
struct Record {
    Buffer firstBuffer;
    char firstInline[0x58];
    Buffer secondBuffer;
    char recordData[0x138];
};
struct RecordVector {
    Record* first;
    Record* last;
    Record* limit;
    size_t localCount;
    Record local[1];
    void FUN_1426d6fb0(size_t count);
    void FUN_1426d7870(Record& record);
    void FUN_1426d6b50(size_t capacity);
};
void RecordVector::FUN_1426d6b50(size_t capacity) {
    if (static_cast<size_t>(limit - first) < capacity) {
        if (capacity > size_t(-1) / sizeof(Record))
            std::_Xlength_error("vector<T> too long");
        FUN_1426d6fb0(capacity);
    }
    for (size_t i = 0; i < localCount; ++i)
        FUN_1426d7870(local[i]);
    for (size_t i = 0; i < localCount; ++i)
        local[i].~Record();
}
}   // namespace f4m_1426d6b50
