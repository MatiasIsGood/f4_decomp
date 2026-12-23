// src/f4staging/f4blk_142360000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423642c0
namespace f4m_1423642c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::calcMaskBounds
// src: PC_PDB_2019 0x1423642c0

extern "C" float floorf(float);
extern "C" float ceilf(float);

namespace Scaleform { namespace Render {

typedef size_t UPInt;

template<class T>
class RectData
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    enum NoInitType { NoInit };
    Rect(NoInitType) {}
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect(const Rect& rc) { x1 = rc.x1; y1 = rc.y1; x2 = rc.x2; y2 = rc.y2; }
    const Rect& operator=(const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
    bool Intersects(const Rect& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    bool IntersectRect(Rect* pdest, const Rect& r) const
    {
        if (!Intersects(r)) return 0;
        pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
        pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
        pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
        pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
        return 1;
    }
    void UnionRect(Rect* pdest, const Rect& r) const
    {
        pdest->x1 = (x1 > r.x1) ? r.x1 : x1;
        pdest->x2 = (x2 > r.x2) ? x2 : r.x2;
        pdest->y1 = (y1 > r.y1) ? r.y1 : y1;
        pdest->y2 = (y2 > r.y2) ? y2 : r.y2;
    }
    const Rect operator|(const Rect& r) const { Rect dest(NoInit); UnionRect(&dest, r); return dest; }
};
typedef Rect<float> RectF;

template<class T>
class Matrix3x4
{
public:
    T M[3][4];
    Matrix3x4() { Clear(); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; }
    void Clear() { memset(M, 0, sizeof(M)); }
};
typedef Matrix3x4<float> Matrix3F;

template<class T>
class Matrix4x4
{
public:
    T M[4][4];
    Matrix4x4() { Clear(); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; M[3][3] = 1; }
    Matrix4x4(int) {}
    Matrix4x4(const Matrix4x4& m1, const Matrix3x4<T>& m2) { MultiplyMatrix(m1, m2); }
    void Clear() { memset(M, 0, sizeof(M)); }
    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);
    void EncloseTransformHomogeneous(Rect<T>* pr, const Rect<T>& r) const;
};
typedef Matrix4x4<float> Matrix4F;

template<class T>
class Matrix2x4
{
public:
    T M[2][4];
    void SetMatrix(const Matrix3F& m)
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
    void SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
    {
        M[0][0] = v0_Sx;  M[0][1] = v1_ShX; M[0][2] = 0; M[0][3] = v2_Tx;
        M[1][0] = v3_Shy; M[1][1] = v4_Sy;  M[1][2] = 0; M[1][3] = v5_Ty;
    }
    Matrix2x4() {}
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4& Append(const Matrix2x4& m);
    void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    Rect<T> EncloseTransform(const Rect<T>& r) const
    {
        Rect<T> d(Rect<T>::NoInit);
        EncloseTransform(&d, r);
        return d;
    }
};
typedef Matrix2x4<float> Matrix2F;

class Viewport
{
public:
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;

