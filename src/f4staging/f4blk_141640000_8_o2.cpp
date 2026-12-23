// src/f4staging/f4blk_141640000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141648060
namespace f4m_141648060 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkbAssetBundle : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hkbAssetBundle>>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    hkRefPtr<hkbAssetBundle>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hkbAssetBundle>();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkRefPtr<hkbAssetBundle>)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141648060

// @f4 0x141648130
namespace f4m_141648130 {
// The allocator-like interface whose release slot frees a block.
struct BlockReleaseTarget {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void release(void* data, uint32_t bytes) = 0;
};

// A block with a data pointer and a count whose high bit marks it released.
struct OwnedBlock {
    void* data;
    int field08;
    int count;
};

void FUN_141648130(OwnedBlock* block, BlockReleaseTarget* target)
{
    block->field08 = 0;
    int count = block->count;
    if (count >= 0) {
        target->release(block->data, (count & 0x3fffffff) * 48);
    }
    block->data = nullptr;
    block->count = (int)0x80000000;
}
}   // namespace f4m_141648130

// @f4 0x141648180
namespace f4m_141648180 {
extern "C" void FUN_1414b01c0(void* element);

// The allocator interface used to free the block.  src: reasoned name
struct AllocatorVtable
{
    void* m_auSlots00[4];                                     // 0x00..0x1f
    void (*m_vfunc20)(void* self, void* data, uint32_t bytes);  // 0x20
};

// src: reasoned name
struct Allocator
{
    AllocatorVtable* m_pVtable;  // 0x00
};

// One 8-byte element.  src: reasoned name
struct Element
{
    uint64_t m_uField00;
};

// src: reasoned name — an array that owns its elements and block.
struct Container
{
    Element* m_pData;      // 0x00
    int32_t m_iSize;       // 0x08
    uint32_t m_uCapacity;  // 0x0c
};

// src: reasoned name — destroys every element and frees the block.
void FUN_141648180(Container* self, Allocator* allocator)
{
    Element* data = self->m_pData;
    for (int32_t i = self->m_iSize - 1; i >= 0; --i)
        FUN_1414b01c0(&data[i]);

    uint32_t capacity = self->m_uCapacity;
    self->m_iSize = 0;
    if ((int32_t)capacity >= 0)
    {
        uint32_t bytes = (capacity & 0x3fffffff) * 8;
        allocator->m_pVtable->m_vfunc20(allocator, self->m_pData, bytes);
    }

    self->m_pData = NULL;
    self->m_uCapacity = 0x80000000;
}
}   // namespace f4m_141648180

// @f4 0x141648210
namespace f4m_141648210 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkaBone
{
public:
    hkStringPtr m_name;
    bool m_lockTranslation;
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141648210
template <>
void hkArrayBase<hkaBone>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkaBone* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkaBone();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkaBone));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141648210

// @f4 0x1416482a0
namespace f4m_1416482a0 {
// src: reasoned (a growth result: the new block, or empty)
struct Block_1416482a0
{
    Block_1416482a0() : data(0) {}
    uint32_t data;
};

Block_1416482a0 FUN_1414d7140(void* allocator, void* array, int32_t capacity, int32_t itemSize);

// src: reasoned (a small array with a 30-bit capacity at 0x0C)
struct Array_1416482a0
{
    Block_1416482a0 FUN_1416482a0(void* allocator, int32_t wanted);

    void*    data;
    uint32_t size;
    uint32_t capacityAndFlags; // 0x0C
};

// Grows the 16-byte-element array to at least the wanted capacity (doubling where that is more); empty when it is big enough.
Block_1416482a0 Array_1416482a0::FUN_1416482a0(void* allocator, int32_t wanted)
{
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    if (capacity < wanted)
    {
        int32_t doubled = capacity * 2;
        if (wanted < doubled)
            wanted = doubled;
        return FUN_1414d7140(allocator, this, wanted, 0x10);
    }
    return Block_1416482a0();
}
}   // namespace f4m_1416482a0

// @f4 0x1416482f0
namespace f4m_1416482f0 {
class hkMemoryAllocator;

// Havok's result code; its constructor makes functions return it through a hidden pointer.
struct hkResult {
    enum Value { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Value value) : m_enum(value) {}
    Value m_enum;
};

extern hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// An hkArray of 16-byte elements.
struct hkArray161416482f0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult reserve_1416482f0(hkMemoryAllocator& alloc, int n);
};

