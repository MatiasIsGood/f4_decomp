// src/f4staging/f4blk_1428a0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1428abab0
namespace f4m_1428abab0 {
void UmbraMatrix4x4SetIdentity(float* matrix);

namespace Umbra
{
    class OcclusionBuffer;

    class Matrix4x4
    {
    public:
        Matrix4x4() { UmbraMatrix4x4SetIdentity(&m[0][0]); }

        float m[4][4];
    };

    // Reasoned: a 4-float vector whose default constructor clears it.
    struct Vector4
    {
        Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

        float x;
        float y;
        float z;
        float w;
    };

    // Private state of an OcclusionBuffer, kept 16-byte aligned inside it.
    // The constructor leaves the raw buffers uninitialized.
    class ImpOcclusionBuffer
    {
    public:
        ImpOcclusionBuffer()
        {
            uiUnknown4A0 = 0;
            uiUnknown4A8 = 0;
            kUnknown570 = _mm_setzero_si128();
            uiUnknown590 = 0;
            bUnknown598 = false;
            uiUnknown59C = 0;
        }

        ImpOcclusionBuffer& operator=(const ImpOcclusionBuffer& rhs);

        Matrix4x4 kMatrixA;                     // 000
        Matrix4x4 kMatrixB;                     // 040
        Vector4 kVectors[22];                   // 080
        uint8_t ucBuffer1E0[0x2c0];             // 1E0 not set by the constructor
        uint64_t uiUnknown4A0;                  // 4A0
        uint32_t uiUnknown4A8;                  // 4A8
        uint8_t ucBuffer4AC[0xc4];              // 4AC not set by the constructor
        __m128i kUnknown570;                    // 570
        uint8_t ucBuffer580[0x10];              // 580 not set by the constructor
        uint64_t uiUnknown590;                  // 590
        bool bUnknown598;                       // 598 tested by OcclusionBuffer::combine
        uint32_t uiUnknown59C;                  // 59C
    };
}

// src: name unknown; reasoned role (resets the aligned ImpOcclusionBuffer inside an Umbra::OcclusionBuffer to its default state)
void FUN_1428abab0(Umbra::OcclusionBuffer* pBuffer)
{
    Umbra::ImpOcclusionBuffer* pImp;
    if (pBuffer == 0)
        pImp = 0;
    else
        pImp = (Umbra::ImpOcclusionBuffer*)(((uintptr_t)pBuffer + 15) & ~(uintptr_t)15);
    *pImp = Umbra::ImpOcclusionBuffer();
}
}   // namespace f4m_1428abab0
