// src/f4staging/f4blk_140010000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x140019a80
namespace f4m_140019a80 {
// src: PC_PDB_2019 0x140019a80 (function, parameter and local names; RangeLeaderInfo's members). The other types are
// private stand-ins with the members this function uses; the handle type has the engine's copy constructor, which
// is why handles passed by value travel through a pointer here.

class Actor;
class BSHandleRefObject;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    long refCount;
};

class TESFormBase {
public:
    virtual ~TESFormBase();

    char unk08[0x18];
};

class Actor : public TESFormBase, public BSHandleRefObject {
public:
    const NiPoint3& GetLocationOnActor() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            T* incoming = object;
            if (incoming)
                incoming->IncRefCount();
            m_pObject = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

// The table of live handles.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

// src: PC_PDB_2019 0x140023740 (name and parameters). Body reasoned from that function. It is defined here, not only
// declared, because the caller below is compiled differently when the compiler can see what it does with the two
// references it is handed.
// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index) {
            handle.handle = 0;
            smartPointer = 0;
        }
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
};

extern float DAT_145ac7a08;   // the AI clock's current time

class AITimeStamp {
public:
    void SetFromNow(float afDelay) { fTime = DAT_145ac7a08 + afDelay; }

    float fTime;
};

// src: PC_PDB_2019 (name). Members reasoned from 0x140019a80: the group, the row spacing relative to the follower
// in front, the spacing summed from the leader, and the side offset (-1, 0 or 1).
class RangeFollowerInfo {
public:
    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

// A file-static constant: defined here, as in the game, so that each use reads it straight from memory.
union InfinityVector
{
    unsigned int ui[4];
    __m128 v;
};
__declspec(align(16)) static const InfinityVector DAT_142c4a520 = { { 0x7f800000, 0x7f800000, 0x7f800000, 0x7f800000 } };   // +infinity in every lane

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
    }
    NiPoint3A(float fX, float fY, float fZ)
    {
        x = fX;
        y = fY;
        z = fZ;
    }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    __m128 Load() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(Load(), pt.Load())); }
    void Unitize()
    {
        __m128 value = Load();
        __m128 zero = _mm_setzero_ps();
        __m128 sq = _mm_mul_ps(value, value);
        __m128 sh = _mm_shuffle_ps(sq, sq, 0x99);
        sq = _mm_add_ss(sq, sh);
        sh = _mm_shuffle_ps(sh, sh, 0x55);
        sq = _mm_add_ss(sq, sh);
        __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
        value = _mm_div_ps(value, len);
        value = _mm_and_ps(value, _mm_cmpneq_ps(zero, len));
        value = _mm_and_ps(value, _mm_cmpneq_ps(len, DAT_142c4a520.v));
        _mm_store_ps(&x, value);
    }
    NiPoint3A GetPerpendicular() const
    {
        __m128 value = Load();
        NiPoint3A result;
        result.z = 0.0f;
        const float fY = _mm_cvtss_f32(_mm_shuffle_ps(value, value, 0x55));
        const float fX = _mm_cvtss_f32(value);
        result.y = -fX;
        result.x = fY;
        return result;
    }
    float Dot(const NiPoint3A& pt) const
    {
        __m128 prod = _mm_mul_ps(Load(), pt.Load());
        __m128 sh = _mm_shuffle_ps(prod, prod, 0x99);
        prod = _mm_add_ss(prod, sh);
        sh = _mm_shuffle_ps(sh, sh, 0x55);
        prod = _mm_add_ss(prod, sh);
        return _mm_cvtss_f32(prod);
    }

    float x;
    float y;
    float z;
    float w;
};

class BGSRangeFormationsSingleton {
public:
    RangeFollowerInfo* QFollowerInfo(BSPointerHandle<Actor> ahFollower);
};

extern BGSRangeFormationsSingleton* DAT_1458ceb20;   // the singleton instance

// The sort order's closure; it captures nothing. src: PC_PDB_2019 (the sort functions' template arguments).
struct lambda_544a6126265dafbe2921c1d1080fed71 {
};
typedef lambda_544a6126265dafbe2921c1d1080fed71 SortPredicate;

class RangeLeaderInfo {
public:
    void Regroup(BSPointerHandle<Actor> ahLeader);

    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};

