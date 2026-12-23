// src/f4staging/f4blk_142360000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423612b0
namespace f4m_1423612b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::GetViewProj
// src: PC_PDB_2019 0x1423612b0

extern "C" void* memcpy(void*, const void*, size_t);

namespace Scaleform { namespace Render {

typedef size_t UPInt;

template<class T> class Matrix3x4
{
public:
    T M[3][4];
    Matrix3x4(const T pVals[3][4]) { Set(&pVals[0][0], 12); }
    void Set(const T* pVals, int count)
    {
        memcpy(M, pVals, count * sizeof(T));
    }
};
typedef Matrix3x4<float> Matrix3F;

template<class T> class Matrix4x4
{
public:
    T M[4][4];
    Matrix4x4() {}
    Matrix4x4(const T pVals[4][4]) { Set(&pVals[0][0], 16); }
    Matrix4x4(const Matrix4x4& mat) { *this = mat; }
    Matrix4x4(const Matrix4x4& m1, const Matrix3x4<T>& m2) { MultiplyMatrix(m1, m2); }
    void Set(const T* pVals, int count)
    {
        memcpy(M, pVals, count * sizeof(T));
    }
    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);
};
typedef Matrix4x4<float> Matrix4F;

extern Matrix4F DAT_1465819b0;

enum StateType
{
    State_ViewMatrix3D = 5,
    State_ProjectionMatrix3D = 6
};

class State
{
public:
    const void* pInterface;
    void*       pData;
    void* GetData() const { return pData; }
};

struct Matrix3FRef
{
    char     pad[0x10];
    Matrix3F Mat;
};

struct Matrix4FRef
{
    char     pad[0x10];
    Matrix4F Mat;
};

class ViewMatrix3DState : public State
{
public:
    static StateType GetType_Static() { return State_ViewMatrix3D; }
    const Matrix3FRef* GetViewMatrix3D() const { return (const Matrix3FRef*)GetData(); }
};

class ProjectionMatrix3DState : public State
{
public:
    static StateType GetType_Static() { return State_ProjectionMatrix3D; }
    const Matrix4FRef* GetProjectionMatrix3D() const { return (const Matrix4FRef*)GetData(); }
};

class StateBag
{
public:
    const State* GetState(StateType state) const;
    template<class S>
    const S* GetState() const
    {
        return static_cast<const S*>(GetState(S::GetType_Static()));
    }
};

struct Entry { char pad[56]; };
struct EntryData {};
struct SnapshotPage
{
    char       pad[0x28];
    EntryData* pData[1];
    inline EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
struct EntryPage
{
    char          pad[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    char          pad1[8];
    Entry         Entries[1];
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(0x1000 - 1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    inline EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct NodeData
{
    char     pad0[0xa];
    unsigned short Flags;
    char     pad1[0x40 - 0xc];
    StateBag States;

    bool HasProjectionMatrix3D() const { return (Flags & 0x1000) != 0; }
    bool HasViewMatrix3D() const       { return (Flags & 0x800) != 0; }
    template<class S>
    const S* GetState() const { return States.GetState<S>(); }
};

struct TreeNode : public Entry
{
    inline const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheNode
{
public:
    char           pad0[0x20];
    TreeNode*      pNode;
    char           pad1[8];
    TreeCacheNode* pParent;

    inline TreeNode*       GetNode() const { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    inline TreeCacheNode*  GetParent() const { return pParent; }

    Matrix4F GetViewProj() const;
};

Matrix4F TreeCacheNode::GetViewProj() const
{
    const NodeData* data = GetNode() ? GetNodeData() : 0;

    const ViewMatrix3DState* viewState = data && data->HasViewMatrix3D() ? data->GetState<ViewMatrix3DState>() : 0;
    const ProjectionMatrix3DState* projState = data && data->HasProjectionMatrix3D() ? data->GetState<ProjectionMatrix3DState>() : 0;

    const TreeCacheNode* p = this;

    while(p->GetParent() && !(viewState && projState))
    {
        p = p->GetParent();

        if (!viewState && p->GetNodeData()->HasViewMatrix3D())
            viewState = p->GetNodeData()->GetState<ViewMatrix3DState>();
        if (!projState && p->GetNodeData()->HasProjectionMatrix3D())
            projState = p->GetNodeData()->GetState<ProjectionMatrix3DState>();
    }

    if ( viewState && projState )
        return Matrix4F(Matrix4F(projState->GetProjectionMatrix3D()->Mat.M), Matrix3F(viewState->GetViewMatrix3D()->Mat.M));

    return DAT_1465819b0;
}

}}
}   // namespace f4m_1423612b0
