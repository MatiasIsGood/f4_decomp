// src/f4staging/f4blk_142360000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14236f050
namespace f4m_14236f050 {
// src: PC_PDB_2019 0x14236f050 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (class)
        class Tessellator
        {
        public:
            // src: PDB 1.10.155 (members)
            struct IntersectionType
            {
                unsigned pos1;
                unsigned pos2;
                float y;
            };
        };

        // src: PDB 1.10.155 (members, the page enumerators, operator[] and its parameter): an array kept in pages of
        // 1 << PageShift elements
        template <class Element, unsigned PageBits, unsigned PoolStep>
        class ArrayPaged
        {
        public:
            enum PageScale_e
            {
                PageShift = PageBits,
                PageSize = 1 << PageShift,
                PageMask = PageSize - 1
            };

            Element& operator[](unsigned __int64 i) { return Pages[i >> PageShift][i & PageMask]; }
            const Element& operator[](unsigned __int64 i) const { return Pages[i >> PageShift][i & PageMask]; }

        private:
            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            Element** Pages;
        };
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (function name and parameters)
        template <class Element>
        inline void Swap(Element& a, Element& b)
        {
            Element held(a);
            a = b;
            b = held;
        }

        template <class Sequence, class Ordering>
        void InsertionSortSliced(Sequence& arr, unsigned __int64 start, unsigned __int64 end, Ordering less);

