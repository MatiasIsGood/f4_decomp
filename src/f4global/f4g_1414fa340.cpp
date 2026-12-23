// src: PC_PDB_2019 0x1414fa340
#include "f4_common.h"
#include <xmmintrin.h>

class hkVector4f {
public:
    __m128 m_quad;

    void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }

    void setAll(const hkVector4f& v, int i) {
        if (i == 1) {
            m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        }
    }

    template <int A, int B, int C, int D>
    void setPermutation(const hkVector4f& v) {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(D, C, B, A));
    }
};

class hknpHeightFieldShape {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void getMinMax4(int level, int x, int y, hkVector4f* minYOut, hkVector4f* maxYOut);

    uint8_t pad08[0xd8];
    int m_minLevel;
};

namespace {

template <int A, int B>
class QuadTreeWalker {
public:
    struct StackEntry {
        hkVector4f m_min;
        hkVector4f m_max;
        int m_level;
        int m_x;
        int m_y;
        int m_pad;
    };

    const StackEntry& top() const {
        return m_stack[m_stackSize - 1];
    }

    void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut);

    StackEntry m_stack[48];
    int m_stackSize;
    int m_pad904;
    hknpHeightFieldShape* m_shape;
};

template <>
void QuadTreeWalker<0, 0>::calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut) {
    hkVector4f minY;
    minY.setAll(top().m_min, 1);
    hkVector4f maxY;
    maxY.setAll(top().m_max, 1);
    *minYOut = minY;
    *maxYOut = maxY;
    int nextlevel = m_stack[m_stackSize - 1].m_level - 1;
    if (nextlevel >= m_shape->m_minLevel) {
        m_shape->getMinMax4(nextlevel, m_stack[m_stackSize - 1].m_x, m_stack[m_stackSize - 1].m_y, minYOut, maxYOut);
        hkVector4f permMin;
        hkVector4f permMax;
        switch (rotOffset) {
            case 1:
                permMin.setPermutation<1, 2, 3, 0>(*minYOut);
                permMax.setPermutation<1, 2, 3, 0>(*maxYOut);
                break;
            case 2:
                permMin.setPermutation<2, 3, 0, 1>(*minYOut);
                permMax.setPermutation<2, 3, 0, 1>(*maxYOut);
                break;
            case 3:
                permMin.setPermutation<3, 0, 1, 2>(*minYOut);
                permMax.setPermutation<3, 0, 1, 2>(*maxYOut);
                break;
            default:
                return;
        }
        *minYOut = permMin;
        *maxYOut = permMax;
    }
}

} // namespace
