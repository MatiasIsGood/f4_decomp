// src/f4staging/f4blk_1416e0000_f_f2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>

// @f4 0x1416efe90
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1416efe90 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float fSpeed;
    RequestedSpeed(float);
};
}

template <class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const BSTTuple &other) : first(other.first), second(other.second) {}
};

template <class T> class BSTArrayIterator {
    const T *pCurrent;
  public:
    explicit BSTArrayIterator(const T *p) : pCurrent(p) {}
    const T &operator*() const { return *pCurrent; }
    BSTArrayIterator &operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator &other) const { return pCurrent != other.pCurrent; }
};

template <class T> static inline BSTArrayIterator<T> begin(const BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? nullptr : static_cast<const T *>(array.QBuffer()));
}

template <class T> static inline BSTArrayIterator<T> end(const BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? nullptr : static_cast<const T *>(array.QBuffer()) + array.size);
}

template <class T> static inline T &At(BSTArray<T, BSTArrayHeapAllocator> &array, unsigned i) {
    return static_cast<T *>(array.QBuffer())[i];
}

template <class T> static inline const T &At(const BSTArray<T, BSTArrayHeapAllocator> &array, unsigned i) {
    return static_cast<const T *>(array.QBuffer())[i];
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> DirectionSpeed;
typedef BSTArray<DirectionSpeed, BSTArrayHeapAllocator> DirectionArray;
// Append and copy pass the source as the first argument and the destination by reference.
extern bool FUN_1416f0dd0(const DirectionArray *, DirectionArray &);
extern bool FUN_1416f0ff0(const DirectionArray *, DirectionArray &);
extern bool FUN_1416f0bf0(const DirectionSpeed &, const DirectionSpeed &);
extern bool FUN_1416f2ba0(DirectionArray *, unsigned, const DirectionSpeed &);
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];

static __forceinline unsigned InsertionIndex(const DirectionArray &array, unsigned count,
                                             const float &direction) {
    unsigned index = unsigned(-1);
    if (!count)
        return 0;
    int low = 0;
    int high = count - 1;
    while (low <= high && index == unsigned(-1)) {
        unsigned mid = low + ((high - low) >> 1);
        if (!(direction > At(array, mid).first)) {
            if (At(array, mid).first > direction)
                high = mid - 1;
            else
                index = mid;
        } else
            low = mid + 1;
    }
    if (index == unsigned(-1))
        index = low;
    return index;
}

static __forceinline void InsertDirection(DirectionArray &array, unsigned index, const DirectionSpeed &value) {
    // The allocator passes its table and heap pointer together and resets the table after insertion.
    struct ArrayFunctor {
        const void **vtable;
        BSTArrayHeapAllocator *allocator;
    } functor = {DAT_142c4a948, &array};
    bool inserted = array.InsertUninitialized(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(functor),
                                              array.data, array.capacity, index, sizeof(DirectionSpeed));
    functor.vtable = DAT_142c496c8;
    if (inserted)
        new (static_cast<DirectionSpeed *>(array.data) + index) DirectionSpeed(value);
}

template <bool Minimum>
static __forceinline void MergeDirections(const DirectionArray &source, DirectionArray &output) {
    for (const auto &entry : source) {
        unsigned count = output.size;
        unsigned found = unsigned(-1);
        for (unsigned i = 0; i < count && found == unsigned(-1); ++i) {
            if (FUN_1416f0bf0(At(output, i), entry))
                found = i;
        }
        if (found != unsigned(-1)) {
            DirectionSpeed &current = At(output, found);
            float a = current.second.fSpeed, b = entry.second.fSpeed;
            current.second =
                AnimationSpeedInformationTypes::RequestedSpeed(Minimum ? (a < b ? a : b) : (a > b ? a : b));
        } else {
            unsigned index = InsertionIndex(output, count, entry.first);
            if (index != unsigned(-1)) {
                if (Minimum)
                    FUN_1416f2ba0(&output, index, entry);
                else
                    InsertDirection(output, index, entry);
            }
        }
    }
}

class AnimationSpeedContour {
  public:
    virtual ~AnimationSpeedContour();
    volatile long uiRefCount;
    DirectionArray DirectionMinA, DirectionMaxA;
    char contourInfo[0x18];
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    T *pPtr;
    operator T *() const { return pPtr; }
    T *operator->() const { return pPtr; }
};

class CollectionAnimationSpeedContour : public AnimationSpeedContour {
    BSTArray<BSTSmartPointer<AnimationSpeedContour>, BSTArrayHeapAllocator> ContourA;
    bool bDirectionCollection;
    virtual bool CreateDirectionalMinAndMaxArraysImpl(DirectionArray &arDirectionMinA,
                                                      DirectionArray &arDirectionMaxA) const;
};

// src: PC_PDB_2019 0x1416efe90
bool CollectionAnimationSpeedContour::CreateDirectionalMinAndMaxArraysImpl(
    DirectionArray &arDirectionMinA, DirectionArray &arDirectionMaxA) const {
    bool result = false;
    const auto &contours = ContourA;
    if (contours.size) {
        if (bDirectionCollection) {
            for (const auto &item : ContourA) {
                // Keep the contour alive while either output array can grow.
                AnimationSpeedContour *contour = item.pPtr;
                if (item.pPtr)
                    _InterlockedIncrement(&item.pPtr->uiRefCount);
                if (contour) {
                    if ((!arDirectionMinA.size && !arDirectionMaxA.size) ||
                        (contour->DirectionMinA.size == 1 && contour->DirectionMaxA.size == 1)) {
                        FUN_1416f0dd0(&contour->DirectionMinA, arDirectionMinA);
                        FUN_1416f0dd0(&contour->DirectionMaxA, arDirectionMaxA);
                    } else {
                        MergeDirections<true>(contour->DirectionMinA, arDirectionMinA);
                        MergeDirections<false>(contour->DirectionMaxA, arDirectionMaxA);
                    }
                    result = true;
                    if (!_InterlockedDecrement(&contour->uiRefCount))
                        delete contour;
                }
            }
        } else if (At(contours, 0) && At(contours, ContourA.size - 1)) {
            FUN_1416f0ff0(&At(contours, 0)->DirectionMinA, arDirectionMinA);
            FUN_1416f0ff0(&At(contours, ContourA.size - 1)->DirectionMaxA, arDirectionMaxA);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1416efe90
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
