// src/f4staging/f4blk_141650000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141657ee0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141657ee0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The HK_QUADINT_0123 row of Havok's g_intVectorConstants (what hkIntVector::getConstant<HK_QUADINT_0123>() reads);
// the shared map has no name for the table, so the row is declared by its address.
extern const hkIntVector DAT_142dccd40;   // the 0,1,2,3 row of the int-vector constant table (no map name)

class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    int getSize() const
    {
        return m_size;
    }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
protected:
    hkUint16 m_flags;
    hkUint8 uiUnknown12;                // meaning unknown
    hkUint8 uiUnknown13;                // meaning unknown
    hkReal fUnknown14;                  // meaning unknown
    hkUint64 m_userData;
    hkRefCountedProperties* pUnknown20; // meaning unknown
};

class hknpConvexShape : public hknpShape
{
protected:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    hkRelArray<hkVector4f> planes;      // name is a guess: one plane per face
    hkRelArray<hkUint32> faces;         // name and element type are guesses; only the size is read
};

namespace
{
    class hknpConvexPolytopeShapeEx : public hknpConvexPolytopeShape
    {
    public:
        int getSupportingFaceFromNormal(hkVector4f const& normal) const;
    };

    // src: PC_PDB_2019 0x141657ee0
    int hknpConvexPolytopeShapeEx::getSupportingFaceFromNormal(hkVector4f const& normal) const
    {
        const hkVector4f* planeData = planes.begin();
        const int lastBlock = faces.getSize() - 4;

        hkVector4f negNormal;
        negNormal.setNeg<4>(normal);

        // The last four planes seed the search; the loop then scans the planes four at a time.
        hkIntVector indices = DAT_142dccd40;
        hkIntVector step;
        step.setAll(4);
        hkIntVector bestIndices;
        bestIndices.setAll(lastBlock);
        bestIndices.setAddS32(bestIndices, indices);

        hkVector4f bestDots;
        hkVector4UtilImpl<hkFloat32>::dot3_1vs4(negNormal, planeData[lastBlock], planeData[lastBlock + 1],
            planeData[lastBlock + 2], planeData[lastBlock + 3], bestDots);

        for (int i = 0; i < lastBlock; i += 4, planeData += 4)
        {
            hkVector4f dots;
            hkVector4UtilImpl<hkFloat32>::dot3_1vs4(negNormal, planeData[0], planeData[1], planeData[2], planeData[3], dots);
            const hkVector4fComparison isBetter = bestDots.less(dots);
            bestDots.setSelect(isBetter, dots, bestDots);
            bestIndices.setSelect(isBetter, indices, bestIndices);
            indices.setAddS32(indices, step);
        }

        return bestIndices.getFirstComponentAtVectorMax(bestDots);
    }
}
}   // namespace f4m_141657ee0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
