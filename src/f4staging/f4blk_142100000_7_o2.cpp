// src/f4staging/f4blk_142100000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <atomic>

// @f4 0x1421071d0
namespace f4m_1421071d0 {
extern "C" void FUN_1421e3eb0();
extern "C" void* DAT_146577eb0;

struct RefCounted_1421071d0 {
    int32_t refCount;
};

extern "C" void FUN_1421071d0(RefCounted_1421071d0* self)
{
    if (--self->refCount <= 0) {
        FUN_1421e3eb0();
        void** obj = reinterpret_cast<void**>(DAT_146577eb0);
        void** vtable = reinterpret_cast<void**>(*obj);
        typedef void (*ReleaseFn)(void*, void*);
        ReleaseFn fn = reinterpret_cast<ReleaseFn>(vtable[0xC]);
        fn(obj, self);
    }
}
}   // namespace f4m_1421071d0

// @f4 0x142107210
namespace f4m_142107210 {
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
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual __int64 s59();
};

void FUN_14210ebf0(__int64);
void FUN_14210ec90(__int64);

void FUN_142107210(__int64 a0, __int64 a1)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    __int64 v1050;
    __int64 t1;
    __int64 t3;
    t1 = (__int64)((__int64)&*(int*)((char*)((__int64)(a0)) + 8));
    t3 = (__int64)_InterlockedDecrement((long*)(t1));
    v1003 = (__int64)((__int64)(a0));
    if (t3 == (__int64)0) {
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
        v1005 = (__int64)(*(__int64*)((char*)(v1004)));
        v1010 = (__int64)((vc0*)(v1004))->s59();
        v1019 = (__int64)(v1010);
        if (v1010 != (__int64)0) {
            v1020 = (__int64)(v1010);
            FUN_14210ebf0((__int64)(v1020));
        }
        v1034 = (__int64)(*(__int64*)((char*)(v1003)));
        v1035 = (unsigned int)((int)1);
        v1036 = (__int64)(v1003);
        ((void (*)(__int64, int))(*(__int64*)((char*)(v1034))))((__int64)(v1036), (int)((int)(v1035)));
        if (v1019 != (__int64)0) {
            v1050 = (__int64)(v1019);
            FUN_14210ec90((__int64)(v1050));
        }
    }
    return;
}
}   // namespace f4m_142107210

// @f4 0x1421074b0
namespace f4m_1421074b0 {
struct Scaleform__GFx__Resource
{
};

struct Scaleform__GFx__MovieImpl__FontDesc
{
    Scaleform__GFx__Resource* first;
    Scaleform__GFx__Resource* second;
};

struct Scaleform__ArrayDataBase_FontDesc
{
    Scaleform__GFx__MovieImpl__FontDesc* data;
    size_t size;
};

struct Scaleform__ArrayBase_FontDesc
{
    Scaleform__ArrayDataBase_FontDesc Data;

    void RemoveAt(size_t index);
};

extern void FUN_1421086b0(Scaleform__ArrayDataBase_FontDesc* data, const void* heapAddress, size_t newSize);
extern void FUN_142128e20(Scaleform__GFx__Resource* resource);
extern "C" void FUN_142936d6e(void* destination, const void* source, size_t count);

// src: PC_PDB_2019 0x1421074b0
void Scaleform__ArrayBase_FontDesc::RemoveAt(size_t index)
{
    if (Data.size == 1)
    {
        FUN_1421086b0(&Data, this, 0);
        return;
    }

    Scaleform__GFx__MovieImpl__FontDesc* elements = Data.data;
    size_t byteIndex = index << 4;
    Scaleform__GFx__Resource* resource = *(Scaleform__GFx__Resource**)((uint8_t*)elements + byteIndex + 8);
    if (resource)
        FUN_142128e20(resource);
    resource = *(Scaleform__GFx__Resource**)((uint8_t*)elements + byteIndex);
    if (resource)
        FUN_142128e20(resource);

    Scaleform__GFx__MovieImpl__FontDesc* destination = (Scaleform__GFx__MovieImpl__FontDesc*)((uint8_t*)Data.data + byteIndex);
    Scaleform__GFx__MovieImpl__FontDesc* source = destination + 1;
    size_t count = Data.size - index - 1;
    FUN_142936d6e(destination, source, count * sizeof(Scaleform__GFx__MovieImpl__FontDesc));
    --Data.size;
}
}   // namespace f4m_1421074b0

