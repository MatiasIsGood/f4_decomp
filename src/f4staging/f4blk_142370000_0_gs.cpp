// src/f4staging/f4blk_142370000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142370070
namespace f4m_142370070 {
namespace Scaleform {
namespace Alg {
struct StrokerEdgeType { uint64_t a; };

template <class T, int PageSh>
struct ArrayPaged_142370070 {
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    T** Pages;

    T& operator[](size_t i) {
        return Pages[i >> PageShift][i & PageMask];
    }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x142370070
void QuickSortSliced_142370070(
    ArrayPaged_142370070<StrokerEdgeType, 4>& arr,
    size_t start,
    size_t end,
    bool (*less)(const StrokerEdgeType&, const StrokerEdgeType&)) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_142370070

// @f4 0x1423704e0
namespace f4m_1423704e0 {
namespace Scaleform {
namespace Alg {
struct TmpEdgeAAType { uint64_t a, b, c; };

template <class T, int PageSh>
struct ArrayPaged_1423704e0 {
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    T** Pages;

    T& operator[](size_t i) {
        return Pages[i >> PageShift][i & PageMask];
    }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1423704e0
void QuickSortSliced_1423704e0(
    ArrayPaged_1423704e0<TmpEdgeAAType, 3>& arr,
    size_t start,
    size_t end,
    bool (*less)(const TmpEdgeAAType&, const TmpEdgeAAType&)) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_1423704e0

// @f4 0x142370a70
namespace f4m_142370a70 {
namespace Scaleform {
namespace Alg {
struct MonoChainType;
struct ArrayUnsafe_Mono {
    uint64_t unk00;
    uint64_t unk08;
    MonoChainType** Data;
    MonoChainType*& operator[](size_t i) { return Data[i]; }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x142370a70
void QuickSortSliced_142370a70(
    ArrayUnsafe_Mono& arr,
    size_t start,
    size_t end,
    bool (*less)(const MonoChainType*, const MonoChainType*)) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_142370a70

// @f4 0x142370cf0
namespace f4m_142370cf0 {
// src: PC_PDB_2019 0x142370cf0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members)
        struct TessVertex
        {
            float x;
            float y;
            unsigned int Idx;
            unsigned short Styles[2];
            unsigned short Flags;
            unsigned short Mesh;
        };

        // src: PDB 1.10.155 (members, operator[]): pages of 1 << Shift elements
        template <class T, unsigned int Shift, unsigned int PoolGrowth>
        class ArrayPaged
        {
        public:
            const T& operator[](unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (ArrayAdaptor: members, operator[]): a view of one paged array of the set
        template <class T, unsigned int PageSh, unsigned int PtrPoolInc>
        class ArrayJagged
        {
        public:
            class ArrayAdaptor
            {
            public:
                const T& operator[](unsigned __int64 index) const
                {
                    return Pages[index >> PageSh][index & ((1 << PageSh) - 1)];
                }
                T& operator[](unsigned __int64 index) { return Pages[index >> PageSh][index & ((1 << PageSh) - 1)]; }

            private:
                unsigned __int64 Size;
                T** Pages;
            };
        };

        // src: PDB 1.10.155 (TriangleType, CmpVer1: members, methods)
        class Tessellator
        {
        public:
            struct MonoVertexType;

            // a triangle by its vertex pointers while tessellating, by its vertex indices afterwards
            struct TriangleType
            {
                union
                {
                    struct
                    {
                        MonoVertexType* v1;
                        MonoVertexType* v2;
                        MonoVertexType* v3;
                    } m;
                    struct
                    {
                        unsigned int v1;
                        unsigned int v2;
                        unsigned int v3;
                    } t;
                } d;
            };

            // orders triangles by their first vertex: by y, then by x
            struct CmpVer1
            {
                const ArrayPaged<TessVertex, 4, 16>& Ver;

                bool operator()(const TriangleType& first, const TriangleType& second) const
                {
                    const TessVertex& firstVertex = Ver[first.d.t.v1];
                    const TessVertex& secondVertex = Ver[second.d.t.v1];
                    if (firstVertex.y != secondVertex.y)
                        return firstVertex.y < secondVertex.y;
                    return firstVertex.x < secondVertex.x;
                }

            private:
                void operator=(CmpVer1&);
            };
        };
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (Swap and its parameters)
        template <typename T>
        inline void Swap(T& a, T& b)
        {
            T saved(a);
            a = b;
            b = saved;
        }

        template <class Array, class Less>
        void QuickSortSliced(Array& arr, unsigned __int64 start, unsigned __int64 end, Less less);

        // Sorts arr[start, end) with less: quicksort on a range stack (the middle element as pivot, the smaller part
        // first, the larger pushed), insertion sort below the threshold.
        template <>
        void QuickSortSliced<Render::ArrayJagged<Render::Tessellator::TriangleType, 4, 16>::ArrayAdaptor,
                             Render::Tessellator::CmpVer1>(
            Render::ArrayJagged<Render::Tessellator::TriangleType, 4, 16>::ArrayAdaptor& arr, unsigned __int64 start,
            unsigned __int64 end, Render::Tessellator::CmpVer1 less)
        {
            // src: PDB 1.10.155 (enumerator)
            enum
            {
                Threshold = 9
            };

            if (end - start < 2)
                return;

            __int64 stack[80];
            __int64* stackTop = stack;
            __int64 low = (__int64)start;
            __int64 high = (__int64)end;

            for (;;)
            {
                __int64 count = high - low;
                __int64 left, right, middle;

                if (count > Threshold)
                {
                    middle = low + count / 2;
                    Swap(arr[low], arr[middle]);

                    left = low + 1;
                    right = high - 1;

                    // order arr[left] <= arr[low] <= arr[right]
                    if (less(arr[right], arr[left]))
                        Swap(arr[right], arr[left]);
                    if (less(arr[low], arr[left]))
                        Swap(arr[low], arr[left]);
                    if (less(arr[right], arr[low]))
                        Swap(arr[right], arr[low]);

                    for (;;)
                    {
                        do
                            left++;
                        while (less(arr[left], arr[low]));
                        do
                            right--;
                        while (less(arr[low], arr[right]));

                        if (left > right)
                            break;

                        Swap(arr[left], arr[right]);
                    }

                    Swap(arr[low], arr[right]);

                    // push the larger part, go on with the smaller
                    if (right - low > high - left)
                    {
                        stackTop[0] = low;
                        stackTop[1] = right;
                        low = left;
                    }
                    else
                    {
                        stackTop[0] = left;
                        stackTop[1] = high;
                        high = right;
                    }
                    stackTop += 2;
                }
                else
                {
                    // a short range: insertion sort
                    right = low;
                    left = right + 1;

                    for (; left < high; right = left, left++)
                    {
                        for (; less(arr[right + 1], arr[right]); right--)
                        {
                            Swap(arr[right + 1], arr[right]);
                            if (right == low)
                                break;
                        }
                    }
                    if (stackTop > stack)
                    {
                        stackTop -= 2;
                        low = stackTop[0];
                        high = stackTop[1];
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142370cf0
