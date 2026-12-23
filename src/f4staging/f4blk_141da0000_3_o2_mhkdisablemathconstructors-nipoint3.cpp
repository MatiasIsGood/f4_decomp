// src/f4staging/f4blk_141da0000_3_o2_mhkdisablemathconstructors-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3A.h"

// @f4 0x141da3110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141da3110 {
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok thread-local monitor layout inferred from timer accesses at 0x141da3110.
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: PC_PDB_2019 (hkRelArray: a count and a byte offset from the array header to its elements)
template <typename T>
class hkRelArray
{
public:
    inline T* begin() { return hkAddByteOffset(reinterpret_cast<T*>(this), m_offset); }
    inline T& operator[](int i) { return begin()[i]; }
    inline void set(hkUint16 size, hkUint16 offset)
    {
        m_offset = offset;
        m_size = size;
    }

    hkUint16 m_size;
    hkUint16 m_offset;
};

typedef hkVector4f hkcdVertex;

// src: PC_PDB_2019 (hknpShape, 0x30 bytes)
class hknpShape : public hkReferencedObject
{
public:
    inline hknpShape(float convexRadius, hkUint8 dispatchType)
    {
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = dispatchType;
        m_userData = 0;
        m_convexRadius = convexRadius;
    }

    hkUint16 m_flags;            // 0x10
    hkUint8 m_numShapeKeyBits;   // 0x12
    hkUint8 m_dispatchType;      // 0x13
    float m_convexRadius;        // 0x14
    hkUint64 m_userData;         // 0x18
    void* m_properties;          // 0x20
    hkUint64 unk28;              // 0x28
};

// src: PC_PDB_2019 (hknpConvexShape, 0x40 bytes: m_vertices at 0x30)
class hknpConvexShape : public hknpShape
{
public:
    inline hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass) : hknpShape(radius, 1)
    {
        m_vertices.set(hkUint16(numVertices), hkUint16(sizeOfBaseClass - 0x30));
    }

    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    hkUint32 unk34;                      // 0x34
    hkUint64 unk38;                      // 0x38
};

// src: PC_PDB_2019 (hknpConvexPolytopeShape, 0x50 bytes)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    inline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float radius,
                                  int sizeOfBaseClass)
        : hknpConvexShape(numVertices, radius, sizeOfBaseClass)
    {
        const int planesOffset = sizeOfBaseClass + numVertices * int(sizeof(hkVector4f));
        const int facesOffset = planesOffset + numFaces * int(sizeof(hkVector4f));
        const int indicesOffset = facesOffset + numFaces * int(sizeof(Face));
        m_planes.m_size = hkUint16(numFaces);
        m_planes.m_offset = hkUint16(planesOffset - 0x40);
        m_faces.m_size = hkUint16(numFaces);
        m_faces.m_offset = hkUint16(facesOffset - 0x44);
        m_indices.m_offset = hkUint16(indicesOffset - 0x48);
        m_indices.m_size = hkUint16(numIndices);
        m_flags = 0x103;
    }

    // Q14: Resolve the index buffer from its relative offset at each access.
    inline hkUint8* accessIndices()
    {
        return hkAddByteOffset(reinterpret_cast<hkUint8*>(&m_indices), m_indices.m_offset);
    }

    static int __cdecl calcConvexPolytopeShapeSize(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);

    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<Face> m_faces;          // 0x44
    hkRelArray<hkUint8> m_indices;     // 0x48
    hkUint32 unk4c;                    // 0x4c
};

static_assert(sizeof(hknpShape) == 0x30, "hknpShape");
static_assert(sizeof(hknpConvexShape) == 0x40, "hknpConvexShape");
static_assert(sizeof(hknpConvexPolytopeShape) == 0x50, "hknpConvexPolytopeShape");
static_assert(sizeof(hknpConvexPolytopeShape::Face) == 4, "Face");

namespace hknpConvexPolytopeShapeUtils
{
    float __cdecl findFaceSupportAngle(hknpConvexPolytopeShape::Face* faces, int numFaces, int* indices,
                                       hkVector4f* vertices, int faceIndex, const hkVector4f& plane);
}

// Default radius, Havok/game conversion factors and the two cached height offsets.
extern const float DAT_142d2727c;
extern const float DAT_1438532c8;
extern const float DAT_146543df4;
extern float DAT_146543e60;
extern unsigned int DAT_146543e64;
extern float DAT_146543e68;

// src: PC_PDB_2019 (bhkCharacterControllerShapeManager, 0x340 bytes)
class bhkCharacterControllerShapeManager
{
private:
    hknpConvexShape* CreatePencilShape(NiPoint3A const& arTop, NiPoint3A const& arBottom, float afRadius,
                                       float afStepHeight, bool abShrinkConvex);
};

