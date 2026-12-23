// src/f4staging/f4blk_142270000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14227a2d0
namespace f4m_14227a2d0 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template <class T> class Ptr;
template <class T> class RangeData;
template <class T, int Stat, class Policy> class ArrayLH;

template <class T, class Array>
class RangeDataArray
{
public:
    void ExpandRange(int64_t position, uint64_t length);
    char data[0x18];
};

namespace Render { namespace Text {

class Allocator;
class TextFormat;

typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > RangeDataArray_TextFormat;

class Paragraph
{
public:
    class TextBuffer
    {
    public:
        wchar_t* CreatePosition(Allocator* pallocator, uint64_t pos, uint64_t length);
        char data[0x18];
    };

    wchar_t* CreatePosition(Allocator* pallocator, uint64_t pos, uint64_t length);

    TextBuffer Text;                        // 0x00
    void* pFormat;                          // 0x18
    RangeDataArray_TextFormat FormatInfo;   // 0x20
    uint64_t StartIndex;                    // 0x38
    uint32_t UniqueId;                      // 0x40
    uint16_t ModCounter;                    // 0x44
};

// src: PC_PDB_2019 0x14227a2d0
wchar_t* Paragraph::CreatePosition(Allocator* pallocator, uint64_t pos, uint64_t length)
{
    if (!length)
        return 0;
    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange(pos, length);
    ++ModCounter;
    return p;
}

}}}
}   // namespace f4m_14227a2d0

// @f4 0x14227a350
namespace f4m_14227a350 {
struct Heap_14227a350 {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 flags) = 0;   // src: CommonLibF4
    virtual void* Realloc(void* oldData, unsigned __int64 size) = 0;          // src: CommonLibF4
};

struct Allocator_14227a350 {
    unsigned char reserved[0x30];
    Heap_14227a350* pHeap;  // src: PDB 1.10.155
};

struct TextBuffer_14227a350 {
    wchar_t* pText;              // src: PDB 1.10.155
    unsigned __int64 Size;       // src: PDB 1.10.155
    unsigned __int64 Allocated;  // src: PDB 1.10.155
};

extern unsigned __int64 DAT_146577eb0;
void FUN_142936d6e(unsigned __int64, unsigned __int64, unsigned __int64);

// Scaleform::Render::Text::Paragraph::TextBuffer::CreatePosition  // src: PC_PDB_2019 0x14227a350
wchar_t* FUN_14227a350(TextBuffer_14227a350* buffer, Allocator_14227a350* allocator, unsigned __int64 pos, unsigned __int64 length)
{
    unsigned __int64 size = buffer->Size;
    unsigned __int64 newEnd = size + length;
    if (buffer->Allocated < newEnd)
    {
        wchar_t* oldText = buffer->pText;
        void* newText;
        if (oldText == nullptr)
            newText = allocator->pHeap->Alloc(newEnd * 2, 0);
        else
            newText = ((Heap_14227a350*)DAT_146577eb0)->Realloc(oldText, newEnd * 2);
        buffer->pText = (wchar_t*)newText;
        buffer->Allocated = buffer->Size + length;
    }
    unsigned __int64 remaining = buffer->Size - pos;
    if (remaining != 0)
        FUN_142936d6e((unsigned __int64)(buffer->pText + pos + length), (unsigned __int64)(buffer->pText + pos), remaining * 2);
    wchar_t* text = buffer->pText;
    buffer->Size += length;
    return text + pos;
}
}   // namespace f4m_14227a350

// @f4 0x14227a3f0
namespace f4m_14227a3f0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

void FUN_14227a3f0(int64_t argument1)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0x10);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_14227a3f0

// @f4 0x14227a430
namespace f4m_14227a430 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226e9b0(uint64_t);
extern void FUN_142276bf0(uint64_t);

void FUN_14227a430(int64_t *argument1)
{
  int *value1;
  int64_t value2;
  int64_t value3;

  value2 = *argument1;
  if (value2 != 0) {
    FUN_142276bf0((uint64_t)(value2 + 0x20));
    value3 = *(int64_t *)(value2 + 0x18);
    if (value3 != 0) {
      value1 = (int *)(value3 + 8);
      *value1 = *value1 + -1;
      if (*value1 == 0) {
        FUN_14226e9b0((uint64_t)(value3));
        ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value3));
      }
    }
    ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
  }
  return;
}
}   // namespace f4m_14227a430

