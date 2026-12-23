// src/f4staging/f4blk_142270000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422791f0
namespace f4m_1422791f0 {
// src: PC_PDB_2019 0x1422791f0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator==, operator=)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            pObject = original.pObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        bool operator==(const Ptr& compared) const { return pObject == compared.pObject; }

        const Ptr& operator=(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = original.pObject;
            return *this;
        }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (base, member, destructor, AddRef, Release)
            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();

                void AddRef() const { ++RefCount; }
                void Release() const
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                uint8_t unknown000[0x8];
                mutable unsigned int RefCount;
            };
        }
    }

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, ConstructArray, DestructArray, CopyArrayBackward): elements that may be moved
    // in memory, built and destroyed one by one
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place) { ::new (place) T; }
        static void Construct(void* place, const T& original) { ::new (place) T(original); }

        static void ConstructArray(void* place, unsigned __int64 number)
        {
            T* next = static_cast<T*>(place);
            for (unsigned __int64 done = 0; done < number; ++done, ++next)
                Construct(next);
        }

        // destroys number elements, the last one first
        static void DestructArray(T* first, unsigned __int64 number)
        {
            T* last = first + (number - 1);
            for (unsigned __int64 done = 0; done < number; ++done)
            {
                last->~T();
                --last;
            }
        }

        static void CopyArrayBackward(T* to, const T* from, unsigned __int64 number) { memmove(to, from, number * sizeof(T)); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > previousSize)
                Allocation::ConstructArray(this->Data + previousSize, newSize - previousSize);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], InsertAt, RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        // grows the array by one, moves the elements from index on up by one and builds a copy of val at index
        void InsertAt(unsigned __int64 index, const T& val)
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
            {
                Allocation::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
            }
            Allocation::Construct(Data.Data + index, val);
        }

        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, constructors and the helpers named below)
    class Range
    {
    public:
        Range() : Index(0), Length(0) {}
        Range(__int64 first, unsigned __int64 number) { SetRange(first, number); }
        Range(const Range& original) { SetRange(original); }

        void SetRange(__int64 first, unsigned __int64 number)
        {
            Index = first;
            Length = number;
        }
        void SetRange(const Range& original) { SetRange(original.Index, original.Length); }

        // moves the start forward by up to the whole length; the end stays where it was
        __int64 MoveIndex(__int64 steps)
        {
            if (steps > __int64(Length))
                steps = __int64(Length);
            Index += steps;
            Length = unsigned __int64(Length - steps);
            return Index;
        }

        // shortens the range from its end, never below empty
        unsigned __int64 ShrinkRange(unsigned __int64 amount)
        {
            if (amount > Length)
                Length = 0;
            else
                Length -= amount;
            return Length;
        }

        __int64 MoveRange(__int64 steps)
        {
            Index += steps;
            return Index;
        }

        unsigned __int64 ExpandRange(unsigned __int64 amount)
        {
            Length += amount;
            return Length;
        }

        __int64 NextIndex() const { return Index + Length; }
        __int64 LastIndex() const { return Index + Length - 1; }
        bool IsEmpty() const { return Length == 0; }

        bool Contains(__int64 where) const { return where >= Index && where <= LastIndex(); }
        bool Contains(const Range& inner) const { return inner.Index >= Index && inner.LastIndex() <= LastIndex(); }

        // zero inside the range, otherwise the distance to it: positive before it, negative after it
        int CompareTo(__int64 where) const
        {
            if (Contains(where))
                return 0;
            if (where < Index)
                return int(Index - where);
            else
                return int(LastIndex() - where);
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, constructors, GetData, IsDataEqual)
    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData() : Range() {}
        RangeData(__int64 first, unsigned __int64 number, const T& value) : Range(first, number), Data(value) {}

        T& GetData() { return Data; }
        bool IsDataEqual(const T& compared) const { return Data == compared; }

    private:
        T Data;
    };

    template <class T, class ArrayType> class RangeDataArray;

    // src: PDB 1.10.155 (member, Count, FindNearestRangeIndex, ClearRange, Iterator and its members)
    template <>
    class RangeDataArray<Ptr<Render::Text::TextFormat>,
                         ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >
    {
        // binary search for the range holding index, else the last range that starts before it
        unsigned __int64 FindNearestRangeIndex(__int64 index) const
        {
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

    public:
        typedef RangeData<Ptr<Render::Text::TextFormat> > RangeType;

        ArrayLH<RangeType, 2, ArrayDefaultPolicy> Ranges;

        unsigned __int64 Count() const { return Ranges.GetSize(); }
        RangeType& operator[](unsigned __int64 slot) { return Ranges[slot]; }

        void ClearRange(__int64 startPos, unsigned __int64 length);

        // a position in the array: Index runs from -1 (before the first range) to Count() (past the last one)
        class Iterator
        {
            friend class RangeDataArray;

            RangeDataArray* pArray;
            __int64 Index;

            explicit Iterator(RangeDataArray& owner) : pArray(&owner), Index(0) {}

            void InsertBefore(const RangeType& range) { pArray->Ranges.InsertAt(Index, range); }
            void InsertAfter(const RangeType& range) { pArray->Ranges.InsertAt(Index + 1, range); }
            void Remove()
            {
                if (Index >= 0 && unsigned __int64(Index) < pArray->Count())
                    pArray->Ranges.RemoveAt(Index);
            }

        public:
            Iterator(const Iterator& original) : pArray(original.pArray), Index(original.Index) {}
            Iterator() : pArray(0), Index(-1) {}

            Iterator& operator++()
            {
                if (Index < __int64(pArray->Count()))
                    ++Index;
                return *this;
            }
            Iterator& operator--()
            {
                if (Index >= 0)
                    --Index;
                return *this;
            }
            RangeType& operator*() { return (*pArray)[Index]; }
            RangeType* operator->() { return &(*pArray)[Index]; }

            // clamped to the first and the last range
            Iterator operator+(__int64 offset) const
            {
                Iterator moved(*this);
                if (Index + offset < 0)
                    moved.Index = 0;
                else if (unsigned __int64(Index + offset) >= pArray->Count())
                    moved.Index = pArray->Count() - 1;
                else
                    moved.Index += offset;
                return moved;
            }

            bool IsFinished() const { return Index < 0 || unsigned __int64(Index) >= pArray->Count(); }
        };

        Iterator Begin() { return Iterator(*this); }
        Iterator GetIteratorByNearestIndex(__int64 index) { return Begin() + FindNearestRangeIndex(index); }
    };


    // Clears the positions startPos to startPos + length - 1 (length all ones: to the end): the ranges inside are
    // dropped and the ones it overlaps are cut back, a range it falls inside split in two; nothing else moves.
    void RangeDataArray<Ptr<Render::Text::TextFormat>,
                        ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >::
        ClearRange(__int64 startPos, unsigned __int64 length)
    {
        if (Count() > 0)
        {
            Iterator it = GetIteratorByNearestIndex(startPos);
            // the source records a removal point it never reads; the game's code keeps the comparison it decides
            Iterator cutPoint;

            if (length == (unsigned __int64)-1)
                length = 0x7FFFFFFFFFFFFFFF - startPos;

            RangeType cleared(startPos, length, Ptr<Render::Text::TextFormat>());
            if (it->Contains(cleared))
            {
                if (it->Index == cleared.Index)
                {
                    // same start: the old range keeps what follows, or goes when nothing does
                    it->MoveIndex(cleared.Length);
                    cutPoint = it;
                    if (it->IsEmpty())
                        it.Remove();
                    else
                        ++it;
                }
                else if (it->NextIndex() > cleared.NextIndex())
                {
                    // strictly inside: the old range becomes a head and a tail around the gap
                    RangeType r = *it;
                    __int64 oldEnd = it->NextIndex();
                    it->ShrinkRange(oldEnd - cleared.Index);
                    r.MoveIndex(it->Length + cleared.Length);
                    ++it;
                    cutPoint = it;
                    it.InsertBefore(r);
                    ++it;
                }
                else
                {
                    // same end: the old range keeps what precedes the gap
                    it->ShrinkRange(cleared.Length);
                    cutPoint = ++it;
                    ++it;
                }
            }
            else if (it->Contains(cleared.Index))
            {
                // the cleared span starts inside this range and runs past its end
                it->ShrinkRange(it->NextIndex() - cleared.Index);
                cutPoint = ++it;
                ++it;
            }
            else
            {
                // the cleared span starts in a gap
                if (it->CompareTo(cleared.Index) > 0)
                {
                    cutPoint = it;
                    ++it;
                }
                else
                {
                    cutPoint = ++it;
                }
            }

            // drop every range the span covers completely
            while (!it.IsFinished() && cleared.Contains(*it))
            {
                it.Remove();
            }
            // cut the start of the range the span ends inside
            if (!it.IsFinished() && it->Contains(cleared.NextIndex() - 1))
            {
                it->MoveIndex(cleared.NextIndex() - it->Index);
            }
        }
    }
}
}   // namespace f4m_1422791f0

