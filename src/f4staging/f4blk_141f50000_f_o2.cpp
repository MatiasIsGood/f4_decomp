// src/f4staging/f4blk_141f50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f5f060
namespace f4m_141f5f060 {
// Havok heap interface; slot 4 returns a buffer to the heap.
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& requestedBytes);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator object.
extern hkMemoryAllocator DAT_14382a4d0;

// Havok array of 8-byte elements on the container heap.
struct PointerArray {
    void FUN_141f5f060();

    void** data;
    int size;
    int capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not owned.
void PointerArray::FUN_141f5f060()
{
    size = 0;
    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(void*)));
    }
    data = 0;
    capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace f4m_141f5f060

// @f4 0x141f5f0d0
namespace f4m_141f5f0d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f5f0d0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f5f0d0

// @f4 0x141f5f100
namespace f4m_141f5f100 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f5f100(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f5f100

// @f4 0x141f5f130
namespace f4m_141f5f130 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f5f130(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f5f130

// @f4 0x141f5f190
namespace f4m_141f5f190 {
// FUN_141f5f190: BSBoneSwitchGenerator, virtual function slot 0 (the deleting destructor).
// Runs the destructor body, then frees the object to the thread's Havok heap, using the stored
// allocation size unless it is the 0xffff marker (then the class size, 0xb0).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long DAT_145b02960;

class HavokHeap
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void BlockFree(void* a_block, int a_bytes);
};

struct HavokMemoryRouter
{
    unsigned char pad00[0x58];
    HavokHeap* heap;
};

class BSBoneSwitchGenerator
{
public:
    virtual void Unk_00();

    BSBoneSwitchGenerator* FUN_141f5f190(unsigned int a_flags);
    void FUN_141f5e700();

    uint16_t pad08;
    uint16_t memSizeAndFlags;
};

BSBoneSwitchGenerator* BSBoneSwitchGenerator::FUN_141f5f190(unsigned int a_flags)
{
    FUN_141f5e700();
    if (a_flags & 1) {
        int size = 0xb0;
        if (memSizeAndFlags != 0xffff) {
            size = memSizeAndFlags;
        }
        static_cast<HavokMemoryRouter*>(TlsGetValue(DAT_145b02960))->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141f5f190

// @f4 0x141f5f1f0
namespace f4m_141f5f1f0 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141f5f1f0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141f5f1f0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141f5f1f0

// @f4 0x141f5f250
namespace f4m_141f5f250 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141f5f250(Allocator& allocator, const Element& value);
};
void Array::FUN_141f5f250(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141f5f250

// @f4 0x141f5f2a0
namespace f4m_141f5f2a0 {
struct ArrayAllocator;
struct ArrayStorage;
struct ReserveResult
{
    int32_t status;
};

void FUN_1414d7140(ReserveResult* result, ArrayAllocator* allocator, ArrayStorage* array,
                   int32_t requestedCapacity, uint32_t elementSize);

struct ArrayStorage
{
    void* elements;
    int32_t size;
    int32_t capacityAndFlags;

    ReserveResult* FUN_141f5f2a0(ReserveResult* result, ArrayAllocator* allocator, int32_t requestedCapacity);
};

ReserveResult* ArrayStorage::FUN_141f5f2a0(ReserveResult* result, ArrayAllocator* allocator, int32_t requestedCapacity)
{
    if ((capacityAndFlags & 0x3fffffff) < requestedCapacity)
    {
        FUN_1414d7140(result, allocator, this, requestedCapacity, sizeof(void*));
    }
    else
    {
        result->status = 0;
    }
    return result;
}
}   // namespace f4m_141f5f2a0

// @f4 0x141f5f2f0
namespace f4m_141f5f2f0 {
class hkMemoryAllocator;

// Result code of Havok operations.
struct hkResult
{
    int m_enum;
};

// Havok array of bytes (hkArray<hkUint8>).
struct hkByteArray
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    uint8_t* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141f5f2f0(hkMemoryAllocator& allocator, int size);
};

void FUN_1414d7140(hkResult* result, hkMemoryAllocator& allocator, void* array, int requestedCapacity, int sizeOfT);

// Resizes the array, growing the buffer to at least double its capacity when it is too small.
void hkByteArray::FUN_141f5f2f0(hkMemoryAllocator& allocator, int size)
{
    if (getCapacity() < size)
    {
        int doubled = 2 * getCapacity();
        int newCapacity = size < doubled ? doubled : size;
        hkResult result;
        FUN_1414d7140(&result, allocator, this, newCapacity, 1);
    }
    m_size = size;
}
}   // namespace f4m_141f5f2f0

// @f4 0x141f5f360
namespace f4m_141f5f360 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141f5f360(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f5f360

// @f4 0x141f5f3d0
namespace f4m_141f5f3d0 {
// FUN_141f5f3d0: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141f5f3d0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141f5f3d0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141f5f3d0(const uint64_t& t);
}   // namespace f4m_141f5f3d0

// @f4 0x141f5f430
namespace f4m_141f5f430 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// src: RTTI (class key)
class BSBoneSwitchGeneratorBoneData;

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<BSBoneSwitchGeneratorBoneData*, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, n, sizeof(BSBoneSwitchGeneratorBoneData*));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141f5f430

// @f4 0x141f5f480
namespace f4m_141f5f480 {
// src: PDB 1.10.155
struct hkArrayBase_bool {
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

// src: PDB 1.10.155
struct hkResult {
    uint32_t code;
};

extern unsigned char DAT_14382a4d0[];

// hkArrayUtil::_reserve  // src: PDB 1.10.155
void FUN_1414d7140(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

// hkArray<bool,hkContainerHeapAllocator>::setSize  // src: PDB 1.10.155
void FUN_141f5f480(hkArrayBase_bool* thisPtr, int size)
{
    int capacity = thisPtr->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size;
        if (size < doubled)
            newCapacity = doubled;
        hkResult result;
        FUN_1414d7140(&result, DAT_14382a4d0, &thisPtr->m_data, newCapacity, 1);
        thisPtr->m_size = size;
    } else {
        thisPtr->m_size = size;
    }
}
}   // namespace f4m_141f5f480

// @f4 0x141f5f4e0
namespace f4m_141f5f4e0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkMultipleVertexBuffer;
struct Object2_141f5f4e0;
struct Object3_141f5f4e0;

struct hkMultipleVertexBuffer
{
    hkMultipleVertexBuffer(Object3_141f5f4e0* format, int numVertices);
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x107];
    unsigned char m118; // +0x118
    uint8_t pad119[0xf];
    void* m128; // +0x128
    void* m130; // +0x130
    int m138; // +0x138
    unsigned int m13c; // +0x13c
    void* m140; // +0x140
    int m148; // +0x148
    unsigned int m14c; // +0x14c
    int m150; // +0x150
    unsigned char m154; // +0x154
    uint8_t pad155[0x3];
    int m158; // +0x158
    uint8_t pad15c[0x2];
    unsigned char m15e; // +0x15e
};

struct Object2_141f5f4e0
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object3_141f5f4e0
{
    uint8_t pad0[0x100];
    int m100; // +0x100
};

extern unsigned char DAT_142ea4088[];
extern unsigned char DAT_14382a4d0[];
void* FUN_1414d7140(void*, void*, Object2_141f5f4e0*, int, int);
void* FUN_141ac79f0(void*, void*, int);
void* FUN_141ac7ae0(void*, void*);

// src: PC_PDB_2019 0x141f5f4e0
hkMultipleVertexBuffer::hkMultipleVertexBuffer(Object3_141f5f4e0* format, int numVertices)
{
    int tmp;
    this->m8 = 0xffff0001;
    this->m0 = DAT_142ea4088;
    FUN_141ac79f0(&this->m10, format, numVertices);
    Object2_141f5f4e0* sub = (Object2_141f5f4e0*)&this->m118;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->mc = 0x80000000;
    this->m128 = 0;
    this->m130 = 0;
    this->m138 = 0;
    this->m13c = 0x80000000;
    this->m140 = 0;
    this->m148 = 0;
    this->m14c = 0x80000000;
    FUN_141ac7ae0(&this->m10, format);
    this->m150 = numVertices;
    this->m154 = 0;
    this->m158 = 1;
    this->m15e = 0;
    int value6 = format->m100;
    if (((int)(sub->mc & 0x3fffffff)) < format->m100)
    {
        int value4 = format->m100;
        FUN_1414d7140(&tmp, DAT_14382a4d0, sub, (format->m100 < ((int)((sub->mc & 0x3fffffff) + (sub->mc & 0x3fffffff))) ? (sub->mc & 0x3fffffff) + (sub->mc & 0x3fffffff) : format->m100), 7);
        value6 = value4;
    }
    sub->m8 = value6;
}
}   // namespace f4m_141f5f4e0

// @f4 0x141f5f5f0
namespace f4m_141f5f5f0 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142ea4088;
Obj* FUN_141f5f5f0(Obj* self) { self->m_value = &DAT_142ea4088; return self; }
}   // namespace f4m_141f5f5f0

// @f4 0x141f5fac0
namespace f4m_141f5fac0 {
class hkBool
{
public:
    hkBool& operator=(bool b) { m_bool = static_cast<char>(b); return *this; }
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

template <class T>
class hkArray
{
public:
    void setSizeUnchecked(int n) { m_size = n; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    enum LockResult { SUCCESS, FAILURE };

    struct LockInput
    {
        int m_startVertex;          // 0x00
        int m_numVertices;          // 0x04
        bool m_noWait;              // 0x08
        bool m_contiguousAccess;    // 0x09
        int m_lockFlags;            // 0x0c
    };

    struct LockedVertices
    {
        char m_buffers[768];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
    };

    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual LockResult lock(const LockInput& inputIn, LockedVertices& lockedVerticesOut);
};

struct LockedElement_141f5fac0
{
    uint8_t m_vertexBufferIndex;    // 0x00
    uint8_t m_elementIndex;         // 0x01
    uint8_t m_pad2;                 // 0x02
    uint8_t m_lockedBufferIndex;    // 0x03
    uint8_t m_lockFlags;            // 0x04
    uint8_t m_vertexFormatIndex;    // 0x05
    uint8_t m_pad6;                 // 0x06
};

struct ElementInfo_141f5fac0
{
    uint8_t m_vertexBufferIndex;
    uint8_t m_elementIndex;
};

class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual LockResult lock(const LockInput& inputIn, LockedVertices& lockedVerticesOut);

protected:
    LockResult _lockElements(const LockInput& input, LockedVertices& lockedVerticesOut);

public:
    char pad010[0x110 - 0x10];
    int m_numFormatElements;                    // 0x110 (m_vertexFormat.m_numElements)
    char pad114[0x118 - 0x114];
    hkArray<LockedElement_141f5fac0> m_lockedElements;  // 0x118
    char pad128[0x130 - 0x128];
    hkArray<ElementInfo_141f5fac0> m_elementInfos;      // 0x130
    char pad140[0x154 - 0x140];
    hkBool m_isLocked;                          // 0x154
    char pad155[0x15c - 0x155];
    hkBool m_writeLock;                         // 0x15c
};

// src: PC_PDB_2019 0x141f5fac0
hkMeshVertexBuffer::LockResult hkMultipleVertexBuffer::lock(const LockInput& inputIn, LockedVertices& lockedVerticesOut)
{
    if (m_isLocked)
        return (LockResult)0;
    m_writeLock = (inputIn.m_lockFlags & 2) != 0;
    const int numElements = m_numFormatElements;
    m_lockedElements.setSizeUnchecked(numElements);
    for (int i = 0; i < numElements; i++)
    {
        const ElementInfo_141f5fac0& elementInfo = m_elementInfos[i];
        LockedElement_141f5fac0& lockedElement = m_lockedElements[i];
        lockedElement.m_vertexBufferIndex = elementInfo.m_vertexBufferIndex;
        lockedElement.m_elementIndex = elementInfo.m_elementIndex;
        lockedElement.m_lockFlags = (uint8_t)inputIn.m_lockFlags;
        lockedElement.m_vertexFormatIndex = (uint8_t)i;
        lockedElement.m_lockedBufferIndex = (uint8_t)i;
    }
    return _lockElements(inputIn, lockedVerticesOut);
}
}   // namespace f4m_141f5fac0

// @f4 0x141f5fb90
namespace f4m_141f5fb90 {
// Havok 2014.1: hkMeshVertexBuffer.h

struct hkVertexFormat
{
	enum { MAX_ELEMENTS = 32 };

	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint8 m_flags;
		hkUint8 m_pad[3];
	};

	hkVertexFormat();
	hkVertexFormat(const hkVertexFormat& rhs);

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices;
		struct LockInput
		{
			int m_startVertex;
			int m_numVertices;
			hkBool m_noWait;
			hkBool m_contiguousAccess;
			int m_lockFlags;
		};
		struct PartialLockInput
		{
			int m_numLockFlags;
			int m_elementIndices[hkVertexFormat::MAX_ELEMENTS];
			hkUint8 m_lockFlags[hkVertexFormat::MAX_ELEMENTS];
		};
		enum LockFlags { ACCESS_READ = 1, ACCESS_WRITE = 2, ACCESS_READ_WRITE = 3, ACCESS_WRITE_DISCARD = 4, ACCESS_ELEMENT_ARRAY = 8 };
		enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };

		hkMeshVertexBuffer() {}

		virtual hkMeshVertexBuffer* clone() = 0;
		virtual bool isSharable() = 0;
		virtual void getVertexFormat( hkVertexFormat& formatOut ) = 0;
		virtual int getNumVertices() = 0;
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut ) = 0;
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData) = 0;
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData) = 0;
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
		virtual void unlock( const LockedVertices& lockedVertices ) = 0;
};

