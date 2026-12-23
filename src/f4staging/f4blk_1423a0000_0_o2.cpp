// src/f4staging/f4blk_1423a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1423a00f0
namespace f4m_1423a00f0 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h): appending one packed-glyph record.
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

namespace Render {
template <class T>
class Point
{
public:
    Point() {}
    Point(const Point& pt) { SetPoint(pt.x, pt.y); }
    void SetPoint(T x_, T y_) { x = x_; y = y_; }
    T x;
    T y;
};

template <class T>
class Rect
{
public:
    Rect() {}
    Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    void SetRect(T l, T t, T r_, T b) { x1 = l; y1 = t; x2 = r_; y2 = b; }
    T x1;
    T y1;
    T x2;
    T y2;
};
}

namespace GFx {
class FontGlyphPacker
{
public:
    struct GlyphInfo
    {
        GlyphInfo(const GlyphInfo& g) : pGlyph(g.pGlyph), Index(g.Index), Flags(g.Flags), TextureId(g.TextureId), Bounds(g.Bounds), Origin(g.Origin) {}

        void* pGlyph;   // field names not known
        unsigned Index;
        unsigned Flags;
        unsigned TextureId;
        unsigned Unk14;
        UPInt Unk18;
        Render::Rect<float> Bounds;
        Render::Point<float> Origin;
        UPInt Unk38;
    };
};
}

// src: PC_PDB_2019 0x1423a00f0
template void ArrayData<GFx::FontGlyphPacker::GlyphInfo, AllocatorGH<GFx::FontGlyphPacker::GlyphInfo, 2>, ArrayDefaultPolicy>::PushBack(const GFx::FontGlyphPacker::GlyphInfo& val);

}
}   // namespace f4m_1423a00f0

// @f4 0x1423a01b0
namespace f4m_1423a01b0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    uint32_t** blocks;
};

void FUN_1423a04c0(Object* object, uint64_t blockIndex);

void FUN_1423a01b0(Object* object, const uint32_t* value)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->blockCount)
        FUN_1423a04c0(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0x3f;
    object->blocks[blockIndex][slot] = *value;
    object->count++;
}
}   // namespace f4m_1423a01b0

// @f4 0x1423a0210
namespace f4m_1423a0210 {
extern void FUN_1423a0560(uint64_t, uint64_t);

void FUN_1423a0210(int64_t argument1,uint32_t *argument2)
{
  uint32_t *value1;
  uint64_t value2;

  value2 = *(uint64_t *)(argument1 + 8) >> 8;
  if (value2 >= *(uint64_t *)(argument1 + 0x10)) {
    FUN_1423a0560((uint64_t)(argument1), (uint64_t)(value2));
  }
  value1 = (uint32_t *)
           (*(int64_t *)(*(int64_t *)(argument1 + 0x20) + value2 * 8) +
           (uint64_t)*(uint8_t *)(argument1 + 8) * 0xc);
  *value1 = *argument2;
  value1[1] = argument2[1];
  value1[2] = argument2[2];
  *(int64_t *)(argument1 + 8) = *(int64_t *)(argument1 + 8) + 1;
  return;
}
}   // namespace f4m_1423a0210

