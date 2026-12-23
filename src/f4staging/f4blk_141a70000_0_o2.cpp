// src/f4staging/f4blk_141a70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x141a70030
namespace f4m_141a70030 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141a70030(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141a70030

// @f4 0x141a70070
namespace f4m_141a70070 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141a70070(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
}
}   // namespace f4m_141a70070

// @f4 0x141a700b0
namespace f4m_141a700b0 {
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
void FUN_141a700b0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141a700b0

// @f4 0x141a701b0
namespace f4m_141a701b0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpCharacterProxy; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpCharacterProxy(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141a701b0

// @f4 0x141a70280
namespace f4m_141a70280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a6c670(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a70280(hkObj* self, uint32_t flags) {
    FUN_141a6c670(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a70280

// @f4 0x141a702e0
namespace f4m_141a702e0 {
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
    void FUN_141a702e0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141a702e0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a702e0

// @f4 0x141a70340
namespace f4m_141a70340 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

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
    void FUN_141a70340(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141a70340(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a70340

// @f4 0x141a703a0
namespace f4m_141a703a0 {
struct Element { void* agent; void* collidable; };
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
    void FUN_141a703a0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141a703a0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a703a0

// @f4 0x141a70400
namespace f4m_141a70400 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_141a70400(MemoryInterface& memory);
};
void Buffer::FUN_141a70400(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*12);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141a70400

// @f4 0x141a70450
namespace f4m_141a70450 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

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
    void FUN_141a70450(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141a70450(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a70450

// @f4 0x141a704b0
namespace f4m_141a704b0 {
struct Element { void* agent; void* collidable; };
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
    void FUN_141a704b0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141a704b0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a704b0

// @f4 0x141a70510
namespace f4m_141a70510 {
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
class hknpCharacterProxy {
public:
    // class key unknown (no RTTI)
    struct ObjectInteraction {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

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

// Adds one item at the end (growing the block when full) and returns it.  src: modding community (Buffout 4 PDB)
template <>
hknpCharacterProxy::ObjectInteraction& hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_expandOne(hkMemoryAllocator& allocator)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::FUN_1414d7200(allocator, this, sizeof(hknpCharacterProxy::ObjectInteraction));
    }
    return m_data[m_size++];
}
}   // namespace f4m_141a70510

// @f4 0x141a70560
namespace f4m_141a70560 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_141a70560(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_141a70560(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141a70560

// @f4 0x141a705b0
namespace f4m_141a705b0 {
struct Transform
{
    __m128 rotationX;
    __m128 rotationY;
    __m128 rotationZ;
    __m128 translation;
};

struct TransformArray
{
    Transform* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct ArrayAllocator;
void FUN_1414d7200(ArrayAllocator* allocator, TransformArray* array, uint32_t entrySize);

void FUN_141a705b0(TransformArray* array, ArrayAllocator* allocator, const Transform& value)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, array, sizeof(Transform));
    new (array->entries + array->size) Transform(value);
    ++array->size;
}
}   // namespace f4m_141a705b0

// @f4 0x141a70620
namespace f4m_141a70620 {
// src: New Vegas reference; FO4 target uses its address-specific name.
struct Element { float t,a,b; };
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141a70620(Allocator& allocator, const Element& value);
};
void Array::FUN_141a70620(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 new (data+count) Element(value);
 ++count;
}
}   // namespace f4m_141a70620

// @f4 0x141a70690
namespace f4m_141a70690 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141a70690(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a70690

// @f4 0x141a706e0
namespace f4m_141a706e0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141a706e0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a706e0

// @f4 0x141a70730
namespace f4m_141a70730 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141a70730(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a70730

// @f4 0x141a70780
namespace f4m_141a70780 {
// src: Havok (hkArrayBase<T>::_setSize for a 64-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141a70780
{
    char data[0x40];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141a70780
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141a70780<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase141a70780<Element141a70780>;
}   // namespace f4m_141a70780

// @f4 0x141a707e0
namespace f4m_141a707e0 {
// Stand-in for the array this method grows: inline data pointer, element count,
// and a packed capacity word whose low 30 bits hold the real capacity.
struct StageArray {
    void* data;
    int size;
    int capacityFlags;
};

// Grows the backing store of an array to at least minCount elements and writes
// the outcome to *result.  src: call site
extern "C" void* FUN_1414d7140(bool* result, void* allocator, StageArray* array,
                               int minCount, int itemSize);

void FUN_141a707e0(StageArray* array, void* allocator, int count)
{
    int capacity = array->capacityFlags & 0x3fffffff;
    if (capacity < count) {
        int doubled = capacity + capacity;
        int newCapacity = count < doubled ? doubled : count;
        bool result;
        FUN_1414d7140(&result, allocator, array, newCapacity, 2 * sizeof(void*));
        array->size = count;
    } else {
        array->size = count;
    }
}
}   // namespace f4m_141a707e0

// @f4 0x141a70860
namespace f4m_141a70860 {
struct Object_141a70860
{
    void FUN_141a70860();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a70860::FUN_141a70860()
{
    callback(context);
}
}   // namespace f4m_141a70860

// @f4 0x141a70870
namespace f4m_141a70870 {
// FUN_141a70870: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a70870 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_141a70870();
};

void Object_141a70870::FUN_141a70870()
{
    value = 0;
}
}   // namespace f4m_141a70870

// @f4 0x141a70880
namespace f4m_141a70880 {
// FUN_141a70880: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a70880 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_141a70880();
};

void Object_141a70880::FUN_141a70880()
{
    value = 0;
}
}   // namespace f4m_141a70880

// @f4 0x141a70890
namespace f4m_141a70890 {
// FUN_141a70890: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a70890 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_141a70890();
};

void Object_141a70890::FUN_141a70890()
{
    value = 0;
}
}   // namespace f4m_141a70890

// @f4 0x141a708a0
namespace f4m_141a708a0 {
// FUN_141a708a0: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a708a0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_141a708a0();
};

void Object_141a708a0::FUN_141a708a0()
{
    value = 0;
}
}   // namespace f4m_141a708a0

// @f4 0x141a708b0
namespace f4m_141a708b0 {
// FUN_141a708b0: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a708b0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_141a708b0();
};

void Object_141a708b0::FUN_141a708b0()
{
    value = 0;
}
}   // namespace f4m_141a708b0

// @f4 0x141a708c0
namespace f4m_141a708c0 {
// FUN_141a708c0: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a708c0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_141a708c0();
};

void Object_141a708c0::FUN_141a708c0()
{
    value = 0;
}
}   // namespace f4m_141a708c0

// @f4 0x141a708d0
namespace f4m_141a708d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141a708d0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a708d0

// @f4 0x141a70930
namespace f4m_141a70930 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141a70930(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a70930

// @f4 0x141a70990
namespace f4m_141a70990 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141a70990 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141a70990 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141a70990 {
    Item141a70990* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141a70990();
};

// hkArray::clearAndDeallocate.
void HavokArray141a70990::FUN_141a70990()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141a70990*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a70990)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141a70990

// @f4 0x141a709f0
namespace f4m_141a709f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141a709f0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a709f0

// @f4 0x141a70a50
namespace f4m_141a70a50 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141a70a50(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a70a50

// @f4 0x141a70ab0
namespace f4m_141a70ab0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141a70ab0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a70ab0

// @f4 0x141a70b10
namespace f4m_141a70b10 {
struct ArrayAllocator;
extern ArrayAllocator DAT_14382a4d0;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

struct TransformRows
{
    Vector4 rows[3];
};

struct TransformArray
{
    TransformRows* entries;
    int32_t count;
    uint32_t capacityAndFlags;

    TransformRows* FUN_141a70b10();
};

void FUN_1414d7200(ArrayAllocator* allocator, TransformArray* array, int32_t elementSize);

TransformRows* TransformArray::FUN_141a70b10()
{
    if (count == static_cast<int32_t>(capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, this, sizeof(TransformRows));

    TransformRows* entry = &entries[count];
    ++count;
    return entry;
}
}   // namespace f4m_141a70b10

// @f4 0x141a70b60
namespace f4m_141a70b60 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7200(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* FUN_141a70b60(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(DAT_14382a4d0, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_141a70b60

// @f4 0x141a70cf0
namespace f4m_141a70cf0 {
// hkSignal1<hknpWorld*>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld*)>::matchMethod
// src: PDB 1.10.155
// src: reasoned (hkSlot / Slot member layout: hkSignalSlots.h)

struct hkSlot
{
    virtual ~hkSlot() {}
    virtual int matchMethod(const void* methodData, int methodLength) const = 0;

    hkSlot* m_next;   // +0x08
    void* m_object;   // +0x10
};

struct hkMemberSlot : hkSlot
{
    // A pointer to a member function of hknpCharacterProxy, stored as a plain code pointer.
    void* m_method;   // +0x18
};

int FUN_141a70cf0(const hkMemberSlot* self, const void* methodData, int methodLength)
{
    return methodLength == sizeof(void*) && *(const void**)methodData == self->m_method;
}
}   // namespace f4m_141a70cf0

// @f4 0x141a70d10
namespace f4m_141a70d10 {
// FUN_141a70d10: appends a 4x4 matrix to a growable array, growing it through the array
// allocator when it is full.

struct ArrayAllocator
{
    unsigned char pad00[0x8];
};

extern ArrayAllocator DAT_14382a4d0;

struct Matrix44
{
    __m128 rows[4];
};

struct MatrixArray
{
    void FUN_141a70d10(const Matrix44& a_value);

    Matrix44* data;
    int size;
    unsigned int capacity;
};

void FUN_1414d7200(ArrayAllocator* a_allocator, MatrixArray* a_array, unsigned int a_elementSize);

void MatrixArray::FUN_141a70d10(const Matrix44& a_value)
{
    if (size == static_cast<int>(capacity & 0x3fffffff)) {
        FUN_1414d7200(&DAT_14382a4d0, this, 0x40);
    }
    new (data + size) Matrix44(a_value);
    ++size;
}
}   // namespace f4m_141a70d10

// @f4 0x141a70d80
namespace f4m_141a70d80 {
// One 12-byte stored element.  src: reasoned name
struct Element
{
    uint32_t a;   // +0x00
    uint32_t b;   // +0x04
    uint32_t c;   // +0x08
};

// The array: data, element count and the packed capacity-and-flags word.
// src: reasoned name
struct Array
{
    Element* data;             // +0x00
    int32_t  count;            // +0x08
    int32_t  capacityAndFlags; // +0x0c
};

// Grows the array to hold one more element.  src: reasoned name
extern "C" void FUN_1414d7200(void* allocator, void* array, uint32_t elementSize);

// The array allocator singleton.  src: reasoned name
extern "C" char DAT_14382a4d0[];

// Appends one element to the array.  src: reasoned name
void FUN_141a70d80(Array* self, const Element* value)
{
    if (self->count == (self->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, self, 0xc);

    Element* element = &self->data[self->count];
    if (element != NULL)
    {
        element->a = value->a;
        element->b = value->b;
        element->c = value->c;
    }
    ++self->count;
}
}   // namespace f4m_141a70d80

// @f4 0x141a70e40
namespace f4m_141a70e40 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141a70e40(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a70e40

// @f4 0x141a70f10
namespace f4m_141a70f10 {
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

// class key unknown (no RTTI)
struct hkSurfaceConstraintInfo {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
};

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

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkSurfaceConstraintInfo));
    }
    m_size = n;
}
}   // namespace f4m_141a70f10

// @f4 0x141a70f70
namespace f4m_141a70f70 {
// src: PDB 1.10.155
struct hkArrayBase_hkSurfaceConstraintInteraction {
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

// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::setSize  // src: PDB 1.10.155
void FUN_141a70f70(hkArrayBase_hkSurfaceConstraintInteraction* thisPtr, int size)
{
    int capacity = thisPtr->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size;
        if (size < doubled)
            newCapacity = doubled;
        hkResult result;
        FUN_1414d7140(&result, DAT_14382a4d0, &thisPtr->m_data, newCapacity, 16);
        thisPtr->m_size = size;
    } else {
        thisPtr->m_size = size;
    }
}
}   // namespace f4m_141a70f70