class hkMemoryMeshVertexBuffer;

// Havok 2014.1: hkMultipleVertexBuffer.h
class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
	public:
		virtual hkMeshVertexBuffer* clone();
		virtual bool isSharable() { return m_isSharable; }
		virtual void getVertexFormat( hkVertexFormat& formatOut ) { formatOut = m_vertexFormat; }
		virtual int getNumVertices() { return m_numVertices; }
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut );
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut);
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData);
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData);
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData);
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData);
		virtual void unlock( const LockedVertices& lockedVertices );

		struct VertexBufferInfo
		{
			hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
			struct hkMeshVertexBuffer::LockedVertices* m_lockedVertices;
			hkBool m_isLocked;
		};

		struct ElementInfo
		{
			hkUint8 m_vertexBufferIndex;
			hkUint8 m_elementIndex;
		};

		struct LockedElement
		{
			hkUint8 m_vertexBufferIndex;
			hkUint8 m_elementIndex;
			hkUint8 m_lockedBufferIndex;
			hkUint8 m_vertexFormatIndex;
			hkUint8 m_lockFlags;
			hkUint8 m_outputBufferIndex;
			hkInt8 m_emulatedIndex;
		};

	protected:
		hkMeshVertexBuffer::LockResult _lockElements( const hkMeshVertexBuffer::LockInput& input, hkMeshVertexBuffer::LockedVertices& lockedOut);

		struct hkVertexFormat m_vertexFormat;
		hkArray<struct LockedElement> m_lockedElements;
		hkRefPtr<hkMemoryMeshVertexBuffer> m_lockedBuffer;
		hkArray<struct ElementInfo> m_elementInfos;
		hkArray<struct VertexBufferInfo> m_vertexBufferInfos;
		int m_numVertices;
		hkBool m_isLocked;
		hkUint32 m_updateCount;
		hkBool m_writeLock;
		hkBool m_isSharable;
		hkBool m_constructionComplete;
};

