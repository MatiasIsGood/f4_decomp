// src/f4staging/f4blk_140240000_c_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x14024c9c0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14024c9c0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiPoint3A, 0x10 bytes: a NiPoint3 padded to one aligned SIMD register; its operator= kept copy
// 0x1401863e0 is one movaps load and store)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) : NiPoint3(pt) {}
    NiPoint3A& operator+=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); return *this; }
    NiPoint3A& operator*=(float fScalar) { _mm_store_ps(&x, _mm_mul_ps(_mm_set1_ps(fScalar), _mm_load_ps(&x))); return *this; }

    float pad_000c;
};

// src: PC_PDB_2019 (NiMatrix3, 0x30 bytes)
class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

// src: PC_PDB_2019 (NiTransform, 0x40 bytes; operator*(const NiPoint3&) returns NiPoint3A, kept copy 0x14000a540)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& kPoint) const
    {
        NiPoint3A kTranslate(m_Translate);
        // Q14: the rotation is written straight into the aligned result, then scaled and offset in place (the kept
        // copy's schedule; going through NiMatrix3::operator* and a NiPoint3 temporary orders the rows differently)
        NiPoint3A kResult;
        kResult.x = kPoint.x * m_Rotate.m_pEntry[0][0] + kPoint.y * m_Rotate.m_pEntry[1][0] + kPoint.z * m_Rotate.m_pEntry[2][0];
        kResult.y = kPoint.x * m_Rotate.m_pEntry[0][1] + kPoint.y * m_Rotate.m_pEntry[1][1] + kPoint.z * m_Rotate.m_pEntry[2][1];
        kResult.z = kPoint.x * m_Rotate.m_pEntry[0][2] + kPoint.y * m_Rotate.m_pEntry[1][2] + kPoint.z * m_Rotate.m_pEntry[2][2];
        kResult *= m_fScale;
        kResult += kTranslate;
        return kResult;
    }

    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSConnectPoint
{
// src: reasoned layout (only the connect point's position at +0x28 is used here)
class Parent
{
public:
    char pad00[0x28];
    NiPoint3 kPosition;   // 0x28
};
}

// src: reasoned layout (the Havok hit collector base the PDB names; 0x400 bytes, of which only the early-out
// threshold at 0x10 and the hit count at 0x28 are used here)
class hknpUniqueBodyIdHitCollector
{
public:
    virtual ~hknpUniqueBodyIdHitCollector();

    // src: reasoned name (clears the hits and reopens the early-out threshold)
    void reset()
    {
        m_earlyOutThreshold = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
        m_numHits = 0;
    }

    unsigned int m_hints;            // 0x08
    hkSimdReal m_earlyOutThreshold;  // 0x10
    char pad20[0x8];
    int m_numHits;                   // 0x28
    char pad2c[0x400 - 0x2c];
};

namespace Workshop
{
class hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector
{
public:
    void SetParentConnectPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspParentConnectPoint);

    const NiTransform& DetectTransfWS;     // 0x400
    NiPoint3 kParentConnectPointLocation;  // 0x408
    char pad414[0x560 - 0x414];
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spParentConnectPoint;   // 0x560
};
}

// src: PC_PDB_2019 0x14024c9c0
// Remembers the parent connect point, keeps its position in world space and restarts the hit collection.
void Workshop::hknpClosestConnectPointCollector::SetParentConnectPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspParentConnectPoint)
{
    spParentConnectPoint = arspParentConnectPoint;
    kParentConnectPointLocation = DetectTransfWS * arspParentConnectPoint->kPosition;
    reset();
}
}   // namespace f4m_14024c9c0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
