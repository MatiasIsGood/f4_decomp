// src/f4staging/f4blk_142250000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142257230
namespace f4m_142257230 {
// src: PC_PDB_2019 0x142257230
namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    Matrix2x4() { M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0; M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0; }
    Matrix2x4& operator=(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
        return *this;
    }
    __declspec(align(16)) T M[2][4];
};
}

namespace GFx {
class ImageResource;
enum FillType { Fill_TiledSmoothImage = 0x40, Fill_ClippedSmoothImage = 0x41, Fill_TiledImage = 0x42, Fill_ClippedImage = 0x43 };
class DrawingContext
{
public:
    bool AcquirePath(bool newShapeFlag);
    void BeginBitmapFill(FillType fillType, ImageResource* pimageRes, const Render::Matrix2x4<float>& mtx);
};

namespace AS3 {
class Value { public: char data[0x20]; };
namespace Instances {
namespace fl_geom { class Matrix { public: Render::Matrix2x4<float> GetMatrixF() const; }; }
namespace fl_display {
class BitmapData { public: ImageResource* GetImageResource(); };

class Graphics
{
public:
    void beginBitmapFill(const Value& result, BitmapData* bitmap, fl_geom::Matrix* matrix, bool repeat, bool smooth);
    char pad00[0x40];
    DrawingContext* pDrawing;   // +0x40
};

void Graphics::beginBitmapFill(const Value& result, BitmapData* bitmap, fl_geom::Matrix* matrix, bool repeat, bool smooth)
{
    if (bitmap)
    {
        ImageResource* pimgRes = bitmap->GetImageResource();
        if (pimgRes)
        {
            Render::Matrix2x4<float> mtxF;
            if (matrix)
                mtxF = matrix->GetMatrixF();
            FillType fillType;
            if (smooth)
                fillType = repeat ? Fill_TiledSmoothImage : Fill_ClippedSmoothImage;
            else
                fillType = repeat ? Fill_TiledImage : Fill_ClippedImage;
            pDrawing->AcquirePath(true);
            pDrawing->BeginBitmapFill(fillType, pimgRes, mtxF);
        }
    }
}

} } } } }
}   // namespace f4m_142257230

// @f4 0x142257a80
namespace f4m_142257a80 {
namespace Scaleform {
namespace Render {
template <class T>
class Rect {
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

private:
    T x1, y1, x2, y2;
};

class Cxform {
    float M[2][4];
};

class DrawableImage {
public:
    void ColorTransform(const Rect<long>& rect, const Cxform& transform);
};
}

namespace GFx {
class ASStringNode {
public:
    void ReleaseNode();

    unsigned char StringState[0x18];
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {
class Value;

class VM {
public:
    enum ErrorID { InvalidBitmapData = 2015, MissingColorTransformArgument = 2077 };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID Id;
        ASString Message;
    };
};

class Traits {
public:
    unsigned char TraitsState[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl_geom {
class ColorTransform;

class Rectangle {
public:
    unsigned char ObjectState[0x40];
    double height;
    double width;
    double x;
    double y;
};
}

namespace fl_display {
class BitmapData {
public:
    void colorTransform(const Value& result, fl_geom::Rectangle* rect, fl_geom::ColorTransform* transform);
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmap);

private:
    unsigned char ObjectState[0x28];
    Traits* pTraits;
};
}
}

namespace ClassTraits {
namespace fl_geom {
class ColorTransform {
public:
    static Render::Cxform GetCxformFromColorTransform(Instances::fl_geom::ColorTransform* transform);
};
}
}
}
}
}

extern "C" void FUN_1420d83e0(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& error);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {
// src: PC_PDB_2019 0x142257a80
void BitmapData::colorTransform(const Value&, fl_geom::Rectangle* rect, fl_geom::ColorTransform* transform) {
    if (!rect) {
        VM& vm = *pTraits->pVM;
        FUN_1420d83e0(&vm, VM::Error(VM::MissingColorTransformArgument, vm));
        return;
    }
    if (!transform) {
        VM& vm = *pTraits->pVM;
        FUN_1420d83e0(&vm, VM::Error(VM::MissingColorTransformArgument, vm));
        return;
    }

    Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
    if (!image) {
        VM& vm = *pTraits->pVM;
        FUN_1420d83e0(&vm, VM::Error(VM::InvalidBitmapData, vm));
    } else {
        const Render::Cxform cxform = ClassTraits::fl_geom::ColorTransform::GetCxformFromColorTransform(transform);
        const Render::Rect<long> area(static_cast<long>(rect->x), static_cast<long>(rect->y),
                                      static_cast<long>(rect->x + rect->width),
                                      static_cast<long>(rect->y + rect->height));
        image->ColorTransform(area, cxform);
    }
}
}
}
}
}
}
}   // namespace f4m_142257a80