    static float scaleX(int left, int width, float x) { return width * (x + 1) / 2.f; }
    static float scaleY(int top, int height, float y) { return height * (-y + 1) / 2.f; }
    static RectF ScaleToViewport(int left, int top, int width, int height, RectF& bounds)
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width, bounds.x1);
        viewportBounds.y1 = scaleY((int)top, (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width, bounds.x2);
        viewportBounds.y2 = scaleY((int)top, (int)height, bounds.y1);
        return viewportBounds;
    }
};

enum MaskEffectState
{
    MES_NoMask,
    MES_Culled,
    MES_Combinable,
    MES_Entry_Count
};

struct EntryData
{
    virtual ~EntryData();
    unsigned short Type;
    unsigned short Flags;
    char pad[4];
};

enum { NF_3D = 0x200 };

struct NodeData : public EntryData
{
    Matrix3F M34;
    char States[16];
    char Cx[32];
    RectF AproxLocalBounds;
    RectF AproxParentBounds;
    bool Is3D() const { return (Flags & NF_3D) != 0; }
    const Matrix2F& M2D() const { return *(const Matrix2F*)(const void*)&M34; }
};

struct RootNodeData : public NodeData
{
    char pad2[0x10];
    Viewport VP;
};

struct Entry
{
    char pad[56];
};

struct SnapshotPage
{
    char hdr[0x28];
    EntryData* pData[1];
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage
{
    char hdr[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[1];
};

struct EntryRef
{
    EntryPage* pPage;
    unsigned Index;
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct TreeNode : public Entry
{
    const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
    const RootNodeData* GetRootDisplayData() const { return (const RootNodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheRoot;

class TreeCacheNode
{
public:
    virtual ~TreeCacheNode();
    void* pNext;
    void* pPrev;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer2D;
    TreeCacheNode* pParent;
    void* Effects;
    TreeCacheNode* pMask;

    TreeNode* GetNode() const { return pNode; }
    const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    TreeCacheNode* GetParent() const { return pParent; }
    bool HasMask() const { return pMask != 0; }
    TreeCacheNode* GetMask() const { return pMask; }
    void CalcViewMatrix(Matrix3F* matrix, Matrix4F* proj) const;

    MaskEffectState FUN_1423642c0(RectF* maskBounds, Matrix2F* boundAreaMatrix,
                                   const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix);
};

class TreeCacheRoot : public TreeCacheNode
{
public:
    const RootNodeData* GetRootNodeData() const { return GetNode()->GetRootDisplayData(); }
};

__forceinline RectF TransformBounds3D(const Matrix4F& viewproj, const Viewport& vp, const Matrix3F& viewMatrix, const RectF& inputBounds)
{
    RectF clipBounds;
    Matrix4F wvp(viewproj, viewMatrix);
    wvp.EncloseTransformHomogeneous(&clipBounds, inputBounds);
    return Viewport::ScaleToViewport(0, 0, vp.Width, vp.Height, clipBounds);
}

inline void SnapRectToPixels(RectF& rect, float numPixels)
{
    rect.x1 = floorf(rect.x1 - numPixels * 20.0f);
    rect.y1 = floorf(rect.y1 - numPixels * 20.0f);
    rect.x2 = ceilf(rect.x2 + numPixels * 20.0f);
    rect.y2 = ceilf(rect.y2 + numPixels * 20.0f);
}

MaskEffectState TreeCacheNode::FUN_1423642c0(RectF* maskBounds, Matrix2F* boundAreaMatrix,
                                              const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix)
{
    float pixelSnap = 8.0f;
    const NodeData* data = GetNodeData();
    const NodeData* maskNodeData = GetMask()->GetNodeData();
    if (!pRoot)
        return MES_NoMask;

    bool has3d = maskNodeData->Is3D();
    TreeCacheNode* pparent = this;
    while (pparent && !has3d)
    {
        has3d |= pparent->GetNodeData()->Is3D();
        pparent = pparent->GetParent();
    }

    if (!has3d)
    {
        Matrix2F viewMatrix2D;
        viewMatrix2D.SetMatrix(viewMatrix);

        Matrix2F m(maskNodeData->M2D());
        *maskBounds = m.EncloseTransform(maskNodeData->AproxLocalBounds);

        RectF intersect, boundsUnion;
        if (!maskBounds->IntersectRect(&intersect, data->AproxLocalBounds))
            return MES_Culled;

        maskBounds->UnionRect(&boundsUnion, data->AproxLocalBounds);

        SnapRectToPixels(boundsUnion, pixelSnap);

        boundAreaMatrix->SetMatrix(boundsUnion.Width(), 0.0f, boundsUnion.x1,
            0.0f, boundsUnion.Height(), boundsUnion.y1);
        boundAreaMatrix->Append(viewMatrix2D);
        return MES_Combinable;
    }
    else
    {
        Matrix4F maskVP;
        Matrix3F m;
        RectF contentBounds;
        GetMask()->CalcViewMatrix(&m, &maskVP);

        const Viewport& vp = ((TreeCacheRoot*)pRoot)->GetRootNodeData()->VP;
        *maskBounds = TransformBounds3D(maskVP, vp, m, maskNodeData->AproxLocalBounds);
        contentBounds = TransformBounds3D(viewProjMatrix, vp, viewMatrix, data->AproxLocalBounds);

        RectF intersect;
        if (!maskBounds->IntersectRect(&intersect, contentBounds))
            return MES_Culled;

        *maskBounds = *maskBounds | contentBounds;

        RectF viewClipRect = *maskBounds;
        SnapRectToPixels(viewClipRect, pixelSnap);

        boundAreaMatrix->SetMatrix(viewClipRect.Width(), 0.0f, viewClipRect.x1, 0.0f, viewClipRect.Height(), viewClipRect.y1);
        return MES_Combinable;
    }
}

} }
}   // namespace f4m_1423642c0

// @f4 0x142364e70
namespace f4m_142364e70 {
// src: PC_PDB_2019 0x142364e70 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        enum StateType
        {
            State_BlendMode = 1
        };

        enum TransformFlags
        {
            TF_Matrix = 1,
            TF_Cxform = 2
        };

        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, operator=)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect()
            {
                x1 = 0;
                y1 = 0;
                x2 = 0;
                y2 = 0;
            }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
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
        };

        template <class T>
        class Matrix3x4;

        template <class T>
        class Matrix4x4;

        // src: PDB 1.10.155 (size; the matrix as a gap)
        class Cxform
        {
        public:
            uint8_t unknown000[0x20];
        };

        class State;

        // src: PDB 1.10.155 (GetState)
        class StateBag
        {
        public:
            const State* GetState(StateType kind) const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (members, GetViewProj; the matrices as offset gaps)
        struct TransformArgs
        {
            const Matrix4x4<float>& GetViewProj() const;

            uint8_t unknown000[0xc0];
            Cxform Cx;
        };

        class TreeCacheNode;

        // src: PDB 1.10.155 (members, virtual slots 0-1)
        class CacheEffect
        {
        public:
            virtual ~CacheEffect();
            virtual StateType GetType() const = 0;

            CacheEffect* pNext;
            unsigned long Length;
        };

        // src: PDB 1.10.155 (base, UpdateMatrix, UpdateCxform)
        class BlendModeEffect : public CacheEffect
        {
        public:
            bool UpdateMatrix(const Matrix2x4<float>& placement);
            void FUN_142450310(const Cxform& colors);   // BlendModeEffect::UpdateCxform (src: PDB 1.10.155)
        };

        // src: PDB 1.10.155 (member, GetEffectOfType)
        class CacheEffectChain
        {
        public:
            // the first effect in the chain of the given kind, or null
            template <class Effect, StateType Kind>
            Effect* GetEffectOfType() const
            {
                CacheEffect* effect = pEffect;
                while (effect && effect->GetType() != Kind)
                    effect = effect->pNext;
                return static_cast<Effect*>(effect);
            }

            CacheEffect* pEffect;
        };

        class TreeNode
        {
        public:
            // src: PDB 1.10.155 (members; the entry base and matrix as a gap)
            class NodeData
            {
            public:
                uint8_t unknown000[0x40];
                StateBag States;
                Cxform Cx;
                Rect<float> AproxLocalBounds;
                Rect<float> AproxParentBounds;
            };
        };

        // src: PDB 1.10.155 (members, calcCacheableBounds, updateBlendCache)
        class TreeCacheNode
        {
        public:
            virtual ~TreeCacheNode();

            enum CacheableBoundResult
            {
                CacheableBoundResult_CompletelyClipped = 0
            };

            CacheableBoundResult calcCacheableBounds(Rect<float>* outBounds, Matrix2x4<float>* outMatrix,
                                                     const Matrix3x4<float>& world, const Matrix4x4<float>& projection,
                                                     Rect<float>* clip);
            void updateBlendCache(const TreeNode::NodeData* data, const TransformArgs& t, TransformFlags flags,
                                  Rect<float>* cullRect, const Matrix3x4<float>& m3, bool);

            uint8_t unknown008[0x30];
            CacheEffectChain Effects;
        };

        // a node with a blend mode keeps its blend effect's matrix and color transform current
        void TreeCacheNode::updateBlendCache(const TreeNode::NodeData* data, const TransformArgs& t,
                                             TransformFlags flags, Rect<float>* cullRect,
                                             const Matrix3x4<float>& m3, bool)
        {
            if (data->States.GetState(State_BlendMode) != 0 && (flags & (TF_Matrix | TF_Cxform)))
            {
                Matrix2x4<float> m;
                Rect<float> blendBounds;
                BlendModeEffect* blend = Effects.GetEffectOfType<BlendModeEffect, State_BlendMode>();
                if (blend)
                {
                    if (flags & TF_Matrix)
                    {
                        CacheableBoundResult bounds =
                            calcCacheableBounds(&blendBounds, &m, m3, t.GetViewProj(), cullRect);
                        if (bounds != CacheableBoundResult_CompletelyClipped)
                        {
                            blendBounds = data->AproxLocalBounds;
                            blend->UpdateMatrix(m);
                        }
                    }
                    blend->FUN_142450310(t.Cx);
                }
            }
        }
    }
}
}   // namespace f4m_142364e70

// @f4 0x142364fc0
namespace f4m_142364fc0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::updateCulling
// src: PC_PDB_2019 0x142364fc0

extern "C" double fabs(double);
bool IsInValueSet2_7_13_14(unsigned v);

namespace Scaleform { namespace Render {

typedef size_t UPInt;

template<class T>
class RectData
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect(const Rect& rc) { x1 = rc.x1; y1 = rc.y1; x2 = rc.x2; y2 = rc.y2; }
    const Rect& operator=(const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    bool Intersects(const Rect& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    bool IntersectRect(Rect* pdest, const Rect& r) const;
};
typedef Rect<float> RectF;

template<class T>
class Matrix3x4
{
public:
    enum NoInitType { NoInit };
    T M[3][4];
    Matrix3x4(NoInitType) {}
};
typedef Matrix3x4<float> Matrix3F;

template<class T>
class Matrix4x4
{
public:
    T M[4][4];
    Matrix4x4(const Matrix4x4& m1, const Matrix3x4<T>& m2) { MultiplyMatrix(m1, m2); }
    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);
    void EncloseTransformHomogeneous(Rect<T>* pr, const Rect<T>& r) const;
};
typedef Matrix4x4<float> Matrix4F;

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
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
    void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4& operator=(const Matrix2x4& m) { SetMatrix(m); return *this; }
    Matrix2x4& Prepend(const Matrix2x4& m);
    void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
};
typedef Matrix2x4<float> Matrix2F;

extern const Matrix2F DAT_1436d4300;

class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};

class Viewport
{
public:
    enum { View_Orientation_Mask = 0x30, View_Orientation_L90 = 0x10, View_Orientation_R90 = 0x30 };
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;

