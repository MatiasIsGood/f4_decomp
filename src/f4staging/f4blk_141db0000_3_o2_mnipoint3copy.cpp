// src/f4staging/f4blk_141db0000_3_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"

// @f4 0x141db3f30
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141db3f30 {
// src: PC_PDB_2019 0x141db3f30
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const __m128 DAT_142c4a520;
extern const __m128 DAT_142c5af20, DAT_142c68f70;

class NiBound {
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
    NiBound& operator=(const NiBound& b) {
        m_kCenter = b.m_kCenter;
        m_fRadius = b.m_fRadius;
        return *this;
    }
    void Calculate(unsigned count, const __m128* vertices);
};
class BSGeometry {
public:
    char sceneObject[288];
    NiBound kModelBound;
    char renderState[32];
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    char flags[7];
};
class BSTriShape : public BSGeometry {
public:
    char counts[16];
};
class BSDynamicTriShape : public BSTriShape {
public:
    void UnlockDynamicData();
    char dynamicState[64];
};
const void* FUN_141bc3430(BSDynamicTriShape*);
template<class T> class NiPointer;
template<> class NiPointer<BSTriShape> {
public:
    BSTriShape* m_pObject;
    BSTriShape* operator->() const { return m_pObject; }
};
struct hclVectorBuffer {
    void* m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void* m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh, m_meshFromWorld;
    unsigned m_currentShadowIndex;
};
namespace BSClothUtils {
class BSTriShapeBuffer : public hclBuffer {
public:
    virtual hkResult notifyEndAccess();
    NiPointer<BSTriShape> spTriShape;
    __m128 *pPositionBuffer, *pNormalBuffer, *pBiNormalBuffer, *pTangentBuffer;
};
}
static_assert(sizeof(BSDynamicTriShape)==432 && sizeof(NiBound)==16,"shape");
static_assert(sizeof(BSClothUtils::BSTriShapeBuffer)==320 && sizeof(hclBuffer)==272,"buffers");
namespace BSGraphics { namespace Utility {
    void ConvertFloatToUByteStream(unsigned char*,unsigned,float*,unsigned,unsigned,float,float,unsigned short*);
    void ConvertFloatToHalfStream(unsigned short*,unsigned,float*,unsigned,unsigned,unsigned short*);
} }
namespace DirectX { namespace PackedVector {
    unsigned short* XMConvertFloatToHalfStream(unsigned short*,size_t,const float*,size_t,size_t);
} }
namespace DirectX {
typedef __m128 XMVECTOR;
inline XMVECTOR lengthSquared(const XMVECTOR& V) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp =
      _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));

  return vLengthSq;
}
inline XMVECTOR XMVector3Normalize(const XMVECTOR& V, XMVECTOR infinity, XMVECTOR nan) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp =
      _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
  XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);

  XMVECTOR vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vZeroMask, vResult);
  vLengthSq = _mm_cmpneq_ps(vLengthSq, infinity);
  vResult = _mm_div_ps(V, vResult);
  vResult = _mm_and_ps(vResult, vZeroMask);

  XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, nan);
  XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
  vResult = _mm_or_ps(vTemp2, vTemp1);
  return vResult;
}

} // namespace DirectX

inline void NiBound::Calculate(unsigned count, const __m128 *vertices) {
    __m128 lo = vertices[0], hi = lo;
    for(unsigned i=1; i<count; ++i) {
        lo = _mm_min_ps(lo,vertices[i]);
        hi = _mm_max_ps(hi,vertices[i]);
    }
    __m128 middle = _mm_mul_ps(_mm_add_ps(lo,hi),DAT_142c68f70);
    _mm_store_ss(&m_kCenter.x,middle);
    _mm_store_ss(&m_kCenter.y,_mm_shuffle_ps(middle,middle,0x55));
    _mm_store_ss(&m_kCenter.z,_mm_shuffle_ps(middle,middle,0xaa));
    __m128 largest = _mm_setzero_ps();
    for(unsigned i=0;i<count;++i)
        largest = _mm_max_ps(largest,DirectX::lengthSquared(_mm_sub_ps(vertices[i],middle)));
    _mm_store_ss(&m_fRadius,_mm_sqrt_ps(largest));
}

