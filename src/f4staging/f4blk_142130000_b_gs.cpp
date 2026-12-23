// src/f4staging/f4blk_142130000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14213b0d0
namespace f4m_14213b0d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp, Image::GetUVNormMatrix
// src: PC_PDB_2019 0x14213b0d0

namespace Scaleform {
namespace Render {

template <class T>
struct Size
{
    T Width, Height;
    Size() {}
    Size(T w, T h) { SetSize(w, h); }
    Size(const Size<T>& sz) { SetSize(sz.Width, sz.Height); }
    void SetSize(T w, T h) { Width = w; Height = h; }
    bool operator!=(const Size<T>& s) const { return Width != s.Width || Height != s.Height; }
};

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
    Size<T> GetSize() const { return Size<T>(x2 - x1, y2 - y1); }
};

typedef Rect<unsigned> ImageRect;
typedef Size<unsigned> ImageSize;

template <class T>
class Matrix2x4
{
public:
    enum NoInitType { NoInit };
    Matrix2x4(NoInitType) {}
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }
    Matrix2x4& PrependTranslation(T dx, T dy)
    {
        M[0][3] += M[0][0] * dx + M[0][1] * dy;
        M[1][3] += M[1][0] * dx + M[1][1] * dy;
        return *this;
    }
    Matrix2x4& PrependScaling(T sx, T sy);
    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

class TextureManager;

class Texture
{
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual void Slot4() {}
    virtual void Slot5() {}
    virtual void Slot6() {}
    virtual void GetUVGenMatrix(Matrix2F* mat);   // slot 7, +0x38
    ImageSize GetSize() const { return Size; }
    char      pad[0x28];
    ImageSize Size;   // +0x30
};

class Image
{
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual void Slot4() {}
    virtual void Slot5() {}
    virtual ImageRect GetRect() const;   // slot 6, +0x30
    virtual void Slot7() {}
    virtual void Slot8() {}
    virtual void Slot9() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual bool GetMatrixInverse(Matrix2F* matrix) const;   // slot 16, +0x80
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual Texture* GetTexture(TextureManager* manager);   // slot 21, +0xa8
    virtual void Slot22() {}
    virtual void GetUVNormMatrix(Matrix2F* mat, TextureManager* manager);   // slot 23
};

void Image::GetUVNormMatrix(Matrix2F* mat, TextureManager* manager)
{
    Texture* texture = GetTexture(manager);
    if (texture)
    {
        texture->GetUVGenMatrix(mat);
        ImageRect r = GetRect();

        if (r.GetSize() != texture->GetSize())
        {
            Matrix2F invImageMatrix(Matrix2F::NoInit);
            if (GetMatrixInverse(&invImageMatrix))
                mat->Prepend(invImageMatrix);
        }
        mat->PrependTranslation((float)r.x1, (float)r.y1);
    }
    else
    {
        mat->SetIdentity();
    }

    ImageSize s = GetRect().GetSize();
    mat->PrependScaling((float)s.Width, (float)s.Height);
}

}
}
}   // namespace f4m_14213b0d0
