// src/f4staging/f4blk_1421d0000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d7580
namespace f4m_1421d7580 {
namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

private:
    long RefCount;
};

namespace Render {

class MeshBase;
class TextureManager;
class GradientData;
class MorphShapeData;
struct Scale9GridData;

template <class T> class __declspec(align(16)) Matrix2x4 {
public:
    enum NoInitType { NoInit };

    Matrix2x4() { SetIdentity(); }
    explicit Matrix2x4(NoInitType) {}

    Matrix2x4(const Matrix2x4& other) { SetMatrix(other); }

    Matrix2x4& operator=(const Matrix2x4& other)
    {
        SetMatrix(other);
        return *this;
    }

    void SetMatrix(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
    }

    void SetIdentity()
    {
        M[0][0] = T(1);
        M[0][1] = T(0);
        M[0][2] = T(0);
        M[0][3] = T(0);
        M[1][0] = T(0);
        M[1][1] = T(1);
        M[1][2] = T(0);
        M[1][3] = T(0);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 inverse;
        inverse.SetInverse(*this);
        return inverse;
    }

    void SetInverse(const Matrix2x4& other);
    Matrix2x4& Invert();
    Matrix2x4& Append(const Matrix2x4& other);

    void SetLerp(const Matrix2x4& start, const Matrix2x4& end, T ratio)
    {
        for (unsigned column = 0; column < 4; ++column) {
            M[0][column] = (end.M[0][column] - start.M[0][column]) * ratio + start.M[0][column];
            M[1][column] = (end.M[1][column] - start.M[1][column]) * ratio + start.M[1][column];
        }
    }

    Matrix2x4& Prepend(const Matrix2x4& other)
    {
        const Matrix2x4 original(*this);
        M[0][0] = original.M[0][0] * other.M[0][0] + original.M[0][1] * other.M[1][0];
        M[1][0] = original.M[1][0] * other.M[0][0] + original.M[1][1] * other.M[1][0];
        M[0][1] = original.M[0][0] * other.M[0][1] + original.M[0][1] * other.M[1][1];
        M[1][1] = original.M[1][0] * other.M[0][1] + original.M[1][1] * other.M[1][1];
        M[0][2] = M[1][2] = T(0);
        M[0][3] = original.M[0][0] * other.M[0][3] + original.M[0][1] * other.M[1][3] + original.M[0][3];
        M[1][3] = original.M[1][0] * other.M[0][3] + original.M[1][1] * other.M[1][3] + original.M[1][3];
        return *this;
    }

    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

class HAL {
    struct VirtualTable {
        void (*earlierSlots[61])();
        TextureManager* (*GetTextureManager)(const HAL*);
    };

    const VirtualTable* Table;

public:
    TextureManager* GetTextureManager() const { return Table->GetTextureManager(this); }
};

class Renderer2DImpl {
    unsigned char EarlierFields[0x50];
    HAL* pHAL;

public:
    HAL* GetHAL() const { return pHAL; }
};

class Image {
    struct VirtualTable {
        void (*earlierSlots[22])();
        void (*GetUVGenMatrix)(Image*, Matrix2F*, TextureManager*);
    };

    const VirtualTable* Table;

public:
    void GetUVGenMatrix(Matrix2F* matrix, TextureManager* manager)
    {
        Table->GetUVGenMatrix(this, matrix, manager);
    }
};

struct ComplexFill : RefCountImplCore {
    Image* pImage;
    GradientData* pGradient;
    Matrix2F Matrix;
};

class MeshProvider {
public:
    virtual void GetFillMatrix(MeshBase* mesh, Matrix2F* matrix, unsigned layer,
                               unsigned fill, unsigned meshGenFlags);
};

class MeshBase {
    unsigned char EarlierFields[0x50];
    Renderer2DImpl* pRenderer;
    MeshProvider* pProvider;
    Scale9GridData* pScale9Grid;
    Matrix2F ViewMatrix;
    float MorphRatio;

public:
    Renderer2DImpl* GetRenderer() const { return pRenderer; }
    const Scale9GridData* GetScale9Grid() const { return pScale9Grid; }
    float GetMorphRatio() const { return MorphRatio; }
};

class ShapeMeshProvider : public RefCountImplCore, public MeshProvider {
public:
    virtual void GetFillMatrix(MeshBase* mesh, Matrix2F* matrix, unsigned layer,
                               unsigned fill, unsigned meshGenFlags);

private:
    ComplexFill* getComplexFill(unsigned layer, unsigned fill, unsigned* style) const;
    Matrix2F getMorphMatrix(unsigned layer, unsigned fill) const;
    void computeImgAdjustMatrix(const Scale9GridData* scale9Grid, unsigned layer,
                                unsigned style, Matrix2F* matrix);

    unsigned char EarlierFields[0x48];
    MorphShapeData* pMorphData;
};

// src: PC_PDB_2019 0x1421d7580
void ShapeMeshProvider::GetFillMatrix(MeshBase* mesh, Matrix2F* matrix, unsigned layer,
                                      unsigned fill, unsigned)
{
    unsigned style = 0;
    const ComplexFill* complexFill = getComplexFill(layer, fill, &style);
    if (complexFill) {
        *matrix = complexFill->Matrix;
        if (pMorphData) {
            const float morphRatio = mesh->GetMorphRatio();
            if (morphRatio != 0.0f) {
                const Matrix2F morphInverse = getMorphMatrix(layer, fill).GetInverse();
                matrix->SetLerp(complexFill->Matrix.GetInverse(), morphInverse, morphRatio);
                matrix->Invert();
            }
        }

        const Scale9GridData* scale9Grid = 0;
        if (mesh)
            scale9Grid = mesh->GetScale9Grid();
        if (scale9Grid) {
            Matrix2F adjustment;
            computeImgAdjustMatrix(scale9Grid, layer, style, &adjustment);
            matrix->Prepend(adjustment.GetInverse());
        }
        if (complexFill->pImage) {
            Matrix2F uvMatrix(Matrix2F::NoInit);
            TextureManager* textureManager = mesh->GetRenderer()->GetHAL()->GetTextureManager();
            complexFill->pImage->GetUVGenMatrix(&uvMatrix, textureManager);
            matrix->Append(uvMatrix);
        }
    } else {
        *matrix = Matrix2F();
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d7580
