// src/f4staging/f4blk_1421e0000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1421e73c0
namespace f4m_1421e73c0 {
// src: PC_PDB_2019 0x1421e73c0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
// src: PDB 1.10.155 (class, the non-threadsafe reference count core: the count at 0x8)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

    int RefCount;
};

// src: PDB 1.10.155 (class, the non-threadsafe reference count base: AddRef inline, Release out of line)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
    void Release() const;
};

// src: PDB 1.10.155 (class, the reference count core: the volatile count at 0x8)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

// src: PDB 1.10.155 (class, the reference count base)
class RefCountImpl : public RefCountImplCore
{
public:
    virtual ~RefCountImpl();
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, the reference count base with a weak proxy pointer at 0x10)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
template <class ParentT, int Tag>
class RefCountBaseStatImpl : public ParentT
{
public:
    virtual ~RefCountBaseStatImpl();
};

// src: PDB 1.10.155 (class template, the weak-supporting reference counted base)
template <class OwnerT, int Tag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
{
public:
    virtual ~RefCountBaseWeakSupport();
};

// src: PDB 1.10.155 (class template, the reference counted base)
template <class OwnerT, int Tag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
{
public:
    virtual ~RefCountBase();
};

// src: PDB 1.10.155 (class template, the smart pointer)
template <class ObjT>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(ObjT* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    ObjT* GetPtr() const { return pObject; }
    operator ObjT*() const { return pObject; }
    ObjT* operator->() const { return pObject; }

    ObjT* pObject;
};

// src: PDB 1.10.155 (class, the base of classes that only overload operator new)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (struct template, the list node base: the two link unions, not used here)
template <class T>
struct ListNode
{
    unsigned char unknown000[0x10];
};

namespace Render
{
// src: PDB 1.10.155 (class template, the 2D point)
template <class T>
class Point
{
public:
    Point() {}
    Point(T x2, T y2) { SetPoint(x2, y2); }
    Point(const Point& pt) { SetPoint(pt); }

    void SetPoint(T x2, T y2)
    {
        x = x2;
        y = y2;
    }

    void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

    const Point& operator=(const Point& pt)
    {
        SetPoint(pt);
        return *this;
    }

    T x;
    T y;
};

// src: PDB 1.10.155 (class template, the rectangle data: its four edges)
template <class T>
class RectData
{
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

// src: PDB 1.10.155 (class template, the rectangle over its data: the null test)
template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    Rect() {}

    bool IsNull() const { return (x2 == x1) && (y2 == y1); }
};

// src: PDB 1.10.155 (class template, the 3D point)
template <class T>
class Point3
{
public:
    // The library declares the point's constructors and helpers force-inline.
    __forceinline Point3() {}
    __forceinline Point3(T x2, T y2, T z2) { SetPoint(x2, y2, z2); }
    __forceinline Point3(const Point3& pt) { SetPoint(pt); }

    __forceinline void SetPoint(T x2, T y2, T z2)
    {
        x = x2;
        y = y2;
        z = z2;
    }

    __forceinline void SetPoint(const Point3& pt) { SetPoint(pt.x, pt.y, pt.z); }

    __forceinline Point3& Div(T x2, T y2, T z2)
    {
        x /= x2;
        y /= y2;
        z /= z2;
        return *this;
    }

    __forceinline Point3& Div(T val) { return Div(val, val, val); }

    __forceinline const Point3& operator/=(T val) { return Div(val); }

    T x;
    T y;
    T z;
};

// src: PDB 1.10.155 (class, the hardware viewport)
class Viewport
{
public:
    Viewport()
    {
        BufferWidth = 0;
        BufferHeight = 0;
        Left = Top = 0;
        Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Flags = 0;
    }

    // From the -1..1 range to pixels across the viewport (y grows downwards).
    static float scaleX(int, int width, float x) { return width * (x + 1) / 2.f; }
    static float scaleY(int, int height, float y) { return height * (-y + 1) / 2.f; }

