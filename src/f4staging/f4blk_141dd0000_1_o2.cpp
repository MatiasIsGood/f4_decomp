// src/f4staging/f4blk_141dd0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141dd10c0
namespace f4m_141dd10c0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dd10c0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd10c0

// @f4 0x141dd1120
namespace f4m_141dd1120 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dd1120(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd1120

// @f4 0x141dd1180
namespace f4m_141dd1180 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dd1180(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd1180

// @f4 0x141dd11e0
namespace f4m_141dd11e0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dd11e0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd11e0

// @f4 0x141dd1310
namespace f4m_141dd1310 {
void FUN_141dcee20(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclWorld(void* object, uint32_t flags) {
    FUN_141dcee20(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dd1310

// @f4 0x141dd1370
namespace f4m_141dd1370 {
void FUN_141dd0b20(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_141dd1370(void* apArg1, int apArg2)
{
    FUN_141dd0b20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141dd1370

// @f4 0x141dd13a0
namespace f4m_141dd13a0 {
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
    void FUN_141dd13a0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141dd13a0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dd13a0

// @f4 0x141dd1400
namespace f4m_141dd1400 {
class Allocator
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void *memory, int size);
};

struct ArrayStorage
{
    void *data;
    int size;
    int capacity;
};

void FUN_141dd1400(ArrayStorage *array, Allocator *allocator)
{
    int capacity = array->capacity;
    array->size = 0;
    if (capacity >= 0) {
        allocator->Free(array->data, (capacity & 0x3fffffff) * 8);
    }
    array->data = 0;
    array->capacity = (int)0x80000000;
}
}   // namespace f4m_141dd1400

// @f4 0x141dd1460
namespace f4m_141dd1460 {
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
    void FUN_141dd1460(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141dd1460(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dd1460

// @f4 0x141dd14c0
namespace f4m_141dd14c0 {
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
    void FUN_141dd14c0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141dd14c0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dd14c0

// @f4 0x141dd1520
namespace f4m_141dd1520 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141dd1520(Allocator& allocator, const Element& value);
};
void Array::FUN_141dd1520(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141dd1520

// @f4 0x141dd1570
namespace f4m_141dd1570 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141dd1570(Allocator& allocator, const Element& value);
};
void Array::FUN_141dd1570(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141dd1570

// @f4 0x141dd15c0
namespace f4m_141dd15c0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141dd15c0(Allocator& allocator, const Element& value);
};
void Array::FUN_141dd15c0(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141dd15c0

// @f4 0x141dd1610
namespace f4m_141dd1610 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141dd1610(Allocator& allocator, const Element& value);
};
void Array::FUN_141dd1610(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141dd1610

// @f4 0x141dd1660
namespace f4m_141dd1660 {
// Havok's memory allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void FUN_1414d7200(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// A 64-byte item of four SIMD vectors (a 4x4 matrix or transform).
struct Matrix4_141dd1660 {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

// Havok's dynamic array base with the allocator passed in.
struct Matrix4Array_141dd1660 {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141dd1660(hkMemoryAllocator& a_allocator, const Matrix4_141dd1660& a_item);

    Matrix4_141dd1660* m_data;  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// Appends a copy of a_item, growing the storage through the allocator first when the array is full.
void Matrix4Array_141dd1660::FUN_141dd1660(hkMemoryAllocator& a_allocator, const Matrix4_141dd1660& a_item)
{
    if (m_size == getCapacity())
        FUN_1414d7200(&a_allocator, this, sizeof(Matrix4_141dd1660));
    new (m_data + m_size) Matrix4_141dd1660(a_item);
    m_size++;
}
}   // namespace f4m_141dd1660

// @f4 0x141dd16d0
namespace f4m_141dd16d0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141dd16d0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141dd16d0

// @f4 0x141dd1720
namespace f4m_141dd1720 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141dd1720(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141dd1720

// @f4 0x141dd17f0
namespace f4m_141dd17f0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dd17f0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd17f0

// @f4 0x141dd1850
namespace f4m_141dd1850 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dd1850(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd1850

// @f4 0x141dd18b0
namespace f4m_141dd18b0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dd18b0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd18b0

// @f4 0x141dd1910
namespace f4m_141dd1910 {
struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* memory, uint32_t size);
};

extern Allocator DAT_14382a4d0;

inline void ReleaseMemory(void* memory, uint32_t size)
{
    Allocator* allocator = &DAT_14382a4d0;
    allocator->Free(memory, size);
}

struct PointerArray
{
    void** entries;
    uint32_t count;
    int32_t capacityAndFlags;

    void FUN_141dd1910();
};

void PointerArray::FUN_141dd1910()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        ReleaseMemory(entries, (capacity & 0x3fffffff) * sizeof(*entries));
        entries = 0;
        capacityAndFlags = INT32_MIN;
        return;
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd1910

// @f4 0x141dd1970
namespace f4m_141dd1970 {
class hclWorldListener;

// src: RTTI (slot 1 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd1970(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1970

// @f4 0x141dd1980
namespace f4m_141dd1980 {
class hclWorldListener;

// src: RTTI (slot 2 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd1980(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1980

// @f4 0x141dd1990
namespace f4m_141dd1990 {
class hclWorldListener;

// src: RTTI (slot 3 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd1990(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1990

// @f4 0x141dd19a0
namespace f4m_141dd19a0 {
class hclWorldListener;

// src: RTTI (slot 4 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd19a0(hclWorldListener* object)
{
}
}   // namespace f4m_141dd19a0

// @f4 0x141dd19b0
namespace f4m_141dd19b0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_141dd19b0(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141dd19b0

// @f4 0x141dd19c0
namespace f4m_141dd19c0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_141dd19c0(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141dd19c0

// @f4 0x141dd19d0
namespace f4m_141dd19d0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_141dd19d0(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141dd19d0

// @f4 0x141dd19e0
namespace f4m_141dd19e0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_141dd19e0(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141dd19e0

// @f4 0x141dd19f0
namespace f4m_141dd19f0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt10ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[2]) & 0xfffffffffffffffe;
}
}   // namespace f4m_141dd19f0

// @f4 0x141dd1a00
namespace f4m_141dd1a00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141dd1a00(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a00

// @f4 0x141dd1a10
namespace f4m_141dd1a10 {
struct Object_141dd1a10
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_141dd1a10(const Object_141dd1a10* object)
{
    return object->value;
}
}   // namespace f4m_141dd1a10

// @f4 0x141dd1a20
namespace f4m_141dd1a20 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141dd1a20(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a20

// @f4 0x141dd1a30
namespace f4m_141dd1a30 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141dd1a30(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a30

// @f4 0x141dd1a40
namespace f4m_141dd1a40 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141dd1a40(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a40

// @f4 0x141dd1a50
namespace f4m_141dd1a50 {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int FUN_141dd1a50(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::FUN_141dd1a50(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace f4m_141dd1a50

// @f4 0x141dd1a90
namespace f4m_141dd1a90 {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int FUN_141dd1a90(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::FUN_141dd1a90(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace f4m_141dd1a90

// @f4 0x141dd1ad0
namespace f4m_141dd1ad0 {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int FUN_141dd1ad0(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::FUN_141dd1ad0(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace f4m_141dd1ad0

// @f4 0x141dd1b10
namespace f4m_141dd1b10 {
// src: unknown (stand-in type; address 0x141dd1b10)

// A two-field record: a 64-bit value followed by a 32-bit value.
struct UnkClass_141dd1b10 {
    uint64_t unk00;
    uint32_t unk08;

    void FUN_141dd1b10(uint64_t value, uint32_t flags);
};

static_assert(offsetof(UnkClass_141dd1b10, unk08) == 0x8, "");

// Sets the record's two fields.
void UnkClass_141dd1b10::FUN_141dd1b10(uint64_t value, uint32_t flags) {
    unk00 = value;
    unk08 = flags;
}
}   // namespace f4m_141dd1b10

// @f4 0x141dd1b20
namespace f4m_141dd1b20 {
class hclWorldListener;

// src: RTTI (slot 6 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd1b20(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1b20

// @f4 0x141dd1b30
namespace f4m_141dd1b30 {
class hclWorldListener;

// src: RTTI (slot 5 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd1b30(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1b30

// @f4 0x141dd1b40
namespace f4m_141dd1b40 {
// FUN_141dd1b40: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141dd1b40(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141dd1b40(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141dd1b40(const uint64_t& t);
}   // namespace f4m_141dd1b40

// @f4 0x141dd1ba0
namespace f4m_141dd1ba0 {
// FUN_141dd1ba0: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141dd1ba0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141dd1ba0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141dd1ba0(const uint64_t& t);
}   // namespace f4m_141dd1ba0

// @f4 0x141dd1c00
namespace f4m_141dd1c00 {
// FUN_141dd1c00: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141dd1c00(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141dd1c00(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141dd1c00(const uint64_t& t);
}   // namespace f4m_141dd1c00

// @f4 0x141dd1c60
namespace f4m_141dd1c60 {
// FUN_141dd1c60: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141dd1c60(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141dd1c60(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141dd1c60(const uint64_t& t);
}   // namespace f4m_141dd1c60

// @f4 0x141dd1cc0
namespace f4m_141dd1cc0 {
// hkArray<hclFullClothJob, hkContainerHeapAllocator>::pushBack
// src: PDB 1.10.155

extern unsigned char DAT_14382a4d0[]; // hkContainerHeapAllocator::s_alloc
void FUN_1414d7200(const void* allocator, const void** data, int elementSize); // hkArrayUtil::_reserveMore

struct __declspec(align(16)) hclFullClothJob
{
    unsigned __int64 m_hkJob;
    unsigned __int64 m_executionData[7];
};

struct hkArrayJob
{
    hclFullClothJob* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_141dd1cc0(hkArrayJob* self, const hclFullClothJob* job)
{
    if (self->m_size == (self->m_capacityAndFlags & 0x3FFFFFFF))
        FUN_1414d7200(DAT_14382a4d0, (const void**)&self->m_data, sizeof(hclFullClothJob));
    hclFullClothJob* slot = &self->m_data[self->m_size];
    if (slot != nullptr)
        *slot = *job;
    ++self->m_size;
}
}   // namespace f4m_141dd1cc0

// @f4 0x141dd1e00
namespace f4m_141dd1e00 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141dd1e00(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141dd1e00

// @f4 0x141dd1f70
namespace f4m_141dd1f70 {
class bhkCharProxyController;
class bhkCharProxyManager;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 pointer, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* endOfChain;
    unsigned char tableState[8];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    int SetAtIfNotPresent(Entry* entries, unsigned int hash, const Key& key, const Value& value,
                          PreviousValueFunctor& previousValue);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    friend class bhkCharProxyManager;

    void Rehash();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int slot = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (slot != static_cast<unsigned int>(-1)) {
            new (static_cast<T*>(this->data) + slot) T(value);
        }
    }
};


class bhkCharProxyManager {
public:
    bool RegisterCharProxyController(bhkCharProxyController* controller);

private:
    typedef bhkCharProxyController* Controller;
    typedef BSTScatterTableEntry<Controller, unsigned int, BSTScatterTableDefaultKVStorage> ControllerEntry;
    typedef BSTScatterTableTraits<Controller, unsigned int, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<Controller>,
                                 BSTScatterTableHeapAllocator<ControllerEntry>, 8> ControllerIndexTraits;

    unsigned char managerState[0x10];
    BSTArray<Controller> controllers;
    unsigned char indexState[8];
    BSTScatterTableBase<ControllerIndexTraits> controllerIndices;
};

// src: PC_PDB_2019 0x141dd4190
bool bhkCharProxyManager::RegisterCharProxyController(bhkCharProxyController* controller)
{
    const Controller registeredController = controller;
    const unsigned int index = controllers.GetSize();
    BSTScatterTableBase<ControllerIndexTraits>& indices = controllerIndices;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(controller), 0);
    const unsigned int controllerHash = hash;
    BSTScatterTableKernel<ControllerIndexTraits>::NoOpPreviousValueFunctor previousValue;
    int result = indices.SetAtIfNotPresent(indices.entries, controllerHash, controller, index, previousValue);
    while (result == 0) {
        indices.Rehash();
        result = indices.SetAtIfNotPresent(indices.entries, controllerHash, controller, index, previousValue);
    }
    const bool inserted = result == 1;
    if (inserted) {
        controllers.PushBack(registeredController);
    }
    return inserted;
}
}   // namespace f4m_141dd1f70
