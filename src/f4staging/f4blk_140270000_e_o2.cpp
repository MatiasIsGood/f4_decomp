// src/f4staging/f4blk_140270000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x14027e230
namespace f4m_14027e230 {
void FUN_14169aa80(void* apThis);

void* FUN_14027e230(void* apThis)
{
	FUN_14169aa80(apThis);
	return apThis;
}
}   // namespace f4m_14027e230

// @f4 0x14027e290
namespace f4m_14027e290 {
extern float DAT_142c4b198;

class hknpTriangleShape;

class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius);
    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_storage); }
    char m_storage[0xf0];
};

class hknpShapeKeyPath
{
public:
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    uint32_t m_key;
    int32_t m_size;
};

template <class T, int N> class FixedArray_14027e290
{
public:
    FixedArray_14027e290() : m_size(0) {}
    T m_storage[N];
    int32_t m_size;
};
class hknpShapeCollector
{
public:
    hknpShapeCollector(hknpTriangleShape* triangleShapePrototype)
    {
        m_triangleShapePrototype = triangleShapePrototype;
    }
    char pad00[0x68];
    hknpTriangleShape* m_triangleShapePrototype;   // 0x68
    char pad70[8];
    hknpShapeKeyPath m_shapeKeyPath;               // 0x78
    FixedArray_14027e290<uint32_t, 64> m_x80;  // 0x80, size at 0x180
    char pad184[0xc50 - 0x184];
};

class hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector
{
public:
    hknpShapeCollectorWithInplaceTriangle();
    hknpInplaceTriangleShape m_inplaceTriangleShape;   // 0xc50
};

// src: PC_PDB_2019 0x14027e290
hknpShapeCollectorWithInplaceTriangle::hknpShapeCollectorWithInplaceTriangle()
    : hknpShapeCollector(m_inplaceTriangleShape.getTriangleShape()), m_inplaceTriangleShape(0.01f)
{
}
}   // namespace f4m_14027e290

// @f4 0x14027e2d0
namespace f4m_14027e2d0 {
struct NVFlex_Triangle;  // NVFlex::Triangle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14027e2d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_TriangleArray::FUN_14027e2d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14027e2d0

// @f4 0x14027e350
namespace f4m_14027e350 {
// FUN_14027f3f0 destroys one element's embedded subobject.
void FUN_14027f3f0(void* element, void* subobject);
void FUN_141b0f450(void* manager, BSSpinLock* lock);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* ptr10;
};

struct Owner
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    Element* elements;
};

void FUN_14027e350(Owner* owner)
{
    Element* element = owner->elements;
    if (element)
    {
        uint32_t count = owner->count;
        if (count)
        {
            do
            {
                --count;
                if (element->ptr10)
                {
                    FUN_14027f3f0(element, &element->unk0c);
                    element->ptr10 = nullptr;
                }
                element = reinterpret_cast<Element*>(reinterpret_cast<char*>(element) + 0x18);
            } while (count);
        }

        Element* base = owner->elements;
        if (DAT_1438cce00.owningThread != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, base, false);

        owner->count = 0;
        owner->unk08 = 0;
        owner->elements = nullptr;
        owner->unk0c = 0;
        return;
    }

    owner->count = 0;
    owner->unk08 = 0;
    owner->unk0c = 0;
}
}   // namespace f4m_14027e350

