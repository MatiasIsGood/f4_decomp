// src/f4staging/f4blk_142270000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x14227f450
namespace f4m_14227f450 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TextBuffer
{
    uint16_t* data;
    uint64_t count;
};

void FUN_142936d6e(void* destination, const void* source, uint64_t count);

void FUN_14227f450(TextBuffer* object, uint64_t index, uint64_t removeCount)
{
    if (index < object->count)
    {
        uint64_t end = index + removeCount;
        if (end >= object->count)
        {
            object->count = index;
            return;
        }
        uint16_t* data = object->data;
        uint64_t remaining = (object->count - index - removeCount) * 2;
        FUN_142936d6e(data + index, data + end, remaining);
        object->count -= removeCount;
    }
}
}   // namespace f4m_14227f450

// @f4 0x14227f4c0
namespace f4m_14227f4c0 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): removing one element; removing the last one clears the array.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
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

template <class T>
class RangeData
{
public:
    SPInt Index;
    UPInt Length;
    T Data;
};

namespace Render { namespace Text {
class TextFormat
{
public:
    ~TextFormat();
    static void operator delete(void* p) { Memory::Free(p); }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }

    void* pUnk00;   // not modelled
    int RefCount;
};
} }

// src: PC_PDB_2019 0x14227f4c0
template void ArrayBase<ArrayData<RangeData<Ptr<Render::Text::TextFormat> >, AllocatorLH<RangeData<Ptr<Render::Text::TextFormat> >, 2>, ArrayDefaultPolicy> >::RemoveAt(UPInt index);

}
}   // namespace f4m_14227f4c0

// @f4 0x14227f570
namespace f4m_14227f570 {
struct PtrArray_14227f570 {
    void** data;       
    uint64_t size;     
};

void FUN_14227fe00(PtrArray_14227f570* array, PtrArray_14227f570* self, uint64_t index);
void FUN_14227a430(void** slot);
extern "C" void FUN_142936d6e(void*, const void*, size_t);

void FUN_14227f570(PtrArray_14227f570* array, uint64_t index)
{
    if (array->size == 1)
    {
        FUN_14227fe00(array, array, 0);
        return;
    }

    FUN_14227a430(&array->data[index]);

    void** dest = &array->data[index];
    FUN_142936d6e(dest, dest + 1, (array->size - index) * 8 - 8);
    --array->size;
}
}   // namespace f4m_14227f570

// @f4 0x14227f5e0
namespace f4m_14227f5e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, void*);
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

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object4
{
    Object5* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

extern Object2* DAT_146577eb0;
void FUN_14227f570(void*, void*);

void FUN_14227f5e0(Object* apArg1, Object4* apArg2, Object3* apArg3)
{
    apArg1->vf5(apArg3, apArg3);
    DAT_146577eb0->vf12(apArg3->m0);
    apArg3->m0 = 0;
    apArg3->m10 = 0;
    apArg3->m8 = 0;
    if (apArg2->m0 != 0 && (__int64)apArg2->m8 >= 0)
    {
        if ((__int64)apArg2->m8 < (__int64)(__int64)apArg2->m0->m8)
        {
            FUN_14227f570(apArg2->m0, apArg2->m8);
        }
    }
}
}   // namespace f4m_14227f5e0