// Locks only the elements named in partialInput, in that order, with their own lock flags.
// src: PC_PDB_2019 0x141f5fb90
hkMeshVertexBuffer::LockResult hkMultipleVertexBuffer::partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut)
{
	if (m_isLocked)
	{
		return RESULT_FAILURE;
	}

	const int numElements = partialInput.m_numLockFlags;
	m_lockedElements.setSizeUnchecked(numElements);

	int allLockFlags = 0;
	for (int i = 0; i < numElements; i++)
	{
		const ElementInfo& elementInfo = m_elementInfos[partialInput.m_elementIndices[i]];
		LockedElement& lockedElement = m_lockedElements[i];

		lockedElement.m_vertexBufferIndex = elementInfo.m_vertexBufferIndex;
		lockedElement.m_elementIndex = elementInfo.m_elementIndex;

		const int lockFlags = partialInput.m_lockFlags[i];
		lockedElement.m_outputBufferIndex = hkUint8(i);
		allLockFlags |= lockFlags;
		lockedElement.m_lockFlags = hkUint8(lockFlags);
		lockedElement.m_vertexFormatIndex = hkUint8(partialInput.m_elementIndices[i]);
	}

	m_writeLock = (allLockFlags & ACCESS_WRITE) != 0;

	return _lockElements(input, lockedOut);
}
}   // namespace f4m_141f5fb90

