// src/f4staging/f4blk_142130000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14213afc0
namespace f4m_14213afc0 {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix2x4 {
public:
    T m[8];
};

class Texture;
class TextureManager;
class Image;

typedef Texture* (*GetTextureFn)(Image*, TextureManager*);
typedef bool (*GetUvOverrideFn)(Image*, Matrix2x4<float>*);
typedef void (*GetMatrixFn)(Texture*, Matrix2x4<float>*);
struct Size { uint32_t w, h; uint64_t reserved; };
typedef void (*GetSizeFn)(Image*, Size*);

class Image {
public:
    // src: PC_PDB_2019 0x14213afc0
    virtual void GetUVGenMatrix(Matrix2x4<float>* mat, TextureManager* manager);
};

} // namespace Render
} // namespace Scaleform

void FUN_1421ad8c0(void* mat, const void* a, const void* b);

// src: PC_PDB_2019 0x14213afc0
void Scaleform::Render::Image::GetUVGenMatrix(Matrix2x4<float>* mat, TextureManager* manager)
{
    Scaleform::Render::Texture* r = ((Scaleform::Render::GetTextureFn)(*(void***)this)[21])(this, manager);
    if (r)
    {
        Scaleform::Render::Matrix2x4<float> uvGenMatrix;
        Scaleform::Render::Matrix2x4<float> invImageMatrix;
        if (((Scaleform::Render::GetUvOverrideFn)(*(void***)this)[16])(this, &uvGenMatrix))
        {
            ((Scaleform::Render::GetMatrixFn)(*(void***)r)[7])(r, &invImageMatrix);
            FUN_1421ad8c0(mat, &uvGenMatrix, &invImageMatrix);
        }
        else
        {
            ((Scaleform::Render::GetMatrixFn)(*(void***)r)[7])(r, mat);
        }
        Scaleform::Render::Size size;
        ((Scaleform::Render::GetSizeFn)(*(void***)this)[6])(this, &size);
        float h = (float)size.h;
        float w = (float)size.w;
        mat->m[3] += mat->m[0] * w + mat->m[1] * h;
        mat->m[7] += mat->m[4] * w + mat->m[5] * h;
    }
    else
    {
        mat->m[0] = 1.0f;
        mat->m[1] = 0.0f;
        mat->m[2] = 0.0f;
        mat->m[3] = 0.0f;
        mat->m[4] = 0.0f;
        mat->m[5] = 1.0f;
        mat->m[6] = 0.0f;
        mat->m[7] = 0.0f;
    }
}
}   // namespace f4m_14213afc0