// @f4 0x14227a490
namespace f4m_14227a490 {
// src: PC_PDB_2019 0x14227a490
// Scaleform ConstructorMov<RangeData<Ptr<Render::Text::TextFormat>>>::DestructArray: destroys count format ranges
// (dropping their text formats), last first.

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Render
{
namespace Text
{
class TextFormat
{
public:
    ~TextFormat();
    void operator delete(void* p) { DAT_146577eb0->Free(p); }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }

    void* pHeap;
    int RefCount;
};
}
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
class RangeData
{
public:
    __int64 Index;
    unsigned __int64 Length;
    T Data;
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<RangeData<Ptr<Render::Text::TextFormat> >>::DestructArray(RangeData<Ptr<Render::Text::TextFormat> >* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~RangeData();
}
}
}   // namespace f4m_14227a490

// @f4 0x14227a590
namespace f4m_14227a590 {
__int64 FUN_142278400(__int64, int, __int64);
__int64 FUN_142278e60(__int64, __int64, __int64);

__int64 FUN_14227a590(__int64 obj)
{
    __int64 value;
    __int64 ptr;
    __int64 value2;
    __int64 result;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 ptr2;
    unsigned short value6;
    value = *(__int64*)((char*)obj + 0x20);
    ptr = obj + 24;
    value2 = value - 1;
    if (ptr != 0) {
        if (value2 >= 0) {
            if (value2 < *(int*)((char*)ptr + 8)) {
                result = *(__int64*)((char*)*(__int64*)ptr + value2 * 8);
                if (result != 0) goto done;
            }
        }
    }
    result = FUN_142278400(obj, 0, ptr);
    if (result == 0) goto done3;
    done:
    value3 = *(__int64*)((char*)result + 8);
    if (value3 != 0) {
        value4 = *(__int64*)result;
        value5 = value3 + -1;
        if (value4 != 0) {
            if ((unsigned __int64)value5 < (unsigned __int64)value3) {
                ptr2 = value4 + (value5 << 1);
                goto done2;
            }
        }
        ptr2 = 0;
        done2:
        value6 = *(unsigned short*)ptr2;
        if (value6 == 10) goto done3;
        if (value6 == 13) goto done3;
    }
    return FUN_142278e60(result, *(__int64*)((char*)obj + 0x10), *(__int64*)((char*)obj + 0x38));
    done3:
    return result;
}
}   // namespace f4m_14227a590

// @f4 0x14227a620
namespace f4m_14227a620 {
struct SFTextFormat;
struct SFArrayDefaultPolicy {};

template <class T>
struct SFPtr
{
};

template <class T>
struct SFRangeData
{
    __int64 Index;
    unsigned __int64 Length;
    SFPtr<T> value;
};

template <class T, unsigned N, class P>
struct SFArrayLH
{
    T* Data;
    unsigned __int64 Size;
    unsigned char pad[8];
};

template <class T, class A>
struct SFRangeDataArray
{
    SFArrayLH<SFRangeData<T>, 2, A> Ranges;

    unsigned __int64 FindNearestRangeIndex(__int64 startPos) const;
    void ExpandRange(__int64 startPos, unsigned __int64 length);
};

typedef SFRangeDataArray<SFPtr<SFTextFormat>, SFArrayDefaultPolicy> TextRangeArray;

static bool IndexInRange(__int64 index, __int64 size)
{
    return index >= 0 && static_cast<unsigned __int64>(index) < static_cast<unsigned __int64>(size);
}

extern "C" unsigned __int64 FUN_14227a700(void* self, __int64 startPos);

// src: PC_PDB_2019 0x14227a620
void TextRangeArray::ExpandRange(__int64 startPos, unsigned __int64 length)
{
    __int64 Size = static_cast<__int64>(Ranges.Size);
    if (Size == 0)
        return;

    __int64 index = static_cast<__int64>(FUN_14227a700(this, startPos));
    if (index < 0)
        index = 0;
    else if (static_cast<unsigned __int64>(index) >= static_cast<unsigned __int64>(Size))
        index = Size - 1;

    if (index < Size)
    {
        SFRangeData<SFPtr<SFTextFormat> >* range = &Ranges.Data[index];
        if (range)
        {
            __int64 rangeIndex = range->Index;
            if ((startPos >= rangeIndex && startPos <= rangeIndex - 1 + static_cast<__int64>(range->Length))
                || (rangeIndex + static_cast<__int64>(range->Length) == startPos))
                range->Length = range->Length + length;
        }
    }

    __int64 size = static_cast<__int64>(Ranges.Size);
    if (index < size)
        ++index;

    while (IndexInRange(index, size))
    {
        Ranges.Data[index].Index += static_cast<__int64>(length);
        size = static_cast<__int64>(Ranges.Size);
        if (index < size)
            ++index;
    }
}
}   // namespace f4m_14227a620