// @f4 0x142279520
namespace f4m_142279520 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142279520
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef __int64             SInt64;
typedef unsigned __int64    UInt64;
}
namespace Scaleform { namespace Alg {
template <typename T>   inline const T PMin(const T a, const T b)
{
    typedef char assertion_failed___FILE___74[2*!!(sizeof(T) == sizeof(UPInt))-1] ;;
    return (a < b) ? a : b;
}
}}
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
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
    bool    Contains(SPInt index) const         ;
};
template <class T>
class RangeData : public Range
{
    T       Data;
public:
    const T& GetData() const               { return Data; }
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
    UPInt FindNearestRangeIndex(SPInt index) const;
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    void ClearRange(SPInt index, UPInt length);
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    public:
        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        const TypedRangeData* operator->() const { return &(*pArray)[Index]; }
        ConstIterator operator+(SPInt delta) const
        {
            ConstIterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if (UPInt(Index + delta) >= pArray->Count())
                it.Index = pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
    ConstIterator Begin() const ;
    ConstIterator GetIteratorByNearestIndex(SPInt index) const;
};
template <class T, class Array>
typename RangeDataArray<T, Array>::ConstIterator RangeDataArray<T, Array>::GetIteratorByNearestIndex(SPInt index) const
{
    return Begin() + FindNearestRangeIndex(index);
}
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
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
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
public:
    ~TextFormat();
    void AddRef() const  { ++RefCount; }
    void Release() const { if (--RefCount == 0) delete this; }
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
template <class T>
class PtrCompare
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
    };
