// src/f4staging/f4blk_1422b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422bc160
namespace f4m_1422bc160 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call_1422bc160(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::ValuePtrCollector::Call_1422bc160(unsigned long, const long& v) {
    Pairs->PushBack(&v);
}
}   // namespace f4m_1422bc160

// @f4 0x1422bc1e0
namespace f4m_1422bc1e0 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call_1422bc1e0(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<unsigned long>::ValuePtrCollector::Call_1422bc1e0(unsigned long, const unsigned long& v) {
    Pairs->PushBack(&v);
}
}   // namespace f4m_1422bc1e0

// @f4 0x1422bc260
namespace f4m_1422bc260 {
// src: PC_PDB_2019 0x1422bc260
// void Scaleform::GFx::AS3::VectorBase<double>::ValuePtrCollector::operator()(unsigned long, const double& v) (AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {
namespace AS3 {

template <class T>
class VectorBase
{
public:
    // Visitor over the elements of a vector.
    struct ArrayFunc
    {
        virtual ~ArrayFunc() {}
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };

    // Collects the address of every element.
    struct ValuePtrCollector : public ArrayFunc
    {
        virtual void operator()(unsigned long, const T& v);

        ArrayDH<const T*>& Ptrs;   // 08
    };
};

template <>
void VectorBase<double>::ValuePtrCollector::operator()(unsigned long, const double& v)
{
    Ptrs.PushBack(&v);
}

}
}
}
}   // namespace f4m_1422bc260

// @f4 0x1422bc2e0
namespace f4m_1422bc2e0 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T> class Ptr { public: T* pObject; };
namespace GFx { struct ASStringNode; }
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call_1422bc2e0(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::ValuePtrCollector::Call_1422bc2e0(unsigned long, const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v) {
    Pairs->PushBack(&v);
}
}   // namespace f4m_1422bc2e0

// @f4 0x1422bc360
namespace f4m_1422bc360 {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx { namespace AS3 { class Value { public: uint8_t unk00[0x20]; }; } }
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call_1422bc360(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ValuePtrCollector::Call_1422bc360(unsigned long, const Scaleform::GFx::AS3::Value& v) {
    Pairs->PushBack(&v);
}
}   // namespace f4m_1422bc360

// @f4 0x1422bc3e0
namespace f4m_1422bc3e0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad[0x18];
    uint32_t RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
};

} // namespace GFx

template <typename T1, typename T2>
struct Pair {
    T1 First;
    T2 Second;
};

} // namespace Scaleform

void FreeDefaultAlignedAllocation(void* ptr);

void* FUN_1422bc3e0(Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>* self, unsigned int flags) {
    Scaleform::GFx::ASStringNode* node = self->First.pNode;
    if (--node->RefCount == 0) {
        node->ReleaseNode();
    }
    if ((flags & 1) != 0) {
        FreeDefaultAlignedAllocation(self);
    }
    return self;
}
}   // namespace f4m_1422bc3e0

// @f4 0x1422bc420
namespace f4m_1422bc420 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_142ee55f8[];
void FUN_140003110(void*);

