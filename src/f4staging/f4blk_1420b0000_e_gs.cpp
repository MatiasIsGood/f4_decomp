// src/f4staging/f4blk_1420b0000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420be430
namespace f4m_1420be430 {
namespace Scaleform {
namespace Render {

template <class T>
class Point
{
public:
    T x;
    T y;
};

template <class T>
class Rect
{
public:
    T x1;
    T y1;
    T x2;
    T y2;

    void SetRect(T left, T top, T width, T height)
    {
        x1 = left;
        y1 = top;
        x2 = left + width;
        y2 = top + height;
    }

    unsigned Width() const { return x2 - x1; }
    unsigned Height() const { return y2 - y1; }

    bool Contains(const Point<T>& pt) const
    {
        return pt.x <= x2 && pt.x >= x1 && pt.y <= y2 && pt.y >= y1;
    }
};

typedef Rect<float> RectF;
typedef Rect<int> ImageRect;

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void GetRect(ImageRect* prect) const;
};

}

namespace GFx {

class ImageResource
{
public:
    void* pVTable;
    int RefCount;
    void* pLib;
    Render::ImageBase* pImage;
};

class DisplayObjectBase
{
public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
};

namespace AS3 {

class AvmBitmap : public DisplayObjectBase
{
public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;

    uint8_t ucDisplayObjectData[0xC0];
    void* pDefImpl;
    ImageResource* pImage;
};

}
}
}

using namespace Scaleform;

inline float PixelsToTwips(float pixels) { return pixels * 20.0f; }

// src: PC_PDB_2019 0x1420be430
bool Scaleform::GFx::AS3::AvmBitmap::PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const
{
    if (pImage)
    {
        Render::ImageRect rect;
        pImage->pImage->GetRect(&rect);
        Render::RectF bounds;
        bounds.SetRect(0.0f, 0.0f, PixelsToTwips((float)rect.Width()), PixelsToTwips((float)rect.Height()));
        if (bounds.Contains(pt))
            return true;
    }
    return false;
}
}   // namespace f4m_1420be430
