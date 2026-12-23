// src/f4staging/f4blk_141ac0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac7450
namespace f4m_141ac7450 {
class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4c8;

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
struct hkArray : hkArrayBase<T>
{
    void clearAndDeallocate()
    {
        this->m_size = 0;
        int capacityAndFlags = this->m_capacityAndFlags;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator* allocator = &DAT_14382a4c8;
            void** vtable = *(void***)allocator;
            T* data = this->m_data;
            int size = (capacityAndFlags & 0x3fffffff) * sizeof(T);
            ((void (__fastcall *)(hkMemoryAllocator*, T*, int))vtable[4])(allocator, data, size);
        }
        this->m_data = nullptr;
        this->m_capacityAndFlags = (int)0x80000000;
    }
};

class hkTrackerTypeTreeParser
{
    struct PlaceHolder
    {
        uint64_t value;
    };

    struct UndoPlaceHolders
    {
        hkArray<PlaceHolder*> m_placeHolders;

        ~UndoPlaceHolders();
    };
};

// src: PC_PDB_2019 0x141ac7450
hkTrackerTypeTreeParser::UndoPlaceHolders::~UndoPlaceHolders()
{
    int index = 0;
    for (int i = 0; i < m_placeHolders.m_size; ++i)
    {
        PlaceHolder* holder = m_placeHolders.m_data[i];
        if (holder->value == 16)
            holder->value = 0;
    }
    m_placeHolders.clearAndDeallocate();
}
}   // namespace f4m_141ac7450

// @f4 0x141ac74e0
namespace f4m_141ac74e0 {
extern "C" void FUN_1414d7200(void* a, void* b, uint32_t c);
extern "C" char DAT_14382a4c8;

struct Cls_141ac74e0 {
    void** data;
    uint32_t size;
    uint32_t flags;
};

extern "C" void FUN_141ac74e0(Cls_141ac74e0* self, void** item)
{
    *item = reinterpret_cast<void*>(0x10);
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (self->size == cap) {
        FUN_1414d7200(&DAT_14382a4c8, self, 8);
    }
    int32_t idx = static_cast<int32_t>(self->size);
    self->data[idx] = item;
    self->size++;
}
}   // namespace f4m_141ac74e0

// @f4 0x141ac7620
namespace f4m_141ac7620 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4c8;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141ac7620(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4c8[4](&DAT_14382a4c8, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ac7620

// @f4 0x141ac76a0
namespace f4m_141ac76a0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141ac76a0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141ac76a0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ac76a0

// @f4 0x141ac7730
namespace f4m_141ac7730 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141ac7730(Allocator& allocator, const Element& value);
};
void Array::FUN_141ac7730(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141ac7730

// @f4 0x141ac77c0
namespace f4m_141ac77c0 {
struct PhysicsAllocator
{
    virtual void* Allocate(int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Free(void* address, int32_t bytes);
    virtual void Reserve(int32_t bytes);
    virtual void FreeBuffer(void* address, int32_t bytes);
};
extern PhysicsAllocator DAT_14382a4c8;

struct HandleArray
{
    uint64_t* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void FUN_141ac77c0();
};

void HandleArray::FUN_141ac77c0()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        PhysicsAllocator* allocator = &DAT_14382a4c8;
        allocator->FreeBuffer(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(*entries)));
    }
    entries = 0;
    capacityAndFlags = INT_MIN;
}
}   // namespace f4m_141ac77c0

// @f4 0x141ac7850
namespace f4m_141ac7850 {
// FUN_141ac7850: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4c8;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4c8;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141ac7850(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141ac7850(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141ac7850(const uint64_t& t);
}   // namespace f4m_141ac7850

// @f4 0x141ac78b0
namespace f4m_141ac78b0 {
void FUN_141ac78c0();

void FUN_141ac78b0(void)
{
    FUN_141ac78c0();
    return;
}
}   // namespace f4m_141ac78b0

// @f4 0x141ac78c0
namespace f4m_141ac78c0 {
// src: reasoned name — copies the part of a string before its last ':' into a buffer.
// FUN_1416549e0 is a strlen-style helper; FUN_1416549c0 is a strncpy-style helper.
extern "C" {
int FUN_1416549e0(const char* str, const char* ignored);
void FUN_1416549c0(char* dst, const char* src, unsigned int count);
}

void FUN_141ac78c0(const char* src, char* dst)
{
    char* p = (char*)src + FUN_1416549e0(src, dst) - 1;
    while (p >= src && *p != ':')
        --p;
    --p;
    FUN_1416549c0(dst, src, (unsigned int)(p - src));
    dst[p - src] = 0;
}
}   // namespace f4m_141ac78c0

