// src/f4staging/f4blk_140db0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x140db04f0
namespace f4m_140db04f0 {
union Diff_140db04f0
{
    struct { float x, y, z, w; } f;
    __m128 m;
};

__forceinline float SqrLength_140db04f0(const Diff_140db04f0& d)
{
    __m128 sq = _mm_mul_ps(d.m, d.m);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}

class BSPathingLocation
{
public:
    NiPoint3 kPosition;
    char pad0c[0x24];
};

template <class T> class BSScrapArray
{
public:
    void* pAllocator;
    T* pData;          // +0x08
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize; // +0x18
    unsigned int pad1c;
    unsigned int size() const { return uiSize; }
    const T& operator[](unsigned int i) const { return pData[i]; }
};

class Actor
{
public:
    char pad[0xd0];
    NiPoint3 kLocation; // +0xd0
    unsigned int FindClosestReachableLocation(const BSScrapArray<BSPathingLocation>& arLocations) const;
};

unsigned int Actor::FindClosestReachableLocation(const BSScrapArray<BSPathingLocation>& arLocations) const
{
    float fClosest = 3.402823466e+38f;
    unsigned int uiClosest = (unsigned int)-1;
    for (unsigned int i = 0; i < arLocations.size(); ++i)
    {
        Diff_140db04f0 diff;
        diff.f.x = arLocations[i].kPosition.x - kLocation.x;
        diff.f.y = arLocations[i].kPosition.y - kLocation.y;
        diff.f.z = arLocations[i].kPosition.z - kLocation.z;
        float fDistSq = SqrLength_140db04f0(diff);
        if (fDistSq < fClosest)
        {
            fClosest = fDistSq;
            uiClosest = i;
        }
    }
    return uiClosest;
}
}   // namespace f4m_140db04f0