// @f4 0x14227f980
namespace f4m_14227f980 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    template <class C> class Ptr { public: C* pObject; };
    struct ArrayDefaultPolicy { UPInt Capacity; };
    template <class T, int SID, class SizePolicy> class ArrayLH { public: T* Data; UPInt Size; SizePolicy Policy; };
    template <class T> class RangeData { public: SPInt Index; UPInt Length; T Data; };

    template <class T, class Array>
    class RangeDataArray
    {
    public:
        void RemoveRange(SPInt startPos, UPInt length);
        Array Ranges;
    };

    namespace Render { namespace Text {

    class TextFormat;
    class ParagraphFormat;

    class Paragraph
    {
    public:
        class TextBuffer
        {
        public:
            wchar_t* pText;
            UPInt Size;
            UPInt Allocated;

            UPInt GetSize() const { return Size; }
            const wchar_t* GetCharPtrAt(UPInt pos) const
            {
                if (pText && pos < Size)
                    return &pText[pos];
                return 0;
            }
            void StripTrailingNull()
            {
                if (Size > 0 && pText[Size - 1] == 0)
                    --Size;
            }
        };

        bool HasTermNull() const
        {
            UPInt sz = Text.GetSize();
            return sz > 0 && *Text.GetCharPtrAt(sz - 1) == 0;
        }
        UPInt GetLength() const
        {
            UPInt sz = Text.GetSize();
            if (sz > 0 && HasTermNull())
                --sz;
            return sz;
        }

        void RemoveTermNull();

        TextBuffer Text;
        Ptr<ParagraphFormat> pFormat;
        RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
        UPInt StartIndex;
        unsigned long UniqueId;
        unsigned short ModCounter;
    };

    // src: PC_PDB_2019 0x14227f980
    void Paragraph::RemoveTermNull()
    {
        if (HasTermNull())
        {
            FormatInfo.RemoveRange(GetLength(), 1);
            Text.StripTrailingNull();
        }
    }

    }}
}
}   // namespace f4m_14227f980

// @f4 0x14227fa10
namespace f4m_14227fa10 {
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
namespace Text {
class TextFormat;
}
}
}