// src: reasoned name (Havok hkArrayBase::reserve_1416482f0 for a 16-byte element: grow to max(n, 2 * capacity))
hkResult hkArray161416482f0::reserve_1416482f0(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        return FUN_1414d7140(alloc, this, n < doubled ? doubled : n, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace f4m_1416482f0

// @f4 0x141648340
namespace f4m_141648340 {
uint64_t FUN_1414d7140(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t FUN_141648340(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        FUN_1414d7140(arg2, arg3, arg1, (static_cast<int32_t>(static_cast<uint32_t>(arg4)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(arg4), 8);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_141648340

// @f4 0x141648390
namespace f4m_141648390 {
class hkMemoryAllocator;

// Havok's result code; its constructor makes functions return it through a hidden pointer.
struct hkResult {
    enum Value { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Value value) : m_enum(value) {}
    Value m_enum;
};

extern hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// An hkArray of 16-byte elements.
struct hkArray16141648390 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult reserve_141648390(hkMemoryAllocator& alloc, int n);
};

// src: reasoned name (Havok hkArrayBase::reserve_141648390 for a 16-byte element: grow to max(n, 2 * capacity))
hkResult hkArray16141648390::reserve_141648390(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        return FUN_1414d7140(alloc, this, n < doubled ? doubled : n, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace f4m_141648390

// @f4 0x1416486a0
namespace f4m_1416486a0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_1416486a0();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_1416486a0() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1416486a0

// @f4 0x141648710
namespace f4m_141648710 {
struct Page
{
    unsigned char data[0x1200];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1200 && page->next)
            where = page->next->data;
        return where;
    }

    Position* FUN_141648710(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::FUN_141648710(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_141648710

// @f4 0x141648780
namespace f4m_141648780 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_141648780();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_141648780() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_141648780

// @f4 0x1416487f0
namespace f4m_1416487f0 {
struct _Page_1416487f0 {
    uint64_t items[0x60];
    _Page_1416487f0* next;
};

struct _Iter_1416487f0 {
    uint64_t* cur;
    _Page_1416487f0* page;
    _Iter_1416487f0(uint64_t* c, _Page_1416487f0* p) : cur(c), page(p) {}
};

struct _ChunkQ_1416487f0 {
    uint64_t alloc;
    _Page_1416487f0* head;
    _Page_1416487f0** tailNext;
    _Page_1416487f0* tail;
    _Page_1416487f0* freeList;
    uint64_t* tailEnd;
    uint64_t* headPtr;

    uint64_t* EndPtr() const {
        uint64_t* e = tailEnd;
        if (tail && e >= tail->items + 0x60 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _Iter_1416487f0 Begin_1416487f0() const;
};

// Returns the start iterator of a chunked pointer queue, stepping across full pages.
// src: reasoned name
_Iter_1416487f0 _ChunkQ_1416487f0::Begin_1416487f0() const {
    return (headPtr == tailEnd)
        ? _Iter_1416487f0(EndPtr(), NULL)
        : _Iter_1416487f0(head ? headPtr : NULL, head);
}
}   // namespace f4m_1416487f0

// @f4 0x141648860
namespace f4m_141648860 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_141648860(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141648860

// @f4 0x1416488d0
namespace f4m_1416488d0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_1416488d0();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_1416488d0() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1416488d0

// @f4 0x141648ae0
namespace f4m_141648ae0 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkaSkeleton {
public:
    // class key unknown (no RTTI)
    struct LocalFrameOnBone {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkaSkeleton::LocalFrameOnBone>::clear()
{
    hkaSkeleton::LocalFrameOnBone* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~LocalFrameOnBone();
    }
    m_size = 0;
}
}   // namespace f4m_141648ae0

// @f4 0x141648b90
namespace f4m_141648b90 {
struct hkStringPtr {
    unsigned char m_storage[16];
    ~hkStringPtr();
};

struct hkArrayBasePartition {
    hkStringPtr* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_141648b90(hkArrayBasePartition* self) {
    hkStringPtr* data = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i) {
        data[i].~hkStringPtr();
    }
    self->m_size = 0;
}
}   // namespace f4m_141648b90

// @f4 0x141648be0
namespace f4m_141648be0 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkbAssetBundle : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hkbAssetBundle>>::clear()
{
    hkRefPtr<hkbAssetBundle>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hkbAssetBundle>();
    }
    m_size = 0;
}
}   // namespace f4m_141648be0

// @f4 0x141648ca0
namespace f4m_141648ca0 {
void FUN_1414b01c0(void* p) throw();

struct PtrArr_141648ca0 {
    void** data;
    int count;
    void FUN_141648ca0() throw();
};

void PtrArr_141648ca0::FUN_141648ca0() throw()
{
    void** base = data;
    for (int i = count - 1; i >= 0; --i)
        FUN_1414b01c0(&base[i]);
    count = 0;
}
}   // namespace f4m_141648ca0

// @f4 0x141648cf0
namespace f4m_141648cf0 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141648cf0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaBone
{
public:
    hkStringPtr m_name;
    uint64_t unk08;
};


template void hkArrayBase<hkaBone>::clear();
}   // namespace f4m_141648cf0

// @f4 0x141648d60
namespace f4m_141648d60 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void FUN_141648d60(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141648d60

// @f4 0x141648dc0
namespace f4m_141648dc0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141648dc0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141648dc0

// @f4 0x141648e20
namespace f4m_141648e20 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_141648e20();
};

void BufferStub::FUN_141648e20()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141648e20

// @f4 0x141648e80
namespace f4m_141648e80 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

inline hkMemoryAllocator& getAllocator()
{
    return DAT_14382a4d0;
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0)
        {
            unsigned int newValue;
            long oldValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((unsigned short)newValue == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_refCount;
            unsigned short m_memSize;
        };
    };
};

struct Entry
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_141648e80(EntryArray* array)
{
    Entry* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141648e80

// @f4 0x141648fd0
namespace f4m_141648fd0 {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_1414d61b0_141648fd0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_1414d61b0_141648fd0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_1414d61b0_141648fd0 DAT_14382a4d0;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_1414d61b0_141648fd0 {
    RefCountedObject_1414d61b0_141648fd0** data;
    int32_t size;
    int32_t capacity;
};

void FUN_141648fd0(PointerArray_1414d61b0_141648fd0* array)
{
    RefCountedObject_1414d61b0_141648fd0** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_1414d61b0_141648fd0*& slot = items[i];
        RefCountedObject_1414d61b0_141648fd0* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        Allocator_1414d61b0_141648fd0* allocator = &DAT_14382a4d0;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace f4m_141648fd0
