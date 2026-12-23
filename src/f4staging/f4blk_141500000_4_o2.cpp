// src/f4staging/f4blk_141500000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141504050
namespace f4m_141504050 {
struct ArrayAllocator;

struct WordArray
{
    uint16_t* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void FUN_1414d7140(ReserveResult* result, ArrayAllocator* allocator,
                   WordArray* array, int32_t capacity, int32_t elementSize);

inline void ReserveWords(WordArray* array, ArrayAllocator* allocator, int32_t size)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t grownCapacity = capacity * 2;
        ReserveResult result;
        FUN_1414d7140(&result, allocator, array,
                      size < grownCapacity ? grownCapacity : size, sizeof(uint16_t));
    }
}

void FUN_141504050(WordArray* array, ArrayAllocator* allocator,
                   const uint16_t* source, int32_t count)
{
    const int32_t size = array->size + count;
    if (size > (array->capacityAndFlags & 0x3fffffff))
    {
        ReserveWords(array, allocator, size);
    }

    uint16_t* destination = array->entries + array->size;
    for (int32_t index = 0; index < count; ++index)
    {
        destination[index] = source[index];
    }
    array->size = size;
}
}   // namespace f4m_141504050

// @f4 0x1415040f0
namespace f4m_1415040f0 {
// Havok's allocator interface.  src: RTTI (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// An hkArray of 8-byte elements (pointers).  src: Havok SDK (hkArrayBase layout and flags)
class hkPointerArray1415040f0 {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok SDK (hkArrayBase::_clearAndDeallocate)
void hkPointerArray1415040f0::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1415040f0

// @f4 0x141504150
namespace f4m_141504150 {
// src: Havok (hkArrayBase<T>::_expandBy for a 1-byte element): grows the array by n elements (reserving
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

struct Element141504150
{
    char data[0x1];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141504150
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
T* hkArrayBase141504150<T>::_expandBy(hkMemoryAllocator& alloc, int n)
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

template class hkArrayBase141504150<Element141504150>;
}   // namespace f4m_141504150

// @f4 0x1415041c0
namespace f4m_1415041c0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1415041c0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned short>::_pushBack(hkMemoryAllocator& alloc, unsigned short const& t);
}   // namespace f4m_1415041c0

// @f4 0x141504210
namespace f4m_141504210 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141504210(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        FUN_1414d7140(res, alloc, self, numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141504210

// @f4 0x141504260
namespace f4m_141504260 {
// src: PC_PDB_2019 0x141504260

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    void addExternalReference() const
    {
        ++m_externalCount;
        ++m_count;
    }

    mutable unsigned short m_externalCount; // 08
    mutable short m_memSize;                // 0a
    mutable int m_count;                    // 0c
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void f1();                  // 08
    virtual const char* getName() const; // 10
};

class hkDataClass
{
public:
    hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}
    const char* getName() const { return m_impl->getName(); }
    const hkDataClassImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0; // 08
    virtual const hkDataClassImpl* getClass() const = 0; // 10
};

class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}
    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    hkDataObject(const hkDataObject& other) : m_impl(other.m_impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    bool isNull() const { return m_impl == 0; }

    hkDataClass getClass() const { return hkDataClass(m_impl->getClass()); }

    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataWorldNative
{
public:
    hkDataObjectImpl* wrapObject(void* object, const hkClass& klass) const;
};

class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual void f4();                                                  // 20
    virtual const hkClass* getClassByName(const char* name) const = 0;  // 28
};

class hkPackfileWriter
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    public:
        virtual void addObjectCallback(void*& objectOut, const hkClass*& klassOut) = 0; // 20
    };
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0; // 20
    };
};

namespace
{
    class ForwardingPackfileListerer : public hkTagfileWriter::AddDataObjectListener
    {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object);

