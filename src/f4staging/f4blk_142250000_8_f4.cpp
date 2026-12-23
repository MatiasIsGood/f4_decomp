// src/f4staging/f4blk_142250000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422583e0
namespace f4m_1422583e0 {
// src: PC_PDB_2019 0x1422583e0
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp

namespace Scaleform {

namespace Render {

template<class T> class Point
{
public:
    T x, y;
    Point() {}
    Point(T x0, T y0) : x(x0), y(y0) {}
    void SetPoint(T x0, T y0) { x = x0; y = y0; }
};

template<class T> class Rect
{
public:
    T v[4];  // x1, y1, x2, y2
    Rect(T l, T t, T r, T b) { v[0] = l; v[1] = t; v[2] = r; v[3] = b; }
};

class DrawableImage
{
public:
    void CopyPixels(DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                    DrawableImage* alphaSource, const Point<long>* alphaPoint, bool mergeAlpha);
};

} // namespace Render

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();

    const char*   pData;      // 0x00
    void*         pManager;   // 0x08
    ASStringNode* pNextAlloc; // 0x10
    unsigned int  RefCount;   // 0x18

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID
    {
        eNullPointerError    = 2007,
        eInvalidBitmapData   = 2015
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int      ID;       // 0x00
        ASString Message;  // 0x08
    };

};

// Unbound in the symbol set: Scaleform::GFx::AS3::VM::ThrowError.
void FUN_1420d83e0(VM* vm, const VM::Error& e);

class Traits
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    VM*   pVM;             // 0x80
};

namespace Instances {

namespace fl {

class Object
{
public:
    void*   pVTable;     // 0x00
    void*   pRCC;        // 0x08
    void*   pNext;       // 0x10
    void*   pPrev;       // 0x18
    unsigned int RefCount; // 0x20
    Traits* pTraits;     // 0x28
    void*   pUnknown30;  // 0x30
    void*   pUnknown38;  // 0x38

    VM& GetVM() const { return *pTraits->pVM; }
};

} // namespace fl

namespace fl_geom {

class Rectangle : public fl::Object
{
public:
    double height;  // 0x40
    double width;   // 0x48
    double x;       // 0x50
    double y;       // 0x58
};

class Point : public fl::Object
{
public:
    double x;  // 0x40
    double y;  // 0x48
};

} // namespace fl_geom

namespace fl_display {

class BitmapData : public fl::Object
{
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);

    void copyPixels(const Value& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                    fl_geom::Point* destPoint, BitmapData* alphaBitmapData, fl_geom::Point* alphaPoint,
                    bool mergeAlpha);

    void* pImageResource;  // 0x40
    void* pImage;          // 0x48
    void* pDefImpl;        // 0x50
    unsigned int Width;    // 0x58
    unsigned int Height;   // 0x5C
    bool Transparent;      // 0x60
    unsigned int ClearColor; // 0x64
};

void BitmapData::copyPixels(const Value& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                            fl_geom::Point* destPoint, BitmapData* alphaBitmapData, fl_geom::Point* alphaPoint,
                            bool mergeAlpha)
{
    if (!sourceBitmapData)
    {
        VM& vm = GetVM();
        FUN_1420d83e0(&vm, VM::Error(VM::eNullPointerError, vm));
        return;
    }
    if (!sourceRect)
    {
        VM& vm = GetVM();
        FUN_1420d83e0(&vm, VM::Error(VM::eNullPointerError, vm));
        return;
    }
    if (!destPoint)
    {
        VM& vm = GetVM();
        FUN_1420d83e0(&vm, VM::Error(VM::eNullPointerError, vm));
        return;
    }

    Render::DrawableImage* dest = getDrawableImageFromBitmapData(this);
    Render::DrawableImage* alpha = getDrawableImageFromBitmapData(alphaBitmapData);
    Render::DrawableImage* source = getDrawableImageFromBitmapData(sourceBitmapData);
    if (!source || !dest)
    {
        VM& vm = GetVM();
        FUN_1420d83e0(&vm, VM::Error(VM::eInvalidBitmapData, vm));
        return;
    }

    Render::Point<long> alphaPt;
    if (alphaPoint)
        alphaPt.SetPoint((long)alphaPoint->x, (long)alphaPoint->y);

    dest->CopyPixels(source,
                     Render::Rect<long>((long)sourceRect->x, (long)sourceRect->y,
                                        (long)(sourceRect->x + sourceRect->width),
                                        (long)(sourceRect->y + sourceRect->height)),
                     Render::Point<long>((long)destPoint->x, (long)destPoint->y),
                     alpha, &alphaPt, mergeAlpha);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422583e0
