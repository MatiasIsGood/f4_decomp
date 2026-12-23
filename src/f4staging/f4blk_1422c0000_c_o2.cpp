// src/f4staging/f4blk_1422c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>

// @f4 0x1422cc360
namespace f4m_1422cc360 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
class ArrayDataDH
{
public:
    void PushBack(const T& val) throw();
    void* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, N>, Policy>
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class Value
{
public:
    char pad[0x20];
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(const T& v);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422cc360
template <>
void VectorBase<Value>::PushBack(const Value& v)
{
    if (Fixed)
    {
        VM* vm = pVM;
        vm->ThrowSecurityError(VM::Error(VM::eSecurityError, *vm));
    }
    if (!Fixed)
        ValueA.PushBack(v);
}


} } }
}   // namespace f4m_1422cc360

// @f4 0x1422cc520
namespace f4m_1422cc520 {
struct Local_1422cbd20;
struct RefCounted_1422cedd0;

struct RefCounted_1422cc520 {
    uint8_t unk00[0x18];
    int refCount;
};

struct Queue_1422cc520 {
    void** data;
    uint64_t size;
    uint64_t capacity;
    uint64_t unk18;
};

struct Owner_1422cc520 {
    uint8_t unk00[0x48];
    bool flag48;
    uint8_t unk49[7];
    void* unk50;
    Queue_1422cc520 queue;
};
void* FUN_14205fb80(Local_1422cbd20*,int,void*);
void FUN_1420d87c0(void* a, void* b);
void FUN_1421aca00(RefCounted_1422cedd0*);
void FUN_1422cdff0(void*,void*,uint64_t);

void FUN_1422cc520(Owner_1422cc520* owner, RefCounted_1422cc520* item)
{
    if (item != 0)
        ++item->refCount;

    if (owner->flag48)
    {
        void* ctx = owner->unk50;
        uint8_t local[16];
        void* result = FUN_14205fb80((Local_1422cbd20*)local, 0x466, ctx);
        FUN_1420d87c0(ctx, result);
        RefCounted_1422cc520* tmp = *reinterpret_cast<RefCounted_1422cc520**>(local + 8);
        if (--tmp->refCount == 0)
            FUN_1421aca00((RefCounted_1422cedd0*)tmp);
    }

    if (!owner->flag48)
    {
        Queue_1422cc520* queue = &owner->queue;
        FUN_1422cdff0((void*)queue, (void*)queue->unk18, queue->size + 1);
        uint64_t index = queue->size - 1;
        RefCounted_1422cc520** slot = reinterpret_cast<RefCounted_1422cc520**>(queue->data) + index;
        if (slot != 0)
        {
            if (item != 0)
                ++item->refCount;
            *slot = item;
        }
    }

    if (item != 0 && --item->refCount == 0)
        FUN_1421aca00((RefCounted_1422cedd0*)item);
}
}   // namespace f4m_1422cc520

// @f4 0x1422cc6b0
namespace f4m_1422cc6b0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

// src: PC_PDB_2019 Scaleform::AllocatorDH<long,2>
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }

    static void DestructArray(T* pobj, UPInt count)
    {
        pobj += count - 1;
        for (UPInt i = 0; i < count; ++i, --pobj)
            pobj->~T();
    }
};

// src: PC_PDB_2019 Scaleform::ArrayDefaultPolicy
struct ArrayDefaultPolicy {
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

// src: PC_PDB_2019 Scaleform::ArrayDataBase<unsigned long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    // src: PC_PDB_2019 0x142254750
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
};

// src: PC_PDB_2019 Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

    const void* pHeap;
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(&this->Data[this->Size - 1], val);
    }
};

// src: PC_PDB_2019 Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >
template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;

    void PushBack(const typename ArrayData::ValueType& val) { Data.PushBack(val); }
};