// @f4 0x141ac7950
namespace f4m_141ac7950 {
// A node of the singly linked list at DAT_145b0d190.
struct ListNode141ac7950 {
    void* item;               // 00
    ListNode141ac7950* next;  // 08
};
extern ListNode141ac7950* DAT_145b0d190;

// A visitor; slot 6 is called for every item.
struct Visitor141ac7950 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Visit(void* item);
};

// Call `visitor` for every item of the global list.
void FUN_141ac7950(Visitor141ac7950* visitor)
{
    for (ListNode141ac7950* node = DAT_145b0d190; node != NULL; node = node->next)
    {
        visitor->Visit(node->item);
    }
}
}   // namespace f4m_141ac7950

// @f4 0x141ac7990
namespace f4m_141ac7990 {
uint64_t FUN_14175c1a0(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);

extern unsigned char DAT_140000000[];
extern unsigned char DAT_142e090b8[];

void FUN_141ac7990(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x2);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_140000000) + (static_cast<uint64_t>(static_cast<uint32_t>(value3)) * 8) + 0x2e08f60);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_140000000) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 8) + 0x2e08f00);
    FUN_14175c1a0(arg2, reinterpret_cast<uintptr_t>(DAT_142e090b8), value5, static_cast<uint32_t>(value4), value6, static_cast<uint32_t>(value1));
}
}   // namespace f4m_141ac7990

// @f4 0x141ac79f0
namespace f4m_141ac79f0 {
struct Object_141ac79f0 {
    char unk000[0x100];
    unsigned int count;  // 100
};

// src: reasoned; clears the +0x100 counter and returns the object. Name unknown.
Object_141ac79f0* FUN_141ac79f0(Object_141ac79f0* object)
{
    object->count = 0;
    return object;
}
}   // namespace f4m_141ac79f0

// @f4 0x141ac7a10
namespace f4m_141ac7a10 {
void FUN_141ac7aa0(void* apThis);

void* FUN_141ac7a10(void* apThis)
{
	FUN_141ac7aa0(apThis);
	return apThis;
}
}   // namespace f4m_141ac7a10

// @f4 0x141ac7a30
namespace f4m_141ac7a30 {
typedef unsigned char hkUint8;

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    bool operator==(ENUM e) const { return m_storage == static_cast<STORAGE>(e); }
    bool operator!=(ENUM e) const { return m_storage != static_cast<STORAGE>(e); }
    operator ENUM() const { return static_cast<ENUM>(m_storage); }

    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE get() const { return m_storage; }
    bool operator==(const hkFlags& f) const { return f.m_storage == m_storage; }

    STORAGE m_storage;
};

struct hkVertexFormat
{
    enum ComponentType {};
    enum ComponentUsage {};
    enum HintFlags {};

    struct Element
    {
        bool operator==(const Element& rhs) const
        {
            return m_dataType == rhs.m_dataType && m_numValues == rhs.m_numValues && m_usage == rhs.m_usage &&
                   m_subUsage == rhs.m_subUsage && m_flags == rhs.m_flags;
        }

        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_flags;
        hkUint8 m_pad[3]; // the Havok header's own member (Element is 8 bytes)
    };

    bool operator==(const hkVertexFormat& rhs) const;

    Element m_elements[32];
    int m_numElements;
};

// src: PC_PDB_2019 0x141ac7a30
bool hkVertexFormat::operator==(const hkVertexFormat& rhs) const
{
    if (m_numElements != rhs.m_numElements)
        return false;
    for (int i = 0; i < m_numElements; i++)
    {
        if (!(m_elements[i] == rhs.m_elements[i]))
            return false;
    }
    return true;
}
}   // namespace f4m_141ac7a30

// @f4 0x141ac7aa0
namespace f4m_141ac7aa0 {
extern "C" void FUN_141ac7aa0(void* dst, void* src)
{
    uint8_t* d = reinterpret_cast<uint8_t*>(dst);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint32_t*>(d + 0x100) = *reinterpret_cast<uint32_t*>(s + 0x100);
    int64_t count = *reinterpret_cast<int32_t*>(s + 0x100);
    if (count > 0) {
        uint64_t* dp = reinterpret_cast<uint64_t*>(d);
        uint64_t* sp = reinterpret_cast<uint64_t*>(s);
        do {
            *dp++ = *sp++;
        } while (--count);
    }
}
}   // namespace f4m_141ac7aa0