        // Sorts the elements start .. end - 1 of arr (end is exclusive) by insertion: each element in turn is swapped
        // down while less says it goes before its neighbour.
        template <>
        void InsertionSortSliced<Render::ArrayPaged<Render::Tessellator::IntersectionType, 4, 4>,
                                 bool (*)(const Render::Tessellator::IntersectionType&,
                                          const Render::Tessellator::IntersectionType&)>(
            Render::ArrayPaged<Render::Tessellator::IntersectionType, 4, 4>& arr, unsigned __int64 start,
            unsigned __int64 end,
            bool (*less)(const Render::Tessellator::IntersectionType&, const Render::Tessellator::IntersectionType&))
        {
            unsigned __int64 compared = start;
            unsigned __int64 inserted = compared + 1;

            for (; inserted < end; compared = inserted, inserted++)
            {
                for (; less(arr[compared + 1], arr[compared]); compared--)
                {
                    Swap(arr[compared + 1], arr[compared]);
                    if (compared <= start)
                    {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14236f050

// @f4 0x14236f1f0
namespace f4m_14236f1f0 {
uint64_t FUN_1423738b0(float, float, float, float, float, float);

void FUN_14236f1f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value2 = *reinterpret_cast<const float*>(arg3);
    const float value3 = *reinterpret_cast<const float*>(arg2 + 0x4);
    const float value4 = *reinterpret_cast<const float*>(arg2);
    const float value5 = *reinterpret_cast<const float*>(arg1);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x4);
    FUN_1423738b0(value5, value6, value4, value3, value2, value1);
    return;
}
}   // namespace f4m_14236f1f0

// @f4 0x14236f230
namespace f4m_14236f230 {
void FUN_14236f290(void* apThis, int aiA, void* apB, void* apC, void* apD);

void FUN_14236f230(void** apThis, void* apA, void* apB)
{
	FUN_14236f290(apThis, 0, apThis[1], apA, apB);
}
}   // namespace f4m_14236f230

// @f4 0x14236f250
namespace f4m_14236f250 {
void FUN_14236f340(void* apThis, int aiA, void* apB, void* apC, void* apD);

void FUN_14236f250(void** apThis, void* apA, void* apB)
{
	FUN_14236f340(apThis, 0, apThis[1], apA, apB);
}
}   // namespace f4m_14236f250

// @f4 0x14236f270
namespace f4m_14236f270 {
void FUN_14236f3f0(void* apThis, int aiA, void* apB, void* apC, void* apD);

void FUN_14236f270(void** apThis, void* apA, void* apB)
{
	FUN_14236f3f0(apThis, 0, apThis[1], apA, apB);
}
}   // namespace f4m_14236f270

// @f4 0x14236f290
namespace f4m_14236f290 {
struct Elem16 {
    uint64_t a;
    uint64_t b;
};

struct Deque16 {
    char pad[0x20];
    Elem16** map;

    Elem16* At(int64_t i) { return &map[(uint64_t)i >> 4][i & 0xf]; }
};

typedef bool (*Pred16)(const Elem16*, const void*);

int64_t FUN_14236f290(Deque16* d, int64_t first, int64_t last, const void* value, Pred16 pred)
{
    int64_t count = last - first;
    while (count > 0) {
        int64_t half = count >> 1;
        int64_t mid = first + half;
        if (pred(d->At(mid), value)) {
            first = mid + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_14236f290

// @f4 0x14236f340
namespace f4m_14236f340 {
typedef bool (*CompareFn_14236f340)(void* item, int key);

struct Container_14236f340
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void*** buckets;   
};

int64_t FUN_14236f340(Container_14236f340* self, int64_t low, int64_t high, int* key, CompareFn_14236f340 compare)
{
    int64_t count = high - low;
    int64_t index = low;

    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t mid = half + index;

        void*** bucket = self->buckets;
        void* item = &bucket[(uint64_t)mid >> 4][mid & 0xf];

        if (compare(item, *key))
        {
            index = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }

    return index;
}
}   // namespace f4m_14236f340

// @f4 0x14236f3f0
namespace f4m_14236f3f0 {
struct SearchContainer_14236f3f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void*** blocks;   
};

typedef bool (*SearchPredicate_14236f3f0)(void* element, void* context);

int64_t FUN_14236f3f0(SearchContainer_14236f3f0* container, int64_t low, int64_t high, void* context, SearchPredicate_14236f3f0 predicate)
{
    int64_t count = high - low;
    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t mid = half + low;
        void** block = container->blocks[(uint64_t)mid >> 4];
        void* element = &block[mid & 0xf];
        if (predicate(element, context))
        {
            low = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }
    return low;
}
}   // namespace f4m_14236f3f0

// @f4 0x14236f4a0
namespace f4m_14236f4a0 {
namespace Scaleform {
namespace Render {
namespace Tessellator {

// One end of a pending tessellation edge.
struct PendingEndType {
    unsigned int vertex;
    void* monotone;
};

} // namespace Tessellator

namespace LineIteratorDetail {

struct PendingArray {
    unsigned char padding[0x20];
    Tessellator::PendingEndType** pages;

    Tessellator::PendingEndType& operator[](unsigned __int64 i)
    {
        Tessellator::PendingEndType* page = pages[i >> 4];
        return page[i & 0xf];
    }
};

struct LineIterator {
    PendingArray& elements;
    unsigned int index;
    unsigned int num;
    unsigned int vertexRightmost;
    unsigned char padding[4];
    Tessellator::PendingEndType* chain;
    unsigned int vertexLeft;
    unsigned int vertexRight;
    unsigned int style;
    bool flagFirst;
};

} // namespace LineIteratorDetail
} // namespace Render
} // namespace Scaleform

// FUN_14236f4a0
bool FUN_14236f4a0(Scaleform::Render::LineIteratorDetail::LineIterator* self,
                   int (*style)(const Scaleform::Render::Tessellator::PendingEndType*))
{
    using namespace Scaleform::Render;

    self->flagFirst = false;
    if (self->num) {
        --self->num;
        self->vertexLeft = self->vertexRight;
        self->chain = &self->elements[self->index++];
        self->vertexRight = self->num ? self->elements[self->index].vertex : self->vertexRightmost;
        self->style = style(self->chain);
        return true;
    }
    return false;
}
}   // namespace f4m_14236f4a0

// @f4 0x14236f550
namespace f4m_14236f550 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        class LinearHeap;

        template <class T, unsigned PageSh, unsigned PtrPoolInc>
        class ArrayPaged
        {
        public:
            enum
            {
                PageShift = PageSh,
                PageSize = 1 << PageShift,
                PageMask = PageSize - 1
            };

            T& operator[](UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
            const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

            LinearHeap* pHeap;
            UPInt Size;
            UPInt NumPages;
            UPInt MaxPages;
            T** Pages;
        };

        class Tessellator
        {
        public:
            struct MonoChainType;
            struct MonotoneType;

            struct ScanChainType
            {
                MonoChainType* chain;
                MonotoneType* monotone;
                unsigned vertex;
            };
        };

        template <class ArrayType>
        struct TessBaseLineIterator
        {
            template <class GetStyleFunc>
            bool Next(GetStyleFunc getStyle);

            ArrayType& Elements;
            unsigned Index;
            unsigned Num;
            unsigned VertexRightmost;
            Tessellator::ScanChainType* Chain;
            unsigned VertexLeft;
            unsigned VertexRight;
            unsigned Style;
            bool FlagFirst;
        };

        // src: PC_PDB_2019 0x14236f550
        template <class ArrayType>
        template <class GetStyleFunc>
        bool TessBaseLineIterator<ArrayType>::Next(GetStyleFunc getStyle)
        {
            FlagFirst = false;
            if (Num)
            {
                --Num;
                VertexLeft = VertexRight;
                Chain = &Elements[Index++];
                VertexRight = Num ? Elements[Index].vertex : VertexRightmost;
                Style = getStyle(Chain);
                return true;
            }
            return false;
        }

        typedef int (*ScanChainStyleFunc)(const Tessellator::ScanChainType*);
        template bool TessBaseLineIterator<ArrayPaged<Tessellator::ScanChainType, 4, 8> >::Next<ScanChainStyleFunc>(ScanChainStyleFunc);
    }
}
}   // namespace f4m_14236f550

// @f4 0x14236f600
namespace f4m_14236f600 {
// Sorts a paged array of unsigned indices by handing the full range to the sliced quicksort.
// Scaleform::Alg::QuickSort<Scaleform::Render::ArrayPaged<unsigned int,4,16>,Scaleform::Render::Tessellator::CmpScanbeams>  // src: PDB 1.10.155

// Scaleform::Render::ArrayPaged<unsigned int,4,16>  // src: PDB 1.10.155
struct ArrayPaged
{
    void* data;
    uint64_t Size;   // 0x08
};

// Scaleform::Render::Tessellator::CmpScanbeams  // src: PDB 1.10.155
struct CmpScanbeams
{
    uint64_t context;   // 0x00
};

void FUN_14236f680(ArrayPaged* arr, int32_t first, uint64_t count, CmpScanbeams less);

void FUN_14236f600(ArrayPaged* arr, CmpScanbeams less)
{
    FUN_14236f680(arr, 0, arr->Size, less);
}
}   // namespace f4m_14236f600

// @f4 0x14236f660
namespace f4m_14236f660 {
// The value forwarded to the callee; passed by value.
struct Arg
{
    void* value;
};

extern "C" void FUN_142370cf0(void* self, int32_t mode, void* value, Arg arg);

// Forwards the stored value with a zero mode selector.
extern "C" void FUN_14236f660(void* self, Arg arg)
{
    FUN_142370cf0(self, 0, *(void**)self, arg);
}
}   // namespace f4m_14236f660
