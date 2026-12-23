// src/f4staging/f4blk_142190000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x14219a040
namespace f4m_14219a040 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};

}

class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    void Pick(Instances::FunctionBase* v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14219a040
void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::FunctionBase* v)
{
    Instances::FunctionBase* pValue = v;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
}
}   // namespace f4m_14219a040

// @f4 0x14219a090
namespace f4m_14219a090 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }

class Value
{
public:
    enum KindType { kNamespace = 9, kNamespaceObj = 11 };
    enum { kKindMask = 0x1f };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    KindType GetKind() const { return KindType(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();
    void Pick(Instances::fl::Namespace* v);

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

// src: PC_PDB_2019 0x14219a090
void Value::Pick(Instances::fl::Namespace* v)
{
    if (IsRefCounted())
        Release();
    Flags = (Flags & ~kKindMask) | kNamespaceObj;
    VU t;
    t.VObj[0] = v;
    value = t;
}

}}}
}   // namespace f4m_14219a090

// @f4 0x14219a0e0
namespace f4m_14219a0e0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};

class Function : public FunctionBase
{
};

class ThunkFunction : public FunctionBase
{
};
}

class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    void Pick(Instances::ThunkFunction* v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14219a0e0
void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::ThunkFunction* v)
{
    Instances::ThunkFunction* pValue = v;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
    Flags &= 0xffffffef;
    Flags |= 0xf;
    VU temp;
    temp.pObject = pValue;
    value = temp;
}
}   // namespace f4m_14219a0e0

// @f4 0x14219a1d0
namespace f4m_14219a1d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class fl_Object {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

class FunctionBase : public fl_Object {
public:
    void* Prototype;
};

} // namespace Instances

class Value {
public:
    struct VU {
        unsigned long long low;
        unsigned long long high;
    };

    unsigned long Flags;
    unsigned long unk04;
    unsigned long long Bonus;
    VU value;

    void PickUnsafe(Instances::FunctionBase* v);
};

// src: PC_PDB_2019 0x14219a1d0
void Value::PickUnsafe(Instances::FunctionBase* v)
{
    Flags = (Flags & ~0x11u) | 0xEu;
    VU tmp;
    tmp.low = (unsigned long long)v;
    value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14219a1d0

// @f4 0x14219a1f0
namespace f4m_14219a1f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class fl_Object {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

class FunctionBase : public fl_Object {
public:
    void* Prototype;
};

} // namespace Instances

class Value {
public:
    struct VU {
        unsigned long long low;
        unsigned long long high;
    };

    unsigned long Flags;
    unsigned long unk04;
    unsigned long long Bonus;
    VU value;

    void FUN_14219a1f0(Instances::FunctionBase* v);
};

// src: PC_PDB_2019 0x14219a1f0
void Value::FUN_14219a1f0(Instances::FunctionBase* v)
{
    Flags = (Flags & ~0x11u) | 0xEu;
    VU tmp;
    tmp.low = (unsigned long long)v;
    value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14219a1f0

// @f4 0x14219a210
namespace f4m_14219a210 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
class ThunkFunction;
}

class Value {
public:
    enum KindType {
        kThunkFunction = 11,
        kKindMask = 0x1f
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        struct VStr {
            void* _1;
            void* _2;
        };

        VU() {}
        VU(Instances::ThunkFunction* v) { VS._1 = v; }

        VStr VS;
        Instances::ThunkFunction* VThunkFunction;
    };

    void PickUnsafe(Instances::ThunkFunction* v);

    void SetKind(KindType kind) {
        Flags &= ~kKindMask;
        Flags |= kind;
    }

    unsigned long Flags;  // 00
    Extra Bonus;          // 08
    VU value;             // 10
};

// src: PC_PDB_2019 0x14219a210
void Value::PickUnsafe(Instances::ThunkFunction* v)
{
    SetKind(kThunkFunction);
    value = VU(v);
}

}
}
}
}   // namespace f4m_14219a210