// src: PC_PDB_2019 0x141db3f30
hkResult BSClothUtils::BSTriShapeBuffer::notifyEndAccess() {
    BSDynamicTriShape *shape = static_cast<BSDynamicTriShape *>(spTriShape.m_pObject);
    if (shape->ucType == 4) {
        unsigned char *data = static_cast<unsigned char *>(const_cast<void*>(FUN_141bc3430(shape)));
        unsigned stride = static_cast<unsigned>((spTriShape->uiVertexDesc >> 2) & 60);
        if (pPositionBuffer) {
            unsigned short *dest = reinterpret_cast<unsigned short *>(data);
            DirectX::PackedVector::XMConvertFloatToHalfStream(dest + 0, stride, &pPositionBuffer->m128_f32[0], 16, m_positions.m_numElements);
            DirectX::PackedVector::XMConvertFloatToHalfStream(dest + 1, stride, &pPositionBuffer->m128_f32[1], 16, m_positions.m_numElements);
            DirectX::PackedVector::XMConvertFloatToHalfStream(dest + 2, stride, &pPositionBuffer->m128_f32[2], 16, m_positions.m_numElements);
        }
        const __m128& inf=DAT_142c4a520;
        const __m128& qnan=DAT_142c5af20;
        if (pNormalBuffer) {
            for(unsigned i=0; i<m_normals.m_numElements; ++i)
                pNormalBuffer[i] = DirectX::XMVector3Normalize(pNormalBuffer[i], inf, qnan);
            unsigned offset = static_cast<short>(spTriShape->uiVertexDesc >> 14) & 60u;
            unsigned char *dest = data + offset;
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 0, stride, &pNormalBuffer->m128_f32[0], 16, m_normals.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 1, stride, &pNormalBuffer->m128_f32[1], 16, m_normals.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 2, stride, &pNormalBuffer->m128_f32[2], 16, m_normals.m_numElements, -1.0f, 1.0f, 0);
        }
        if (pBiNormalBuffer) {
            for(unsigned i=0; i<m_biTangents.m_numElements; ++i)
                pBiNormalBuffer[i] = DirectX::XMVector3Normalize(pBiNormalBuffer[i], inf, qnan);
            unsigned offset = static_cast<short>(spTriShape->uiVertexDesc >> 18) & 60u;
            unsigned char *dest = data + offset;
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 0, stride, &pBiNormalBuffer->m128_f32[0], 16, m_biTangents.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 1, stride, &pBiNormalBuffer->m128_f32[1], 16, m_biTangents.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 2, stride, &pBiNormalBuffer->m128_f32[2], 16, m_biTangents.m_numElements, -1.0f, 1.0f, 0);
        }
        if (pTangentBuffer) {
            for(unsigned i=0; i<m_tangents.m_numElements; ++i)
                pTangentBuffer[i] = DirectX::XMVector3Normalize(pTangentBuffer[i], inf, qnan);
            unsigned normalOffset = static_cast<short>(spTriShape->uiVertexDesc >> 14) & 60u;
            unsigned binormalOffset = static_cast<short>(spTriShape->uiVertexDesc >> 18) & 60u;
            BSGraphics::Utility::ConvertFloatToHalfStream(reinterpret_cast<unsigned short *>(data) + 3, stride, &pTangentBuffer->m128_f32[0], 16, m_tangents.m_numElements, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(data + normalOffset + 3, stride, &pTangentBuffer->m128_f32[1], 16, m_tangents.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(data + binormalOffset + 3, stride, &pTangentBuffer->m128_f32[2], 16, m_tangents.m_numElements, -1.0f, 1.0f, 0);
        }
        shape->UnlockDynamicData();
        NiBound bound;
        if (m_positions.m_numElements && pPositionBuffer)
            bound.Calculate(m_positions.m_numElements, pPositionBuffer);
        shape->kModelBound = bound;
    }
    m_positions.m_bufferStart = 0;
    m_normals.m_bufferStart = 0;
    m_tangents.m_bufferStart = 0;
    m_biTangents.m_bufferStart = 0;
    return HK_SUCCESS;
}
}   // namespace f4m_141db3f30
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
