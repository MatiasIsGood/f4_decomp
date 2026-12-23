// src/f4staging/f4blk_1422d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422db070
namespace f4m_1422db070 {
void FUN_14213f0f0(void* ptr);
void FUN_1423f5cd0(void* ptr);
void* FUN_1422dcf00(void* ptr);

struct Owner_1422db070
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* first;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    void* second;
};

void* FUN_1422db070(Owner_1422db070* owner)
{
    if (owner->first)
        FUN_14213f0f0(owner->first);

    if (owner->second)
        FUN_1423f5cd0(owner->second);

    return FUN_1422dcf00(reinterpret_cast<char*>(owner) - 0x10);
}
}   // namespace f4m_1422db070

// @f4 0x1422db0b0
namespace f4m_1422db0b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x160];
    void* m188; // +0x188
};

void FUN_1421400b0(void*, void*, int);
void FUN_1423f5d80(void*, void*);

void FUN_1422db0b0(Object* apArg1, void* apArg2)
{
    if (apArg1->m20 != 0)
    {
        FUN_1421400b0(apArg1->m20, apArg2, 0);
    }
    if (apArg1->m188 != 0)
    {
        FUN_1423f5d80(apArg1->m188, apArg2);
    }
}
}   // namespace f4m_1422db0b0

// @f4 0x1422db0f0
namespace f4m_1422db0f0 {
struct Owner_1422db0f0;

void FUN_1423f4fe0(void* resource);
void FUN_1423f4c80(void* resource);
void FUN_14210ec90(void* resource);
void* FUN_1422dcf00(void*);
void FUN_14213e5a0(void* handle);
void FUN_142140f40(void* handle, uint32_t flags);

struct Owner_1422db0f0 {
    uint8_t unk00[0x20];
    void* handle;             
    uint8_t unk28[0x110];
    void* unk138;             
    uint8_t unk140[0x48];
    void* resource;           
};

void FUN_1422db0f0(Owner_1422db0f0* owner, bool release)
{
    void* resource = owner->resource;
    bool doRelease = release;
    if (resource) {
        if (release)
            FUN_1423f4fe0(resource);
        else
            FUN_1423f4c80(resource);
        resource = owner->resource;
        if (resource)
            FUN_14210ec90(resource);
        owner->resource = 0;
    }

    owner->unk138 = 0;
    if (owner->handle) {
        FUN_1422dcf00((void*)((Owner_1422db0f0*)((uint8_t*)owner - 0x10)));
        void* handle = owner->handle;
        if (doRelease) {
            FUN_14213e5a0(handle);
            owner->handle = 0;
        } else {
            FUN_142140f40(handle, 0);
        }
    }
}
}   // namespace f4m_1422db0f0

// @f4 0x1422db5e0
namespace f4m_1422db5e0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class TreeRoot; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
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

        // src: PC_PDB_2019 0x1422db5e0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<Render::TreeRoot*, AllocatorLH<Render::TreeRoot*, 2>, ArrayDefaultPolicy>::PushBack(Render::TreeRoot* const& val);
}
}   // namespace f4m_1422db5e0

// @f4 0x1422db660
namespace f4m_1422db660 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int Stat, class Policy> class Array;

namespace Render {

template <class Container>
class ShapeDataFloatTempl
{
public:
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    void EndPath();
    void ClosePath()
    {
        if (LastX != StartX || LastY != StartY)
            LineTo(StartX, StartY);
    }

    char pad00[0x54];
    float StartX;       // 0x54
    float StartY;       // 0x58
    float LastX;        // 0x5c
    float LastY;        // 0x60
};

typedef ShapeDataFloatTempl<Array<unsigned char, 2, ArrayDefaultPolicy> > ShapeDataFloat;

class ShapeDataFloatMP
{
public:
    void RectanglePath(float x1, float y1, float x2, float y2);

    char pad00[0x88];
    ShapeDataFloat* pData;      // 0x88
};

// src: PC_PDB_2019 0x1422db660
void ShapeDataFloatMP::RectanglePath(float x1, float y1, float x2, float y2)
{
    pData->MoveTo(x1, y1);
    pData->LineTo(x2, y1);
    pData->LineTo(x2, y2);
    pData->LineTo(x1, y2);
    pData->ClosePath();
    pData->EndPath();
}

}}
}   // namespace f4m_1422db660

// @f4 0x1422db890
namespace f4m_1422db890 {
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
namespace Render {
class TreeRoot;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422db890
template <>
void ArrayDataBase<Scaleform::Render::TreeRoot*, AllocatorLH<Scaleform::Render::TreeRoot*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::TreeRoot*, 2> Allocator;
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
            Data = (Scaleform::Render::TreeRoot**)Allocator::Realloc(Data, sizeof(Scaleform::Render::TreeRoot*) * newCapacity);
        } else {
            Data = (Scaleform::Render::TreeRoot**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::TreeRoot*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422db890

// @f4 0x1422db930
namespace f4m_1422db930 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class TreeRoot; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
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

        // src: PC_PDB_2019 0x1422db930
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<Render::TreeRoot*, AllocatorLH<Render::TreeRoot*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1422db930

// @f4 0x1422db9b0
namespace f4m_1422db9b0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422db890(ArrData* self, void* heap, uint64_t newCap);

void target_1422db9b0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422db890(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422db890(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422db9b0
