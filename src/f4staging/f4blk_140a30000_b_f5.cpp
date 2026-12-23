// src/f4staging/f4blk_140a30000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140a3be70
namespace f4m_140a3be70 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
    }
    __m128 vector() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(vector(), other.vector()));
        return result;
    }
    float SqrLength() const {
        __m128 square = _mm_mul_ps(vector(), vector());
        __m128 components = _mm_shuffle_ps(square, square, 0x99);
        square = _mm_add_ss(square, components);
        components = _mm_shuffle_ps(components, components, 0x55);
        square = _mm_add_ss(square, components);
        return _mm_cvtss_f32(square);
    }
};
struct TESObjectREFR;
struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned int*, SmartPtr_14000ac90&);
struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
    SmartPtr_14000ac90(const unsigned int& handle) : ptr(0) { ResolveHandle_14000ac90(&handle, *this); }
    ~SmartPtr_14000ac90();
};
bool ResolveHandle_14000ac90(const unsigned int*, SmartPtr_14000ac90&);
struct ReferenceCountedHandle {
    virtual ~ReferenceCountedHandle();
    virtual void DeleteThis() = 0;
    unsigned int refCount;
};
inline SmartPtr_14000ac90::~SmartPtr_14000ac90() {
    if (ptr) {
        ReferenceCountedHandle* handle = reinterpret_cast<ReferenceCountedHandle*>(reinterpret_cast<char*>(ptr) + 0x20);
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&handle->refCount), -1) - 1) & 0x3ff) == 0) handle->DeleteThis();
    }
}
struct MarkerArray { unsigned int capacity; unsigned int* data; unsigned int size; };
class CompassLocationComparator {
public:
    const MarkerArray& rMarkers;
    NiPoint3 PlayerLocation;
    int operator()(unsigned int auiIndex1, unsigned int auiIndex2) const;
};
inline const NiPoint3A& Position(const TESObjectREFR* reference) { return *reinterpret_cast<const NiPoint3A*>(reinterpret_cast<const char*>(reference) + 0xd0); }
// src: PC_PDB_2019 0x140a3be70
int CompassLocationComparator::operator()(unsigned int auiIndex1, unsigned int auiIndex2) const {
    int result = -1;
    SmartPtr_14000ac90 sploc1(rMarkers.data[auiIndex1]);
    SmartPtr_14000ac90 sploc2(rMarkers.data[auiIndex2]);

    if (sploc1.ptr) {
        if (sploc2.ptr) {
            float first = (Position(sploc1.ptr) - NiPoint3A(PlayerLocation)).SqrLength();
            float second = (Position(sploc2.ptr) - NiPoint3A(PlayerLocation)).SqrLength();
            if (first > second)
                result = 1;
            else if (first == second)
                result = 0;
        }
    }
    return result;
}
}   // namespace f4m_140a3be70
