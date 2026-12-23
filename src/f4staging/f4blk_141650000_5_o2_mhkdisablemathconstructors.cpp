// src/f4staging/f4blk_141650000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141655620
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141655620 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

// Havok 2014.1 Common/Base/Container/RelArray/hkRelArray.h
template <class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    int getSize() const {
        return m_size;
    }
    const T &operator[](int i) const {
        return begin()[i];
    }
    const T *begin() const {
        return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
    }
};
// Havok 2014.1 Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
namespace hkcdGsk {
struct Cache {
    hkUint8 m_vertexIds[4], m_dimAb;
};
}
class __declspec(align(16)) hknpShape : public hkReferencedObject {
  public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void *m_properties;
    hkUint8 m_padding[8];
};
class hknpConvexShape : public hknpShape {
  public:
    hkRelArray<hkVector4f> m_vertices;
};
extern const float DAT_1438317b0[];

class hknpConvexPolytopeShape : public hknpConvexShape {
  public:
    struct Face {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices, m_minHalfAngle;
    };
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
    // Helper name is ours; four-at-a-time search matches hkcdSupportingVertex.inl / 0x141657ee0.
    __forceinline int getSupportingPlaneIndex(const hkVector4f &normal) const {
        const int lastBlock = m_faces.getSize() - 4;
        const hkVector4f *planes = m_planes.begin();
        // Q14: declaration order of bestDots, curIndices, bestIndices, step settles the setSelect and dot<3> operand ties.
        hkVector4f bestDots;
        hkIntVector curIndices = hkIntVector::getConstant<HK_QUADINT_0123>();
        hkIntVector bestIndices;
        bestIndices.setAll(lastBlock);
        hkIntVector step;
        step.setAll(4);
        hkVector4fUtil::dot3_1vs4(normal, planes[lastBlock], planes[lastBlock + 1], planes[lastBlock + 2],
                                  planes[lastBlock + 3], bestDots);
        bestIndices.setAddS32(bestIndices, curIndices);
        for (int i = 0; i < lastBlock; i += 4, planes += 4) {
            hkVector4f dots;
            hkVector4fUtil::dot3_1vs4(normal, planes[0], planes[1], planes[2], planes[3], dots);
            hkVector4fComparison better = bestDots.less(dots);
            bestDots.setSelect(better, dots, bestDots);
            bestIndices.setSelect(better, curIndices, bestIndices);
            curIndices.setAddS32(curIndices, step);
        }
        return bestIndices.getFirstComponentAtVectorMax(bestDots);
    }
    __forceinline void getFaceInfo(int face, hkVector4f &planeOut, int &minAngleOut) const {
        planeOut = m_planes[face];
        minAngleOut = m_faces[face].m_minHalfAngle;
    }
    // Helper name is ours.
    __forceinline bool withinAngle(const hkVector4f &normal, const Face &face, unsigned index) const {
        const hkVector4f &plane = m_planes[index];
        hkSimdFloat32 dot = normal.dot<3>(plane);
        hkSimdFloat32 cosine;
        cosine.load<1>(&DAT_1438317b0[face.m_minHalfAngle]);
        return dot.isGreaterEqual(cosine);
    }
    virtual int getSupportingFace(const hkVector4f &direction, const hkVector4f &surfacePoint,
                                  const hkcdGsk::Cache *gskCache, bool useB, unsigned prevFaceId,
                                  hkVector4f &planeOut, int &minAngleOut) const;
};
static_assert(offsetof(hknpConvexPolytopeShape, m_faces) == 0x44, "face layout");
namespace hknpConvexPolytopeShapeUtils {
static __forceinline int findBestFaceFromSingleVertex(const hknpConvexPolytopeShape::Face *faces, int count,
                                                      const hkUint8 *indices, const hkVector4f *vertices,
                                                      const hkVector4f *planes, int vertex,
                                                      const hkVector4f &normal, int face) {
    hkSimdFloat32 bestEdgeDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 bestFaceDot = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    for (int i = 0; i < count; ++i) {
        int n = faces[i].m_numIndices;
        // Q14: plane reference declared right after the face count keeps the dot product operand order and increment in place.
        const hkVector4f &plane = planes[i];
        int prev = n - 1;
        for (int j = 0; j < n; prev = j++) {
            unsigned a = indices[prev];
            hkVector4f edge;
            if (a == static_cast<unsigned>(vertex))
                edge.setSub(vertices[a], vertices[indices[j]]);
            else if (indices[j] == vertex)
                edge.setSub(vertices[indices[j]], vertices[a]);
            else
                continue;
            edge.normalize<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
            hkSimdFloat32 dot = edge.dot<3>(normal);
            if (dot.isEqual(bestEdgeDot)) {
                hkSimdFloat32 faceDot = normal.dot<3>(plane);
                if (faceDot > bestFaceDot) {
                    bestFaceDot = faceDot;
                    face = i;
                }
            } else if (dot.isLess(bestEdgeDot)) {
                bestEdgeDot = dot;
                bestFaceDot = normal.dot<3>(plane);
                face = i;
            }
        }
        indices += n;
    }
    return face;
}
static __forceinline int findBestFaceFromTwoVertices(const hknpConvexPolytopeShape::Face *faces, int count,
                                                     const hkUint8 *indices, const hkVector4f *,
                                                     const hkVector4f *planes, int a, int b,
                                                     const hkVector4f &normal, int face) {
    int adjacent[2], numAdjacent = 0;
    for (int i = 0; i < count; ++i) {
        bool hasA = false, hasB = false;
        for (int j = 0; j < faces[i].m_numIndices; ++j) {
            hkUint8 v = *indices;
            if (v == a)
                hasA = true;
            if (v == b)
                hasB = true;
            ++indices;
        }
        if (hasA && hasB) {
            adjacent[numAdjacent++] = i;
            if (numAdjacent == 2)
                break;
        }
    }
    if (numAdjacent) {
        int first = adjacent[0];
        if (numAdjacent == 2 && planes[adjacent[1]].dot<3>(normal) > planes[first].dot<3>(normal))
            return adjacent[1];
        return first;
    }
    return face;
}
}