// @f4 0x141ac7ae0
namespace f4m_141ac7ae0 {
void FUN_141ac7aa0();

void FUN_141ac7ae0(void)
{
    FUN_141ac7aa0();
    return;
}
}   // namespace f4m_141ac7ae0

// @f4 0x141ac7af0
namespace f4m_141ac7af0 {
extern "C" bool FUN_141ac7b40(void* self);
extern "C" void FUN_141ac7d70(void);
extern "C" void FUN_141ac7db0(void* self, int index, int count, void* fn);

struct Obj_141ac7af0 {
    uint8_t unk00[0x100];
    int32_t count;
};

extern "C" void FUN_141ac7af0(Obj_141ac7af0* self)
{
    if (FUN_141ac7b40(self)) {
        return;
    }
    int32_t n = self->count;
    if (n <= 1) {
        return;
    }
    FUN_141ac7db0(self, 0, n - 1, reinterpret_cast<void*>(&FUN_141ac7d70));
}
}   // namespace f4m_141ac7af0

// @f4 0x141ac7b40
namespace f4m_141ac7b40 {
// src: PC_PDB_2019 0x141ac7b40
class hkVertexFormat {
public:
    struct Element {
        uint8_t m_dataType;     // src: reasoned
        uint8_t m_numValues;    // src: reasoned
        uint8_t m_usage;        // src: reasoned
        uint8_t m_subUsage;     // src: reasoned
        uint8_t m_flags;        // src: reasoned
        uint8_t pad05[3];       // src: reasoned
    };

    Element m_elements[32];     // src: PC_PDB_2019 0x141ac7b40
    int32_t m_numElements;      // src: PC_PDB_2019 0x141ac7b40

