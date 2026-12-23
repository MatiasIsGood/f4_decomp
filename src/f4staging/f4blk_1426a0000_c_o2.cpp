// src/f4staging/f4blk_1426a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426ac400
namespace f4m_1426ac400 {
struct Err_1426ac400 {
    uint64_t pad00;
    uint64_t code;      // 0x08
    uint8_t flag;       // 0x10
};

struct Parser_1426ac400 {
    void* node;             // 0x00
    Err_1426ac400* err;     // 0x08
    int FUN_1426ac400();
};

int FUN_14269f8a0(void* node, const char* key, int* out);
void* FUN_14259b740(void* p);
void FUN_1425fc510(void* err, void* msg, void* extra);
extern const char DAT_142e7ea14[];
extern char DAT_14306ddb0;
extern char DAT_14306ddf8;

int Parser_1426ac400::FUN_1426ac400()
{
    int state;
    if (FUN_14269f8a0(node, DAT_142e7ea14, &state) != 0) {
        Err_1426ac400* e = err;
        e->code = 0;
        e->flag = 0;
        FUN_1425fc510(e, &DAT_14306ddb0, FUN_14259b740(&DAT_14306ddb0));
        return 2;
    }
    switch (state) {
    case 0: return 0;
    case 1: return 1;
    default:
        Err_1426ac400* e = err;
        e->code = 0;
        e->flag = 0;
        FUN_1425fc510(e, &DAT_14306ddf8, FUN_14259b740(&DAT_14306ddf8));
        return 2;
    }
}
}   // namespace f4m_1426ac400

// @f4 0x1426ac580
namespace f4m_1426ac580 {
void FUN_1426aa550(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426ac580(void* apArg1, int apArg2)
{
    FUN_1426aa550(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426ac580

// @f4 0x1426ac5c0
namespace f4m_1426ac5c0 {
// A fixed-capacity vector of platforms: up to ten elements live in inline
// storage, further elements spill into a std::vector. The owning object keeps
// it at offset 0x20D8.
struct PlatformFixedVector {
    unsigned int* first;       // first dynamic element
    unsigned int* last;        // one past the last dynamic element
    unsigned int* capacityEnd; // end of the dynamic allocation
    unsigned __int64 size;     // total element count, static and dynamic
    unsigned int staticSlots[10];
};

struct PlatformVectorHolder {
    unsigned char reserved[0x20D8];
    PlatformFixedVector vector;
};

void FUN_142596240(PlatformFixedVector* vector, unsigned __int64 newSize);
void FUN_14259a7c0(PlatformFixedVector* vector, const unsigned int* value);

// Real name (reasoned): PlatformVector::AddPlatform — appends a platform to the
// fixed vector the owner keeps at offset 0x20D8: ten inline slots first, then
// elements move to the dynamic vector once they no longer fit.  // src: reasoned
unsigned __int64 FUN_1426ac5c0(PlatformVectorHolder* holder, unsigned int platform)
{
    PlatformFixedVector* vector = &holder->vector;
    if (vector->first == vector->last)
    {
        unsigned __int64 newSize = vector->size + 1;
        if (newSize > 10)
        {
            FUN_142596240(vector, newSize);
        }
        else
        {
            unsigned int* slot = &vector->staticSlots[newSize - 1];
            if (slot != nullptr)
                *slot = platform;
            ++vector->size;
            return newSize;
        }
    }
    FUN_14259a7c0(vector, &platform);
    unsigned __int64 result = vector->last - vector->first;
    vector->size = result;
    return result;
}
}   // namespace f4m_1426ac5c0

// @f4 0x1426ac650
namespace f4m_1426ac650 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 15;
    }

    void FUN_1426ac650(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[16];
};

void FixedString::FUN_1426ac650(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426ac650

// @f4 0x1426ac840
namespace f4m_1426ac840 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 19;
    }

    void FUN_1426ac840(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[20];
};

void FixedString::FUN_1426ac840(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426ac840

// @f4 0x1426aca30
namespace f4m_1426aca30 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 69;
    }

    void FUN_1426aca30(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[70];
};

void FixedString::FUN_1426aca30(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426aca30

// @f4 0x1426acc20
namespace f4m_1426acc20 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 13;
    }

    void FUN_1426acc20(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[14];
};

void FixedString::FUN_1426acc20(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426acc20

// @f4 0x1426acee0
namespace f4m_1426acee0 {
struct Element_1426acee0 {
    char data[0x4a0];
};
struct Array_1426acee0 {
    char pad00[0x18];
    size_t count;                 // 18
    Element_1426acee0 items[1];   // 20
};
void FUN_1426aa550(Element_1426acee0* element);

// Destroys the count elements of the inline array (FUN_1426aa550).
void FUN_1426acee0(Array_1426acee0* array)
{
    for (size_t i = 0; i < array->count; ++i) {
        FUN_1426aa550(&array->items[i]);
    }
}
}   // namespace f4m_1426acee0
