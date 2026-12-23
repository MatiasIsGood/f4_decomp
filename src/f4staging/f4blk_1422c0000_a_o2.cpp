// src/f4staging/f4blk_1422c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstring>
#include "BSSpinLock.h"
#include <stddef.h>

// @f4 0x1422ca060
namespace f4m_1422ca060 {
// src: PC_PDB_2019 0x1422ca060
extern "C" void* __cdecl FUN_142936d6e(void* dst, const void* src, size_t n);
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr(T* p) throw() : pObject(p) {
        if (pObject)
            ++pObject->refCount;
    }
    ~Ptr() throw() {
        T* p = pObject;
        if (p && --p->refCount == 0)
            p->ReleaseNode();
    }
    Ptr(Ptr const& other) throw() {
        T* p = other.pObject;
        if (p)
            ++p->refCount;
        pObject = p;
    }
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    const void* pHeap;
    void ResizeNoConstruct(const void* heap, unsigned __int64 size) throw();
};

template <class T, int SID, class Policy>
struct ArrayDH {
    ArrayDataBase<T, AllocatorDH<T, SID>, Policy> D;
};

namespace GFx {
struct ASStringNode {
    char pad[0x18];
    long refCount;
    void ReleaseNode() throw();
};

namespace AS3 {
class Value {
public:
    char pad[16];
    struct VU {
        ASStringNode* pObject;
        char tail[8];
    } value;
};

template <class T>
class VectorBase {
    char base[24];
public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
protected:
    void Insert(unsigned __int64 pos, unsigned int argc, Value const* argv);
};

template <>
void VectorBase<Ptr<ASStringNode> >::Insert(unsigned __int64 pos, unsigned int argc, Value const* argv)
{
    unsigned __int64 n = argc;
    if ((unsigned int)n == 0)
        return;

    unsigned __int64 posOffset = pos * sizeof(Ptr<ASStringNode>);
    do {
        ASStringNode* value = argv->value.pObject;
        if (value)
            ++value->refCount;
        ArrayDataBase<Ptr<ASStringNode>, AllocatorDH<Ptr<ASStringNode>, 2>, ArrayDefaultPolicy>& a = ValueA.D;
        unsigned __int64 oldSize = a.Size;
        unsigned __int64 newSize = oldSize + 1;
        a.ResizeNoConstruct(a.pHeap, newSize);
        if (newSize > oldSize) {
            void** p = (void**)a.Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            while (count != 0) {
                if (p)
                    *p = 0;
                ++p;
                --count;
            }
        }

        if (pos < a.Size - 1) {
            unsigned char* data = (unsigned char*)a.Data;
            FUN_142936d6e(data + posOffset + 8, data + posOffset,
                         (a.Size - pos - 1) * sizeof(Ptr<ASStringNode>));
        }

        Ptr<ASStringNode>* slot = (Ptr<ASStringNode>*)((unsigned char*)a.Data + posOffset);
        if (slot) {
            if (value)
                ++value->refCount;
            slot->pObject = value;
        }
        if (value && --value->refCount == 0)
            value->ReleaseNode();
        posOffset += 8;
        ++argv;
        ++pos;
        --n;
    } while (n != 0);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ca060

// @f4 0x1422ca270
namespace f4m_1422ca270 {
// src: PC_PDB_2019 0x1422ca270

// The linker's entry for the block move the array uses.
void FUN_142936d6e(void* dst, const void* src, unsigned __int64 count);

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <typename T, int N>
struct AllocatorDH
{
};

template <typename T, typename Allocator, typename Policy>
class ArrayDataDH
{
public:
    void Resize(unsigned __int64 size);

    T* m_pData;               // 0x00
    unsigned __int64 m_size;  // 0x08
};

template <typename Data>
class ArrayBase
{
public:
    void InsertAt(unsigned __int64 index, const long& val);

    Data m_data;  // 0x00
};

typedef ArrayDataDH<long, AllocatorDH<long, 2>, ArrayDefaultPolicy> LongArrayData;

void ArrayBase<LongArrayData>::InsertAt(unsigned __int64 index, const long& val)
{
    m_data.Resize(m_data.m_size + 1);

    if (index < m_data.m_size - 1)
        FUN_142936d6e(&m_data.m_pData[index + 1], &m_data.m_pData[index],
                      (m_data.m_size - index - 1) * sizeof(long));

    long* pSlot = &m_data.m_pData[index];
    if (pSlot != 0)
        *pSlot = val;
}

template class ArrayBase<LongArrayData>;

}  // namespace Scaleform
}   // namespace f4m_1422ca270

// @f4 0x1422ca2e0
namespace f4m_1422ca2e0 {
namespace Scaleform
{
struct ArrayDefaultPolicy_2ca2e0
{
};

template <typename T, int N>
struct AllocatorDH_2ca2e0
{
};

template <typename T, typename Allocator, typename Policy>
struct ArrayDataDH
{
    uint64_t Data;
    uint64_t Size;