public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat>  pFormat;
        StyledTextRun& Set(const wchar_t* ptext, SPInt index, UPInt len, TextFormat* pfmt)
        {
            pText   = ptext;
            Index   = index;
            Length  = len;
            pFormat = pfmt;
            return *this;
        }
    };
    class FormatRunIterator
    {
        StyledTextRun                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        FormatRunIterator(const TextFormatArrayType& fmts, const TextBuffer& textHandle, UPInt index);
        inline bool IsFinished() const  { return CurTextIndex >= pText->GetSize(); }
        const StyledTextRun& operator* ();
        void operator++();
        void SetTextPos(UPInt newTextPos);
    };
public:
    FormatRunIterator GetIteratorAt(UPInt index) const;
    void ClearTextFormat(UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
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
namespace Scaleform {
namespace Render {
namespace Text {
void Paragraph::ClearTextFormat(UPInt startPos, UPInt endPos)
{
    FormatRunIterator it = GetIteratorAt(startPos);
    if (endPos < startPos) endPos = startPos;
    SPInt length = (endPos == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)) ? Scaleform::SInt64(0x7FFFFFFFFFFFFFFF) : endPos - startPos;
    while(length > 0 && !it.IsFinished())
    {
        const StyledTextRun& run = *it;
        const UPInt runIndex = run.Index, runLength = run.Length;
        SPInt curIndex;
        if (startPos > runIndex)
            curIndex = startPos;
        else
            curIndex = runIndex;
        UPInt newLen = Alg::PMin(UPInt(runLength - (curIndex - runIndex)), (UPInt)length);
        FormatInfo.ClearRange(curIndex, newLen);
        length -= newLen;
        it.SetTextPos(runIndex + runLength);
    }
    ++ModCounter;
}
Paragraph::FormatRunIterator Paragraph::GetIteratorAt(UPInt index) const
{
    return FormatRunIterator(FormatInfo, Text, index);
}
Paragraph::FormatRunIterator::FormatRunIterator
    (const TextFormatArrayType& fmts, const TextBuffer& textHandle, UPInt index)
:   pFormatInfo(&fmts), FormatIterator(pFormatInfo->GetIteratorByNearestIndex(index)),
    pText(&textHandle), CurTextIndex(0)
{
    if (!FormatIterator.IsFinished())
    {
        if (!FormatIterator->Contains((SPInt)index))
        {
            if ((SPInt)index > FormatIterator->Index)
            {
                CurTextIndex = (UPInt)FormatIterator->Index;
                CurTextIndex += FormatIterator->Length;
                ++FormatIterator;
            }
        }
        else
        {
            CurTextIndex = (UPInt)FormatIterator->Index;
        }
    }
}
const Paragraph::StyledTextRun& Paragraph::FormatRunIterator::operator* ()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < (UPInt)fmtRange.Index)
        {
            return PlaceHolder.Set(pText->ToWStr() + CurTextIndex,
                                   CurTextIndex, fmtRange.Index - CurTextIndex, 0);
        }
        else
        {
            return PlaceHolder.Set(pText->ToWStr() + fmtRange.Index,
                fmtRange.Index, fmtRange.Length, fmtRange.GetData());
        }
    }
    return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, pText->GetSize() - CurTextIndex, 0);
}
void Paragraph::FormatRunIterator::operator++()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < UPInt(fmtRange.Index))
        {
            CurTextIndex = fmtRange.Index;
        }
        else
        {
            CurTextIndex += fmtRange.Length;
            ++FormatIterator;
        }
    }
    else
        CurTextIndex = pText->GetSize();
}
void Paragraph::FormatRunIterator::SetTextPos(UPInt newTextPos)
{
    while(!IsFinished())
    {
        const Paragraph::StyledTextRun& stRun = *(*this);
        if (stRun.Index >= (SPInt)newTextPos)
            break;
        operator++();
    }
}
}}}
}   // namespace f4m_142279520