// @f4 0x142107550
namespace f4m_142107550 {
void* FUN_142936d6e(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const throw();
    int RefCount;
};

namespace Render { namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}}

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

namespace GFx { namespace MovieImpl {
struct IndirectTransPair
{
    Render::ContextImpl::Entry* pEntry;
    RefCountNTSImpl* pB;
    RefCountNTSImpl* pC;
    uint64_t pad;
    ~IndirectTransPair()
    {
        if (pC) pC->Release();
        if (pB) pB->Release();
        if (pEntry) pEntry->Release();
    }
};
}}

template<class T, class A, class P>
struct ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {};

template<class D>
struct ArrayBase
{
public:
    typedef GFx::MovieImpl::IndirectTransPair T;
    void FUN_142107550(uint64_t index);
    D Data;
};

template<class D>
void ArrayBase<D>::FUN_142107550(uint64_t index)
{
    if (Data.Size == 1)
    {
        Data.ResizeNoConstruct(this, 0);
    }
    else
    {
        Data.Data[index].~T();
        FUN_142936d6e(Data.Data + index, Data.Data + index + 1, (Data.Size - index - 1) * sizeof(T));
        --Data.Size;
    }
}

// src: PC_PDB_2019 0x142107550
template struct ArrayBase<ArrayData<GFx::MovieImpl::IndirectTransPair, AllocatorLH<GFx::MovieImpl::IndirectTransPair, 2>, ArrayDefaultPolicy> >;

}
}   // namespace f4m_142107550

// @f4 0x142107600
namespace f4m_142107600 {
// RemoveAt for the MovieImpl LevelInfo array.

namespace Scaleform {

struct RefCountNTSImpl {
    void Release() const;
};

namespace GFx {
namespace MovieImpl {
struct LevelInfo {
    void* unk0;
    RefCountNTSImpl* ref;
};
}
}

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorLH {};

template <class T, class A, class P>
struct ArrayDataBase {
    T* data;
    unsigned __int64 size;
    void ResizeNoConstruct(const void*, unsigned __int64);
};

}

extern "C" void* memmove(void*, const void*, unsigned __int64);

typedef Scaleform::ArrayDataBase<
    Scaleform::GFx::MovieImpl::LevelInfo,
    Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>,
    Scaleform::ArrayDefaultPolicy> LevelInfoArray;

void FUN_142107600(LevelInfoArray* self, unsigned __int64 index)
{
    if (self->size == 1)
    {
        self->ResizeNoConstruct(self, 0);
    }
    else
    {
        Scaleform::GFx::MovieImpl::LevelInfo* element = self->data + index;
        if (element->ref)
            element->ref->Release();

        Scaleform::GFx::MovieImpl::LevelInfo* dst = self->data + index;
        memmove(dst, dst + 1,
                (self->size - index - 1) * sizeof(Scaleform::GFx::MovieImpl::LevelInfo));
        --self->size;
    }
}
}   // namespace f4m_142107600

// @f4 0x142107680
namespace f4m_142107680 {
// permuter: matched under flags: /O2 /GS /MD /GR
extern "C" void* memmove(void* destination, const void* source, unsigned long long count);

namespace Scaleform {
namespace GFx {

struct Resource {
    void Release();
};

namespace MovieImpl {

struct MDKillListEntry {
    void* field0;
    Resource* resource;
};

} // namespace MovieImpl
} // namespace GFx

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorGH {};

template <class T, class A, class P>
struct ArrayDataBase {
    typedef T value_type;

    T* data;
    unsigned __int64 size;