    void Resize(uint64_t size);
};

template <typename DataT>
class ArrayBase_2ca2e0
{
public:
    void InsertAt(uint64_t index, const unsigned long& val);

    DataT Data;
};
}

void FUN_14219c7b0(void* obj, uint64_t size);
void FUN_142936d6e(void* dst, const void* src, uint64_t size);

// src: PC_PDB_2019 0x1422ca2e0
void Scaleform::ArrayBase_2ca2e0<Scaleform::ArrayDataDH<unsigned long, Scaleform::AllocatorDH_2ca2e0<unsigned long, 2>, Scaleform::ArrayDefaultPolicy_2ca2e0>>::InsertAt(uint64_t index, const unsigned long& val)
{
    uint64_t newSize = Data.Size + 1;
    FUN_14219c7b0(&Data, newSize);

    uint64_t tailSize = Data.Size - index;
    if (index < Data.Size - 1)
    {
        FUN_142936d6e(reinterpret_cast<uint8_t*>(Data.Data) + (index + 1) * 4,
                      reinterpret_cast<uint8_t*>(Data.Data) + index * 4,
                      tailSize * 4 - 4);
    }

    uint32_t* slot = reinterpret_cast<uint32_t*>(Data.Data) + index;
    if (slot != nullptr)
    {
        *slot = val;
    }
}
}   // namespace f4m_1422ca2e0

// @f4 0x1422ca350
namespace f4m_1422ca350 {
struct Buffer
{
    void** items;
    uint64_t count;
};

extern "C" void FUN_1422cd7e0(Buffer* object, uint64_t count);
extern "C" void FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_1422ca350(Buffer* object, uint64_t index, void* const& source)
{
    FUN_1422cd7e0(object, object->count + 1);
    uint64_t count = object->count;
    if (index < count - 1)
    {
        void** items = object->items;
        FUN_142936d6e(&items[index + 1], &items[index], (count - index - 1) * 8);
    }
    void** slot = &object->items[index];
    if (slot != NULL)
        *slot = source;
}
}   // namespace f4m_1422ca350

// @f4 0x1422ca3c0
namespace f4m_1422ca3c0 {
// src: PDB 1.10.155

extern "C" void FUN_1422cdff0(void* self, const void* heap, size_t newSize);
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t n);

struct RefObj_1422ca3c0 {
    uint64_t f00[3];
    uint32_t RefCount;
};

struct Ptr_1422ca3c0 {
    RefObj_1422ca3c0* pObject;
    Ptr_1422ca3c0() : pObject(0) {}
    Ptr_1422ca3c0(const Ptr_1422ca3c0& src) {
        if (src.pObject) {
            ++src.pObject->RefCount;
        }
        pObject = src.pObject;
    }
};

struct ArrDataDH_1422ca3c0 {
    Ptr_1422ca3c0* Data;
    size_t Size;
    size_t Capacity;
    const void* pHeap;

    void Resize(size_t newSize) {
        size_t oldSize = Size;
        FUN_1422cdff0(this, pHeap, newSize);
        if (newSize > oldSize) {
            Ptr_1422ca3c0* p = Data + oldSize;
            size_t cnt = newSize - oldSize;
            for (size_t i = 0; i < cnt; ++i, ++p) {
                ::new (p) Ptr_1422ca3c0();
            }
        }
    }
};

struct ArrBase_1422ca3c0 {
    ArrDataDH_1422ca3c0 Data;