// src: PC_PDB_2019 0x141655620
int hknpConvexPolytopeShape::getSupportingFace(const hkVector4f &direction, const hkVector4f &,
                                               const hkcdGsk::Cache *gskCache, bool useB, unsigned prevFaceId,
                                               hkVector4f &planeOut, int &minAngleOut) const {
    // Q14: reference to m_faces keeps the separate face-count load in getSupportingPlaneIndex.
    const hkRelArray<Face> &faceArray = m_faces;
    const Face *faces = faceArray.begin();
    int count = faceArray.getSize();
    hkVector4f normal;
    normal.setNeg<4>(direction);
    int face;
    if (prevFaceId != ~0u && withinAngle(normal, faces[prevFaceId], prevFaceId)) {
        face = prevFaceId;
    } else {
        const hkVector4f *planes = m_planes.begin();
        face = getSupportingPlaneIndex(normal);
        if (!(m_flags & 0x80) &&
            (prevFaceId == static_cast<unsigned>(face) || !withinAngle(normal, faces[face], face))) {
            const hkUint8 *ids = gskCache->m_vertexIds;
            int dim;
            if (!useB) {
                dim = gskCache->m_dimAb >> 6;
            } else {
                ids += gskCache->m_dimAb >> 6;
                dim = gskCache->m_dimAb & 3;
            }
            switch (dim) {
            case 2:
                face = hknpConvexPolytopeShapeUtils::findBestFaceFromTwoVertices(
                    faces, count, m_indices.begin(), m_vertices.begin(), planes, ids[0], ids[1], normal, face);
                break;
            case 1:
                face = hknpConvexPolytopeShapeUtils::findBestFaceFromSingleVertex(
                    faces, count, m_indices.begin(), m_vertices.begin(), planes, ids[0], normal, face);
                break;
            }
        }
    }
    getFaceInfo(face, planeOut, minAngleOut);
    return face;
}
}   // namespace f4m_141655620
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
