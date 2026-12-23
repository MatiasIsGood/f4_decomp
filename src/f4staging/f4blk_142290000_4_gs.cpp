// src/f4staging/f4blk_142290000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x142294380
namespace f4m_142294380 {
namespace Scaleform {
template <class T> class Ptr;

namespace Render {
template <class T> class Matrix2x4 {
public:
    Matrix2x4()
    {
        _mm_store_ps(M[0], _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f));
        _mm_store_ps(M[1], _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
    }

    __declspec(align(16)) T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;
template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Point;
template <class T> class Rect;
class FilterSet;
class TreeNode;
namespace ContextImpl { class Context; }
enum BlendMode : int;

class Cxform {
public:
    float M[2][4];
};
}

namespace GFx {
class Value {
public:
    class DisplayInfo {
    public:
        void SetVisible(bool visible)
        {
            Visible = visible;
            Flags |= V_visible;
        }

        void SetPosition(double x, double y, double rotation, double xScale,
                         double yScale, double alpha, double z, double xRotation,
                         double yRotation, double zScale)
        {
            Flags |= V_transform;
            Z = z;
            XRotation = xRotation;
            YRotation = yRotation;
            ZScale = zScale;
            X = x;
            Y = y;
            Rotation = rotation;
            XScale = xScale;
            YScale = yScale;
            Alpha = alpha;
        }

    private:
        enum { V_visible = 0x40, V_transform = 0x7ff & ~V_visible };
        double X, Y, Rotation, XScale, YScale, Alpha;
        double Z, XRotation, YRotation, ZScale;
        unsigned char cameraProperties[0x84];
        unsigned short Flags;
        bool Visible;
    };
};

class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const;
    virtual const Render::Matrix2F& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2F&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const Render::Rect<float>&);
    virtual void OnScale9GridChanged();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(Render::Point<float>);
    virtual Render::Point<float> GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Render::FilterSet*);
    virtual const Render::FilterSet* GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;

    const Render::Cxform& GetCxform() const;

    struct GeomDataType {
        GeomDataType()
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
            XRotation = YRotation = 0.0;
        }

        int X, Y;
        double XScale, YScale, Rotation;
        Render::Matrix2F OrigMatrix;
        double Z, ZScale, XRotation, YRotation;
    };
};

class TextField : public DisplayObjectBase {
public:
    GeomDataType& UpdateAndGetGeomData(GeomDataType*, bool);
    void GetPosition(Value::DisplayInfo* info);
};

// src: PC_PDB_2019 0x142294380
void TextField::GetPosition(Value::DisplayInfo* info)
{
    GeomDataType geom;
    UpdateAndGetGeomData(&geom, false);
    const double x = geom.X * 0.05;
    const double y = geom.Y * 0.05;
    const double rotation = geom.Rotation;
    const double xScale = geom.XScale;
    const double yScale = geom.YScale;
    const double alpha = GetCxform().M[0][3] * 100.0f;
    info->SetVisible(GetVisible());
    info->SetPosition(x, y, rotation, xScale, yScale, alpha, geom.Z,
                      geom.XRotation, geom.YRotation, geom.ZScale);
}
}
}
}   // namespace f4m_142294380

// @f4 0x142294a00
namespace f4m_142294a00 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::GetTopMostMouseEntity
// src: PC_PDB_2019 0x142294a00
// Note: InteractiveObject::ActsAsButton uses __forceinline, which is what the library's SF_INLINE on it (GFx_InteractiveObject.h:417) expands to on MSVC (Kernel/SF_Types.h:388).

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

