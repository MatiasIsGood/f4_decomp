// src/f4staging/f4blk_142280000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142280090
namespace f4m_142280090 {
// src: PC_PDB_2019 0x142280090 (function name, class names)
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
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { ++RefCount; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, operator=); the assignments are forced inline, as the library declares them
    template <class T>
    class Ptr
    {
    public:
        __forceinline const Ptr& operator=(T* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        // takes over the reference the caller hands in
        __forceinline const Ptr& operator=(T& robj)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &robj;
            return *this;
        }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;

            // src: PDB 1.10.155 (base)
            struct HTMLImageTagDesc : public RefCountNTSImpl
            {
            };

            // src: PDB 1.10.155 (base, members, constructor, destructor, AddRef, Release, GetImageDesc, SetImageDesc)
            class TextFormat : public NewOverrideBase<74>
            {
            public:
                TextFormat(const TextFormat& src, Allocator* pallocator = 0);
                ~TextFormat();

                void AddRef() const { ++RefCount; }
                void Release() const
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                HTMLImageTagDesc* GetImageDesc() const;

                // 0x200: the image bit of the present mask
                void SetImageDesc(HTMLImageTagDesc* pimage)
                {
                    pImageDesc = pimage;
                    PresentMask |= 0x200;
                }

                Allocator* pAllocator;
                mutable unsigned int RefCount;
                uint8_t unknown00c[0x24];
                Ptr<HTMLImageTagDesc> pImageDesc;
                uint8_t unknown038[0x12];
                unsigned short PresentMask;
                uint8_t unknown04c[0x4];
            };

            // src: PDB 1.10.155 (AllocateTextFormat)
            class Allocator
            {
            public:
                TextFormat* AllocateTextFormat(const TextFormat& srcfmt);
            };

            // src: PDB 1.10.155 (members, GetAllocator, SetDefaultTextFormat)
            class StyledText
            {
            public:
                void SetDefaultTextFormat(const TextFormat& defaultTextFmt);

                uint8_t unknown000[0x38];
                Ptr<TextFormat> pDefaultTextFormat;

            protected:
                Allocator* GetAllocator() const;
            };

            void StyledText::SetDefaultTextFormat(const TextFormat& defaultTextFmt)
            {
                // the default format keeps no image
                if (defaultTextFmt.GetImageDesc())
                {
                    TextFormat textfmt = defaultTextFmt;
                    textfmt.SetImageDesc(0);
                    pDefaultTextFormat = *GetAllocator()->AllocateTextFormat(textfmt);
                }
                else
                {
                    pDefaultTextFormat = *GetAllocator()->AllocateTextFormat(defaultTextFmt);
                }
            }
        }
    }
}
}   // namespace f4m_142280090

// @f4 0x142280220
namespace f4m_142280220 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
extern "C++" MemoryHeap* DAT_146577eb0;
template <class C>
class Ptr {
public:
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator=(const Ptr& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
    C* pObject;
};
namespace Render { namespace Text {
class ParagraphFormat {
public:
    ~ParagraphFormat();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) { this->~ParagraphFormat(); DAT_146577eb0->Free(this); } }
    ParagraphFormat Merge(const ParagraphFormat& fmt) const;
    uint64_t unk00;
    int RefCount;   // 08
    uint8_t rest[0x24];
};
class Allocator { public: ParagraphFormat* AllocateParagraphFormat(const ParagraphFormat& srcfmt); };
class Paragraph {
public:
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    uint64_t unk00, unk08, unk10;
    Ptr<ParagraphFormat> pFormat;   // 18
    uint64_t unk20, unk28, unk30, unk38;
    uint32_t unk40;
    uint16_t ModCounter;            // 44
};
}}
}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x142280220
void Paragraph::SetFormat(Allocator* pallocator, const ParagraphFormat& fmt) {
    ParagraphFormat* pnewFmt;
    if (pFormat)
        pnewFmt = pallocator->AllocateParagraphFormat(pFormat->Merge(fmt));
    else
        pnewFmt = pallocator->AllocateParagraphFormat(fmt);
    Scaleform::Ptr<ParagraphFormat> pfmt = *pnewFmt;
    pFormat = pfmt;
    ++ModCounter;
}
}   // namespace f4m_142280220

// @f4 0x1422804d0
namespace f4m_1422804d0 {
// src: PC_PDB_2019 0x1422804d0 (function name, class names)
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

    // src: PDB 1.10.155 (members, copy constructor and the helpers named below)
    class Range
    {
    public:
        Range() : Index(0), Length(0) {}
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

    // src: PDB 1.10.155 (base, member, GetData, IsDataEqual)
    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData() : Range() {}

        T& GetData() { return Data; }
        bool IsDataEqual(const T& compared) const { return Data == compared; }

    private:
        T Data;
    };

    template <class T, class ArrayType> class RangeDataArray;

    // src: PDB 1.10.155 (member, Count, FindNearestRangeIndex, SetRange, Iterator and its members)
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

        void SetRange(const RangeType& range);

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