// @f4 0x142279bc0
namespace f4m_142279bc0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, Paragraph::Copy
// src: PC_PDB_2019 0x142279bc0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* p);
};

extern MemoryHeap* DAT_146577eb0;

namespace Alg {
template<class T> inline const T PMin(const T a, const T b) { return (a < b) ? a : b; }
}

template<class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    Ptr& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator = (C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C* pObject;
};

struct ArrayDefaultPolicy { UPInt Capacity; };

template<class T, int SID, class Policy>
class ArrayLH
{
public:
    T* Data;
    UPInt Size;
    Policy ArrayPolicy;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt index) { return Data[index]; }
    const T& operator[](UPInt index) const { return Data[index]; }
};

class Range
{
public:
    SPInt Index;
    UPInt Length;
};

template<class T>
class RangeData : public Range
{
    T Data;
public:
    RangeData() {}
    RangeData(SPInt index, UPInt length, const T& data) { Index = index; Length = length; Data = data; }
    T& GetData() { return Data; }
    const T& GetData() const { return Data; }
};

template<class T, class Array>
class RangeDataArray
{
public:
    typedef RangeData<T> TypedRangeData;
    typedef Array RangeArrayType;

    RangeArrayType Ranges;

    TypedRangeData& operator[](UPInt position) { return Ranges[position]; }
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }

    void FUN_14227a620(SPInt index, UPInt length);
    void FUN_14227f640(SPInt index, UPInt length);
    void FUN_1422804d0(const RangeData<T>& rd);
    void ExpandRange(SPInt index, UPInt length) { FUN_14227a620(index, length); }
    void RemoveRange(SPInt index, UPInt length) { FUN_14227f640(index, length); }
    void SetRange(const RangeData<T>& rd) { FUN_1422804d0(rd); }
    void SetRange(SPInt index, UPInt length, const T& data)
    {
        RangeData<T> rd(index, length, data);
        SetRange(rd);
    }

    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt Index;
    public:
        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
};

namespace Render { namespace Text {

class TextFormat
{
public:
    ~TextFormat();
    char pad0[8];
    int RefCount;
    char pad1[0x50 - 12];
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            this->~TextFormat();
            DAT_146577eb0->Free(this);
        }
    }
};

typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > TextFormatArrayType;
typedef RangeData<Ptr<TextFormat> > TextFormatRunType;

class Paragraph
{
public:
    class TextBuffer
    {
        wchar_t* pText;
        UPInt Size;
        UPInt Allocated;
    public:
        wchar_t* ToWStr() const { return pText; }
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const
        {
            if (!pText || pos >= Size)
                return 0;
            return &pText[pos];
        }
    };

    struct StyledTextRun
    {
        const wchar_t* pText;
        SPInt Index;
        UPInt Length;
        Ptr<TextFormat> pFormat;

        StyledTextRun() : pText(0), Index(0), Length(0) {}
        StyledTextRun(const wchar_t* ptext, SPInt index, UPInt len, TextFormat* pfmt)
        { Set(ptext, index, len, pfmt); }

        StyledTextRun& FUN_14227fea0(const wchar_t* ptext, SPInt index, UPInt len, TextFormat* pfmt);
        StyledTextRun& Set(const wchar_t* ptext, SPInt index, UPInt len, TextFormat* pfmt)
        {
            pText = ptext;
            Index = index;
            Length = len;
            pFormat = pfmt;
            return *this;
        }
    };