// @f4 0x14227a700
namespace f4m_14227a700 {
// src: PC_PDB_2019 0x14227a700 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helper names)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayData
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, LastIndex, Contains, CompareTo)
    struct Range
    {
        __int64 LastIndex() const { return Index + Length - 1; }
        bool Contains(__int64 index) const { return index >= Index && index <= LastIndex(); }

        // zero inside the range, otherwise the distance to it: positive before it, negative after it
        int CompareTo(__int64 index) const
        {
            if (Contains(index))
                return 0;
            if (index < Index)
                return int(Index - index);
            else
                return int(LastIndex() - index);
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T>
    struct RangeData : public Range
    {
        T Data;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;
        }
    }

    template <class T, class ArrayType> class RangeDataArray;

    // src: PDB 1.10.155 (member, Count, FindNearestRangeIndex)
    template <>
    class RangeDataArray<Ptr<Render::Text::TextFormat>,
                         ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >
    {
    public:
        unsigned __int64 Count() const { return Ranges.GetSize(); }

    private:
        unsigned __int64 FindNearestRangeIndex(__int64 index) const;

    public:
        ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> Ranges;
    };

    unsigned __int64 RangeDataArray<Ptr<Render::Text::TextFormat>,
                                    ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >::
        FindNearestRangeIndex(__int64 index) const
    {
        // binary search for the range holding index, else the last range that starts before it
        const unsigned __int64 total = Count();
        if (total == 0)
        {
            return 0;
        }

        unsigned __int64 low = 0;
        unsigned __int64 high = total - 1;
        unsigned __int64 best = 0;

        while (low < high && high != (unsigned __int64)-1)
        {
            unsigned __int64 mid = (low + high) / 2;
            int order = Ranges[mid].CompareTo(index);
            if (order == 0)
            {
                return mid;
            }
            if (order < 0)
            {
                best = low;
                low = mid + 1;
            }
            else
                high = mid - 1;
        }

        if (low == high && Ranges[low].CompareTo(index) == 0)
            return low;
        while (best < high && Ranges[best + 1].CompareTo(index) < 0)
            ++best;
        return best;
    }
}
}   // namespace f4m_14227a700

// @f4 0x14227a850
namespace f4m_14227a850 {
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
    void* m8; // +0x8
    void* m10; // +0x10
};

extern Object* DAT_146577eb0;

int FUN_14227a850(Object2* apArg1)
{
    DAT_146577eb0->vf12(apArg1->m0);
    apArg1->m0 = 0;
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    return 0;
}
}   // namespace f4m_14227a850

// @f4 0x14227a890
namespace f4m_14227a890 {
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
    void* m8; // +0x8
    void* m10; // +0x10
};

extern Object* DAT_146577eb0;

int FUN_14227a890(Object2* apArg1)
{
    DAT_146577eb0->vf12(apArg1->m0);
    apArg1->m0 = 0;
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    return 0;
}
}   // namespace f4m_14227a890

// @f4 0x14227a9b0
namespace f4m_14227a9b0 {
void FUN_142275f80(void*, void*);

void* FUN_14227a9b0(void* apArg1, void* apArg2)
{
    FUN_142275f80(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_14227a9b0

// @f4 0x14227aa20
namespace f4m_14227aa20 {
extern uint64_t DAT_146577eb0;
extern void FUN_142122b50(uint64_t, uint64_t);
extern void FUN_142122f90(uint64_t, uint64_t);
extern void FUN_142123710(uint64_t);
extern uint64_t FUN_14227aae0(uint64_t, uint64_t);

uint64_t FUN_14227aa20(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint8_t buffer38 [48];

  FUN_142122f90((uint64_t)(buffer38), (uint64_t)(DAT_146577eb0));
  value1 = FUN_14227aae0((uint64_t)(argument1), (uint64_t)(buffer38));
  FUN_142122b50((uint64_t)(argument2), (uint64_t)(value1));
  FUN_142123710((uint64_t)(buffer38));
  return argument2;
}
}   // namespace f4m_14227aa20

// @f4 0x14227aa80
namespace f4m_14227aa80 {
extern uint64_t DAT_146577eb0;
extern void FUN_142122f90(uint64_t, uint64_t);
extern void FUN_142123710(uint64_t);
extern void FUN_142123870(uint64_t, uint64_t);
extern uint64_t FUN_14227aae0(uint64_t, uint64_t);

uint64_t FUN_14227aa80(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint8_t buffer38 [48];

  FUN_142122f90((uint64_t)(buffer38), (uint64_t)(DAT_146577eb0));
  value1 = FUN_14227aae0((uint64_t)(argument1), (uint64_t)(buffer38));
  FUN_142123870((uint64_t)(argument2), (uint64_t)(value1));
  FUN_142123710((uint64_t)(buffer38));
  return argument2;
}
}   // namespace f4m_14227aa80
