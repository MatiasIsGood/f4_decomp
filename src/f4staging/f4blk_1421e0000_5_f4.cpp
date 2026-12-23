// src/f4staging/f4blk_1421e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1421e5360
namespace f4m_1421e5360 {
namespace Scaleform {

class MemoryHeap {
public:
    struct AllocInfo {
        unsigned StatId;
        explicit AllocInfo(unsigned statId) : StatId(statId) {}
    };

private:
    virtual ~MemoryHeap();
    virtual void GetNameSlot();
    virtual void HeapSlot02();
    virtual void HeapSlot03();
    virtual void HeapSlot04();
    virtual void HeapSlot05();
    virtual void HeapSlot06();
    virtual void HeapSlot07();
    virtual void HeapSlot08();
    virtual void HeapSlot09();
    virtual void HeapSlot10();
    virtual void HeapSlot11();
public:
    virtual void Free(void*);

private:
    virtual void HeapSlot13();

public:
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T> class Ptr;

namespace Render {
template <class T> class Matrix2x4 {
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4()
    {
        _mm_store_ps(M[0], _mm_setr_ps(1, 0, 0, 0));
        _mm_store_ps(M[1], _mm_setr_ps(0, 1, 0, 0));
    }

    Matrix2x4(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
    }

    Matrix2x4& Append(const Matrix2x4& matrix);
};

template <class T> class Rect {
public:
    enum Edge { Left, Top, Right, Bottom, EdgeCount };
    __declspec(align(16)) T Edges[EdgeCount];

    Rect() { _mm_store_ps(Edges, _mm_setzero_ps()); }
    Rect(const Rect& rect)
    {
        Edges[Left] = rect.Edges[Left];
        Edges[Top] = rect.Edges[Top];
        Edges[Right] = rect.Edges[Right];
        Edges[Bottom] = rect.Edges[Bottom];
    }
};

struct Scale9GridInfo {
    Scale9GridInfo(const Rect<float>& grid, const Matrix2x4<float>& gridMatrix,
                   const Matrix2x4<float>& shapeMatrix, const Rect<float>& bounds);

    void* operator new(size_t size, const void* owner, unsigned statId)
    {
        const MemoryHeap::AllocInfo info(statId);
        return DAT_146577eb0->AllocAutoHeap(owner, size, &info);
    }

    void operator delete(void* storage, const void*, unsigned)
    {
        DAT_146577eb0->Free(storage);
    }

private:
    unsigned char gridData[0x1c0];
};

struct Scale9GridData {
    uintptr_t renderData[2];
    Rect<float> Rect;
};

enum StateType { State_Scale9 = 2 };
class State {
public:
    const void* pInterface;
    const void* DataValue;
};

class TreeNode {
public:
    const State* GetState(StateType type) const;
    Rect<float> GetScale9Grid() const
    {
        const State* state = GetState(State_Scale9);
        return state ? static_cast<const Scale9GridData*>(state->DataValue)->Rect : Rect<float>();
    }
};

template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Point;
enum BlendMode : int;
class FilterSet;
namespace ContextImpl { class Context; }
}

namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const;
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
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
    virtual void PropagateScale9GridExists();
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
    virtual void UnmodeledSlot60();
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>&) const;
    virtual Render::Rect<float> GetRectBounds(const Render::Matrix2x4<float>&) const;

    Render::Scale9GridInfo* CreateScale9Grid() const;
    bool HasScale9Grid() const;
    Render::TreeNode* GetRenderNode() const;

private:
    unsigned char objectState[0x30];
    DisplayObjectBase* pParentChar;
};

// src: PC_PDB_2019 0x1421e5360
Render::Scale9GridInfo* DisplayObjectBase::CreateScale9Grid() const
{
    const DisplayObjectBase* parent = pParentChar;
    Render::Matrix2x4<float> shapeMatrix(GetMatrix());
    for (; parent; parent = parent->pParentChar) {
        if (parent->HasScale9Grid()) {
            const Render::Rect<float> bounds = parent->GetRectBounds(Render::Matrix2x4<float>());
            return new (this, 0x47) Render::Scale9GridInfo(
                parent->GetRenderNode()->GetScale9Grid(), parent->GetMatrix(), shapeMatrix, bounds);
        }
        shapeMatrix.Append(parent->GetMatrix());
    }
    return 0;
}
}
}
}   // namespace f4m_1421e5360