    static float scaleX(int left, int width, float x) { return width * (x + 1) / 2.f; }
    static float scaleY(int top, int height, float y) { return height * (-y + 1) / 2.f; }
    static RectF ScaleToViewport(int left, int top, int width, int height, RectF& bounds)
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width, bounds.x1);
        viewportBounds.y1 = scaleY((int)top, (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width, bounds.x2);
        viewportBounds.y2 = scaleY((int)top, (int)height, bounds.y1);
        return viewportBounds;
    }
};

enum StateType { State_BlendMode = 1, State_MaskNode = 4 };

enum MaskEffectState
{
    MES_NoMask,
    MES_Culled,
    MES_Combinable,
    MES_Entry_Count
};

enum TransformFlags
{
    TF_Matrix = 0x1,
    TF_Cxform = 0x2,
    TF_NeedCull = 0x10,
    TF_CullCxform = 0x20,
    TF_Has3D = 0x80,
    TF_ForceRecache = 0x200
};

enum NodeFlags
{
    NF_Culled = 0x2,
    NF_PartOfMask = 0x40,
    NF_HasFilter = 0x400,
    NF_3DChild = 0x4000
};

enum { Update_Pattern = 0x1000000, Change_State_MaskNode = 0x40000 };

class State
{
public:
    char pad[16];
};

