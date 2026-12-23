// src/f4staging/f4blk_142050000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14205ffb0
namespace f4m_14205ffb0 {
namespace Scaleform {
class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

private:
    volatile long RefCount;
};

template <class T>
class AtomicValueBase {
public:
    explicit AtomicValueBase(T value) : Value(value) {}

private:
    volatile T Value;
};

template <class T>
class AtomicPtr : public AtomicValueBase<T*> {
public:
    explicit AtomicPtr(T* value) : AtomicValueBase<T*>(value) {}
};

namespace Render {
class Texture;
class ImageUpdateSync;
template <class T> class Matrix2x4;

// src: INFERRED Texture::AddRef increments the texture's intrusive reference count.
void FUN_14210ebf0(Texture* texture);

class ImageBase : public RefCountImplCore {
public:
    virtual ~ImageBase();
};

class Image : public ImageBase {
public:
    Image(Texture* texture, ImageUpdateSync* updateSync);
    virtual ~Image();

private:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync* pUpdateSync;
    Matrix2x4<float>* pInverseMatrix;
};

// src: PC_PDB_2019 0x14205ffb0
Image::Image(Texture* texture, ImageUpdateSync* updateSync)
    : pTexture(texture), pUpdateSync(updateSync), pInverseMatrix(nullptr)
{
    if (texture)
        FUN_14210ebf0(texture);
}
}
}
}   // namespace f4m_14205ffb0