    void ResizeNoConstruct(const void* p, unsigned __int64 n);
};

} // namespace Scaleform

typedef Scaleform::ArrayDataBase<
    Scaleform::GFx::MovieImpl::MDKillListEntry,
    Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327u>,
    Scaleform::ArrayDefaultPolicy> ArrayData;

void FUN_142107680(ArrayData* self, unsigned __int64 index)
{
    if (self->size == 1)
    {
        self->ResizeNoConstruct(self, 0);
        return;
    }

    auto* entry = &self->data[index];
    if (entry->resource)
        entry->resource->Release();

    memmove(&self->data[index], &self->data[index + 1],
            (self->size - index - 1) * sizeof(ArrayData::value_type));
    --self->size;
}
}   // namespace f4m_142107680

// @f4 0x142107700
namespace f4m_142107700 {
extern "C" void* memmove(void* dst, const void* src, size_t count);

struct DummyArray {
    void* data;
    uint64_t size;
};

void FUN_14210ec90(void* object);
void FUN_1421088e0(void* self, const void* oldData, uint64_t newSize);

void FUN_142107700(DummyArray* a, uint64_t index)
{
    if (a->size == 1)
    {
        FUN_1421088e0(a, a, 0);
        return;
    }
    void* element = ((void**)a->data)[index];
    if (element)
        FUN_14210ec90(element);
    memmove(&((void**)a->data)[index], &((void**)a->data)[index + 1],
            (a->size - index - 1) * sizeof(void*));
    --a->size;
}
}   // namespace f4m_142107700

// @f4 0x142107770
namespace f4m_142107770 {
struct Element_142107770;
void FUN_142108a40(void* array, void* arrayAgain, uint64_t flag);
void* FUN_142936d6e(void* destination, const void* source, size_t size);   // CRT memmove
void FUN_14210ecb0(Element_142107770* element);

struct PointerArray_142107770
{
    Element_142107770** data;   // 0x00
    uint64_t size;              // 0x08

    void FUN_142107770(uint64_t index);
};

void PointerArray_142107770::FUN_142107770(uint64_t index)
{
    if (size == 1)
    {
        FUN_142108a40(this, this, 0);
        return;
    }
    if (data[index])
        FUN_14210ecb0(data[index]);
    FUN_142936d6e(&data[index], &data[index + 1], (size - index) * sizeof(void*) - sizeof(void*));
    --size;
}
}   // namespace f4m_142107770

// @f4 0x142107910
namespace f4m_142107910 {
void FUN_142108a40(__int64, __int64, int);
void FUN_14210ecb0(__int64);
void FUN_1421ceb60(__int64, __int64, int);
void FUN_1421e7bf0(__int64);
void FUN_142936d6e(__int64, __int64, __int64);

void FUN_142107910(__int64 obj, __int64 value)
{
    __int64 value2;
    __int64 index;
    __int64 ptr;
    __int64 cursor;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    value2 = *(__int64*)((char*)obj + 0x2908);
    index = 0;
    if (value2 != 0) {
        ptr = obj + 10496;
        cursor = *(__int64*)ptr;
        again:
        if (*(__int64*)cursor != value) {
            ++index;
            cursor += 8;
            if ((unsigned __int64)index < (unsigned __int64)value2) goto again;
            return;
        }
        FUN_1421ceb60(*(__int64*)((char*)obj + 0x98), index, 1);
        FUN_1421e7bf0(value);
        if (*(__int64*)((char*)ptr + 8) == 1) {
            FUN_142108a40(ptr, ptr, 0);
            return;
        }
        value3 = *(__int64*)((char*)*(__int64*)ptr + index * 8);
        if (value3 != 0) {
            FUN_14210ecb0(value3);
        }
        value4 = *(__int64*)ptr;
        value5 = *(__int64*)((char*)ptr + 8);
        value6 = value4 + (index << 3);
        FUN_142936d6e(value6, value6 + 8, ((value5 - index) << 3) + -8);
        *(__int64*)((char*)ptr + 8) -= (__int64)1;
    }
}
}   // namespace f4m_142107910

// @f4 0x1421079f0
namespace f4m_1421079f0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class DisplayObject;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421079f0
template <>
void ArrayDataBase<Scaleform::GFx::DisplayObject*, AllocatorDH<Scaleform::GFx::DisplayObject*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::GFx::DisplayObject*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::DisplayObject**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::DisplayObject*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::DisplayObject**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::DisplayObject*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421079f0