    void InsertAt_1422ca3c0(size_t index, const Ptr_1422ca3c0& val);
};

void ArrBase_1422ca3c0::InsertAt_1422ca3c0(size_t index, const Ptr_1422ca3c0& val) {
    Data.Resize(Data.Size + 1);
    if (index < Data.Size - 1) {
        FUN_142936d6e(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(Ptr_1422ca3c0));
    }
    ::new (Data.Data + index) Ptr_1422ca3c0(val);
}
}   // namespace f4m_1422ca3c0

// @f4 0x1422ca490
namespace f4m_1422ca490 {
extern "C" void FUN_1422cd770(void* self, size_t count);
extern "C" void FUN_142936d6e(void* dst, const void* src, size_t count);

struct ArrayBase
{
    int* m_data;
    size_t m_size;
};

// src: PC_PDB_2019 0x1422ca490
void FUN_1422ca490(ArrayBase* self, size_t index, size_t count, const int& value)
{
    FUN_1422cd770(self, self->m_size + count);
    size_t size = self->m_size;
    if (index < size - count)
    {
        FUN_142936d6e(self->m_data + index + count, self->m_data + index, (size - index - count) * 4);
    }
    if (count)
    {
        size_t offset = index * 4;
        do
        {
            int* slot = (int*)((char*)self->m_data + offset);
            if (slot)
                *slot = value;
            offset += 4;
        } while (--count != 0);
    }
}
}   // namespace f4m_1422ca490

// @f4 0x1422ca530
namespace f4m_1422ca530 {
// src: PC_PDB_2019 0x1422ca530 (declaration types; members are read and written at byte offsets)

void FUN_14219c7b0(uint8_t*, uint64_t);
void FUN_142936d6e(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1422ca530(uint8_t* self, uint64_t a1, uint64_t a2, uint8_t* a3)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    FUN_14219c7b0(self, (*(uint64_t*)(self + 0x8) + a2));
    if ((a1 < (*(uint64_t*)(self + 0x8) - a2))) {
        FUN_142936d6e((*(uint64_t*)(self) + ((a1 + a2) * (uint64_t)4)), (*(uint64_t*)(self) + (a1 * (uint64_t)4)), (((*(uint64_t*)(self + 0x8) - a1) - a2) << (uint8_t)0x2), *(uint64_t*)(self));
    }
    if ((a2 != (uint64_t)0)) {
        v0 = (a1 * (uint64_t)4);
        v1 = a2;
        do {
            if (((*(uint64_t*)(self) + v0) != (uint64_t)0)) {
                *(uint32_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)(self) + v0)) = *(uint32_t*)(a3);
            }
            v0 = (v0 + (uint64_t)4);
            v1 = (v1 - (uint64_t)1);
        } while ((v1 != (uint64_t)0));
        v2 = v1;
    } else {
        v2 = (uint64_t)0;
    }
}
}   // namespace f4m_1422ca530

// @f4 0x1422ca5d0
namespace f4m_1422ca5d0 {
extern "C" void* memmove(void* dst, const void* src, size_t count);

namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorDH {};

template <class T, class A, class P>
struct ArrayDataDH {
    T* pData;
    size_t Size;
    size_t Capacity;
    char reserved[8];

    void Resize(size_t newSize);
};

template <class D>
struct ArrayBase {
    D Data;

    void InsertMultipleAt(size_t index, size_t num, double const& val);
};

} // namespace Scaleform

typedef Scaleform::ArrayBase<Scaleform::ArrayDataDH<double, Scaleform::AllocatorDH<double, 2>, Scaleform::ArrayDefaultPolicy> > DoubleArrayBase;

void DoubleArrayBase::InsertMultipleAt(size_t index, size_t num, double const& val) // src: PC_PDB_2019 0x1422ca5d0
{
    Data.Resize(Data.Size + num);
    if (index < Data.Size - num)
        memmove(Data.pData + index + num, Data.pData + index, (Data.Size - index - num) * sizeof(double));
    for (size_t i = 0; i < num; ++i) {
        double* dest = Data.pData + index + i;
        if (dest)
            *dest = val;
    }
}
}   // namespace f4m_1422ca5d0