// @f4 0x141f5fc80
namespace f4m_141f5fc80 {
// src: PC_PDB_2019 0x141f5fc80
// hkMultipleVertexBuffer::setElementVectorArray
// Hands the locked vertices of one element to the mesh vertex buffer utility, which
// reads the element's vector array.

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

struct hkResult
{
public:
    enum Result
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    hkResult() : m_result(HK_FAILURE) {}

    Result m_result;
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementVectorArray(hkMeshVertexBuffer::LockedVertices const& lockedVertices, int elementIndex, float* data);
};

class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual void setElementVectorArray(hkMeshVertexBuffer::LockedVertices const& lockedVertices, int elementIndex, float const* data);
};

void hkMultipleVertexBuffer::setElementVectorArray(hkMeshVertexBuffer::LockedVertices const& lockedVertices, int elementIndex, float const* data)
{
    hkMeshVertexBufferUtil::getElementVectorArray(lockedVertices, elementIndex, const_cast<float*>(data));
}
}   // namespace f4m_141f5fc80

// @f4 0x141f5fca0
namespace f4m_141f5fca0 {
// src: PC_PDB_2019 0x141f5fca0

struct hkResult
{
    int m_result;
    hkResult() : m_result(0) {}
};

struct hkMeshVertexBuffer
{
    struct LockedVertices
    {
        int unk00;
    };
};

struct hkMeshVertexBufferUtil
{
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                          int elementIndex, const float* data);
};

