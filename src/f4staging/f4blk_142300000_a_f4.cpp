// src/f4staging/f4blk_142300000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14230a4f0
namespace f4m_14230a4f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.cpp:885 (FontData::GetCharRanges)
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.h:218 (FontData), :287 (CodeTableType), Src/Kernel/SF_Array.h (ArrayDataBase, ArrayData, Array, ArrayDefaultPolicy), Src/Kernel/SF_Alg.h (QuickSort/QuickSortSliced), Src/Kernel/SF_Hash.h (HashIdentityLH, HashsetCachedEntry, iterators)
// src: PC_PDB_2019 0x14230a4f0

namespace Scaleform {

typedef size_t    UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned char  UInt8;
typedef unsigned short UInt16;
typedef unsigned long  UInt32;
typedef long           SInt32;

enum StatBasicValues
{
    StatGroup_Default = 0,
    Stat_Mem = StatGroup_Default + 1,
    Stat_Default_Mem = Stat_Mem + 1,
    StatGroup_Core = 16
};
enum StatGroup
{
    StatGroup_Renderer = 1 << 6,
    StatGroup_RenderGen = 2 << 6,
    StatGroup_GFxFontCache = 3 << 6,
    StatGroup_GFxMovieData = 4 << 6,
    StatGroup_GFxMovieView = 5 << 6,
    StatGroup_GFxRenderCache = 6 << 6,
    StatGroup_GFxPlayer = 7 << 6,
    StatGroup_GFxIME = 8 << 6,
    StatGroup_GFxAmp = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
    Stat_DebugHUD_Mem,
    Stat_DebugTracker_Mem,
    Stat_StatBag_Mem
};

// GFx MovieData stat ids (StatMD_Fonts_Mem = 261 in the game's numbering).
namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Fonts_Mem = StatMD_Default + 1
};
}

template <class T> struct IdentityHash {};
template <class C, class HashF> struct HashNode {};

template <class T> class ConstructorMov
{
public:
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void Destruct(T* p) { p->~T(); }
    static bool IsMovable() { return true; }
};
template <class T> class ConstructorPOD
{
public:
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void DestructArray(T* p, UPInt count) {}
};

class SysAllocPaged;
struct AllocInfo
{
    AllocInfo() {}
    AllocInfo(int, int, int) {}
};

// MemoryHeap: GetCharRanges frees the ranges buffer through the font heap's vtable; Free is slot 0x60.
class MemoryHeap
{
public:
    struct HeapDesc {};
    struct LimitHandler {};
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};

class Memory
{
public:
    static MemoryHeap* DAT_146577eb0;
    static void* Alloc(UPInt size, const AllocInfo& info);
    static void* Realloc(void* p, UPInt newSize);
    static void  Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy // src: Kernel/SF_Array.h:33
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {} // src: Kernel/SF_Array.h:36
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

template <int SID = Stat_Default_Mem> class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void* Alloc(const void*, UPInt size, const char*, unsigned) { return Memory::Alloc(size, AllocInfo(StatId, 0, 0)); }
    static void* Realloc(void* p, UPInt newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
    static void  Free(void* p) { if (p) Memory::Free(p); }
};
template <int SID = Stat_Default_Mem> class AllocatorBaseLH { public: enum { StatId = SID }; };
template <int SID = Stat_Default_Mem> class AllocatorBaseDH { public: enum { StatId = SID }; };

template <class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template <class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template <class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template <class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};

// ArrayDataBase: Reserve is an out-of-line game function (0x142310530); only declared here.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;
    typedef SizePolicy SizePolicyType;
    ArrayDataBase() : Data(0), Size(0), Policy() {}
    ~ArrayDataBase() { Allocator::DestructArray(Data, Size); Allocator::Free(Data); }
    UPInt GetCapacity() const { return Policy.GetCapacity(); }
    void  Reserve(const void* pheapAddr, UPInt newCapacity);
    void  ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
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
    ValueType* Data;
    UPInt      Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef ArrayData<T, Allocator, SizePolicy>     SelfType;
    void PushBack(const typename BaseType::ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;
    UPInt GetSize() const { return Data.Size; }
    ValueType& operator[](UPInt index) { return Data.Data[index]; }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
protected:
    ArrayDataT Data;
};

template <class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy >
class Array : public ArrayBase< ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase< ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > BaseType;
    typedef T ValueType;
};

