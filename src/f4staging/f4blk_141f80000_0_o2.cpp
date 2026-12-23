// src/f4staging/f4blk_141f80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141f80260
namespace f4m_141f80260 {
extern "C" void* DAT_142e858f8;
extern "C" void* DAT_142e86168;
extern "C" void FUN_1414b0120(void* self, const char* s);
extern "C" void* FUN_1414b01e0(void* self, const char* s);

struct hkStringPtr {
    const char* m_stringAndFlag;
    hkStringPtr(const char* s) { FUN_1414b0120(this, s); }
    hkStringPtr& operator=(const char* s) { FUN_1414b01e0(this, s); return *this; }
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hclOperator {
    virtual void Dummy() {}
    uint32_t m_memSizeAndFlags;
    uint32_t m_pad;
    hkStringPtr m_name;
    int m_type;

    hclOperator(int type) : m_memSizeAndFlags(0xffff0001), m_name(0), m_type(type) {
        ((void**)this)[0] = &DAT_142e858f8;
    }
};

struct hclBoneSpaceDeformer {
    hkArray<uint8_t> m_fourBlendEntries;
    hkArray<uint8_t> m_threeBlendEntries;
    hkArray<uint8_t> m_twoBlendEntries;
    hkArray<uint8_t> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint64_t m_pad;
};

class hclBoneSpaceSkinOperator : public hclOperator {
public:
    virtual void Dummy() {}
    hkArray<uint16_t> m_transformSubset;
    uint32_t m_outputBufferIndex;
    uint32_t m_transformSetIndex;
    hclBoneSpaceDeformer m_boneSpaceDeformer;

    hclBoneSpaceSkinOperator(int type);
};

hclBoneSpaceSkinOperator::hclBoneSpaceSkinOperator(int type)
    : hclOperator(type)
    , m_outputBufferIndex(0)
    , m_transformSetIndex(0)
{
    m_name = "Skin Operator";
}
}   // namespace f4m_141f80260

// @f4 0x141f80330
namespace f4m_141f80330 {
// src: RTTI (class names)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

void FUN_1414b01c0(void* p) throw();

struct hkStringPtr_FUN_1414b01c0
{
    ~hkStringPtr_FUN_1414b01c0() throw();
    void* data;
};

struct Member_FUN_141df6320
{
    ~Member_FUN_141df6320() throw();
    char pad[0x10];
};

struct ByteArray_141f80330
{
    ~ByteArray_141f80330() throw()
    {
        count = 0;
        const uint32_t capacity = capacityAndFlags;
        if ((int32_t)capacity >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(data, (capacity & 0x3fffffff) * 2);
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    void* data;                 // 0x20
    int count;                  // 0x28
    uint32_t capacityAndFlags;  // 0x2c
};

class hclOperator : public hkBaseObject
{
public:
    virtual ~hclOperator() throw() {}

    char pad08[8];
    hkStringPtr_FUN_1414b01c0 name;     // 0x10
    char pad18[8];
};

class hclBoneSpaceSkinOperator : public hclOperator
{
public:
    virtual ~hclBoneSpaceSkinOperator() throw();

    ByteArray_141f80330 array;          // 0x20
    char pad30[8];
    Member_FUN_141df6320 member;        // 0x38
};

// src: RTTI (class name)
hclBoneSpaceSkinOperator::~hclBoneSpaceSkinOperator() throw()
{
}
}   // namespace f4m_141f80330

// @f4 0x141f803c0
namespace f4m_141f803c0 {
// src: RTTI (hclBoneSpaceSkinOperator) and Havok Cloth's operator shape. Virtual slot 8: registers which transforms
// of the transform set (+0x34) the operator reads: each listed bone index when the subset (+0x20) is non-empty,
// otherwise everything the member at +0x38 describes. Real Havok names unknown.

struct hclTransformSetUsage141f803c0;
void FUN_141fb1620(hclTransformSetUsage141f803c0* usage, uint32_t transformSetIndex, uint32_t transformIndex,
                   uint32_t flags);

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f803c0
{
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Skinning141f803c0
{
    void FUN_141fb2710(hclTransformSetUsage141f803c0* usage, uint32_t transformSetIndex);
};

// src: RTTI (hclBoneSpaceSkinOperator)
class hclBoneSpaceSkinOperator
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void UpdateTransformUsage(hclTransformSetUsage141f803c0* usage);   // slot 8

    char unk08[0x20 - 0x08];
    hkArray141f803c0<uint16_t> m_transformSubset;   // 20
    uint32_t unk30;                                // 30
    uint32_t m_transformSetIndex;                  // 34
    Skinning141f803c0 m_skinning;                  // 38
};

void hclBoneSpaceSkinOperator::UpdateTransformUsage(hclTransformSetUsage141f803c0* usage)
{
    const int numTransforms = m_transformSubset.getSize();
    if (numTransforms > 0) {
        for (int i = 0; i < numTransforms; i++)
            FUN_141fb1620(usage, m_transformSetIndex, m_transformSubset[i], 0);
    } else {
        m_skinning.FUN_141fb2710(usage, m_transformSetIndex);
    }
}
}   // namespace f4m_141f803c0

// @f4 0x141f80440
namespace f4m_141f80440 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned int u18;
	unsigned int u1c;
	unsigned __int64 u20;
	Member28_Object k28;
};

extern char DAT_142cbbfc0[];
extern void* DAT_142e868c8[];
void FUN_1414b0120(void*, void*);
void FUN_142010160(void*);

Object* FUN_141f80440(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e868c8;
	FUN_1414b0120(&apThis->k10, DAT_142cbbfc0);
	apThis->u18 = 0;
	apThis->u1c = 0xffffffff;
	apThis->u20 = 0;
	FUN_142010160(&apThis->k28);
	return apThis;
}
}   // namespace f4m_141f80440

// @f4 0x141f804a0
namespace f4m_141f804a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    unsigned int m18;
    uint8_t pad1c[0x14];
    unsigned int m30;
    uint8_t pad34[0xc];
    unsigned int m40;
    uint8_t pad44[0x14];
    unsigned int m58;
    uint8_t pad5c[0x14];
    unsigned int m70;
};