    bool isCanonicalOrder() const;
};

// src: PC_PDB_2019 0x141ac7b40
bool hkVertexFormat::isCanonicalOrder() const {
    for (int32_t i = 1; i < m_numElements; i++) {
        const Element& prev = m_elements[i - 1];
        const Element& cur = m_elements[i];
        if (prev.m_usage > cur.m_usage) {
            return false;
        }
        if (prev.m_usage >= cur.m_usage) {
            if (prev.m_subUsage > cur.m_subUsage) {
                return false;
            }
            if (prev.m_subUsage == cur.m_subUsage) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141ac7b40

// @f4 0x141ac7ba0
namespace f4m_141ac7ba0 {
struct FUN_141ac7ba0_Struct {
    uint8_t unk00[0x100];
    int32_t count;
};

extern "C" int32_t FUN_141ac7ba0(FUN_141ac7ba0_Struct* self, uint8_t key, uint32_t value)
{
    int64_t count = self->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 3;
        do {
            if (p[-1] == key && *p == value) {
                return index;
            }
            ++i;
            ++index;
            p += 8;
        } while (i < count);
    }
    return -1;
}
}   // namespace f4m_141ac7ba0

// @f4 0x141ac7be0
namespace f4m_141ac7be0 {
// One 8-byte table entry.  src: reasoned name
struct Entry
{
    uint16_t m_uId;       // 0x00
    uint8_t m_uKey;       // 0x02
    uint8_t m_uValue;     // 0x03
    uint32_t m_uField04;  // 0x04
};

// src: reasoned name — a fixed table of entries.
struct Table
{
    Entry m_kEntries[32];  // 0x000
    int32_t m_iCount;      // 0x100
};

// src: reasoned name — returns the largest value stored for the key, plus one.
int FUN_141ac7be0(Table* self, int key)
{
    int result = 0;
    int64_t count = self->m_iCount;
    if (count > 0)
    {
        Entry* entry = self->m_kEntries;
        do
        {
            if (entry->m_uKey == (uint8_t)key)
            {
                int value = entry->m_uValue + 1;
                if (value > result)
                    result = value;
            }
            ++entry;
        } while (--count);
    }
    return result;
}
}   // namespace f4m_141ac7be0

// @f4 0x141ac7c20
namespace f4m_141ac7c20 {
// src: PC_PDB_2019 0x141ac7c20
class hkVertexFormat {
public:
    enum ComponentType { TYPE_NONE };
    enum ComponentUsage { USAGE_NONE };
    struct Element {
        unsigned char m_dataType, m_numValues, m_usage, m_subUsage, m_flags;
        unsigned char m_padding[3];
    };
    Element m_elements[32];
    int m_numElements;
    int findNextSubUsage(ComponentUsage usage) const;
    void addElement(ComponentUsage usage, ComponentType type, int numValues, int flags);
};
void hkVertexFormat::addElement(ComponentUsage usage, ComponentType type, int numValues, int flags)
{
    int index = m_numElements;
    if (index >= 32)
        return;
    int subUsage = findNextSubUsage(usage);
    Element& element = m_elements[index];
    m_numElements = index + 1;
    element.m_subUsage = static_cast<unsigned char>(subUsage);
    element.m_dataType = static_cast<unsigned char>(type);
    element.m_numValues = static_cast<unsigned char>(numValues);
    element.m_usage = static_cast<unsigned char>(usage);
    element.m_flags = static_cast<unsigned char>(flags);
}
}   // namespace f4m_141ac7c20

// @f4 0x141ac7ca0
namespace f4m_141ac7ca0 {
extern "C" int FUN_141ac7ba0(void* self, uint32_t a, uint32_t b);

struct Cls_141ac7ca0 {
    uint8_t unk00[0x100];
    int32_t count;
};

extern "C" void FUN_141ac7ca0(Cls_141ac7ca0* self, uint8_t* data)
{
    if (self->count < 0x20) {
        uint32_t b = data[3];
        uint32_t a = data[2];
        if (FUN_141ac7ba0(self, a, b) < 0) {
            int64_t idx = self->count;
            uint64_t value = *reinterpret_cast<uint64_t*>(data);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + idx * 8) = value;
            self->count++;
        }
    }
}
}   // namespace f4m_141ac7ca0

// @f4 0x141ac7cf0
namespace f4m_141ac7cf0 {
extern "C" int32_t FUN_141ac7cf0(uint8_t* self)
{
    int32_t count = *reinterpret_cast<int32_t*>(self + 0x100);
    int32_t result = 0;
    int32_t flagged = result;
    int64_t remaining = count;
    if (count > 0) {
        uint8_t* p = self + 4;
        do {
            if ((*p & 8) != 0) {
                ++flagged;
            }
            p += 8;
            --remaining;
        } while (remaining != 0);
        if (flagged != 0) {
            result = (flagged != count) ? 2 : 1;
        }
    }
    return result;
}
}   // namespace f4m_141ac7cf0

// @f4 0x141ac7d30
namespace f4m_141ac7d30 {
struct Cls_141ac7d30 {
    uint8_t unk00[0x300];
    int32_t count;
};

extern "C" int32_t FUN_141ac7d30(Cls_141ac7d30* self, uint8_t key, uint32_t value)
{
    int64_t n = self->count;
    uint32_t idx = 0;
    int64_t i = 0;
    if (n > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xF;
        do {
            if (p[-1] == key && *p == value) {
                return static_cast<int32_t>(idx);
            }
            ++i;
            ++idx;
            p += 0x18;
        } while (i < n);
    }
    return -1;
}
}   // namespace f4m_141ac7d30

// @f4 0x141ac7d70
namespace f4m_141ac7d70 {
// src: reasoned; a key compared by its bytes at +2, then +3
struct Key_141ac7d70 {
    unsigned char unk00[2];
    unsigned char major;  // 02
    unsigned char minor;  // 03
};

// src: reasoned; true when a orders before b (major byte, then minor byte). Name unknown.
bool FUN_141ac7d70(const Key_141ac7d70* a, const Key_141ac7d70* b)
{
    return a->major < b->major || (a->major == b->major && a->minor < b->minor);
}
}   // namespace f4m_141ac7d70

// @f4 0x141ac7d90
namespace f4m_141ac7d90 {
typedef bool (*Comparator_141ac7d90)(const void*, const void*);
void FUN_141ac7db0(const void**, int, int, Comparator_141ac7d90);
void FUN_141ac7d90(const void** values, int count, Comparator_141ac7d90 compare)
{
    if (count > 1)
        FUN_141ac7db0(values, 0, count - 1, compare);
}
}   // namespace f4m_141ac7d90

// @f4 0x141ac7db0
namespace f4m_141ac7db0 {
// src: PDB 1.10.155

struct Elem_141ac7db0 { uint64_t raw; };

void quickSortRecursive_141ac7db0(
    Elem_141ac7db0* pArr,
    int d,
    int h,
    bool (*cmpLess)(const Elem_141ac7db0&, const Elem_141ac7db0&))
{
    int i, j;
    __declspec(align(16)) Elem_141ac7db0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Elem_141ac7db0 zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141ac7db0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141ac7db0