    // Gives the positions range.Index to range.NextIndex() - 1 the data of range: the ranges it covers are dropped,
    // the ones it overlaps are cut back (the one it falls inside is split in two), and the new range is joined with a
    // neighbour that ends or starts at its edge and holds the same data.
    void RangeDataArray<Ptr<Render::Text::TextFormat>,
                        ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >::
        SetRange(const RangeType& range)
    {
        if (Count() > 0)
        {
            Iterator it = GetIteratorByNearestIndex(range.Index);
            Iterator insertionPoint;

            if (it->Contains(range))
            {
                if (it->Index == range.Index)
                {
                    // same start: the old range keeps what follows the new one, or is replaced when nothing does
                    it->MoveIndex(range.Length);
                    if (it->IsEmpty())
                        *it = range;
                    else
                        it.InsertBefore(range);
                    insertionPoint = it;
                    ++it;
                }
                else if (it->NextIndex() > range.NextIndex())
                {
                    // strictly inside: the old range becomes a head and a tail around the new one
                    RangeType r = *it;
                    __int64 oldEnd = it->NextIndex();
                    it->ShrinkRange(oldEnd - range.Index);
                    r.MoveIndex(it->Length + range.Length);
                    it.InsertAfter(range);
                    ++it;
                    insertionPoint = it;
                    it.InsertAfter(r);
                    ++it;
                }
                else
                {
                    // same end: the old range keeps what precedes the new one
                    it->ShrinkRange(range.Length);
                    insertionPoint = ++it;
                    it.InsertBefore(range);
                    ++it;
                }
            }
            else if (it->Contains(range.Index))
            {
                // the new range starts inside this one and runs past its end
                it->ShrinkRange(it->NextIndex() - range.Index);
                insertionPoint = ++it;
                it.InsertBefore(range);
                ++it;
            }
            else
            {
                // the new range starts in a gap, before or after the nearest range
                if (it->CompareTo(range.Index) > 0)
                {
                    it.InsertBefore(range);
                    insertionPoint = it;
                }
                else
                {
                    it.InsertAfter(range);
                    insertionPoint = ++it;
                }
                ++it;
            }

            // drop every range the new one covers completely
            while (!it.IsFinished() && range.Contains(*it))
            {
                it.Remove();
            }
            // cut the start of the range the new one ends inside
            if (!it.IsFinished() && it->Contains(range.NextIndex() - 1))
            {
                it->MoveIndex(range.NextIndex() - it->Index);
            }

            // join with the range before: drop it when it was emptied, extend it when it ends here with the same data
            Iterator firstRangeIt = insertionPoint;
            --firstRangeIt;
            if (!firstRangeIt.IsFinished())
            {
                if (firstRangeIt->IsEmpty())
                {
                    --insertionPoint;
                    firstRangeIt.Remove();
                }
                else if (firstRangeIt->NextIndex() == range.Index && firstRangeIt->IsDataEqual(insertionPoint->GetData()))
                {
                    firstRangeIt->ExpandRange(range.Length);
                    insertionPoint.Remove();
                    insertionPoint = firstRangeIt;
                }
            }

            // the same with the range after
            Iterator following = insertionPoint;
            ++following;
            if (!following.IsFinished())
            {
                if (following->IsEmpty())
                    following.Remove();
                else if (insertionPoint->NextIndex() == following->Index && insertionPoint->IsDataEqual(following->GetData()))
                {
                    insertionPoint->ExpandRange(following->Length);
                    following.Remove();
                }
            }
        }
        else
        {
            Begin().InsertBefore(range);
        }
    }
}
}   // namespace f4m_1422804d0

// @f4 0x142280d60
namespace f4m_142280d60 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142280d60
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef short               SInt16;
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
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
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    void        operator =  (const String& src);
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const ;
     void    Release() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
    inline Ptr() : pObject(0)
    { }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
    Range(SPInt index, UPInt length)   { SetRange(index, length); }
    void    SetRange(SPInt index, UPInt length)
    {
        Index = index;
        Length = length;
    }
    bool    Contains(SPInt index) const         ;
};
template <class T>
class RangeData : public Range
{
    T       Data;
public:
    RangeData(SPInt index, UPInt length, const T& data):Range(index, length),Data(data) {}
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
    void SetRange(SPInt index, UPInt length, const T& data)
    {
        SetRange(TypedRangeData(index, length, data));
    }
    void SetRange(const TypedRangeData& range);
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
private:
    struct TableType
    {
    };
    TableType*  pTable;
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
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt16       PresentMask;
public:
    TextFormat(MemoryHeap* pheap = 0);
    ~TextFormat();
    void AddRef() const  { ++RefCount; }
    void Release() const { if (--RefCount == 0) delete this; }
    TextFormat Merge(const TextFormat& fmt) const;
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
};
template <class T>
class PtrCompare
{
};
class Allocator : public RefCountBaseNTS<Allocator, StatRender_Text_Mem>
{
protected:
    typedef HashSetLH<PtrCompare<TextFormat*>, TextFormat::HashFunctor,
                       TextFormat::HashFunctor, StatRender_Text_Mem> TextFormatStorageType;
    typedef HashSetLH<PtrCompare<ParagraphFormat*>, ParagraphFormat::HashFunctor,
                       ParagraphFormat::HashFunctor, StatRender_Text_Mem> ParagraphFormatStorageType;
    TextFormatStorageType       TextFormatStorage;
    ParagraphFormatStorageType  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;
public:
    MemoryHeap* GetHeap() const { return pHeap; }
    TextFormat* AllocateTextFormat(const TextFormat& srcfmt);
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
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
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
void Paragraph::SetTextFormat(Allocator* pallocator,
                                     const TextFormat& fmt,
                                     UPInt startPos,
                                     UPInt endPos)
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
        TextFormat format(pallocator->GetHeap());
        Ptr<TextFormat> pfmt;
        if (run.pFormat)
        {
            format = run.pFormat->Merge(fmt);
            pfmt = *pallocator->AllocateTextFormat(format);
        }
        else
        {
            pfmt = *pallocator->AllocateTextFormat(fmt);
        }
        UPInt newLen = Alg::PMin(UPInt(runLength - (curIndex - runIndex)), (UPInt)length);
        FormatInfo.SetRange(curIndex, newLen, pfmt);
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
}   // namespace f4m_142280d60
