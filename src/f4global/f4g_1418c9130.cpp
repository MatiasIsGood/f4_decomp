#include "f4_common.h"
#define HK_MASKTOCMP_F DAT_142dcff10
#include "hkPlanarPrelude.h"

extern const hkVector4ComparisonMask::Mask DAT_142dd0010[4];
extern const float DAT_142c4b194;

// src: PC_PDB_2019 0x1418c9130
hkBool hkMatrixfNm::isOk() const
{
    const hkVector4f* begin = m_elements.begin();
    const hkVector4f* end = m_elements.end();
    for (const hkVector4f* element = begin; element != end; ++element)
    {
        if (!element->isOk<4>())
            return false;
    }

    if (m_numRows & 3)
    {
        const int stride = getVectorStride();
        const hkVector4f* lastInColumn = begin + stride - 1;
        hkVector4fComparison validRows;
        validRows.set(DAT_142dd0010[m_numRows & 3]);

        hkVector4f zero;
        zero.setZero();
        if (lastInColumn < end)
        {
            const float tolerance = DAT_142c4b194;
            hkSimdFloat32 epsilon;
            epsilon.setFromFloat(tolerance);
            do
            {
                hkVector4f masked;
                masked.setSelect(validRows, *lastInColumn, zero);
                if (!masked.allEqual<4>(*lastInColumn, epsilon))
                    return false;
                lastInColumn += stride;
            } while (lastInColumn < end);
        }
    }
    return true;
}