namespace Scaleform {
class Range
{
public:
    __int64 Index;
    UPInt Length;
};

template <class T>
class RangeData : public Range
{
public:
    T Data;
};

template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14227fa10
template <>
void ArrayDataBase<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>, AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>, 2> Allocator;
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
            Data = (Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>*)Allocator::Realloc(Data, sizeof(Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>) * newCapacity);
        } else {
            Data = (Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14227fa10

// @f4 0x14227fab0
namespace f4m_14227fab0 {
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
namespace Text {
class Paragraph;
}
}
}

namespace Scaleform {
namespace Render {
namespace Text {
class StyledText
{
public:
    class ParagraphPtrWrapper
    {
        Paragraph* pPara;
    };
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14227fab0
template <>
void ArrayDataBase<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2> Allocator;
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
            Data = (Scaleform::Render::Text::StyledText::ParagraphPtrWrapper*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Text::StyledText::ParagraphPtrWrapper) * newCapacity);
        } else {
            Data = (Scaleform::Render::Text::StyledText::ParagraphPtrWrapper*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Text::StyledText::ParagraphPtrWrapper) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14227fab0

// @f4 0x14227fb50
namespace f4m_14227fb50 {
struct RefCountedBlock_142276d00;

struct Object_14227fb50;

struct Object_14227fb50
{
    uint8_t pad0[0x18];
    void* m18; 
    uint8_t pad20[0x30];
    unsigned char m50; 
};

struct StackObj20_14227fb50
{
    void* m0; 
    int m8; 
    uint8_t padc[0x4]; 
    void* m10; 
    uint64_t m18; 
    int m20; 
    uint8_t pad24[0x2c]; 
};

void* FUN_14226e920(void*, void*);
void FUN_14226e9b0(RefCountedBlock_142276d00*);
void FUN_14226ea00(RefCountedBlock_142276d00*);
void* FUN_14226eb40(void*, void*);
void* FUN_142277550(Object_14227fb50*, void*);

void FUN_14227fb50(Object_14227fb50* apArg1)
{
    __unaligned StackObj20_14227fb50 tmp;
    void* result = FUN_14226e920(&tmp, apArg1->m18);
    FUN_142277550(apArg1, result);
    FUN_14226ea00((RefCountedBlock_142276d00*)&tmp);
    tmp.m0 = 0;
    tmp.m8 = 1;
    tmp.m10 = 0;
    tmp.m18 = 0;
    tmp.m20 = 0;
    FUN_14226eb40(&apArg1->m50, &tmp);
    FUN_14226e9b0((RefCountedBlock_142276d00*)&tmp);
}
}   // namespace f4m_14227fb50

// @f4 0x14227fbc0
namespace f4m_14227fbc0 {
namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            class TextFormat;
        }
    }

    template<class T>
    class Ptr;

    template<class T>
    class RangeData;

    template<class T, unsigned int N>
    class AllocatorLH;

    class ArrayDefaultPolicy;

    template<class T, class A, class P>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(const void* heap, unsigned __int64 newSize);
    };

    template<class T, class A, class P>
    class ArrayData : public ArrayDataBase<T, A, P>
    {
    };

    template<class T>
    class ArrayBase
    {
    public:
        T Data;
        void Resize(unsigned __int64 newSize);
    };
}

void FUN_14227fd60(void* obj, const void* heap, unsigned __int64 newSize);

// src: PC_PDB_2019 0x14227fbc0
void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >,Scaleform::AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >,2>,Scaleform::ArrayDefaultPolicy> >::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = *(unsigned __int64*)((uint8_t*)this + 8);
    FUN_14227fd60(this, this, newSize);
    if (newSize > oldSize)
    {
        uint8_t* dest = *(uint8_t**)this + oldSize * 0x18;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                {
                    *(unsigned __int64*)dest = 0;
                    *(unsigned __int64*)(dest + 8) = 0;
                    *(unsigned __int64*)(dest + 0x10) = 0;
                }
                dest += 0x18;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_14227fbc0

// @f4 0x14227fc30
namespace f4m_14227fc30 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_14227fe00(Object* object, Object* other, uint64_t count);

void FUN_14227fc30(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_14227fe00(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_14227fc30

// @f4 0x14227fc90
namespace f4m_14227fc90 {
namespace Scaleform
{
	namespace Render { namespace Text { class TextFormat; } }

	template <class C> class Ptr
	{
	public:
		Ptr() : pObject(0) {}
		C* pObject;
	};

	template <class T> class RangeData
	{
	public:
		RangeData() : Index(0), Length(0), Data() {}
		intptr_t Index;   // 00
		size_t Length;    // 08
		T Data;           // 10
	};

	struct ArrayDefaultPolicy { size_t Capacity; };

	template <class T, int SID> struct AllocatorLH
	{
		static void ConstructArray(void* p, size_t count)
		{
			T* pdata = static_cast<T*>(p);
			for (size_t i = 0; i < count; ++i, ++pdata)
				::new (pdata) T();
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

		T* Data;
		size_t Size;
		SizePolicy Policy;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
	{
		void Resize(size_t newSize);
	};

	typedef RangeData<Ptr<Render::Text::TextFormat> > FormatRange;

	// src: PC_PDB_2019 0x14227fc90
	template <>
	void ArrayData<FormatRange, AllocatorLH<FormatRange, 2>, ArrayDefaultPolicy>::Resize(size_t newSize)
	{
		const size_t oldSize = this->Size;
		this->ResizeNoConstruct(this, newSize);
		if (newSize > oldSize)
			AllocatorLH<FormatRange, 2>::ConstructArray(this->Data + oldSize, newSize - oldSize);
	}
}
}   // namespace f4m_14227fc90

// @f4 0x14227fd00
namespace f4m_14227fd00 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_14227fe00(Object* object, Object* other, uint64_t count);

void FUN_14227fd00(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_14227fe00(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_14227fd00

// @f4 0x14227fd60
namespace f4m_14227fd60 {
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat;
}
}

template <class T>
class Ptr;

template <class T>
struct RangeData
{
    uint8_t data[24];
};

template <class T, unsigned N>
class AllocatorLH;

struct ArrayDefaultPolicy
{
    uint64_t Value;
    operator uint64_t() const { return Value; }
};

template <class T, class A, class P>
class ArrayDataBase
{
public:
    T* Data;
    uint64_t Size;
    P Policy;

    void Reserve(const void* pheapAddr, uint64_t newSize);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* data, uint64_t count);
};
}

void FUN_14227a490(Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >* data, uint64_t count);
void FUN_14227fa10(Scaleform::ArrayDataBase<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, Scaleform::AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2>, Scaleform::ArrayDefaultPolicy>* array, const void* pheapAddr, uint64_t newSize);

namespace Scaleform {

// src: PC_PDB_2019 0x14227fd60
void ArrayDataBase<RangeData<Ptr<Render::Text::TextFormat> >, AllocatorLH<RangeData<Ptr<Render::Text::TextFormat> >, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        FUN_14227a490(Data + newSize, oldSize - newSize);
        uint64_t capacity = Policy >> 1;
        if (newSize < capacity)
        {
            FUN_14227fa10(this, pheapAddr, newSize);
        }
        Size = newSize;
        return;
    }
    if (newSize > Policy)
    {
        FUN_14227fa10(this, pheapAddr, newSize + (newSize >> 2));
        Size = newSize;
        return;
    }
    Size = newSize;
}

}
}   // namespace f4m_14227fd60

// @f4 0x14227fe00
namespace f4m_14227fe00 {
// src: PC_PDB_2019 0x14227fe00
// Scaleform ArrayDataBase<ParagraphPtrWrapper, AllocatorLH>::ResizeNoConstruct: shrinking destroys the dropped elements
// and gives memory back once under half the capacity; growing past the capacity reserves 25% extra; then the size
// is set.

namespace Scaleform
{
namespace Render
{
namespace Text
{
namespace StyledText
{
class ParagraphPtrWrapper
{
public:
    void* data;
};
}
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorLH : ConstructorMov<T>
{
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef Render::Text::StyledText::ParagraphPtrWrapper StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorLH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_14227fe00

// @f4 0x14227fea0
namespace f4m_14227fea0 {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
    template <class T> class Ptr {
    public:
        T* pObject;
        Ptr& operator=(T* p)
        {
            if (p) ++p->RefCount;
            T* old = pObject;
            if (old && --old->RefCount == 0) delete old;
            pObject = p;
            return *this;
        }
    };

    namespace Render { namespace Text {
        class TextFormat {
        public:
            char pad[8];
            unsigned int RefCount;
            ~TextFormat() throw();
            static void operator delete(void* p) { DAT_146577eb0->Free(p); }
        };

        class Paragraph {
        public:
            struct StyledTextRun {
                const wchar_t* pText;
                __int64 Index;
                unsigned __int64 Length;
                Ptr<TextFormat> pFormat;
                StyledTextRun& Set(const wchar_t* ptext, __int64 index, unsigned __int64 len, TextFormat* pfmt);
            };
        };
    }}
}

// src: PC_PDB_2019 0x14227fea0
Scaleform::Render::Text::Paragraph::StyledTextRun& Scaleform::Render::Text::Paragraph::StyledTextRun::Set(const wchar_t* ptext, __int64 index, unsigned __int64 len, TextFormat* pfmt)
{
    pText = ptext;
    Index = index;
    Length = len;
    if (pfmt) ++pfmt->RefCount;
    TextFormat* old = pFormat.pObject;
    if (old && --old->RefCount == 0) delete old;
    pFormat.pObject = pfmt;
    return *this;
}
}   // namespace f4m_14227fea0

// @f4 0x14227ff20
namespace f4m_14227ff20 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

void FUN_14227ff20(int64_t argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;

  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    *value1 = *value1 + 1;
  }
  value2 = *(int64_t *)(argument1 + 0x10);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      *(int64_t *)(argument1 + 0x10) = *argument2;
      return;
    }
  }
  *(int64_t *)(argument1 + 0x10) = *argument2;
  return;
}
}   // namespace f4m_14227ff20

// @f4 0x14227ffa0
namespace f4m_14227ffa0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226e9b0(uint64_t);
extern uint64_t FUN_14226ede0(uint64_t, uint64_t);
extern uint64_t FUN_14227a8c0(void);

void FUN_14227ffa0(int64_t argument1,uint64_t argument2)
{
  int *value1;
  int64_t value2;
  uint64_t value3;

  value3 = FUN_14227a8c0();
  value3 = FUN_14226ede0((uint64_t)(value3), (uint64_t)(argument2));
  value2 = *(int64_t *)(argument1 + 0x30);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226e9b0((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      *(uint64_t *)(argument1 + 0x30) = value3;
      return;
    }
  }
  *(uint64_t *)(argument1 + 0x30) = value3;
  return;
}
}   // namespace f4m_14227ffa0