    int BufferWidth;
    int BufferHeight;
    int Left;
    int Top;
    int Width;
    int Height;
    int ScissorLeft;
    int ScissorTop;
    int ScissorWidth;
    int ScissorHeight;
    unsigned int Flags;
};

// Twenty twips to the pixel.
template <class T>
T PixelsToTwips(T x)
{
    return T(x * T(20.));
}

// src: PDB 1.10.155 (class template, the matrix data base: 16-byte aligned for float)
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <>
class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

// src: PDB 1.10.155 (class template, the 2x4 matrix: copy, Prepend, Transform)
template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;

    Matrix2x4() { SetIdentity(); }

    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    const Matrix2x4& operator=(const Matrix2x4& m)
    {
        SetMatrix(m);
        return *this;
    }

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

    // Concatenates m before this matrix: when transforming points m acts first.
    Matrix2x4& Prepend(const Matrix2x4& m);

    const Matrix2x4& operator*=(const Matrix2x4& m) { return Prepend(m); }

    friend const Point<T> operator*(const Matrix2x4& m, const Point<T>& pt) { return m.Transform(pt); }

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

template <class T>
Matrix2x4<T>& Matrix2x4<T>::Prepend(const Matrix2x4& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}

// src: PDB 1.10.155 (class template, the 3x4 matrix data base: 16-byte aligned for float)
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <>
class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

// src: PDB 1.10.155 (class template, the 3x4 matrix: identity, copy, Prepend)
template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    Matrix3x4() { SetIdentity(); }
    Matrix3x4(const Matrix3x4& mat) { *this = mat; }

    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }

    const Matrix3x4& operator=(const Matrix3x4& m)
    {
        Set(m);
        return *this;
    }

    void MultiplyMatrix(const Matrix3x4& m1, const Matrix3x4& m2);

    // m acts first, then this matrix.
    void Prepend(const Matrix3x4& matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixThis, matrixA);
    }

    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }

    void Clear() { memset(M, 0, sizeof(M)); }
};

// src: PDB 1.10.155 (class template, the 4x4 matrix data base: 16-byte aligned for float)
template <class T>
class Matrix4x4Data
{
public:
    T M[4][4];
};

template <>
class Matrix4x4Data<float>
{
public:
    __declspec(align(16)) float M[4][4];
};

// src: PDB 1.10.155 (class template, the 4x4 matrix: identity, product with a 3x4 matrix, homogeneous transform)
template <class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    enum NoInitType { NoInit };

    Matrix4x4() { SetIdentity(); }
    Matrix4x4(NoInitType) {}

    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }

    void Clear() { memset(M, 0, sizeof(M)); }

    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);

    // The point through the matrix, divided by the W component.
    Point3<T> TransformHomogeneous(const Point3<T>& p) const
    {
        Point3<T> result(
            M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3],
            M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3],
            M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]);
        float w = M[3][0] * p.x + M[3][1] * p.y + M[3][2] * p.z + M[3][3];
        result /= w;
        return result;
    }
};

template <class T>
inline const Matrix4x4<T> operator*(const Matrix4x4<T>& m1, const Matrix3x4<T>& m2)
{
    Matrix4x4<T> outMat(Matrix4x4<T>::NoInit);
    outMat.MultiplyMatrix(m1, m2);
    return outMat;
}

// src: PDB 1.10.155 (class, the context entry data base: the type and the flags at 0x8 and 0xa)
class EntryData
{
public:
    virtual ~EntryData();

    unsigned short Type;
    unsigned short Flags;
};

// src: PDB 1.10.155 (class, the render context: its entry paging types)
class ContextImpl
{
public:
    class Entry;
    struct EntryPage;
    struct SnapshotPage;
    class Snapshot;

    // src: PDB 1.10.155 (struct, the common part of an entry page)
    struct EntryPageBase : public Scaleform::ListNode<EntryPageBase>
    {
        unsigned int UseCount;
        Snapshot* pSnapshot;
        SnapshotPage* pSnapshotPage;
        SnapshotPage* pDisplaySnapshotPage;
        SnapshotPage* pTempPage;
    };

    // src: PDB 1.10.155 (class, the render tree entry: 0x38 bytes)
    class Entry
    {
    public:
        inline const EntryData* GetReadOnlyDataBase() const;