namespace Alg {
template <typename T> void Swap(T& a, T& b) { T temp(a); a = b; b = temp; } // src: Kernel/SF_Alg.h:28
// @f4-second-body 0x142304dd0
// src: Kernel/SF_Alg.h:168
template <class ArrayT, class Less>
void QuickSortSliced(ArrayT& arr, UPInt start, UPInt end, Less less)
{
    enum { Threshold = 9 };
    if (end - start < 2) return;
    SPInt  stack[80];
    SPInt* top   = stack;
    SPInt  base  = (SPInt)start;
    SPInt  limit = (SPInt)end;
    for (;;)
    {
        SPInt len = limit - base;
        SPInt i, j, pivot;
        if (len > Threshold)
        {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);
            i = base + 1;
            j = limit - 1;
            if (less(arr[j], arr[i])) Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i])) Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base])) Swap(arr[j], arr[base]);
            for (;;)
            {
                do i++; while (less(arr[i], arr[base]));
                do j--; while (less(arr[base], arr[j]));
                if (i > j) break;
                Swap(arr[i], arr[j]);
            }
            Swap(arr[base], arr[j]);
            if (j - base > limit - i)
            {
                top[0] = base; top[1] = j; base = i;
            }
            else
            {
                top[0] = i; top[1] = limit; limit = j;
            }
            top += 2;
        }
        else
        {
            j = base;
            i = j + 1;
            for (; i < limit; j = i, i++)
            {
                for (; less(arr[j + 1], arr[j]); j--)
                {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) break;
                }
            }
            if (top > stack)
            {
                top -= 2;
                base = top[0];
                limit = top[1];
            }
            else break;
        }
    }
}
template <class ArrayT, class Less>
void QuickSort(ArrayT& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
} // namespace Alg

// ---- Hash (FontData::CodeTable = HashIdentityLH<UInt16,UInt16,StatMD_Fonts_Mem>) ----
// The inlined iterator scans a table of uncached entries: SPInt NextInChain (== -2 empty),
// then the value. Entry stride is 0x10 in the game (HashsetEntry<HashNodePair>, uncached).
template <class C, class HashF>
struct HashsetEntry
{
    SPInt NextInChain;
    C     Value;
    bool  IsEmpty() const { return NextInChain == -2; }
};

template <class C, class U, class HashF>
struct HashNodePair
{
    C First;
    U Second;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
struct HashSetBase
{
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    struct TableType { UPInt EntryCount; UPInt SizeMask; };
    TableType* pTable;
    Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }
    const Entry& E(UPInt index) const { return *(((Entry*)(pTable + 1)) + index); }

    struct ConstIterator
    {
        const C* operator->() const { return &pHash->E(Index).Value; }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }
        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd()) return true;
            return (pHash == it.pHash) && (Index == it.Index);
        }
        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }
        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}
        const SelfType* GetContainer() const { return pHash; }
        SPInt GetIndex() const { return Index; }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };

    struct Iterator : public ConstIterator
    {
        C& operator*() const { return const_cast<SelfType*>(pHash)->E(Index).Value; }
        C* operator->() const { return &(operator*()); }
        Iterator() : ConstIterator(0, 0) {}
        Iterator(const SelfType* h, SPInt index) : ConstIterator(h, index) {}
    };

    // Non-const Begin: the scan (Kernel/SF_Hash.h:631). The const overloads slice
    // the non-const Iterator result down to ConstIterator (Kernel/SF_Hash.h:646).
    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return Iterator(this, (SPInt)i0);
    }
    Iterator End() { return Iterator(0, 0); }
    ConstIterator Begin() const { return const_cast<SelfType*>(this)->Begin(); }
    ConstIterator End() const { return const_cast<SelfType*>(this)->End(); }
    UPInt GetSize() const { return pTable ? pTable->EntryCount : 0; }
};

template <class C, class U, int SID, class HashF = IdentityHash<C> >
struct HashIdentityLH
{
    typedef HashNodePair<C, U, HashF> NodeType;
    typedef HashsetEntry<NodeType, HashF> EntryType;
    typedef HashSetBase<NodeType, HashF, HashF, AllocatorLH<C, SID>, EntryType> HashSetType;
    HashSetType mHash;
    typedef typename HashSetType::ConstIterator ConstIterator;
    typedef typename HashSetType::Iterator Iterator;
    Iterator Begin() { return mHash.Begin(); }
    Iterator End() { return mHash.End(); }
    ConstIterator Begin() const { return mHash.Begin(); }
    ConstIterator End() const { return mHash.End(); }
    UPInt GetSize() const { return mHash.GetSize(); }
};

// @f4-second-body 0x142310530
// src: Kernel/SF_Array.h:111
template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    if (Policy.NeverShrinking() && newCapacity < GetCapacity())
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
            if (Allocator::IsMovable())
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, __FILE__, __LINE__);
            }
            else
            {
                T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                UPInt i, s;
                s = (Size < newCapacity) ? Size : newCapacity;
                for (i = 0; i < s; ++i)
                {
                    Allocator::Construct(&newData[i], Data[i]);
                    Allocator::Destruct(&Data[i]);
                }
                for (i = s; i < Size; ++i)
                {
                    Allocator::Destruct(&Data[i]);
                }
                Allocator::Free(Data);
                Data = newData;
            }
        }
        else
        {
            Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
        }
        Policy.SetCapacity(newCapacity);
    }
}

} // namespace Scaleform