void* FUN_1422bc420(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc420

// @f4 0x1422bc470
namespace f4m_1422bc470 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_142ee55f8[];
void FUN_140003110(void*);

void* FUN_1422bc470(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc470

// @f4 0x1422bc4c0
namespace f4m_1422bc4c0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_142ee55f8[];
void FUN_140003110(void*);

void* FUN_1422bc4c0(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc4c0

// @f4 0x1422bc510
namespace f4m_1422bc510 {
void FUN_140003110(void*);
void FUN_1422ba9f0(void*, int);

void* FUN_1422bc510(void* apArg1, int apArg2)
{
    FUN_1422ba9f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc510

// @f4 0x1422bc540
namespace f4m_1422bc540 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142ee55f8[];
void FUN_140003110(void*);
void FUN_142067be0(void*, int);

void* FUN_1422bc540(Object* apArg1, int apArg2)
{
    FUN_142067be0(&apArg1->m18, apArg2);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc540

// @f4 0x1422bc580
namespace f4m_1422bc580 {
void FUN_140003110(void *object);

extern void *DAT_142ee55f8;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1422bc580(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ee55f8;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1422bc580

// @f4 0x1422bc5b0
namespace f4m_1422bc5b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62e8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc5b0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62e8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc5b0

// @f4 0x1422bc5e0
namespace f4m_1422bc5e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62c8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc5e0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62c8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc5e0

// @f4 0x1422bc610
namespace f4m_1422bc610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62a8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc610(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62a8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc610

// @f4 0x1422bc640
namespace f4m_1422bc640 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6288[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc640(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6288;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc640

// @f4 0x1422bc670
namespace f4m_1422bc670 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6268[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc670(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6268;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc670

// @f4 0x1422bc6a0
namespace f4m_1422bc6a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62e8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc6a0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62e8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc6a0

// @f4 0x1422bc6d0
namespace f4m_1422bc6d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62c8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc6d0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62c8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc6d0

// @f4 0x1422bc700
namespace f4m_1422bc700 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62a8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc700(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62a8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc700

// @f4 0x1422bc730
namespace f4m_1422bc730 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6288[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc730(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6288;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc730

// @f4 0x1422bc760
namespace f4m_1422bc760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6268[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc760(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6268;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc760

// @f4 0x1422bc790
namespace f4m_1422bc790 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62e8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc790(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62e8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc790

// @f4 0x1422bc7c0
namespace f4m_1422bc7c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62c8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc7c0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62c8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc7c0

// @f4 0x1422bc7f0
namespace f4m_1422bc7f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62a8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc7f0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62a8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc7f0

// @f4 0x1422bc820
namespace f4m_1422bc820 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6288[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc820(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6288;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc820

// @f4 0x1422bc850
namespace f4m_1422bc850 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6268[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc850(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6268;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc850

// @f4 0x1422bc880
namespace f4m_1422bc880 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62e8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc880(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62e8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc880

// @f4 0x1422bc8b0
namespace f4m_1422bc8b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62c8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc8b0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62c8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc8b0

// @f4 0x1422bc8e0
namespace f4m_1422bc8e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62a8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc8e0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62a8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc8e0

// @f4 0x1422bc910
namespace f4m_1422bc910 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6288[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc910(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6288;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc910

// @f4 0x1422bc940
namespace f4m_1422bc940 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6268[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422bc940(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6268;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc940

// @f4 0x1422bc970
namespace f4m_1422bc970 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bc970(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bc970

// @f4 0x1422bc9e0
namespace f4m_1422bc9e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_1422bc9e0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc9e0

// @f4 0x1422bca20
namespace f4m_1422bca20 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bca20(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bca20

// @f4 0x1422bca90
namespace f4m_1422bca90 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_1422bca90(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bca90

// @f4 0x1422bcad0
namespace f4m_1422bcad0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_1422bcad0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcad0

// @f4 0x1422bcb10
namespace f4m_1422bcb10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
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
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_14206c290(void*);
void FUN_1422ba9f0(void*, int);

void* FUN_1422bcb10(Object* apArg1, int apArg2)
{
    FUN_1422ba9f0(&apArg1->m40, apArg2);
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcb10

// @f4 0x1422bcb60
namespace f4m_1422bcb60 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bcb60(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bcb60

// @f4 0x1422bcbd0
namespace f4m_1422bcbd0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_1422bcbd0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcbd0

// @f4 0x1422bcc10
namespace f4m_1422bcc10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_1422bcc10(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcc10

// @f4 0x1422bcc50
namespace f4m_1422bcc50 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_142ee55f8[];
void FUN_14206c290(void*);

void* FUN_1422bcc50(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcc50

// @f4 0x1422bccb0
namespace f4m_1422bccb0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bccb0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bccb0

// @f4 0x1422bcd20
namespace f4m_1422bcd20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_1422bcd20(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcd20

// @f4 0x1422bcd60
namespace f4m_1422bcd60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_1422bcd60(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcd60

// @f4 0x1422bcda0
namespace f4m_1422bcda0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_142ee55f8[];
void FUN_14206c290(void*);

void* FUN_1422bcda0(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcda0

// @f4 0x1422bce00
namespace f4m_1422bce00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1422bae70(void*, int);

void* FUN_1422bce00(void* apArg1, int apArg2)
{
    FUN_1422bae70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bce00

// @f4 0x1422bce40
namespace f4m_1422bce40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_1422bce40(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bce40

// @f4 0x1422bce80
namespace f4m_1422bce80 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206cfd0(void*, int);

void* FUN_1422bce80(void* apArg1, int apArg2)
{
    FUN_14206cfd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bce80

// @f4 0x1422bcec0
namespace f4m_1422bcec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    unsigned char m58; // +0x58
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
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ee55f8[];
void FUN_142067be0(void*, int);
void FUN_14206c290(void*);

void* FUN_1422bcec0(Object* apArg1, int apArg2)
{
    FUN_142067be0(&apArg1->m58, apArg2);
    apArg1->m40 = DAT_142ee55f8;
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcec0

// @f4 0x1422bcf10
namespace f4m_1422bcf10 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bcf10(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bcf10

// @f4 0x1422bcf80
namespace f4m_1422bcf80 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_1422bcf80(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcf80

// @f4 0x1422bcfc0
namespace f4m_1422bcfc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_1422bcfc0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcfc0
