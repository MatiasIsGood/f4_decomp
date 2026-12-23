// src/f4staging/f4blk_141960000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14196ad20
namespace f4m_14196ad20 {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 8-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element14196ad20
{
    char data[0x8];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase14196ad20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase14196ad20<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray14196ad20 : public hkArrayBase14196ad20<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(DAT_14382a4d0, n); }
};

template class hkArray14196ad20<Element14196ad20>;
}   // namespace f4m_14196ad20

// @f4 0x14196adb0
namespace f4m_14196adb0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7200(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* FUN_14196adb0(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(DAT_14382a4d0, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_14196adb0

// @f4 0x14196ae00
namespace f4m_14196ae00 {
// Havok memory allocator interface.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator DAT_14382a4d0;

// A 16-byte array element.
struct Element16
{
    uint64_t data[2];
};

struct Element16Array;

void FUN_1414d7200(hkMemoryAllocator* allocator, Element16Array* array, int itemSize);

// hkArray<Element16> (data, size, capacity with flags in the top two bits).
struct Element16Array
{
    Element16* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    Element16& FUN_14196ae00();
};

// Appends one uninitialised element, growing the buffer from the container heap when full.
Element16& Element16Array::FUN_14196ae00()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, this, sizeof(Element16));
    return m_data[m_size++];
}
}   // namespace f4m_14196ae00

// @f4 0x14196ae50
namespace f4m_14196ae50 {
struct FieldEntry_14196ae50
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct FieldEntryArray_14196ae50
{
    FieldEntry_14196ae50* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(void* lock, FieldEntryArray_14196ae50* array, uint32_t count);

FieldEntry_14196ae50* FUN_14196ae50(FieldEntryArray_14196ae50* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    FieldEntry_14196ae50* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk18 = 0;
        entry->unk08 = 0;
        entry->unk00 = 0;
    }

    return array->data + array->size++;
}
}   // namespace f4m_14196ae50

// @f4 0x14196aeb0
namespace f4m_14196aeb0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7200(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* FUN_14196aeb0(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(DAT_14382a4d0, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_14196aeb0

// @f4 0x14196af00
namespace f4m_14196af00 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

// Grows the array storage by at least one element of the given size.
void FUN_1414d7200(hkMemoryAllocator* allocator, void* array, int elementSize);

// 0x90-byte element; only its size matters here.
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct EntryArray
{
    Entry* data;
    int size;
    int capacityAndFlags;

    Entry& FUN_14196af00();
};

// Appends one uninitialised element, growing the storage when it is full.
Entry& EntryArray::FUN_14196af00()
{
    if (size == (capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, this, sizeof(Entry));
    return data[size++];
}
}   // namespace f4m_14196af00

// @f4 0x14196af50
namespace f4m_14196af50 {
// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandOne) for a 40-byte element: grows the array when full
// (hkArrayUtil::_reserveMore, FUN_1414d7200), default-constructs the new last element and returns it.

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArrayUtil::_reserveMore)
void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element14196af50
{
    Element14196af50() : first(0), second(0), third(0), count(0), flags(0) {}

    void* first;      // 00
    void* second;     // 08
    void* third;      // 10
    int32_t count;    // 18
    int32_t unk1c;    // 1c
    int32_t flags;    // 20
    int32_t unk24;    // 24
};

// src: Havok (hkArray<T>)
template <class T>
class hkArray14196af50
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& expandOne()
    {
        if (m_size == getCapacity())
            FUN_1414d7200(DAT_14382a4d0, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class hkArray14196af50<Element14196af50>;
}   // namespace f4m_14196af50

// @f4 0x14196afc0
namespace f4m_14196afc0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7200(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* FUN_14196afc0(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(DAT_14382a4d0, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_14196afc0
