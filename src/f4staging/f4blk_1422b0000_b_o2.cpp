// src/f4staging/f4blk_1422b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422bb010
namespace f4m_1422bb010 {
struct IntArray_1422bb010 {
    uint32_t* data;
    uint64_t size;
};

void FUN_1422cd770(IntArray_1422bb010* dest, uint64_t count);

IntArray_1422bb010* FUN_1422bb010(IntArray_1422bb010* dest, IntArray_1422bb010* source)
{
    FUN_1422cd770(dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}
}   // namespace f4m_1422bb010

// @f4 0x1422bb060
namespace f4m_1422bb060 {
struct IntArray_1422bb060 {
    uint32_t* data;
    uint64_t size;
};

void FUN_14219c7b0(IntArray_1422bb060* dest, uint64_t count);

IntArray_1422bb060* FUN_1422bb060(IntArray_1422bb060* dest, IntArray_1422bb060* source)
{
    FUN_14219c7b0(dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}
}   // namespace f4m_1422bb060

// @f4 0x1422bb0b0
namespace f4m_1422bb0b0 {
struct PtrArray_1422bb0b0 {
    void** data;
    uint64_t count;
};

void FUN_1422cd7e0(PtrArray_1422bb0b0* dest, uint64_t count);

PtrArray_1422bb0b0* FUN_1422bb0b0(PtrArray_1422bb0b0* dest, PtrArray_1422bb0b0* source)
{
    FUN_1422cd7e0(dest, source->count);

    for (uint64_t i = 0; i < dest->count; ++i)
        dest->data[i] = source->data[i];

    return dest;
}
}   // namespace f4m_1422bb0b0

// @f4 0x1422bb100
namespace f4m_1422bb100 {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorDH { void* pHeap; };

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }

    char pad00[0x18];
    int32_t RefCount;           // 0x18
    uint32_t HashFlags;         // 0x1c
};

}

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* pObject;
};

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
    T* Data;
    unsigned __int64 Size;
    P Policy;
    A Alloc;
};

template<class T, class A, class P>
struct ArrayDataDH : ArrayDataBase<T, A, P>
{
};

template<class D>
class ArrayBase
{
public:
    const ArrayBase<D>& operator=(const ArrayBase<D>& a);
    D Data;
};

typedef Ptr<GFx::ASStringNode> StringPtr_1422bb100;
typedef ArrayBase<ArrayDataDH<StringPtr_1422bb100, AllocatorDH<StringPtr_1422bb100, 2>, ArrayDefaultPolicy> > StringArray_1422bb100;

// src: PC_PDB_2019 0x1422bb100
template <>
const StringArray_1422bb100& StringArray_1422bb100::operator=(const StringArray_1422bb100& a)
{
    unsigned __int64 oldSize = Data.Size;
    unsigned __int64 newSize = a.Data.Size;
    Data.ResizeNoConstruct(Data.Alloc.pHeap, newSize);
    if (newSize > oldSize)
    {
        StringPtr_1422bb100* p = Data.Data + oldSize;
        for (unsigned __int64 n = newSize - oldSize; n != 0; --n, ++p)
            new (p) StringPtr_1422bb100();
    }
    for (unsigned __int64 i = 0; i < Data.Size; ++i)
        Data.Data[i] = a.Data.Data[i];
    return *this;
}

}
}   // namespace f4m_1422bb100