// @f4 0x14027e450
namespace f4m_14027e450 {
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

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// Frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
hkArray<uint8_t, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(uint8_t)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14027e450

// @f4 0x14027e4b0
namespace f4m_14027e4b0 {
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void FreeBuffer(void* buffer, int32_t bytes);
};

extern HavokAllocator DAT_14382a4d0;

struct HavokIndexArray
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void FUN_14027e4b0(HavokIndexArray* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
    {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        HavokAllocator* allocator = &DAT_14382a4d0;
        allocator->FreeBuffer(array->entries, capacity * sizeof(*array->entries));
    }
    array->entries = 0;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14027e4b0

// @f4 0x14027e510
namespace f4m_14027e510 {
// Empties an hkArray of 16-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

struct Element16
{
    uint64_t first;
    uint64_t second;
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_14027e510();

    Element16* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::FUN_14027e510()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element16));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_14027e510

// @f4 0x14027e570
namespace f4m_14027e570 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_14027e570(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14027e570

// @f4 0x14027e610
namespace f4m_14027e610 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142c4a7c0[];struct Object{void* vtable;void* field08;ArrayStorage first;ArrayStorage second;void FUN_14027e610();};void Object::FUN_14027e610(){second.release(16);first.release(16);vtable=DAT_142c4a7c0;}
}   // namespace f4m_14027e610

// @f4 0x14027e6c0
namespace f4m_14027e6c0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14027e6c0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14027e6c0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_14027e6c0(uint64_t a2);
};

void Cls14027e6c0::FUN_14027e6c0(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_14027e6c0* tgt = *(DispatchTarget_14027e6c0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14027e6c0

// @f4 0x14027e8c0
namespace f4m_14027e8c0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_14027e8c0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14027e8c0

// @f4 0x14027e910
namespace f4m_14027e910 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
class hkGeometry : public hkReferencedObject {
public:
    virtual ~hkGeometry();
    void* FUN_14027e910(unsigned flags);   // scalar deleting destructor
    hkArray<float> m_vertices;    // 10 (hkVector4f)
    hkArray<int> m_triangles;     // 20 (Triangle)
};

// unnamed: hkGeometry scalar deleting destructor
void* hkGeometry::FUN_14027e910(unsigned flags) {
    this->hkGeometry::~hkGeometry();
    if (flags & 1)
        hkGeometry::operator delete(this, sizeof(hkGeometry));
    return this;
}
}   // namespace f4m_14027e910

// @f4 0x14027e970
namespace f4m_14027e970 {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(int&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t IntArray::Add(int&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(int));
    new (&static_cast<int*>(data)[index]) int(static_cast<int&&>(item));
    return index;
}
}   // namespace f4m_14027e970

// @f4 0x14027e9d0
namespace f4m_14027e9d0 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t FUN_14027e9d0(UInt32Array* array, const uint32_t* value)
{
    return array->PushBack(*value);
}
}   // namespace f4m_14027e9d0

// @f4 0x14027ea30
namespace f4m_14027ea30 {
namespace NVFlex
{
// src: RTTI (the pinned-memory block of a BSTArray)
class PinnedArrayAllocator
{
public:
    void*    data;
    uint32_t capacity;
};
}

// src: modding community (BSTArray of 4-byte elements on pinned memory)
class BSTArray_14027ea30 : public NVFlex::PinnedArrayAllocator, public BSTArrayBase
{
public:
    uint32_t FUN_14027ea30();
};

// Adds one uninitialised element; returns its index (0xFFFFFFFF on failure).
uint32_t BSTArray_14027ea30::FUN_14027ea30()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> functor(this);
    return AddUninitialized(functor, currentCapacity, 4);
}
}   // namespace f4m_14027ea30

// @f4 0x14027ea70
namespace f4m_14027ea70 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ea70

// @f4 0x14027eab0
namespace f4m_14027eab0 {
// src: modding community (Buffout 4 PDB)
namespace NVFlex {
// A BSTArray block in pinned memory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (like the
// heap allocator: the data at +0, the capacity at +8)
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}

// NVFlex::Quaternion  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct NVFlexQuaternion {
    NVFlexQuaternion() : first(0), second(0) {}

    uint64_t first;  // src: reasoned (16 bytes, cleared)
    uint64_t second;
};

// BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>
struct NVFlexQuaternionArray : NVFlex::PinnedArrayAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t NVFlexQuaternionArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlexQuaternion));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlexQuaternion*>(data)[index]) NVFlexQuaternion;
    }
    return index;
}
}   // namespace f4m_14027eab0

