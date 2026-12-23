// src/f4staging/f4blk_142310000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14231fef0
namespace f4m_14231fef0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MorphCharacter.cpp, MorphCharacterDef::DefPointTestLocal
// src: PC_PDB_2019 0x14231fef0

namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
    void FUN_14210ec90();
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->FUN_14210ec90(); }
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->FUN_14210ec90();
        pObject = &src;
        return *this;
    }
};

namespace Render {

template<class T> class Point { public: T x, y; };

template<class T> class RectData { public: T x1, y1, x2, y2; };
template<> class RectData<float> { public: __declspec(align(16)) float x1; float y1, x2, y2; };

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1; using RectData<T>::y1; using RectData<T>::x2; using RectData<T>::y2;
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    const Rect<T>& operator = (const Rect<T>& r) { SetRect(r); return *this; }
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    bool Contains(const Point<T>& pt) const { return ((pt.x <= x2) && (pt.x >= x1) && (pt.y <= y2) && (pt.y >= y1)); }
};
typedef Rect<float> RectF;
typedef Point<float> PointF;

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
    Matrix2x4()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};
typedef Matrix2x4<float> Matrix2F;

struct Scale9GridInfo : public RefCountVImpl
{
public:
    RectF AdjustBounds(const RectF& bounds) const;
};

struct StrokeGenerator;
struct ToleranceParams;

class MeshProviderBase0
{
public:
    virtual ~MeshProviderBase0();
    int RefCount;
};

class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual bool GetData();
    virtual void OnEvict();
    virtual RectF GetIdentityBounds() const;
    virtual RectF GetBounds(const Matrix2F& m) const;
    virtual RectF GetCorrectBounds(const Matrix2F& m, float morphRatio,
                                   StrokeGenerator* gen, const ToleranceParams* tol) const;
};

class ShapeMeshProvider : public MeshProviderBase0, public MeshProvider
{
public:
    bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                      StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c();
    virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual float GetRatio() const;
    char pad[0x6a - 8];
    unsigned short Flags;
    bool DoesScale9GridExist() const { return (Flags & 1) != 0; }
    Render::Scale9GridInfo* CreateScale9Grid() const;
};

class ShapeBaseCharacterDef
{
public:
    virtual ~ShapeBaseCharacterDef();
    char pad[0x20 - 8];
    Ptr<Render::ShapeMeshProvider> pShapeMeshProvider;
};

class MorphCharacterDef : public ShapeBaseCharacterDef
{
public:
    virtual bool DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const;
};

bool MorphCharacterDef::DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const
{
    Ptr<Render::Scale9GridInfo> s9g;

    if (pinst && pinst->DoesScale9GridExist())
    {
        s9g = *pinst->CreateScale9Grid();
    }

    if (!testShape)
    {
        Render::RectF bnd = pShapeMeshProvider->GetCorrectBounds(Render::Matrix2F(), 0, 0, 0);

        if (s9g.GetPtr())
            bnd = s9g->AdjustBounds(bnd);
        return bnd.Contains(pt);
    }
    else
    {
        return pShapeMeshProvider->HitTestShape(Render::Matrix2F(), pt.x, pt.y, pinst->GetRatio(), 0, 0, s9g.GetPtr());
    }
}

}}
}   // namespace f4m_14231fef0
