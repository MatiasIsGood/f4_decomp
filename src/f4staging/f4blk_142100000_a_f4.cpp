// src/f4staging/f4blk_142100000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14210a880
namespace f4m_14210a880 {
namespace Scaleform {
struct MemoryHeap {
    struct Operations { void* earlier[12]; void (*Free)(MemoryHeap*, void*); } *ops;
};
extern MemoryHeap* DAT_146577eb0;
class String {
    struct DataDesc { size_t Size; long RefCount; };
    size_t HeapTypeBits;
public:
    String();
    String(const char*);
    String(const wchar_t*);
    void operator=(const String&);
    void operator=(const char*);
    ~String() {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTypeBits & ~size_t(3));
        if (!_InterlockedDecrement(&data->RefCount)) DAT_146577eb0->ops->Free(DAT_146577eb0, data);
    }
};
size_t SFsprintf(char*,size_t,const char*,...);
namespace GFx {
namespace NumberUtil { const char* ToString(double, char* const, size_t, int); }
class Value {
    class ObjectInterface { public: void ToString(String*, const Value&) const; };
    ObjectInterface* pObjectInterface;
    enum ValueType { VT_Undefined, VT_Null, VT_Boolean, VT_Int, VT_UInt, VT_Number, VT_String, VT_WString, VT_Object, VT_Array, VT_DisplayObject, VT_Closure };
    ValueType Type;
    ValueType GetType() const { return ValueType(Type & 0x8f); }
    bool IsManaged() const { return (Type & 64) != 0; }
    union { bool BValue; int IValue; unsigned UIValue; double NValue;
            const char* StringValue; const char** ManagedString; const wchar_t* WString; } Data;
public:
    String ToString() const;
};
// src: PC_PDB_2019 0x14210a880
String Value::ToString() const {
    String result;
    switch (GetType()) {
    case 0: result = String("undefined"); break;
    case 1: result = String("null"); break;
    case 2: result = String(Data.BValue ? "true" : "false"); break;
    case 5: { char buf[64]; result = String(NumberUtil::ToString(Data.NValue,buf,sizeof(buf),10)); break; }
    case 3: { char buf[32]; SFsprintf(buf,sizeof(buf),"%d",Data.IValue); result = String(buf); break; }
    case 4: { char buf[32]; SFsprintf(buf,sizeof(buf),"%u",Data.UIValue); result = String(buf); break; }
    case 6: result = String(IsManaged() ? *Data.ManagedString : Data.StringValue); break;
    case 7: result = String(Data.WString); break;
    case 8: case 9: case 10: case 11: pObjectInterface->ToString(&result,*this); break;
    default: result = "<bad type>"; break;
    }
    return result;
}
} }
}   // namespace f4m_14210a880

// @f4 0x14210ae90
namespace f4m_14210ae90 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::TranslateLocalToScreen
// src: PC_PDB_2019 0x14210ae90

namespace Scaleform { namespace Render {

template<class T> class Matrix2x4;
template<class T> struct Point { T x, y; Point() {} Point(const Point& p) { x = p.x; y = p.y; } Point& operator=(const Point& p) { x = p.x; y = p.y; return *this; } void Transform(const Matrix2x4<T>& m, const Point<T>& v) { x = m.M[0][0]*v.x + m.M[0][1]*v.y + m.M[0][3]; y = m.M[1][0]*v.x + m.M[1][1]*v.y + m.M[1][3]; } };

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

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
    Matrix2x4& AppendScaling(T sx, T sy)
    {
        M[0][0] *= sx; M[0][1] *= sx; M[0][2] *= sx; M[0][3] *= sx;
        M[1][0] *= sy; M[1][1] *= sy; M[1][2] *= sy; M[1][3] *= sy;
        return *this;
    }
    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    }
    Point<T> Transform(const Point<T>& p) const
    {
        Point<T> pt;
        Transform(&pt, p);
        return pt;
    }
};

}}

namespace Scaleform { namespace GFx {

typedef Render::Point<float> PointF;
typedef Render::Matrix2x4<float> Matrix2F;

class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetWorldMatrix(void* pdata, Matrix2F* pmat) const;
        void ObjectRelease(Value* val, void* pdata);
    };

    bool GetWorldMatrix(Matrix2F* pmat) const
    {
        return pObjectInterface->GetWorldMatrix(mValue, pmat);
    }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManaged() { if (IsManagedValue()) pObjectInterface->ObjectRelease(this, mValue); }

    Value() : pObjectInterface(0), Type(0) {}
    ~Value() { ReleaseManaged(); }

    ObjectInterface* pObjectInterface;
    unsigned         Type;
    void*            mValue;
};

class ASMovieRootBase
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual bool GetVariable(Value* pval, const char* ppathToVar) const;
};

class MovieImpl
{
public:
    virtual ~MovieImpl();
    virtual bool TranslateLocalToScreen(const char* pathToMovieClip, const PointF& pt,
                                        PointF* presPt, Matrix2F* userMatrix);

    bool GetVariable(Value* pval, const char* ppathToVar) const
    {
        return pASMovieRoot->GetVariable(pval, ppathToVar);
    }

    char            pad0[16];
    ASMovieRootBase* pASMovieRoot;
    char            pad1[240];
    Matrix2F        ViewportMatrix;
};

bool MovieImpl::TranslateLocalToScreen(const char* pathToMovieClip, const PointF& pt,
                                       PointF* presPt, Matrix2F* userMatrix)
{
    Value res;
    bool  found = GetVariable(&res, pathToMovieClip);
    if (!found)
        return false;
    Matrix2F worldMatrix;
    if (!res.GetWorldMatrix(&worldMatrix))
        return false;
    Matrix2F mat = ViewportMatrix;
    mat.AppendScaling(20.f, 20.f);
    if (userMatrix)
        mat.Prepend(*userMatrix);
    mat.Prepend(worldMatrix);
    *presPt = mat.Transform(pt);
    return true;
}

}}
}   // namespace f4m_14210ae90