struct hkMultipleVertexBuffer
{
    void setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                               int elementIndex, const float* data);
};

void hkMultipleVertexBuffer::setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                                   int elementIndex, const float* data)
{
    hkResult result;
    hkMeshVertexBufferUtil::setElementVectorArray(lockedVertices, elementIndex, data);
}
}   // namespace f4m_141f5fca0

// @f4 0x141f5fcc0
namespace f4m_141f5fcc0 {
struct hkResult
{
    uint64_t m_value0;
    uint64_t m_value1;
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        uint8_t m_unk000[0x310];  // 784 bytes
    };
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, int* data);
};

void FUN_141f5fcc0(void* pThis, const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, int* data)
{
    hkMeshVertexBufferUtil::getElementIntArray(lockedVertices, elementIndex, data);
}
}   // namespace f4m_141f5fcc0

// @f4 0x141f5fce0
namespace f4m_141f5fce0 {
class hkMeshVertexBuffer {
public:
    struct LockedVertices;

    virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* data);
};

class hkMultipleVertexBuffer : public hkMeshVertexBuffer {
public:
    virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* data);
};

// The outcome of a vertex-buffer utility call.
struct hkResult {
    int m_result;      // +0x00
    int m_reserved;    // +0x04
    void* m_message;   // +0x08
};

class hkMeshVertexBufferUtil {
public:
    static hkResult setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex,
                                       const int* data);
};

// src: PC_PDB_2019 0x141f5fce0
void hkMultipleVertexBuffer::setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                                int elementIndex, const int* data)
{
    hkMeshVertexBufferUtil::setElementIntArray(lockedVertices, elementIndex, data);
}
}   // namespace f4m_141f5fce0

// @f4 0x141f5fd00
namespace f4m_141f5fd00 {
typedef uint64_t code_t(...);


void FUN_141f5de90(int64_t a1,int a2,int64_t *a3);
void FUN_141f60060(int64_t a1);
void FUN_142001d10(uint64_t *a1,uint64_t *a2,uint32_t a3);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};
static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141f5fd00(int64_t a1)
{
  int *pi1;

  int64_t *pl3;
  uint32_t u4;
  int64_t l5;
  int64_t l6;
  uint8_t *pb7;


  uint8_t s28 [32];
  
  if (*(char *)(a1 + 0x154) != '\0') {
    if (*(int64_t **)(a1 + 0x128) != (int64_t *)0x0) {
      u4 = ((**(uint32_t (**)(...))(**(int64_t **)(a1 + 0x128) + 0x38))(*(int64_t **)(a1 + 0x128)));
      l5 = (int64_t)*(int *)(a1 + 0x120);
      if (l5 > 0) {
        l6 = 0;
        do {
          pb7 = (uint8_t *)(*(int64_t *)(a1 + 0x118) + l6);
          if (((pb7[4] & 2) != 0) && ((char)pb7[6] >= 0)) {
            FUN_141f5de90(*(uint64_t *)(a1 + 0x128),(int)(char)pb7[6],(int64_t *)(s28));
            FUN_142001d10((uint64_t *)(s28),(uint64_t *)(*(int64_t *) (*(int64_t *)(a1 + 0x140) + 8 + (uint64_t)*pb7 * 0x18) + (uint64_t)pb7[2] * 0x18),u4);
          }
          l6 = l6 + 7;
          l5 = l5 + -1;
        } while (l5 != 0);
      }
      pl3 = *(int64_t **)(a1 + 0x128);
      if ((pl3 != (int64_t *)0x0)) {
        HkRemoveReference((void *)pl3);
      }
      *(uint64_t *)(a1 + 0x128) = 0;
    }
    FUN_141f60060(a1);
    if (*(char *)(a1 + 0x15c) != '\0') {
      pi1 = (int *)(a1 + 0x158);
      *pi1 = *pi1 + 1;
      if (*pi1 == 0) {
        *(uint32_t *)(a1 + 0x158) = 1;
      }
    }
    *(uint8_t *)(a1 + 0x154) = 0;
  }
  return;
}
}   // namespace f4m_141f5fd00

