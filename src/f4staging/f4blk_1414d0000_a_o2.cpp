// src/f4staging/f4blk_1414d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1414da9b0
namespace f4m_1414da9b0 {
struct hknpShape;
struct hknpShapeKeyIterator_256;

struct hknpShapeVtbl {
    void* pad00[20];
    int (__stdcall *GetShapeKeys)(const hknpShape* shape, unsigned int* keys, unsigned int capacity, unsigned int firstKey, const void* config);
};

struct hknpShape {
    const hknpShapeVtbl* vtbl;
};

struct hknpShapeKeyIterator_256 {
    const hknpShape* m_shape;
    unsigned char m_config[24];
    unsigned int m_keys[256];
    int m_numKeys;
    int m_index;
    void next();
};

// src: PC_PDB_2019 0x1414da9b0
void hknpShapeKeyIterator_256::next()
{
    ++m_index;
    if (m_numKeys == 256 && m_index >= 256) {
        unsigned int firstKey = m_keys[255];
        m_keys[0] = 0xffffffffu;
        int numKeys = m_shape->vtbl->GetShapeKeys(m_shape, m_keys, 256, firstKey, &m_config);
        m_index = 0;
        m_numKeys = numKeys;
    }
}
}   // namespace f4m_1414da9b0

// @f4 0x1414daa40
namespace f4m_1414daa40 {
// src: PC_PDB_2019 0x1414daa40

typedef __m128 hkQuadFloat32;

class hkVector4f;
typedef const hkVector4f& hkVector4fParameter;

class hkMatrix3f;
class hkRotationf;
class hkTransformf;

class hkVector4f {
public:
    hkQuadFloat32 m_quad;

    inline void setAdd(hkVector4fParameter v0, hkVector4fParameter v1) {
        m_quad = _mm_add_ps(v0.m_quad, v1.m_quad);
    }

    inline void _setRotatedDir(const hkMatrix3f& r, hkVector4fParameter b);
    inline void _setTransformedPos(const hkTransformf& t, hkVector4fParameter b);
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    template <int N>
    inline const hkVector4f& getColumn() const {
        return (&m_col0)[N];
    }
};

class hkRotationf : public hkMatrix3f {
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    inline const hkRotationf& getRotation() const { return m_rotation; }
    inline const hkVector4f& getTranslation() const { return m_translation; }
};

inline void hkVector4f::_setRotatedDir(const hkMatrix3f& r, hkVector4fParameter b)
{
    const hkQuadFloat32 c0 = r.getColumn<0>().m_quad;
    const hkQuadFloat32 c1 = r.getColumn<1>().m_quad;
    const hkQuadFloat32 c2 = r.getColumn<2>().m_quad;

    const hkQuadFloat32 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const hkQuadFloat32 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const hkQuadFloat32 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));

    const hkQuadFloat32 r0 = _mm_mul_ps(c0, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2, b2);

    m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

inline void hkVector4f::_setTransformedPos(const hkTransformf& t, hkVector4fParameter b)
{
    hkVector4f tb;
    tb._setRotatedDir(t.getRotation(), b);
    setAdd(tb, t.getTranslation());
}

template <typename FT>
class hkVector4UtilImpl {
public:
    static void transformPoints(const hkTransformf& t, const hkVector4f* vectorsIn, int numVectors, hkVector4f* vectorsOut);
};

void hkVector4UtilImpl<float>::transformPoints(const hkTransformf& t, const hkVector4f* vectorsIn, int numVectors, hkVector4f* vectorsOut)
{
    hkTransformf unaliased = t;
    int i = numVectors - 1;
    do {
        vectorsOut[i]._setTransformedPos(unaliased, vectorsIn[i]);
    } while (--i >= 0);
}
}   // namespace f4m_1414daa40
