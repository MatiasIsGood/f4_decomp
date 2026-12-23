// src/f4staging/f4blk_142260000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422626a0
namespace f4m_1422626a0 {
// src: PC_PDB_2019 0x1422626a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scale9GridSet (the AS3 DisplayObject.scale9Grid
// setter): converts the rectangle from pixels to twips and hands it to the display object; null clears the grid.

namespace Scaleform
{
    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

namespace Render
{
    // src: Scaleform SDK (RectData<T> / Rect<T>, reduced; 16-byte aligned so a cleared rect is one SSE store)
    template <class T>
    struct __declspec(align(16)) RectData
    {
        T x1, y1, x2, y2;
    };

    template <class T>
    class Rect : public RectData<T>
    {
    public:
        Rect() {}

        void Clear() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
        void SetWidth(T w) { this->x2 = this->x1 + w; }
        void SetHeight(T h) { this->y2 = this->y1 + h; }
    };

    typedef Rect<float> RectF;
}

namespace GFx
{
    // src: Scaleform SDK (PixelsToTwips)
    template <class T>
    inline T PixelsToTwips(T pixels) { return T(pixels * 20); }

    // src: shared symbol map + vtable order (GFx::DisplayObjectBase, virtuals up to SetScale9Grid)
    class DisplayObjectBase
    {
    public:
        virtual ~DisplayObjectBase();
        virtual void CreateRenderNode();
        virtual void GetMatrix();
        virtual void SetMatrix();
        virtual void GetMatrix3D();
        virtual void SetMatrix3D();
        virtual void GetProjectionMatrix3D();
        virtual void SetProjectionMatrix3D();
        virtual void ClearProjectionMatrix3D();
        virtual void GetViewMatrix3D();
        virtual void SetViewMatrix3D();
        virtual void ClearViewMatrix3D();
        virtual void UpdateViewAndPerspective();
        virtual void UpdateTransform3D();
        virtual void Has3D();
        virtual void GetBlendMode();
        virtual void SetBlendMode();
        virtual void GetRatio();
        virtual void SetRatio();
        virtual void SetScale9Grid(const Render::RectF& gr);
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
    class Value;

namespace Instances
{
namespace fl_geom
{
    // src: PC_PDB_2019 (Instances::fl_geom::Rectangle, fields only)
    class Rectangle
    {
    public:
        char unk00[0x40];
        double height;   // 40
        double width;    // 48
        double x;        // 50
        double y;        // 58
    };
}

namespace fl_display
{
    // src: PC_PDB_2019 (Instances::fl_display::DisplayObject, fields this function uses)
    class DisplayObject
    {
    public:
        void scale9GridSet(const Value& result, fl_geom::Rectangle* value);

        char unk00[0x60];
        Ptr<GFx::DisplayObject> pDispObj;   // 60
    };

    void DisplayObject::scale9GridSet(const Value& result, fl_geom::Rectangle* value)
    {
        Render::RectF sg;
        if (value)
        {
            sg.x1 = PixelsToTwips(float(value->x));
            sg.y1 = PixelsToTwips(float(value->y));
            sg.SetWidth(PixelsToTwips(float(value->width)));
            sg.SetHeight(PixelsToTwips(float(value->height)));
            pDispObj->SetScale9Grid(sg);
        }
        else
        {
            sg.Clear();
            pDispObj->SetScale9Grid(sg);
        }
    }
}
}
}
}
}
}   // namespace f4m_1422626a0

// @f4 0x142262f20
namespace f4m_142262f20 {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    T* operator->() const { return pObject; }
};
namespace Render {
template<class T> struct Size {
    T Width, Height;
    Size(T width, T height) : Width(width), Height(height) {}
};
template<class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {
public:
    Rect(T x, T y, const Size<T>& size) {
        this->x1 = x;
        this->y1 = y;
        this->x2 = x + size.Width;
        this->y2 = y + size.Height;
    }
};
}
namespace GFx {
class DisplayObject {
public:
    void SetScrollRect(const Render::Rect<double>* rect);
};
namespace AS3 {
class Value;
template<class T> class SPtr { T* pObject; };
template<int Stat> class PtrReleaseProxy;
namespace Instances {
namespace fl { class Object { char storage[64]; }; }
namespace fl_events { class EventDispatcher : public fl::Object { char dispatcherData[24]; }; }
namespace fl_geom {
class Rectangle : public fl::Object {
public:
    double height, width, x, y;
};
}
namespace fl_display {
class LoaderInfo;
class DisplayObject : public fl_events::EventDispatcher {
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;
public:
    void scrollRectSet(const Value& result, fl_geom::Rectangle* value);
};

// src: PC_PDB_2019 0x142262f20
void DisplayObject::scrollRectSet(const Value&, fl_geom::Rectangle* value) {
    if (value) {
        const double twipsPerPixel = 20.0;
        Render::Rect<double> r(value->x * twipsPerPixel, value->y * twipsPerPixel,
            Render::Size<double>(value->width * twipsPerPixel, value->height * twipsPerPixel));
        pDispObj->SetScrollRect(&r);
    } else {
        pDispObj->SetScrollRect(0);
    }
}
}
}
}
}
}
}   // namespace f4m_142262f20