    class FormatRunIterator
    {
        StyledTextRun PlaceHolder;
        const TextFormatArrayType* pFormatInfo;
        TextFormatArrayType::ConstIterator FormatIterator;
        const TextBuffer* pText;
        UPInt CurTextIndex;
    public:
        FormatRunIterator(const TextFormatArrayType& fmts, const TextBuffer& textHandle, UPInt index);
        FormatRunIterator(const FormatRunIterator& orig);

        inline bool IsFinished() const { return CurTextIndex >= pText->GetSize(); }

        const StyledTextRun& operator* ()
        {
            if (!FormatIterator.IsFinished())
            {
                const TextFormatRunType& fmtRange = *FormatIterator;
                if (CurTextIndex < (UPInt)fmtRange.Index)
                {
                    return PlaceHolder.Set(pText->ToWStr() + CurTextIndex,
                                           CurTextIndex, fmtRange.Index - CurTextIndex, 0);
                }
                else
                {
                    return PlaceHolder.FUN_14227fea0(pText->ToWStr() + fmtRange.Index,
                        fmtRange.Index, fmtRange.Length, fmtRange.GetData().GetPtr());
                }
            }
            return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, pText->GetSize() - CurTextIndex, 0);
        }

        void operator++()
        {
            if (!FormatIterator.IsFinished())
            {
                const TextFormatRunType& fmtRange = *FormatIterator;
                if (CurTextIndex < UPInt(fmtRange.Index))
                {
                    CurTextIndex = fmtRange.Index;
                }
                else
                {
                    CurTextIndex += fmtRange.Length;
                    ++FormatIterator;
                }
            }
            else
                CurTextIndex = pText->GetSize();
        }

        void SetTextPos(UPInt newTextPos)
        {
            while (!IsFinished())
            {
                const Paragraph::StyledTextRun& stRun = *(*this);
                if (stRun.Index >= (SPInt)newTextPos)
                    break;
                operator++();
            }
        }
    };

    FormatRunIterator GetIteratorAt(UPInt index) const
    {
        return FormatRunIterator(FormatInfo, Text, index);
    }

    class TextAllocator { public: TextFormat* FUN_14226ef60(const TextFormat& fmt); TextFormat* AllocateTextFormat(const TextFormat& fmt) { return FUN_14226ef60(fmt); } };
    void FUN_14227dd40(TextAllocator* pallocator, const wchar_t* pstr, UPInt pos, UPInt length);
    void InsertString(TextAllocator* pallocator, const wchar_t* pstr, UPInt pos, UPInt length) { FUN_14227dd40(pallocator, pstr, pos, length); }
    bool HasTermNull() const
    {
        UPInt l = Text.GetSize();
        return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
    }
    UPInt GetLength() const
    {
        UPInt len = Text.GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
    const wchar_t* GetText() const { return Text.ToWStr(); }
    void SetTermNullFormat()
    {
        if (HasTermNull())
        {
            UPInt len = GetLength();
            FormatInfo.ExpandRange(len, 1);
            FormatInfo.RemoveRange(len + 1, 1);
        }
    }
    void Copy(TextAllocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt length);

    TextBuffer Text;
    Ptr<TextFormat> pFormat;
    TextFormatArrayType FormatInfo;
    UPInt StartIndex;
    unsigned UniqueId;
    unsigned short ModCounter;
};

void Paragraph::Copy(TextAllocator* pallocator, const Paragraph& psrcPara,
                     UPInt startSrcIndex, UPInt startDestIndex, UPInt length)
{
    if (length > 0)
    {
        InsertString(pallocator, psrcPara.GetText() + startSrcIndex, startDestIndex, length);
        FormatRunIterator fmtIt = psrcPara.GetIteratorAt(startSrcIndex);
        UPInt remainingLen = length;
        for(; !fmtIt.IsFinished() && remainingLen > 0; ++fmtIt)
        {
            const Paragraph::StyledTextRun& run = *fmtIt;

            SPInt idx;
            UPInt len;
            if (run.Index < SPInt(startSrcIndex))
            {
                idx = 0;
                len = run.Length - (startSrcIndex - run.Index);
            }
            else
            {
                idx = run.Index - startSrcIndex;
                len = run.Length;
            }
            len = Alg::PMin(len, remainingLen);
            if (run.pFormat)
            {
                Ptr<TextFormat> pfmt = *pallocator->AllocateTextFormat(*run.pFormat);
                FormatInfo.SetRange(startDestIndex + idx, len, pfmt);
            }
            remainingLen -= len;
        }
        SetTermNullFormat();
        ++ModCounter;
    }
}

} } }
}   // namespace f4m_142279bc0
