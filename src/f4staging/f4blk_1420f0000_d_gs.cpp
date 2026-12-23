// src/f4staging/f4blk_1420f0000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420fd8c0
namespace f4m_1420fd8c0 {
extern uint64_t DAT_1438cc190;
extern void FUN_1422d09a0(uint64_t, uint64_t, uint64_t);

void FUN_1420fd8c0(uint32_t *argument1,uint64_t argument2)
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
  FUN_1422d09a0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(frame48));
  return;
}
}   // namespace f4m_1420fd8c0

// @f4 0x1420fd950
namespace f4m_1420fd950 {
extern uint64_t DAT_1438cc190;
extern void FUN_1422d0b30(uint64_t, uint64_t, uint64_t);

void FUN_1420fd950(uint32_t *argument1,uint64_t argument2)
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
  FUN_1422d0b30((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(frame48));
  return;
}
}   // namespace f4m_1420fd950

// @f4 0x1420fdad0
namespace f4m_1420fdad0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::Capture;
//      Render/Render_Matrix2x4.h, Render/Render_Matrix3x4.h (Matrix2x4/Matrix3x4 inline members)
// src: PC_PDB_2019 0x1420fdad0

typedef unsigned __int64 UPInt;
typedef unsigned __int64 UInt64;
typedef unsigned long UInt32;
typedef unsigned char UInt8;
typedef unsigned short UInt16;

extern "C" void* memmove(void*, const void*, UPInt);
extern "C" void* memset(void*, int, UPInt);
extern "C" void* memcpy(void*, const void*, UPInt);
extern "C" float fmodf(float, float);

namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void AddRef();
    void Release();
};

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator=(C& robj)
    {
        if (pObject) pObject->Release();
        pObject = &robj;
        return *this;
    }
    Ptr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};

template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    const ValueType* GetFirst() const { return (const ValueType*)Root.pNext; }
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
    bool IsNull(const ValueType* p) const
    {
        return p == (const ValueType*)&Root;
    }
private:
    ListNode<B> Root;
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH {
    static void Destruct(T* pobj) { pobj->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
};

template<class T, int SID>
struct AllocatorDH {
};

template<class T, class A, class P>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    P Policy;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {
    typedef ArrayDataBase<T, A, P> BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        (void)oldSize;
    }
};

template<class T, class A, class P>
struct ArrayDataDH : public ArrayDataBase<T, A, P> {
    typedef ArrayDataBase<T, A, P> BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        (void)oldSize;
    }
    const void* pHeap;
};

template<class T, int SID, class P = ArrayDefaultPolicy>
class ArrayLH {
public:
    typedef AllocatorLH<T, SID> AllocatorType;
    ArrayData<T, AllocatorLH<T, SID>, P> Data;

    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    const T& operator[](UPInt index) const { return Data.Data[index]; }
    void Clear() { Data.Resize(0); }
    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
};

template<class T, int SID, class P = ArrayDefaultPolicy>
class ArrayDH {
public:
    ArrayDataDH<T, AllocatorDH<T, SID>, P> Data;
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
};

class Timer {
public:
    static UInt64 GetProfileTicks();
};

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
{ return (a < b) ? a : b; }
}

namespace Render {

template<typename T> class Matrix3x4;

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    using Matrix2x4Data<T>::M;

    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);

    inline void        SetMatrix(const Matrix2x4 &m);
    void     SetIdentity();
    void     SetInverse(const Matrix2x4& m);
    Matrix2x4&  Prepend       (const Matrix2x4& m);
    inline Matrix2x4&      Invert();
};

template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}

template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}

template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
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

template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
}

template<typename T>
void    Matrix2x4<T>::SetIdentity()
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

template<typename T>
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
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

template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;

        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}

typedef Matrix2x4<float> Matrix2F;

template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};

template<typename T> class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    __declspec(align(16)) T M[Rows][4];
};

