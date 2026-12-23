// src/f4staging/f4blk_142360000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142365720
namespace f4m_142365720 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::updateFilterCache
// src: PC_PDB_2019 0x142365720

namespace Scaleform { namespace Render {

template<class T> struct RectData { T x1, y1, x2, y2; };
template<> struct __declspec(align(16)) RectData<float> { float x1, y1, x2, y2; };

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Rect& operator=(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); return *this; }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
};
typedef Rect<float> RectF;

template<class T> class Matrix3x4
{
public:
    T M[3][4];
};
typedef Matrix3x4<float> Matrix3F;

template<class T> class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
    inline Matrix2x4() { SetIdentity(); }
    inline void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T> class Matrix4x4
{
public:
    T M[4][4];
};
typedef Matrix4x4<float> Matrix4F;

class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};

enum StateType { State_Filter = 3 };
enum TransformFlags
{
    TF_Matrix = 0x1,
    TF_Cxform = 0x2,
    TF_ForceRecache = 0x200
};

class State
{
public:
    char pad[16];
};

class StateBag
{
public:
    char pad[16];
    const State* GetState(StateType type) const;
    template<class S>
    const S* GetState() const { return static_cast<const S*>(GetState(S::GetType_Static())); }
};

class FilterState : public State
{
public:
    static StateType GetType_Static() { return State_Filter; }
};

struct TreeNode
{
    class NodeData
    {
    public:
        char           pad0[0xa];
        unsigned short Flags;
        char           pad1[0x40 - 0xc];
        StateBag       States;

        bool HasFilter() const { return (Flags & 0x400) != 0; }
        template<class S>
        const S* GetState() const { return States.GetState<S>(); }
    };
};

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

    const Matrix4F& GetViewProj() const;
};

class CacheEffect;
class FilterEffect;

class CacheEffect
{
public:
    virtual ~CacheEffect();
    virtual StateType GetType() const = 0;
    virtual void* GetSourceNode() const;
    virtual bool Update(const State*);
    CacheEffect* pNext;
};

class FilterEffect : public CacheEffect
{
public:
    bool UpdateMatrix(const Matrix2F& boundsMatrix, const Matrix2F& nodeMatrix, bool forceUncache = false);
    void FUN_142450320(const Cxform& cx);
    inline void UpdateCxform(const Cxform& cx) { FUN_142450320(cx); }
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

class TreeCacheNode
{
public:
    char             pad0[0x38];
    CacheEffectChain Effects;

    enum CacheableBoundResult
    {
        CacheableBoundResult_CompletelyClipped,
        CacheableBoundResult_PartiallyClipped,
        CacheableBoundResult_FullyVisible
    };

    CacheableBoundResult calcCacheableBounds(RectF* returnBounds, Matrix2F* areaMatrix,
                                             const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix,
                                             RectF* cullRect = 0);

    void updateFilterCache(const TreeNode::NodeData* data, const TransformArgs& t,
                           TransformFlags flags, RectF* cullRect, const Matrix3F& m3, bool is3d);
};

void TreeCacheNode::updateFilterCache(const TreeNode::NodeData* data, const TransformArgs& t,
                                      TransformFlags flags, RectF* cullRect, const Matrix3F& m3, bool is3d)
{
    if (data->HasFilter() && (flags & (TF_Matrix | TF_Cxform | TF_ForceRecache)))
    {
        Matrix2F m;
        RectF filterBounds;
        FilterEffect* filterEffect = Effects.GetEffectOfType<FilterEffect, State_Filter>();
        if (filterEffect)
        {
            CacheableBoundResult result = calcCacheableBounds(&filterBounds, &m, m3, t.GetViewProj(), cullRect);
            if (result != CacheableBoundResult_CompletelyClipped)
            {
                bool requiresUpdate = false;

                if (flags & TF_Cxform)
                {
                    Cxform cx;
                    memcpy(&cx, &t.Cx, sizeof(cx));
                    filterEffect->UpdateCxform(cx);
                }

                if (flags & TF_Matrix)
                {
                    requiresUpdate = filterEffect->UpdateMatrix(m, t.Mat, is3d || result == CacheableBoundResult_PartiallyClipped);
                }

                requiresUpdate |= (flags & TF_ForceRecache) != 0;

                if (requiresUpdate)
                    filterEffect->Update(data->GetState<FilterState>());
            }
        }
    }
}

}}
}   // namespace f4m_142365720