// @f4 0x14027eb10
namespace f4m_14027eb10 {
extern "C" uint32_t FUN_141b10d80(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct Element_14027eb10 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Array_14027eb10 {
    Element_14027eb10* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" uint32_t FUN_14027eb10(Array_14027eb10* self, Element_14027eb10* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = FUN_141b10d80(&self->base, functor, self->capacity, 0xc);
    Element_14027eb10* dest = reinterpret_cast<Element_14027eb10*>(
        reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0xc);
    if (dest != nullptr) {
        dest->unk00 = item->unk00;
        dest->unk04 = item->unk04;
        dest->unk08 = item->unk08;
    }
    return index;
}
}   // namespace f4m_14027eb10

// @f4 0x14027eb80
namespace f4m_14027eb80 {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPoint3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiPoint3Array::Add(const NiPoint3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(item);
    }
    return index;
}
}   // namespace f4m_14027eb80

// @f4 0x14027ec00
namespace f4m_14027ec00 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10_14027ec00(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ec00

// @f4 0x14027ec40
namespace f4m_14027ec40 {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IntArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(int) */);
}
}   // namespace f4m_14027ec40

// @f4 0x14027ec80
namespace f4m_14027ec80 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace f4m_14027ec80

// @f4 0x14027ecc0
namespace f4m_14027ecc0 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10_14027ecc0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ecc0

// @f4 0x14027ed00
namespace f4m_14027ed00 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10_14027ed00(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ed00

// @f4 0x14027ed40
namespace f4m_14027ed40 {
struct NVFlex_Triangle;  // NVFlex::Triangle

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_TriangleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NVFlex::Triangle) */);
}
}   // namespace f4m_14027ed40

// @f4 0x14027ed80
namespace f4m_14027ed80 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10_14027ed80(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ed80

// @f4 0x14027edc0
namespace f4m_14027edc0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries_14027edc0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_14027edc0

// @f4 0x14027ee10
namespace f4m_14027ee10 {
struct NVFlex_Triangle;  // NVFlex::Triangle

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_TriangleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14027ee10

// @f4 0x14027ee70
namespace f4m_14027ee70 {
namespace NVFlex
{
    struct Triangle
    {
        int vertices[3];     // -1: not set

        Triangle()
        {
            vertices[0] = -1;
            vertices[1] = -1;
            vertices[2] = -1;
        }
    };
}

struct TriangleArrayData
{
    NVFlex::Triangle* items;     // 0x00
};

// Builds new triangles in place; called by the SetSize function of the triangle array when it grows.
void FUN_14027ee70(TriangleArrayData* triangles, unsigned int first, unsigned int count)
{
    NVFlex::Triangle* triangle = triangles->items + first;
    for (unsigned int i = 0; i < count; ++i, ++triangle)
        new (triangle) NVFlex::Triangle();
}
}   // namespace f4m_14027ee70

// @f4 0x14027eee0
namespace f4m_14027eee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14027eee0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14027eee0

// @f4 0x14027ef40
namespace f4m_14027ef40 {
void FUN_141b10740(uint32_t& hash, const void* data, uint32_t size, uint32_t seed) throw();   // BSCRC32::GenerateCRC

struct Entry_14027ef40;

struct ScatterTable_14027ef40
{
    bool FUN_14027d5e0(Entry_14027ef40* entries, uint32_t hash, const NiPoint3& key, uint32_t& value) const throw();   // GetAt

    char pad00[0x20];
    Entry_14027ef40* entries;           // 0x20
};

class HashMap_14027ef40
{
public:
    bool FUN_14027ef40(const NiPoint3& key, uint32_t& value) const;

    char pad00[8];
    ScatterTable_14027ef40 table;       // 0x08
};

bool HashMap_14027ef40::FUN_14027ef40(const NiPoint3& key, uint32_t& value) const
{
    const ScatterTable_14027ef40* scatter = &table;
    uint32_t hash;
    FUN_141b10740(hash, &key, sizeof(NiPoint3), 0);
    return scatter->FUN_14027d5e0(scatter->entries, hash, key, value);
}
}   // namespace f4m_14027ef40