template<typename T> class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;
    typedef Matrix3x4 Matrix3F;

    Matrix3x4()                              { SetIdentity(); }
    inline Matrix3x4(
        T v1, T v2, T v3, T v4,
        T v5, T v6, T v7, T v8,
        T v9, T v10, T v11, T v12
        )
    {
        M[0][0] = v1;
        M[0][1] = v2;
        M[0][2] = v3;
        M[0][3] = v4;

        M[1][0] = v5;
        M[1][1] = v6;
        M[1][2] = v7;
        M[1][3] = v8;

        M[2][0] = v9;
        M[2][1] = v10;
        M[2][2] = v11;
        M[2][3] = v12;
    }
    Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
    void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }

    void MultiplyMatrix(const Matrix3F& m1, const Matrix3F& m2);
    void MultiplyMatrix(const Matrix2x4<T>& m1, const Matrix3F& m2);

    void Prepend(const Matrix3x4 &matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixThis, matrixA);
    }
    void Append(const Matrix3x4 &matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixA, matrixThis);
    }
    void Append(const Matrix2x4<T> &matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixA, matrixThis);
    }
    inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
    {
        Set(m);
        return *this;
    }
    inline Matrix3x4<T> GetInverse() const;
    T&   Tx() { return M[0][3]; }
    T&   Ty() { return M[1][3]; }
    T&   Tz() { return M[2][3]; }
    T    Tx() const { return M[0][3]; }
    T    Ty() const { return M[1][3]; }
    T    Tz() const { return M[2][3]; }
    void  Invert()                          { *this = GetInverse(); }
};

