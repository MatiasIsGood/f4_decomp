// src/f4staging/f4blk_1419f0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419f5080
namespace f4m_1419f5080 {
namespace hkgpCgo {
struct ClusterData {
    float m_errorRange[2];
    int m_numVertices;
};
}
namespace hkAlgorithm {
template<class T> class less {};
template<class T, class L> void quickSortRecursive(T*, int, int, L);
// src: PC_PDB_2019 0x1419f5080
// src: Havok 2014.1.0 SDK
template<> void quickSortRecursive<hkgpCgo::ClusterData, less<hkgpCgo::ClusterData> >(hkgpCgo::ClusterData* pArr, int d, int h, less<hkgpCgo::ClusterData> cmpLess)
{
    int i, j;
    __declspec(align(16)) hkgpCgo::ClusterData str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (pArr[j].m_errorRange[0] < str.m_errorRange[0]) { j++; }
        while (str.m_errorRange[0] < pArr[i].m_errorRange[0]) { i--; }
        if (i >= j) {
            if (i != j) {
                __declspec(align(16)) hkgpCgo::ClusterData zal;
                hkgpCgo::ClusterData& pi = pArr[i];
                hkgpCgo::ClusterData& pj = pArr[j];
                zal = pi; pi = pj; pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) quickSortRecursive(pArr, d, i, cmpLess);
    if (j < h) { d = j; goto begin; }
}
}
}   // namespace f4m_1419f5080

// @f4 0x1419f52b0
namespace f4m_1419f52b0 {
namespace hkgpCgoInternal
{
    struct Set
    {
        bool operator>(const Set& other) const { return m_error > other.m_error; }

        float m_error;
        int   m_index;
    };
}

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class greater
    {
    public:
        bool operator()(const T& a, const T& b) { return a > b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1419f52b0
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkgpCgoInternal::Set Set;
    template void quickSortRecursive<Set, greater<Set> >(Set* pArr, int d, int h, greater<Set> cmpLess);
}
}   // namespace f4m_1419f52b0