// @f4 0x1422ca6e0
namespace f4m_1422ca6e0 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): inserting several copies of one element; later elements move up.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx {
struct ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
};
}

// src: PC_PDB_2019 0x1422ca6e0
template void ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >::InsertMultipleAt(UPInt index, UPInt num, const ValueType& val);

}
}   // namespace f4m_1422ca6e0

// @f4 0x1422caad0
namespace f4m_1422caad0 {
struct SearchElement_1422caad0
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
};

struct SearchTable_1422caad0
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    SearchElement_1422caad0* elements;       
    uint32_t count;                          
};

bool FUN_1420d6340(SearchElement_1422caad0* element, void* context);

void FUN_1422caad0(SearchTable_1422caad0* table, int32_t* result, void* context, int32_t startIndex)
{
    uint32_t count = table->count;
    int64_t requested = (int64_t)startIndex;
    int64_t index = (int64_t)count - 1;
    if (requested < index)
        index = requested;

    for (; index >= 0; --index)
    {
        if (FUN_1420d6340(&table->elements[index], context))
        {
            *result = (int32_t)index;
            return;
        }
    }

    *result = -1;
}
}   // namespace f4m_1422caad0

// @f4 0x1422cab60
namespace f4m_1422cab60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee5648[];
extern uint8_t DAT_142ee5dd0[];
Object2* FUN_142080150(void*, void*);
void FUN_142166f40(Object2*, void*) throw();
void* FUN_1422cab60(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        result->m0 = DAT_142ee5dd0;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee5648;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422cab60

// @f4 0x1422cac00
namespace f4m_1422cac00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee5b58[];
extern uint8_t DAT_142ee5b80[];
Object2* FUN_142080150(void*, void*);
void FUN_142166f40(Object2*, void*) throw();
void* FUN_1422cac00(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        result->m0 = DAT_142ee5b80;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee5b58;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422cac00

// @f4 0x1422caca0
namespace f4m_1422caca0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee5670[];
extern uint8_t DAT_142ee56a0[];
Object2* FUN_142080150(void*, void*);
void FUN_142166f40(Object2*, void*) throw();
void* FUN_1422caca0(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        result->m0 = DAT_142ee56a0;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee5670;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422caca0

// @f4 0x1422cad40
namespace f4m_1422cad40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee5620[];
extern uint8_t DAT_142ee6020[];
Object2* FUN_142080150(void*, void*);
void FUN_142166f40(Object2*, void*) throw();
void* FUN_1422cad40(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        result->m0 = DAT_142ee6020;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee5620;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422cad40

// @f4 0x1422cade0
namespace f4m_1422cade0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee58e8[];
extern uint8_t DAT_142ee5910[];
Object2* FUN_142080150(void*, void*);
void FUN_142166f40(Object2*, void*) throw();
void* FUN_1422cade0(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        result->m0 = DAT_142ee5910;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee58e8;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422cade0

// @f4 0x1422cae80
namespace f4m_1422cae80 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee5dd0[];
extern unsigned char DAT_142ee5648[];
void FUN_142166f40(Object*, void*);
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);

void FUN_1422cae80(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ee5dd0;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee5648;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    FUN_1420be0d0(apArg2, value8);
}
}   // namespace f4m_1422cae80

// @f4 0x1422caf10
namespace f4m_1422caf10 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee5b80[];
extern unsigned char DAT_142ee5b58[];
void FUN_142166f40(Object*, void*);
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);

void FUN_1422caf10(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ee5b80;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee5b58;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    FUN_1420be0d0(apArg2, value8);
}
}   // namespace f4m_1422caf10

// @f4 0x1422cafa0
namespace f4m_1422cafa0 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee56a0[];
extern unsigned char DAT_142ee5670[];
void FUN_142166f40(Object*, void*);
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);

void FUN_1422cafa0(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ee56a0;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee5670;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    FUN_1420be0d0(apArg2, value8);
}
}   // namespace f4m_1422cafa0