// src: PC_PDB_2019 Scaleform::ArrayDH<long,2,Scaleform::ArrayDefaultPolicy>
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::WeakProxy
class WeakProxy;
// src: PC_PDB_2019 Scaleform::GFx::AS3::VM
class VM;

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value {
public:
    union Extra {
        WeakProxy* pWeakProxy;
    };
    union VU {
        long VInt;
        void* VPtr;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    long AsInt() const { return value.VInt; }
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::ArrayBase
class ArrayBase {
public:
    virtual ~ArrayBase();
    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::VectorBase<long>
template <class T>
class VectorBase : public ArrayBase {
protected:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;

    void PushBackUnsafe(const Value& v);
};

// src: PC_PDB_2019 0x1422cc6b0
template <>
void VectorBase<long>::PushBackUnsafe(const Value& v)
{
    ValueA.PushBack(v.AsInt());
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422cc6b0

// @f4 0x1422cc730
namespace f4m_1422cc730 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

// src: PC_PDB_2019 Scaleform::AllocatorDH<unsigned long,2>
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }

    static void DestructArray(T* pobj, UPInt count)
    {
        pobj += count - 1;
        for (UPInt i = 0; i < count; ++i, --pobj)
            pobj->~T();
    }
};

// src: PC_PDB_2019 Scaleform::ArrayDefaultPolicy
struct ArrayDefaultPolicy {
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

// src: PC_PDB_2019 Scaleform::ArrayDataBase<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    // src: PC_PDB_2019 0x14219bf90
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    // src: PC_PDB_2019 0x14219c9a0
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
};

// src: PC_PDB_2019 Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

    const void* pHeap;

    // src: PC_PDB_2019 0x1422cb750
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(&this->Data[this->Size - 1], val);
    }
};

// src: PC_PDB_2019 Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >
template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;

    void PushBack(const typename ArrayData::ValueType& val) { Data.PushBack(val); }
};

// src: PC_PDB_2019 Scaleform::ArrayDH<unsigned long,2,Scaleform::ArrayDefaultPolicy>
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::WeakProxy
class WeakProxy;
// src: PC_PDB_2019 Scaleform::GFx::AS3::VM
class VM;

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value {
public:
    union Extra {
        WeakProxy* pWeakProxy;
    };
    union VU {
        UInt32 VUInt;
        void* VPtr;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    UInt32 AsUInt() const { return value.VUInt; }
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::ArrayBase
class ArrayBase {
public:
    virtual ~ArrayBase();
    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::VectorBase<unsigned long>
template <class T>
class VectorBase : public ArrayBase {
protected:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;

    void PushBackUnsafe(const Value& v);
};

// src: PC_PDB_2019 0x1422cc730
template <>
void VectorBase<unsigned long>::PushBackUnsafe(const Value& v)
{
    ValueA.PushBack(v.AsUInt());
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422cc730

// @f4 0x1422cc7b0
namespace f4m_1422cc7b0 {
// src: PC_PDB_2019 0x1422cc7b0
// void Scaleform::GFx::AS3::VectorBase<double>::PushBackUnsafe(const Value& v) (AS3_Obj_Vec_All.cpp)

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

class Value
{
public:
    typedef double Number;

    Number AsNumber() const { return value.VNumber; }

    unsigned long Flags;     // 00
    void* Bonus;             // 08
    union VU {
        Number VNumber;
    } value;                 // 10
};

class ArrayBase
{
protected:
    char pad00[0x18];
};

template <class T>
class VectorBase : public ArrayBase
{
protected:
    void PushBackUnsafe(const Value& v);

    ArrayDH<T> ValueA;       // 18
};

template <>
void VectorBase<double>::PushBackUnsafe(const Value& v)
{
    ValueA.PushBack(v.AsNumber());
}

}
}
}
}   // namespace f4m_1422cc7b0

// @f4 0x1422cc830
namespace f4m_1422cc830 {
struct RefCounted_1422cedd0;

struct RefCounted_1422cc830
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Object_1422cc830
{
    RefCounted_1422cc830** data;
    uint64_t size;
};

struct Container_1422cc830
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object_1422cc830 array;
    uint64_t unk28;
    uint64_t unk30;
};
void FUN_1422cdff0(void*,void*,uint64_t);
void FUN_1421aca00(RefCounted_1422cedd0*);

void FUN_1422cc830(Container_1422cc830* container, void* source)
{
    RefCounted_1422cc830* item = *(RefCounted_1422cc830**)((uint8_t*)source + 0x10);
    if (item != 0)
        ++item->refCount;

    uint64_t index = container->array.size + 1;
    uint64_t count = container->unk30;
    Object_1422cc830* array = &container->array;

    FUN_1422cdff0((void*)array, (void*)count, index);

    RefCounted_1422cc830** slot = array->data + (array->size - 1);
    if (slot != 0)
    {
        if (item != 0)
            ++item->refCount;
        *slot = item;
    }

    if (item != 0 && --item->refCount == 0)
        FUN_1421aca00((RefCounted_1422cedd0*)item);
}
}   // namespace f4m_1422cc830

// @f4 0x1422cc990
namespace f4m_1422cc990 {
void FUN_1422cc6b0();

void FUN_1422cc990(void)
{
    FUN_1422cc6b0();
    return;
}
}   // namespace f4m_1422cc990