// @f4 0x141f5fe60
namespace f4m_141f5fe60 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator singleton

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& expandOne()
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        return m_data[m_size++];
    }
};

class hkMeshVertexBuffer {
public:
    virtual ~hkMeshVertexBuffer();
    uint64_t m_refHeader;
};

class hkMultipleVertexBuffer : public hkMeshVertexBuffer {
public:
    struct ElementInfo {
        uint8_t m_vertexBufferIndex;
        uint8_t m_elementIndex;
    };

    void addElement(int vertexBufferIndex, int elementIndex);

    char pad[0x130 - 0x10];
    hkArray<ElementInfo> m_elementInfos;
};

// src: PC_PDB_2019 0x141f5fe60
void hkMultipleVertexBuffer::addElement(int vertexBufferIndex, int elementIndex)
{
    ElementInfo& info = m_elementInfos.expandOne();
    info.m_vertexBufferIndex = (uint8_t)vertexBufferIndex;
    info.m_elementIndex = (uint8_t)elementIndex;
}
}   // namespace f4m_141f5fe60

// @f4 0x141f5fed0
namespace f4m_141f5fed0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkBool
{
public:
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
};

template <class TYPE>
class hkRefPtr
{
public:
    hkRefPtr<TYPE>& operator=(TYPE* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    TYPE* m_pntr;
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMultipleVertexBuffer
{
public:
    struct VertexBufferInfo
    {
        VertexBufferInfo() { m_vertexBuffer.m_pntr = 0; m_isLocked = false; }
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        void* m_lockedVertices;
        hkBool m_isLocked;
    };

    void addVertexBuffer(hkMeshVertexBuffer* vertexBuffer);

    char pad00[0x140];
    hkArrayBase<VertexBufferInfo> m_vertexBufferInfos;  // 0x140
};

// src: PC_PDB_2019 0x141f5fed0
void hkMultipleVertexBuffer::addVertexBuffer(hkMeshVertexBuffer* vertexBuffer)
{
    hkArrayBase<VertexBufferInfo>* infos = &m_vertexBufferInfos;
    if (infos->m_size == (infos->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, infos, sizeof(VertexBufferInfo));
    new (&infos->m_data[infos->m_size]) VertexBufferInfo();
    VertexBufferInfo& info = infos->m_data[infos->m_size++];
    if (vertexBuffer)
        vertexBuffer->addReference();
    hkMeshVertexBuffer* old = info.m_vertexBuffer.m_pntr;
    if (old)
        old->removeReference();
    info.m_vertexBuffer.m_pntr = vertexBuffer;
}
}   // namespace f4m_141f5fed0

// @f4 0x141f5ffc0
namespace f4m_141f5ffc0 {
class hkBool
{
public:
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

template <class TYPE>
class hkRefPtr
{
public:
    TYPE* operator->() const { return m_pntr; }
    TYPE* val() const { return m_pntr; }
    TYPE* m_pntr;
};

template <typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshVertexBuffer
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool isSharable();
};

class hkMultipleVertexBuffer
{
public:
    struct VertexBufferInfo
    {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        void* m_lockedVertices;
        int m_lockedFlags;
        hkBool m_isLocked;
    };

    void completeConstruction();

    char pad00[0x140];
    hkArrayBase<VertexBufferInfo> m_vertexBufferInfos;  // 0x140
    int m_numVertices;                                  // 0x150
    hkBool m_isLocked;                                  // 0x154
    unsigned int m_updateCount;                         // 0x158
    hkBool m_writeLock;                                 // 0x15c
    hkBool m_isSharable;                                // 0x15d
    hkBool m_constructionComplete;                      // 0x15e
};

// src: PC_PDB_2019 0x141f5ffc0
void hkMultipleVertexBuffer::completeConstruction()
{
    m_isSharable = true;
    for (int i = 0; i < m_vertexBufferInfos.getSize(); i++)
    {
        if (!m_vertexBufferInfos[i].m_vertexBuffer->isSharable())
        {
            m_isSharable = false;
            break;
        }
    }
    m_constructionComplete = true;
}
}   // namespace f4m_141f5ffc0
