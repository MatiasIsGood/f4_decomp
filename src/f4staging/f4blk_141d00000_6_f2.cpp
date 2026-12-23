// src/f4staging/f4blk_141d00000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x141d06d30
namespace f4m_141d06d30 {
// src: PC_PDB_2019 0x141d06d30 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
// Private stand-ins until include/ has these types.
class NiColorA;
class ScrapHeap;

// src: PDB 1.10.155 (members, constructors, assignment, operator*=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }

    NiPoint3& operator*=(float fScalar)
    {
        x *= fScalar;
        y *= fScalar;
        z *= fScalar;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO and TWOPI (src: PDB 1.10.155), a static member and a constant the shared map does not name
extern const NiPoint3 DAT_145c08da0;
extern const float DAT_14384f608;

// src: PDB 1.10.155 (members, QBuffer)
class BSScrapArrayAllocator
{
public:
    void* QBuffer() const { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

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
                                    BSScrapArray<unsigned short>& arIndexArray) = 0;
    virtual bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                BSScrapArray<unsigned char>& arBoolArray) = 0;
};

// src: PDB 1.10.155 (base, members, CreateWireData)
class BSCapsuleConstructor : public BSShapeConstructor
{
public:
    bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                        BSScrapArray<unsigned char>& arBoolArray);

    float fRadius;
    float fHeight;
    unsigned int uiSlices;
};

// The capsule's wire frame: four rings of uiSlices + 1 points each. The first two are the circles where the side
// meets the two end caps; the other two run up one side and down the other in the two upright planes, with the
// lower half of the turn moved to the bottom cap and the rest to the top. Each point's flag says whether a line goes
// on to the next one (not from the last point of a ring). The capsule has no colors.
bool BSCapsuleConstructor::CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                          BSScrapArray<unsigned char>& arBoolArray)
{
    unsigned int ringPoints = uiSlices + 1;
    float angleStep = DAT_14384f608 / uiSlices;
    unsigned int halfSlices = uiSlices / 2;
    arVertexArray.SetSize(ringPoints * 4);
    arBoolArray.SetSize(ringPoints * 4);

    float halfHeight = fHeight * 0.5f;
    float bottom = fRadius - halfHeight;
    float top = halfHeight - fRadius;

    for (unsigned int i = 0; i <= uiSlices; ++i)
    {
        bool lineToNext = i < uiSlices;
        float angle = i * angleStep;

        NiPoint3 circle = DAT_145c08da0;
        circle.x = sinf(angle);
        circle.y = cosf(angle);
        circle *= fRadius;

        arVertexArray[i] = circle + NiPoint3(0.0f, 0.0f, bottom);
        arBoolArray[i] = lineToNext;
        arVertexArray[ringPoints + i] = circle + NiPoint3(0.0f, 0.0f, top);
        arBoolArray[ringPoints + i] = lineToNext;

        circle.x += (i > halfSlices && i < uiSlices) ? bottom : top;
        arVertexArray[ringPoints * 2 + i] = NiPoint3(circle.z, circle.y, circle.x);
        arBoolArray[ringPoints * 2 + i] = lineToNext;
        arVertexArray[ringPoints * 3 + i] = NiPoint3(circle.y, circle.z, circle.x);
        arBoolArray[ringPoints * 3 + i] = lineToNext;
    }

    return true;
}
}   // namespace f4m_141d06d30