template<class C>
class Ptr {
public:
    C* pObject;
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

class Range;

namespace Render {

template<class T>
class Point {
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
    Point(const Point<T>& pt) { SetPoint(pt); }
    void SetPoint(T x2, T y2) { x = x2; y = y2; }
    void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
    const Point<T>& operator=(const Point<T>& pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;

template<class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template<class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    void SetInverse(const Matrix2x4& m);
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
    Matrix2x4& operator*=(const Matrix2x4& m) { return Prepend(m); }
    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }
    Point<T> Transform(const Point<T>& p) const
    {
        Point<T> pt;
        Transform(&pt, p);
        return pt;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T>
class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];
    Matrix3x4() { SetIdentity(); }
    void Clear() { memset(M, 0, sizeof(M)); }
    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
    const Matrix3x4& operator=(const Matrix3x4& m) { Set(m); return *this; }
};
typedef Matrix3x4<float> Matrix3F;

template<class T>
class __declspec(align(16)) Matrix4x4 {
public:
    T M[4][4];
    Matrix4x4() { SetIdentity(); }
    void Clear() { memset(M, 0, sizeof(M)); }
    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }
    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
    const Matrix4x4& operator=(const Matrix4x4& m) { Set(m); return *this; }
};
typedef Matrix4x4<float> Matrix4F;

class ScreenToWorld {
public:
    ScreenToWorld() { }
    void SetView(const Matrix3F& mView) { MatView = mView; }
    void SetProjection(const Matrix4F& mProj) { MatProj = mProj; }
    void SetWorld(const Matrix3F& mWorld) { MatWorld = mWorld; }
    void GetWorldPoint(PointF* ppt);
private:
    float Sx, Sy;
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
    Matrix4F MatInvProj;
};

namespace Text {

class Document {
public:
    char pad[0x40];
    UInt8 Flags;
    bool MayHaveUrl() const { return (Flags & 1) != 0; }
};

class DocView {
public:
    char pad[0x10];
    Ptr<Document> pDocument;
    bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
    bool IsUrlAtPoint(float x, float y, Scaleform::Range* purlPosRange = 0);
};

}
}

namespace GFx {

class InteractiveObject;
class Sprite;
class DisplayObject;
class MovieImpl;

class TextFieldDef {
public:
    char pad[0x80];
    UInt16 Flags;
    bool WasStatic() const { return (Flags & 0x1000) != 0; }
};

class AvmInteractiveObjBase {
public:
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a04(); virtual void a05(); virtual void a06(); virtual void a07();
    virtual void a08(); virtual void a09(); virtual void a0a(); virtual void a0b();
    virtual bool ActsAsButton() const;
};

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class ASMovieRootBase {
public:
    char pad[0x10];
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

class MovieImpl {
public:
    char pad[0x130];
    Render::ScreenToWorld ScreenToWorld;
};

class DisplayObjectBase {
public:
    struct TopMostDescr {
        InteractiveObject* pResult;
        Render::PointF LocalPt;
        const InteractiveObject* pIgnoreMC;
        const DisplayObjectBase* pHitArea;
        unsigned ControllerIdx;
        bool TestAll;
    };
    enum TopMostResult {
        TopMost_Found = 1,
        TopMost_FoundNothing = 2,
        TopMost_Continue = 3
    };

    virtual ~DisplayObjectBase();
    virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04(); virtual void d05(); 
    virtual bool GetProjectionMatrix3D(Render::Matrix4F* m, bool bInherit = false) const;
    virtual void d07(); virtual void d08(); 
    virtual bool GetViewMatrix3D(Render::Matrix3F* m, bool bInherit = false) const;
    virtual void d0a(); virtual void d0b(); virtual void d0c(); virtual void d0d(); virtual void d0e(); virtual void d0f(); 
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); 
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d1a(); virtual void d1b(); 
    virtual void d1c(); virtual void d1d(); virtual void d1e(); virtual void d1f(); virtual void d20(); virtual void d21(); 
    virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); 
    virtual void d28(); virtual void d29(); virtual void d2a(); virtual void d2b(); virtual void d2c(); virtual void d2d(); 
    virtual void d2e(); virtual void d2f(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); 
    virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); 
    virtual void d3a(); 
    virtual bool GetVisible() const;
    virtual void d3c(); virtual void d3d(); virtual void d3e(); 
    virtual bool PointTestLocal(const Render::PointF& pt, unsigned char hitTestMask = 0) const;
    virtual TopMostResult GetTopMostMouseEntity(const Render::PointF& pt, TopMostDescr* pdescr);
    virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); 
    virtual void d47(); virtual void d48(); virtual void d49(); virtual void d4a(); virtual void d4b(); virtual void d4c(); 
    virtual void d4d(); 
    virtual bool IsUsedAsMask() const;

    char pad0[0x18];
    ASMovieRootBase* pASRoot;
    char pad1[0x10];
    DisplayObjectBase* pParent;
    char pad2[0x28];
    UInt16 ClipDepth;
    UInt16 Flags;
    char pad3;
    UInt8 AvmObjOffset;
    char pad4[0x4a];
    UInt32 IFlags;

    DisplayObjectBase* GetParent() const { return pParent; }
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    bool IsUnloaded() const { return (Flags & 0x10) != 0; }
    bool IsSprite() const { return (Flags & 0x400) != 0; }
    bool IsHitTestDisableFlagSet() const { return (IFlags & 0x800) != 0; }
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    Sprite* CharToSprite_Unsafe() { return (Sprite*)this; }
    bool Is3D() const;
    void TransformPointToLocal(Render::PointF* p, const Render::PointF& pt, bool b = true, const Render::Matrix2F* pm = 0) const;
    void GetWorldMatrix(Render::Matrix2F* pmat) const;
    Render::Matrix2F GetWorldMatrix() const { Render::Matrix2F m; GetWorldMatrix(&m); return m; }
    void GetWorldMatrix3D(Render::Matrix3F* pmat) const;
    Render::Matrix3F GetWorldMatrix3D() const { Render::Matrix3F m; GetWorldMatrix3D(&m); return m; }
    DisplayObject* FUN_1421e5df0() const;
    DisplayObject* GetMask() const { return FUN_1421e5df0(); }
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
};