static inline void SetFacePlane(hkVector4f& arPlane, const hkVector4f& arBase, const hkVector4f& arA,
                                const hkVector4f& arB)
{
    hkVector4f edgeA;
    edgeA.setSub(arA, arBase);
    hkVector4f edgeB;
    edgeB.setSub(arB, arBase);
    hkVector4f cross;
    cross.setCross(edgeA, edgeB);
    hkVector4f normal;
    normal.setMul(cross, cross.lengthInverse<3>());
    normal.setPlaneConstant(arBase);
    arPlane = normal;
}

// src: PC_PDB_2019 0x141da3110
hknpConvexShape* bhkCharacterControllerShapeManager::CreatePencilShape(NiPoint3A const& arTop,
                                                                      NiPoint3A const& arBottom, float afRadius,
                                                                      float afStepHeight, bool abShrinkConvex)
{
    hkMonitorStream* const pStream = hkMonitorStream__m_instance.getData();
    if (pStream->m_end < pStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* const command = reinterpret_cast<hkMonitorStream::TimerCommand*>(pStream->m_end);
        command->m_commandAndMonitor = "TtbhkCharacterControllerShapeManager::CreatePencilShape";
        command->m_time0 = hkUint32(__rdtsc());
        pStream->m_end = reinterpret_cast<char*>(command + 1);
    }

    // Two lazily initialized offsets, in Havok units and game units.
    unsigned int uiGuardFlags = DAT_146543e64;
    float fDefaultHeightOffsetSC;
    if ((uiGuardFlags & 1) == 0)
    {
        fDefaultHeightOffsetSC = DAT_142d2727c;
        DAT_146543e60 = fDefaultHeightOffsetSC;
        uiGuardFlags |= 1;
        DAT_146543e64 = uiGuardFlags;
    }
    else
    {
        fDefaultHeightOffsetSC = DAT_146543e60;
    }
    float fDefaultHeightOffsetBS;
    if ((uiGuardFlags & 2) == 0)
    {
        fDefaultHeightOffsetBS = DAT_1438532c8 * fDefaultHeightOffsetSC;
        uiGuardFlags |= 2;
        DAT_146543e64 = uiGuardFlags;
        DAT_146543e68 = fDefaultHeightOffsetBS;
    }
    else
    {
        fDefaultHeightOffsetBS = DAT_146543e68;
    }

    static const float afRingCos[8] = { 1.0f, 0.7071f, 0.0f, -0.7071f, -1.0f, -0.7071f, 0.0f, 0.7071f };
    static const float afRingSin[8] = { 0.0f, 0.7071f, 1.0f, 0.7071f, 0.0f, -0.7071f, -1.0f, -0.7071f };

    // Q14: Construct each point from its components and retain the unshrunk radius for the tip.
    const float fFullRadius = DAT_146543df4 * afRadius;
    float fRadius = fFullRadius;
    NiPoint3 kTop(arTop.x, arTop.y, arTop.z);
    NiPoint3 kBottom(arBottom.x, arBottom.y, arBottom.z);
    if (abShrinkConvex)
    {
        fRadius -= fDefaultHeightOffsetSC;
        kBottom.z += fDefaultHeightOffsetBS;
        kTop.z -= fDefaultHeightOffsetBS;
    }

    // Two rings of eight vertices, two tips and two duplicate vertices for SIMD alignment.
    const int iNumVertices = 20;
    const int iNumIndices = 80;
    const int iNumFaces = 24;
    const int iSize = hknpConvexPolytopeShape::calcConvexPolytopeShapeSize(
        iNumVertices, iNumFaces, iNumIndices, sizeof(hknpConvexPolytopeShape));
    void* pBuffer = hkMemoryRouter::getInstance().heap().blockAlloc(iSize);
    hknpConvexPolytopeShape* const pShape = new (pBuffer) hknpConvexPolytopeShape(
        iNumVertices, iNumFaces, iNumIndices, 0.05f, sizeof(hknpConvexPolytopeShape));
    pShape->setMemorySizeAndFlags(iSize);
    const float fScale = DAT_146543df4;
    pShape->m_flags = 0x1c3;
    hkRelArray<hkcdVertex>& v = pShape->m_vertices;
    hkRelArray<hkVector4f>& planes = pShape->m_planes;
    hkRelArray<hknpConvexPolytopeShape::Face>& faces = pShape->m_faces;

    // Bottom tip and lower ring.
    hkVector4f pnt;
    pnt(0) = kBottom.x * fScale;
    pnt(1) = kBottom.y * fScale;
    pnt(2) = fScale * kBottom.z - fRadius;
    pnt(3) = 0.0f;
    v[0] = pnt;

    pnt(2) += afStepHeight + 0.1f;
    hkVector4f temp;
    for (int i = 0; i < 8; ++i)
    {
        temp = pnt;
        temp(0) += fRadius * afRingCos[i];
        temp(1) += fRadius * afRingSin[i];
        v[1 + i] = temp;
    }

    for (hkUint8 i = 0; i < 8; ++i)
    {
        const hkUint8 uiCurrent = hkUint8(i + 1);
        const hkUint8 uiNext = hkUint8(uiCurrent % 8 + 1);
        const hkVector4f base = v[0];
        SetFacePlane(planes[i], base, v[uiNext], v[uiCurrent]);
        pShape->accessIndices()[i * 3 + 0] = 0;
        pShape->accessIndices()[i * 3 + 1] = uiNext;
        pShape->accessIndices()[i * 3 + 2] = uiCurrent;
        faces[i].m_firstIndex = hkUint16(i * 3);
        faces[i].m_numIndices = 3;
    }

    // Q14: Scalar XYZ conversion order and the two half-radius steps match the upper ring and cap.
    pnt(0) = kTop.x * fScale;
    pnt(1) = kTop.y * fScale;
    pnt(2) = kTop.z * fScale;
    pnt(3) = 0.0f;
    pnt(2) += fFullRadius * 0.5f;
    for (int i = 0; i < 8; ++i)
    {
        temp = pnt;
        temp(0) = fRadius * afRingCos[i];
        temp(1) = fRadius * afRingSin[i];
        v[9 + i] = temp;
        v[9 + i].setInt24W(9 + i);
    }

    for (hkUint8 i = 0; i < 8; ++i)
    {
        const hkUint8 uiCurrent = hkUint8(i + 1);
        const hkUint8 uiNext = hkUint8(uiCurrent % 8 + 1);
        const hkVector4f base = v[uiCurrent];
        const hkUint8 uiNextTop = hkUint8(uiNext + 8);
        SetFacePlane(planes[8 + i], base, v[uiNextTop], v[uiCurrent + 8]);
        pShape->accessIndices()[24 + i * 4 + 0] = uiCurrent;
        pShape->accessIndices()[24 + i * 4 + 1] = uiNext;
        pShape->accessIndices()[24 + i * 4 + 2] = uiNextTop;
        pShape->accessIndices()[24 + i * 4 + 3] = hkUint8(uiCurrent + 8);
        faces[8 + i].m_firstIndex = hkUint16(24 + i * 4);
        faces[8 + i].m_numIndices = 4;
    }

    // Upper tip and cap triangles.
    pnt(2) += fFullRadius * 0.5f;
    v[17] = pnt;

    for (hkUint8 i = 0; i < 8; ++i)
    {
        const hkUint8 uiCurrent = hkUint8(i + 1);
        const hkUint8 uiNextTop = hkUint8(uiCurrent % 8 + 1 + 8);
        const hkVector4f base = v[17];
        SetFacePlane(planes[16 + i], base, v[8 + uiCurrent], v[uiNextTop]);
        pShape->accessIndices()[56 + i * 3 + 0] = 17;
        pShape->accessIndices()[56 + i * 3 + 1] = hkUint8(uiCurrent + 8);
        pShape->accessIndices()[56 + i * 3 + 2] = uiNextTop;
        faces[16 + i].m_firstIndex = hkUint16(56 + i * 3);
        faces[16 + i].m_numIndices = 3;
    }

    v[18] = v[17];
    v[19] = v[17];
    for (int i = 0; i < iNumVertices; ++i)
    {
        v[i].setInt24W(i);
    }

    // Calculate and quantize the face support angles.
    int intIndices[iNumIndices];
    for (int i = 0; i < iNumIndices; ++i)
    {
        intIndices[i] = pShape->accessIndices()[i];
    }
    for (int i = 0; i < iNumFaces; ++i)
    {
        const float fAngle = hknpConvexPolytopeShapeUtils::findFaceSupportAngle(
            faces.begin(), iNumFaces, intIndices, v.begin(), i, pShape->m_planes[i]);
        faces[i].m_minHalfAngle = hkUint8(hkMath::clamp(int(fAngle * 0.5f * 510.0f * 0.31830987f + 0.5f), 0, 255));
    }

    if (pStream->m_end < pStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(pStream->m_end);
        command->m_commandAndMonitor = "Et";
        command->m_time0 = hkUint32(__rdtsc());
        pStream->m_end = reinterpret_cast<char*>(command + 1);
    }
    return pShape;
}
}   // namespace f4m_141da3110
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
