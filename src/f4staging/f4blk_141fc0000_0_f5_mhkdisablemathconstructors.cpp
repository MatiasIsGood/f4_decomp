// src/f4staging/f4blk_141fc0000_0_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fc0460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fc0460 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Each coordinate access passes a point and a signed index and returns the coordinate address.
// @f4-second-body 0x141fc0b40
float& FUN_141fc0b40(float* coordinates, int index)
{
    return coordinates[index];
}

class hkaNURBS
{
  public:
    class Point
    {
      public:
        float coordinates[4];
        Point(float x = 0, float y = 0, float z = 0, float w = 0);
        float& operator[](int index) { return FUN_141fc0b40(coordinates, index); }
    };
    static void ApproximateCurve(int, const float*, const hkVector4f*, int, float, int*, float*, int*,
                                 hkVector4f*);
};
// The input descriptors use their common base. The caller retains the storage and capacity across the call.
extern void FUN_141fc15b0(int m, const hkArrayBase<hkaNURBS::Point>& Q, const hkArrayBase<float>& ub, int p,
                          float E, int& n, hkArray<float>& U, hkArray<hkaNURBS::Point>& P);

// Both arrays use the same allocator request. The heap updates the byte count on each call.
class CurveBufferRequest
{
    int bytes;

  public:
    __forceinline CurveBufferRequest() {}

    template <class T> __forceinline T* Allocate(int& capacity)
    {
        hkMemoryAllocator& heap = hkContainerHeapAllocator::s_alloc;
        bytes = capacity * int(sizeof(T));
        T* buffer = static_cast<T*>(heap.bufAlloc(bytes));
        capacity = bytes / int(sizeof(T));
        return buffer;
    }
};

template <class T> struct CurveInput
{
    T* data;
    int length;
    int flags;
    __forceinline CurveInput(hkArrayBase<T>& view, int count, CurveBufferRequest& request)
        : length(count)
    {
        int capacity = count;
        T* buffer = capacity ? request.Allocate<T>(capacity) : 0;
        data = buffer;
        flags = capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        view._setDataUnchecked(data, length, flags);
        hkArrayUtil::construct(data, length, typename hkTrait::IsPodType<T>::type());
    }

    __forceinline ~CurveInput()
    {
        hkArrayUtil::destruct(data, length, typename hkTrait::IsPodType<T>::type());
        if (!(flags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG))
            hkContainerHeapAllocator::s_alloc._bufFree<T>(data, flags & hkArrayBase<T>::CAPACITY_MASK);
    }
};

// src: PC_PDB_2019 0x141fc0460
void hkaNURBS::ApproximateCurve(int numSamples, const float* sampleTimes, const hkVector4f* sampleData,
                                int degree, float tolerance, int* numKnotsOut, float* knotsOut,
                                int* numPointsOut, hkVector4f* pointsOut)
{
    hkArrayBase<Point> inPoints((hkFinishLoadedObjectFlag()));
    hkArrayBase<float> inTimes((hkFinishLoadedObjectFlag()));

    struct Inputs
    {
        CurveInput<Point> samples;
        CurveInput<float> times;
        __forceinline Inputs(hkArrayBase<Point>& inPoints, hkArrayBase<float>& inTimes, int n, CurveBufferRequest&& request)
            : samples(inPoints, n, request), times(inTimes, n, request) {}
    };

    Inputs inputs(inPoints, inTimes, numSamples, CurveBufferRequest());
    for (int i = 0; i < numSamples; ++i)
    {
        inputs.times.data[i] = sampleTimes[i];
        inputs.samples.data[i][0] = sampleData[i].m_quad.m128_f32[0];
        inputs.samples.data[i][1] = sampleData[i].m_quad.m128_f32[1];
        inputs.samples.data[i][2] = sampleData[i].m_quad.m128_f32[2];
        inputs.samples.data[i][3] = sampleData[i].m_quad.m128_f32[3];
    }

    hkArray<Point> pointsArr;
    hkArray<float> knotsArr;
    {
        int n;
        FUN_141fc15b0(numSamples - 1, inPoints, inTimes, degree, tolerance, n, knotsArr, pointsArr);
        *numPointsOut = n + 1;
        *numKnotsOut = n + degree + 2;
    }
    int pointIndex = 0;
    if (pointIndex < *numPointsOut)
    {
        Point* controls = pointsArr.begin();
        do
        {
            pointsOut[pointIndex].m_quad.m128_f32[0] = controls[pointIndex][0];
            pointsOut[pointIndex].m_quad.m128_f32[1] = controls[pointIndex][1];
            pointsOut[pointIndex].m_quad.m128_f32[2] = controls[pointIndex][2];
            pointsOut[pointIndex].m_quad.m128_f32[3] = controls[pointIndex][3];
        } while (++pointIndex < *numPointsOut);
    }
    for (int i = 0; i < *numKnotsOut; ++i)
        knotsOut[i] = knotsArr[i];
}
}   // namespace f4m_141fc0460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