// @f4 0x14219a230
namespace f4m_14219a230 {
struct VU {
    unsigned __int64 lo;
    unsigned __int64 hi;
};

struct Value {
    unsigned long Flags;
    unsigned __int64 unk08;
    VU value;
};

struct ThunkFunction;

struct Holder {
    unsigned __int64 unk00;
    unsigned __int64 field08;
    Holder() {}
};

// src: PC_PDB_2019 0x14219a230
void FUN_14219a230(Value* self, ThunkFunction* v)
{
    Holder h;
    VU src;
    src.lo = (unsigned __int64)v;
    src.hi = h.field08;
    self->Flags = (self->Flags & ~0x10u) | 0xFu;
    self->value = src;
}
}   // namespace f4m_14219a230

// @f4 0x14219a250
namespace f4m_14219a250 {
namespace Scaleform {
namespace GFx { namespace AS3 { class XMLParser { public: enum Kind { kNone }; }; } }
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH_POD {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    void Resize(size_t newSize);
    T* Data;
    size_t Size;
    SizePolicy Policy;
    void* pHeap;
};
template <class ArrayDataT>
class ArrayBase {
public:
    typedef GFx::AS3::XMLParser::Kind ValueType;
    ValueType Pop();
    ArrayDataT Data;
};
}

using namespace Scaleform;
typedef GFx::AS3::XMLParser::Kind XKind;
typedef ArrayDataDH<XKind, AllocatorDH_POD<XKind, 2>, ArrayDefaultPolicy> KindArrayData;

// src: PC_PDB_2019 0x14219a250
template <>
XKind ArrayBase<KindArrayData>::Pop() {
    XKind t = Data.Data[Data.Size - 1];
    Data.Resize(Data.Size - 1);
    return t;
}
}   // namespace f4m_14219a250

// @f4 0x14219a580
namespace f4m_14219a580 {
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
    virtual void vf8(void*, void*);
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* FUN_14219a580(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg1->vf8(apArg2, apArg3->m10);
    return apArg2;
}
}   // namespace f4m_14219a580