        unsigned char unknown000[0x38];
    };

    // src: PDB 1.10.155 (struct, a page of 72 entries)
    struct EntryPage : public EntryPageBase
    {
        Entry Entries[72];
    };

    // src: PDB 1.10.155 (struct, the page of data pointers that belongs to an entry page)
    struct SnapshotPage : public Scaleform::ListNode<SnapshotPage>
    {
        EntryPage* pEntryPage;
        SnapshotPage* pOlderSnapshotPage;
        SnapshotPage* pNewerSnapshotPage;
        EntryData* pData[72];
    };

    // src: PDB 1.10.155 (class, an entry located by its page and index)
    class EntryRef
    {
    public:
        EntryRef(const Entry* pentry)
        {
            pPage = (EntryPage*)(((unsigned __int64)pentry) & ~(unsigned __int64)(0x1000 - 1));
            Index = unsigned(pentry - &pPage->Entries[0]);
        }

        EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }

        EntryPage* pPage;
        unsigned int Index;
    };
};

const EntryData* ContextImpl::Entry::GetReadOnlyDataBase() const
{
    return ContextImpl::EntryRef(this).GetData();
}

// src: PDB 1.10.155 (class, the render tree node: only the 3D flag test is used)
class TreeNode : public ContextImpl::Entry
{
public:
    enum { NF_3D = 0x200 };

    // src: PDB 1.10.155 (class, the node data: the flags come from the entry data base)
    class NodeData : public EntryData
    {
    public:
        bool Is3D() const { return (Flags & NF_3D) != 0; }

        Matrix3x4<float> M34;
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetReadOnlyDataBase(); }
    bool Is3D() const { return GetReadOnlyData()->Is3D(); }
};
}

namespace GFx
{
class ASMovieRootBase;
class MovieImpl;
class InteractiveObject;

// src: PDB 1.10.155 (class, the viewport of a movie: the hardware viewport with a scale and an aspect ratio)
class Viewport : public Render::Viewport
{
public:
    Viewport() { Scale = AspectRatio = 1.0f; }

    float Scale;
    float AspectRatio;
};

// src: PDB 1.10.155 (class, the resource identifier)
class ResourceId
{
public:
    unsigned long Id;
};

// src: PDB 1.10.155 (class, the script root base: the movie at 0x10)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    // The library declares this accessor force-inline.
    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    MovieImpl* pMovieImpl;
};

// src: PDB 1.10.155 (class template, the log base: the log interface pointer slot)
template <class OwnerT>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (class, the display object base: the parent at 0x38, the render node at 0x48; virtual slots by offset)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;

    virtual ~DisplayObjectBase();
    virtual void unknown008();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void unknown018();
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void unknown028();
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>* m, bool bInherit) const;
    virtual void unknown038();
    virtual void unknown040();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>* m, bool bInherit) const;

    bool Is3D(bool bInherit) const;
    bool Is3D() const { return (pRenNode && pRenNode->Is3D()); }

    void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;

    Render::Matrix2x4<float> GetWorldMatrix() const
    {
        Render::Matrix2x4<float> m;
        GetWorldMatrix(&m);
        return m;
    }

    void GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const;

    Render::Point<float> Local3DToGlobal(const Render::Point3<float>& ptIn) const;

    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX;
    float LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
    GeomDataType* pGeomData;
    PerspectiveDataType* pPerspectiveData;
};

// src: PDB 1.10.155 (class, the display object)
class DisplayObject : public DisplayObjectBase
{
};

// src: PDB 1.10.155 (class, the interactive object)
class InteractiveObject : public DisplayObject
{
};

// src: PC_PDB_2019 0x1421e71c0 (function name, parameter name)
// @f4-second-body 0x1421e71c0
bool DisplayObjectBase::Is3D(bool bInherit) const
{
    bool selfIs3D = Is3D();
    if (bInherit)
    {
        if (selfIs3D)
            return true;

        if (pParent)
            return pParent->Is3D(bInherit);
    }

    return selfIs3D;
}