// @f4 0x1422cc9a0
namespace f4m_1422cc9a0 {
void FUN_1422cc730();

void FUN_1422cc9a0(void)
{
    FUN_1422cc730();
    return;
}
}   // namespace f4m_1422cc9a0

// @f4 0x1422cc9b0
namespace f4m_1422cc9b0 {
void FUN_1422cc7b0();

void FUN_1422cc9b0(void)
{
    FUN_1422cc7b0();
    return;
}
}   // namespace f4m_1422cc9b0

// @f4 0x1422cc9c0
namespace f4m_1422cc9c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned __int64 m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

struct Object4
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object5
{
    void* m0; // +0x0
};

void FUN_1421aca00(void*);
void FUN_1422cdff0(void*, void*, unsigned __int64);

void FUN_1422cc9c0(Object3* apArg1, Object* apArg2)
{
    Object2* value2 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        void* value = apArg2->m10;
        ++apArg2->m10->m18;
        value2 = (Object2*)value;
    }
    FUN_1422cdff0(&apArg1->m18, apArg1->m30, apArg1->m20 + 1);
    Object4* sub = (Object4*)&apArg1->m18;
    if (((uint8_t*)sub->m0 + (sub->m8 - 1) * 8) != 0)
    {
        Object5* value6 = (Object5*)((uint8_t*)sub->m0 + (sub->m8 - 1) * 8);
        if (value2 != 0)
        {
            void* value5 = (uint8_t*)sub->m0 + (sub->m8 - 1) * 8;
            ++value2->m18;
            value6 = (Object5*)value5;
        }
        value6->m0 = value2;
    }
    if (value2 != 0)
    {
        if (--value2->m18 == 0)
        {
            FUN_1421aca00(value2);
        }
    }
}
}   // namespace f4m_1422cc9c0

// @f4 0x1422cca30
namespace f4m_1422cca30 {
void FUN_1422cc8a0();

void FUN_1422cca30(void)
{
    FUN_1422cc8a0();
    return;
}
}   // namespace f4m_1422cca30

