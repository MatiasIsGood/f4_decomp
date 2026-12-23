// src/f4staging/f4blk_141d00000_6_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141d06850
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141d06850 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141d06850 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
// Private stand-ins until include/ has these types.
class NiColorA;

// src: PDB 1.10.155 (constants the shared map does not name)
extern const float DAT_14384f608;

// src: PDB 1.10.155 (bases, SetSize, operator[])
template <class T, class StoragePolicy>
class BSTArray : protected StoragePolicy, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int uiIndex) { return static_cast<T*>(StoragePolicy::QBuffer())[uiIndex]; }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (virtual slots 0 to 2)
class BSShapeConstructor
{
public:
    virtual ~BSShapeConstructor();
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                    BSScrapArray<unsigned short>& arIndicesArray) = 0;
    virtual bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                BSScrapArray<unsigned char>& arBoolArray) = 0;
};

// src: PDB 1.10.155 (base, members, CreateTriangleData)
class BSCapsuleConstructor : public BSShapeConstructor
{
public:
    bool CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                            BSScrapArray<unsigned short>& arIndicesArray);

    float fRadius;
    float fHeight;
    unsigned int uiSlices;
};

// The capsule's triangles. Four rings of uiSlices points: the bottom cap's ring at 45 degrees, the two circles where
// the side meets the caps, and the top cap's ring at 45 degrees; then the two poles. Each slice adds two triangles
// between neighbouring rings and one triangle to each pole; the last slice closes the rings onto their first points.
// The capsule has no colors.
bool BSCapsuleConstructor::CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                              BSScrapArray<unsigned short>& arIndicesArray)
{
    unsigned int vertexCount = uiSlices * 4 + 2;
    arVertexArray.SetSize(vertexCount);
    arIndicesArray.SetSize(uiSlices * 24);

    float halfHeight = fHeight * 0.5f;
    NiPoint3 bottomPole(0.0f, 0.0f, -halfHeight);
    NiPoint3 bottomRing(0.0f, 0.0f, (1.0f - sqrtf(0.5f)) * fRadius - halfHeight);
    NiPoint3 bottomSide(0.0f, 0.0f, fRadius - halfHeight);
    NiPoint3 topSide(0.0f, 0.0f, halfHeight - fRadius);
    NiPoint3 topRing(0.0f, 0.0f, halfHeight - (1.0f - sqrtf(0.5f)) * fRadius);
    NiPoint3 topPole(0.0f, 0.0f, halfHeight);
    float angleStep = DAT_14384f608 / uiSlices;

    // Q14: the ring heights spell out sqrtf(0.5f); the named value is taken just before the loop that uses it
    float diagonal = sqrtf(0.5f);
    float angle = 0.0f;
    for (unsigned int i = 0; i < uiSlices; ++i)
    {
        float x = cosf(angle) * fRadius;
        float y = sinf(angle) * fRadius;
        angle += angleStep;

        NiPoint3 circle(x, y, 0.0f);
        arVertexArray[i] = bottomRing + circle * diagonal;
        arVertexArray[uiSlices + i] = bottomSide + circle;
        arVertexArray[uiSlices * 2 + i] = topSide + circle;
        arVertexArray[uiSlices * 3 + i] = topRing + circle * diagonal;
    }
    arVertexArray[vertexCount - 2] = bottomPole;
    arVertexArray[vertexCount - 1] = topPole;

    unsigned short slices = (unsigned short)uiSlices;
    unsigned int index = 0;
    for (unsigned short i = 0; i < uiSlices - 1; ++i)
    {
        for (unsigned short ring = 0; ring < 3; ++ring)
        {
            unsigned short lower = ring * slices + i;
            unsigned short upper = lower + slices;
            arIndicesArray[index++] = lower;
            arIndicesArray[index++] = lower + 1;
            arIndicesArray[index++] = upper + 1;
            arIndicesArray[index++] = lower;
            arIndicesArray[index++] = upper + 1;
            arIndicesArray[index++] = upper;
        }
        arIndicesArray[index++] = i + 1;
        arIndicesArray[index++] = i;
        arIndicesArray[index++] = vertexCount - 2;
        arIndicesArray[index++] = slices * 3 + i;
        arIndicesArray[index++] = slices * 3 + (i + 1);
        arIndicesArray[index++] = vertexCount - 1;
    }

    for (unsigned short ring = 0; ring < 3; ++ring)
    {
        unsigned short start = ring * slices;
        unsigned short last = start + slices - 1;
        arIndicesArray[index++] = last;
        arIndicesArray[index++] = start;
        arIndicesArray[index++] = start + slices;
        arIndicesArray[index++] = last;
        arIndicesArray[index++] = start + slices;
        arIndicesArray[index++] = last + slices;
    }
    arIndicesArray[index++] = 0;
    arIndicesArray[index++] = slices - 1;
    arIndicesArray[index++] = vertexCount - 2;
    arIndicesArray[index++] = slices * 4 - 1;
    arIndicesArray[index++] = slices * 3;
    arIndicesArray[index++] = vertexCount - 1;

    return true;
}



}   // namespace f4m_141d06850
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