class BlendState : public State
{
public:
    static StateType GetType_Static() { return State_BlendMode; }
    unsigned GetBlendMode() const { return *(const unsigned*)((const char*)this + 8); }
    static bool IsTargetAllocationNeededForBlendMode(unsigned mode) { return IsInValueSet2_7_13_14(mode); }
};

class StateBag
{
public:
    char pad[16];
    const State* GetState(StateType type) const;
    template<class S>
    const S* GetState() const { return static_cast<const S*>(GetState(S::GetType_Static())); }
};

struct EntryData
{
    virtual ~EntryData();
    unsigned short Type;
    unsigned short Flags;
    char pad[4];
};

struct Entry
{
    char pad[56];
};

struct SnapshotPage
{
    char hdr[0x28];
    EntryData* pData[1];
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage
{
    char hdr[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[1];
};

struct EntryRef
{
    EntryPage* pPage;
    unsigned Index;
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct TreeNode : public Entry
{
    class NodeData : public EntryData
    {
    public:
        Matrix3F M34;
        StateBag States;
        Cxform Cx;
        RectF AproxLocalBounds;
        RectF AproxParentBounds;
        NodeData();
        unsigned GetFlags() const { return Flags; }
        bool HasFilter() const { return (Flags & NF_HasFilter) != 0; }
        const Matrix2F& M2D() const { return *(const Matrix2F*)(const void*)&M34; }
        template<class S>
        const S* GetState() const { return States.GetState<S>(); }
    };
    class RootNodeData : public NodeData
    {
    public:
        char pad2[0x10];
        Viewport VP;
    };
    const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
    const RootNodeData* GetRootDisplayData() const { return (const RootNodeData*)EntryRef(this).GetDisplayData(); }
};
typedef TreeNode::NodeData NodeData;
typedef TreeNode::RootNodeData RootNodeData;

struct TransformArgs
{
public:
    RectF               CullRect;
private:
    Matrix3F            Mat3D;
    const void*         viewState;
    const void*         projState;
    mutable Matrix4F    ViewProj;
    mutable bool        bRecomputeViewProj;
public:
    Matrix2F            Mat;
    Cxform              Cx;

    TransformArgs(const TransformArgs& copy, const Matrix2F& mat);
    TransformArgs(const TransformArgs& copy, const Matrix3F& mat);
    void GetMatrix3D(TransformFlags flags, Matrix3F* m) const;
    const Matrix4F& GetViewProj() const;
};

class CacheEffect
{
public:
    virtual ~CacheEffect();
    virtual StateType GetType() const = 0;
    CacheEffect* pNext;
};

class MaskEffect : public CacheEffect
{
public:
    bool UpdateMatrix(MaskEffectState mes, const Matrix2F& m);
};

class CacheEffectChain
{
    CacheEffect* pEffect;
public:
    template<class EffectType, StateType Type>
    inline EffectType* GetEffectOfType() const
    {
        CacheEffect* effect = pEffect;
        while (effect && effect->GetType() != Type)
            effect = effect->pNext;
        return (EffectType*)effect;
    }
};

class TreeCacheRoot;

class TreeCacheNode
{
public:
    virtual ~TreeCacheNode();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void UpdateTransform(const NodeData* data, const TransformArgs& t, TransformFlags flags);
    void* pNext;
    void* pPrev;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer2D;
    TreeCacheNode* pParent;
    CacheEffectChain Effects;
    TreeCacheNode* pMask;
    unsigned short Depth;
    unsigned short Flags;
    unsigned UpdateFlags;

    TreeNode* GetNode() const { return pNode; }
    const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    TreeCacheNode* GetParent() const { return pParent; }
    bool HasMask() const { return pMask != 0; }
    TreeCacheNode* GetMask() const { return pMask; }
    unsigned GetFlags() const { return Flags; }
    void SetFlags(unsigned f) { Flags = (unsigned short)f; }

    MaskEffectState calcMaskBounds(RectF* maskBounds, Matrix2F* boundAreaMatrix,
                                   const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix);
    void updateFilterCache(const NodeData* data, const TransformArgs& t,
                           TransformFlags flags, RectF* cullRect, const Matrix3F& m3, bool is3d);
    void updateBlendCache(const NodeData* data, const TransformArgs& t,
                          TransformFlags flags, RectF* cullRect, const Matrix3F& m3, bool is3d);
    void updateMaskTransform(TransformArgs& args, TransformFlags flags);
    inline void addParentToDepthPatternUpdate();
    TransformFlags updateCulling(const TreeNode::NodeData* data, const TransformArgs& t,
                                 RectF* cullRect, TransformFlags flags);
};

class TreeCacheRoot : public TreeCacheNode
{
public:
    const RootNodeData* GetRootNodeData() const { return GetNode()->GetRootDisplayData(); }
    void AddToDepthUpdate(TreeCacheNode* node, unsigned updateFlags);
};

inline void TreeCacheNode::addParentToDepthPatternUpdate()
{
    if (pRoot && GetParent())
        pRoot->AddToDepthUpdate(GetParent(), Update_Pattern);
}

inline RectF TransformBounds3D(const Matrix4F& viewproj, const Viewport& vp, const Matrix3F& viewMatrix, const RectF& inputBounds, bool orient = false)
{
    RectF clipBounds;
    Matrix4F wvp(viewproj, viewMatrix);
    wvp.EncloseTransformHomogeneous(&clipBounds, inputBounds);
    switch (vp.Flags & Viewport::View_Orientation_Mask)
    {
        default:
            break;
        case Viewport::View_Orientation_L90:
        case Viewport::View_Orientation_R90:
            if (orient)
                return Viewport::ScaleToViewport(0, 0, vp.Height, vp.Width, clipBounds);
            break;
    }
    return Viewport::ScaleToViewport(0, 0, vp.Width, vp.Height, clipBounds);
}

TransformFlags TreeCacheNode::updateCulling(
    const TreeNode::NodeData* data, const TransformArgs& t,
    RectF* cullRect, TransformFlags flags)
{
    enum CullReason
    {
        NotCulled,
        MaskCulled,
        AlphaCulled,
        TransformCulled,
        TransformCulled_NearFar,
        TransformCulled_3D
    };

    CullReason reason = NotCulled;
    bool culled = false;
    bool is3d = (flags & TF_Has3D) != 0;
    if (flags & TF_NeedCull)
    {
        RectF bounds;

        Matrix3F        m3(Matrix3F::NoInit);

        bool blendNeedsM3 = (data->GetState<BlendState>() != 0 &&
            BlendState::IsTargetAllocationNeededForBlendMode(data->GetState<BlendState>()->GetBlendMode()));

        if (HasMask() || data->HasFilter() || blendNeedsM3)
        {
            t.GetMatrix3D(flags, &m3);
        }

        if (HasMask())
        {
            Matrix2F        maskAreaMatrix;
            MaskEffect*     maskEffect = Effects.GetEffectOfType<MaskEffect, State_MaskNode>();
            MaskEffectState mes;

            if (maskEffect)
            {
                mes = calcMaskBounds(&bounds, &maskAreaMatrix, m3, t.GetViewProj());
                if (maskEffect->UpdateMatrix(mes, maskAreaMatrix))
                {
                    UpdateFlags |= Change_State_MaskNode;
                    addParentToDepthPatternUpdate();
                }
            }
            else
            {
                mes = calcMaskBounds(&bounds, &maskAreaMatrix, m3, t.GetViewProj());
            }

            if (mes != MES_NoMask)
            {
                if (mes == MES_Culled)
                {
                    reason = MaskCulled;
                    culled = true;
                }
                else
                {
                    bool doCull = true;
                    if (!is3d)
                    {
                        t.Mat.EncloseTransform(&bounds, bounds);
                    }
                    else
                    {
                        TransformBounds3D(t.GetViewProj(), pRoot->GetRootNodeData()->VP, m3, bounds);
                        if (pRoot->GetRootNodeData()->VP.Flags & Viewport::View_Orientation_Mask)
                            doCull = false;
                    }

                    if (doCull && !cullRect->IntersectRect(cullRect, bounds))
                    {
                        culled = true;
                        reason = MaskCulled;
                    }
                }
            }
        }

        updateFilterCache(data, t, flags, cullRect, m3, is3d);
        updateBlendCache(data, t, flags, cullRect, m3, is3d);

        if ((flags & TF_CullCxform) && !culled)
        {
            if (((float)fabs(t.Cx.M[0][3]) < 0.001f) && ((float)fabs(t.Cx.M[1][3]) < (1.0f/255.0f)) &&
                !(GetFlags() & NF_PartOfMask))
            {
                culled = true;
                reason = AlphaCulled;
            }
        }

        if (!culled && pRoot)
        {
            if (!is3d)
            {
                t.Mat.EncloseTransform(&bounds, data->AproxLocalBounds);
                if (!cullRect->Intersects(bounds))
                {
                    culled = true;
                    reason = TransformCulled;
                }
            }
            else
            {
                Matrix3F m3(Matrix3F::NoInit);
                t.GetMatrix3D(flags, &m3);

                RectF viewportBounds = TransformBounds3D(t.GetViewProj(), pRoot->GetRootNodeData()->VP, m3, data->AproxLocalBounds, true);
                if (!cullRect->Intersects(viewportBounds))
                {
                    reason = TransformCulled_3D;
                    culled = true;
                }
            }
        }
    }

    if (pRoot && pRoot->GetRootNodeData()->VP.Flags & Viewport::View_Orientation_Mask)
        culled = false;

    if (culled && reason == TransformCulled_3D)
        culled = false;

    if (culled && reason == TransformCulled && data->GetFlags() & NF_3DChild)
        culled = false;

    if (culled && (this != (TreeCacheNode*)pRoot))
    {
        if (!(GetFlags() & NF_Culled))
        {
            SetFlags(GetFlags() | NF_Culled);
            addParentToDepthPatternUpdate();
        }

        flags = (TransformFlags)(flags & ~TF_NeedCull);
    }
    else if (GetFlags() & NF_Culled)
    {
        SetFlags(GetFlags() & ~NF_Culled);
        addParentToDepthPatternUpdate();
    }

    if (HasMask())
    {
        if (!(flags & TF_Has3D))
        {
            TransformArgs args(t, t.Mat);
            TreeCacheNode* pm = GetMask();
            if (pm)
            {
                const NodeData* mdata = pm->GetNodeData();
                args.Mat.Prepend(mdata->M2D());
                pm->UpdateTransform(mdata, args, flags);
            }
        }
        else
        {
            Matrix3F m3(Matrix3F::NoInit);
            t.GetMatrix3D(flags, &m3);
            TransformArgs args(t, m3);
            args.Mat = DAT_1436d4300;
            updateMaskTransform(args, flags);
        }
    }

    return flags;
}

} }
}   // namespace f4m_142364fc0