// @f4 0x14219a7a0
namespace f4m_14219a7a0 {
extern void FUN_14219cc50(uint64_t, uint64_t, uint64_t);

void FUN_14219a7a0(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_14219cc50((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_14219a7a0

// @f4 0x14219a800
namespace f4m_14219a800 {
extern void FUN_14219cdf0(uint64_t, uint64_t, uint64_t);

void FUN_14219a800(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_14219cdf0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_14219a800

// @f4 0x14219a880
namespace f4m_14219a880 {
extern void FUN_14219cac0(uint64_t, uint64_t, uint64_t);

void FUN_14219a880(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;
  int64_t value3;

  FUN_14219cac0((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] * 3 + -3) * 8);
  if (value2 != (int64_t *)0x0) {
    value3 = *argument2;
    *value2 = value3;
    value1 = (int *)(value3 + 0x18);
    *value1 = *value1 + 1;
    value2[1] = argument2[1];
    *(int *)(value2 + 2) = (int)argument2[2];
  }
  return;
}
}   // namespace f4m_14219a880

// @f4 0x14219a8e0
namespace f4m_14219a8e0 {
extern void FUN_14219cb80(uint64_t, uint64_t, uint64_t);

void FUN_14219a8e0(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_14219cb80((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_14219a8e0

// @f4 0x14219a940
namespace f4m_14219a940 {
extern void FUN_14219cd20(uint64_t, uint64_t, uint64_t);

void FUN_14219a940(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_14219cd20((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_14219a940

// @f4 0x14219a9a0
namespace f4m_14219a9a0 {
struct Object_14219a9a0 {
    uint32_t* data;        
    uint64_t count;        
    uint64_t capacity;     
    void* allocator;       
};

void FUN_14219c4e0(Object_14219a9a0* array, void* allocator, uint64_t newCapacity);

void FUN_14219a9a0(Object_14219a9a0* array, const uint32_t* value)
{
    uint64_t count = array->count;
    const uint32_t* valuePtr = value;
    void* allocator = array->allocator;
    uint64_t newCount = count + 1;

    if (newCount < count) {
        if (newCount < array->capacity / 2)
            FUN_14219c4e0(array, allocator, newCount);
    } else {
        if (newCount > array->capacity)
            FUN_14219c4e0(array, allocator, newCount + newCount / 4);
    }

    array->count = newCount;
    array->data[newCount - 1] = *valuePtr;
}
}   // namespace f4m_14219a9a0

// @f4 0x14219aa10
namespace f4m_14219aa10 {
extern void FUN_14219cc50(uint64_t, uint64_t, uint64_t);

void FUN_14219aa10(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_14219cc50((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_14219aa10

// @f4 0x14219aa70
namespace f4m_14219aa70 {
extern void FUN_14219cdf0(uint64_t, uint64_t, uint64_t);

void FUN_14219aa70(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_14219cdf0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_14219aa70

// @f4 0x14219aad0
namespace f4m_14219aad0 {
typedef uint64_t code_t(...);

struct ArrayData
{
    void *data;         // +0x0
    uint64_t size;      // +0x8
    uint64_t capacity;  // +0x10
    void *allocator;    // +0x18
};

void FUN_14219c040(int64_t *a1, int64_t *a2, int64_t);

void FUN_14219aad0(ArrayData *arr, uint64_t *value)
{
    uint64_t newSize = arr->size;
    uint64_t *item = value;
    void *allocator = arr->allocator;
    newSize++;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (newSize < arr->size)
    {
        if (newSize >= (arr->capacity >> 1)) goto done;
        FUN_14219c040((int64_t *)arr, (int64_t *)allocator, (int64_t)newSize);
    }
    else
    {
        if (newSize <= arr->capacity) goto done;
        uint64_t growSize = (newSize >> 2) + newSize;
        FUN_14219c040((int64_t *)arr, (int64_t *)allocator, (int64_t)growSize);
    }
done:
    arr->size = newSize;
    uint64_t *slot = (uint64_t *)((int64_t)arr->data + -0x10 + (int64_t)(newSize * 0x10));
    if (slot != (uint64_t *)0)
    {
        *slot = *item;
        slot[1] = item[1];
    }
    return;
}
}   // namespace f4m_14219aad0

// @f4 0x14219ab50
namespace f4m_14219ab50 {
// Scaleform array storage (SF_Array.h): appending one element.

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
    void Release() const;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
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
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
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

namespace GFx { namespace AS3 {
class Value;
namespace Impl {
template <class T1, class T2, class T3>
struct Triple
{
    T1 First;
    T2 Second;
    T3 Third;
};
} } }

// src: PC_PDB_2019 0x14219ab50
template void ArrayDataDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, AllocatorDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::PushBack(const GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>& val);

}
}   // namespace f4m_14219ab50

// @f4 0x14219abe0
namespace f4m_14219abe0 {
extern void FUN_14219cac0(uint64_t, uint64_t, uint64_t);

void FUN_14219abe0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;
  int64_t value3;

  FUN_14219cac0((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] * 3 + -3) * 8);
  if (value2 != (int64_t *)0x0) {
    value3 = *argument2;
    *value2 = value3;
    value1 = (int *)(value3 + 0x18);
    *value1 = *value1 + 1;
    value2[1] = argument2[1];
    *(int *)(value2 + 2) = (int)argument2[2];
  }
  return;
}
}   // namespace f4m_14219abe0

// @f4 0x14219ac40
namespace f4m_14219ac40 {
extern void FUN_14219cb80(uint64_t, uint64_t, uint64_t);

void FUN_14219ac40(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_14219cb80((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_14219ac40

// @f4 0x14219aca0
namespace f4m_14219aca0 {
extern void FUN_14219cd20(uint64_t, uint64_t, uint64_t);

void FUN_14219aca0(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_14219cd20((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_14219aca0

// @f4 0x14219ad00
namespace f4m_14219ad00 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace XMLParser { enum Kind {}; } } }

    template<class T, int SID>
    struct AllocatorDH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14219ad00
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<GFx::AS3::XMLParser::Kind, AllocatorDH_POD<GFx::AS3::XMLParser::Kind, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::XMLParser::Kind const& val);
}
}   // namespace f4m_14219ad00

// @f4 0x14219ad70
namespace f4m_14219ad70 {
struct Node_14219ad70 {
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
    uint64_t unk58;
    uint64_t unk60;
};

void FUN_1420c2820(void* state);
void FUN_1421613a0(void* context, void* source, void** item);

void FUN_14219ad70(Node_14219ad70* node, void* arg)
{
    void* current = (void*)node->unk00;

    if (current == (void*)node->unk40)
    {
        FUN_1420c2820((char*)node + 0x38);
    }
    else
    {
        void* local[2];
        local[1] = arg;
        void** item = &local[0];
        void* spare = (char*)node + 0x10;
        *(void**)spare = current;
        local[0] = spare;
        FUN_1421613a0((char*)node + 0x58, (void*)node->unk60, item);
    }

    node->unk00++;
}
}   // namespace f4m_14219ad70

// @f4 0x14219adc0
namespace f4m_14219adc0 {
struct Object_14219a9a0;

struct Object_14219adc0 {
    uint32_t* data;        
    uint64_t count;        
    uint64_t capacity;     
    void* allocator;       
};

struct Owner_14219adc0 {
    uint64_t unk00;        
    uint64_t unk08;        
    uint64_t unk10;        
    uint64_t unk18;        
    uint64_t unk20;        
    uint64_t unk28;        
    uint64_t unk30;        
    uint64_t unk38;        
    uint64_t unk40;        
    Object_14219adc0 array; 
};
void FUN_14219c4e0(Object_14219a9a0*,void*,uint64_t);

void FUN_14219adc0(Owner_14219adc0* owner, uint32_t value)
{
    Object_14219adc0* array = &owner->array;
    uint64_t count = array->count;
    void* allocator = array->allocator;
    uint64_t newCount = count + 1;
    if (newCount < count) {
        if (newCount < array->capacity / 2)
            FUN_14219c4e0((Object_14219a9a0*)array, allocator, newCount);
    } else {
        if (newCount > array->capacity)
            FUN_14219c4e0((Object_14219a9a0*)array, allocator, newCount + newCount / 4);
    }
    array->count = newCount;
    array->data[newCount - 1] = value;
}
}   // namespace f4m_14219adc0

// @f4 0x14219ae30
namespace f4m_14219ae30 {
struct Record_14219ae90;
void FUN_14207db50(Record_14219ae90*);

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value
{
public:
    struct VU_14219ae30
    {
        unsigned __int64 first;
        unsigned __int64 second;
    };

    // src: PC_PDB_2019 Scaleform::GFx::AS3::Value
    Value(const Value& other) throw()
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if ((int)(other.Flags & 0x1f) > 9)
            other.AddRef();
    }

    // src: PC_PDB_2019 0x1420b5ef0
    bool IsWeakRef() const
    {
        return ((Flags >> 9) & 1) != 0;
    }

    unsigned long Flags;
    void* Bonus;
    VU_14219ae30 value;

private:
    // src: PC_PDB_2019 0x14207da40
    void AddRef() const
    {
        if (IsWeakRef())
            FUN_14207db50((Record_14219ae90*)this);
        else
            AddRefInternal();
    }

    // src: PC_PDB_2019 0x14207dae0
    void AddRefInternal() const;
};

struct ValueStack_14219ae30
{
    char pad00[0x40];
    Value* pCurrent;

    void Push(const Value& v)
    {
        ++pCurrent;
        ::new(pCurrent) Value(v);
    }
};

struct VM_14219ae30
{
    char pad00[0x80];
    ValueStack_14219ae30* stack;
};

namespace Instances {

// src: PC_PDB_2019 Scaleform::GFx::AS3::Instances::FunctionBase
class FunctionBase
{
protected:
    void PushResult(Value& value) const;

private:
    char pad00[0x28];
    VM_14219ae30* vm;
};

// src: PC_PDB_2019 0x14219ae30
void FunctionBase::PushResult(Value& value) const
{
    vm->stack->Push(value);
}

}
}}}
}   // namespace f4m_14219ae30

// @f4 0x14219ae90
namespace f4m_14219ae90 {
struct Record_14219ae90 {
    uint32_t flags;             
    uint32_t unk04;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Recorder_14219ae90 {
    uint8_t unk00[0x40];        
    Record_14219ae90* writePos; 
};

void FUN_14207db50(Record_14219ae90* record);
void FUN_14207dae0(Record_14219ae90* record);

void FUN_14219ae90(Recorder_14219ae90* recorder, Record_14219ae90* record)
{
    ++recorder->writePos;
    Record_14219ae90* dest = recorder->writePos;
    if (dest == 0)
        return;

    dest->flags = record->flags;
    dest->unk08 = record->unk08;
    dest->unk10 = record->unk10;
    dest->unk18 = record->unk18;

    uint32_t flags = record->flags;
    int32_t kind = (int32_t)(flags & 0x1f);
    if (kind > 9) {
        uint8_t upper = (uint8_t)(flags >> 9);
        if (upper & 1)
            return FUN_14207db50(record);
        return FUN_14207dae0(record);
    }
}
}   // namespace f4m_14219ae90

// @f4 0x14219aee0
namespace f4m_14219aee0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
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
};


void FUN_14219aee0(Object* apArg1)
{
    apArg1->m10->vf10();
}
}   // namespace f4m_14219aee0

// @f4 0x14219aef0
namespace f4m_14219aef0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_14219aef0(uint64_t argument1,uint64_t argument2)
{
                     ((Callback3V)(*(uint64_t *)(*DAT_146577eb0 + 0x58)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_14219aef0

// @f4 0x14219af10
namespace f4m_14219af10 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219af10
typedef __int64 ptrdiff_t;
extern "C" size_t strlen(const char* text);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
}
namespace Scaleform {
class String
{
public:
    static UPInt __stdcall BernsteinHashFunction(const void* pdataIn, UPInt size, UPInt seed = 5381);
};
class StringDataPtr
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    void CheckExpand(void* pmemAddr);
private:
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
    Entry& E(UPInt index);
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
    };
     HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    HashsetCachedNodeEntry(const C& key, SPInt next);
    bool    IsEmpty() const            ;
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    SetCachedHash(UPInt hashValue)        ;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
};
namespace ClassTraits
{
    class Traits;
}
struct TypeInfo
{
    const char* GetName() const { return Name; }
    UInt32              Flags;
    UInt16              InstanceSize;
    UInt16              ClassMethodNum;
    UInt16              ClassMemberNum;
    const char*         Name;
};
struct ThunkInfo;
struct ClassInfo
{
    const TypeInfo*     Type;
    const char* GetName() const { return Type->GetName(); }
};
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
};
class NamespaceSetInfo
{
};
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
class Multiname
{
};
class StringView
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
namespace ClassTraits { namespace fl
{
    class Object : public Traits
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    struct ConstStringKey
    {
        const char *pChar;
        ConstStringKey(const char *pc)
        {
            pChar = pc;
        }
    };
    class ConstStringHashFn
    {
    public:
        size_t  operator()(const ConstStringKey& data) const
        {
            size_t  size = strlen(data.pChar);
            return String::BernsteinHashFunction(data.pChar, size);
        }
    };
    template <class U>
    class ConstStringHash : public Hash<ConstStringKey, U, ConstStringHashFn, AllocatorGH<ConstStringKey, Mem_Stat> > {};
    class GlobalObjectCPP : public GlobalObject
    {
    public:
        void RegisterClassInfoTable(const ClassInfo* table[]);
    private:
        ConstStringHash<const ClassInfo*> CIRegistrationHash;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void GlobalObjectCPP::RegisterClassInfoTable(const ClassInfo* table[])
    {
        for (unsigned i = 0; table[i] != 0; ++i)
            CIRegistrationHash.Add(table[i]->GetName(), table[i]);
    }
}}
}}}
}   // namespace f4m_14219af10

// @f4 0x14219afa0
namespace f4m_14219afa0 {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
    Pickable(T* p) : pV(p) {
        if (pV) {
            pV->AddRef();
        }
    }
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void ReleaseNode() throw();
    void Release() throw() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;
    ASString(ASStringNode* node) throw() : pNode(node) {
        ++pNode->RefCount;
    }
    ~ASString() throw() {
        pNode->Release();
    }
};

struct ASStringManager {
    ASStringNode* CreateConstStringNode(const char* pchar, unsigned __int64 length, unsigned long flags) throw();
};

namespace AS3 {

class StringManager {
public:
    char pad00[0x208];
    ASStringManager* pASStringManager;
};

class AbsoluteIndex {
public:
    __int64 Index;
    explicit AbsoluteIndex(__int64 idx) : Index(idx) {}
};

class SlotInfo {
public:
    enum BindingType {
        BT_Unknown = 0,
        BT_Object = 4
    };
};

struct ClassInfo {
    char pad[0x40];
};

struct ThunkInfo {
    void* Method;
    void* ResultType;
    const char* Name;
    const char* NamespaceName;
    unsigned __int64 ArgInfo1;
    unsigned __int64 ArgInfo2;
};

namespace ClassTraits {
class Traits;
}

namespace Instances {
namespace fl {

class Namespace {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;
    void AddRef() const {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
};

} // namespace fl
} // namespace Instances

class VM {
public:
    char pad00[0x10];
    StringManager* pStringManager;
    char pad18[0x1a8 - 0x18];
    const Instances::fl::Namespace* PublicNamespace;
    char pad1b0[0x1d8 - 0x1b0];
    const ClassTraits::Traits* TraitsObject;

    StringManager& GetStringManager() const { return *pStringManager; }
    const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
    const ClassTraits::Traits* GetClassTraitsObject() const { return TraitsObject; }
};

class Traits {
public:
    char pad00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }

protected:
    void AddSlotCPP(
        const ASString& name,
        Pickable<const Instances::fl::Namespace> ns,
        const ClassTraits::Traits* tr,
        SlotInfo::BindingType bt,
        AbsoluteIndex idx,
        bool isConst) throw();

    void Add2VT(const ClassInfo& ci, const ThunkInfo& func) throw();
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
};

class CTraits : public Traits {
};

class Function : public CTraits {
private:
    void RegisterSlots();
};

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebde80;
extern const Scaleform::GFx::AS3::ThunkInfo DAT_143869780[3];
}

// src: PC_PDB_2019 0x14219afa0
void Scaleform::GFx::AS3::InstanceTraits::Function::RegisterSlots()
{
    const ClassTraits::Traits* tr = GetVM().GetClassTraitsObject();
    Pickable<const Instances::fl::Namespace> ns(&GetVM().GetPublicNamespace());
    AddSlotCPP(
        ASString(GetVM().GetStringManager().pASStringManager->CreateConstStringNode("prototype", 9, 0)),
        ns,
        tr,
        SlotInfo::BT_Object,
        AbsoluteIndex(0x40),
        false);

    for (unsigned __int64 i = 0; i < 3; ++i) {
        Add2VT(DAT_142ebde80, DAT_143869780[i]);
    }
}
}   // namespace f4m_14219afa0
