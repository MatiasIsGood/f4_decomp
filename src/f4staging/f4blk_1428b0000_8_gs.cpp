// src/f4staging/f4blk_1428b0000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1428b8290
namespace f4m_1428b8290 {
namespace Umbra
{
class ImpCameraTransform;
}

struct RenderStateBlock
{
    RenderStateBlock(const Umbra::ImpCameraTransform* camera, float depth, int width, int height, int flags)
    {
        FUN_1428a8660(camera, depth, width, height, flags);
    }

    void FUN_1428a8660(const Umbra::ImpCameraTransform* camera, float depth, int width, int height, int flags);
    RenderStateBlock& operator=(const RenderStateBlock& other);

    unsigned char m_data[0x4c0];
    __m128 m_depthScale;
    unsigned char m_pad4d0[0x580 - 0x4d0];
    int m_width;
    int m_height;
    int m_flags;
    unsigned char m_pad58c[4];
};

namespace Umbra
{
class CameraTransform
{
 public:
    const ImpCameraTransform* getImp() const
    {
        return this ? (const ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    }

 private:
    unsigned char m_mem[0x1d0];
};

class ImpOcclusionBuffer
{
 public:
    RenderStateBlock m_transformer;
};

class OcclusionBuffer
{
 public:
    void setCameraTransform(const CameraTransform& camera);

 private:
    unsigned char m_mem[0x5b0];
};
}

namespace Umbra
{
// src: PDB 1.10.155 0x1428b8290 (Umbra::OcclusionBuffer::setCameraTransform)
void OcclusionBuffer::setCameraTransform(const CameraTransform& camera)
{
    ImpOcclusionBuffer* imp = !this ? 0 : (ImpOcclusionBuffer*)(((uintptr_t)this + 15) & ~(uintptr_t)15);
    RenderStateBlock& old = imp->m_transformer;
    float depth;
    _mm_store_ss(&depth, old.m_depthScale);
    int flags = old.m_flags;
    int height = old.m_height;
    RenderStateBlock transformer(camera.getImp(), depth, old.m_width, height, flags);
    imp->m_transformer = transformer;
}
}
}   // namespace f4m_1428b8290