// @f4 0x1422bb1c0
namespace f4m_1422bb1c0 {
struct IntArray_1422bb010;

struct IntArray_1422bb1c0 {
    uint32_t* data;
    uint64_t size;
};
void FUN_1422cd770(IntArray_1422bb010*,uint64_t);

IntArray_1422bb1c0* FUN_1422bb1c0(IntArray_1422bb1c0* dest, IntArray_1422bb1c0* source)
{
    FUN_1422cd770((IntArray_1422bb010*)dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}
}   // namespace f4m_1422bb1c0

// @f4 0x1422bb210
namespace f4m_1422bb210 {
struct IntArray_1422bb060;

struct IntArray_1422bb210 {
    uint32_t* data;
    uint64_t size;
};
void FUN_14219c7b0(IntArray_1422bb060*,uint64_t);

IntArray_1422bb210* FUN_1422bb210(IntArray_1422bb210* dest, IntArray_1422bb210* source)
{
    FUN_14219c7b0((IntArray_1422bb060*)dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}
}   // namespace f4m_1422bb210

// @f4 0x1422bb260
namespace f4m_1422bb260 {
struct PtrArray_1422bb0b0;

struct PtrArray_1422bb260 {
    void** data;
    uint64_t count;
};
void FUN_1422cd7e0(PtrArray_1422bb0b0*,uint64_t);

PtrArray_1422bb260* FUN_1422bb260(PtrArray_1422bb260* dest, PtrArray_1422bb260* source)
{
    FUN_1422cd7e0((PtrArray_1422bb0b0*)dest, source->count);

    for (uint64_t i = 0; i < dest->count; ++i)
        dest->data[i] = source->data[i];

    return dest;
}
}   // namespace f4m_1422bb260

// @f4 0x1422bb2b0
namespace f4m_1422bb2b0 {
void FUN_1422bb100(void*);

void* FUN_1422bb2b0(void* apArg1)
{
    FUN_1422bb100(apArg1);
    return apArg1;
}
}   // namespace f4m_1422bb2b0

// @f4 0x1422bb2e0
namespace f4m_1422bb2e0 {
// src: PC_PDB_2019 0x1422bb2e0
// Scaleform AS3 SPtr<Vector_String>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_vec
{
class Vector_String : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_vec::Vector_String>& SPtr<Instances::fl_vec::Vector_String>::operator=(Pickable<Instances::fl_vec::Vector_String> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb2e0

// @f4 0x1422bb340
namespace f4m_1422bb340 {
// src: PC_PDB_2019 0x1422bb340
// Scaleform AS3 SPtr<Vector_double>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_vec
{
class Vector_double : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_vec::Vector_double>& SPtr<Instances::fl_vec::Vector_double>::operator=(Pickable<Instances::fl_vec::Vector_double> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb340

// @f4 0x1422bb3a0
namespace f4m_1422bb3a0 {
// src: PC_PDB_2019 0x1422bb3a0
// Scaleform AS3 SPtr<Vector_int>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_vec
{
class Vector_int : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_vec::Vector_int>& SPtr<Instances::fl_vec::Vector_int>::operator=(Pickable<Instances::fl_vec::Vector_int> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb3a0

// @f4 0x1422bb410
namespace f4m_1422bb410 {
// src: PC_PDB_2019 0x1422bb410
// Scaleform AS3 SPtr<Vector_object>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_vec
{
class Vector_object : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_vec::Vector_object>& SPtr<Instances::fl_vec::Vector_object>::operator=(Pickable<Instances::fl_vec::Vector_object> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb410

// @f4 0x1422bb470
namespace f4m_1422bb470 {
// src: PC_PDB_2019 0x1422bb470
// Scaleform AS3 SPtr<Vector_uint>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_vec::Vector_uint>& SPtr<Instances::fl_vec::Vector_uint>::operator=(Pickable<Instances::fl_vec::Vector_uint> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb470

// @f4 0x1422bb690
namespace f4m_1422bb690 {
int FUN_1422c0980();

bool FUN_1422bb690()
{
    return (FUN_1422c0980() < 0);
}
}   // namespace f4m_1422bb690

// @f4 0x1422bb760
namespace f4m_1422bb760 {
// src: PC_PDB_2019 0x1422bb760

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            typedef unsigned char   UInt8;
            typedef unsigned int    UInt32;

            class VM;
            class Value;

            // Runs the script comparison function on two values; a negative result puts the first one ahead.
            int FUN_1422c0a70(VM& vm, const Value& func, const Value& a, const Value& b);

            // Gives the payload of a value back to what owns it.
            void FUN_1420c6890(Value& value);
            void FUN_1420c6b30(Value& value);

            class Value
            {
            public:
                // The type tag of a value; every tag above Object holds a reference counted payload.
                enum ValueType
                {
                    VT_Undefined = 0,
                    VT_Null,
                    VT_Boolean,
                    VT_Int,
                    VT_UInt,
                    VT_Number,
                    VT_String,
                    VT_Namespace,
                    VT_Function,
                    VT_Object
                };

                // Side data of a value: the counter of a weak reference or the object of a strong one.
                struct Side
                {
                    uint64_t Bits;
                };

                // The payload of a value, 16 bytes wide whatever the active type.
                struct VU
                {
                    union
                    {
                        double      Number;
                        uint64_t    Bits;
                        int32_t     Int32;
                    };
                    uint64_t        Tail;
                };

                Value(int32_t number)
                {
                    Flags = VT_Int;
                    SideData.Bits = 0;
                    value.Int32 = number;
                }

                // Gives the payload back once the type word stops naming the object it held.
                void Release()
                {
                    if ((ValueType)(Flags & 0x1f) > VT_Object)
                    {
                        if (((UInt8)(Flags >> 9)) & 1)
                            FUN_1420c6b30(*this);
                        else
                            FUN_1420c6890(*this);
                    }
                }

            public:
                UInt32          Flags;      // 00
                Side            SideData;   // 08
                VU              value;      // 10
            };

            template <class T>
            class VectorBase
            {
            public:
                // Orders two elements of the vector through the script comparison function.
                struct CompareValuePtr
                {
                    VM&          Vm;    // 00
                    const Value& Func;  // 08

                    bool operator()(const T* a, const T* b) const
                    {
                        Value vb(*b);
                        Value va(*a);
                        bool result = FUN_1422c0a70(Vm, Func, va, vb) < 0;
                        va.Release();
                        vb.Release();
                        return result;
                    }
                };
            };

            template class VectorBase<unsigned long>;
        }
    }
}
}   // namespace f4m_1422bb760

// @f4 0x1422bb810
namespace f4m_1422bb810 {
namespace Scaleform
{
    typedef unsigned char       UInt8;
    typedef unsigned int        UInt32;
    typedef unsigned __int64    UPInt;

    namespace GFx
    {
        namespace AS3
        {
            class VM;
            class Value;

            // Drops the reference a value of a reference-counted type holds.
            void FUN_1420c6890(Value& value);

            class Value
            {
            public:
                enum TypeCode
                {
                    Type_Number     = 4,
                    Type_Mask       = 0x1f,
                    Type_WeakRef    = 0x200
                };

                // The number and the word the VM keeps beside it.
                struct NumberBox
                {
                    double  Number;     // 10
                    UPInt   Tail;       // 18
                };

                UInt32      Flags;      // 00
                UInt32      Pad04;      // 04
                void*       Bonus;      // 08
                NumberBox   Box;        // 10

                explicit Value(double number) : Flags(Type_Number), Bonus(0)
                {
                    Box.Number = number;
                }

                void Release()
                {
                    int flags = (int)Flags;
                    if ((flags & Type_Mask) > 9)
                    {
                        if ((UInt8)((UInt32)flags >> 9) & 1)
                            ReleaseWeakRef();
                        else
                            FUN_1420c6890(*this);
                    }
                }

            private:
                void ReleaseWeakRef();
            };

            namespace Impl
            {
                // Orders a pair of values; a negative result means the first sorts before the second.
                int CompareFunct(VM& vm, const Value& func, const Value& first, const Value& second);
            }

            template <class T>
            class VectorBase
            {
            public:
                struct CompareValuePtr
                {
                    VM&             Vm;     // 00
                    const Value&    Func;   // 08

                    bool operator()(const T* a, const T* b) const;
                };
            };

            // src: PC_PDB_2019 0x1422bb810
            template <class T>
            bool VectorBase<T>::CompareValuePtr::operator()(const T* a, const T* b) const
            {
                Value vb(*b);
                Value va(*a);
                bool const negative = Impl::CompareFunct(Vm, Func, va, vb) < 0;
                va.Release();
                vb.Release();
                return negative;
            }

            template bool VectorBase<double>::CompareValuePtr::operator()(const double* a, const double* b) const;
        }
    }
}
}   // namespace f4m_1422bb810

// @f4 0x1422bb980
namespace f4m_1422bb980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

int FUN_1422c0a70(void*, void*, void*, void*);

bool FUN_1422bb980(Object* apArg1, void* apArg2, void* apArg3)
{
    return ((FUN_1422c0a70(apArg1->m0, apArg1->m8, apArg2, apArg3)) < 0);
}
}   // namespace f4m_1422bb980

// @f4 0x1422bb9a0
namespace f4m_1422bb9a0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorDH {};

template <class C1, class C2>
struct Pair
{
    C1 First;
    C2 Second;
    Pair(const C1& a, const C2& b) : First(a), Second(b) {}
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy>
{
    void* pHeap;        // 0x18

    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            *slot = val;
    }
};

namespace GFx { namespace AS3 {

template <class T>
class VectorBase
{
public:
    struct ArrayFunc
    {
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };

    struct Value2NumberCollector : ArrayFunc
    {
        ArrayDH<Pair<double, unsigned long>, 2, ArrayDefaultPolicy>& Pairs;
        virtual void operator()(unsigned long ind, const T& v);
    };
};

// src: PC_PDB_2019 0x1422bb9a0
template <class T>
void VectorBase<T>::Value2NumberCollector::operator()(unsigned long ind, const T& v)
{
    Pairs.PushBack(Pair<double, unsigned long>((double)v, ind));
}

template class VectorBase<long>;
template void VectorBase<long>::Value2NumberCollector::operator()(unsigned long, const long&);

} } }
}   // namespace f4m_1422bb9a0

// @f4 0x1422bba30
namespace f4m_1422bba30 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicyUnused {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    void* pHeap;   // 18
};
template <class C, class U>
struct Pair {
    Pair(const C& f, const U& s) : First(f), Second(s) {}
    C First;
    U Second;
};
namespace GFx { namespace AS3 {
template <class T>
class VectorBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc();
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };
    typedef ArrayDataDH<Pair<double, unsigned long>, AllocatorDH<Pair<double, unsigned long>, 2>, ArrayDefaultPolicy> CollArray;
    class Value2NumberCollector : public ArrayFunc {
    public:
        virtual void operator()(unsigned long ind, const T& v);
        CollArray& Coll;   // 08
    };
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bba30
template <>
void VectorBase<unsigned long>::Value2NumberCollector::operator()(unsigned long ind, const unsigned long& v) {
    Coll.PushBack(Pair<double, unsigned long>(v, ind));
}
}   // namespace f4m_1422bba30

// @f4 0x1422bbac0
namespace f4m_1422bbac0 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicyUnused {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    void* pHeap;   // 18
};
template <class C, class U>
struct Pair {
    Pair(const C& f, const U& s) : First(f), Second(s) {}
    C First;
    U Second;
};
namespace GFx { namespace AS3 {
template <class T>
class VectorBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc();
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };
    typedef ArrayDataDH<Pair<T, unsigned long>, AllocatorDH<Pair<T, unsigned long>, 2>, ArrayDefaultPolicy> CollArray;
    class Value2NumberCollector : public ArrayFunc {
    public:
        virtual void operator()(unsigned long ind, const T& v);
        CollArray& Coll;   // 08
    };
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bbac0
template <>
void VectorBase<double>::Value2NumberCollector::operator()(unsigned long ind, const double& v) {
    Coll.PushBack(Pair<double, unsigned long>(v, ind));
}
}   // namespace f4m_1422bbac0

// @f4 0x1422bbc40
namespace f4m_1422bbc40 {
// src: PC_PDB_2019 0x1422bbc40 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (Pair)
template <class C1, class C2>
struct Pair {
    Pair(const C1& first, const C2& second) : First(first), Second(second) {}

    C1 First;
    C2 Second;
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

// src: Scaleform SDK (AllocatorDH)
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source)
    {
        ::new (p) T(source);
    }
};

// src: Scaleform SDK (ArrayDataBase)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

// src: Scaleform SDK (ArrayBase)
template <class ArrayData>
struct ArrayBase {
    template <class T>
    void PushBack(const T& val) { Data.PushBack(val); }

    ArrayData Data;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
struct ArrayDH : ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    operator bool() const { return Result; }

    bool Result;
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Value)
class Value {
public:
    typedef double Number;

    CheckResult Convert2Number(Number& result) const;

    unsigned long Flags;
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase {
public:
    struct ArrayFunc {
        virtual ~ArrayFunc() {}
        virtual void operator()(unsigned long ind, const Value& v) = 0;
    };

    struct Value2NumberCollector : public ArrayFunc {
        virtual void operator()(unsigned long ind, const Value& v)
        {
            Value::Number num;
            if (v.Convert2Number(num))
                Pairs.PushBack(Pair<Value::Number, unsigned long>(num, ind));
        }

        ArrayDH<Pair<Value::Number, unsigned long>, 2, ArrayDefaultPolicy>& Pairs;
    };
};

template void VectorBase<Value>::Value2NumberCollector::operator()(unsigned long ind, const Value& v);

}
}
}
}   // namespace f4m_1422bbc40

// @f4 0x1422bbf10
namespace f4m_1422bbf10 {
// src: PC_PDB_2019 0x1422bbf10

struct ASStringNode {
    char reserved[0x18];
    int refCount;
};

extern "C" void FUN_1421aca00(ASStringNode* node);
extern "C" void FUN_1420c6890(void* value);
extern "C" void FUN_1420c6b30(void* value);

struct ASString {
    ASStringNode* node;
    ASString(ASStringNode* n) : node(n) { ++node->refCount; }
    ASString(const ASString& other) : node(other.node) { ++node->refCount; }
    ~ASString() { ASStringNode* n = node; if (--n->refCount == 0) FUN_1421aca00(n); }
};

struct ConstStringTable {
    char reserved[0x40];
    ASStringNode emptyString;
};

struct StringManager {
    ConstStringTable* strings;
    ASString CreateEmptyString() { return ASString(&strings->emptyString); }
};

struct VmData {
    char reserved[0x208];
    StringManager stringManager;
};

struct VM {
    char reserved[0x10];
    VmData* data;
    StringManager& GetStringManager() const { return data->stringManager; }
};

extern "C" bool* FUN_142087920(void* value, bool* ok, ASString* str);

struct CheckResult {
    bool* ok;
    operator bool() const { return *ok != 0; }
};

struct Value {
    unsigned int type;
    char reserved[4];
    void* object;
    double number;

    Value(double d) : type(4), object(nullptr), number(d) {}
    ~Value()
    {
        if (static_cast<int>(type & 0x1f) > 9)
        {
            if ((static_cast<unsigned char>(type >> 9) & 1) != 0)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
    CheckResult Convert2String(ASString& str) const
    {
        bool ok;
        CheckResult r;
        r.ok = FUN_142087920(const_cast<Value*>(this), &ok, &str);
        return r;
    }
};

struct StringIndPair {
    ASString first;
    unsigned long second;
    StringIndPair(const ASString& s, unsigned long i) : first(s), second(i) {}
};

extern "C" void FUN_1422cdf30(void* pairs, void* hint, uint64_t newSize);

struct StringPairArray {
    StringIndPair* data;
    uint64_t size;
    char reserved[0x8];
    void* hint;

    void PushBack(const StringIndPair& item)
    {
        FUN_1422cdf30(this, hint, size + 1);
        StringIndPair* slot = reinterpret_cast<StringIndPair*>(reinterpret_cast<char*>(data) - 0x10) + size;
        if (slot != nullptr)
        {
            slot->first.node = item.first.node;
            ++slot->first.node->refCount;
            slot->second = item.second;
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    class ArrayFunc {
    public:
        virtual ~ArrayFunc() {}
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };
    class Value2StrCollector : public ArrayFunc {
    public:
        Value2StrCollector(VM& vm, StringPairArray& p) : Vm(vm), Pairs(p) {}
        virtual void operator()(unsigned long ind, const T& v);
        VM& GetVM() { return Vm; }
    private:
        VM& Vm;
        StringPairArray& Pairs;
    };
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void Scaleform::GFx::AS3::VectorBase<double>::Value2StrCollector::operator()(unsigned long ind, double const& v)
{
    ASString str(&GetVM().GetStringManager().strings->emptyString);
    if (!Value(v).Convert2String(str))
        return;

    Pairs.PushBack(StringIndPair(str, ind));
}
}   // namespace f4m_1422bbf10