// src: PC_PDB_2019 0x14001c000 (ArrayPartitionRecursive) and 0x14001c170 (ArrayQuickSortRecursive) for this closure
unsigned int FUN_14001c000(BSTArray<BSPointerHandle<Actor> >* array, const SortPredicate* predicate, unsigned int low, unsigned int high);
void FUN_14001c170(BSTArray<BSPointerHandle<Actor> >* array, const SortPredicate* predicate, unsigned int low, unsigned int high);


// The engine's quick sort, as far as it is inlined into 0x140019a80. src: reasoned from that function.
template <class T, class Predicate>
inline void ArrayQuickSortRecursive(BSTArray<T>& arArray, const Predicate& arPredicate, unsigned int auiLow, unsigned int auiHigh)
{
    if (auiLow < auiHigh) {
        unsigned int uiPivot = FUN_14001c000(&arArray, &arPredicate, auiLow, auiHigh);
        if (uiPivot > 0)
            FUN_14001c170(&arArray, &arPredicate, auiLow, uiPivot - 1);
        if (uiPivot < arArray.size - 1)
            FUN_14001c170(&arArray, &arPredicate, uiPivot + 1, auiHigh);
    }
}

template <class T, class Predicate>
inline void ArrayQuickSort(BSTArray<T>& arArray, const Predicate& arPredicate)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, arPredicate, 0, arArray.size - 1);
}
// src: PC_PDB_2019 0x140019a80
void RangeLeaderInfo::Regroup(BSPointerHandle<Actor> ahLeader)
{
    if (FollowersA.size > 1) {
        ArrayQuickSort(FollowersA, SortPredicate());

        NiPointer<Actor> spleader;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahLeader, spleader);
        float fTotalSpacing = 0.0f;
        for (uint32_t i = 0, uiCount = FollowersA.size; i < uiCount; ++i) {
            BSPointerHandle<Actor> hactor = FollowersA[i];
            RangeFollowerInfo* pInfo = DAT_1458ceb20->QFollowerInfo(hactor);
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
            if (spactor && pInfo) {
                fTotalSpacing += pInfo->fRelativeRowSpacing;
                NiPointer<Actor> spotherActor;
                bool bPaired = false;
                if (i + 1 < uiCount) {
                    BSPointerHandle<Actor> hotherActor = FollowersA[i + 1];
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hotherActor, spotherActor);
                    if (spotherActor) {
                        RangeFollowerInfo* pOtherInfo = DAT_1458ceb20->QFollowerInfo(hotherActor);
                        if (pOtherInfo && pInfo->iGroup == pOtherInfo->iGroup) {
                            float fSide = 1.0f;
                            if (spleader) {
                                NiPoint3A sppoint(spactor->GetLocationOnActor());
                                NiPoint3A spotherPoint(spotherActor->GetLocationOnActor());
                                // The game takes this point from the follower too, not from the leader.
                                NiPoint3A spleaderPoint(spactor->GetLocationOnActor());
                                NiPoint3A toLeader = spleaderPoint - sppoint;
                                NiPoint3A toOther = spotherPoint - sppoint;
                                NiPoint3A toRight = toLeader.GetPerpendicular();
                                toRight.Unitize();
                                toOther.Unitize();
                                if (toRight.Dot(toOther) < 0.0f)
                                    fSide = -1.0f;
                            }
                            pInfo->fNormalizedSideOffset = fSide;
                            pInfo->fAbsoluteRowSpacing = fTotalSpacing;
                            pOtherInfo->fNormalizedSideOffset = -fSide;
                            pOtherInfo->fAbsoluteRowSpacing = fTotalSpacing;
                            ++i;
                            bPaired = true;
                        }
                    }
                }
                if (!bPaired) {
                    pInfo->fAbsoluteRowSpacing = fTotalSpacing;
                    pInfo->fNormalizedSideOffset = 0.0f;
                }
            }
        }
    } else if (FollowersA.size == 1) {
        BSPointerHandle<Actor> hfirst = FollowersA[0];
        RangeFollowerInfo* pInfo = DAT_1458ceb20->QFollowerInfo(hfirst);
        if (pInfo) {
            // Q14: the clock is read into a local before the two stores; written after them, the read moves behind
            // the stores and the bytes differ.
            const float fNow = DAT_145ac7a08;
            pInfo->fNormalizedSideOffset = 1.0f;
            pInfo->fAbsoluteRowSpacing = 0.0f;
            pInfo->fExpiration.fTime = fNow + 2.0f;
        }
    }
}
}   // namespace f4m_140019a80
