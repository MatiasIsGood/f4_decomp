// src/f4staging/f4blk_141730000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141739030
namespace f4m_141739030 {
// The same machine code as hkArrayBase<hkRefPtr<hknpAction>>::clear(void) (0x1414d6ba0); the declarations below are named after that copy's types.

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
class hknpAction : public hkReferencedObject {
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

    void FUN_141739030();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::FUN_141739030()
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
}
}   // namespace f4m_141739030

// @f4 0x1417390e0
namespace f4m_1417390e0 {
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
    void FUN_1417390e0();
};

void BufferStub::FUN_1417390e0()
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
}   // namespace f4m_1417390e0

// @f4 0x141739140
namespace f4m_141739140 {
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
    void FUN_141739140();
};

void BufferStub::FUN_141739140()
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
}   // namespace f4m_141739140

// @f4 0x1417391a0
namespace f4m_1417391a0 {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_1414d61b0_1417391a0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_1414d61b0_1417391a0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_1414d61b0_1417391a0 DAT_14382a4d0;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_1414d61b0_1417391a0 {
    RefCountedObject_1414d61b0_1417391a0** data;
    int32_t size;
    int32_t capacity;
};

void FUN_1417391a0(PointerArray_1414d61b0_1417391a0* array)
{
    RefCountedObject_1414d61b0_1417391a0** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_1414d61b0_1417391a0*& slot = items[i];
        RefCountedObject_1414d61b0_1417391a0* object = slot;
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
        Allocator_1414d61b0_1417391a0* allocator = &DAT_14382a4d0;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace f4m_1417391a0

// @f4 0x1417392a0
namespace f4m_1417392a0 {
// Reviewed against this target independently: all instructions and virtual slots agree with local matched task-0837. Distinct address-specific target symbol retained.
// Reference: FNV hkserverprocesshandler.cpp copyFromArray; target has 8-byte elements and returns this.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);};
struct Array {unsigned __int64* data;int count,capacity;Array& FUN_1417392a0(Allocator&,const Array&);};
Array& Array::FUN_1417392a0(Allocator& allocator,const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)allocator.Free(data,(capacity&0x3fffffff)*8);int bytes=other.count*8;data=(unsigned __int64*)allocator.AllocBytes(&bytes);capacity=bytes/8;}int n=other.count;count=n;unsigned __int64* d=data;const unsigned __int64* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace f4m_1417392a0

// @f4 0x141739360
namespace f4m_141739360 {
extern "C" void FUN_1414d7200(void* table, void* self, uint32_t stride);
extern "C" char DAT_14382a4d0[];

// One stored entry.
// src: reasoned name
struct Element {
    void* value;  // +0x00
};

// A counted array of entries.
// src: reasoned name
struct ElementArray {
    Element* data;    // +0x00
    int32_t count;    // +0x08
    int32_t capacity; // +0x0c
};

// Appends a cleared element and returns it.
// src: reasoned name
Element* AddElement(ElementArray* self)
{
    if (self->count == (self->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, self, 8);
    Element* element = &self->data[self->count];
    if (element != NULL)
        element->value = 0;
    Element* result = &self->data[self->count];
    self->count = self->count + 1;
    return result;
}
}   // namespace f4m_141739360

// @f4 0x1417393c0
namespace f4m_1417393c0 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417393c0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hknpShape;

typedef const hknpShape* ConstShapePtr;
typedef hknpShape* ShapePtr;

template hkResult hkPointerMap<ConstShapePtr, ShapePtr, hkContainerHeapAllocator>::get(ConstShapePtr key, ShapePtr* out) const;
}   // namespace f4m_1417393c0

// @f4 0x141739420
namespace f4m_141739420 {
struct hknpBodyId {
	uint32_t m_serialAndIndex;
	bool operator==(const hknpBodyId& o) const { return m_serialAndIndex == o.m_serialAndIndex; }
};

template <class T> struct hkArray {
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
	int indexOf(const T& t) const {
		for (int i = 0; i < m_size; ++i) {
			if (m_data[i] == t) return i;
		}
		return -1;
	}
};

class hknpRagdoll {
public:
	int getBoneIndexOfBody(hknpBodyId bodyId) const;
	uint64_t unk00[4];
	hkArray<hknpBodyId> m_bodyIds;
	uint64_t unk30[3];
	hkArray<int> m_boneToBodyMap;
};

// src: PC_PDB_2019 0x141739420
int hknpRagdoll::getBoneIndexOfBody(hknpBodyId bodyId) const
{
	const int bodyIndex = m_bodyIds.indexOf(bodyId);
	if (bodyIndex != -1) {
		for (int i = 0; i < m_boneToBodyMap.m_size; ++i) {
			if (m_boneToBodyMap.m_data[i] == bodyIndex) return i;
		}
	}
	return -1;
}
}   // namespace f4m_141739420

// @f4 0x141739570
namespace f4m_141739570 {
int FUN_1416dc770(void* object, long long key);

struct Object_141739570 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether FUN_1416dc770's value stays within the limit to *result and returns result. Name unknown.
bool* FUN_141739570(Object_141739570* object, bool* result, long long key)
{
    *result = FUN_1416dc770(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_141739570

// @f4 0x141739640
namespace f4m_141739640 {
// FUN_141739640: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141739640(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141739640(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141739640(const uint64_t& t);
}   // namespace f4m_141739640

// @f4 0x1417396a0
namespace f4m_1417396a0 {
// FUN_1417396a0: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_1417396a0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417396a0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417396a0(const uint64_t& t);
}   // namespace f4m_1417396a0

// @f4 0x141739700
namespace f4m_141739700 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141739700(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141739700

// @f4 0x141739760
namespace f4m_141739760 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141739760(hkArray64* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        FUN_1414d7140(res, DAT_14382a4d0, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141739760

// @f4 0x1417397b0
namespace f4m_1417397b0 {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void FUN_1417397b0(PackedRefObject* newObject);
};

// Points at newObject, first dropping one reference on the old object (deleting it on the last).
void PackedRefPointer::FUN_1417397b0(PackedRefObject* newObject)
{
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject != newObject && oldObject->ownerCount)
    {
        long* word = reinterpret_cast<long*>(&oldObject->refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            oldObject->DeleteThis();
    }
    object = newObject;
}
}   // namespace f4m_1417397b0

// @f4 0x141739820
namespace f4m_141739820 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void FUN_141739820(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141739820

// @f4 0x141739850
namespace f4m_141739850 {
struct Object_141739850
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_141739850(const Object_141739850* object)
{
    return object->value;
}
}   // namespace f4m_141739850

// @f4 0x141739860
namespace f4m_141739860 {
__int64 FUN_141739860(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141739860

// @f4 0x141739870
namespace f4m_141739870 {
struct DispatchObject141739870 { const void* dispatch; };
extern const char DAT_142dc2c48[];

DispatchObject141739870* FUN_141739870(DispatchObject141739870* self)
{
    self->dispatch = DAT_142dc2c48;
    return self;
}
}   // namespace f4m_141739870

// @f4 0x141739890
namespace f4m_141739890 {
struct C141739890 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2c48;

void FUN_141739890(C141739890* self)
{
    self->vptr = &DAT_142dc2c48;
}
}   // namespace f4m_141739890

// @f4 0x1417398a0
namespace f4m_1417398a0 {
void FUN_141739890(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1417398a0(void* apArg1, int apArg2)
{
    FUN_141739890(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1417398a0

// @f4 0x1417398d0
namespace f4m_1417398d0 {
struct DispatchObject1417398d0 { const void* dispatch; };
extern const char DAT_142dc2c68[];

DispatchObject1417398d0* FUN_1417398d0(DispatchObject1417398d0* self)
{
    self->dispatch = DAT_142dc2c68;
    return self;
}
}   // namespace f4m_1417398d0

// @f4 0x1417398f0
namespace f4m_1417398f0 {
struct C1417398f0 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2c68;

void FUN_1417398f0(C1417398f0* self)
{
    self->vptr = &DAT_142dc2c68;
}
}   // namespace f4m_1417398f0

// @f4 0x141739900
namespace f4m_141739900 {
void FUN_1417398f0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_141739900(void* apArg1, int apArg2)
{
    FUN_1417398f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141739900

// @f4 0x141739930
namespace f4m_141739930 {
class Listener_145b06918 {
public:
    virtual void Slot00();
    virtual void Slot01(void* a, void* b, bool flag);
    virtual bool Slot02(unsigned int a, unsigned int b);
};

extern Listener_145b06918* DAT_145b06918;

// src: reasoned; forwards to slot 1 of the global listener when there is one. Name unknown.
void FUN_141739930(void* a, void* b, bool flag)
{
    Listener_145b06918* listener = DAT_145b06918;
    if (listener) {
        listener->Slot01(a, b, flag);
    }
}
}   // namespace f4m_141739930

// @f4 0x141739960
namespace f4m_141739960 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual bool unknown010(uint32_t first, uint32_t second);
};

extern Interface* DAT_145b06918;

bool FUN_141739960(uint32_t first, uint32_t second)
{
    Interface* object = DAT_145b06918;
    return object == NULL || object->unknown010(first, second);
}
}   // namespace f4m_141739960

// @f4 0x1417399a0
namespace f4m_1417399a0 {
struct DispatchObject1417399a0 { const void* dispatch; };
extern const char DAT_142dc2c90[];

DispatchObject1417399a0* FUN_1417399a0(DispatchObject1417399a0* self)
{
    self->dispatch = DAT_142dc2c90;
    return self;
}
}   // namespace f4m_1417399a0

// @f4 0x1417399c0
namespace f4m_1417399c0 {
struct C1417399c0 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2c90;

void FUN_1417399c0(C1417399c0* self)
{
    self->vptr = &DAT_142dc2c90;
}
}   // namespace f4m_1417399c0

// @f4 0x1417399d0
namespace f4m_1417399d0 {
void FUN_1417399c0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1417399d0(void* apArg1, int apArg2)
{
    FUN_1417399c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1417399d0

// @f4 0x141739a00
namespace f4m_141739a00 {
void FUN_14174d030(void*, const char*, void*);

void FUN_141739a00(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14174d030(apArg3, "Reserved", apArg3);
}
}   // namespace f4m_141739a00

// @f4 0x141739a20
namespace f4m_141739a20 {
void FUN_14174d030(void*, const char*, void*);

void FUN_141739a20(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14174d030(apArg3, "Reserved", apArg3);
}
}   // namespace f4m_141739a20

// @f4 0x141739a40
namespace f4m_141739a40 {
void FUN_14174d030(void*, const char*, void*);

void FUN_141739a40(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14174d030(apArg3, "Reserved", apArg3);
}
}   // namespace f4m_141739a40

// @f4 0x141739a60
namespace f4m_141739a60 {
void FUN_14174d030(void*, const char*, void*);

void FUN_141739a60(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14174d030(apArg3, "Reserved", apArg3);
}
}   // namespace f4m_141739a60

// @f4 0x141739a80
namespace f4m_141739a80 {
extern void* DAT_14382f598[];

// src: reasoned layout: a type byte at +0x18
struct Typed_141739a80 {
    char unk00[0x18];
    unsigned char type;  // 18
};

// src: reasoned; the global table entry for the object's type byte. Name unknown.
void* FUN_141739a80(const Typed_141739a80* object)
{
    return DAT_14382f598[object->type];
}
}   // namespace f4m_141739a80

// @f4 0x141739aa0
namespace f4m_141739aa0 {
extern "C" void* FUN_141739a80(void* self);
extern "C" void* FUN_14174d030(void* self, const char* str);
extern "C" void* FUN_14174d150(void* self, uint32_t value);
extern "C" const char DAT_142c5aa80[];

struct Cls_141739aa0 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* FUN_141739aa0(Cls_141739aa0* self, void* a2, void* a3)
{
    uint32_t v0c = self->unk0c;
    uint32_t v08 = self->unk08;
    void* rbx = FUN_141739a80(self);
    void* r = FUN_14174d030(a3, "hknpManifoldStatusEvent ");
    r = FUN_14174d030(r, static_cast<const char*>(rbx));
    r = FUN_14174d030(r, " bodyIds=");
    r = FUN_14174d150(r, v08);
    r = FUN_14174d030(r, DAT_142c5aa80);
    return FUN_14174d150(r, v0c);
}
}   // namespace f4m_141739aa0

// @f4 0x141739d60
namespace f4m_141739d60 {
// src: PC_PDB_2019 0x141739d60  hknpManifoldProcessedEvent::printCommand (Havok 2014.1, hknpEvents.cpp)

class hknpWorld;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
};

struct hkcdManifold4
{
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    __declspec(align(16)) hkReal m_distances[4];
    hkVector4f m_positions[4];
};

class hknpManifoldProcessedEvent
{
public:
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hkUint8 m_header[0x8];
    hknpBodyId m_bodyIds[2];
    hkUint8 m_pad10[0x30 - 0x10];
    hkcdManifold4 m_manifold;
};

void hknpManifoldProcessedEvent::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "hknpManifoldProcessedEvent bodyIds=" << m_bodyIds[0].value() << "," << m_bodyIds[1].value() << " normal=" << m_manifold.m_normal;
    if (m_manifold.m_numPoints != -1)
    {
        for (int i = 0; i < m_manifold.m_numPoints; i++)
        {
            hkSimdFloat32 dist; dist.load<1>(&m_manifold.m_distances[i]);
            out << "\n\t\tpos=" << m_manifold.m_positions[i] << " dist=" << dist.getReal();
        }
    }
    else
    {
        out << "\n Reused Jacobian.";
    }
}
}   // namespace f4m_141739d60

// @f4 0x141739e80
namespace f4m_141739e80 {
extern char DAT_142c5aa80[];
extern char DAT_142dc2d30[];
extern char DAT_142dc2d48[];
extern char DAT_142dc2d58[];

struct TriggerEvent_141739e80
{
    uint8_t unk00[8];
    uint32_t enterId;
    uint32_t exitId;
    uint8_t unk10;
    uint8_t entered;
};

extern "C" void* FUN_14174d030(void* stream, const char* text);
extern "C" void* FUN_14174d150(void* stream, uint32_t value);

void FUN_141739e80(TriggerEvent_141739e80* event, void* unused, void* stream)
{
    uint32_t exitId = event->exitId;
    uint32_t enterId = event->enterId;
    void* result = FUN_14174d030(stream, DAT_142dc2d30);
    result = FUN_14174d150(result, enterId);
    result = FUN_14174d030(result, DAT_142c5aa80);
    result = FUN_14174d150(result, exitId);
    if (event->entered == 0)
        FUN_14174d030(stream, DAT_142dc2d48);
    else
        FUN_14174d030(stream, DAT_142dc2d58);
}
}   // namespace f4m_141739e80
