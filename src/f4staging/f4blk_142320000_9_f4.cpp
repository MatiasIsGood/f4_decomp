// src/f4staging/f4blk_142320000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x142329110
namespace f4m_142329110 {
// memmove (the game calls it through this unnamed CRT thunk)
extern "C" void* FUN_142936d6e(void* dest, const void* src, unsigned __int64 count);

// Scaleform::Render::CacheAsBitmapFilter vftable
extern const void* const DAT_142eeafd8[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        template <class R>
        Ptr(const Ptr<R>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        ~Ptr() { if (pObject) pObject->Release(); }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorGH
    {
        static void Destruct(T* p) { p->~T(); }
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        void Clear() { Data.ResizeNoConstruct(&Data, 0); }
        UPInt GetSize() const { return Data.Size; }
        void PushBack(const ValueType& val)
        {
            Data.ResizeNoConstruct(&Data, Data.Size + 1);
            ArrayData::AllocatorType::Construct(&Data.Data[Data.Size - 1], val);
        }
        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
                Clear();
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                FUN_142936d6e(Data.Data + index, Data.Data + 1 + index, sizeof(ValueType) * (Data.Size - 1 - index));
                --Data.Size;
            }
        }

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    struct ArrayDataGH : public ArrayData<T, AllocatorGH<T, SID>, SizePolicy>
    {
        typedef T ValueType;
        typedef AllocatorGH<T, SID> AllocatorType;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class Array : public ArrayBase<ArrayDataGH<T, SID, SizePolicy> >
    {
    };

    namespace Render
    {
        enum FilterType
        {
            Filter_None,
            Filter_CacheAsBitmap = 11
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        // The game's CacheAsBitmapFilter vftable (DAT_142eeafd8) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) CacheAsBitmapFilter : public Filter
        {
        public:
            CacheAsBitmapFilter() : Filter(Filter_CacheAsBitmap) { *reinterpret_cast<const void* const**>(this) = DAT_142eeafd8; }
        };

        class FilterSet : public RefCountBaseV<FilterSet, 2>
        {
        public:
            void RemoveFilterAt(UPInt index);

            Array<Ptr<Filter>, 2, ArrayDefaultPolicy> Filters;
            bool Frozen;
            bool CacheAsBitmap;
            Ptr<CacheAsBitmapFilter> pCacheAsBitmapFilter;
        };

        // src: PC_PDB_2019 0x142329110
        void FilterSet::RemoveFilterAt(UPInt index)
        {
            Filters.RemoveAt(index);
            if (Filters.GetSize() == 0 && CacheAsBitmap)
            {
                if (!pCacheAsBitmapFilter)
                    pCacheAsBitmapFilter = *new CacheAsBitmapFilter();
                Filters.PushBack(pCacheAsBitmapFilter);
            }
        }
    }
}
}   // namespace f4m_142329110