class DisplayObject : public DisplayObjectBase {
};

class InteractiveObject : public DisplayObjectBase {
public:
    __forceinline bool ActsAsButton()
    {
        if (HasAvmObject())
            return GetAvmObjImpl()->ToAvmInteractiveObjBase()->ActsAsButton();
        return false;
    }
};

class Sprite : public InteractiveObject {
};

class TextField : public InteractiveObject {
public:
    char pad5[0xd8 - sizeof(InteractiveObject)];
    Ptr<TextFieldDef> pDef;
    Ptr<Render::Text::DocView> pDocument;
    char pad6[0xfc - 0xe8];
    UInt32 TFlags;

    bool IsSelectable() const;
    bool IsHtml() const { return (TFlags & 0x2) != 0; }
    DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Render::PointF& pt, TopMostDescr* pdescr);
};

DisplayObjectBase::TopMostResult TextField::GetTopMostMouseEntity(const Render::PointF& pt, TopMostDescr* pdescr)
{
    pdescr->pResult = NULL;
    if (pDef->WasStatic() || IsHitTestDisableFlagSet() || !GetVisible())
        return TopMost_FoundNothing;

    if (pdescr->pIgnoreMC == this)
        return TopMost_FoundNothing;

    Render::PointF localPt;
    TransformPointToLocal(&localPt, pt);

    DisplayObject* pmask = GetMask();
    if (pmask)
    {
        if (pmask->IsUsedAsMask() && !pmask->IsUnloaded())
        {
            Render::PointF pp;
            if (!pmask->Is3D())
            {
                Render::Matrix2F matrix;
                matrix.SetInverse(pmask->GetWorldMatrix());
                matrix *= GetWorldMatrix();
                pp = matrix.Transform(localPt);
            }
            else
            {
                Render::Matrix3F view;
                Render::Matrix4F proj;
                Render::Matrix3F world = pmask->GetWorldMatrix3D();
                Render::ScreenToWorld& stw = GetMovieImpl()->ScreenToWorld;

                if (pmask->GetProjectionMatrix3D(&proj))
                    stw.SetProjection(proj);

                if (pmask->GetViewMatrix3D(&view))
                    stw.SetView(view);

                stw.SetWorld(world);
                stw.GetWorldPoint(&pp);
            }

            if (!pmask->PointTestLocal(pp, 1))
            {
                pdescr->pResult = NULL;
                return TopMost_FoundNothing;
            }
        }
    }

    if ((ClipDepth == 0) && PointTestLocal(localPt, 1))
    {
        if (pdescr->TestAll || IsSelectable())
        {
            pdescr->pResult = (InteractiveObject*)this;
            return TopMost_Found;
        }
        else if (!IsSelectable() && IsHtml() &&
            pDocument->MayHaveUrl() && pDocument->IsUrlAtPoint(localPt.x, localPt.y))
        {
            pdescr->pResult = (InteractiveObject*)this;
            return TopMost_Found;
        }
        else
        {
            InteractiveObject* pparent = (InteractiveObject*)GetParent();
            while (pparent && pparent->IsSprite())
            {
                Sprite* psprite = (Sprite*)pparent->CharToSprite_Unsafe();
                if (pdescr->TestAll || psprite->ActsAsButton())
                {
                    if (!pdescr->pIgnoreMC || ((InteractiveObject*)psprite != pdescr->pIgnoreMC))
                    {
                        pdescr->pResult = (InteractiveObject*)psprite;
                        return TopMost_Found;
                    }
                }
                pparent = (InteractiveObject*)pparent->GetParent();
            }
        }
    }

    pdescr->LocalPt = localPt;
    pdescr->pResult = NULL;
    return TopMost_Continue;
}

}}
}   // namespace f4m_142294a00