// @f4 0x1422cca40
namespace f4m_1422cca40 {
// src: PC_PDB_2019 0x1422cca40

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1422cca40(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1422cca40

// @f4 0x1422cca70
namespace f4m_1422cca70 {
// src: PC_PDB_2019 0x1422cca70

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1422cca70(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1422cca70

// @f4 0x1422ccaa0
namespace f4m_1422ccaa0 {
struct ArrayData
{
    uint32_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;

void FUN_142936d6e(void* destination, const void* source, uint64_t count);

void FUN_1422ccaa0(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint32_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint32_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 4 - 4);
        --object->count;
    }
}
}   // namespace f4m_1422ccaa0

// @f4 0x1422ccb20
namespace f4m_1422ccb20 {
struct ArrayData
{
    uint32_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;

void FUN_142936d6e(void* destination, const void* source, uint64_t count);

void FUN_1422ccb20(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint32_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint32_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 4 - 4);
        --object->count;
    }
}
}   // namespace f4m_1422ccb20

// @f4 0x1422ccba0
namespace f4m_1422ccba0 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;
extern void* FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_1422ccba0(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_1422ccba0

// @f4 0x1422ccc20
namespace f4m_1422ccc20 {
struct RefCounted_1422cedd0;

void* FUN_142936d6e(void* dest, const void* src, uint64_t count);
void FUN_1422cdff0(void*, void*, uint64_t);
void FUN_1421aca00(RefCounted_1422cedd0*);

struct Element_1422ccc20 {
    uint8_t unk00[0x18];
    int refCount;
};

struct PtrArray_1422ccc20 {
    void** data;
    uint64_t size;
    uint64_t unk10;
    void* unk18;
};

void FUN_1422ccc20(PtrArray_1422ccc20* array, uint64_t index)
{
    if (array->size == 1)
    {
        FUN_1422cdff0(array, array->unk18, 0);
        return;
    }

    Element_1422ccc20* element = (Element_1422ccc20*)array->data[index];
    if (element != 0)
    {
        if (--element->refCount == 0)
            FUN_1421aca00(reinterpret_cast<RefCounted_1422cedd0*>(element));
    }

    void** data = array->data;
    uint64_t size = array->size;
    FUN_142936d6e(&data[index], &data[index + 1], (size - index - 1) * 8);
    --array->size;
}
}   // namespace f4m_1422ccc20

// @f4 0x1422ccca0
namespace f4m_1422ccca0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void FUN_1422ccaa0(void*, uint64_t, int32_t);

void* FUN_1422ccca0(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_1422ccaa0(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccca0

// @f4 0x1422ccce0
namespace f4m_1422ccce0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void FUN_1422ccb20(void*, uint64_t, int32_t);

void* FUN_1422ccce0(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_1422ccb20(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccce0

// @f4 0x1422ccd20
namespace f4m_1422ccd20 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void FUN_1422ccba0(void*, uint64_t, int32_t);

void* FUN_1422ccd20(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_1422ccba0(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccd20

// @f4 0x1422ccd60
namespace f4m_1422ccd60 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void FUN_1422ccc20(void*, uint64_t, int32_t);

void* FUN_1422ccd60(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_1422ccc20(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccd60

// @f4 0x1422ccda0
namespace f4m_1422ccda0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void FUN_14219b4f0(void*, uint64_t, int32_t);

void* FUN_1422ccda0(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_14219b4f0(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccda0

// @f4 0x1422ccde0
namespace f4m_1422ccde0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void FUN_1422ccc20(void*, uint64_t, int32_t) throw();
void* FUN_1422ccde0(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_1422ccc20(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422ccde0

// @f4 0x1422cce20
namespace f4m_1422cce20 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void FUN_1422ccba0(void*, uint64_t, int32_t) throw();
void* FUN_1422cce20(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_1422ccba0(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422cce20

// @f4 0x1422cce60
namespace f4m_1422cce60 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void FUN_1422ccaa0(void*, uint64_t, int32_t) throw();
void* FUN_1422cce60(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_1422ccaa0(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422cce60

// @f4 0x1422ccea0
namespace f4m_1422ccea0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void FUN_14219b4f0(void*, uint64_t, int32_t) throw();
void* FUN_1422ccea0(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_14219b4f0(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422ccea0

// @f4 0x1422ccee0
namespace f4m_1422ccee0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void FUN_1422ccb20(void*, uint64_t, int32_t) throw();
void* FUN_1422ccee0(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    FUN_1422ccb20(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422ccee0

// @f4 0x1422ccf20
namespace f4m_1422ccf20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual __int64 s12(__int64, __int64, __int64);
};

extern unsigned char DAT_146577eb0[];
extern "C" void* memmove(void*, const void*, __int64);

void FUN_1422ccf20(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1001;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 t3;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(a0)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((vc0*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
                    *(__int64*)((char*)(v1007)) = (__int64)(v1008);
                }
                *(__int64*)((char*)(v1007) + 16) = (__int64)(v1008);
            }
        }
        do {
            *(__int64*)((char*)(v1007) + 8) = (__int64)(v1008);
            v1004 = (__int64)((__int64)0);
        } while (v1004 != (__int64)0);
        return;
    }
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1027 = (__int64)(v1005 - (__int64)(a1));
    v1028 = (__int64)((__int64)(a1) + v1004);
    t10 = (__int64)(v1028 << (int)2);
    v1029 = (__int64)(v1026 + t10);
    v1030 = (__int64)(v1027 - v1004);
    t11 = (__int64)(v1006 << (int)2);
    v1031 = (__int64)(v1026 + t11);
    v1032 = (__int64)(v1030 << (unsigned char)2);
    memmove((void*)v1031, (void*)v1029, v1032);
    *(__int64*)((char*)(v1007) + 8) -= v1004;
    return;
}
}   // namespace f4m_1422ccf20

// @f4 0x1422ccfb0
namespace f4m_1422ccfb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual __int64 s12(__int64, __int64, __int64);
};

extern unsigned char DAT_146577eb0[];
extern "C" void* memmove(void*, const void*, __int64);

void FUN_1422ccfb0(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1001;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 t3;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(a0)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((vc0*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
                    *(__int64*)((char*)(v1007)) = (__int64)(v1008);
                }
                *(__int64*)((char*)(v1007) + 16) = (__int64)(v1008);
            }
        }
        do {
            *(__int64*)((char*)(v1007) + 8) = (__int64)(v1008);
            v1004 = (__int64)((__int64)0);
        } while (v1004 != (__int64)0);
        return;
    }
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1027 = (__int64)(v1005 - (__int64)(a1));
    v1028 = (__int64)((__int64)(a1) + v1004);
    t10 = (__int64)(v1028 << (int)2);
    v1029 = (__int64)(v1026 + t10);
    v1030 = (__int64)(v1027 - v1004);
    t11 = (__int64)(v1006 << (int)2);
    v1031 = (__int64)(v1026 + t11);
    v1032 = (__int64)(v1030 << (unsigned char)2);
    memmove((void*)v1031, (void*)v1029, v1032);
    *(__int64*)((char*)(v1007) + 8) -= v1004;
    return;
}
}   // namespace f4m_1422ccfb0
