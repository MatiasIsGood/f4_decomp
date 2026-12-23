// src/f4staging/f4blk_142100000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421019e0
namespace f4m_1421019e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::GetTopMostEntity
// src: PC_PDB_2019 0x1421019e0

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr {
public:
    C* pObject;
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

namespace Render {

template<class T>
class Point {
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
};
typedef Point<float> PointF;

template<class T>
class Rect {
public:
    T x1, y1, x2, y2;
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
};

template<class T>
class Matrix2x4 {
public:
    __declspec(align(16)) T M[2][4];
    Matrix2x4() { SetIdentity(); }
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
    void FUN_1420d9c50(Point<T>* result, const Point<T>& p) const;
    inline void TransformByInverse(Point<T>* result, const Point<T>& p) const { FUN_1420d9c50(result, p); }
    inline Point<T> TransformByInverse(const Point<T>& p) const
    {
        Point<T> pt;
        TransformByInverse(&pt, p);
        return pt;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T>
class Matrix3x4 {
public:
    __declspec(align(16)) T M[3][4];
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
class Matrix4x4 {
public:
    __declspec(align(16)) T M[4][4];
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
    void SetNormalizedScreenCoords(float nsx, float nsy) { Sx = nsx; Sy = -nsy; }
    void SetView(const Matrix3F& mView) { MatView = mView; }
    void SetProjection(const Matrix4F& mProj) { MatProj = mProj; }
private:
    float Sx, Sy;
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
    Matrix4F MatInvProj;
};

}

namespace GFx {

class InteractiveObject;

class DisplayObjectBase {
public:
    struct TopMostDescr {
        InteractiveObject* pResult;
        Render::PointF LocalPt;
        const InteractiveObject* pIgnoreMC;
        const DisplayObjectBase* pHitArea;
        unsigned ControllerIdx;
        bool TestAll;
        TopMostDescr() : pIgnoreMC(0), pHitArea(0), ControllerIdx(0), TestAll(false) { }
    };
    enum TopMostResult {
        TopMost_Found = 1,
        TopMost_FoundNothing = 2,
        TopMost_Continue = 3
    };

    virtual ~DisplayObjectBase();
    virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04();
    virtual void d05(); virtual void d06(); virtual void d07(); virtual void d08();
    virtual void d09(); virtual void d0a(); virtual void d0b(); virtual void d0c();
    virtual void d0d(); virtual void d0e(); virtual void d0f(); virtual void d10();
    virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18();
    virtual void d19(); virtual void d1a(); virtual void d1b(); virtual void d1c();
    virtual void d1d(); virtual void d1e(); virtual void d1f(); virtual void d20();
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28();
    virtual void d29(); virtual void d2a(); virtual void d2b(); virtual void d2c();
    virtual void d2d(); virtual void d2e(); virtual void d2f(); virtual void d30();
    virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34();
    virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38();
    virtual void d39(); virtual void d3a(); virtual void d3b(); virtual void d3c();
    virtual void d3d(); virtual void d3e(); virtual void d3f();
    virtual TopMostResult GetTopMostMouseEntity(const Render::PointF& pt, TopMostDescr* pdescr);

    char pad[0x30];
    DisplayObjectBase* pParent;

    DisplayObjectBase* GetParent() const { return pParent; }
    void FUN_1421e6a90(Render::Matrix2F* pmat) const;
    void GetWorldMatrix(Render::Matrix2F* pmat) const { FUN_1421e6a90(pmat); }
    Render::Matrix2F GetWorldMatrix() const { Render::Matrix2F m; GetWorldMatrix(&m); return m; }
};

class InteractiveObject : public DisplayObjectBase { };

class MovieImpl {
public:
    struct LevelInfo {
        int Level;
        Ptr<InteractiveObject> pSprite;
    };
    template<class T>
    struct Arr {
        T* Data;
        UPInt Size;
        UPInt Capacity;
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt i) { return Data[i]; }
    };

    virtual ~MovieImpl();
    virtual void m01(); virtual void m02(); virtual void m03(); virtual void m04();
    virtual void m05(); virtual void m06(); virtual void m07(); virtual void m08();
    virtual void m09(); virtual void m0a(); virtual void m0b(); virtual void m0c();
    virtual void m0d(); virtual void m0e(); virtual void m0f(); virtual void m10();
    virtual void m11(); virtual void m12(); virtual void m13(); virtual void m14();
    virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18();
    virtual void m19(); virtual void m1a(); virtual void m1b(); virtual void m1c();
    virtual void m1d(); virtual void m1e(); virtual void m1f(); virtual void m20();
    virtual void m21(); virtual void m22(); virtual void m23(); virtual void m24();
    virtual void m25(); virtual void m26(); virtual void m27(); virtual void m28();
    virtual void m29(); virtual void m2a(); virtual void m2b(); virtual void m2c();
    virtual void m2d(); virtual void m2e(); virtual void m2f(); virtual void m30();
    virtual void m31(); virtual void m32(); virtual void m33(); virtual void m34();
    virtual void m35(); virtual void m36(); virtual void m37(); virtual void m38();
    virtual void m39(); virtual void m3a(); virtual void m3b();
    virtual void GetViewMatrix3D(Render::Matrix3F* pmat);
    virtual void m3d();
    virtual void GetProjectionMatrix3D(Render::Matrix4F* pmat);

    char pad0[0x50];
    Arr<LevelInfo> MovieLevels;
    char pad1[0x70];
    float ViewOffsetX, ViewOffsetY;
    char pad2[8];
    Render::Rect<float> VisibleFrameRect;
    char pad3[0x30];
    Render::ScreenToWorld ScreenToWorld;
    char pad4[0x2900 - 0x130 - sizeof(Render::ScreenToWorld)];
    Arr<Ptr<DisplayObjectBase> > TopmostLevelCharacters;

    void SetNormalizedScreenCoords(const Render::PointF& mousePos)
    {
        float nsx = 2.f * ((mousePos.x - ViewOffsetX * 20.0f) / VisibleFrameRect.Width()) - 1.0f;
        float nsy = 2.f * ((mousePos.y - ViewOffsetY * 20.0f) / VisibleFrameRect.Height()) - 1.0f;
        ScreenToWorld.SetNormalizedScreenCoords(nsx, nsy);
    }

    InteractiveObject* GetTopMostEntity(const Render::PointF& mousePos, unsigned controllerIdx,
                                        bool testAll, const InteractiveObject* ignoreMC);
};

InteractiveObject* MovieImpl::GetTopMostEntity(const Render::PointF& mousePos, unsigned controllerIdx,
                                               bool testAll, const InteractiveObject* ignoreMC)
{
    SetNormalizedScreenCoords(mousePos);
    Render::Matrix4F proj;
    GetProjectionMatrix3D(&proj);
    ScreenToWorld.SetProjection(proj);
    Render::Matrix3F view;
    GetViewMatrix3D(&view);
    ScreenToWorld.SetView(view);

    InteractiveObject* ptopMouseCharacter = 0;
    for (int i = (int)TopmostLevelCharacters.GetSize() - 1; i >= 0; --i)
    {
        DisplayObjectBase* pch = TopmostLevelCharacters[i];
        if (!pch->GetParent())
            continue;

        Render::Matrix2F matrix(pch->GetParent()->GetWorldMatrix());
        Render::PointF pp = matrix.TransformByInverse(mousePos);

        DisplayObjectBase::TopMostDescr descr;
        descr.pIgnoreMC = ignoreMC;
        descr.TestAll = testAll;
        descr.ControllerIdx = controllerIdx;
        if (pch->GetTopMostMouseEntity(pp, &descr) == DisplayObjectBase::TopMost_Found)
        {
            ptopMouseCharacter = descr.pResult;
            break;
        }
    }
    if (!ptopMouseCharacter)
    {
        for (int movieIndex = (int)MovieLevels.GetSize(); movieIndex > 0; movieIndex--)
        {
            InteractiveObject* pmovie = MovieLevels[movieIndex - 1].pSprite;
            DisplayObjectBase::TopMostDescr descr;
            descr.pIgnoreMC = ignoreMC;
            descr.TestAll = testAll;
            descr.ControllerIdx = controllerIdx;
            if (pmovie->GetTopMostMouseEntity(mousePos, &descr) == DisplayObjectBase::TopMost_Found)
            {
                ptopMouseCharacter = descr.pResult;
                break;
            }
        }
    }
    return ptopMouseCharacter;
}

}}
}   // namespace f4m_1421019e0