// @f4 0x1423a02b0
namespace f4m_1423a02b0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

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

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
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
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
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
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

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

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace FontGlyphPacker { struct GlyphInfo { char pad[64]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x1423a02b0
template void ArrayDataBase<GFx::FontGlyphPacker::GlyphInfo, AllocatorGH<GFx::FontGlyphPacker::GlyphInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_1423a02b0

// @f4 0x1423a0350
namespace f4m_1423a0350 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_1423a0350
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void FUN_1423a02b0(GrowBuffer_1423a0350* buffer, void* context, unsigned long long newCapacity);

void FUN_1423a0350(GrowBuffer_1423a0350* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            FUN_1423a02b0(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        FUN_1423a02b0(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_1423a0350

// @f4 0x1423a0430
namespace f4m_1423a0430 {
struct Element
{
    uint32_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_1423a04c0(Object* object, uint64_t blockIndex);

Element* FUN_1423a0430(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        FUN_1423a04c0(object, blockIndex);
    }
    uint32_t count = (uint32_t)object->count;
    Element* block = object->blocks[blockIndex];
    return &block[count & 0x3f];
}
}   // namespace f4m_1423a0430

// @f4 0x1423a0470
namespace f4m_1423a0470 {
struct Table {
    char pad00[8];
    uint64_t key;
    uint64_t count;
    char pad18[8];
    void** slots;
};

void FUN_1423a0560(Table*, uint64_t);

void* FUN_1423a0470(Table* self)
{
    uint64_t index = self->key >> 8;
    if (index >= self->count)
        FUN_1423a0560(self, index);
    uint64_t part = (uint8_t)self->key;
    return (uint8_t*)self->slots[index] + part * 12;
}
}   // namespace f4m_1423a0470

// @f4 0x1423a04c0
namespace f4m_1423a04c0 {
class Allocator_1423a04c0
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void* Reallocate(void* data, uint64_t size);                    // 0x58
    virtual void v12(); virtual void v13();
    virtual void* Allocate(void* owner, uint64_t size, uint32_t* event);    // 0x70
};

extern Allocator_1423a04c0* DAT_146577eb0;

struct PagedArray_1423a04c0
{
    uint64_t pad00;
    uint64_t pad08;
    uint64_t count;         // 0x10
    uint64_t capacity;      // 0x18
    void** pages;           // 0x20

    void FUN_1423a04c0(uint64_t index);
};

void PagedArray_1423a04c0::FUN_1423a04c0(uint64_t index)
{
    uint32_t event;
    if (index >= capacity)
    {
        if (pages)
        {
            pages = (void**)DAT_146577eb0->Reallocate(pages, capacity * 8 + 0x200);
        }
        else
        {
            event = 2;
            pages = (void**)DAT_146577eb0->Allocate(this, 0x200, &event);
        }
        capacity += 0x40;
    }
    event = 2;
    pages[index] = DAT_146577eb0->Allocate(this, 0x100, &event);
    ++count;
}
}   // namespace f4m_1423a04c0

// @f4 0x1423a0560
namespace f4m_1423a0560 {
// src: PC_PDB_2019 0x1423a0560
namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10();
    virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);                               // slot 11 (+0x58)
    virtual void V12(); virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

namespace Scaleform {

namespace Render { class RectPacker { public: struct RectType { unsigned int x, y, Id; }; }; }

template <class T, int SID> class AllocatorPagedLH_POD
{
public:
    static void* Alloc(const void* pheapAddr, unsigned __int64 size) { return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, unsigned __int64 newSize) { return DAT_146577eb0->Realloc(p, newSize); }
};

template <class T, int PageSh, int PtrPoolInc, class Allocator> class ArrayPagedBase : public Allocator
{
public:
    enum { PageSize = 1 << PageSh };
    void* pad00[2];
    unsigned __int64 NumPages;  // +0x10
    unsigned __int64 MaxPages;  // +0x18
    T** Pages;                  // +0x20
private:
    void allocatePage(unsigned __int64 nb);
};

template <class T, int PageSh, int PtrPoolInc, class Allocator>
void ArrayPagedBase<T, PageSh, PtrPoolInc, Allocator>::allocatePage(unsigned __int64 nb)
{
    if (nb >= MaxPages)
    {
        if (Pages)
            Pages = (T**)Allocator::Realloc(Pages, (MaxPages + PtrPoolInc) * sizeof(T*));
        else
            Pages = (T**)Allocator::Alloc(this, PtrPoolInc * sizeof(T*));
        MaxPages += PtrPoolInc;
    }
    Pages[nb] = (T*)Allocator::Alloc(this, PageSize * sizeof(T));
    ++NumPages;
}

template class ArrayPagedBase<Render::RectPacker::RectType, 8, 64, AllocatorPagedLH_POD<Render::RectPacker::RectType, 2> >;

}
}   // namespace f4m_1423a0560