// src: PC_PDB_2019 0x1421e6a90 (function name, parameter name)
// @f4-second-body 0x1421e6a90
void DisplayObjectBase::GetWorldMatrix(Render::Matrix2x4<float>* pmat) const
{
    if (pParent)
    {
        pParent->GetWorldMatrix(pmat);
        pmat->Prepend(GetMatrix());
    }
    else
    {
        *pmat = GetMatrix();
    }
}

// src: PC_PDB_2019 0x1421e69f0 (function name, parameter name)
// @f4-second-body 0x1421e69f0
void DisplayObjectBase::GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const
{
    if (pParent)
    {
        pParent->GetWorldMatrix3D(pmat);
        pmat->Prepend(GetMatrix3D());
    }
    else
    {
        *pmat = GetMatrix3D();
    }
}

// src: PDB 1.10.155 (class, the file type constants: an empty base)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, the state bag interface: its own virtual table over the file type constants)
class StateBag : public FileTypeConstants
{
public:
    virtual ~StateBag();
};

// src: PDB 1.10.155 (class, the movie interface: the viewport slot at 0x68)
class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void GetViewport(Viewport* pviewport) const = 0;

    Ptr<ASMovieRootBase> pASMovieRoot;
};

// src: PDB 1.10.155 (class, the movie implementation: the view scale and offset at 0xd8)
class MovieImpl : public Movie
{
public:
    virtual void GetViewport(Viewport* pviewport) const;

    unsigned char unknown020[0xd8 - 0x20];
    float ViewScaleX;
    float ViewScaleY;
    float ViewOffsetX;
    float ViewOffsetY;
};

// src: PC_PDB_2019 0x1421e73c0 (function name, parameter name, local names vp, mvp, view, proj and world)
Render::Point<float> DisplayObjectBase::Local3DToGlobal(const Render::Point3<float>& ptIn) const
{
    if (Is3D(true))
    {
        Render::Matrix3x4<float> view;
        GetViewMatrix3D(&view, true);

        Render::Matrix4x4<float> proj;
        GetProjectionMatrix3D(&proj, true);

        Render::Matrix3x4<float> world;
        GetWorldMatrix3D(&world);

        Render::Matrix4x4<float> mvp = proj * view * world;

        Render::Point3<float> point = mvp.TransformHomogeneous(ptIn);

        Viewport vp;
        pASRoot->GetMovieImpl()->GetViewport(&vp);

        // From the normalised range to window pixels.
        point.x = vp.scaleX(vp.Left, vp.Width, point.x);
        point.y = vp.scaleY(vp.Top, vp.Height, point.y);

        // From window pixels to stage twips.
        const MovieImpl* movie = pASRoot ? pASRoot->GetMovieImpl() : 0;
        if (movie)
        {
            point.x = Render::PixelsToTwips(movie->ViewOffsetX + (point.x * movie->ViewScaleX));
            point.y = Render::PixelsToTwips(movie->ViewOffsetY + (point.y * movie->ViewScaleY));
        }
        return Render::Point<float>(point.x, point.y);
    }
    else
    {
        return GetWorldMatrix().Transform(Render::Point<float>(ptIn.x, ptIn.y));
    }
}
}
}
}   // namespace f4m_1421e73c0

// @f4 0x1421e7b50
namespace f4m_1421e7b50 {
extern uint64_t DAT_1438cc190;
extern void FUN_1422d0a90(uint64_t, uint64_t, uint64_t);

void FUN_1421e7b50(uint32_t *argument1,uint64_t argument2)
{
  uint8_t buffer68 [32];
  uint32_t frame48[12];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer68;
  frame48[0] = *argument1;
  frame48[1] = argument1[1];
  frame48[2] = argument1[2];
  frame48[3] = argument1[3];
  frame48[4] = argument1[4];
  frame48[5] = argument1[5];
  frame48[6] = argument1[6];
  frame48[7] = argument1[7];
  frame48[8] = argument1[8];
  frame48[9] = argument1[9];
  frame48[10] = argument1[10];
  frame48[11] = argument1[0xb];
  FUN_1422d0a90((uint64_t)(argument1), (uint64_t)(frame48), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1421e7b50
