// src/f4staging/f4blk_141a80000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a84ca0
namespace f4m_141a84ca0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalBuffer.h,
// Common/Base/Container/LocalArray/hkLocalArray.h,
// Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl,
// Common/Base/Math/Util/hkVector2fUtil.h
// src: PC_PDB_2019 0x141a84ca0

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
    public:
        __forceinline T& operator[](int i) { return m_data[i]; }
        __forceinline const T& operator[](int i) const { return m_data[i]; }
        __forceinline T* begin() { return m_data.val(); }
        __forceinline const T* begin() const { return m_data.val(); }

    protected:
        __forceinline hkFixedArray() {}

        hkPadSpu<T*> m_data;
        hkPadSpu<int> m_size;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalBuffer.h
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
    public:
        __forceinline hkLocalBuffer(int capacity, const char* what = 0)
        {
            this->m_data = hkAllocateStack<T>(capacity);
            this->m_size = capacity;
        }

        __forceinline ~hkLocalBuffer()
        {
            hkDeallocateStack(this->m_data.val(), this->m_size.val());
        }

        __forceinline int getSize() const { return this->m_size.val(); }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
    public:
        __forceinline hkLocalArray(int capacity)
            : m_initialCapacity(capacity)
        {
            this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
            this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
            m_localMemory = this->m_data;
        }

        __forceinline ~hkLocalArray()
        {
            if (wasReallocated() != true)
            {
                this->clear();
            }
            hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
        }

        __forceinline hkBool wasReallocated() const
        {
            return m_localMemory != this->m_data;
        }

        T* m_localMemory;
        int m_initialCapacity;
};

namespace hkAlgorithm
{
    // src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    // src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.inl
    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}

namespace hkVector2Util
{

namespace
{
    // src: Havok 2013.2.0 SDK, Common/Base/Math/Util/hkVector2fUtil.cpp
    struct IndexedLess
    {
        IndexedLess(const hkArrayBase<hkVector2f>& a) : m_a(a) {}
        hkBool32 operator()(int i, int j)
        {
            const hkVector2f& pi = m_a[i];
            const hkVector2f& pj = m_a[j];
            return pi.x < pj.x || (pi.x == pj.x && pi.y < pj.y);
        }
        const hkArrayBase<hkVector2f>& m_a;
    };
} // namespace

// src: Havok 2013.2.0 SDK, Common/Base/Math/Util/hkVector2fUtil.cpp
hkResult convexHullIndices(const hkArrayBase<hkVector2f>& originalPoints, hkArrayBase<int>& indicesOut)
{
    int NPOINT = originalPoints.getSize();
    hkLocalBuffer<hkVector2f> points(NPOINT);
    hkLocalBuffer<int> originalIndices(NPOINT);
    if (points.begin() == 0 || originalIndices.begin() == 0)
    {
        return HK_FAILURE;
    }

    {
        for (int i = 0; i < NPOINT; ++i)
        {
            originalIndices[i] = i;
        }
        hkAlgorithm::quickSort(originalIndices.begin(), NPOINT, IndexedLess(originalPoints));
        int di = 0;
        points[0] = originalPoints[originalIndices[0]];
        for (int si = 1; si < NPOINT; ++si)
        {
            const hkVector2f& p = originalPoints[originalIndices[si]];
            if (points[di].x != p.x || points[di].y != p.y)
            {
                di += 1;
                points[di] = p;
                originalIndices[di] = originalIndices[si];
            }
        }
        NPOINT = di + 1;
    }

    hkLocalArray<hkVector2f> pointsOut(NPOINT);
    if (pointsOut.begin() == 0)
    {
        return HK_FAILURE;
    }

    int minXminY = 0;
    int minXmaxY;
    int maxXminY;
    int maxXmaxY = NPOINT - 1;

    {
        {
            hkFloat32 minXpos = points[0].x;
            for (minXmaxY = 1; minXmaxY < NPOINT && points[minXmaxY].x == minXpos; ++minXmaxY)
            {
            }
        }
        if (minXmaxY == NPOINT)
        {
            indicesOut.pushBackUnchecked(0);
            if (points[NPOINT - 1].y != points[0].y)
            {
                indicesOut.pushBackUnchecked(NPOINT - 1);
                indicesOut.pushBackUnchecked(0);
            }
            return HK_SUCCESS;
        }
        minXmaxY -= 1;
        {
            hkFloat32 maxXpos = points[NPOINT - 1].x;
            int i;
            for (i = NPOINT - 2; i >= 0 && points[i].x == maxXpos; --i)
            {
            }
            maxXminY = i + 1;
        }
    }

    {
        hkVector2f minXminYpoint = points[minXminY];
        hkVector2f maxXminYpoint = points[maxXminY];

        indicesOut.pushBackUnchecked(originalIndices[minXminY]);
        pointsOut.pushBackUnchecked(minXminYpoint);

        for (int i = minXmaxY; i <= maxXminY; ++i)
        {
            hkVector2f p = points[i];
            if (!p.rightOfLine(minXminYpoint, maxXminYpoint) && i < maxXminY)
            {
                continue;
            }
            while (pointsOut.getSize() >= 2)
            {
                int n = pointsOut.getSize();
                if (p.leftOfLine(pointsOut[n - 2], pointsOut[n - 1]))
                {
                    break;
                }
                indicesOut.popBack();
                pointsOut.popBack();
            }
            indicesOut.pushBackUnchecked(originalIndices[i]);
            pointsOut.pushBackUnchecked(p);
        }
    }

    {
        pointsOut.clear();
        if (maxXmaxY != maxXminY)
        {
            indicesOut.pushBackUnchecked(originalIndices[maxXmaxY]);
        }
        pointsOut.pushBackUnchecked(points[NPOINT - 1]);

        hkVector2f maxXmaxYpoint = points[NPOINT - 1];
        hkVector2f minXmaxYpoint = points[minXmaxY];

        for (int i = maxXminY - 1; i >= minXmaxY; --i)
        {
            hkVector2f p = points[i];
            if (!p.rightOfLine(maxXmaxYpoint, minXmaxYpoint) && i > minXmaxY)
            {
                continue;
            }
            while (pointsOut.getSize() >= 2)
            {
                int n = pointsOut.getSize();
                if (p.leftOfLine(pointsOut[n - 2], pointsOut[n - 1]))
                {
                    break;
                }
                indicesOut.popBack();
                pointsOut.popBack();
            }
            indicesOut.pushBackUnchecked(originalIndices[i]);
            pointsOut.pushBackUnchecked(p);
        }

        if (minXmaxY != minXminY)
        {
            indicesOut.pushBackUnchecked(originalIndices[minXminY]);
        }
    }
    return HK_SUCCESS;
}

} // namespace hkVector2Util
}   // namespace f4m_141a84ca0