// @f4 0x142107aa0
namespace f4m_142107aa0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDef;

class FontResource;

class MovieImpl
{
public:
    struct FontDesc
    {
        Scaleform::Ptr<Scaleform::GFx::MovieDef> pMovieDef;
        Scaleform::Ptr<Scaleform::GFx::FontResource> pFont;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107aa0
template <>
void ArrayDataBase<Scaleform::GFx::MovieImpl::FontDesc, AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::MovieImpl::FontDesc*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::MovieImpl::FontDesc) * newCapacity);
        } else {
            Data = (Scaleform::GFx::MovieImpl::FontDesc*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::MovieImpl::FontDesc) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142107aa0

// @f4 0x142107b40
namespace f4m_142107b40 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace Render {
class TreeNode;
}
}

namespace Scaleform {
namespace GFx {
class DisplayObjectBase;

class DisplayObjContainer;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
namespace GFx {
class MovieImpl
{
public:
    struct IndirectTransPair
    {
        Scaleform::Ptr<Scaleform::Render::TreeNode> TransformParent;
        Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase> Obj;
        Scaleform::Ptr<Scaleform::GFx::DisplayObjContainer> OriginalParent;
        int OrigParentDepth;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107b40
template <>
void ArrayDataBase<Scaleform::GFx::MovieImpl::IndirectTransPair, AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::MovieImpl::IndirectTransPair*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::MovieImpl::IndirectTransPair) * newCapacity);
        } else {
            Data = (Scaleform::GFx::MovieImpl::IndirectTransPair*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::MovieImpl::IndirectTransPair) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142107b40

// @f4 0x142107be0
namespace f4m_142107be0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;

class MovieImpl
{
public:
    struct MDKillListEntry
    {
        unsigned __int64 KillFrameId;
        Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pMovieDef;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107be0
template <>
void ArrayDataBase<Scaleform::GFx::MovieImpl::MDKillListEntry, AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::MovieImpl::MDKillListEntry*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::MovieImpl::MDKillListEntry) * newCapacity);
        } else {
            Data = (Scaleform::GFx::MovieImpl::MDKillListEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::MovieImpl::MDKillListEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142107be0

// @f4 0x142107c80
namespace f4m_142107c80 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class ASIntervalTimerIntf;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107c80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142107c80

// @f4 0x142107d20
namespace f4m_142107d20 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class InteractiveObject;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107d20
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142107d20

// @f4 0x142107dc0
namespace f4m_142107dc0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class InteractiveObject;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x142107dc0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142107dc0

// @f4 0x142107e60
namespace f4m_142107e60 {
struct MemoryManagerVtbl_142107e60;

struct MemoryManager_142107e60
{
    MemoryManagerVtbl_142107e60* vtbl;
};

struct MemoryManagerVtbl_142107e60
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_142107e60* self, void* block);
};

struct RefCountedBlock_142107e60
{
    int32_t refCount;
};

struct SharedHandle_142107e60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RefCountedBlock_142107e60* block;
};

extern MemoryManager_142107e60* DAT_146577eb0;

void FUN_142107e60(SharedHandle_142107e60* handle)
{
    RefCountedBlock_142107e60* block = handle->block;
    if (block != 0 && --block->refCount == 0)
    {
        DAT_146577eb0->vtbl->unk60(DAT_146577eb0, block);
        handle->block = 0;
    }
    else
    {
        handle->block = 0;
    }
}
}   // namespace f4m_142107e60

// @f4 0x142107eb0
namespace f4m_142107eb0 {
namespace Scaleform { struct AtomicInt { volatile int Value; void operator++(int) { Value++; } }; struct RefCountImplCore { void* vtbl; AtomicInt RefCount; }; }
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
    virtual void s12(__int64);
};
struct vc1 {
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
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual unsigned int s46(__int64, __int64);
};
struct vc2 {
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
    virtual void s12(__int64);
};
struct vc3 {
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
    virtual void s12(__int64);
};

extern unsigned char DAT_146577eb0[];
bool FUN_1420b53d0(__int64);
__declspec(noalias) void FUN_142109300(__int64, int, int, int);
void FUN_14210ecb0(__int64);

void FUN_142107eb0(__int64 a0, __int64 a1)
{
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    unsigned int v1021;
    __int64 v1022;
    __int64 v1036;
    ;
    unsigned char v1008; unsigned int v1008s;
    __int64 v1051;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    unsigned int v1068;
    unsigned int v1069;
    __int64 v1070;
    __int64 v1084;
    unsigned char v1089;
    unsigned int v1098;
    __int64 v1099;
    struct { unsigned int rz_v; } v1100;
    __int64 v1101;
    unsigned int v1102;
    unsigned int v1103;
    struct { unsigned int rz_v; } v1104;
    unsigned int v1105;
    struct { unsigned int rz_v; } v1106;
    unsigned int v1107;
    struct { unsigned int rz_v; } v1108;
    __int64 v1109;
    __int64 v1110;
    __int64 v1115;
    unsigned int v1124;
    unsigned int v1125;
    unsigned int v1126;
    unsigned int v1127;
    __int64 v1128;
    __int64 v1142;
    __int64 v1143;
    __int64 v1157;
    __int64 v1158;
    __int64 v1159;
    __int64 v1173;
    __int64 t2;
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(a1));
    v1012 = (__int64)((__int64)(a0));
    if ((unsigned int)*(int*)((char*)((__int64)(a0)) + 12112) > (unsigned int)(v1010)) {
        do {
            v1013 = (__int64)(v1010) * 3;
            v1014 = (__int64)(v1012 + (__int64)10616);
            t2 = (__int64)(v1010 << (int)1);
            v1015 = (unsigned int)((unsigned int)0);
            v1016 = (__int64)(v1013 << (unsigned char)5);
            v1017 = (__int64)(v1014 + v1016);
            v1018 = (__int64)(*(__int64*)((char*)(v1017)));
            if (v1018 != (__int64)0) {
                v1019 = (__int64)(*(__int64*)((char*)(v1018) + 8));
                if (v1019 != (__int64)0) {
                    v1015 = (__int64)(((__int64)(*(__int64*)((char*)(v1018) + 8))));
                    v1020 = (unsigned int)(*(int*)((char*)(v1019) + 8));
                    if (v1020 == (unsigned int)0) {
                        v1015 = (unsigned int)((unsigned int)0);
                        goto L142107f4b;
                    }
                    v1021 = (unsigned int)(v1020 + (unsigned int)1);
                    v1022 = (__int64)(v1015);
                    *(int*)((char*)(v1015) + 8) = (int)(v1021);
                    ((Scaleform::RefCountImplCore*)(v1015))->RefCount++;
                    FUN_14210ecb0((__int64)(v1022));
                    goto L142107f4b;
                }
                *(int*)((char*)(v1018)) -= (int)1;
                if ((int)*(int*)((char*)(v1018)) == (int)0) {
                    v1036 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                    ;
                    ((vc0*)(v1036))->s12((__int64)(v1018));
                }
                *(__int64*)((char*)(v1017)) = (__int64)(v1015);
            }
            L142107f4b:;
            v1008 = (unsigned char)(v1015 == v1011);
            if (v1015 != (__int64)0) {
                v1051 = (__int64)(v1015);
                FUN_14210ecb0((__int64)(v1051));
            }
            if ((unsigned char)(v1008) != (unsigned char)0) {
                v1065 = (__int64)(*(__int64*)((char*)(v1017)));
                v1066 = (unsigned int)((unsigned int)0);
                if (v1065 != (__int64)0) {
                    v1067 = (__int64)(*(__int64*)((char*)(v1065) + 8));
                    if (v1067 != (__int64)0) {
                        v1066 = (__int64)(((__int64)(*(__int64*)((char*)(v1065) + 8))));
                        v1068 = (unsigned int)(*(int*)((char*)(v1067) + 8));
                        if (v1068 == (unsigned int)0) {
                            v1066 = (unsigned int)((unsigned int)0);
                            goto L142108054;
                        }
                        v1069 = (unsigned int)(v1068 + (unsigned int)1);
                        v1070 = (__int64)(v1066);
                        *(int*)((char*)(v1066) + 8) = (int)(v1069);
                        ((Scaleform::RefCountImplCore*)(v1066))->RefCount++;
                        FUN_14210ecb0((__int64)(v1070));
                        v1084 = (__int64)(v1012);
                        v1089 = (unsigned char)FUN_1420b53d0((__int64)(v1084));
                        if (v1089 != (unsigned char)0) goto L142108054;
                        v1098 = (unsigned int)((unsigned int)0);
                        v1099 = (__int64)(v1012 + (__int64)12117);
                        v1100.rz_v = (unsigned int)(v1098 + (unsigned int)1);
                        v1101 = (unsigned int)(v1098 + (unsigned int)4);
                        do {
                            v1102 = (unsigned int)(*(unsigned char*)((char*)(v1099) - 1));
                            if (v1102 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1100.rz_v);
                            }
                            v1103 = (unsigned int)(*(unsigned char*)((char*)(v1099)));
                            v1104.rz_v = (unsigned int)(v1100.rz_v + v1100.rz_v);
                            if (v1103 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1104.rz_v);
                            }
                            v1105 = (unsigned int)(*(unsigned char*)((char*)(v1099) + 1));
                            v1106.rz_v = (unsigned int)(v1104.rz_v + v1104.rz_v);
                            if (v1105 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1106.rz_v);
                            }
                            v1107 = (unsigned int)(*(unsigned char*)((char*)(v1099) + 2));
                            v1108.rz_v = (unsigned int)(v1106.rz_v + v1106.rz_v);
                            if (v1107 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1108.rz_v);
                            }
                            v1100.rz_v = (unsigned int)(v1108.rz_v + v1108.rz_v);
                            v1099 = (__int64)(v1099 + (__int64)4);
                            v1101 = (__int64)(v1101 - (__int64)1);
                        } while (v1101 != (__int64)0);
                        v1109 = (__int64)(*(__int64*)((char*)(v1012)));
                        v1110 = (__int64)(v1012);
                        v1115 = (__int64)((vc1*)(v1110))->s46((__int64)(v1099), (__int64)(v1101));
                        v1124 = (unsigned int)((unsigned int)(v1115));
                        v1008s = (unsigned int)((unsigned int)0);
                        if (v1098 == (unsigned int)0) goto L142108054;
                        do {
                            if (v1008s >= v1124) goto L142108054;
                            v1125 = (unsigned int)((int)2);
                            v1126 = (unsigned int)(v1008s);
                            v1127 = (unsigned int)((unsigned int)0);
                            v1128 = (__int64)(v1012);
                            FUN_142109300((__int64)(v1128), (int)((int)(v1127)), (int)((int)(v1126)), (int)((int)(v1125)));
                            v1008s = (unsigned int)(v1008s + (unsigned int)1);
                            v1098 = (unsigned int)(v1098 >> (int)1);
                        } while (v1098 != (unsigned int)0);
                        goto L142108054;
                    }
                    *(int*)((char*)(v1065)) -= (int)1;
                    if ((int)*(int*)((char*)(v1065)) == (int)0) {
                        v1142 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                        v1143 = (__int64)(*(__int64*)((char*)(v1142)));
                        ((vc2*)(v1142))->s12((__int64)(v1065));
                    }
                    *(__int64*)((char*)(v1017)) = (__int64)(v1066);
                }
                L142108054:;
                v1157 = (__int64)(*(__int64*)((char*)(v1017)));
                if (v1157 != (__int64)0) {
                    *(int*)((char*)(v1157)) -= (int)1;
                    if ((int)*(int*)((char*)(v1157)) == (int)0) {
                        v1158 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                        v1159 = (__int64)(*(__int64*)((char*)(v1158)));
                        ((vc3*)(v1158))->s12((__int64)(v1157));
                    }
                }
                *(__int64*)((char*)(v1017)) = (__int64)((__int64)0);
                if (v1066 != (__int64)0) {
                    v1173 = (__int64)(v1066);
                    FUN_14210ecb0((__int64)(v1173));
                }
            }
            v1010++;
        } while ((unsigned int)(v1010) < (unsigned int)*(int*)((char*)(v1012) + 12112));
    }
    return;
}
}   // namespace f4m_142107eb0
