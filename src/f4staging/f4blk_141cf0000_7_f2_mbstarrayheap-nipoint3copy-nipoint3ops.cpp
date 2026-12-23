// src/f4staging/f4blk_141cf0000_7_f2_mbstarrayheap-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141cf7c40
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141cf7c40 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141cf7c40 (function name and parameters)
// src: PDB 1.10.155 (class BSBezierCurve, the nested Sample, members PointsA and SamplesA, the methods
// GetPosition and GetPositionAtDistance, their parameters and the layouts; the size, 0x30)

// src: PDB 1.10.155 (class template BSTArray over the kit's BSTArrayHeapAllocator and BSTArrayBase, the
// subscript operators; its size is 0x18, with the allocator at 0 and the count at 0x10)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class BSBezierCurve, the nested class Sample with the members Position and
// fApproximateDistance and the accessors QPosition and QApproximateDistance, the members PointsA and
// SamplesA, the constructors and the copy assignment; the size, 0x30; Sample's size is 0x10)
class BSBezierCurve
{
public:
    class Sample
    {
    public:
        Sample();
        const Sample& operator=(const Sample& arOther);

        const NiPoint3& QPosition() const { return Position; }
        float QApproximateDistance() const { return fApproximateDistance; }

        NiPoint3 Position;
        float fApproximateDistance;
    };

    BSBezierCurve();
    BSBezierCurve(const BSBezierCurve& arOther);
    BSBezierCurve& operator=(const BSBezierCurve& arOther);

    NiPoint3 GetPosition(float afTime) const;
    void GetPositionAtDistance(float afDistance, NiPoint3& arPosition) const;

    static const unsigned int stMaxPointsS;
    static float stFactorialTableS[16];

    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<Sample, BSTArrayHeapAllocator> SamplesA;
};

void BSBezierCurve::GetPositionAtDistance(float afDistance, NiPoint3& arPosition) const
{
    unsigned int uiSample = 0;
    float fNormalized = 1.0f;
    if (SamplesA.size != 0)
    {
        const Sample* pSample = &SamplesA[0];
        do
        {
            if (afDistance < pSample->fApproximateDistance)
            {
                --uiSample;
                const Sample& rPrevious = SamplesA[uiSample];
                fNormalized = (float)uiSample / (float)(SamplesA.size - 1);
                fNormalized += (afDistance - rPrevious.fApproximateDistance) /
                                   (pSample->fApproximateDistance -
                                    rPrevious.fApproximateDistance) /
                               (float)(SamplesA.size - 1);
                break;
            }
            ++pSample;
            ++uiSample;
        } while (uiSample < SamplesA.size);
    }

    if (PointsA.size != 0)
    {
        if (fNormalized == 0.0f)
            arPosition = PointsA[0];
        else if (fNormalized == 1.0f)
        {
            const NiPoint3& rLast = PointsA[PointsA.size - 1];
            arPosition = rLast;
        }
        else
            arPosition = GetPosition(fNormalized);
    }
    else if (fNormalized == 0.0f)
        arPosition = SamplesA[0].Position;
    else if (fNormalized == 1.0f)
    {
        const Sample& rLast = SamplesA[SamplesA.size - 1];
        arPosition = rLast.Position;
    }
    else
    {
        float fScaled = fNormalized * (float)(SamplesA.size - 1);
        unsigned int uiSample = (unsigned int)fScaled;
        arPosition = SamplesA[uiSample].Position +
                     (fScaled - (float)uiSample) * (SamplesA[uiSample + 1].Position - SamplesA[uiSample].Position);
    }
}
}   // namespace f4m_141cf7c40
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