        hkPackfileWriter::AddObjectListener* m_listener; // 10
        hkDataWorldNative* m_world;                      // 18
        const hkClassNameRegistry* m_classNameRegistry;  // 20
    };

    hkDataObject ForwardingPackfileListerer::addDataObjectCallback(const hkDataObject& object)
    {
        if (m_listener && !object.isNull())
        {
            const hkDataClassImpl* classPtr = object.getClass().m_impl;
            const char* name = classPtr->getName();
            const hkClass* objPtr = m_classNameRegistry->getClassByName(name);

            hkDataObject_Handle handle = object.getHandle();
            const hkClass* klass = handle.p1 ? (const hkClass*)handle.p1 : objPtr;

            void* objectOut = handle.p0;
            const hkClass* klassOut = klass;
            m_listener->addObjectCallback(objectOut, klassOut);

            if (objectOut != handle.p0 || klassOut != klass)
            {
                if (objectOut)
                    return hkDataObject(m_world->wrapObject(objectOut, *klassOut));
                return hkDataObject();
            }
        }

        return object;
    }
}
}   // namespace f4m_141504260

// @f4 0x1415043f0
namespace f4m_1415043f0 {
// src: reasoned; a 16-byte value of four floats
struct Vector4_1415043f0 {
    float x;
    float y;
    float z;
    float w;
};

// src: reasoned layout: a callback stored at +0x10
struct Callback_1415043f0 {
    void* unk00;                                       // 00
    void* unk08;                                       // 08
    void* (*function)(const __m128* value);            // 10
};

// src: reasoned; calls the stored callback with a local copy of the value. Name unknown.
void* FUN_1415043f0(const Callback_1415043f0* callback, const Vector4_1415043f0* value)
{
    __m128 copy = _mm_loadu_ps(&value->x);
    return callback->function(&copy);
}
}   // namespace f4m_1415043f0

// @f4 0x141504420
namespace f4m_141504420 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1417c6300(void*, void*);
void* FUN_1417c8e30(void*, void*, int);

void* FUN_141504420(Object* apArg1, void* apArg2, void* apArg3)
{
    void* result = FUN_1417c8e30(&apArg1->m10, apArg3, 0);
    if (result != 0)
    {
        FUN_1417c6300(result, apArg2);
    }
    return result;
}
}   // namespace f4m_141504420

// @f4 0x141504470
namespace f4m_141504470 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141504470 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141504470 DAT_14382a4c8;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141504470 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_141504470(PointerArray_141504470* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141504470* allocator = &DAT_14382a4c8;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141504470

// @f4 0x1415044d0
namespace f4m_1415044d0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return DAT_14382a4c8;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1415044d0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template char* hkArray<char, hkContainerTempAllocator>::expandBy(int n);
}   // namespace f4m_1415044d0

// @f4 0x141504620
namespace f4m_141504620 {
void* FUN_1417c8e30(void* context, void* allocator, void* unused);
void FUN_1417c6320(void* object, void* key, uint32_t value);

struct FactoryContext_141504620
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t value;
};

void* FUN_141504620(FactoryContext_141504620* context, void* key, void* allocator)
{
    void* object = FUN_1417c8e30((uint8_t*)context + 0x10, allocator, 0);
    if (object != nullptr)
    {
        FUN_1417c6320(object, key, context->value);
        return object;
    }
    return nullptr;
}
}   // namespace f4m_141504620

// @f4 0x1415046b0
namespace f4m_1415046b0 {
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
    virtual void* vf2(void*);
};

struct Object3
{
    void* m0; // +0x0
};


void* FUN_1415046b0(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m0->vf2(apArg2);
    return apArg2;
}
}   // namespace f4m_1415046b0

// @f4 0x1415046e0
namespace f4m_1415046e0 {
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

class hkDataObjectImpl {
public:
    virtual void dummy0();
    virtual hkDataObject_Handle getHandle() const;
};

class hkDataObject {
public:
    // src: PC_PDB_2019 0x1415046e0
    hkDataObject_Handle getHandle() const;
    hkDataObjectImpl* m_impl;
};

hkDataObject_Handle hkDataObject::getHandle() const
{
    hkDataObject_Handle h = { 0, 0 };
    return m_impl ? m_impl->getHandle() : h;
}
}   // namespace f4m_1415046e0