template<typename T>
inline void Matrix3x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
}
    template<typename T>
    inline Matrix3x4<T> Matrix3x4<T>::GetInverse() const
    {
        T m00 = M[0][0], m01 = M[0][1], m02 = M[0][2], m03 = M[0][3];
        T m10 = M[1][0], m11 = M[1][1], m12 = M[1][2], m13 = M[1][3];
        T m20 = M[2][0], m21 = M[2][1], m22 = M[2][2], m23 = M[2][3];
        T m30 = 0, m31 = 0, m32 = 0, m33 = 1;

        T v0 = m20 * m31 - m21 * m30;
        T v1 = m20 * m32 - m22 * m30;
        T v2 = m20 * m33 - m23 * m30;
        T v3 = m21 * m32 - m22 * m31;
        T v4 = m21 * m33 - m23 * m31;
        T v5 = m22 * m33 - m23 * m32;

        T t00 = + (v5 * m11 - v4 * m12 + v3 * m13);
        T t10 = - (v5 * m10 - v2 * m12 + v1 * m13);
        T t20 = + (v4 * m10 - v2 * m11 + v0 * m13);
        T t30 = - (v3 * m10 - v1 * m11 + v0 * m12);

        T det = (t00 * m00 + t10 * m01 + t20 * m02 + t30 * m03);
        if (det == 0)
        {
            // Not invertible - this happens sometimes (ie. sample6.Swf)
            // Arbitrary fallback, set to identity and negate translation
            Matrix3x4<T> tmp;   // identity
            tmp.Tx() = -Tx();
            tmp.Ty() = -Ty();
            tmp.Tz() = -Tz();
            return tmp;
        }
        T invDet = 1 / det;

        T d00 = t00 * invDet;
        T d10 = t10 * invDet;
        T d20 = t20 * invDet;
//        T d30 = t30 * invDet;

        T d01 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
        T d11 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
        T d21 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
//        T d31 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

        v0 = m10 * m31 - m11 * m30;
        v1 = m10 * m32 - m12 * m30;
        v2 = m10 * m33 - m13 * m30;
        v3 = m11 * m32 - m12 * m31;
        v4 = m11 * m33 - m13 * m31;
        v5 = m12 * m33 - m13 * m32;

        T d02 = + (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
        T d12 = - (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
        T d22 = + (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
//        T d32 = - (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

        v0 = m21 * m10 - m20 * m11;
        v1 = m22 * m10 - m20 * m12;
        v2 = m23 * m10 - m20 * m13;
        v3 = m22 * m11 - m21 * m12;
        v4 = m23 * m11 - m21 * m13;
        v5 = m23 * m12 - m22 * m13;

        T d03 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
        T d13 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
        T d23 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
//        T d33 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

        return Matrix3x4<T>(
            d00, d01, d02, d03,
            d10, d11, d12, d13,
            d20, d21, d22, d23
            );
    }

    //////////////////////////////////////////////////////////////////////////
    // ** End Inline Implementation
    //////////////////////////////////////////////////////////////////////////


typedef Matrix3x4<float> Matrix3F;

namespace ContextImpl {

class EntryData
{
public:
    virtual ~EntryData() {}
protected:
    char   Pad0[2];
    UInt16 Flags;
    char   Pad1[4];
};

class NodeData : public EntryData
{
    Matrix3F M34;
public:
    bool Is3D() const { return (Flags & 0x200) != 0; }
    const Matrix2F& M2D() const { return *(Matrix2F*)(void*)&M34; }
    const Matrix3F& M3D() const { return M34; }
};

class EntryChange
{
public:
    void*    pNode;
    unsigned ChangeBits;
};

class SnapshotPage
{
public:
    char       Pad[0x28];
    EntryData* pData[1];
};

class Entry
{
protected:
    EntryChange* pChange;
    UPInt        RefCount;
    void*        pNative;
    void*        pRenderer;
    Entry*       pParent;
    void*        PNodePrev;
    void*        PNodeNext;
public:
    EntryChange* GetChange() const { return pChange; }
    Entry*       GetParent() const { return pParent; }
    inline const EntryData* GetReadOnlyDataBase() const;
};

class EntryPage
{
public:
    char          Pad0[0x20];
    SnapshotPage* pSnapshotPage;
    char          Pad1[0x10];
    Entry         Entries[1];
};

class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(4096-1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetData() const
    {
        return pPage->pSnapshotPage->pData[Index];
    }
};

const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}

class Context
{
public:
    bool FUN_14213fb20() const;
    bool HasChanges() const { return FUN_14213fb20(); }
    bool Capture();
private:
    char Pad[0x110];
};

}

class TreeNode : public ContextImpl::Entry
{
public:
    typedef ContextImpl::NodeData NodeData;

    bool HasChanges(unsigned cb) const
    {
        if (GetChange())
            return (GetChange()->ChangeBits & cb) != 0;
        return false;
    }
    TreeNode* GetParent() const { return static_cast<TreeNode*>(ContextImpl::Entry::GetParent()); }
    const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    const Matrix2F&   M2D() const { return GetReadOnlyData()->M2D(); }
    const Matrix3F&   M3D() const { return GetReadOnlyData()->M3D(); }
    bool Is3D() const { return GetReadOnlyData()->Is3D(); }
    void SetMatrix(const Matrix2F& m);
    void SetMatrix3D(const Matrix3F& m);
};

class TreeRoot : public TreeNode {};

}

namespace GFx {

using Render::Matrix2F;
using Render::Matrix3F;
using Render::TreeNode;
using Render::TreeRoot;

template<int mask> inline void G_SetFlag(UInt32& flags, bool b)
{
    if (b) flags |= mask; else flags &= ~mask;
}
template<int mask> inline bool G_IsFlagSet(UInt32 flags)
{
    return (flags & mask) != 0;
}

class Log : public RefCountVImpl {
public:
    static Log* FUN_1421afab0();
    static Log* GetGlobalLog() { return FUN_1421afab0(); }
};

class State : public RefCountVImpl {
public:
    enum StateType { State_None };
    StateType SType;
};

class UserEventHandler : public State {};
class FSCommandHandler : public State {};
class ExternalInterface : public State {};
class ActionControl : public State {
public:
    enum ActionControlFlags
    {
        Action_Verbose              = 0x01,
        Action_ErrorSuppress        = 0x02,
        Action_LogRootFilenames     = 0x04,
        Action_LogChildFilenames    = 0x08,
        Action_LongFilenames        = 0x10
    };
    unsigned ActionFlags;
    unsigned GetActionFlags() const { return ActionFlags; }
};
class LogState : public State {
public:
    void*    pLogBaseVt;
    Ptr<Log> pLog;
    Log*     GetLog() const { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
};
class FontLib : public State {};
class FontMap : public State {};
class FontProvider : public State {};
class Translator : public State {};

class StateBag {
public:
    virtual ~StateBag();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void GetStatesAddRef(State** pstates, const State::StateType* pstateTypes, unsigned count) const;
};

class StateBagImpl {
public:
    void*    pVt;
    int      RefCount;
    StateBag Bag;
    void GetStatesAddRef(State** pstates, const State::StateType* pstateTypes, unsigned count) const
    { Bag.GetStatesAddRef(pstates, pstateTypes, count); }
};

class FontManagerStates {
public:
    UInt8 CheckStateChange(FontLib* pfl, FontMap* pfm, FontProvider* pfp, Translator* ptr);
};

class FontManager {
public:
    virtual ~FontManager();
    virtual void f01();
    virtual void f02();
    virtual void CleanCache();
};

class MovieBindProcess {
public:
    char     Pad[0xf4];
    UInt32   BytesLoaded;
};

class MovieDefImpl {
public:
    virtual ~MovieDefImpl();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual unsigned GetLoadingFrame() const;
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual float GetFrameRate() const;
    char              Pad[0x30];
    MovieBindProcess* pBindData;
    UInt32 GetBytesLoaded() const { return pBindData->BytesLoaded; }
    void AddRef();
    void Release();
};

class MovieDefRootNode : public ListNode<MovieDefRootNode>
{
public:
    virtual ~MovieDefRootNode();
    unsigned         SpriteRefCount;
    MovieDefImpl*    pDefImpl;
    unsigned         LoadingFrame;
    UInt32           BytesLoaded;
    bool             ImportFlag;
    Ptr<FontManager> pFontManager;
};



class DisplayObjectBase
{
public:
    struct IndirectTransformDataType
    {
        Matrix3F OrigTransformMatrix;
        bool     IsOrig3D;
    };
    TreeNode* GetRenderNode() const;
    const IndirectTransformDataType* GetIndirectTransformData() const { return pIndXFormData; }
private:
    char                       Pad[0x60];
    IndirectTransformDataType* pIndXFormData;
};

class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void OnEventUnload();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void SetStateChangeFlags(UInt8 flags);
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual unsigned GetLoadingFrame() const;
    virtual void ExecuteFrame0Events();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual bool RemoveDisplayObject(DisplayObjectBase* ch);

    char               Pad[0x28];
    InteractiveObject* pParent;
    char               Pad2[0x60];
    InteractiveObject* pNextUnloaded;
    InteractiveObject* GetParent() const { return pParent; }
};

class DisplayObjContainer : public InteractiveObject {};

class ASIntervalTimerIntf : public RefCountVImpl {
public:
    virtual void i01();
    virtual void Invoke(class MovieImpl* proot, float frameTime);
    virtual bool IsActive() const;
    virtual void Clear();
    virtual void i05();
    virtual UInt64 GetNextInvokeTime() const;
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase() {}
    virtual void Pad1() = 0;
    virtual void AdvanceFrame(bool nextFrame) = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual void DoActions() = 0;
    virtual void Pad8() = 0;
    virtual void Pad9() = 0;
    virtual void Pad10() = 0;
    virtual void SuspendGC(bool) = 0;
};

class DrawingContextBase { public: virtual ~DrawingContextBase(); int RefCount; };
class DrawingContext : public DrawingContextBase, public ListNode<DrawingContext>
{
public:
    char     Pad[0xcc - 0x20];
    UInt8    States;
    enum { State_Dirty = 0x80 };
    bool    IsDirty() const { return (States & State_Dirty) != 0; }
    void UpdateRenderNode();
};

struct FocusGroupDescr
{
    void*                              FocusRectNode;
    ArrayDH<Ptr<InteractiveObject>, 327> TabableArray;
    void*                              LastFocused;
    void*                              ModalClip;
    UInt32                             LastFocusKeyCode;
    char                               Pad[0x50 - 0x3c];
    bool                               FocusRectShown;
    enum
    {
        TabableArray_Initialized        = 0x1,
        TabableArray_WithFocusEnabled   = 0x2
    };
    UInt8                              TabableArrayStatus;
    char                               Pad2[0xe];
    void ResetTabableArray()
    {
        if (TabableArrayStatus & TabableArray_Initialized)
        {
            TabableArray.Resize(0);
            TabableArrayStatus = 0;
        }
    }
};

class MovieImpl
{
public:
    enum FlagsType
    {
        Flag_CachedLogFlag          = 0x00000002,
        Flag_VerboseAction          = 0x00000004,
        Flag_LogRootFilenames       = 0x00000008,
        Flag_LogChildFilenames      = 0x00000010,
        Flag_LogLongFilenames       = 0x00000020,
        Flag_SuppressActionErrors   = 0x00000040,
        Flag_NeedMouseUpdate        = 0x00000080,
        Flag_LevelClipsChanged      = 0x00000100,
        Flag_AdvanceCalled          = 0x00000200,
        Flag_HasChanges             = 0x00000400,
        Flag_Paused                 = 0x00100000
    };
    enum Flags2Type
    {
        Flag2_RegisteredFontsChanged = 0x00000002
    };

    struct LevelInfo {
        int Level;
        Ptr<DisplayObjContainer> pSprite;
    };

    struct IndirectTransPair
    {
        Ptr<TreeNode>               TransformParent;
        Ptr<DisplayObjectBase>      Obj;
        void*                       OriginalParent;
        mutable int                 OrigParentDepth;
    };

    virtual ~MovieImpl();
    virtual float Advance(float deltaT, unsigned frameCatchUpCount, bool capture);
    virtual void Capture(bool onChangeOnly = true);

    void ProcessMovieDefToKillList();
    void ProcessInput();
    void ProcessLoadQueue();
    void ProcessUnloadQueue()
    {
        if (pUnloadListHead)
        {
            InteractiveObject* pnextCh = 0;
            for (InteractiveObject* pcurCh = pUnloadListHead; pcurCh; pcurCh = pnextCh)
            {
                pnextCh = pcurCh->pNextUnloaded;
                pcurCh->pNextUnloaded = 0;
                pcurCh->OnEventUnload();

                InteractiveObject* pparent = pcurCh->GetParent();
                if (pparent)
                    pparent->RemoveDisplayObject((DisplayObjectBase*)pcurCh);

                pcurCh->Release();
            }
            pUnloadListHead = 0;
        }
    }
    void AdvanceFrame(bool nextFrame, float framePos);
    bool AreRegisteredFontsChanged() const { return G_IsFlagSet<Flag2_RegisteredFontsChanged>(Flags2); }
    void UpdateAllRenderNodes()
    {
        UpdateAllDrawingContexts();
        if (FocusRectChanged)
            UpdateFocusRectRenderNodes();
    }
    void UpdateAllDrawingContexts()
    {
        DrawingContext* curDC = DrawingContextList.GetFirst();
        for (; !DrawingContextList.IsNull(curDC); curDC = curDC->pNext)
        {
            if (curDC->IsDirty())
            {
                curDC->UpdateRenderNode();
            }
        }
    }
    void ResetTabableArrays()
    {
        for (unsigned i = 0; i < FocusGroupsCnt; ++i)
        {
            FocusGroups[i].ResetTabableArray();
        }
    }
protected:
    void UpdateFocusRectRenderNodes();
public:

    char                            Pad08[0x10];
    ASMovieRootBase*                pASMovieRoot;
    char                            Pad20[0x28];
    Ptr<MovieDefImpl>               pMainMovieDef;
    InteractiveObject*              pMainMovie;
    ArrayLH<LevelInfo, 327>         MovieLevels;
    List<MovieDefRootNode>          RootMovieDefNodes;
    StateBagImpl*                   pStateBag;
    Ptr<TreeRoot>                   pRenderRoot;
    char                            Pad90[0x220 - 0x90];
    Ptr<Log>                        pCachedLog;
    Ptr<UserEventHandler>           pUserEventHandler;
    Ptr<FSCommandHandler>           pFSCommandHandler;
    Ptr<ExternalInterface>          pExtIntfHandler;
    FontManagerStates*              pFontManagerStates;
    char                            Pad248[0x8];
    UInt64                          TimeElapsed;
    float                           TimeRemainder;
    float                           FrameTime;
    unsigned                        ForceFrameCatchUp;
    char                            Pad264[0x2928 - 0x264];
    ArrayLH<Ptr<ASIntervalTimerIntf>, 327> IntervalTimers;
    char                            Pad2940[0x10];
    FocusGroupDescr                 FocusGroups[16];
    unsigned                        FocusGroupsCnt;
    char                            FocusGroupIndexes[16];
    bool                            FocusRectChanged;
    char                            Pad2f65[0x2f78 - 0x2f65];
    InteractiveObject*              pUnloadListHead;
    UInt32                          Flags;
    UInt32                          Flags2;
    char                            Pad2f88[0x2fb0 - 0x2f88];
    List<DrawingContext>            DrawingContextList;
    void*                           MovieDefKillListData;
    UPInt                           MovieDefKillListSize;
    char                            Pad2fd0[0x2fe0 - 0x2fd0];
    Render::ContextImpl::Context    RenderContext;
    char                            PreviouslyCaptured;
    char                            Pad30f1[0x3128 - 0x30f1];
    IndirectTransPair*              IndirectTransformPairsData;
    UPInt                           IndirectTransformPairsSize;
};

extern const State::StateType DAT_142eb4b20[10];

void MovieImpl::Capture(bool onChangeOnly)
{
    if (!onChangeOnly || RenderContext.HasChanges() || MovieDefKillListSize != 0)
    {
        if (IndirectTransformPairsSize)
        {
            for (UPInt i = 0, n = IndirectTransformPairsSize; i < n; ++i)
            {
                const IndirectTransPair& p = IndirectTransformPairsData[i];

                TreeNode* node = p.Obj->GetRenderNode();

                const unsigned CHBITS = 0x80040181u;

                bool changed = node->HasChanges(CHBITS);
                if (!changed)
                {
                    TreeNode* cur;
                    int depth = 0;
                    for (cur = p.TransformParent; cur && cur != pRenderRoot; cur = cur->GetParent(), ++depth)
                    {
                        if (cur->HasChanges(CHBITS))
                        {
                            changed = true;
                            break;
                        }
                    }
                    if (depth != p.OrigParentDepth)
                    {
                        changed = true;
                        p.OrigParentDepth = depth;
                    }
                    else if (!changed)
                    {
                        for (cur = node->GetParent() ; cur && cur != pRenderRoot; cur = cur->GetParent())
                        {
                            if (cur->HasChanges(CHBITS))
                            {
                                changed = true;
                                break;
                            }
                        }
                    }
                }

                if (changed)
                {
                    const DisplayObjectBase::IndirectTransformDataType* ixf =
                        p.Obj->GetIndirectTransformData();
                    Matrix3F revm(ixf->OrigTransformMatrix);
                    bool _3d = ixf->IsOrig3D;
                    for (TreeNode* cur = p.TransformParent; cur && cur != pRenderRoot; cur = cur->GetParent())
                    {
                        if (cur->Is3D())
                        {
                            revm.Append(cur->M3D());
                            _3d = true;
                        }
                        else
                            revm.Append(cur->M2D());
                    }

                    Matrix3F wm;
                    for (TreeNode* cur = node->GetParent() ; cur && cur != pRenderRoot; cur = cur->GetParent())
                    {
                        if (cur->Is3D())
                        {
                            wm.Append(cur->M3D());
                            _3d = true;
                        }
                        else
                            wm.Append(cur->M2D());
                    }
                    if (_3d)
                    {
                        wm.Invert();
                        wm.Prepend(revm);
                        node->SetMatrix3D(wm);
                    }
                    else
                    {
                        Matrix2F& revm2 = *(Matrix2F*)(void*)&revm;
                        Matrix2F& wm2 = *(Matrix2F*)(void*)&wm;
                        wm2.Invert();
                        wm2.Prepend(revm2);
                        node->SetMatrix(wm2);
                    }
                }
            }
        }

        G_SetFlag<Flag_HasChanges>(Flags,
            (G_IsFlagSet<Flag_HasChanges>(Flags) || RenderContext.HasChanges()));

        pASMovieRoot->SuspendGC(true);
        RenderContext.Capture();
        pASMovieRoot->SuspendGC(false);

        PreviouslyCaptured = 1;
    }
    else if (PreviouslyCaptured > 0)
    {
        pASMovieRoot->SuspendGC(true);
        RenderContext.Capture();
        pASMovieRoot->SuspendGC(false);

        --PreviouslyCaptured;
    }
}

}}
}   // namespace f4m_1420fdad0
