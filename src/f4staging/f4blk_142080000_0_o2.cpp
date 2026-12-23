// src/f4staging/f4blk_142080000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <string.h>

// @f4 0x142080150
namespace f4m_142080150 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x14];
    Object2* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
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
    virtual void vf10(int, void*);
};


void FUN_142080150(Object* apArg1)
{
    int tmp;
    Object2* value = apArg1->m80;
    int value2 = apArg1->m68;
    tmp = 0x151;
    value->m30->vf10(value2, &tmp);
}
}   // namespace f4m_142080150

// @f4 0x1420801d0
namespace f4m_1420801d0 {
namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
struct AllocInfo;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

namespace Alg {
template <class T> inline T Max(const T a, const T b) { return (a < b) ? b : a; }
}

namespace GFx { namespace AS3 {

class Value
{
public:
    char data[0x20];
};

class VRFBase
{
public:
    char pad00[0x10];
};

class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
        UInt16 CurrPos;
        UInt16 PageSize;
        UInt16 ReservedNum;
        Value* pCurrent;
        Page* pNext;
        Page* pPrev;
        Value Values[1];
    };

private:
    Page* AllocPage(UInt16 pageSize);

public:
    UInt16 MaxReservedPageSize;
    UInt16 MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

}}
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 0x1420801d0
ValueRegisterFile::Page* ValueRegisterFile::AllocPage(UInt16 pageSize)
{
    if (pageSize > MaxAllocatedPageSize)
        MaxAllocatedPageSize = ((pageSize + 64) / 64) * 64;
    else
        MaxAllocatedPageSize = Alg::Max<UInt16>(64, MaxAllocatedPageSize);
    const UInt16 size = MaxAllocatedPageSize;
    Page* page = (Page*)DAT_146577eb0->AllocAutoHeap(this, sizeof(Page) + sizeof(Value) * (size - 1) + sizeof(UInt16) * size);
    page->PageSize = size;
    page->ReservedNum = 0;
    page->CurrPos = 0;
    page->pCurrent = 0;
    return page;
}

}}}
}   // namespace f4m_1420801d0

// @f4 0x142080250
namespace f4m_142080250 {
namespace Scaleform
{
    class AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void* AllocAutoHeap(const void* apAddress, size_t auiSize, const AllocInfo* apInfo);
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                uint32_t Flags;
                void* Bonus;
                void* value[2];
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pReserved;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page
                {
                    unsigned short ReservationNum;
                    unsigned short PageSize;
                    Value* pFirst;
                    Value* pCurrent;
                    Page* pNext;
                    Page* pPrev;
                    Value Values[1];
                };

                Page* pCurrentPage;
                Page* pReserved;

            private:
                Page* AllocPage(unsigned short pageSize);
            };
        }
    }
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142080250
ValueStack::Page* ValueStack::AllocPage(unsigned short pageSize)
{
    unsigned short size = 64;
    if (size < pageSize)
        size = pageSize;
    Page* page = static_cast<Page*>(DAT_146577eb0->AllocAutoHeap(this, sizeof(Page) + sizeof(Value) * (size - 1), 0));
    page->PageSize = size;
    page->ReservationNum = 0;
    return page;
}
}   // namespace f4m_142080250

// @f4 0x142080360
namespace f4m_142080360 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace GFx { namespace AS3 { namespace Abc
    {
        class MethodBodyInfo
        {
        public:
            class ExceptionInfo
            {
            public:
                unsigned long from;
                unsigned long to;
                unsigned long target;
                unsigned long exc_type_ind;
                unsigned long var_name_ind;
            };
        };
    } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void ConstructArray(void* p, UPInt count, const T* source)
        {
            memcpy(p, source, count * sizeof(T));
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
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142080360
        void Append(const T other[], UPInt count)
        {
            if (count)
            {
                UPInt size = this->Size;
                BaseType::ResizeNoConstruct(this, size + count);
                Allocator::ConstructArray(this->Data + size, count, other);
            }
        }
    };

    typedef GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo ExceptionInfo;
    template void ArrayData<ExceptionInfo, AllocatorLH_POD<ExceptionInfo, 338>, ArrayDefaultPolicy>::Append(const ExceptionInfo other[], UPInt count);
}
}   // namespace f4m_142080360

