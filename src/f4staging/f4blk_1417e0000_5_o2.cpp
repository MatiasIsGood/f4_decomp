// src/f4staging/f4blk_1417e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1417e5490
namespace f4m_1417e5490 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417e5490 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e5490
template <>
void hkArrayBase<Elem_1417e5490>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417e5490)));
    }
    m_size = n;
}
}   // namespace f4m_1417e5490

// @f4 0x1417e5510
namespace f4m_1417e5510 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * FUN_1417e5510(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0xb8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint32_t *)(argument1 + 1)));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417e5510

// @f4 0x1417e5540
namespace f4m_1417e5540 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*);
};


void* FUN_1417e5540(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf8(apArg2);
    return apArg2;
}
}   // namespace f4m_1417e5540

// @f4 0x1417e5560
namespace f4m_1417e5560 {
struct EntryA_1417e5560 {
    void* object;
    uint32_t value;
    uint32_t unk0c;
};

struct EntryB_1417e5560 {
    void* object;
    void* data;
};

struct Vtable_1417e5560 {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void (*unkb0)(void* self, uint32_t value, void* arg);
    void (*unkb8)(void* self, void* data, void* arg);
};

struct Object_1417e5560 {
    Vtable_1417e5560* vtable;
};

struct Container_1417e5560 {
    EntryA_1417e5560* entriesA;
    uint32_t countA;
    uint32_t unk0c;
    EntryB_1417e5560* entriesB;
    uint32_t countB;
    uint32_t unk1c;
};

void FUN_1417e5560(Container_1417e5560* container, void** arg)
{
    for (int i = 0; i < (int)container->countA; ++i) {
        EntryA_1417e5560* entry = &container->entriesA[i];
        Object_1417e5560* object = (Object_1417e5560*)entry->object;
        object->vtable->unkb0(object, entry->value, *arg);
    }

    for (int i = 0; i < (int)container->countB; ++i) {
        EntryB_1417e5560* entry = &container->entriesB[i];
        Object_1417e5560* object = (Object_1417e5560*)entry->object;
        object->vtable->unkb8(object, entry->data, *arg);
    }
}
}   // namespace f4m_1417e5560

// @f4 0x1417e5630
namespace f4m_1417e5630 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4c8;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1417e5630(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4c8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417e5630

// @f4 0x1417e5690
namespace f4m_1417e5690 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e5690)

struct hkMemoryAllocator_1417e5690 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417e5690 {
    uint32_t f;
};

template <typename T>
struct hkArray_1417e5690 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e5690*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e5690<Elem_1417e5690>;
}   // namespace f4m_1417e5690

// @f4 0x1417e56f0
namespace f4m_1417e56f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e56f0)

struct hkMemoryAllocator_1417e56f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e56f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e56f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e56f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e56f0<Elem_1417e56f0>;
}   // namespace f4m_1417e56f0

// @f4 0x1417e5750
namespace f4m_1417e5750 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e5750)

struct hkMemoryAllocator_1417e5750 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e5750 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e5750 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e5750*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e5750<Elem_1417e5750>;
}   // namespace f4m_1417e5750

// @f4 0x1417e57b0
namespace f4m_1417e57b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e57b0)

struct hkMemoryAllocator_1417e57b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e57b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e57b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e57b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e57b0<Elem_1417e57b0>;
}   // namespace f4m_1417e57b0

// @f4 0x1417e5810
namespace f4m_1417e5810 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e5810)

struct hkMemoryAllocator_1417e5810 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e5810 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1417e5810 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e5810*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e5810<Elem_1417e5810>;
}   // namespace f4m_1417e5810

// @f4 0x1417e5870
namespace f4m_1417e5870 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e5870)

struct hkMemoryAllocator_1417e5870 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e5870 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417e5870 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e5870*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e5870<Elem_1417e5870>;
}   // namespace f4m_1417e5870

// @f4 0x1417e58d0
namespace f4m_1417e58d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e58d0)

struct hkMemoryAllocator_1417e58d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e58d0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417e58d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e58d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e58d0<Elem_1417e58d0>;
}   // namespace f4m_1417e58d0

// @f4 0x1417e59c0
namespace f4m_1417e59c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(void*);
};

struct Object3
{
    void* m0; // +0x0
};


void* FUN_1417e59c0(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m0->vf6(apArg2);
    return apArg2;
}
}   // namespace f4m_1417e59c0

// @f4 0x1417e5a80
namespace f4m_1417e5a80 {
// FUN_1417e5a80: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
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

    void FUN_1417e5a80(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417e5a80(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417e5a80(const uint64_t& t);
}   // namespace f4m_1417e5a80

// @f4 0x1417e5ae0
namespace f4m_1417e5ae0 {
// FUN_1417e5ae0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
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

    void FUN_1417e5ae0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417e5ae0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417e5ae0(const uint64_t& t);
}   // namespace f4m_1417e5ae0

// @f4 0x1417e5b40
namespace f4m_1417e5b40 {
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

void FUN_1417e5b40(Array* array, const Entry* source)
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
}   // namespace f4m_1417e5b40

// @f4 0x1417e5ba0
namespace f4m_1417e5ba0 {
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

void FUN_1417e5ba0(Array* array, const Entry* source)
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
}   // namespace f4m_1417e5ba0

// @f4 0x1417e5c00
namespace f4m_1417e5c00 {
// Havok archive types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1417e5c00

class hkIArchive
{
public:
    unsigned short read16u();
    void readArrayGeneric(void* array, int elemSize, int arraySize);
};

unsigned short hkIArchive::read16u()
{
    unsigned short value;
    readArrayGeneric(&value, 2, 1);
    return value;
}
}   // namespace f4m_1417e5c00

// @f4 0x1417e5c30
namespace f4m_1417e5c30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkIArchive
{
public:
    uint8_t unknown000[0x18];
    uint8_t m_byteSwap;

    void readArrayGeneric(void* data, int count, int elementSize);
};

int FUN_1417e5c30(hkIArchive* archive)
{
    int t;
    archive->readArrayGeneric(&t, 4, 1);
    return t;
}
}   // namespace f4m_1417e5c30

// @f4 0x1417e5c60
namespace f4m_1417e5c60 {
void FUN_1419413e0(void*, void*, int, int);

int FUN_1417e5c60(void* apArg1)
{
    unsigned char tmp;
    FUN_1419413e0(apArg1, &tmp, 1, 1);
    return tmp;
}
}   // namespace f4m_1417e5c60