namespace Scaleform {

// src: Kernel/SF_String.h:617
class StringDataPtr
{
    const char* pStr;
    UPInt       Size;
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}
    StringDataPtr(const StringDataPtr& p) : pStr(p.pStr), Size(p.Size) {}
    const char* ToCStr() const { return pStr; }
    UPInt GetSize() const { return Size; }
};
// src: Kernel/SF_MsgFormat.h:1672
UPInt Format(const StringDataPtr& sink, const char* fmt, ...);

// String: returned by value from GetCharRanges (hidden out-pointer); BuildStringFromRanges fills it.
class String
{
public:
    struct DataDesc
    {
        UPInt          Size;
        volatile SInt32 RefCount;   // volatile copied from Kernel/SF_String.h:82
        char           Data[1];
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    String() : pData(0) {}
    String(const String& s) : pData(s.pData) {}
    String& operator=(const String& s) { pData = s.pData; return *this; }
    void AppendString(const char* putf8str, SPInt len = -1); // src: Kernel/SF_String.h:219
    void operator += (const char* psrc) { AppendString(psrc); } // src: Kernel/SF_String.h:304
    ~String() { if (pData) Memory::Free((void*)((UPInt)pData & ~(UPInt)3)); }
};

} // namespace Scaleform

namespace Scaleform { namespace GFx {

namespace {
struct Range { UInt16 start, end; };
struct RangeLess { bool operator()(const Range& r1, const Range& r2) const { return r1.start < r2.start; } };
}

// @f4-second-body 0x1423092c0
// src: GFx/GFx_FontResource.cpp:839
// The surviving symbol names the folded GlyphRange array; carried as FUN_1423092c0
// so the call binds to that address.
static String FUN_1423092c0(const Array<Range>& ranges)
{
    String ret;
    char buff[512];
    int countPrinted = 0;
    bool lastPrinted = true;
    UInt16 start = 0;
    UPInt i = 0;
    for (; i < ranges.GetSize(); ++i)
    {
        if (i == 0)
        {
            start = ranges[i].start;
            lastPrinted = false;
        }
        else
        {
            if (ranges[i].start > ranges[i - 1].end + 1)
            {
                if (start == ranges[i - 1].end)
                    Format(StringDataPtr(buff, sizeof(buff)), "0x{0:x}", start);
                else
                    Format(StringDataPtr(buff, sizeof(buff)), "0x{0:x}-0x{1:x}", start, ranges[i - 1].end);
                lastPrinted = true;
                if (countPrinted)
                    ret += ", ";
                ret += buff;
                countPrinted++;
                if (countPrinted > 4)
                    break;
                start = ranges[i].start;
                lastPrinted = false;
            }
        }
    }
    if (!lastPrinted)
    {
        Format(StringDataPtr(buff, sizeof(buff)), "0x{0:x}-0x{1:x}", start, ranges[ranges.GetSize() - 1].end);
        if (countPrinted)
            ret += ", ";
        ret += buff;
    }
    if (i < ranges.GetSize())
        ret += " (truncated)";
    return ret;
}

class ShapeDataBase;
class TextureGlyphData;

// Scaleform::Render::Font: the polymorphic base FontData derives from. Its vptr is shared by
// FontData (single inheritance), so FontData's own members begin at 0x38 with no added vptr.
class Font
{
public:
    virtual ~Font();
private:
    char _rest[0x30];   // RefCount, Ascent/Descent/Leading/Flags, LowerCaseTop/UpperCaseTop, hRef
};

class FontData : public Font
{
public:
    typedef Scaleform::HashIdentityLH<UInt16, UInt16, StatMD_Fonts_Mem> CodeTableType;

    char*           Name;              // 0x38
    void*           pTGData;           // 0x40  Ptr<TextureGlyphData>
    struct { void* Data; UPInt Size; UPInt Policy; } Glyphs; // 0x48 ArrayLH<Ptr<ShapeDataBase>>
    CodeTableType   CodeTable;         // 0x60

    virtual String GetCharRanges() const;
};

String FontData::GetCharRanges() const
{
    Array<Range> ranges;
    CodeTableType::ConstIterator it = CodeTable.Begin();
    UInt16 rangeStart = 0, prevValue = 0;
    bool rangeStarted = false;
    while (it != CodeTable.End())
    {
        if (!rangeStarted)
        {
            rangeStart = it->First;
            rangeStarted = true;
        }
        else
        {
            if (prevValue != it->First - 1)
            {
                Range range;
                range.start = rangeStart;
                range.end = prevValue;
                ranges.PushBack(range);
                rangeStarted = false;
                continue;
            }
        }
        prevValue = it->First;
        ++it;
    }
    if (rangeStarted)
    {
        Range range;
        range.start = rangeStart;
        range.end = prevValue;
        ranges.PushBack(range);
    }
    Alg::QuickSort(ranges, RangeLess());
    return FUN_1423092c0(ranges);
}

}} // namespace Scaleform::GFx
}   // namespace f4m_14230a4f0