struct Object2
{
    uint8_t m0;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned int m20;
    unsigned int m24;
};

Object2* FUN_141f804a0(Object3* apArg1, Object2* __restrict apArg2, Object* apArg3)
{
    unsigned int value = apArg3->m18;
    unsigned int value2 = apArg3->m70;
    unsigned int value3 = apArg3->m58;
    unsigned int value4 = apArg3->m40;
    unsigned int value5 = value3 > value2 ? value3 : value2;
    if (value4 > value5)
    {
        value5 = value4;
    }
    if (value > value5)
    {
        value5 = value;
    }
    unsigned int zero = 0;
    apArg2->m0 = 1;
    if (value != 0)
    {
        if (value != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value4 != 0)
    {
        if (value4 != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value3 != 0)
    {
        if (value3 != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value2 != 0)
    {
        if (value2 != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value5 != apArg1->m20)
    {
        apArg2->m0 = (uint8_t)zero;
    }
    unsigned int value6 = apArg1->m24;
    if (value6 != 0)
    {
        if (apArg3->m30 != value6)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    return apArg2;
}
}   // namespace f4m_141f804a0

// @f4 0x141f80710
namespace f4m_141f80710 {
// Returns the part of the object for the slot: +0x38, +0x50 or +0x68 for slots 1 to 3, +0x10 for any other slot.
char* FUN_141f80710(char* object, int slot)
{
    switch (slot) {
    case 0:
        return object + 0x10;
    case 1:
        return object + 0x38;
    case 2:
        return object + 0x50;
    case 3:
        return object + 0x68;
    }
    return object + 0x10;
}
}   // namespace f4m_141f80710

// @f4 0x141f80740
namespace f4m_141f80740 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned char uc;
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned char uc;
};



unsigned char FUN_141f80740(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = (unsigned __int64)apArg1->uc + apArg1->u0;
	if (apThis->u0 >= (v0))
	{
	return 0;
	}
	return apArg1->u0 < ((unsigned __int64)apThis->uc + apThis->u0);
}
}   // namespace f4m_141f80740

// @f4 0x141f80770
namespace f4m_141f80770 {
// Returns the larger of two unsigned values.
unsigned int FUN_141f80770(unsigned int a, unsigned int b)
{
    if (a > b) {
        b = a;
    }
    return b;
}
}   // namespace f4m_141f80770

// @f4 0x141f80780
namespace f4m_141f80780 {
unsigned char FUN_141f80780(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141f80780

// @f4 0x141f80790
namespace f4m_141f80790 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x4];
	unsigned char u4;
};

struct Arg1
{
	unsigned char u0;
};



Arg1* FUN_141f80790(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u4;
	return apArg1;
}
}   // namespace f4m_141f80790

// @f4 0x141f807a0
namespace f4m_141f807a0 {
struct Bool_141f807a0 {
    char value;
    Bool_141f807a0(bool b) : value(b) {}
};

struct Flags_141f807a0 {
    char entries[1];
    Bool_141f807a0 FUN_141f807a0(int index) const;
};

// Answers (as a one-byte boolean returned by value) whether flag byte `index` is set.
Bool_141f807a0 Flags_141f807a0::FUN_141f807a0(int index) const
{
    return Bool_141f807a0(entries[index] != 0);
}
}   // namespace f4m_141f807a0

// @f4 0x141f807b0
namespace f4m_141f807b0 {
extern "C" {
    extern __m128 DAT_142db9ea0; 
    extern __m128 DAT_142db9eb0; 
}



















__m128 FUN_141f807b0(__m128 input)
{
    __m128 three = DAT_142db9ea0;
    __m128 half = DAT_142db9eb0;

    __m128 rsqrt_val = _mm_rsqrt_ps(input);
    
    
    __m128 inv_input = _mm_mul_ps(input, rsqrt_val);
    inv_input = _mm_mul_ps(inv_input, rsqrt_val);

    
    __m128 diff = _mm_sub_ps(three, inv_input);

    
    __m128 scale = _mm_mul_ps(half, rsqrt_val);
    __m128 result = _mm_mul_ps(diff, scale);

    return result;
}
}   // namespace f4m_141f807b0

// @f4 0x141f807e0
namespace f4m_141f807e0 {
// The class vtable.  src: symbol (??_7hclCapsuleShape@@6B@)
extern "C" char DAT_142e86b38[];

// Initializes the capsule geometry.  src: traced callee
extern "C" void FUN_141f80820(void* self, void* pCenter, void* pDirection,
                              float fRadius);

// The capsule shape object.  src: RTTI (hclCapsuleShape)
struct hclCapsuleShape {
    void* m_pVTable;            // +0x00
    uint32_t m_uField8;         // +0x08
    uint8_t m_pad0c[4];         // +0x0c
    uint32_t m_uField10;        // +0x10
};

// Builds the capsule shape and returns it.  src: RTTI (hclCapsuleShape)
//
// Binding a reference to the vtable field pins the store order: the vtable
// store then stays after the two field stores, and rbx is saved just before
// the call.
hclCapsuleShape* FUN_141f807e0(hclCapsuleShape* self, void* pCenter,
                               void* pDirection, float fRadius)
{
    void*& pVTable = self->m_pVTable;

    self->m_uField8 = 0xffff0001;
    self->m_uField10 = 2;

    pVTable = DAT_142e86b38;

    FUN_141f80820(self, pCenter, pDirection, fRadius);

    return self;
}
}   // namespace f4m_141f807e0

// @f4 0x141f80820
namespace f4m_141f80820 {
// src: PDB 1.10.155 (function name, parameter names)
// src: PDB 1.10.155 (class, member and enum names and layouts of the stand-in types below); the cloth library is not
// in the Havok 2014.1.0 SDK we hold; the vector code is the SDK's hkVector4f (the shared prelude)

// src: PDB 1.10.155 (enum hclShapeType and its values)
enum hclShapeType
{
    HCL_SHAPE_TYPE_SPHERE = 0,
    HCL_SHAPE_TYPE_PLANE = 1,
    HCL_SHAPE_TYPE_CAPSULE = 2,
    HCL_SHAPE_TYPE_TAPERED_CAPSULE = 3,
    HCL_SHAPE_TYPE_CYLINDER = 4,
    HCL_SHAPE_TYPE_CONVEX_HEIGHTFIELD = 5,
    HCL_SHAPE_TYPE_CONNECTED_MESH = 6,
    HCL_SHAPE_TYPE_PLANAR_HEIGHTFIELD = 7,
    HCL_SHAPE_TYPE_DEFORMING_MESH = 8,
    HCL_SHAPE_TYPE_CONVEX_GEOMETRY = 9,
    HCL_SHAPE_TYPE_POINT_CONTACT_PLANES = 10,
    HCL_SHAPE_TYPE_CONVEX_PLANES = 11
};

// src: PDB 1.10.155 (class, base, member m_type)
class hclShape : public hkReferencedObject
{
public:
    hkEnum<hclShapeType, int> m_type;
};

// src: PDB 1.10.155 (class, base, members m_start, m_end, m_dir, m_radius, m_capLenSqrdInv, init)
class hclCapsuleShape : public hclShape
{
protected:
    void init(const hkVector4f& start, const hkVector4f& end, float radius);

public:
    hkVector4f m_start;
    hkVector4f m_end;
    hkVector4f m_dir;
    float m_radius;
    float m_capLenSqrdInv;
};

// a capsule from its two end points and radius: the unit axis and the inverse of the squared axis length are kept
void hclCapsuleShape::init(const hkVector4f& start, const hkVector4f& end, float radius)
{
    m_type = HCL_SHAPE_TYPE_CAPSULE;
    m_start = start;
    m_end = end;
    m_radius = radius;

    m_dir.setSub(m_end, m_start);
    const float capLength = m_dir.normalizeWithLength<3>().getReal();
    m_capLenSqrdInv = 1.0f / (capLength * capLength);
}
}   // namespace f4m_141f80820

// @f4 0x141f808b0
namespace f4m_141f808b0 {
// A small owned handle table used by hclClothContainer: a data pointer, a live
// count, and an index sentinel that marks the empty table.  src: reasoned name
// from the layout (two identical tables at 0x10 and 0x20).
struct hclClothHandleTable {
    void* data;
    uint32_t count;
    uint32_t invalidIndex;

    hclClothHandleTable()
        : data(nullptr), count(0), invalidIndex(0x80000000u)
    {
    }
};

// hclClothContainer: constructor. src: RTTI (vtable ??_7hclClothContainer@@6B@).
class hclClothContainer {
public:
    hclClothContainer();
    virtual void getCloth();

    uint32_t version;                 // 0x08
    hclClothHandleTable clothStates;  // 0x10
    hclClothHandleTable clothData;    // 0x20
};

hclClothContainer::hclClothContainer()
    : version(0xffff0001u)
{
}
}   // namespace f4m_141f808b0

// @f4 0x141f808f0
namespace f4m_141f808f0 {
struct DispatchObject141f808f0 { const void* dispatch; };
extern const char DAT_142ea7ea8[];

DispatchObject141f808f0* FUN_141f808f0(DispatchObject141f808f0* self)
{
    self->dispatch = DAT_142ea7ea8;
    return self;
}
}   // namespace f4m_141f808f0

// @f4 0x141f80900
namespace f4m_141f80900 {
// FUN_141f80900: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_141f80900(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_141f80900<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141f80900

// @f4 0x141f80980
namespace f4m_141f80980 {
struct hclCollidable;

struct hclCollidableVTable
{
    void* reserved[3];
    void (__fastcall* deleteThisReferencedObject)(hclCollidable* self);
};

struct RefCountBits
{
    uint16_t m_refCount;
    uint16_t m_memSize;
};

union hkRefCount
{
    volatile long m_memSizeAndRefCount;
    RefCountBits m_bits;
};

struct hclCollidable
{
    hclCollidableVTable* vtable;
    hkRefCount m_count;
};

struct hclCollidableRef
{
    hclCollidable* m_pntr;
};

// hkArrayUtil::destruct<hkRefPtr<hclCollidable> >  // src: PDB 1.10.155
void FUN_141f80980(hclCollidableRef* t, int n)
{
    int last = n - 1;
    __int64 index = last;
    if (last >= 0)
    {
        hclCollidableRef* entry = &t[index];
        do
        {
            hclCollidable* object = entry->m_pntr;
            if (object != nullptr && object->m_count.m_bits.m_memSize != 0)
            {
                long previous;
                long updated;
                do
                {
                    previous = object->m_count.m_memSizeAndRefCount;
                    updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                } while (_InterlockedCompareExchange(&object->m_count.m_memSizeAndRefCount, updated, previous) != previous);
                if ((uint16_t)updated == 0)
                    object->vtable->deleteThisReferencedObject(object);
            }
            entry->m_pntr = nullptr;
            --entry;
            --index;
        } while (index >= 0);
    }
}
}   // namespace f4m_141f80980

// @f4 0x141f80ac0
namespace f4m_141f80ac0 {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_1414d61b0_141f80ac0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_1414d61b0_141f80ac0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_1414d61b0_141f80ac0 DAT_14382a4d0;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_1414d61b0_141f80ac0 {
    RefCountedObject_1414d61b0_141f80ac0** data;
    int32_t size;
    int32_t capacity;
};

void FUN_141f80ac0(PointerArray_1414d61b0_141f80ac0* array)
{
    RefCountedObject_1414d61b0_141f80ac0** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_1414d61b0_141f80ac0*& slot = items[i];
        RefCountedObject_1414d61b0_141f80ac0* object = slot;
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
        Allocator_1414d61b0_141f80ac0* allocator = &DAT_14382a4d0;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace f4m_141f80ac0

// @f4 0x141f80b90
namespace f4m_141f80b90 {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_1414d61b0_141f80b90 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_1414d61b0_141f80b90 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_1414d61b0_141f80b90 DAT_14382a4d0;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_1414d61b0_141f80b90 {
    RefCountedObject_1414d61b0_141f80b90** data;
    int32_t size;
    int32_t capacity;
};

void FUN_141f80b90(PointerArray_1414d61b0_141f80b90* array)
{
    RefCountedObject_1414d61b0_141f80b90** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_1414d61b0_141f80b90*& slot = items[i];
        RefCountedObject_1414d61b0_141f80b90* object = slot;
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
        Allocator_1414d61b0_141f80b90* allocator = &DAT_14382a4d0;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace f4m_141f80b90

// @f4 0x141f80c80
namespace f4m_141f80c80 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_141f80c80(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141f80c80

// @f4 0x141f80e60
namespace f4m_141f80e60 {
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
void FUN_141f80e60(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f80e60

// @f4 0x141f80eb0
namespace f4m_141f80eb0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141f80eb0 {
    hkRefPtr_141f80eb0& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141f80eb0& hkRefPtr_141f80eb0::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_141f80eb0

// @f4 0x141f80f20
namespace f4m_141f80f20 {
void FUN_141f80ce0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclClothContainer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclClothContainer(void* object, uint32_t flags) {
    FUN_141f80ce0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 48 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f80f20

// @f4 0x141f80f80
namespace f4m_141f80f80 {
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
class hclClothData : public hkReferencedObject {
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
void hkArrayBase<hkRefPtr<hclClothData>>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    hkRefPtr<hclClothData>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hclClothData>();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkRefPtr<hclClothData>)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f80f80
