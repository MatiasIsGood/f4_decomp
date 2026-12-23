// src/f4staging/f4blk_1417e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e7c80
namespace f4m_1417e7c80 {
class hkIArchive {
public:
    char pad[0x40];
    void readArrayGeneric(void* array, int elemSize, int count);
    int readRaw(void* buf, int nbytes);
};

struct Obj_1417e7c80 {
    char pad[8];
    hkIArchive m_ar;
    hkArray<char*> m_strings;

    const char* FUN_1417e7c80();
};

const char* Obj_1417e7c80::FUN_1417e7c80() {
    hkUint8 b;
    m_ar.readArrayGeneric(&b, 1, 1);
    int neg = b & 1;
    hkUint32 uval = ((hkUint32)b & ~0x80u) >> 1;
    int shift = 6;
    if (b & 0x80) {
        hkUint8 b2;
        do {
            m_ar.readArrayGeneric(&b2, 1, 1);
            uval |= ((hkUint32)b2 & ~0x80u) << shift;
            shift += 7;
        } while (b2 & 0x80);
    }
    int val = neg ? -(int)uval : (int)uval;
    if (val > 0) {
        char* s = (char*)hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), val + 1);
        m_ar.readRaw(s, val);
        s[val] = 0;
        m_strings.pushBack(s);
        return s;
    } else {
        return m_strings[-val];
    }
}
}   // namespace f4m_1417e7c80

// @f4 0x1417e7da0
namespace f4m_1417e7da0 {
class hkIArchive {
public:
    void readArrayGeneric(void* buffer, int count, int size);
};

struct hkByteArray {
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    uint8_t* begin() {
        return m_data;
    }

    uint8_t* end() {
        return m_data + m_size;
    }

    void setSizeUnchecked(int32_t size) {
        m_size = size;
    }
};

struct IntReader {
    int32_t blockSize;
    hkIArchive* archive;
    uint8_t* current;
    uint8_t* end;
    hkByteArray buf;

    uint8_t FUN_1417e7da0();
};

uint8_t IntReader::FUN_1417e7da0() {
    if (current < end) {
        return *current++;
    }
    buf.setSizeUnchecked(blockSize);
    archive->readArrayGeneric(buf.begin(), 1, blockSize);
    current = buf.begin();
    end = buf.end();
    return *current++;
}
}   // namespace f4m_1417e7da0

// @f4 0x1417e7e10
namespace f4m_1417e7e10 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(unsigned char* allocator, Array* array, int entrySize);

void FUN_1417e7e10(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace f4m_1417e7e10

// @f4 0x1417e7e70
namespace f4m_1417e7e70 {
struct QwordArray_1417ea3e0;

struct PairEntry_1417e7e70
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray_1417e7e70
{
    PairEntry_1417e7e70* data;
    int32_t size;
    uint32_t capacityBits;
};

struct PairArrayOwner_1417e7e70
{
    uint64_t unk00;
    uint64_t unk08;
    PairArray_1417e7e70 array;
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_1417ea3e0*,uint32_t);

void FUN_1417e7e70(PairArrayOwner_1417e7e70* owner, const PairEntry_1417e7e70* entry)
{
    PairArray_1417e7e70* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_1417ea3e0*)array, 0x10);

    PairEntry_1417e7e70* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417e7e70

// @f4 0x1417e7ee0
namespace f4m_1417e7ee0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_1417e7ee0 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_1417e7ee0 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417e7ee0
template <>
hkResult hkArray<Elem_1417e7ee0, Alloc_1417e7ee0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417e7ee0::get(), this, newCap, static_cast<int>(sizeof(Elem_1417e7ee0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417e7ee0

// @f4 0x1417e7f70
namespace f4m_1417e7f70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_1417e7f70 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_1417e7f70 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e7f70
template <>
void hkArray<Elem_1417e7f70, Alloc_1417e7f70>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417e7f70::get(), this, newCap, static_cast<int>(sizeof(Elem_1417e7f70)));
    }
    m_size = n;
}
}   // namespace f4m_1417e7f70

// @f4 0x1417e7fd0
namespace f4m_1417e7fd0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_1417e7fd0 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_1417e7fd0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e7fd0
template <>
void hkArray<Elem_1417e7fd0, Alloc_1417e7fd0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417e7fd0::get(), this, newCap, static_cast<int>(sizeof(Elem_1417e7fd0)));
    }
    m_size = n;
}
}   // namespace f4m_1417e7fd0