// @f4 0x142080400
namespace f4m_142080400 {
extern void FUN_1420868a0(uint64_t, uint64_t, uint64_t);
extern void FUN_1420cc130(uint64_t, uint64_t, uint64_t);

void FUN_142080400(int64_t *argument1,uint64_t argument2,int64_t argument3)
{
  int64_t value1;

  if (argument3 != 0) {
    value1 = argument1[1];
    FUN_1420cc130((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument3 + value1));
    FUN_1420868a0((uint64_t)(value1 * 0x20 + *argument1), (uint64_t)(argument3), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_142080400

// @f4 0x142080500
namespace f4m_142080500 {
extern void FUN_1420868a0(uint64_t, uint64_t, uint64_t);
extern void FUN_1420cbf50(uint64_t, uint64_t, uint64_t);

void FUN_142080500(int64_t *argument1,uint64_t argument2,int64_t argument3)
{
  int64_t value1;

  if (argument3 != 0) {
    value1 = argument1[1];
    FUN_1420cbf50((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument3 + value1));
    FUN_1420868a0((uint64_t)(value1 * 0x20 + *argument1), (uint64_t)(argument3), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_142080500

// @f4 0x142080610
namespace f4m_142080610 {
struct Object_142080610 {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
};

Object_142080610* FUN_142080610(Object_142080610* matrix, float scaleRow0, float scaleRow1)
{
    matrix->m00 *= scaleRow0;
    matrix->m01 *= scaleRow0;
    matrix->m02 *= scaleRow0;
    matrix->m03 *= scaleRow0;
    matrix->m10 *= scaleRow1;
    matrix->m11 *= scaleRow1;
    matrix->m12 *= scaleRow1;
    matrix->m13 *= scaleRow1;
    return matrix;
}
}   // namespace f4m_142080610

// @f4 0x142080680
namespace f4m_142080680 {
int64_t FUN_142080680(int64_t argument1,float argument2,float argument3)
{
  *(float *)(argument1 + 0xc) = argument2 + *(float *)(argument1 + 0xc);
  *(float *)(argument1 + 0x1c) = argument3 + *(float *)(argument1 + 0x1c);
  return argument1;
}
}   // namespace f4m_142080680

// @f4 0x1420806a0
namespace f4m_1420806a0 {
// src: PC_PDB_2019 0x1420806a0
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Class {
public:
    virtual class Scaleform::GFx::AS3::Class & ApplyTypeArgs(unsigned int, class Scaleform::GFx::AS3::Value const *);
};
}
}
}

class Scaleform::GFx::AS3::Class & Scaleform::GFx::AS3::Class::ApplyTypeArgs(unsigned int, class Scaleform::GFx::AS3::Value const *)
{
    return *this;
}
}   // namespace f4m_1420806a0

// @f4 0x1420806b0
namespace f4m_1420806b0 {
struct RefCounted_142084670;

struct Object_1420806b0 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint32_t flags;     
};

struct ItemArray_1420806b0 {
    Object_1420806b0** items;   
    uint64_t count;             
};

struct Container_1420806b0 {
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
    ItemArray_1420806b0 array;  
};

void FUN_1420cbbf0(ItemArray_1420806b0* array, ItemArray_1420806b0* array2, uint64_t minCount);
void FUN_1420c6790(RefCounted_142084670*);

void FUN_1420806b0(Container_1420806b0* container, Object_1420806b0* object)
{
    if (object != 0) {
        object->flags = (object->flags + 1) & 0x8fbfffff;
    }

    uint64_t minCount = container->array.count + 1;
    ItemArray_1420806b0* array = &container->array;
    FUN_1420cbbf0(array, array, minCount);

    Object_1420806b0** slot = &array->items[array->count - 1];
    if (slot != 0) {
        *slot = object;
        if (object != 0) {
            object->flags = (object->flags + 1) & 0x8fbfffff;
        }
    }

    if (object != 0 && (reinterpret_cast<uintptr_t>(object) & 1) == 0) {
        uint32_t flags = object->flags;
        if ((flags & 0x3fffff) != 0) {
            object->flags = flags - 1;
            FUN_1420c6790((RefCounted_142084670*)object);
        }
    }
}
}   // namespace f4m_1420806b0

// @f4 0x142080ce0
namespace f4m_142080ce0 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Abc
{

enum NamespaceKind
{
    NS_Public = 0,
    NS_Protected = 1,
    NS_StaticProtected = 2,
    NS_Private = 3,
    NS_Explicit = 4,
    NS_PackageInternal = 5
};

}

// Text of a namespace kind; Scaleform::GFx::AS3::AsString uses it to print a namespace value.
const char* FUN_142080ce0(Abc::NamespaceKind kind)
{
    switch (kind)
    {
    case Abc::NS_Public:
        return "public";
    case Abc::NS_Protected:
        return "protected";
    case Abc::NS_StaticProtected:
        return "static protected";
    case Abc::NS_Private:
        return "private";
    case Abc::NS_Explicit:
        return "explicit";
    case Abc::NS_PackageInternal:
        return "package internal";
    }
    return "Invalid Namespace type";
}

} } }
}   // namespace f4m_142080ce0

// @f4 0x142080d50
namespace f4m_142080d50 {
struct Inner_142080d50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;      
};

struct Outer_142080d50 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Holder_142080d50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inner_142080d50 inner;   
};

struct Owner_142080d50 {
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    Holder_142080d50* holder;   
};

extern "C" void FUN_142087920(void* self, void** out, void* arg);

