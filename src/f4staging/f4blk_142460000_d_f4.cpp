// src/f4staging/f4blk_142460000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14246d450
namespace f4m_14246d450 {
namespace Scaleform {

namespace Render {

template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class __declspec(align(16)) Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4() {}
    Matrix2x4(const Matrix2x4<T>& m) {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }

    void SetInverse(const Matrix2x4<T>& m);
    Matrix2x4<T>& Append(const Matrix2x4<T>& m);

    Matrix2x4<T>& Invert() {
        SetInverse(Matrix2x4<T>(*this));
        return *this;
    }

    Matrix2x4<T>& SetParlToParl(const T* src, const T* dst) {
        M[0][0] = src[2] - src[0];
        M[0][1] = src[4] - src[0];
        M[0][2] = 0;
        M[0][3] = src[0];
        M[1][0] = src[3] - src[1];
        M[1][1] = src[5] - src[1];
        M[1][2] = 0;
        M[1][3] = src[1];
        Matrix2x4<T> m;
        m.M[0][0] = dst[2] - dst[0];
        m.M[0][1] = dst[4] - dst[0];
        m.M[0][2] = 0;
        m.M[0][3] = dst[0];
        m.M[1][0] = dst[3] - dst[1];
        m.M[1][1] = dst[5] - dst[1];
        m.M[1][2] = 0;
        m.M[1][3] = dst[1];
        Invert();
        Append(m);
        return *this;
    }

    Matrix2x4<T>& SetRectToRect(T sx1, T sy1, T sx2, T sy2, T dx1, T dy1, T dx2, T dy2) {
        T src[6] = { sx1, sy1, sx2, sy1, sx2, sy2 };
        T dst[6] = { dx1, dy1, dx2, dy1, dx2, dy2 };
        return SetParlToParl(src, dst);
    }
};

template <class T>
class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];

    Matrix3x4() {}
    Matrix3x4(const Matrix3x4<T>& m) {
        const uint32_t* s = reinterpret_cast<const uint32_t*>(m.M);
        uint32_t* d = reinterpret_cast<uint32_t*>(M);
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7];
        d[8] = s[8]; d[9] = s[9]; d[10] = s[10]; d[11] = s[11];
    }

    void MultiplyMatrix(const Matrix3x4<T>& m1, const Matrix2x4<T>& m2);

    void Prepend(const Matrix2x4<T>& m) {
        MultiplyMatrix(Matrix3x4<T>(*this), m);
    }
};

namespace MatrixPoolImpl {

struct DataHeader {
    uint64_t pad0;
    uint32_t RefCount;
    uint8_t padC[3];
    uint8_t Format;

    void AddRef() {
        ++RefCount;
    }

    void Release();
};

struct EntryHandle {
    DataHeader* pHeader;
};

extern uint8_t DAT_143872fd0[16][5];
extern EntryHandle DAT_143873020;

class HMatrixConstants {
public:
    enum {
        Has_3D = 0x10
    };
};

class HMatrix : public HMatrixConstants {
public:
    EntryHandle* pHandle;

    HMatrix(const HMatrix& src) : pHandle(src.pHandle) {
        if (pHandle != &DAT_143873020) {
            pHandle->pHeader->AddRef();
        }
    }

    ~HMatrix() {
        if (pHandle != &DAT_143873020) {
            pHandle->pHeader->Release();
        }
    }

    void operator=(const HMatrix& src);

    bool IsNull() const {
        return pHandle == &DAT_143873020;
    }

    bool Is3D() const {
        return (pHandle->pHeader->Format & Has_3D) != 0;
    }

    const Matrix2x4<float>& GetMatrix2D() const {
        DataHeader* h = pHandle->pHeader;
        int offset = static_cast<int>(DAT_143872fd0[h->Format & 0xF][4]) << 4;
        return *reinterpret_cast<const Matrix2x4<float>*>(reinterpret_cast<const uint8_t*>(h + 1) + offset);
    }

    const Matrix3x4<float>& GetMatrix3D() const {
        DataHeader* h = pHandle->pHeader;
        int offset = static_cast<int>(DAT_143872fd0[h->Format & 0xF][4]) << 4;
        return *reinterpret_cast<const Matrix3x4<float>*>(reinterpret_cast<const uint8_t*>(h + 1) + offset);
    }

    void SetMatrix2D(const Matrix2x4<float>& m);
    void SetMatrix3D(const Matrix3x4<float>& m);
};

class MatrixPool {
public:
    HMatrix CreateMatrix(const Matrix2x4<float>& m, unsigned int formatBits);
    HMatrix CreateMatrix(const Matrix3x4<float>& m, unsigned int formatBits);
};

} // namespace MatrixPoolImpl

class Renderer2DImpl {
public:
    uint8_t pad[0xd48];
    MatrixPoolImpl::MatrixPool MPool;
};

class TextMeshProvider {
public:
    uint8_t pad0[0xc0];
    Rect<float> ClearBox;
    Rect<float> Bounds;
    Renderer2DImpl* pRenderer;
    MatrixPoolImpl::HMatrix ClearBounds;

    MatrixPoolImpl::HMatrix UpdateMaskClearBounds(MatrixPoolImpl::HMatrix viewMat);
};

// src: PC_PDB_2019 0x14246d450
MatrixPoolImpl::HMatrix TextMeshProvider::UpdateMaskClearBounds(MatrixPoolImpl::HMatrix viewMat) {
    Matrix2x4<float> m2d;
    m2d.SetRectToRect(0.0f, 0.0f, 1.0f, 1.0f, ClearBox.x1, ClearBox.y1, ClearBox.x2, ClearBox.y2);

    if (viewMat.Is3D()) {
        Matrix3x4<float> m3d = viewMat.GetMatrix3D();
        m3d.Prepend(m2d);
        if (ClearBounds.IsNull()) {
            ClearBounds = pRenderer->MPool.CreateMatrix(m3d, MatrixPoolImpl::HMatrix::Has_3D);
        } else {
            ClearBounds.SetMatrix3D(m3d);
        }
    } else {
        m2d.Append(viewMat.GetMatrix2D());
        if (ClearBounds.IsNull()) {
            ClearBounds = pRenderer->MPool.CreateMatrix(m2d, 0);
        } else {
            ClearBounds.SetMatrix2D(m2d);
        }
    }

    return ClearBounds;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14246d450