// @f4 0x141504810
namespace f4m_141504810 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1417c8e30(void*, void*, int);

void FUN_141504810(Object* apArg1, void* apArg2)
{
    FUN_1417c8e30(&apArg1->m10, apArg2, 0);
}
}   // namespace f4m_141504810

// @f4 0x141504820
namespace f4m_141504820 {
__int64 FUN_141504820(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141504820

// @f4 0x141504830
namespace f4m_141504830 {
void FUN_1417c8e20();

void FUN_141504830(void)
{
    FUN_1417c8e20();
    return;
}
}   // namespace f4m_141504830

// @f4 0x141504840
namespace f4m_141504840 {
void FUN_1416dc990(void* a, void* b, int64_t value);

// Forwards with the value widened.
void FUN_141504840(void* a, void* b, int32_t value)
{
    FUN_1416dc990(a, b, value);
}
}   // namespace f4m_141504840

// @f4 0x141504850
namespace f4m_141504850 {
void FUN_1417c8e30();

void FUN_141504850(void)
{
    FUN_1417c8e30();
    return;
}
}   // namespace f4m_141504850

// @f4 0x141504860
namespace f4m_141504860 {
// hkArray<hkUint16>.
struct UInt16Array141504860 {
    uint16_t* data;  // 00
    int32_t size;    // 08
    int32_t capacity;// 0C

    int32_t FUN_141504860(const uint16_t& value, int32_t start, int32_t end) const;
};

// hkArray::indexOf: the first index in [start, end) holding `value` (end < 0 means the whole array), or -1.
int32_t UInt16Array141504860::FUN_141504860(const uint16_t& value, int32_t start, int32_t end) const
{
    if (end < 0)
    {
        end = size;
    }
    for (int32_t i = start; i < end; ++i)
    {
        if (data[i] == value)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace f4m_141504860

// @f4 0x1415048a0
namespace f4m_1415048a0 {
void FUN_1417c8ee0();

void FUN_1415048a0(void)
{
    FUN_1417c8ee0();
    return;
}
}   // namespace f4m_1415048a0

// @f4 0x1415048b0
namespace f4m_1415048b0 {
class NiObject {
public:
    bool FUN_1415048b0();

    void* vtable;
};

bool NiObject::FUN_1415048b0()
{
    return vtable == 0;
}
}   // namespace f4m_1415048b0

// @f4 0x1415048c0
namespace f4m_1415048c0 {
// A bool returned through a hidden result slot.
struct BoolResult {
    BoolResult() {}
    BoolResult(bool value) : value(value) {}
    bool value;
};

class InnerStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BoolResult HasData();
};

// Reads ahead from an inner stream.  src: RTTI
class PeekStreamReader {
public:
    BoolResult FUN_1415048c0();

    void* vtable;
    uint64_t unk08;
    InnerStream* inner;
    uint64_t unk18;
    uint64_t unk20;
    int32_t position;
};

// True while a position is set and the inner stream still has data.
BoolResult PeekStreamReader::FUN_1415048c0() {
    if (position >= 0 && inner->HasData().value) {
        return BoolResult(true);
    }
    return BoolResult(false);
}
}   // namespace f4m_1415048c0

// @f4 0x141504900
namespace f4m_141504900 {
// src: reasoned; a stub that reports no value.
int FUN_141504900()
{
    return 0;
}
}   // namespace f4m_141504900

// @f4 0x141504910
namespace f4m_141504910 {
void FUN_1417c90b0(void*, void*);

void* FUN_141504910(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141504910

// @f4 0x141504930
namespace f4m_141504930 {
extern uint64_t FUN_1417c8d30(uint64_t);
extern uint64_t FUN_1417c8d60(uint64_t, uint64_t);
extern uint64_t FUN_1417c8d70(uint64_t, uint64_t);
extern uint64_t FUN_1417c8e20(uint64_t, uint64_t);
extern void FUN_1417c8ee0(uint64_t, uint64_t, uint64_t);
extern void FUN_1417c90b0(uint64_t, uint64_t, uint64_t);

void FUN_141504930(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  char buffer10 [8];

  argument2 = argument2 + 0x10;
  value1 = FUN_1417c8d30((uint64_t)(argument2));
  FUN_1417c90b0((uint64_t)(argument2), (uint64_t)(buffer10), (uint64_t)(value1));
  while (buffer10[0] != '\0') {
    value2 = FUN_1417c8e20((uint64_t)(argument2), (uint64_t)(value1));
    value3 = FUN_1417c8d60((uint64_t)(argument2), (uint64_t)(value1));
    FUN_1417c8ee0((uint64_t)(argument1 + 0x10), (uint64_t)(value3), (uint64_t)(value2));
    value1 = FUN_1417c8d70((uint64_t)(argument2), (uint64_t)(value1));
    FUN_1417c90b0((uint64_t)(argument2), (uint64_t)(buffer10), (uint64_t)(value1));
  }
  return;
}
}   // namespace f4m_141504930

// @f4 0x1415049e0
namespace f4m_1415049e0 {
extern "C" void FUN_141504540(void* self, uint32_t count);
extern "C" void FUN_1416550a0(const void* src, void* dst, uint32_t size);

struct Cls_1415049e0 {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
    uint8_t unk24[4];
    int32_t unk28;
};

extern "C" uint32_t FUN_1415049e0(Cls_1415049e0* self, const void* src, uint32_t count)
{
    int32_t r8d = self->unk28 + count;
    if (r8d >= static_cast<int32_t>(self->unk20)) {
        FUN_141504540(self, count);
    }
    int32_t rax = self->unk28;
    int32_t ecx = static_cast<int32_t>(self->unk20) - rax;
    if (ecx < static_cast<int32_t>(count)) {
        count = ecx;
    }
    if (count != 0) {
        void* dst = static_cast<uint8_t*>(self->unk18) + rax;
        FUN_1416550a0(src, dst, count);
    }
    return count;
}
}   // namespace f4m_1415049e0

// @f4 0x141504a50
namespace f4m_141504a50 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141504a50
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned short, hkContainerHeapAllocator>::pushBack(unsigned short const& e);
}   // namespace f4m_141504a50

// @f4 0x141504ad0
namespace f4m_141504ad0 {
// `anonymous namespace'::PeekStreamReader, virtual function slot 5 (src: RTTI).
// The function reads a byte count through the vtable and accumulates it in a member.
namespace {

class PeekStreamReader {
public:
    virtual int slot0() = 0;
    virtual int slot1() = 0;
    virtual int slot2() = 0;
    virtual int slot3() = 0;
    virtual int slot4() = 0;
    virtual int peek();
    virtual int slot6() = 0;
    virtual int readCount() = 0;   // vtable offset 0x38

    char reserved[0x20];
    int accumulated;
};

int PeekStreamReader::peek() {
    int n = readCount();
    accumulated += n;
    return n;
}

}   // namespace
}   // namespace f4m_141504ad0

// @f4 0x141504af0
namespace f4m_141504af0 {
void FUN_1417c8ee0(void* self, void* value, void* ptr);

void FUN_141504af0(void* self, void** arg)
{
    FUN_1417c8ee0((char*)self + 0x10, *arg, arg);
}
}   // namespace f4m_141504af0

// @f4 0x141504b00
namespace f4m_141504b00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkDataRefCounted
{
public:
    virtual void unknown000(int flags) const;
    mutable uint16_t externalReferences;
    mutable uint32_t referenceCount;
};

void FUN_141504b00(const hkDataRefCounted* object)
{
    object->externalReferences += 0xffff;
    if (--object->referenceCount == 0)
        object->unknown000(1);
}
}   // namespace f4m_141504b00

// @f4 0x141504b20
namespace f4m_141504b20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkDataRefCounted
{
    virtual void unknown000(int flags) const;
    uint8_t unknown008[0x4];
    mutable uint32_t refCount;
};

void FUN_141504b20(const hkDataRefCounted* object)
{
    if (--object->refCount == 0)
        object->unknown000(1);
}
}   // namespace f4m_141504b20

// @f4 0x141504b40
namespace f4m_141504b40 {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x141504b40 (struct hkResult hkArray<char,struct hkContainerTempAllocator>::reserveExactly(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

extern hkMemoryAllocator DAT_14382a4c8;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4c8; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    hkResult reserveExactly(int size);
};

template <typename T, typename Allocator>
hkResult hkArray<T, Allocator>::reserveExactly(int size)
{
    return hkArrayBase<T>::_reserveExactly(AllocatorType().get(this), size);
}

template hkResult hkArray<char, hkContainerTempAllocator>::reserveExactly(int size);
}   // namespace f4m_141504b40

// @f4 0x141504ba0
namespace f4m_141504ba0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_141504ba0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141504ba0
template <>
void hkRefPtr<Obj_141504ba0>::setAndDontIncrementRefCount(Obj_141504ba0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141504ba0

// @f4 0x141504cd0
namespace f4m_141504cd0 {
struct CountedObject_141504cd0
{
    uint64_t unk00;
    uint16_t shortCount;
    uint32_t intCount;
};

struct SourceObject_141504cd0
{
    uint64_t unk00;
    uint64_t unk08;
    void* context;                
};

void* FUN_1417d9040(void* context, void* key, void* arg, void* allocator);

CountedObject_141504cd0** FUN_141504cd0(SourceObject_141504cd0* source, CountedObject_141504cd0** out, void* key, void* arg)
{
    if (key != 0)
    {
        CountedObject_141504cd0* result = (CountedObject_141504cd0*)FUN_1417d9040(*(void**)((char*)source + 0x18), key, arg, arg);
        *out = result;
        if (result != 0)
        {
            ++result->shortCount;
            ++result->intCount;
        }
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_141504cd0

// @f4 0x141504d20
namespace f4m_141504d20 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141504d20(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x50) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x50)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141504d20

// @f4 0x141504d50
namespace f4m_141504d50 {
extern "C" unsigned int DAT_145b02960;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface.  src: reasoned
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void blockFree(void* p, int numBytes);                        // slot 2 (0x10)
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);                          // slot 4 (0x20)
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;    // slot 9 (0x48)
};

// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504d50
extern "C" void FUN_141504d50(void* pThis, void* p, int numBytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(DAT_145b02960);
    pContext->m_p0050->blockFree(p, numBytes);
}
}   // namespace f4m_141504d50

// @f4 0x141504d90
namespace f4m_141504d90 {
extern uint32_t DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Thread-local holder: slot +0x50 points at the allocator reached through a
// four-entry virtual interface (the call uses vtable slot 3).
class ThreadHolder_141504d90 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* v03(int& reqNumBytesInOut);
};

class hkMemoryAllocator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

namespace hkContainerTempAllocator {
class Allocator : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
}

// src: PC_PDB_2019 0x141504d90
void* hkContainerTempAllocator::Allocator::bufAlloc(int& reqNumBytesInOut)
{
    void* block = TlsGetValue(DAT_145b02960);
    ThreadHolder_141504d90** holder = (ThreadHolder_141504d90**)((char*)block + 0x50);
    return (*holder)->v03(reqNumBytesInOut);
}
}   // namespace f4m_141504d90

// @f4 0x141504dc0
namespace f4m_141504dc0 {
extern "C" unsigned int DAT_145b02960;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface.  src: reasoned
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void blockFree(void* p, int numBytes);                        // slot 2 (0x10)
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);                          // slot 4 (0x20)
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;    // slot 9 (0x48)
};

// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504dc0
extern "C" void FUN_141504dc0(void* pThis, void* p, int numBytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(DAT_145b02960);
    pContext->m_p0050->bufFree(p, numBytes);
}
}   // namespace f4m_141504dc0

// @f4 0x141504e00
namespace f4m_141504e00 {
extern uint32_t DAT_145b02960;

struct ThreadContext_141504e00
{
    uint8_t unk00[0x50];
    void* dispatcher;
};

struct DispatchVtbl_141504e00
{
    uint8_t unk00[0x28];
    void* (*dispatch)(void* self, void* arg1, uint32_t arg2, void* arg3);
};

struct DispatchObject_141504e00
{
    DispatchVtbl_141504e00* vtbl;
};

void* FUN_141504e00(void* arg1, void* arg2, uint32_t arg3, void* arg4)
{
    void* tls = TlsGetValue(DAT_145b02960);
    ThreadContext_141504e00* context = (ThreadContext_141504e00*)tls;
    DispatchObject_141504e00* object = (DispatchObject_141504e00*)context->dispatcher;
    return object->vtbl->dispatch(object, arg2, arg3, arg4);
}
}   // namespace f4m_141504e00

// @f4 0x141504e50
namespace f4m_141504e50 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141504e50(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x50) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x50)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141504e50

// @f4 0x141504e80
namespace f4m_141504e80 {
extern "C" unsigned int DAT_145b02960;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface.  src: reasoned
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void blockFree(void* p, int numBytes);                        // slot 2 (0x10)
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);                          // slot 4 (0x20)
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;    // slot 9 (0x48)
};

// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504e80
extern "C" int FUN_141504e80(void* pThis, void const* obj, int nbytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(DAT_145b02960);
    return pContext->m_p0050->getAllocatedSize(obj, nbytes);
}
}   // namespace f4m_141504e80

// @f4 0x141504ec0
namespace f4m_141504ec0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141504ec0(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141504ec0

// @f4 0x141504ef0
namespace f4m_141504ef0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141504ef0(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141504ef0

// @f4 0x141504f30
namespace f4m_141504f30 {
extern uint32_t DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Thread-local holder: slot +0x58 points at the allocator reached through a
// four-entry virtual interface (the call uses vtable slot 3).
class ThreadHolder_141504f30 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* v03(int& reqNumBytesInOut);
};

class hkMemoryAllocator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

namespace hkContainerHeapAllocator {
class Allocator : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
}

// src: PC_PDB_2019 0x141504f30
void* hkContainerHeapAllocator::Allocator::bufAlloc(int& reqNumBytesInOut)
{
    void* block = TlsGetValue(DAT_145b02960);
    ThreadHolder_141504f30** holder = (ThreadHolder_141504f30**)((char*)block + 0x58);
    return (*holder)->v03(reqNumBytesInOut);
}
}   // namespace f4m_141504f30

// @f4 0x141504f60
namespace f4m_141504f60 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141504f60(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x20)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141504f60

// @f4 0x141504fa0
namespace f4m_141504fa0 {
extern uint32_t DAT_145b02960;

struct ThreadData_141504fa0
{
    uint8_t unk00[0x58];            
    void* object;                   
};

struct ForwardVtbl_141504fa0
{
    uint8_t unk00[0x28];            
    void* (*dispatch)(void* self, void* arg2, uint32_t arg3, void* arg4); 
};

struct ForwardObject_141504fa0
{
    ForwardVtbl_141504fa0* vtbl;    
};

void* FUN_141504fa0(void* unused, void* arg2, uint32_t arg3, void* arg4)
{
    void* tls = TlsGetValue(DAT_145b02960);
    ForwardObject_141504fa0* object = (ForwardObject_141504fa0*)((ThreadData_141504fa0*)tls)->object;
    return object->vtbl->dispatch(object, arg2, arg3, arg4);
}
}   // namespace f4m_141504fa0

// @f4 0x141504ff0
namespace f4m_141504ff0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141504ff0(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141504ff0