void* FUN_142080d50(Outer_142080d50* self, void** out, void* arg)
{
    Owner_142080d50* owner = (Owner_142080d50*)self->unk10;
    Holder_142080d50* holder = owner->holder;
    Inner_142080d50* inner = &holder->inner;
    void* result;
    *out = inner;
    ++inner->refCount;
    FUN_142087920(arg, &result, out);
    return out;
}
}   // namespace f4m_142080d50

// @f4 0x142080df0
namespace f4m_142080df0 {
// src: PC_PDB_2019 0x142080df0
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class ASStringNodePtrHashFunc
            {
            public:
                UPInt operator()(const Ptr<ASStringNode>& str) const { return str->HashFlags; }
            };
        }
    }
}

typedef Scaleform::HashNode<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, unsigned long, Scaleform::GFx::AS3::ASStringNodePtrHashFunc> NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 333>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::Assign(void* pmemAddr, const SelfType& src)
{
    Clear();
    if (src.IsEmpty() == false)
    {
        SetCapacity(pmemAddr, src.GetSize());

        ConstIterator it;
        for (it = src.Begin(); it != src.End(); ++it)
        {
            Add(pmemAddr, *it);
        }
    }
}
}   // namespace f4m_142080df0

// @f4 0x142080f20
namespace f4m_142080f20 {
struct RefTarget_1420813c0;

struct RefCounted_142080f20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;              
};

struct Holder_142080f20 {
    uint64_t unk00;
    RefCounted_142080f20* ptr; 
    uint64_t unk10;
    uint8_t flag;              
};
void FUN_1421aca00(RefTarget_1420813c0*);

void FUN_142080f20(Holder_142080f20* dest, Holder_142080f20* src)
{
    RefCounted_142080f20* incoming = src->ptr;
    ++incoming->refCount;

    RefCounted_142080f20* previous = dest->ptr;
    if (--previous->refCount == 0)
        FUN_1421aca00((RefTarget_1420813c0*)previous);

    dest->ptr = incoming;
    dest->flag = src->flag;
}
}   // namespace f4m_142080f20

// @f4 0x142080f70
namespace f4m_142080f70 {
struct RefTarget_1420813c0;

struct RefCounted_142080f70
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Item_142080f70
{
    uint64_t unk00;
    RefCounted_142080f70* ref;
    uint8_t unk10[8];
    uint8_t flag;
    uint8_t unk19[7];
    uint64_t unk20;
    uint64_t unk28;
};
void FUN_1421aca00(RefTarget_1420813c0*);
void FUN_142080fd0(void* dest, void* src);

void FUN_142080f70(Item_142080f70* dest, Item_142080f70* src)
{
    RefCounted_142080f70* incoming = src->ref;
    ++incoming->refCount;

    RefCounted_142080f70* previous = dest->ref;
    if (--previous->refCount == 0)
        FUN_1421aca00((RefTarget_1420813c0*)previous);

    dest->ref = incoming;
    dest->flag = src->flag;
    FUN_142080fd0(&dest->unk20, &src->unk20);
}
}   // namespace f4m_142080f70

// @f4 0x142080fd0
namespace f4m_142080fd0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
};

namespace AS3 {
struct RefCountBaseGC {
    char pad00[0x20];
    unsigned int RefCount; // +0x20

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

struct WeakProxy {
    unsigned int UseCount; // +0x00

    void Release() {
        if (--UseCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

class Value {
public:
    unsigned int Flags; // +0x00
    unsigned int pad04;
    WeakProxy* VWeak;   // +0x08
    union {
        ASStringNode* VStr;
        RefCountBaseGC* VObj1;
        unsigned __int64 Raw10;
    }; // +0x10
    union {
        RefCountBaseGC* VObj2;
        unsigned __int64 Raw18;
    }; // +0x18

    int GetKind() const { return static_cast<int>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void ReleaseInternal();

public:
    void Assign_142080fd0(const Value& other);
};

void Value::Assign_142080fd0(const Value& other) {
    if (&other == this) {
        return;
    }
    if (IsRefCounted()) {
        if (IsWeakRef()) {
            VWeak->Release();
            VWeak = 0;
            Flags &= ~0x21Fu;
            Raw10 = 0;
            Raw18 = 0;
        } else {
            ReleaseInternal();
        }
    }
    _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
    memcpy(this, &other, sizeof(Value));
    int k = GetKind();
    if (k > 9) {
        if (IsWeakRef()) {
            ++VWeak->UseCount;
            return;
        }
        switch (k) {
        case 10:
            ++VStr->RefCount;
            break;
        case 11: case 12: case 13: case 14: case 15:
            if (VObj1) VObj1->AddRef();
            break;
        case 16: case 17:
            if (VObj2) VObj2->AddRef();
            break;
        default:
            break;
        }
    }
}
}
}
}
}   // namespace f4m_142080fd0
